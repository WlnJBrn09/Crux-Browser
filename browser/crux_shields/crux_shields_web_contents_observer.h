/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_CRUX_SHIELDS_CRUX_SHIELDS_WEB_CONTENTS_OBSERVER_H_
#define CRUX_BROWSER_CRUX_SHIELDS_CRUX_SHIELDS_WEB_CONTENTS_OBSERVER_H_

#include <map>
#include <set>
#include <string>
#include <vector>

#include "base/containers/flat_map.h"
#include "base/synchronization/lock.h"
#include "crux/components/crux_shields/core/common/crux_shields.mojom.h"
#include "components/content_settings/core/common/content_settings_types.h"
#include "content/public/browser/render_frame_host_receiver_set.h"
#include "content/public/browser/web_contents_observer.h"
#include "content/public/browser/web_contents_user_data.h"

namespace content {
class WebContents;
}

class PrefRegistrySimple;

namespace crux_shields {

class CruxShieldsWebContentsObserver
    : public content::WebContentsObserver,
      public content::WebContentsUserData<CruxShieldsWebContentsObserver>,
      public crux_shields::mojom::CruxShieldsHost {
 public:
  explicit CruxShieldsWebContentsObserver(content::WebContents*);
  CruxShieldsWebContentsObserver(const CruxShieldsWebContentsObserver&) =
      delete;
  CruxShieldsWebContentsObserver& operator=(
      const CruxShieldsWebContentsObserver&) = delete;
  ~CruxShieldsWebContentsObserver() override;

  static void BindCruxShieldsHost(
      mojo::PendingAssociatedReceiver<crux_shields::mojom::CruxShieldsHost>
          receiver,
      content::RenderFrameHost* rfh);

  static void RegisterProfilePrefs(PrefRegistrySimple* registry);
  static void DispatchBlockedEventForWebContents(
      const std::string& block_type,
      const std::string& subresource,
      content::WebContents* web_contents);
  static void DispatchAllowedOnceEventForWebContents(
      const std::string& block_type,
      const std::string& subresource,
      content::WebContents* web_contents);
  static void DispatchWebcompatFeatureInvokedForWebContents(
      ContentSettingsType webcompat_content_settings,
      content::WebContents* web_contents);
  static void DispatchBlockedEvent(
      const GURL& request_url,
      content::GlobalRenderFrameHostToken render_frame_token,
      const std::string& block_type);
  void AllowScriptsOnce(const std::vector<std::string>& origins);
  void BlockAllowedScripts(const std::vector<std::string>& origins);
  bool IsBlockedSubresource(const std::string& subresource);
  void AddBlockedSubresource(const std::string& subresource);

 protected:
  // content::WebContentsObserver overrides.
  void ReadyToCommitNavigation(
      content::NavigationHandle* navigation_handle) override;

  // crux_shields::mojom::CruxShieldsHost.
  void OnJavaScriptBlocked(const std::u16string& details) override;
  void OnJavaScriptAllowedOnce(const std::u16string& details) override;
  void OnWebcompatFeatureInvoked(
      ContentSettingsType webcompat_settings_type) override;

 private:
  friend class content::WebContentsUserData<CruxShieldsWebContentsObserver>;
  friend class CruxShieldsWebContentsObserverBrowserTest;

  // Allows indicating a implementor of crux_shields::mojom::CruxShieldsHost
  // other than this own class, for testing purposes only.
  static void SetReceiverImplForTesting(CruxShieldsWebContentsObserver* impl);

  // Only used from the BindCruxShieldsHost() static method, useful to bind
  // the mojo receiver of crux_shields::mojom::CruxShieldsHost to a
  // different implementor when needed, for testing purposes.
  void BindReceiver(mojo::PendingAssociatedReceiver<
                        crux_shields::mojom::CruxShieldsHost> receiver,
                    content::RenderFrameHost* rfh);

  // Sends the current shields settings to the renderer process bound to the
  // given |navigation_handle|.
  void SendShieldsSettings(content::NavigationHandle* navigation_handle);

  std::vector<std::string> allowed_scripts_;
  // We keep a set of the current page's blocked URLs in case the page
  // continually tries to load the same blocked URLs.
  std::set<std::string> blocked_url_paths_;

  content::RenderFrameHostReceiverSet<crux_shields::mojom::CruxShieldsHost>
      receivers_;

  WEB_CONTENTS_USER_DATA_KEY_DECL();
};

}  // namespace crux_shields

#endif  // CRUX_BROWSER_CRUX_SHIELDS_CRUX_SHIELDS_WEB_CONTENTS_OBSERVER_H_
