
cd output

${OBJDUMP} -section-headers uboot.elf
${OBJCOPY} -O binary -j .text uboot.elf uboot.bin
${OBJCOPY} -O binary -j .version uboot.elf uboot.version


run_addr=0x3f01000


../../../tools/BankLink ${run_addr} uboot.bin uboot.boot

../../../tools/uboot_package --info uboot.version --uboot uboot.boot --output uboot.boot

rm uboot.elf.0* uboot.elf.o* uboot.elf.r*