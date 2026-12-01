/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_VIEWS_OMNIBOX_CRUX_OMNIBOX_VIEW_VIEWS_H_
#define CRUX_BROWSER_UI_VIEWS_OMNIBOX_CRUX_OMNIBOX_VIEW_VIEWS_H_

#include <optional>

#include "base/functional/callback_forward.h"
#include "base/gtest_prod_util.h"
#include "base/memory/weak_ptr.h"
#include "chrome/browser/ui/views/omnibox/omnibox_view_views.h"
#include "ui/base/metadata/metadata_header_macros.h"

class GURL;

class CruxOmniboxViewViews : public OmniboxViewViews {
  METADATA_HEADER(CruxOmniboxViewViews, OmniboxViewViews)

 public:
  CruxOmniboxViewViews(bool popup_window_mode,
                        OmniboxController* controller,
                        LocationBarView* location_bar_view,
                        const gfx::FontList& font_list);

  CruxOmniboxViewViews(const CruxOmniboxViewViews&) = delete;
  CruxOmniboxViewViews& operator=(const CruxOmniboxViewViews&) = delete;
  ~CruxOmniboxViewViews() override;

  bool SelectedTextIsURL();

 protected:
  std::optional<GURL> GetURLToCopy();
  void CopySanitizedURL(const GURL& url);
#if BUILDFLAG(IS_WIN)
  // View overrides:
  bool AcceleratorPressed(const ui::Accelerator& accelerator) override;
#endif  // BUILDFLAG(IS_WIN)
  bool GetAcceleratorForCommandId(int command_id,
                                  ui::Accelerator* accelerator) const override;

  // ui::views::Textfield
#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_MAC)
  void ExecuteTextEditCommand(ui::TextEditCommand command) override;
#endif
  void ExecuteCommand(int command_id, int event_flags) override;

  // ui::views::TextfieldController:
  void UpdateContextMenu(ui::SimpleMenuModel* menu_contents) override;

 private:
  FRIEND_TEST_ALL_PREFIXES(CruxOmniboxViewViewsTest, PasteAndSearchTest);

  void GetClipboardTextForPasteAndSearch(
      base::OnceCallback<void(std::u16string)> callback);
  void OnClipboardTextForPasteAndSearchRetrieved(int command_id,
                                                 int event_flags,
                                                 std::u16string clipboard_text);

  base::WeakPtrFactory<CruxOmniboxViewViews> weak_factory_{this};
};

#endif  // CRUX_BROWSER_UI_VIEWS_OMNIBOX_CRUX_OMNIBOX_VIEW_VIEWS_H_
