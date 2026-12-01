// Copyright (c) 2022 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// you can obtain one at http://mozilla.org/MPL/2.0/.

#ifndef CRUX_BROWSER_UI_WEBUI_PRIVATE_NEW_TAB_PAGE_CRUX_PRIVATE_NEW_TAB_PAGE_HANDLER_H_
#define CRUX_BROWSER_UI_WEBUI_PRIVATE_NEW_TAB_PAGE_CRUX_PRIVATE_NEW_TAB_PAGE_HANDLER_H_

#include <stdint.h>

#include <memory>
#include <string>

#include "base/scoped_observation.h"
#include "base/timer/timer.h"
#include "crux/components/crux_private_new_tab_ui/common/crux_private_new_tab.mojom.h"
#include "crux/components/tor/buildflags/buildflags.h"
#include "crux/components/tor/tor_launcher_observer.h"
#include "mojo/public/cpp/bindings/pending_receiver.h"
#include "mojo/public/cpp/bindings/pending_remote.h"
#include "mojo/public/cpp/bindings/receiver.h"
#include "mojo/public/cpp/bindings/remote.h"

class Profile;

namespace content {
class WebContents;
}  // namespace content

#if BUILDFLAG(ENABLE_TOR)
class TorLauncherFactory;
#endif

class CruxPrivateNewTabPageHandler
    : public crux_private_new_tab::mojom::PageHandler,
      public TorLauncherObserver {
 public:
  // Synchronous reads of what the page needs for its first paint, passed as
  // load time data so it can render without waiting on mojo round trips.
  static bool IsDisclaimerDismissed(Profile* profile);
  // Whether a Tor window can't be opened from `profile`: Tor disabled by the
  // user or policy, guest profiles, and incognito disabled or forced.
  static bool IsTorDisabled(Profile* profile);
  static bool IsTorConnected();

  CruxPrivateNewTabPageHandler(
      Profile* profile,
      content::WebContents* web_contents,
      mojo::PendingReceiver<crux_private_new_tab::mojom::PageHandler>
          receiver);

  CruxPrivateNewTabPageHandler(const CruxPrivateNewTabPageHandler&) = delete;
  CruxPrivateNewTabPageHandler& operator=(
      const CruxPrivateNewTabPageHandler&) = delete;

  ~CruxPrivateNewTabPageHandler() override;

  // crux_private_new_tab::mojom::PageHandler overrides:
  void SetClientPage(
      mojo::PendingRemote<crux_private_new_tab::mojom::PrivateTabPage> page)
      override;
  void SetDisclaimerDismissed(bool dismissed) override;
  void GetIsTorConnected(GetIsTorConnectedCallback callback) override;
  void GoToCruxSearch(const std::string& input, bool open_new_tab) override;
  void GoToCruxSupport() override;

 private:
  // TorLauncherObserver overrides:
  void OnTorCircuitEstablished(bool result) override;
  void OnTorInitializing(const std::string& percentage,
                         const std::string& message) override;

  void OnTorCircuitTimer(crux_private_new_tab::mojom::ConnectionStatus status);

  // Handle back to the page by which we can pass results.
  mojo::Remote<crux_private_new_tab::mojom::PrivateTabPage> page_;

  // The Profile* handed to us in our constructor.
  raw_ptr<Profile> profile_;

  raw_ptr<content::WebContents> web_contents_ = nullptr;

#if BUILDFLAG(ENABLE_TOR)
  raw_ptr<TorLauncherFactory> tor_launcher_factory_ = nullptr;
#endif
  // Timer for detecting a Tor connection failuer. It starts at each connection
  // event and shots when the time between events exceeds kStuckPeriod seconds.
  base::OneShotTimer stuck_timer_;

  mojo::Receiver<crux_private_new_tab::mojom::PageHandler> receiver_;
};

#endif  // CRUX_BROWSER_UI_WEBUI_PRIVATE_NEW_TAB_PAGE_CRUX_PRIVATE_NEW_TAB_PAGE_HANDLER_H_
