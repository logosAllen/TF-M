
1- cert folder
--------------
Includes test certificated and script file that extract public and private key from certificate.
To create your private key, run:
`openssl ecparam -out <MY_CERT_FILE.pem> -genkey -name prime256v1`

ADI sign_app requires pub and private key with predefined format, to extract key from your ceritifate
you shall run:
python extract_privkey.py -c <MY_CERT_FILE.pem> -o <KEY_OUT_FILE>

Then update ADI_SIGN_KEY_SECURE_BOOT_ROM with your new key path in ../config.cmake

Note: sign_app is called during build in <trusted-firmware-m>/platform/ext/target/adi/max32657/CMakeLists.txt file.


2- fw folder
------------
This folder include provisioning fw that enable MAX32657 SecureBoot ROM, after it been enabled MCUBoot image must be signed
otherwise it will not be validated by SecureBoot ROM.
The .elf file in this folder does not include user public key, update_pubkey_in_elf.py is used to update pubkey section in the .elf file.


3- enable_secureboot.sh script
------------------------------
To Enable SecureBootROM user simply can run enable_secureboot.sh file which will update pubkey in fw/max32657_bl1_provision.elf file then
load it on the device and execute it.

If you want to use your own certificate replace test_certificate.pem file in enable_secureboot.sh script.

Note:
	User shall load final fw before provision device. The final user fw can simply be added inside fw/JLinkScript by this way
	final user fw will be loaded then device will be provision.

Note:
	The provisioning fw depends on pyelftools that's have to be installed:
	pip3 install pyelftools
