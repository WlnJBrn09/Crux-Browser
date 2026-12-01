---
name: obsolete/hooks-unreachable-early-return
rubric: obsolete
severity: obsolete
---

**Rule.** A Crux hook placed after an early return upstream added is still
reached, or goes away.

**Why.** "Disable X if flag is off" commits return before code Crux hooked
into, and Crux's hook then never runs, with no error.

**How to check.** The candidates add an early return behind a feature or flag
check to a file Crux overrides, or say so in their subject. For each, check
whether Crux's hook in the file sits after the new return, and whether Crux's
feature state takes it.

## Examples

- The offer-notification promo-code exclusion.
