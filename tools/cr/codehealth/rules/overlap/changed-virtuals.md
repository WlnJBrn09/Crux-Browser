---
name: overlap/changed-virtuals
rubric: overlap
severity: regression
---

**Rule.** Crux's overrides of upstream virtuals still override something that
is called, and Crux uses the new hooks meant for its restrictions.

**Why.** Removed or split virtuals leave a Crux override dead. A new virtual
can be a hook that Crux's equivalent restriction should use, or a dedicated
observer method that takes over from a generic one Crux listens to.

**How to check.** Diff the virtuals of `ContentBrowserClient`,
`ExtensionsClient`, `AutofillClient`, `Configurator` and other base classes
Crux overrides, at both tags. For each removed or re-signed one, find Crux's
override; for each new one, ask whether a Crux restriction belongs there.

## Examples

- `ExtensionsClient::IsCapturableURL`, a hook Crux's restriction should use.
- M157, 8094.1: `OnTabBlockedStateChanged` replaced
  `OnTabChangedAt(kBlockedOnly)`, which `SharedPinnedTabService` relied on.
