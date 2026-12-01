---
name: migrations/hand-written-commits-in-a-campaign
rubric: migrations
severity: regression
---

**Rule.** Crux's call sites follow the hand-written commits of a campaign, not
only its scripted ones.

**Why.** The non-scripted commits under a campaign's `Bug:` change APIs rather
than rewrite them: one that drops a parameter breaks Crux's call sites, which
the scripted commits never touch.

**How to check.** In the candidate list, read each
`by hand, on a header Crux includes:` commit's header diff, and grep Crux for
the declarations it changes or removes.

## Examples

- M158, 8115.1: `ios::HistoryServiceFactory::GetForProfile()` lost its
  `ServiceAccessType`.
- M160, 8155.1: `TabStripModel`'s "Add `TabHandle` overloads" commits made the
  tab-index `DetachTabsAndCollectionsForInsertion()` Crux overrides a
  forwarder.
