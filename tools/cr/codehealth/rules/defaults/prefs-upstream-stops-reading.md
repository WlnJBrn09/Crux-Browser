---
name: defaults/prefs-upstream-stops-reading
rubric: defaults
severity: regression
---

**Rule.** Upstream still reads each pref Crux sets a default for or overrides.

**Why.** Crux's `SetDefaultPrefValue` on a pref upstream no longer reads keeps
nothing off.

**How to check.** The candidates remove reads or registrations of prefs Crux
names. Check each against Crux's `SetDefaultPrefValue` and pref overrides
(`git grep -n '<pref>' -- '*.cc'`).
