---
name: security/fixes-in-fork-originals
rubric: security
severity: regression
---

**Rule.** A Crux fork of upstream code gets the fixes upstream makes to the
original.

**Why.** A copy doesn't follow its original: a validation, a contract change or
a type change lands upstream only. When upstream changes a contract ("factory no
longer returns null; check `IsEnabled()`"), the callers it updates are the
originals, never Crux's copies.

**How to check.** The candidate list is the output of
`tools/cr/codehealth/scripts/forks.py`: each changed original, the Crux forks
of it, and the range's commits to it. It indexes "copied from", "taken from",
"adapted from" and "kept in sync with" comments, `chromium_src` files that never
include the original, and the known pairs in `ForkIndex.KNOWN`. Read each
commit's diff (`git log -L :<function>:<file>` for a single function) and check
whether the Crux copy needs the same fix. It also lists the functions Crux
renames to `_ChromiumImpl` and never calls, with the range's change to
upstream's version: check that Crux's replacement doesn't need it, which a
deliberate no-op (an empty body, a fixed return) doesn't. A fork found by hand
belongs in `ForkIndex.KNOWN`.

## Examples

- `CruxProxyingURLLoaderFactory`, a fork of
  `WebRequestProxyingURLLoaderFactory`: FollowRedirect validation;
  `bypass_redirect_checks`.
- `CruxSearchEnginesHandler`, a fork of `SearchEnginesHandler` (a miss, found
  in the rebase): search engine IDs became strings, and Crux's copied parser
  sent `NaN`.
- M158: Crux's `HistoryDriverIOS` fork missed the `IsEnabled()` check and now
  hits a `CHECK`.
