// Copyright (c) 2026 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef CRUX_BROWSER_CRUX_NEWS_CRUX_NEWS_CONTROLLER_DELEGATE_IMPL_H_
#define CRUX_BROWSER_CRUX_NEWS_CRUX_NEWS_CONTROLLER_DELEGATE_IMPL_H_

#include "base/memory/raw_ref.h"
#include "crux/components/crux_news/browser/crux_news_controller.h"

class Profile;

namespace crux_news {

// Browser-layer implementation of CruxNewsController::Delegate. Lives here
// rather than in components/ because opening browser UI requires
// //chrome/browser/ui.
class CruxNewsControllerDelegateImpl : public CruxNewsController::Delegate {
 public:
  explicit CruxNewsControllerDelegateImpl(Profile* profile);
  ~CruxNewsControllerDelegateImpl() override;

  CruxNewsControllerDelegateImpl(const CruxNewsControllerDelegateImpl&) =
      delete;
  CruxNewsControllerDelegateImpl& operator=(
      const CruxNewsControllerDelegateImpl&) = delete;

  // CruxNewsController::Delegate:
  void OpenSettings() override;
  void CloseUI() override;

 private:
  const raw_ref<Profile> profile_;
};

}  // namespace crux_news

#endif  // CRUX_BROWSER_CRUX_NEWS_CRUX_NEWS_CONTROLLER_DELEGATE_IMPL_H_
