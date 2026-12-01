---
name: defaults/upstream-removes-feature-crux-keeps
rubric: defaults
severity: regression
---

**Rule.** Clean-up code that upstream adds when it removes a feature doesn't
delete data or prefs that Crux still uses.

**Why.** Removal campaigns add startup code that deletes the feature's database,
files or prefs. When Crux keeps the feature, that code silently wipes Crux's
data on every start.

**How to check.** The candidates add deletion or pref clearing, or say
"residual" or "deprecated" in a deletion. Match the paths and pref names they
delete against Crux's users of the feature (`git grep -n '<file or pref>'`).

## Examples

- M159, 8133.1: `DeleteHistoryEmbeddingsDatabase()` deletes the database Crux's
  history embeddings service still uses.
