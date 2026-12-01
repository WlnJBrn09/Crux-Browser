/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/third_party/blink/renderer/core/farbling/crux_session_cache.h"
#include "third_party/blink/public/platform/web_content_settings_client.h"
#include "third_party/blink/renderer/core/dom/document.h"
#include "third_party/blink/renderer/core/frame/local_dom_window.h"
#include "third_party/blink/renderer/core/frame/local_frame.h"
#include "third_party/blink/renderer/core/workers/worker_global_scope.h"

#define CRUX_ANALYSERHANDLER_CONSTRUCTOR                                   \
  if (ExecutionContext* context = node.GetExecutionContext()) {             \
    analyser_.set_audio_farbling_helper(                                    \
        crux::CruxSessionCache::From(*context).GetAudioFarblingHelper()); \
  }

#include <third_party/blink/renderer/modules/webaudio/analyser_handler.cc>
#undef CRUX_ANALYSERHANDLER_CONSTRUCTOR
