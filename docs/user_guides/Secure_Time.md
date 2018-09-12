# Secure Time

In IoT applications, a trusted source of time is needed to, among other things, ensure the confidentiality and integrity of network connections. This is largely due to the fact that X.509 certificates are used to establish a secure connection between the device and any services, and X.509 certificates have expiries that must be enforced with a required accuracy of up to one hour.

To protect against an attacker that might use an expired certificate to pretend to be a trusted web service, IoT devices need a mechanism for ensuring that they have an internal system time that is accurate to a specified fidelity.

This specification describes a Secure Time service, running in the Secure Processing Environment (SPE), that will not be able to be influenced by compromises to the Non-Secure Processing Environment (NSPE), and can thus be relied on to provide accurate comparisons against certificate expiries.

In case there is a permanent or semi-permanent connection to a trusted time source, Secure time can be initialized at each boot. This document does not cover such a use cases, instead it aims to provide a general solution based on Secure Storage, SPE and an arbitrary trusted time source which is capable of producing signed timestamps.

## Table of Contents:

- [Terms and Abbreviations](#terms-and-abbreviations)
- [High level design](#high-level-design)
- [Requirements](#requirements)
- [Assumptions](#assumptions)
- [Implementation notes](#implementation-notes)
- [Limitations](#limitations)
- [Trusted Functions](#trusted-functions)
  - [secure_time_set_trusted_init()](#secure_time_set_trusted_init)
  - [secure_time_set_trusted_commit()](#secure_time_set_trusted_commit)
  - [secure_time_set()](#secure_time_set)
  - [secure_time_get()](#secure_time_get)
  - [secure_time_set_public_key()](#secure_time_set_public_key)
- [Auxiliary APIs](#auxiliary-apis)
  - [secure_time_get_cached()](#secure_time_get_cached)
  - [secure_time_cache_clear()](#secure_time_cache_clear)
  - [secure_time_get_public_key()](#secure_time_get_public_key)
- [Sequence flows](#sequence-flows)
  - [Set secure time from trusted source flow](#set-secure-time-from-trusted-source-flow)
  - [Set secure time from arbitrary server flow](#set-secure-time-from-arbitrary-server-flow)
  - [Get secure time flow](#get-secure-time-flow)
  - [Get cached secure time flow](#get-cached-secure-time-flow)
  - [Factory Time secure time provisioning flow](#factory-time-secure-time-provisioning-flow)

## Terms and Abbreviations

| Term | Description                       |
| ---- | --------------------------------- |
| SPE  | Secure Processing Environment     |
| NSPE | Non-Secure Processing Environment |
| ST   | Secure Time                       |

## High level design

Trusted time is extracted from a signed blob in the following format:

```text
  |---------- signed fields -------------------|
  v                                            v
  |---------|-----|----------------|-----------|---------|----|
  |timestamp|nonce|delegations_size|delegations|sign_size|sign|
  |---------|-----|----------------|-----------|---------|----|
       ^      ^      ^                ^          ^         ^
       |      |      |                |          |         |
       |      |      |                |          |         --- DER-encoded signature
       |      |      |                |          |              over the signed fields.
       |      |      |                |          |
       |      |      |                |          --- Size of the following
       |      |      |                |               signature, 16-bit unsigned
       |      |      |                |               integer in Little Endian format.
       |      |      |                |
       |      |      |                --- 0 or more delegation records.
       |      |      |
       |      |      --- Size of the following delegation records,
       |      |           16-bit unsigned integer in Little Endian format.
       |      |
       |      -------- 64-bit nonce generated in SPE.
       |
       ------  64-bit value of seconds since UNIX epoch in Little Endian format.
```

Blob content description:

- timestamp - 64-bit value of seconds since UNIX epoch in **Little Endian** format.
- nonce - 64-bit nonce **generated in SPE** for validating time blob freshness.
- delegations_size - size of following delegation records, 16-bit unsigned
  integer in Little Endian format. 0 size means no delegations are provided.
- delegations - 0 (delegations_size==0) or more delegation records for
  supporting trust chains.
- sign_size - 16-bit **Little Endian** size in bytes of the following
    DER-encoded signature.
- signature - DER-encoded signature over signed fields using either CA
  (delegations_size==0) or delegation private key.

Each delegation record consists of:

- key_len - 16-bit **Little Endian** size in bytes of the following DER-encoded
   public key.
- DER-encoded public key.
- Signature size - 16-bit **Little Endian** size in bytes of the following
    DER-encoded signature.
- DER-encoded signature over key size and key fields.

```text
  |------------------ First delegation ---------|    |----------------- N-th delegation -------------|
  |                                             |    |                                               |
  |-- Signed fields -----|                      |    |-- Signed fields -----|                        |
  v                      v                      v    v                      v                        v
  |-----------|----------|-------------|--------| .. |-----------|----------|------------- |---------|
  |Key_size(1)|Pub_key(1)|Sign_size(CA)|Sign(CA)| .. |Key_size(N)|Pub_key(N)|Sign_size(N-1)|Sign(N-1)|
  |-----------|----------|-------------|--------| .. |-----------|----------|------------- |---------|
    ^          ^           ^             ^                                                        ^
    |          |           |             |                                                        |
    |          |           |             |             Signature using Nth-1 private key over   ---
    |          |           |             |              Nth public key & size fields
    |          |           |             |
    |          |           |             --- DER-encoded signature over the signed
    |          |           |                  fields using CA private key.
    |          |           |
    |          |           --- Signature size - 16-bit value in Little Endian format.
    |          |
    |          --- First public key.
    |
    --- 16-bit value in Little Endian format.
```

  In case no delegation records are present (delegations_size==0) - the time blob is signed using CA private key.
  > CA public key expected to be available on the device via factory provisioning.

  A single delegation record is combined from the size of DER-encoded public key, DER-encoded public key,
  size of DER-encoded signature and DER-encoded signature
  over that public key and size fields using private key belonging to signing authority located downstream
  on the trust chain. The signature is represented using signature size and signature data.

  Delegation records must be processed from left to right order.
  Time blob signature should be validated using CA public key in case no delegations are provided.
  Alternatively, in cases when one or more delegation records are present, last (right most) public
  key in the delegation chain must be used to verify time blob signature.

## Requirements

A secure time must follow these requirements:

1. Must be correct and should be accurate to the minute.
2. Unstoppable.
3. Time information must be saved to Secure-storage which is rollback-protected (including deletion protection) and authenticated.
4. Time data should be stored about **at least** once a day.
   1. Due to flash wear level issue (about 10000 erase cycles), it should not be saved more (on average) than once a day.
5. Must support trusted and arbitrary (non-trusted) time sources:
   1. Non-trusted time source can move time forward.
   2. Non-trusted time source can move time backward only slightly. Up to
      3 minutes per day or 1 second per 8 minutes.
      This is used for natural clock drift adjustment.
   3. Trusted time source can move time forward and backward with no restrictions.
6. For Real Time Clock (RTC) to be used as a trusted time source it must be:
   1. Battery backed or initialized using other trusted time source at boot.
   2. Tamper proof evidence according to the threat model.
   3. Settable (including reset) only from secure execution environment.
7. Get-Time must return zero until it is set to a secure time.
8. Time should be stored as a 64-bit value of seconds since UNIX epoch.
9. Must prevent Replay attacks from Trusted time source.
10. Certain key events can trigger time data to be stored. E.g. checkpoint for a rollback

## Assumptions

1. MCU boot sequence includes a secure boot.
2. Application/OS code will force Secure Time updates from NSPE at least once a day.
3. Secure Time mechanism will be provisioned either at the factory floor or during build time using hardcoded values.
4. Setting time using trusted time source is assumed to occur only on following events:
   - Initial connection.
   - Change of ownership.
   - Error recovery phases.

## Implementation notes

1. Time saved to Secure-storage may not be encrypted.
2. The delta between the actual time (UTC/GMT) and the CPU tick count may
   be cached in RAM to increase efficiency. There should be 2 delta
   values like this, one in NSPE and another in SPE as their clocks may
   differ. This also allows for more efficient
   [secure_time_get_cached()](#secure_time_get_cached).

   > In case CPU ticks count is only 32 bits wide, then it should be pragmatically extended to 64 bits wide.

3. As the trusted time blobs are available in NSPE, a malicious code might attempt to perform Replay Attacks
   on ST mechanism by reusing one of the valid trusted time blobs again and again.
   To mitigate this potential threat, the Secure Time mechanism must offer a nonce generation mechanism.
   This nonce can later be verified during set secure time operation and invalidated at the end.
   So, a Replay attack with the same blob will fail as the nonce is not valid anymore.

4. The nonce is also used to insure trusted time signed blob freshness.
   The possible threat is that an attacker can obtain a valid trusted time blob before it is received by the device. The attacker keeps this blob for a long period of time. Later the attacker might attempt to inject this trusted time blob to the device. By doing this he will be able to effectively move time backwards to the time of trusted time blob generation.
   To mitigate this potential threat, the Secure Time mechanism must define a timeout value for nonce invalidation, i.e. the maximum time a nonce is valid after its' generation.
   So, If the blob will be injected after the timeout period it will be ignored because the nonce is not valid anymore.

## Limitations

1. Secure time mechanism only provides trusted time service for certificate and token validations.
2. Secure time updates are initiated voluntarily from NSPE.
3. Secure Time mechanism does not provide *sleep at least* functionality for protecting against brute force attempts.
   e.g. sleep no less than `n` seconds after a failed authentication attempt.
4. Secure Time mechanism may return incorrect time value after long shutdown or deep sleep, until
   it will be updated from NSPE.

## Trusted Functions

### secure_time_set_trusted_init()

Initialize Secure Set Trusted time sequence. 
Generate 64-bit nonce in SPE for verifing trusted time blob freshness received as a part of
[secure_time_set_trusted_commit()](#secure_time_set_trusted_commit) API call.

1. Must be a Trusted Function available from NSPE.
2. Generate nonce.
3. Preserve single last generated nonce for future validation during
   [secure_time_set_trusted_commit()](#secure_time_set_trusted_commit) API call.
4. Calling this function more than once will invalidate previously generated nonce.

```c
int32_t secure_time_set_trusted_init(uint64_t *nonce);
```
Returns 0 in case of success. Otherwise returns a specific error code.

### secure_time_set_trusted_commit()

Sets the time from a trusted time source, e.g. a bootstrap server. The time is encapsulated inside a signed blob, which can be verified only in SPE.

1. Must be a Trusted Function available from NSPE.
2. It is expected that [secure_time_set_trusted_init()](#secure_time_set_trusted_init) will be called prior to this call. A missing SPE nonce is considered as a fatal programming error.
3. Can move time backwards with no limitation.
4. Set both RTC and Secure-Storage.
5. Pointer to buffer provided to this function must point to the memory accessible by the caller.
6. Verify trusted time blob freshness/authenticity.
7. If nonce is not valid the call should be ignored.
8. Must check if nonce invalidation timeout expired, in this case, nonce should be invalidated and call should be ignored.
9. Nonce should be invalidate after successful operation.

```c
int32_t secure_time_set_trusted_commit(
    const void* blob,  // trusted time blob
    size_t blob_size,  // trusted time blob size in bytes
    );
```
Returns 0 in case of success. Otherwise returns a specific error code.

### secure_time_set()

Sets the time from an arbitrary time source, e.g. any server, GPS, etc. Can be used to compensate clock jitter.

1. Must be a Trusted Function available from NSPE.
2. Allows to move time forward.
3. Can move time backwards up to 3 minutes a day or equivalent.

```c
int32_t secure_time_set(uint64_t timestamp);
```
Returns 0 in case of success. Otherwise returns a specific error code.

### secure_time_get()

Retrieves current Secure Time.

1. Must be a Trusted Function available from NSPE.
2. Value is the SPE delta plus current SPE tick counter.
3. `secure_time_set_*` functions must update the SPE delta value: `new_delta = new_time – spe_tick_count`.
4. Zero value is returned in case of error or if any `secure_time_set_*()` was not called yet.

```c
uint64_t secure_time_get(void);
```

Returns current Secure Time value as seconds since UNIX epoch or 0.

### secure_time_set_public_key()

Stores a public key to secure-storage.

1. Must be a Trusted Function available **ONLY** from **SPE**.
2. Must be able to be called **ONLY** when chip is in factory provisioning state.
3. Key is an asymmetric public key used for signature verification (ECC 256 Nist P Curves or alternative strength according to NIST key strength convention).
4. Has a default implementation but can be implemented by the user, in this case
   [secure_time_get_public_key()](#secure_time_get_public_key) must also be implemented.

```c
int32_t secure_time_set_public_key(const void* pubkey, size_t key_size);
```

Returns 0 in case of success. Otherwise returns a specific error code.

## Auxiliary APIs

### secure_time_get_cached()

This function is a fast implementation of get-time, used mainly for logging, tracing, etc.
Returns the time based on cached value stored in NSPE. It should be faster than calling [secure_time_get()][#secure_time_get]

1. Located only in NSPE.
2. Returns the NSPE delta cached value plus current NSPE tick counter.
3. If NSPE delta is zero, calls [secure_time_get()](#secure_time_get), calculates the delta and save it in NSPE: `new_delta = secure_time – nspe_tick_count`.

```c
uint64_t secure_time_get_cached(void);
```

Returns current non-secure time value as seconds since UNIX epoch.

### secure_time_cache_clear()

A helper function (referenced in the sequence diagrams below). This function is not part of the API but helps to demonstrate the flow.

1. Should be called whenever setting the time.
2. Zeroes the NSPE delta value in RAM.
3. Forcing NSPE to call [secure_time_get()](#secure_time_get) to be called upon next [secure_time_get_cached()](#secure_time_get_cached) call.

```c
void secure_time_cache_clear(void);
```

### secure_time_get_public_key()

Retrieves the public key which was written to storage in [secure_time_set_public_key()](#secure_time_set_public_key).

1. Function available in SPE
2. Used by [secure_time_set_trusted_commit()](#secure_time_set_trusted_commit) implementation.
3. Has a default implementation but can be implemented by the user, in this case
[secure_time_set_public_key()](#secure_time_set_public_key) must also be implemented.

```c
int32_t secure_time_get_public_key(uint8_t *pubkey, size_t size, size_t *actual_size);
```

Returns 0 in case of success. Otherwise returns a specific error code.

## Sequence flows

### Set secure time from trusted source flow

#### Assumptions

1. Secure Storage exists.
2. Trusted time schema and public key are available (provisioning or build time).

#### Steps

1. TLS client calls NSPE Secure Time lib for generating SPE nonce.
2. NSPE Secure Time lib invokes PSA IPC `psa_call()` API.
3. SPM dispatches the IPC message to the appropriate trusted function implementation - secure_time_set_trusted_init().
4. Trusted function generates the nonce and returns it to the caller.
5. SPM returns the nonce to the caller Secure Time lib.
6. Secure Time lib returns the nonce to the TLS client
7. TLS send secure time request with the nonce to the time server
8. Time server returns secure time blob
9. TLS client calls [secure_time_set_trusted_commit()](#secure_time_set_trusted_commit) API with the time blob.
10. NSPE Secure Time lib invokes PSA IPC `psa_call()` API.
11. SPM dispatches the IPC message to the appropriate trusted function implementation - [secure_time_set_trusted_commit()](#secure_time_set_trusted_commit-spe-library-implementation-steps).
12. Return to NSPE context with status.
13. SPM returns the status to the caller NSPE Secure Time lib.
14. NSPE Secure Time lib call [secure_time_cache_clear()](#secure_time_cache_clear) to reset the NSPE delta value.
15. NSPE Secure Time lib returns the status to the TLS client.
16. TLS client continue handshake with trusted server if status is OK.

![set_secure_time_trusted_uml](uml/set_secure_time_trusted.png)

##### secure_time_set_trusted_commit() SPE library implementation steps

1. Read the CA verification public key from secure storage.
2. For each delegation record in secure time blob verify signature.
3. Register delegation key.
4. Verify time blob signature using CA or delegation verification public key.
5. Extract the nonce from the blob and verify its' correctness and freshness.
   In case the the nonce is different than the last generated nonce or is too old, the call is ignored.
6. Extract the new time value from the blob according to the schema.
7. Get current RTC time.
8. Set RTC with new time if it is around 1-2 minutes forward/backward than current RTC time.
9. Read the current stored time from secure storage.
10. If new time is less than 1 day forward or less than 1-2 minutes backwards do not update secure storage.
  Write the new time to secure storage entry of last backwards time.
11. Write the new time to secure storage entry of current stored time.
12. Update the SPE delta value as the new time minus current SPE tick count.
13. Invalidate nonce.
14. Return status to SPM.

![secure_time_set_trusted_impl_uml](uml/secure_time_set_trusted_impl.png)

### Set secure time from arbitrary server flow

#### Assumptions

1. Secure Storage exists.

#### Steps

1. TLS client initiates a TLS handshake with an arbitrary server.
1. TLS server communicates handshake session messages with TLS client.
1. TLS client extracts the server's time from the server messages.
1. TLS client calls [secure_time_set()](#secure_time_set) API with the servers' time as argument.
1. NSPE Secure Time lib invokes PSA IPC `psa_call()` API.
1. SPM dispatches the IPC message to the appropriate trusted function implementation - [secure_time_set()](#secure_time_set-spe-library-implementation-steps).
1. Return to NSPE context with status.
1. SPM returns the status to the caller NSPE Secure Time lib.
1. NSPE Secure Time lib call [secure_time_cache_clear()](#secure_time_cache_clear) to reset the NSPE delta value.
1. NSPE Secure Time lib returns the status to the TLS client.
1. TLS client continue handshake with trusted server if status is OK.

![set_secure_time_uml](uml/set_secure_time.png)

##### secure_time_set() SPE library implementation steps

1. Get the current time in the device by adding the SPE delta to the current SPE tick count.
1. Update the SPE delta value as the new time minus current SPE tick count.
1. Set RTC with new time if it is around 1-2 minutes forward/backward than current time.
1. Write new time to secure storage entry of current stored time if `(new_time - current_time)` is more than 1 day forward.
1. Read last backwards time (last time the time moved backwards) from secure storage.
   Allow to set the time backwards only up to 3 minutes per day between last backwards time and new_time.
   last backwards time can be set by this flow or unconditionally by [secure_time_set_trusted_commit()](#secure_time_set_trusted_commit).
   The motivation to allow this small change backwards is to compensate for jitter caused by long-time idle periods.
1. Update the SPE delta value as the new time minus current SPE tick count.
1. Write the new time to secure storage entry of current time.
1. Write the new time to secure storage entry of last backwards time.
1. Read the current stored time from secure storage.
1. Write the new time to secure storage entry of current time if new time is more than around 5-6 days forward than stored time.
1. Return status to SPM.

![secure_time_set_impl_uml](uml/secure_time_set_impl.png)

### Get secure time flow

Steps:

1. NSPE application calls the [secure_time_get()](#secure_time_get) secure function and blocks.
1. Secure Time lib invokes PSA IPC `psa_call()` API.
1. SPM routes the IPC message to the appropriate secure function implementation
   [secure_time_get()](#secure_time_get).
1. Trusted partition calculates the secure time by adding the SPE delta and the SPE tick count.
1. Trusted partition returns the current secure time.
1. SPM copies the secure time value to the NSPE response buffer.
1. Return status to NSPE, NSPE response buffer now contains the secure time.
1. Return time to the application.

![get_secure_time_uml](uml/get_secure_time.png)

### Get cached secure time flow

Steps:

1. NSPE application calls [secure_time_get_cached()](#secure_time_get_cached)
1. If NSPE delta is 0, Secure Time lib invokes `psa_call()` PSA IPC API. SPM Core dispatches
   the call in the same manner as described in [Get secure time flow](#get-secure-time-flow).
1. NSPE cached delta is updated to the sum of SPE delta and the current NSPE tick count.
1. Return the calculated time to the caller.


![get_cached_secure_time_uml](uml/get_cached_secure_time.png)

### Factory Time secure time provisioning flow

Assumptions:

1. Secure Storage exists.

Steps:

1. NSPE Factory tool initiates provisioning flow by calling PSA IPC API.
2. SPM dispatches the call to Factory tool Partition.
3. Factory tool partition invokes PSA IPC API to store the schema.
4. SPM dispatches the IPC message to the appropriate trusted function implementation - [secure_time_set_public_key()](#secure_time_set_public_key).
5. Trusted partition writes the public key to secure storage.
6. Trusted partition returns status to SPM.
7. SPM returns to Factory tool Partition context with status.
8. Factory tool Partition continue with other provisioning tasks.
9. Trusted partition returns status to SPM.
10. SPM returns the status to the caller NSPE Factory tool.

![provision_secure_time_data_uml](uml/provision_secure_time_data.png)

---
*Copyright (c) 2018, Arm Limited. All rights reserved.*
