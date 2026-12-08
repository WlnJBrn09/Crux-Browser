// Copyright (c) 2026 The Crux Browser Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.
#include "crux/browser/ui/views/autofill/personal_details_dialog.h"

#include <array>
#include <memory>
#include <utility>

#include "base/functional/bind.h"
#include "base/functional/callback_helpers.h"
#include "base/memory/weak_ptr.h"
#include "base/strings/utf_string_conversions.h"
#include "base/values.h"
#include "chrome/browser/browser_process.h"
#include "chrome/browser/platform_util.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/browser/ui/browser_window.h"
#include "chrome/browser/ui/browser_window/public/browser_window_interface.h"
#include "chrome/browser/ui/tabs/tab_strip_model.h"
#include "chrome/common/chrome_isolated_world_ids.h"
#include "components/os_crypt/async/browser/os_crypt_async.h"
#include "components/os_crypt/async/common/encryptor.h"
#include "components/prefs/pref_service.h"
#include "content/public/browser/render_frame_host.h"
#include "content/public/browser/weak_document_ptr.h"
#include "content/public/browser/web_contents.h"
#include "crux/browser/autofill/personal_details.h"
#include "crux/components/constants/pref_names.h"
#include "crux/grit/crux_generated_resources.h"
#include "net/base/url_util.h"
#include "ui/base/l10n/l10n_util.h"
#include "ui/base/mojom/dialog_button.mojom.h"
#include "ui/base/mojom/ui_base_types.mojom-shared.h"
#include "ui/strings/grit/ui_strings.h"
#include "ui/views/accessibility/view_accessibility.h"
#include "ui/views/controls/button/md_text_button.h"
#include "ui/views/controls/label.h"
#include "ui/views/controls/scroll_view.h"
#include "ui/views/controls/textfield/textfield.h"
#include "ui/views/controls/textfield/textfield_controller.h"
#include "ui/views/layout/box_layout.h"
#include "ui/views/window/dialog_delegate.h"

namespace crux {
namespace {
struct DetailField {
  const char* key;
  int label;
};
constexpr auto kFields = std::to_array<DetailField>({
    {"name", IDS_CRUX_DETAILS_NAME},
    {"dob", IDS_CRUX_DETAILS_DOB},
    {"address1", IDS_CRUX_DETAILS_ADDRESS1},
    {"address2", IDS_CRUX_DETAILS_ADDRESS2},
    {"city", IDS_CRUX_DETAILS_CITY},
    {"region", IDS_CRUX_DETAILS_REGION},
    {"postal", IDS_CRUX_DETAILS_POSTAL},
    {"country", IDS_CRUX_DETAILS_COUNTRY},
    {"phones", IDS_CRUX_DETAILS_PHONES},
    {"emails", IDS_CRUX_DETAILS_EMAILS},
});
constexpr int kErrorLabelId = 100;

class PersonalDetailsDialog : public views::DialogDelegate,
                              public views::TextfieldController {
 public:
  PersonalDetailsDialog(base::WeakPtr<BrowserWindowInterface> browser,
                        scoped_refptr<os_crypt_async::Encryptor> encryptor,
                        std::optional<base::DictValue> details)
      : browser_(browser),
        encryptor_(std::move(encryptor)),
        details_(details ? std::move(*details) : base::DictValue()) {
    SetModalType(ui::mojom::ModalType::kWindow);
    SetTitle(l10n_util::GetStringUTF16(IDS_CRUX_PERSONAL_DETAILS));
    auto contents = std::make_unique<views::View>();
    contents->SetLayoutManager(std::make_unique<views::BoxLayout>(
        views::BoxLayout::Orientation::kVertical, gfx::Insets(20), 6));
    const bool available =
        details.has_value() && encryptor_->IsEncryptionAvailable();
    auto* note = contents->AddChildView(std::make_unique<views::Label>(
        l10n_util::GetStringUTF16(available ? IDS_CRUX_DETAILS_LOCAL_NOTE
                                            : IDS_CRUX_DETAILS_LOCKED)));
    note->SetMultiLine(true);
    note->SetHorizontalAlignment(gfx::ALIGN_LEFT);
    note->SetPreferredSize(gfx::Size(440, available ? 72 : 90));
    if (available) {
      for (size_t i = 0; i < std::size(kFields); ++i) {
        const auto& field = kFields[i];
        const auto label = l10n_util::GetStringUTF16(field.label);
        auto* caption =
            contents->AddChildView(std::make_unique<views::Label>(label));
        caption->SetHorizontalAlignment(gfx::ALIGN_LEFT);
        auto* input =
            contents->AddChildView(std::make_unique<views::Textfield>());
        input->SetID(static_cast<int>(i) + 1);
        input->GetViewAccessibility().SetName(label);
        if (const auto* value = details_.FindString(field.key)) {
          input->SetText(base::UTF8ToUTF16(*value));
        }
        input->SetController(this);
        input->SetPreferredSize(gfx::Size(440, 32));
      }
      auto* error = contents->AddChildView(std::make_unique<views::Label>());
      error->SetID(kErrorLabelId);
      error->SetMultiLine(true);
      error->SetHorizontalAlignment(gfx::ALIGN_LEFT);
      SetButtonLabel(
          ui::mojom::DialogButton::kOk,
          l10n_util::GetStringUTF16(IDS_WORKSPACE_SAVE_DIALOG_SAVE_BUTTON));
      SetAcceptCallbackWithClose(base::BindRepeating(
          &PersonalDetailsDialog::Save, base::Unretained(this)));
      SetExtraView(std::make_unique<views::MdTextButton>(
          base::BindRepeating(&PersonalDetailsDialog::Delete,
                              base::Unretained(this)),
          l10n_util::GetStringUTF16(IDS_CRUX_DETAILS_DELETE)));
    } else {
      SetButtons(static_cast<int>(ui::mojom::DialogButton::kCancel));
    }
    auto scroll = std::make_unique<views::ScrollView>();
    scroll->SetContents(std::move(contents));
    scroll->ClipHeightTo(120, 600);
    SetContentsView(std::move(scroll));
  }

 private:
  void Delete() {
    if (browser_) {
      browser_->GetProfile()->GetPrefs()->ClearPref(kLocalAutofillDetails);
    }
    GetWidget()->Close();
  }
  void ContentsChanged(views::Textfield* sender,
                       const std::u16string& text) override {
    const int index = sender->GetID() - 1;
    details_.Set(kFields.at(static_cast<size_t>(index)).key,
                 base::UTF16ToUTF8(text));
  }
  bool Save() {
    if (!browser_) {
      return true;
    }
    if (SavePersonalDetails(*browser_->GetProfile()->GetPrefs(), *encryptor_,
                            details_)) {
      return true;
    }
    auto* error = views::AsViewClass<views::Label>(
        GetContentsView()->GetViewByID(kErrorLabelId));
    error->SetText(l10n_util::GetStringUTF16(IDS_CRUX_DETAILS_SAVE_ERROR));
    return false;
  }
  base::WeakPtr<BrowserWindowInterface> browser_;
  scoped_refptr<os_crypt_async::Encryptor> encryptor_;
  base::DictValue details_;
};
}  // namespace

void ShowPersonalDetails(BrowserWindowInterface* browser, bool fill_form) {
  if (browser->GetProfile()->IsOffTheRecord()) {
    return;
  }
  content::WeakDocumentPtr document;
  if (fill_form) {
    auto* contents = browser->GetTabStripModel()->GetActiveWebContents();
    auto* frame = contents ? contents->GetFocusedFrame() : nullptr;
    if (!frame && contents) {
      frame = contents->GetPrimaryMainFrame();
    }
    if (frame) {
      const auto& url = frame->GetLastCommittedURL();
      if (frame->GetLastCommittedOrigin().IsSameOriginWith(
              contents->GetPrimaryMainFrame()->GetLastCommittedOrigin()) &&
          (url.SchemeIsCryptographic() || url.SchemeIsFile() ||
           net::IsLocalhost(url))) {
        document = frame->GetWeakDocumentPtr();
      }
    }
  }
  g_browser_process->os_crypt_async()->GetInstance(base::BindOnce(
      [](base::WeakPtr<BrowserWindowInterface> browser, bool fill_form,
         content::WeakDocumentPtr document,
         scoped_refptr<os_crypt_async::Encryptor> encryptor) {
        if (!browser) {
          return;
        }
        auto details =
            LoadPersonalDetails(*browser->GetProfile()->GetPrefs(), *encryptor);
        auto* frame = document.AsRenderFrameHostIfValid();
        if (fill_form && frame && details && !details->empty()) {
          frame->ExecuteJavaScriptInIsolatedWorld(
              PersonalDetailsFillScript(*details), base::NullCallback(),
              ISOLATED_WORLD_ID_CRUX_INTERNAL);
          return;
        }
        auto dialog = std::make_unique<PersonalDetailsDialog>(
            browser, std::move(encryptor), std::move(details));
        views::DialogDelegate::CreateDialogWidget(
            std::move(dialog), gfx::NativeWindow(),
            platform_util::GetViewForWindow(
                BrowserWindow::FromBrowser(browser.get())->GetNativeWindow()))
            ->Show();
      },
      browser->GetWeakPtr(), fill_form, std::move(document)));
}
}  // namespace crux
