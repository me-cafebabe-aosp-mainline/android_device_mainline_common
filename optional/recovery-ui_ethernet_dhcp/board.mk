#
# SPDX-FileCopyrightText: The LineageOS Project
# SPDX-License-Identifier: Apache-2.0
#

ifeq ($(TARGET_MAINLINE_COMMON_RECOVERY_UI_LIB),ethernet_dhcp)

TARGET_RECOVERY_UI_LIB ?= //$(MAINLINE_COMMON_PATH):librecovery_ui_ethernet_dhcp

endif # TARGET_MAINLINE_COMMON_RECOVERY_UI_LIB
