/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_page_graph/common/buildflags.h"
#include "third_party/blink/renderer/core/probe/core_probes.h"

#define CRUX_MODULE_SCRIPT_LOADER_FETCH_INTERNAL                    \
  IF_BUILDFLAG(ENABLE_CRUX_PAGE_GRAPH, {                            \
    if (CoreProbeSink::HasAgentsGlobal(CoreProbeSink::kPageGraph)) { \
      options.initiator_info.dom_node_id =                           \
          module_request.Options().GetDOMNodeId();                   \
      options.initiator_info.parent_script_id =                      \
          module_request.Options().GetParentScriptId();              \
    }                                                                \
  })

#include <third_party/blink/renderer/core/loader/modulescript/module_script_loader.cc>

#undef CRUX_MODULE_SCRIPT_LOADER_FETCH_INTERNAL
