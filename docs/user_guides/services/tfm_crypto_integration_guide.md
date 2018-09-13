# TF-M Crypto Service Integration Guide

## Introduction

TF-M Crypto service allows application to use cryptography primitives such as
symmetric and asymmetric ciphers, hash, message authentication codes (MACs) and
authenticated encryption with associated data (AEAD).

## Code structure

The PSA interfaces for the Crypto service are located in `interface\include`.
The only header to be included by applications that want to use functions from
the PSA API is `psa_crypto.h`.
The TF-M Crypto service source files are located in `secure_fw\services\crypto`.

### PSA interfaces

The TF-M Crypto service exposes the PSA interfaces detailed in the header
`psa_crypto.h`. There are two additional header files, named
`psa_crypto_extra.h` and `psa_crypto_platform.h`, which are meant to be included
only by the `psa_crypto.h` header itself, that specify, respectively, extensions
to the API that are vendor specific, and provide definitions and types which are
platform specific. For a detailed description of the PSA API interface, please
refer to the comments in the `psa_crypto.h` header itself.

### Service source files

 - `crypto_psa_cipher.c` : This file implements functionalities related to the
 ciphering module;
 - `crypto_psa_hash.c` : This file implements functionalities related to the
 hashing module;
 - `crypto_psa_init.c` :  This file provides basic functions to initialise the
 secure service during TF-M boot;
 - `crypto_psa_key.c` : This file implements functionalities related to the key
 management module;
 - `crypto_tfm_psa_alloc.c` : This file implements extensions to the PSA
 interface which are specifically required by the TF-M Crypto service, in
 particular related to the allocation and deallocation of crypto operation
 contexts in the secure world;
 - `crypto_psa_wrappers.c` : This file implements TF-M compatible wrappers in
 case they are needed by the functions exported by other modules.

## Crypto service integration guide

In this section, a brief description of the required flow of operation for the
functionalities exported by the PSA Crypto interface is given, with particular
focus on the TF-M Crypto service specific operations. For the details of the
generic PSA Crypto interface operations, please refer directly to the header
`psa_crypto.h`.

Most of the PSA Crypto APIs require an operation context to be allocated by the
application and then to be passed as a pointer during the following API calls.
These operation contexts are of four main types describes below:

 - `psa_key_policy_t` - Operation context to be used when setting key policies;
 - `psa_hash_operation_t` - Operation context for multipart hash operations;
 - `psa_mac_operation_t` - Operation context for multipart MAC operations;
 - `psa_cipher_operation_t` - Operation context for multipart cipher operations.

All these contexts are implementation dependent structures and the applications
are not allowed to make any assumptions about their contents. In the scope of
the TF-M Crypto service, it is required to allocate these items in the secure
world to prevent access from non-secure entities. Therefore, the APIs are
extended with the functions described in the `psa_crypto_extra.h` to handle
operation allocation and release, listed as below:

 - `psa_status_t tfm_psa_alloc_operation(enum tfm_crypto_psa_operation_type
    type, void **oper);` - To request allocation of an operation context in the
    secure world;
 - `psa_status_t tfm_psa_release_operation(void *oper);` - To request release of
    an operation context in the secure world;
 - `psa_status_t tfm_psa_check_operation(enum tfm_crypto_psa_operation_type
    type, void *oper);` - To check that the given operation context is of the
    given type.

The following type is used to specify the required operation context to be
allocated:

```
/**
 * \brief List of possible PSA operation types
 *        supported by the TFM based implementation.
 *
 * This is a TFM Crypto service extension.
 *
 */
enum tfm_crypto_psa_operation_type {
    PSA_CIPHER_OPERATION = 0,
    PSA_MAC_OPERATION = 1,
    PSA_HASH_OPERATION = 2,
    PSA_KEY_POLICY = 3,

    /* Used to force the enum size */
    PSA_OPERATION_MAX = INT_MAX
};
```

 --------------

*Copyright (c) 2018, Arm Limited. All rights reserved.*
