/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_VIEWS_OMNIBOX_CRUX_OMNIBOX_RESULT_VIEW_H_
#define CRUX_BROWSER_UI_VIEWS_OMNIBOX_CRUX_OMNIBOX_RESULT_VIEW_H_

#include "base/memory/raw_ptr.h"
#include "crux/components/ai_chat/core/common/buildflags/buildflags.h"
#include "chrome/browser/ui/views/omnibox/omnibox_result_view.h"
#include "ui/base/metadata/metadata_header_macros.h"

class CruxSearchConversionPromotionView;
class CruxOmniboxPopupViewViews;

namespace views {
class Label;
}

// This will render crux specific matches such as the cruxr search conversion
// promotion.
class CruxOmniboxResultView : public OmniboxResultView {
  METADATA_HEADER(CruxOmniboxResultView, OmniboxResultView)
 public:
  using OmniboxResultView::OmniboxResultView;
  CruxOmniboxResultView(const CruxOmniboxResultView&) = delete;
  CruxOmniboxResultView& operator=(const CruxOmniboxResultView&) = delete;
  ~CruxOmniboxResultView() override;

  void OpenMatch();
  void RefreshOmniboxResult();
  CruxOmniboxPopupViewViews* GetPopupView();

  // OmniboxResultView overrides:
  void SetMatch(const AutocompleteMatch& match) override;
  void OnSelectionStateChanged() override;
  gfx::Image GetIcon() const override;
  void OnThemeChanged() override;
  void OnPaintBackground(gfx::Canvas* canvas) override;

 private:
  void ResetChildren();
  void UpdateForCruxSearchConversion();
  void HandleSelectionStateChangedForPromotionView();
#if BUILDFLAG(ENABLE_AI_CHAT)
  void UpdateForLeoMatch();
#endif

  // Crux search conversion promotion
  raw_ptr<CruxSearchConversionPromotionView> crux_search_promotion_view_ =
      nullptr;

  raw_ptr<views::Label> leo_match_label_ = nullptr;
};

#endif  // CRUX_BROWSER_UI_VIEWS_OMNIBOX_CRUX_OMNIBOX_RESULT_VIEW_H_
