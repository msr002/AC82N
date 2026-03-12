// *INDENT-OFF*
//
#include  "maskrom_stubs.ld"

//from mask export
ISR_BASE        = _IRQ_MEM_ADDR;

UPDATA_SIZE     = 0x80;
UPDATA_BEGIN    = _MASK_EXPORT_MEM_BEGIN - UPDATA_SIZE;


MEMORY
{
	comm_ram    :   ORIGIN = ENTRY_ADDR,  LENGTH = UBOOT_RAM_SIZE
	version_ram :   ORIGIN = 0x8000000,  LENGTH = 128
}

ENTRY(_start);
EXTERN(
    uboot_version
    drivers_version
);

SECTIONS
{
    . = ORIGIN(comm_ram);
    .text :
    {
        *(.start*)
        *(.text*)
        *(.data*)
        *(.rodata*)

        . = ALIGN(32);
    } > comm_ram

    .bss ALIGN(32) (NOLOAD):
    {
        *(.stack*)
        *(.bss)
        . = ALIGN(32);
    } > comm_ram

    .bss_noinit ALIGN(32) (NOLOAD):
    {
        *(.bss_noinit)
        . = ALIGN(32);
    } > comm_ram

	. = ORIGIN(version_ram);
    .version ALIGN(32):
	{
        *(.uboot.version)
        *(.drivers.version)
        . = ALIGN(32);
	} > version_ram

    bss_begin  = ADDR(.bss);
    bss_size   = SIZEOF(.bss);
    bss_end    = bss_begin + bss_size;

}


