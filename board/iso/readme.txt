x86-64 BIOS ISO image
=====================

Build the minimal Buildroot image with:

  make x86_64_iso_defconfig
  make

The bootable CD image is output/images/rootfs.iso9660. It uses a
RAM-based root filesystem, so changes are lost on reboot. This
configuration targets x86-64 machines with legacy BIOS boot; it does
not provide UEFI boot. For example, boot it in QEMU with:

  qemu-system-x86_64 -m 512 -cdrom output/images/rootfs.iso9660

The GitHub Actions "Build ISO" workflow builds the same configuration
and uploads the image as a workflow artifact.
