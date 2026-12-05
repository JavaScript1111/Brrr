x86-64 BIOS ISO image
=====================

Build the minimal Buildroot image with:

  make x86_64_iso_defconfig
  make

The bootable CD image is output/images/rootfs.iso9660. It uses a
RAM-based root filesystem, so changes are lost on reboot. This
configuration targets x86-64 machines with legacy BIOS boot; it does
not provide UEFI boot. It uses a minimal BusyBox configuration and the
QEMU x86-64 kernel configuration with a smaller ISO-specific fragment.
Network, graphics, sound, storage and USB drivers are retained; cgroups,
System V IPC, automount, virtio balloon/MMIO and debug information are
not included. DHCP is enabled on eth0. This is a console system; it does not
include a graphical desktop. After logging in as root, the custom brsh
command shell starts. Type help for its built-ins; use aplay to play WAV
files and amixer to adjust the volume. BusyBox remains responsible for
startup scripts, DHCP and common commands. brsh is not a POSIX shell:
it does not support pipelines, redirection or shell expansions. The
post-build script removes unused C++ and OpenMP runtimes; software that loads them dynamically must be accounted for before
adding it to this image. For example, boot it in QEMU with:

  qemu-system-x86_64 -m 512 -cdrom output/images/rootfs.iso9660

The GitHub Actions "Build ISO" workflow builds the same configuration
and uploads the image as a workflow artifact.

Re-running the workflow for the same commit reuses the cached ISO when
available. A first build or a build of a changed commit still compiles
Buildroot and can take significantly longer.

After a successful build, the workflow deletes older completed runs of
this ISO workflow, including their logs and artifacts. Other workflows
and active runs are not removed. GitHub caches are managed separately.
Cleanup is skipped for pull requests from forks, whose token is read-only.
