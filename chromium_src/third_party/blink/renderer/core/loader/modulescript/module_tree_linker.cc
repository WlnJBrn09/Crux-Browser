/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_page_graph/common/buildflags.h"
#include "third_party/blink/renderer/core/probe/core_probes.h"

#define CRUX_MODULE_TREE_LINKER_FETCH_DESCENDANTS                        \
  IF_BUILDFLAG(ENABLE_CRUX_PAGE_GRAPH, {                                 \
    if (CoreProbeSink::HasAgentsGlobal(CoreProbeSink::kPageGraph)) {      \
      options.SetDOMNodeId(module_script->FetchOptions().GetDOMNodeId()); \
      v8::Local<v8::Module> record = result_->V8Module();                 \
      if (record->IsSourceTextModule()) {                                 \
        options.SetParentScriptId(record->ScriptId());                    \
      }                                                                   \
    }                                                                     \
  })

#include <third_party/blink/renderer/core/loader/modulescript/module_tree_linker.cc>

#undef CRUX_MODULE_TREE_LINKER_FETCH_DESCENDANTS
