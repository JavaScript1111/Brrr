################################################################################
#
# brrr-shell
#
################################################################################

BRRR_SHELL_SITE = $(TOPDIR)/board/iso/shell
BRRR_SHELL_SITE_METHOD = local
BRRR_SHELL_LICENSE = MIT
BRRR_SHELL_LICENSE_FILES = LICENSE

define BRRR_SHELL_BUILD_CMDS
	$(TARGET_CC) $(TARGET_CFLAGS) $(TARGET_LDFLAGS) -o $(@D)/brsh $(@D)/brsh.c
endef

define BRRR_SHELL_INSTALL_TARGET_CMDS
	$(INSTALL) -D -m 0755 $(@D)/brsh $(TARGET_DIR)/bin/brsh
endef

$(eval $(generic-package))
