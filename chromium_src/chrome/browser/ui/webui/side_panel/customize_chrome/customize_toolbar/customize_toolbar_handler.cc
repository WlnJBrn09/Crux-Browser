// Copyright (c) 2025 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#include "chrome/browser/ui/webui/side_panel/customize_chrome/customize_toolbar/customize_toolbar_handler.h"

#include "base/containers/map_util.h"
#include "base/memory/raw_ref.h"
#include "base/notreached.h"
#include "crux/browser/ui/webui/side_panel/customize_chrome/customize_toolbar/crux_action.h"
#include "crux/browser/ui/webui/side_panel/customize_chrome/customize_toolbar/list_action_modifiers.h"
#include "chrome/browser/ui/toolbar/pinned_toolbar/pinned_toolbar_actions_model.h"
#include "chrome/browser/ui/views/frame/browser_view.h"
#include "chrome/grit/branded_strings.h"
#include "components/grit/crux_components_strings.h"
#include "components/user_prefs/user_prefs.h"
#include "content/public/browser/browser_context.h"

namespace {

bool PinCruxAction(side_panel::customize_chrome::mojom::ActionId action_id,
                    PrefService* prefs,
                    bool pin) {
  if (const auto* crux_action =
          base::FindPtrOrNull(customize_chrome::kCruxActions, action_id)) {
    // Crux specific actions are handled here.
    auto* pref = prefs->FindPreference(crux_action->pref_name);
    CHECK(pref);
    bool is_default_value_is_pinned = false;
    if (pref->IsDefaultValue()) {
      is_default_value_is_pinned = pref->GetValue()->GetBool();
    } else {
      is_default_value_is_pinned = !pref->GetValue()->GetBool();
    }

    // In order to make it easy to detect if user has set a customized value for
    // Crux specific actions, we clear the pref when user want the state back
    // to default, instead of setting the pref with the same value as the
    // default value. This will help IsCruxActionCustomized() to detect if user
    // has set a customized value for Crux specific actions.
    if (is_default_value_is_pinned) {
      if (pin) {
        prefs->ClearPref(crux_action->pref_name);
      } else {
        prefs->SetBoolean(crux_action->pref_name, false);
      }
    } else {
      if (pin) {
        prefs->SetBoolean(crux_action->pref_name, true);
      } else {
        prefs->ClearPref(crux_action->pref_name);
      }
    }
    return true;
  }

  return false;
}

void OnCruxActionPinnedChanged(
    mojo::Remote<side_panel::customize_chrome::mojom::CustomizeToolbarClient>*
        client,
    PrefService* prefs,
    side_panel::customize_chrome::mojom::ActionId action_id) {
  const auto* crux_action =
      base::FindPtrOrNull(customize_chrome::kCruxActions, action_id);
  CHECK(crux_action);
  (*client)->SetActionPinned(action_id,
                             prefs->GetBoolean(crux_action->pref_name));
}

void ObserveCruxActions(
    mojo::Remote<side_panel::customize_chrome::mojom::CustomizeToolbarClient>*
        client,
    PrefChangeRegistrar& registrar) {
  for (const auto& [id, crux_action] : customize_chrome::kCruxActions) {
    // It's safe to bind unretained client and PrefService as they out lives
    // this registrar.
    registrar.Add(crux_action->pref_name,
                  base::BindRepeating(&OnCruxActionPinnedChanged,
                                      base::Unretained(client),
                                      base::Unretained(registrar.prefs()), id));
  }
}

bool IsCruxActionCustomized(content::WebContents* web_contents) {
  auto crux_actions = customize_chrome::ListCruxSpecificActions(web_contents);
  auto* prefs = user_prefs::UserPrefs::Get(web_contents->GetBrowserContext());
  CHECK(prefs) << "Browser context does not have prefs";
  return std::ranges::any_of(crux_actions, [prefs](const auto& action) {
    auto* pref = prefs->FindPreference(action.pref_name);
    return pref && !pref->IsDefaultValue();
  });
}

void ResetCruxActionsToDefault(content::WebContents* web_contents) {
  auto crux_actions = customize_chrome::ListCruxSpecificActions(web_contents);
  auto* prefs = user_prefs::UserPrefs::Get(web_contents->GetBrowserContext());
  CHECK(prefs) << "Browser context does not have prefs";

  for (const auto& action : crux_actions) {
    prefs->ClearPref(action.pref_name);
  }
}

}  // namespace

#include <chrome/browser/ui/webui/side_panel/customize_chrome/customize_toolbar/customize_toolbar_handler.cc>
