x86-64 BIOS browser ISO
=======================

Build the image with:

  make x86_64_iso_defconfig
  make

The bootable CD image is output/images/rootfs.iso9660. It boots into
NetSurf, a lightweight framebuffer browser, without a desktop or display
server. NetSurf 3.10 has limited JavaScript and web compatibility; many
modern sites and streaming services will not work. The browser runs as
root, so this is an experimental image, not a hardened browsing system.

Networking uses wired DHCP on eth0. Wi-Fi is not configured. The kernel
retains QEMU x86-64 network, graphics, sound, storage and USB drivers;
this is not a guarantee of support for every physical PC. The kernel is
optimized for size and uses XZ compression. Loadable modules are disabled,
so additional drivers cannot be loaded later. It boots using legacy BIOS
only, not UEFI. The root filesystem lives in RAM and changes
are lost on reboot.

Press Ctrl+Alt+F2 for a console login as root and the custom brsh shell;
Ctrl+Alt+F1 returns to the browser. BusyBox provides startup and DHCP.
The browser does not provide audio playback; aplay and amixer are available
in the console for WAV files and volume. The post-build script removes
unused C++ and OpenMP runtimes; account for dynamic loading before adding
software to the image.

For example, test with:

  qemu-system-x86_64 -m 512 -cdrom output/images/rootfs.iso9660 \
    -nic user,model=virtio-net-pci

The GitHub Actions "Build ISO" workflow builds the same configuration
and uploads the image as a workflow artifact.

The workflow reuses a cached ISO when the tracked build inputs and runner
image match, including after documentation-only or workflow-only changes.
A first build or changes to build inputs still compile Buildroot and can
take significantly longer. Increase ISO_IMAGE_BUILD_REV in the workflow
when changing build-affecting workflow settings. Cached images can retain
the version string of the commit that originally produced them.

After a successful build, the workflow deletes older completed runs of
this ISO workflow, including their logs and artifacts. Other workflows
and active runs are not removed. GitHub caches are managed separately.
Cleanup is skipped for pull requests from forks, whose token is read-only.
