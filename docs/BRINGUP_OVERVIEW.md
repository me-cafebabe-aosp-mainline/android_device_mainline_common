# Bringup overview

**TL;DR:** Get to a shell first, then add features one at a time.
Set `TARGET_INITIAL_BRINGUP := true` at the start. Unset it as soon as
the items that flag covers are settled.

## Before you start

Look at how Linux distributions that already support your device do
it (for example postmarketOS). Follow them for the kernel config,
device tree, firmware list, cmdline and bootloader steps. Skip the
parts that only work on GNU/Linux.

## Stages

```
 1 Skeleton  ->  2 Kernel boots  ->  3 init runs  ->  4 Shell + adb
                                                          |
 8 Done  <-  7 SELinux enforcing  <-  6 Hardware  <-  5 Display
```

| # | Stage | Exit criteria | Page |
|---|-------|---------------|------|
| 1 | Skeleton | `lunch` works, `m` finishes | [Skeleton](DEVICE_TREE_SKELETON.md) |
| 2 | Kernel boots | Kernel log is visible (serial or screen) | [Kernel](KERNEL.md), [Kernel choice](KERNEL_CHOICE.md), [Boot](BOOT_AND_PARTITIONS.md) |
| 3 | init runs | First-stage init mounts `/system` and `/vendor` | [Boot](BOOT_AND_PARTITIONS.md), [AOSP init or `generic_init`](BOOT_AND_PARTITIONS.md#4-first-stage-init-aosp-or-generic_init) |
| 4 | Shell + adb | `adb shell` works, or serial console as root | [Debugging](DEBUGGING.md) |
| 5 | Display | Boot animation shows | [Optional modules](CHOOSING_OPTIONAL_MODULES.md) |
| 6 | Hardware | Touch, audio, Wi-Fi, ... (one by one) | [Optional modules](CHOOSING_OPTIONAL_MODULES.md) |
| 7 | SELinux enforcing | No denials in a normal session | [SEPolicy](SEPOLICY.md) |
| 8 | Done | README written | [Template](DEVICE_README_TEMPLATE.md) |

## What `TARGET_INITIAL_BRINGUP` does

Set it in `device.mk`, or in `BoardConfig.mk` above the `include` of the
common board file (see
[how makefiles load](DEVICE_TREE_SKELETON.md#how-makefiles-load)).

| Area | Effect |
|------|--------|
| Kernel cmdline | `audit=0`, `panic=-1` |
| Boot config | `androidboot.selinux=permissive`, `androidboot.boot_devices=any` |
| Console | `TARGET_CONSOLE_AS_ROOT` defaults to `true` |
| adb | `TARGET_ENABLE_EARLY_ADBD` defaults to `true` (see [Early adbd](DEBUGGING.md#early-adbd)) |
| Input | `TARGET_ENABLE_FBKEYBOARD` defaults to `true` |
| Graphics | `TARGET_GRAPHICS` defaults to `swiftshader`, composer to `drmfb-composer` |
| Health | `TARGET_HEALTH_HAL` defaults to `cuttlefish` |
| Power | `TARGET_SUPPORTS_SUSPEND` defaults to `false` |
| minigbm-upstream | `platform` defaults to `all` when `TARGET_MINIGBM_PLATFORM` is unset |

The build prints a warning while it is set. That is the reminder.

## When to unset `TARGET_INITIAL_BRINGUP`

The flag is a bundle of bringup defaults. Unset it as soon as those
defaults are settled. Later stages such as hardware features and the
README can still be open. Audio, Wi-Fi, camera and the other hardware
items sit outside this flag.

| Covered item | Settled when |
|--------------|--------------|
| `androidboot.boot_devices` | Set to the real device path |
| SELinux | Enforcing, or you set `androidboot.selinux=permissive` yourself while collecting |
| Graphics | `TARGET_GRAPHICS` and the composer set explicitly |
| Health | `TARGET_HEALTH_HAL` set explicitly |
| Suspend | `TARGET_SUPPORTS_SUSPEND` decided |
| Debug helpers | Console-as-root, early adbd, fbkeyboard: drop them, or set the matching `TARGET_*` yourself |
| Kernel cmdline | `audit=0` and `panic=-1` dropped, or added yourself if still needed |
| minigbm-upstream | `TARGET_MINIGBM_PLATFORM` set, if that allocator is selected |

A helper you still need after unsetting the flag is set on its own
variable.

## Rules of thumb

- Change **one** thing per build.
- Keep a log of the serial console for every boot.
- Commit every working stage. Easy to go back.
- Do not tune hardware before stage 4.
- Unset `TARGET_INITIAL_BRINGUP` as soon as the items it covers are
  settled. Set the real values by hand at that point.
- Option rules: default to **mainline** implementations, use the
  **generic** option for bringup, and the **mature** option to finish
  (see [Optional modules](CHOOSING_OPTIONAL_MODULES.md)).

## Checklist to unset the flag

- [ ] `androidboot.boot_devices` set to the real device
- [ ] SELinux enforcing, or permissive set by hand while collecting
- [ ] Graphics HALs set explicitly
- [ ] Suspend decided (`TARGET_SUPPORTS_SUSPEND`)
- [ ] Health HAL decided
- [ ] Debug helpers dropped, or set on their own `TARGET_*` variables
- [ ] `audit=0` and `panic=-1` dropped, or added yourself if still needed
- [ ] `TARGET_MINIGBM_PLATFORM` set, if minigbm-upstream is selected
- [ ] `TARGET_INITIAL_BRINGUP` unset

## Checklist to leave bringup

- [ ] SELinux is enforcing, no denials in normal use
- [ ] Graphics HALs use the mature option
- [ ] README written
