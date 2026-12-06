#!/bin/sh
set -eu
config=$1
image=$2

# Do not silently ship an image if a required feature was dropped by Kconfig.
for symbol in CC_OPTIMIZE_FOR_SIZE KERNEL_XZ BLK_DEV_INITRD NET INET \
    VIRTIO_NET DRM DRM_BOCHS DRM_VIRTIO_GPU SND SND_HDA_INTEL USB; do
    if ! grep -qx "CONFIG_${symbol}=y" "$config"; then
        echo "Kernel configuration missing CONFIG_${symbol}=y" >&2
        exit 1
    fi
done
if ! grep -qx '# CONFIG_MODULES is not set' "$config"; then
    echo 'Kernel unexpectedly has loadable modules enabled' >&2
    exit 1
fi
printf 'Kernel image: %s bytes\n' "$(wc -c < "$image")"
