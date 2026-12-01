/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "base/logging.h"
#include "crux/components/crux_wallet/common/buildflags/buildflags.h"
#include "chrome/browser/ui/permission_bubble/permission_prompt.h"
#include "components/permissions/request_type.h"

#if BUILDFLAG(ENABLE_CRUX_WALLET)
#include "crux/browser/ui/views/permission_bubble/crux_wallet_permission_prompt_impl.h"
#include "chrome/browser/ui/browser_window/public/global_browser_collection.h"
#endif

#define CreatePermissionPrompt CreatePermissionPrompt_ChromiumImpl
#include <chrome/browser/ui/views/permissions/permission_prompt_factory.cc>
#undef CreatePermissionPrompt

std::unique_ptr<permissions::PermissionPrompt> CreatePermissionPrompt(
    content::WebContents* web_contents,
    permissions::PermissionPrompt::Delegate* delegate) {
#if BUILDFLAG(ENABLE_CRUX_WALLET)
  if (delegate->Requests()[0]->request_type() ==
          permissions::RequestType::kCruxEthereum ||
      delegate->Requests()[0]->request_type() ==
          permissions::RequestType::kCruxSolana ||
      delegate->Requests()[0]->request_type() ==
          permissions::RequestType::kCruxCardano ||
      delegate->Requests()[0]->request_type() ==
          permissions::RequestType::kCruxPolkadot) {
    if (!GlobalBrowserCollection::GetInstance()->FindBrowserWithTab(
            web_contents)) {
      DLOG(WARNING)
          << "Permission prompt suppressed because the WebContents is "
             "not attached to any Browser window.";
      return nullptr;
    }
    return std::make_unique<CruxWalletPermissionPromptImpl>(web_contents,
                                                             *delegate);
  }
#endif

  return CreatePermissionPrompt_ChromiumImpl(web_contents, delegate);
}
