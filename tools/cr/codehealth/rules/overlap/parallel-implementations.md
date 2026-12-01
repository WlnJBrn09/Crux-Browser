---
name: overlap/parallel-implementations
rubric: overlap
severity: regression
---

**Rule.** Crux pins every flag that a factory reads to pick between a UI Crux
customizes and a parallel rebuild of it.

**Why.** The new path constructs the plain upstream class in files Crux doesn't
hook. A per-type migration flag works the same way.

**How to check.** A burst of commits under a new directory that rebuilds a UI
Crux customizes means a factory will pick between the two. The candidates add a
feature check in files Crux overrides; find the flag and check Crux pins it.
Grep `IsInfoBarMigrated(` in files Crux overrides.

## Examples

- ActionAppMenu, the WebUI toolbar and omnibox.
- M157, 8097.1: `kCentralizedInfoBarFramework` skips Crux's infobar delegate
  renames.
