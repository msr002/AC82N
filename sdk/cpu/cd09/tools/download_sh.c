// *INDENT-OFF*
#include "app_config.h"

cd cpu/cd09/tools/

echo $PWD

if [ -f app.bin ];
then rm app.bin;
fi
if [ -f data.bin ];
then rm data.bin;
fi
if [ -f data_code.bin ];
then rm data_code.bin;
fi
if [ -f sdk.lst ];
then rm sdk.lst;
fi

${OBJDUMP} -D -address-mask=0x7ffffff -print-dbg sdk.elf > sdk.lst
${OBJCOPY} -O binary -j .text sdk.elf text.bin
${OBJCOPY} -O binary -j .data sdk.elf data.bin
${OBJCOPY} -O binary -j .data_code sdk.elf data_code.bin

cat text.bin data.bin data_code.bin > app.bin

./packres -n tone -o tone.cfg ump3_tone -normal
./isd_download -tonorflash -dev cd09 -boot 0x3f01000 -div8 -wait 300 -uboot uboot.boot -uboot_compress -app app.bin -res F_UNIC.PIX tone.cfg
