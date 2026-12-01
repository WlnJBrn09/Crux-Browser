---
name: defaults/pinned-features-stopped-checked
rubric: defaults
severity: regression
---

**Rule.** Code paths that Crux's pinned features gated still check them.

**Why.** Upstream removing a feature check makes the behaviour unconditional,
whatever Crux pins.

**How to check.** The candidates remove `IsEnabled(k…)` checks of features Crux
names. Equivalent to `git diff $A $B -U0 -G'\b(kA|kB|…)\b'` over Crux's pinned
features. Keep those Crux pins, and read what the removed check guarded.
