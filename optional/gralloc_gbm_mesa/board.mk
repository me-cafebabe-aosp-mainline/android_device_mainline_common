#
# SPDX-FileCopyrightText: The LineageOS Project
# SPDX-License-Identifier: Apache-2.0
#

ifeq ($(TARGET_GRAPHICS_ALLOCATOR_HAL),gralloc_gbm_mesa)

BOARD_MESA3D_BUILD_LIBGBM := true

# Debug only: mirrors stdout/stderr to /data/vendor/std{out,err}.log in every process that
# loads the gralloc (apps included), which sepolicy does not allow.
ifeq ($(TARGET_GRALLOC_GBM_MESA_REDIRECT_STDIO),true)
$(call soong_config_set_bool,gralloc_gbm_mesa,redirect_stdio,true)
endif

endif # TARGET_GRAPHICS_ALLOCATOR_HAL
