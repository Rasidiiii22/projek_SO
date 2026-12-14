SERASERVER_RINGBUF_VERSION = 1.0
SERASERVER_RINGBUF_SITE = $(BR2_EXTERNAL_SERASERVER_PATH)/package/seraserver-ringbuf
SERASERVER_RINGBUF_SITE_METHOD = local

$(eval $(kernel-module))

define SERASERVER_RINGBUF_BUILD_CMDS
	$(TARGET_CC) $(TARGET_CFLAGS) $(@D)/uji_ringbuf.c -o $(@D)/uji_ringbuf
endef

define SERASERVER_RINGBUF_INSTALL_TARGET_CMDS
	$(INSTALL) -D -m 0755 $(@D)/uji_ringbuf $(TARGET_DIR)/usr/bin/uji_ringbuf
endef

$(eval $(generic-package))
