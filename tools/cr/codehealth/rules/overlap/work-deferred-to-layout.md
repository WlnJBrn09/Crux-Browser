---
name: overlap/work-deferred-to-layout
rubric: overlap
severity: regression
---

**Rule.** Crux `Layout()` overrides that return early still do the work
upstream moved into `Layout()`.

**Why.** Performance CLs that "mark dirty, flush in `Layout()`" skip Crux
overrides that don't reach upstream's `Layout()`.

**How to check.** For each candidate, check whether a Crux subclass overrides
the view's `Layout()` and returns before calling upstream's.

## Examples

- `CruxTabContainer` and accessible tab indices.
