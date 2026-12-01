// Copyright (c) 2021 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.
#ifndef CRUX_COMPONENTS_CRUX_NEWS_BROWSER_NETWORK_H_
#define CRUX_COMPONENTS_CRUX_NEWS_BROWSER_NETWORK_H_

#include "base/time/time.h"
#include "net/traffic_annotation/network_traffic_annotation.h"

namespace crux_news {

base::TimeDelta GetDefaultRequestTimeout();
net::NetworkTrafficAnnotationTag GetNetworkTrafficAnnotationTag();

}  // namespace crux_news

#endif  // CRUX_COMPONENTS_CRUX_NEWS_BROWSER_NETWORK_H_
