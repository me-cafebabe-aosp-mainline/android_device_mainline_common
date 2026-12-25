#
# SPDX-FileCopyrightText: The LineageOS Project
# SPDX-License-Identifier: Apache-2.0
#

ifneq ($(TARGET_RADIO_HAL),)
ifeq ($(filter true,$(MAINLINE_COMMON_DISABLE_COMMON_PRODUCT_DEFS) $(PRODUCT_IS_ATV) $(PRODUCT_IS_AUTOMOTIVE)),)

ifneq ($(TARGET_USES_IMS),false)
$(call inherit-product-if-exists, hardware/lineage/generic-ims/ims.mk)
else ifneq ($(wildcard hardware/lineage/generic-ims/Android.bp),)
PRODUCT_PACKAGES += \
    CarrierSettings

PRODUCT_SOONG_NAMESPACES += \
    hardware/lineage/generic-ims
endif # TARGET_USES_IMS

endif
endif # TARGET_RADIO_HAL
