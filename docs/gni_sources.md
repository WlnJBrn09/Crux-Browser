### sources.gni

#### Background

`sources.gni` was added to work around circular dependencies. We often subclass
upstream code, like `CruxContentBrowserClient` -> `ChromeContentBrowserClient`,
in `//crux/browser`, and a `chromium_src` override makes upstream instantiate
the Crux class. The Crux class depends on upstream, and upstream depends on
the Crux class.

To keep `gn check` passing, these Crux sources are collected in
`crux_chrome_browser_sources` and compiled into `//crux/browser:core`.
`//chrome/browser:browser` is a sourceless aggregator that depends on both
`//chrome/browser:core` (upstream's sources) and `//crux/browser:core`, the
latter added by `rewrite/chrome/browser/BUILD.gn.yaml`. `//crux/browser:core`
is therefore Crux's monolith, the counterpart of upstream's
`//chrome/browser:core`. Upstream is breaking its monolith up, and we must not
add to ours.

#### Rules

What may go in `sources.gni`, and how to break the circular dependencies it
works around, are covered in
[Modularization and Circular Dependencies](best-practices/modularization.md).
