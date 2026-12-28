#
# SPDX-FileCopyrightText: The LineageOS Project
# SPDX-License-Identifier: Apache-2.0
#

ifeq ($(TARGET_ENABLE_RECOVERY_UI_PC),true)

TARGET_RECOVERY_UI_LIB := //$(MAINLINE_COMMON_PATH):librecovery_ui_pc

endif # TARGET_ENABLE_RECOVERY_UI_PC
