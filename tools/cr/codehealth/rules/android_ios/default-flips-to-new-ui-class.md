---
name: android_ios/default-flips-to-new-ui-class
rubric: android_ios
severity: regression
---

**Rule.** A feature default that switches upstream to a new UI class, or removes
preferences, keeps Crux's hides and reorders working, and Java cached flags
match Crux's C++ pins.

**Why.** Crux's hide of the legacy class doesn't apply to the new one. A flip
can also remove preferences that Crux reorders by key: upstream's private
`removePreferenceIfPresent` bypasses Crux's `findPreference` fallback, and
`assumeNonNull` doesn't stop the NPE. A Java `CachedFlag` keeps its own default,
so it needs a `CruxCachedFlag` override as well as the C++ pin.

**How to check.** For each candidate commit, find the class the flag switches to
and grep Crux for its hide of the old one; check Crux's
`CruxMainPreferencesBase`-style reorders for the removed keys; and for changed
`CachedFlag(` and `newMutableFlagWithSafeDefault` defaults, look for a
`CruxCachedFlag` override. Crux tests that `@DisableFeatures(X)` mark features
Crux never validated. A candidate with only a new `ChromeFeatureList` gate is a
class Crux rewrites by bytecode: check what the gated branch does with the
members Crux's adapter changes, and the feature's default in Crux.

## Examples

- The enhanced send-tab-to-self sheet.
- M157: the sign-in button replaced the identity disc Crux no-ops.
- M157, 8094.1: `kYourSavedInfoSettingsPageAndroid` and
  `CruxMainPreferencesBase`.
- M159, 8144.0: `kSettingsIaReorganization`, a new gate in `MainSettings`, which
  Crux subclasses by bytecode.
