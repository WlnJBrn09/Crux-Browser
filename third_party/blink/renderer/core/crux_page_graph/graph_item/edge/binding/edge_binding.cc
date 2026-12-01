/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/third_party/blink/renderer/core/crux_page_graph/graph_item/edge/binding/edge_binding.h"

#include "crux/third_party/blink/renderer/core/crux_page_graph/graph_item/node/binding/node_binding.h"
#include "crux/third_party/blink/renderer/core/crux_page_graph/graph_item/node/binding/node_binding_event.h"

namespace crux_page_graph {

EdgeBinding::EdgeBinding(GraphItemContext* context,
                         NodeBindingEvent* out_node,
                         NodeBinding* in_node)
    : GraphEdge(context, out_node, in_node) {}

EdgeBinding::~EdgeBinding() = default;

ItemName EdgeBinding::GetItemName() const {
  return "binding";
}

bool EdgeBinding::IsEdgeBinding() const {
  return true;
}

}  // namespace crux_page_graph
