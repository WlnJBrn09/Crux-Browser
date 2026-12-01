---
name: webui/prefs-bindings-on-migrated-elements
rubric: webui
severity: regression
---

**Rule.** Crux's `{{prefs.…}}` bindings, and the `prefs` Crux passes down to
its children, sit only in elements that still have the `prefs` property or
`PrefsMixin`, including elements that stay Polymer.

**Why.** Upstream's PrefService migration takes `prefs` away element by element.
A Crux binding inside a migrated element reads nothing, and a toggle two levels
down breaks without an error. The fix is `pref-key`.

**How to check.** The candidates lose or gain `PrefsMixin` or a
`prefs="{{prefs}}"` binding:
`git diff $A $B -- chrome/browser/resources | grep -E '^[-+].*(PrefsMixin|prefs="\{\{prefs\}\}")'`.
For each element, check Crux's `{{prefs.…}}` bindings inside it, and the
`prefs` it passes down to Crux children. Also grep Crux's templates for
`{{prefs.` every lift: master commits keep adding the old binding after the
branch migrated an element.

## Examples

- The email aliases toggle broke two levels down.
- M157: `settings-privacy-page` stayed Polymer, and Crux's personalization
  toggles lost their prefs.
- M158, 8117.1: the on-device speech model toggle, added on master with the old
  binding.
