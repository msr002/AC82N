@echo off

@echo ********************************************************************************
@echo 			     UBOOT			
@echo ********************************************************************************
@echo %date%

cd %~dp0

set OBJDUMP=C:\JL\pi32\bin\llvm-objdump.exe
set OBJCOPY=C:\JL\pi32\bin\llvm-objcopy.exe
set ELFFILE=uboot.elf

%OBJDUMP% -section-headers %ELFFILE%

%OBJCOPY% -O binary -j .text %ELFFILE% uboot.bin
%OBJCOPY% -O binary -j .version %ELFFILE% uboot.version

set run_addr=0x3f01000


..\..\..\tools\BankLink.exe %run_addr% uboot.bin uboot.boot

..\..\..\tools\uboot_package.exe --info uboot.version --uboot uboot.boot --output uboot.boot

del uboot.elf.0* uboot.elf.o* uboot.elf.r*


::pause
