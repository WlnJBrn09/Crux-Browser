/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_VIEWS_SIDE_PANEL_CRUX_SIDE_PANEL_HEADER_CONTROLLER_H_
#define CRUX_BROWSER_UI_VIEWS_SIDE_PANEL_CRUX_SIDE_PANEL_HEADER_CONTROLLER_H_

#include <memory>

#include "base/functional/callback.h"
#include "base/memory/raw_ref.h"
#include "base/memory/weak_ptr.h"
#include "crux/browser/ui/views/side_panel/crux_side_panel_header.h"
#include "chrome/browser/ui/side_panel/side_panel_entry.h"
#include "components/prefs/pref_change_registrar.h"
#include "url/gurl.h"

class BrowserWindowInterface;

namespace views {
class ImageButton;
class Label;
}  // namespace views

class CruxSidePanelHeaderController : public CruxSidePanelHeader::Delegate {
 public:
  CruxSidePanelHeaderController(BrowserWindowInterface& browser_window,
                                 SidePanelEntry* entry);
  CruxSidePanelHeaderController(const CruxSidePanelHeaderController&) =
      delete;
  CruxSidePanelHeaderController& operator=(
      const CruxSidePanelHeaderController&) = delete;
  ~CruxSidePanelHeaderController() override;

  // CruxSidePanelHeader::Delegate:
  std::unique_ptr<views::Label> CreatePanelTitle() override;
  std::unique_ptr<views::ImageButton> CreateLaunchButton() override;
  std::unique_ptr<views::ImageButton> CreateCloseButton() override;
  int GetTopRadius() const override;
  void SetUpdateHeaderCallback(base::RepeatingClosure callback) override;

 private:
  void OnLaunchButtonPressed(const GURL& url);
  void OnCloseButtonPressed();
  void OnWebViewRoundedCornersPrefChanged();

  const raw_ref<BrowserWindowInterface> browser_window_;
  base::WeakPtr<SidePanelEntry> entry_;
  PrefChangeRegistrar pref_change_registrar_;
  base::RepeatingClosure update_header_callback_;
  base::WeakPtrFactory<CruxSidePanelHeaderController> weak_factory_{this};
};

#endif  // CRUX_BROWSER_UI_VIEWS_SIDE_PANEL_CRUX_SIDE_PANEL_HEADER_CONTROLLER_H_
