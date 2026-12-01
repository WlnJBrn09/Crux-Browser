/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/ui/webui/psst/crux_psst_dialog_handler.h"

#include <cstddef>
#include <string>
#include <utility>
#include <vector>

#include "base/memory/weak_ptr.h"
#include "crux/browser/psst/psst_tab_web_contents_observer.h"
#include "crux/browser/psst/psst_ui_delegate_impl.h"
#include "crux/browser/ui/tabs/public/crux_tab_features.h"
#include "crux/browser/ui/webui/psst/crux_psst_dialog_ui.h"
#include "chrome/browser/ui/browser_window.h"
#include "chrome/browser/ui/tabs/public/tab_features.h"
#include "chrome/browser/ui/webui/constrained_web_dialog_ui.h"
#include "components/constrained_window/constrained_window_views.h"
#include "content/public/browser/web_contents.h"
#include "mojo/public/cpp/bindings/callback_helpers.h"

namespace psst {

namespace {

base::WeakPtr<psst::PsstTabWebContentsObserver> GetPsstTabHelperForContents(
    content::WebContents* web_contents) {
  auto* tab_interface = tabs::TabInterface::GetFromContents(web_contents);
  if (!tab_interface) {
    return nullptr;
  }

  auto* crux_tab_features =
      tabs::CruxTabFeatures::FromTabFeatures(tab_interface->GetTabFeatures());
  if (!crux_tab_features) {
    return nullptr;
  }

  auto* tab_helper = crux_tab_features->psst_web_contents_observer();
  if (!tab_helper) {
    return nullptr;
  }

  return tab_helper->AsWeakPtr();
}

base::WeakPtr<PsstUiDelegateImpl> GetPsstUIDelegate(
    base::WeakPtr<psst::PsstTabWebContentsObserver> tab_helper) {
  if (!tab_helper) {
    return nullptr;
  }

  auto* psst_ui_delegate =
      static_cast<PsstUiDelegateImpl*>(tab_helper->GetPsstUiDelegate());
  if (!psst_ui_delegate) {
    return nullptr;
  }

  return psst_ui_delegate->AsWeakPtr();
}

}  // namespace

CruxPsstDialogHandler::CruxPsstDialogHandler(
    content::WebContents* initiator_web_contents,
    CruxPsstDialogUI* dialog_ui,
    mojo::PendingReceiver<psst::mojom::PsstConsentHelper> pending_receiver,
    mojo::PendingRemote<psst::mojom::PsstConsentDialog> client_page,
    psst::mojom::PsstConsentFactory::CreatePsstConsentHandlerCallback callback)
    : dialog_ui_(dialog_ui),
      receiver_(this, std::move(pending_receiver)),
      client_page_(std::move(client_page)) {
  CHECK(dialog_ui_);
  CHECK(initiator_web_contents);
  callback = mojo::WrapCallbackWithDefaultInvokeIfNotRun(
      std::move(callback), psst::mojom::SettingCardData::New());
  psst_tab_helper_ = GetPsstTabHelperForContents(initiator_web_contents);
  if (!psst_tab_helper_) {
    return;
  }

  psst_dialog_delegate_ = GetPsstUIDelegate(psst_tab_helper_);
  if (!psst_dialog_delegate_) {
    return;
  }

  psst_dialog_delegate_->AddObserver(this);

  // Set initial dialog data
  std::move(callback).Run(psst_dialog_delegate_->GetShowDialogData());
}

CruxPsstDialogHandler::~CruxPsstDialogHandler() {
  if (psst_dialog_delegate_) {
    psst_dialog_delegate_->RemoveObserver(this);
  }
}

void CruxPsstDialogHandler::OnSetRequestStatus(
    const std::string& uid,
    const std::optional<std::string>& error) {
  if (!client_page_ || !client_page_.is_bound() ||
      !client_page_.is_connected()) {
    return;
  }
  client_page_->OnSetRequestStatus(uid, error);
}

void CruxPsstDialogHandler::OnPsstErrorsReportSent() {
  if (!client_page_ || !client_page_.is_bound() ||
      !client_page_.is_connected()) {
    return;
  }
  client_page_->OnPsstErrorsReportSent();
}

void CruxPsstDialogHandler::PerformPrivacyTuning(
    const std::vector<std::string>& perform_for_uids) {
  if (!psst_dialog_delegate_) {
    return;
  }

  psst_dialog_delegate_->OnUserAcceptedPsstSettings(perform_for_uids);
}

void CruxPsstDialogHandler::ReportFailedContent() {
  if (!psst_dialog_delegate_) {
    return;
  }

  psst_dialog_delegate_->SubmitPsstErrorsReport();
}

void CruxPsstDialogHandler::CloseDialog() {
  if (!psst_dialog_delegate_ || !dialog_ui_) {
    return;
  }

  psst_dialog_delegate_->OnDialogClose();
  psst_dialog_delegate_->RemoveObserver(this);
  dialog_ui_->Close();
}

}  // namespace psst
