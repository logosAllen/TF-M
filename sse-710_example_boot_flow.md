1.  The Secure Enclave is released from reset and starts executing from the on-chip ROM at address `0x00000000`. At this point, the Host and External Systems are held in reset.
2.  The Secure Enclave performs minimal initialization of its own system, including clocks and timers.
3.  The Secure Enclave initializes the Host System firewall to its default state. This state prevents any master, except for the Secure Enclave, from accessing any memory in the Host System.
4.  The Secure Enclave initializes the NVM controller, if required.
5.  The Secure Enclave loads and authenticates its own firmware into the Secure Enclave RAM. Decryption can be applied at this point.
    > To avoid time-of-check to time-of-use attacks, the Secure Enclave must load the firmware image into the Secure Enclave RAM before performing the authentication. This task can be processed in parallel to reduce the time taken.
6.  If the authentication succeeds, the Secure Enclave starts to execute from the loaded image. If authentication fails, a backup image is used if available, or it enters a recovery mode.
7.  The Secure Enclave loads the Host CPU Secure firmware into the on-chip volatile memory and authenticates it. No Non-secure firmware is required to be loaded at this point. Decryption can be applied at this stage. If authentication fails, the Secure Enclave can attempt to authenticate the backup image, if available, or enter a recovery mode.
8.  The Secure Enclave writes the Boot Register with the first few instructions for the Host CPU to execute.
9.  The Secure Enclave clears the `CPUWAIT` bit for the Host CPU.
10. The Secure Enclave wakes one of the Host CPU cores.
11. The Host CPU core executes from the Boot Register, which typically contains a branch instruction to the location of the Secure firmware in the on-chip volatile memory.
12. The Host CPU Secure firmware performs initialization of the Host System, including clocks, timers, and the GIC.
13. The Host CPU Secure firmware can update the Host System firewall to allow for Non-secure access to certain peripherals. This enables the Rich OS to perform certain tasks, for example printing to a console.
14. The Host CPU Secure firmware loads and authenticates the Rich OS and any Non-secure firmware into volatile memory. If authentication fails, the Host CPU Secure firmware can attempt to authenticate a backup image if available or enter a recovery mode.
15. The Host CPU Secure firmware passes control to the Rich OS.
16. The Rich OS loads and authenticates the firmware for the External System. No decryption is performed. If authentication fails, the Rich OS can request authentication of a backup image if available, or enter a recovery mode.
17. The Rich OS sets the `EXT_SYS{0-1}_RST_CTRL.CPUWAIT` to `0b0` to allow the External System processors to start to execute instructions.
    > If there is more than one External System, steps 16 and 17 must be performed for each External System. It is IMPLEMENTATION DEFINED whether the Rich OS performs this in series or in parallel.
