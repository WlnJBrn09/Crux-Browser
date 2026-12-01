/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_CRUX_ADS_APPLICATION_STATE_NOTIFICATION_HELPER_NOTIFICATION_HELPER_IMPL_LINUX_H_
#define CRUX_BROWSER_CRUX_ADS_APPLICATION_STATE_NOTIFICATION_HELPER_NOTIFICATION_HELPER_IMPL_LINUX_H_

#include "crux/browser/crux_ads/application_state/notification_helper/notification_helper_impl.h"

namespace crux_ads {

class NotificationHelperImplLinux final : public NotificationHelperImpl {
 public:
  NotificationHelperImplLinux(const NotificationHelperImplLinux&) = delete;
  NotificationHelperImplLinux& operator=(const NotificationHelperImplLinux&) =
      delete;

  ~NotificationHelperImplLinux() override;

 protected:
  friend class NotificationHelper;

  NotificationHelperImplLinux();

 private:
  // NotificationHelperImpl:
  bool CanShowNotifications() override;
  bool CanShowSystemNotificationsWhileBrowserIsBackgrounded() const override;

  bool ShowOnboardingNotification() override;
};

}  // namespace crux_ads

#endif  // CRUX_BROWSER_CRUX_ADS_APPLICATION_STATE_NOTIFICATION_HELPER_NOTIFICATION_HELPER_IMPL_LINUX_H_
