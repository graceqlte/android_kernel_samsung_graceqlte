################################################################################

1. How to Build
	- get Toolchain
		GCC 8 or later for aarch64, tested with GCC 16.
		 - gcc-jopp-only in '/tools/prebuilts/gcc-jopp-only/' needs KCFLAGS=-mno-android and CONFIG_TRUSTONIC_SECURE_STORAGE turned off, its kernel is too big for the addresses.
		 - aarch64-linux-android-4.9 from the android git server does not work, it leaves no room for the markers of CONFIG_RKP_CFP_JOPP.

	- make output folder
		EX)OUTPUT_DIR=out
		$ mkdir out

	- set the toolchain
		EX) $ export CROSS_COMPILE=aarch64-linux-gnu-
  	
  	- N930A : graceqlte_att_defconfig, N930T : graceqlte_tmo_defconfig, N930P : graceqlte_spr_defconfig, N930W8 : graceqlte_bmc_defconfig, N930R4 : graceqlte_usc_defconfig
		$ export ARCH=arm64
		$ make -C $(pwd) O=$(pwd)/out graceqlte_tmo_defconfig
		$ make -C $(pwd) O=$(pwd)/out

2. Output files
	- Kernel : out/arch/arm64/boot/Image
	- module : out/drivers/*/*.ko

3. How to Clean	
		Change to OUTPUT_DIR folder
		EX) $(pwd)/out
		$ make clean
################################################################################
