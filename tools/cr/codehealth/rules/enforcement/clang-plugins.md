---
name: enforcement/clang-plugins
rubric: enforcement
severity: deprecation
---

**Rule.** Crux code complies with the clang plugin checks that upstream
enforces, or is about to enforce, in its directories.

**Why.** New plugin flags signal per-directory enforcement, which reaches
Crux's code too: path matching is by substring, so
`crux/third_party/blink/...` is covered by a `third_party/blink/` entry. The
checks are off in official builds, so a release build doesn't catch them.

**How to check.** What's enforced today is in
`build/config/raw_ptr_plugin_config.yaml`; where it's heading is in
`tools/clang/raw_ptr_plugin/PluginConfig.h` `Default()`. For each candidate
commit, read the flags or paths it adds, and grep Crux's sources under the
paths they now cover for the pattern the check rejects. A container entry
matches the field's template name: it reaches aliases of the container, not
classes derived from it (M160, 8157.1: `flat_tree` covers `flat_set`, not
`flat_map`).
