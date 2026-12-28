#
# SPDX-FileCopyrightText: The LineageOS Project
# SPDX-License-Identifier: Apache-2.0
#

ifeq ($(TARGET_WIFI_HAL),mainline)

PRODUCT_PACKAGES += \
    com.android.hardware.wifi.mainline

endif # TARGET_WIFI_HAL
