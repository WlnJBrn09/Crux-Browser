---
name: android_ios/registries-keyed-by-class
rubric: android_ios
severity: regression
---

**Rule.** Registries and host delegates that upstream keys by exact class still
reach Crux's subclasses, and settings pages that name their parent return to
Crux's class.

**Why.** A lookup by exact class bypasses Crux's subclass swap without any
error.

**How to check.** For each candidate commit, see which class it registers or
names, and whether Crux replaces that class. Pages that name their parent,
`git grep -n 'finishCurrentSettings(this, [A-Z]' $B`, return to upstream's class
rather than Crux's.

## Examples

- Settings in a tab, and `SettingsFragmentRegistry`.
- Clearing browsing data returns to `PrivacySettings`.
