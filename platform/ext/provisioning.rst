Musca-B1/S1 OTP Provisioning

This document assumes that the user has set up the build environment, is
capable of compiling the TF-M project, and is in possession of at least one
Musca-S1 board, or a Musca-B1 board that has not been provisioned before.

Difference between the boards
-----------------------------
Even though most of the process is identical between the boards, there is
a difference between them because of the underlying hardware.
While the B1 has actual OTP memory, the S1 merely imitates it with its
non-volatile MRAM. As a consequence, the S1 can be provisioned several
times through simply repeating the process, while the B1 can not.

Process
-------
1) Build TF-M with -DCRYPTO_HW_ACCELERATOR_OTP_STATE=PROVISIONING given on
the CMake command line.

2) Load the tfm.hex file to the board and open the serial output.

Once you see something like the following snippet:

...
First cycle: Attestation key is provisioned successfully
First cycle: HUK is provisioned successfully
Please reset the board to program ROTPK
...

3) Reset the board once by pressing the nSRST button and wait until you see
something like this:

...
Second cycle: ROTPK is provisioned successfully
Provisioning finished, reset the board to get secure enabled lifecycle
...

4) Reset the board once more.

The provisioning process ends here. If you want to use the provisioned
data, then

4+1) Build TF-M with -DCRYPTO_HW_ACCELERATOR_OTP_STATE=ENABLED given
on the CMake command line.

4+2) Load the tfm.hex file to the board.
