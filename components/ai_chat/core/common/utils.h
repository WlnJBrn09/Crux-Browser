/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_AI_CHAT_CORE_COMMON_UTILS_H_
#define CRUX_COMPONENTS_AI_CHAT_CORE_COMMON_UTILS_H_

#include "base/component_export.h"

class GURL;

namespace ai_chat {

COMPONENT_EXPORT(AI_CHAT_COMMON)
bool IsCruxSearchURL(const GURL& url);

COMPONENT_EXPORT(AI_CHAT_COMMON)
bool IsOpenAIChatButtonFromCruxSearchURL(const GURL& url);

}  // namespace ai_chat

#endif  // CRUX_COMPONENTS_AI_CHAT_CORE_COMMON_UTILS_H_
