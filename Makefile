include $(TOPDIR)/rules.mk

PKG_NAME:=renise
PKG_VERSION:=1.0.0
PKG_RELEASE:=1
PKG_BUILD_PARALLEL:=1

include $(BUILD_DIR)/package.mk

CMAKE_SOURCE_DIR:=$(CURDIR)/source
LVGL_BUILD_DIR:=$(BUILD_DIR)/renise-lvgl-build
MY_BUILD_DIR:=$(BUILD_DIR)/renise-build

CMAKE_COMMON_ARGS:= \
	-DCMAKE_SYSTEM_NAME=Linux \
	-DCMAKE_SYSTEM_PROCESSOR=riscv \
	-DCMAKE_BUILD_TYPE=Release \
	-DCMAKE_C_COMPILER="$(TARGET_CC)" \
	-DCMAKE_FIND_ROOT_PATH="$(STAGING_DIR)/usr;$(TOOLCHAIN_DIR)" \
	-DCMAKE_FIND_ROOT_PATH_MODE_PROGRAM=BOTH \
	-DCMAKE_FIND_ROOT_PATH_MODE_LIBRARY=ONLY \
	-DCMAKE_FIND_ROOT_PATH_MODE_INCLUDE=ONLY \
	-DCMAKE_INSTALL_PREFIX=/usr \
	-DLVGL_DIR=$(TOPDIR)/package/gui/littlevgl-8/lvgl \
	-DUSE_SDL=OFF \
	-DUSE_SUNXIFB=ON

define Package/$(PKG_NAME)
  SECTION:=multimedia
  TITLE:=renise
  DEPENDS:= +libstdcpp +libcdio +alsa-lib +libpthread +libvncserver
endef

define Build/Prepare
	mkdir -p $(PKG_BUILD_DIR) $(LVGL_BUILD_DIR) $(MY_BUILD_DIR)
endef

define Build/Configure
	[ -f "$(LVGL_BUILD_DIR)/Makefile" ] || (cd "$(LVGL_BUILD_DIR)" && \
		CFLAGS="$(TARGET_CFLAGS)" \
		LDFLAGS="$(TARGET_LDFLAGS)" \
		cmake $(CMAKE_COMMON_ARGS) "$(CMAKE_SOURCE_DIR)/lvgl")
	[ -f "$(MY_BUILD_DIR)/Makefile" ] || (cd "$(MY_BUILD_DIR)" && \
		CFLAGS="$(TARGET_CFLAGS)" \
		CXXFLAGS="$(TARGET_CXXFLAGS)" \
		LDFLAGS="$(TARGET_LDFLAGS)" \
		cmake $(CMAKE_COMMON_ARGS) \
			-DCMAKE_CXX_COMPILER="$(TARGET_CXX)" \
			-DLVGL_PREBUILT_DIR="$(LVGL_BUILD_DIR)" \
			"$(CMAKE_SOURCE_DIR)")
endef

define Build/Compile
	if [ ! -f "$(LVGL_BUILD_DIR)/liblvgl.a" ] || [ ! -f "$(LVGL_BUILD_DIR)/liblv_drivers.a" ] || \
	   [ "$(CMAKE_SOURCE_DIR)/lvgl/lv_conf.h" -nt "$(LVGL_BUILD_DIR)/liblvgl.a" ] || \
	   [ "$(CMAKE_SOURCE_DIR)/lvgl/lv_drv_conf.h" -nt "$(LVGL_BUILD_DIR)/liblv_drivers.a" ] || \
	   [ "$(CMAKE_SOURCE_DIR)/lvgl/CMakeLists.txt" -nt "$(LVGL_BUILD_DIR)/liblvgl.a" ]; then \
		C_INCLUDE_PATH="$(STAGING_DIR)/usr/include:$(STAGING_DIR)/include" \
		LIBRARY_PATH="$(STAGING_DIR)/usr/lib:$(STAGING_DIR)/lib" \
		$(MAKE) $(PKG_JOBS) -C "$(LVGL_BUILD_DIR)" || exit 1; \
	fi
	C_INCLUDE_PATH="$(STAGING_DIR)/usr/include:$(STAGING_DIR)/include" \
	CPLUS_INCLUDE_PATH="$(STAGING_DIR)/usr/include:$(STAGING_DIR)/include" \
	LIBRARY_PATH="$(STAGING_DIR)/usr/lib:$(STAGING_DIR)/lib" \
	$(MAKE) $(PKG_JOBS) -C "$(MY_BUILD_DIR)"
endef

define Package/$(PKG_NAME)/install
	$(INSTALL_DIR) $(1)/usr/bin
	$(INSTALL_BIN) $(MY_BUILD_DIR)/renise $(1)/usr/bin/
endef

$(eval $(call BuildPackage,$(PKG_NAME)))
