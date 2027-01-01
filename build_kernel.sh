#!/bin/bash

export ARCH=arm64

# GCC 8 or later, see README_Kernel_*.txt
export CROSS_COMPILE=${CROSS_COMPILE:-aarch64-linux-gnu-}

mkdir out

make -C $(pwd) O=$(pwd)/out graceqlte_$1_defconfig
make -C $(pwd) O=$(pwd)/out


cp out/arch/arm64/boot/Image $(pwd)/arch/arm64/boot/Image