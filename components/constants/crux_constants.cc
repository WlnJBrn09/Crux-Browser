/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/components/constants/crux_constants.h"

#include "crux/components/ai_chat/core/common/buildflags/buildflags.h"

#define FPL FILE_PATH_LITERAL

namespace crux {

const base::FilePath::CharType kSessionProfileDir[] = FPL("session_profiles");

#if BUILDFLAG(ENABLE_CRUX_AI_CHAT_AGENT_PROFILE)
const base::FilePath::CharType kAIChatAgentProfileDir[] =
    FPL("ai_chat_agent_profile");
#endif

}  // namespace crux
