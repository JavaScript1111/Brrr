x86-64 BIOS internet terminal ISO
================================

Build the image with:

  make x86_64_iso_defconfig
  make

The bootable CD image is output/images/rootfs.iso9660. Log in as root on
tty1 to reach the simple terminal. Its only command downloads a URL and
prints the response:

  get https://example.com

HTTP and HTTPS are supported; redirects are restricted to those protocols
and HTTPS certificates are verified. The terminal is not a security sandbox:
the system logs in as root and retains other programs and startup scripts.
Press Ctrl+D to log out.

There is no graphical interface at startup. NetSurf, SDL, fonts and graphics
drivers remain in the image for future use, along with BusyBox for startup
and DHCP. Networking uses wired DHCP on eth0; Wi-Fi is not configured.
The kernel uses XZ compression and has no loadable modules, so only built-in
drivers work. This targets QEMU x86-64 and legacy BIOS, not UEFI; hardware
support on physical PCs is not guaranteed. The filesystem lives in RAM and
changes disappear on reboot. Sound tools remain installed but are not exposed
by the single-command terminal.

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
