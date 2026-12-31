# AGENTS.md - device/mainline/common/sepolicy

## Maintenance rules

- Before committing the sepolicy changes, go back to repository root, run `build/tools/check_sepolicy.py`, and resolve the reported errors.
- Do NOT add Android platform wide rules that are not required for mainline devices to function in the mainline device trees.
