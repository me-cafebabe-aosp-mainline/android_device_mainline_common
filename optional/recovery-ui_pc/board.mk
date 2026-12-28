#
# SPDX-FileCopyrightText: The LineageOS Project
# SPDX-License-Identifier: Apache-2.0
#

ifeq ($(TARGET_MAINLINE_COMMON_RECOVERY_UI_LIB),pc)

TARGET_RECOVERY_UI_LIB ?= //$(MAINLINE_COMMON_PATH):librecovery_ui_pc

endif # TARGET_MAINLINE_COMMON_RECOVERY_UI_LIB
