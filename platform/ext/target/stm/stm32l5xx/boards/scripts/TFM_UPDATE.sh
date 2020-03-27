echo "TFM UPDATE started"
# Absolute path to this script
SCRIPT=$(readlink -f $0)
# Absolute path this script
SCRIPTPATH=`dirname $SCRIPT`
PATH="/C/Program Files/STMicroelectronics/STM32Cube/STM32CubeProgrammer/bin/":$PATH
stm32programmercli="STM32_Programmer_CLI"
connect_no_reset="-c port=SWD mode=HotPlug"
connect="-c port=SWD mode=HotPlug --hardRst"
echo "Write TFM_Appli Secure"
# part ot be updated according to flash_layout.h
slot0=0xc014000
slot1=0xc038000
boot=0x0c001000

$stm32programmercli $connect -d $SCRIPTPATH/../tfm_s_signed.bin $slot0 -v
echo "TFM_Appli Secure Written"
echo "Write TFM_Appli NonSecure"
$stm32programmercli $connect -d $SCRIPTPATH/../tfm_ns_signed.bin $slot1 -v
echo "TFM_Appli NonSecure Written"
echo "Write TFM_SBSFU_Boot"
$stm32programmercli $connect -d $SCRIPTPATH/../bl2/ext/mcuboot/mcuboot.bin $boot -v
echo "TFM_SBSFU_Boot Written"
echo "TFM_UPDATE Done"