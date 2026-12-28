#
# SPDX-FileCopyrightText: The LineageOS Project
# SPDX-License-Identifier: Apache-2.0
#

# pc inherits the ethernet DHCP UI, so it needs the same recovery DHCP
# packages.
ifneq ($(filter ethernet_dhcp pc,$(TARGET_MAINLINE_COMMON_RECOVERY_UI_LIB)),)

PRODUCT_PACKAGES += \
    dhcpclient.recovery \
    init.recovery.ethernet.dhcp.rc

endif # TARGET_MAINLINE_COMMON_RECOVERY_UI_LIB
