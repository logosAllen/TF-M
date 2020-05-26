##################
Image signing keys
##################

TFM_S_KEY.json      - private OEM key for signing CM0P image
TFM_S_KEY_PRIV.pem  - private OEM key for signing CM0P image in PEM format
TFM_NS_KEY.json     - private OEM key for signing CM4 image
TFM_NS_KEY_PRIV.pem - private OEM key for signing CM4 image in PEM format


Use cysecuretools to generate the key pairs defined by the policy file. For example:

cd platform/ext/target/cypress/psoc64/security
cysecuretools -t cy8ckit-064s0s2-4343w init
cysecuretools -t cy8ckit-064s0s2-4343w -p policy/policy_multi_img_CM0p_CM4_debug_2M.json create-keys

Signing keys have to be provisioned to the board:

cysecuretools -t cy8ckit-064s0s2-4343w -p policy/policy_multi_img_CM0p_CM4_debug_2M.json re-provision-device

Please refer to cysecuretools documentation for more details.
