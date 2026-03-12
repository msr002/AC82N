# 总的 Makefile，用于调用目录下各个子工程对应的 Makefile
# 注意： Linux 下编译方式：
# 1. 从 http://pkgman.jieliapp.com/doc/all 处找到下载链接
# 2. 下载后，解压到 /opt/jieli 目录下，保证
#   /opt/jieli/common/bin/clang 存在（注意目录层次）
# 3. 确认 ulimit -n 的结果足够大（建议大于8096），否则链接可能会因为打开文件太多而失败
#   可以通过 ulimit -n 8096 来设置一个较大的值
# 支持的目标
# make cd09_uboot
# make br35_uboot
# make bd49_uboot
# make bd43_uboot
# make sh57_uboot
# make bd45_uboot
# make br60_uboot
# make bd47_uboot
# make br29_uboot
# make wl83_uboot
# make br50_uboot
# make sh58_uboot
# make br28_uboot
# make mc03_uboot
# make br61_uboot
# make uc04_uboot
# make br27_uboot
# make br52_uboot
# make br56_uboot

.PHONY: all clean cd09_uboot br35_uboot bd49_uboot bd43_uboot sh57_uboot bd45_uboot br60_uboot bd47_uboot br29_uboot wl83_uboot br50_uboot sh58_uboot br28_uboot mc03_uboot br61_uboot uc04_uboot br27_uboot br52_uboot br56_uboot clean_cd09_uboot clean_br35_uboot clean_bd49_uboot clean_bd43_uboot clean_sh57_uboot clean_bd45_uboot clean_br60_uboot clean_bd47_uboot clean_br29_uboot clean_wl83_uboot clean_br50_uboot clean_sh58_uboot clean_br28_uboot clean_mc03_uboot clean_br61_uboot clean_uc04_uboot clean_br27_uboot clean_br52_uboot clean_br56_uboot

all: cd09_uboot br35_uboot bd49_uboot bd43_uboot sh57_uboot bd45_uboot br60_uboot bd47_uboot br29_uboot wl83_uboot br50_uboot sh58_uboot br28_uboot mc03_uboot br61_uboot uc04_uboot br27_uboot br52_uboot br56_uboot
	@echo +ALL DONE

clean: clean_cd09_uboot clean_br35_uboot clean_bd49_uboot clean_bd43_uboot clean_sh57_uboot clean_bd45_uboot clean_br60_uboot clean_bd47_uboot clean_br29_uboot clean_wl83_uboot clean_br50_uboot clean_sh58_uboot clean_br28_uboot clean_mc03_uboot clean_br61_uboot clean_uc04_uboot clean_br27_uboot clean_br52_uboot clean_br56_uboot
	@echo +CLEAN DONE

cd09_uboot:
	$(MAKE) -C cpu/cd09 -f Makefile

clean_cd09_uboot:
	$(MAKE) -C cpu/cd09 -f Makefile clean

br35_uboot:
	$(MAKE) -C cpu/br35 -f Makefile

clean_br35_uboot:
	$(MAKE) -C cpu/br35 -f Makefile clean

bd49_uboot:
	$(MAKE) -C cpu/bd49 -f Makefile

clean_bd49_uboot:
	$(MAKE) -C cpu/bd49 -f Makefile clean

bd43_uboot:
	$(MAKE) -C cpu/bd43 -f Makefile

clean_bd43_uboot:
	$(MAKE) -C cpu/bd43 -f Makefile clean

sh57_uboot:
	$(MAKE) -C cpu/sh57 -f Makefile

clean_sh57_uboot:
	$(MAKE) -C cpu/sh57 -f Makefile clean

bd45_uboot:
	$(MAKE) -C cpu/bd45 -f Makefile

clean_bd45_uboot:
	$(MAKE) -C cpu/bd45 -f Makefile clean

br60_uboot:
	$(MAKE) -C cpu/br60 -f Makefile

clean_br60_uboot:
	$(MAKE) -C cpu/br60 -f Makefile clean

bd47_uboot:
	$(MAKE) -C cpu/bd47 -f Makefile

clean_bd47_uboot:
	$(MAKE) -C cpu/bd47 -f Makefile clean

br29_uboot:
	$(MAKE) -C cpu/br29 -f Makefile

clean_br29_uboot:
	$(MAKE) -C cpu/br29 -f Makefile clean

wl83_uboot:
	$(MAKE) -C cpu/wl83 -f Makefile

clean_wl83_uboot:
	$(MAKE) -C cpu/wl83 -f Makefile clean

br50_uboot:
	$(MAKE) -C cpu/br50 -f Makefile

clean_br50_uboot:
	$(MAKE) -C cpu/br50 -f Makefile clean

sh58_uboot:
	$(MAKE) -C cpu/sh58 -f Makefile

clean_sh58_uboot:
	$(MAKE) -C cpu/sh58 -f Makefile clean

br28_uboot:
	$(MAKE) -C cpu/br28 -f Makefile

clean_br28_uboot:
	$(MAKE) -C cpu/br28 -f Makefile clean

mc03_uboot:
	$(MAKE) -C cpu/mc03 -f Makefile

clean_mc03_uboot:
	$(MAKE) -C cpu/mc03 -f Makefile clean

br61_uboot:
	$(MAKE) -C cpu/br61 -f Makefile

clean_br61_uboot:
	$(MAKE) -C cpu/br61 -f Makefile clean

uc04_uboot:
	$(MAKE) -C cpu/uc04 -f Makefile

clean_uc04_uboot:
	$(MAKE) -C cpu/uc04 -f Makefile clean

br27_uboot:
	$(MAKE) -C cpu/br27 -f Makefile

clean_br27_uboot:
	$(MAKE) -C cpu/br27 -f Makefile clean

br52_uboot:
	$(MAKE) -C cpu/br52 -f Makefile

clean_br52_uboot:
	$(MAKE) -C cpu/br52 -f Makefile clean

br56_uboot:
	$(MAKE) -C cpu/br56 -f Makefile

clean_br56_uboot:
	$(MAKE) -C cpu/br56 -f Makefile clean
