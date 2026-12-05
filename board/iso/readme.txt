x86-64 BIOS ISO image
=====================

Build the minimal Buildroot image with:

  make x86_64_iso_defconfig
  make

The bootable CD image is output/images/rootfs.iso9660. It uses a
RAM-based root filesystem, so changes are lost on reboot. This
configuration targets x86-64 machines with legacy BIOS boot; it does
not provide UEFI boot. It uses a minimal BusyBox configuration and the
QEMU x86-64 kernel configuration, including network, graphics and sound
drivers. DHCP is enabled on eth0. This is a console system; it does not
include a graphical desktop or sound applications. The post-build script
removes unused C++ and OpenMP runtimes; software that loads them dynamically
must be accounted for before adding it to this image. For example, boot it
in QEMU with:

  qemu-system-x86_64 -m 512 -cdrom output/images/rootfs.iso9660

The GitHub Actions "Build ISO" workflow builds the same configuration
and uploads the image as a workflow artifact.
