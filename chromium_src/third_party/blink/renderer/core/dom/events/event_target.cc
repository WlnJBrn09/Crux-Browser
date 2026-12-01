/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "third_party/blink/renderer/core/dom/events/event_target.h"
#include "crux/components/crux_page_graph/common/buildflags.h"
#include "third_party/blink/renderer/core/probe/core_probes.h"

#define CRUX_EVENT_TARGET_ADD_EVENT_LISTENER_INTERNAL             \
  IF_BUILDFLAG(ENABLE_CRUX_PAGE_GRAPH, {                          \
    probe::RegisterPageGraphEventListenerAdd(this, event_type,     \
                                             registered_listener); \
  })

#define CRUX_EVENT_TARGET_REMOVE_EVENT_LISTENER_INTERNAL             \
  IF_BUILDFLAG(ENABLE_CRUX_PAGE_GRAPH, {                             \
    probe::RegisterPageGraphEventListenerRemove(this, event_type,     \
                                                registered_listener); \
  })

#define SetAttributeEventListener SetAttributeEventListener_ChromiumImpl

#include <third_party/blink/renderer/core/dom/events/event_target.cc>

#undef SetAttributeEventListener
#undef CRUX_EVENT_TARGET_REMOVE_EVENT_LISTENER_INTERNAL
#undef CRUX_EVENT_TARGET_ADD_EVENT_LISTENER_INTERNAL

namespace blink {

bool EventTarget::SetAttributeEventListener(const AtomicString& event_type,
                                            EventListener* listener) {
#if BUILDFLAG(ENABLE_CRUX_PAGE_GRAPH)
  if (listener && CoreProbeSink::HasAgentsGlobal(CoreProbeSink::kPageGraph)) {
    if (RegisteredEventListener* registered_listener =
            GetAttributeRegisteredEventListener(event_type)) {
      probe::RegisterPageGraphEventListenerRemove(this, event_type,
                                                  registered_listener);
      registered_listener->SetId(RegisteredEventListener::GenerateId());
      probe::RegisterPageGraphEventListenerAdd(this, event_type,
                                               registered_listener);
    }
  }
#endif
  return EventTarget::SetAttributeEventListener_ChromiumImpl(event_type,
                                                             listener);
}

}  // namespace blink
