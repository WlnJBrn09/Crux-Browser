/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_UTILITY_CRUX_CONTENT_UTILITY_CLIENT_H_
#define CRUX_UTILITY_CRUX_CONTENT_UTILITY_CLIENT_H_

#include <string>

#include "chrome/utility/chrome_content_utility_client.h"
#include "mojo/public/cpp/bindings/pending_receiver.h"

class CruxContentUtilityClient : public ChromeContentUtilityClient {
 public:
  CruxContentUtilityClient();
  CruxContentUtilityClient(const CruxContentUtilityClient&) = delete;
  CruxContentUtilityClient& operator=(const CruxContentUtilityClient&) =
      delete;
  ~CruxContentUtilityClient() override;

  // ChromeContentUtilityClient overrides:
  void RegisterMainThreadServices(mojo::ServiceFactory& services) override;
};

#endif  // CRUX_UTILITY_CRUX_CONTENT_UTILITY_CLIENT_H_
