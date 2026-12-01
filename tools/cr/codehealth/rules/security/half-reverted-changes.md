---
name: security/half-reverted-changes
rubric: security
severity: regression
---

**Rule.** When Crux reverts an upstream change, it reverts all of it.

**Why.** The change may have a Java or build half that Crux didn't revert, and
that half keeps the behaviour Crux meant to undo.

**How to check.** For each upstream change Crux reverts (patches and plasters
that undo a commit, Crux commits titled "Revert"), read the upstream commit's
whole `--stat` and check each half.

## Examples

- The manifest version change also changed `VersionInfo.getProductVersion()` on
  Android.
