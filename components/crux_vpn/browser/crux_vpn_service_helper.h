/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_VPN_BROWSER_CRUX_VPN_SERVICE_HELPER_H_
#define CRUX_COMPONENTS_CRUX_VPN_BROWSER_CRUX_VPN_SERVICE_HELPER_H_

#include <memory>
#include <optional>
#include <string>

#include "crux/components/crux_vpn/common/mojom/crux_vpn.mojom.h"

class PrefService;

namespace base {
class DictValue;
class Time;
}  // namespace base

namespace crux_vpn {
// False if subscription is expired.
bool IsValidCredentialSummary(const base::DictValue& summary);
bool IsValidCredentialSummaryButNeedActivation(const base::DictValue& summary);
bool HasSubscriberCredential(PrefService* local_prefs);
std::string GetSubscriberCredential(PrefService* local_prefs);
std::optional<base::Time> GetExpirationTime(PrefService* local_prefs);
void SetSubscriberCredential(PrefService* local_prefs,
                             const std::string& subscriber_credential,
                             const base::Time& expiration_time);
void SetSkusCredential(PrefService* local_prefs,
                       const std::string& skus_credential,
                       const base::Time& expiration_time);
void SetSkusCredentialFetchingRetried(PrefService* local_prefs, bool retried);
bool IsRetriedSkusCredential(PrefService* local_prefs);
base::Time GetExpirationTimeForSkusCredential(PrefService* local_prefs);
bool HasValidSubscriberCredential(PrefService* local_prefs);
std::string GetSubscriberCredential(PrefService* local_prefs);
bool HasValidSkusCredential(PrefService* local_prefs);
std::string GetSkusCredential(PrefService* local_prefs);

}  // namespace crux_vpn

#endif  // CRUX_COMPONENTS_CRUX_VPN_BROWSER_CRUX_VPN_SERVICE_HELPER_H_
