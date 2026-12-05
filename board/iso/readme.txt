x86-64 BIOS ISO image
=====================

Build the minimal Buildroot image with:

  make x86_64_iso_defconfig
  make

The bootable CD image is output/images/rootfs.iso9660. It uses a
RAM-based root filesystem, so changes are lost on reboot. This
configuration targets x86-64 machines with legacy BIOS boot; it does
not provide UEFI boot. It uses a minimal BusyBox configuration and a
small kernel without networking, USB, sound, disk or graphics drivers.
It is intended as a basic console system, not a general-purpose OS. For example, boot it in QEMU with:

  qemu-system-x86_64 -m 512 -cdrom output/images/rootfs.iso9660

The GitHub Actions "Build ISO" workflow builds the same configuration
and uploads the image as a workflow artifact.
