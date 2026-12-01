/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ACCOUNT_CONFIRMATIONS_PAYLOAD_CONFIRMATION_PAYLOAD_JSON_WRITER_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ACCOUNT_CONFIRMATIONS_PAYLOAD_CONFIRMATION_PAYLOAD_JSON_WRITER_H_

#include <string>

namespace crux_ads {

struct ConfirmationInfo;

namespace json::writer {

std::string WriteConfirmationPayload(const ConfirmationInfo& confirmation);

}  // namespace json::writer

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ACCOUNT_CONFIRMATIONS_PAYLOAD_CONFIRMATION_PAYLOAD_JSON_WRITER_H_
