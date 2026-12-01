---
name: defaults/new-enum-values-and-id-headroom
rubric: defaults
severity: regression
---

**Rule.** New upstream enum values reach the right case in Crux's switches and
filters, and Crux's ID ranges keep their headroom.

**Why.** A switch sends a new value to its `default:` case, and Crux code that
iterates an upstream list with its own filter gets the new value too. Command
IDs and syncable pref IDs collide when upstream grows into Crux's range.

**How to check.** The candidates add enum values in headers Crux includes, or
IDs in `chrome/app/chrome_command_ids.h` and the syncable pref lists. Grep
Crux's switches and filters over each enum, and compare a filter with
upstream's new condition. A new command that `accelerator_table.cc` binds must
also join `SUPPORTED_CHROMIUM_COMMANDS` in `app/generate_command_metadata.py`,
or Crux never registers its shortcut.

## Examples

- M157, 8097.1: `BrowsingDataType.SKILLS` reached Crux's "Clear on exit" page,
  which has no pref for it.
- M160, 8159.0: `IDC_SELECT_LAST_ACTIVE_TAB`, bound to a shortcut but missing
  from Crux's command list.
