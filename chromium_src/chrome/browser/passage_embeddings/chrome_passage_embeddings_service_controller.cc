/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "chrome/browser/passage_embeddings/chrome_passage_embeddings_service_controller.h"

#include "crux/components/local_ai/buildflags/buildflags.h"

#if BUILDFLAG(ENABLE_LOCAL_AI)

#include "crux/browser/history_embeddings/crux_passage_embeddings_service_controller.h"
#include "components/passage_embeddings/core/passage_embeddings_service_controller.h"

// Replaces upstream's controller, which launches a sandboxed utility process,
// with Crux's in-process instance. Routing every caller through this one
// function avoids per-factory chromium_src overrides.

namespace passage_embeddings {

PassageEmbeddingsServiceController*
GetChromePassageEmbeddingsServiceController() {
  return CruxPassageEmbeddingsServiceController::Get();
}

}  // namespace passage_embeddings

#else  // BUILDFLAG(ENABLE_LOCAL_AI)

// Fall back to upstream's implementation when local AI is compiled out
// (e.g., Crux Origin builds).
#include <chrome/browser/passage_embeddings/chrome_passage_embeddings_service_controller.cc>

#endif  // BUILDFLAG(ENABLE_LOCAL_AI)
