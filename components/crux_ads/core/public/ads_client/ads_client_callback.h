/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_PUBLIC_ADS_CLIENT_ADS_CLIENT_CALLBACK_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_PUBLIC_ADS_CLIENT_ADS_CLIENT_CALLBACK_H_

#include <optional>
#include <string>

#include "base/files/file.h"
#include "base/functional/callback.h"
#include "crux/components/crux_ads/buildflags/buildflags.h"
#include "crux/components/crux_ads/core/mojom/crux_ads.mojom-forward.h"
#include "crux/components/crux_ads/core/public/history/site_history.h"

static_assert(BUILDFLAG(ENABLE_CRUX_ADS));

// Callback types for the `AdsClient` public interface. `AdsClient` is the
// outward-facing interface that `core` calls into the browser. This header
// asserts `ENABLE_CRUX_ADS` and must not be included by always-built targets.

namespace crux_ads {

using ResultCallback = base::OnceCallback<void(bool success)>;

using LoadCallback =
    base::OnceCallback<void(const std::optional<std::string>& value)>;

using LoadResourceComponentCallback =
    base::OnceCallback<void(base::File file, bool exists)>;

using UrlRequestCallback =
    base::OnceCallback<void(const mojom::UrlResponseInfo& mojom_url_response)>;

using GetSiteHistoryCallback =
    base::OnceCallback<void(const SiteHistoryList& site_history)>;

using GetScheduledCaptchaCallback =
    base::OnceCallback<void(const std::string& captcha_id)>;

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_PUBLIC_ADS_CLIENT_ADS_CLIENT_CALLBACK_H_
