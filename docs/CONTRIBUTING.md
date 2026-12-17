# Contributing

**TL;DR:** Small commits, one stage or one topic each. Standards live
in the AOSP agent skills (`code-style`, `git-commit-style`, `general`)
and `hardware/mainline/common/docs/`.

See also [DEVELOPING.md](DEVELOPING.md) for branches, review and checks.

## Read first

| Doc | For |
|-----|-----|
| `git-commit-style` skill | Subject, body, trailers |
| `code-style` skill | SPDX headers, style |
| `hardware/mainline/common/docs/REVIEW.md` | What reviewers check |
| `general` skill ("Scope of a change") | Fix the category, not the sample |
| `general` skill ("Rules for AI Agents") | What AI agents may do |

## Commit subjects in device trees

```
<tree>: <area>: <imperative summary>
```

| Tree | Prefix |
|------|--------|
| `device/mainline/common` | `mainline/common` |
| `device/mainline/<vendor>-common` | `mainline/<vendor>-common` |
| `device/pc/basic_x86_64_pc` | `basic_x86_64_pc` |
| Any device tree | Its directory name, e.g. `<device>` |

Example: `basic_x86_64_pc: README: Update boot steps`.

AI assisted commits carry two trailers, in this order:

```
Assisted-by: LLM
Assisted-by: <Agent>:<Model ID>
```

## Before you send

- [ ] One topic per commit
- [ ] Every new file has the SPDX header
- [ ] Device-specific things stay in the device tree; shared things go
      to the common tree (ask first)
- [ ] README updated (new patch, new repo, new known issue)
- [ ] `check_sepolicy.py` run on sepolicy changes
- [ ] You did not edit files that are marked as one-time briefs

## Where to send what

| Change | Repo |
|--------|------|
| Device specific | Your device tree |
| Applies to many devices | `device/mainline/common` or the `<vendor>-common` tree |
| New HAL or HAL fix | `hardware/mainline/common` |
| Only you need it | Your own `-ext` tree ([EXTENSIONS.md](EXTENSIONS.md)) |

## The `-ext` trees

The common trees include `device/mainline/common-ext` and
`<vendor>-common-ext` when they exist. They are for **your own**
extras, are not part of these repositories, and the common trees must
keep working without them. Do not make the common trees depend on them;
see [EXTENSIONS.md](EXTENSIONS.md).
