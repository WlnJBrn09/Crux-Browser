/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/third_party/blink/renderer/core/crux_page_graph/graph_item/edge/edge_document.h"

#include "crux/third_party/blink/renderer/core/crux_page_graph/graph_item/edge/graph_edge.h"
#include "crux/third_party/blink/renderer/core/crux_page_graph/graph_item/node/html/node_html.h"
#include "crux/third_party/blink/renderer/core/crux_page_graph/graph_item/node/html/node_html_element.h"

namespace crux_page_graph {

EdgeDocument::EdgeDocument(GraphItemContext* context,
                           GraphNode* out_node,
                           GraphNode* in_node)
    : GraphEdge(context, out_node, in_node) {}

EdgeDocument::~EdgeDocument() = default;

ItemName EdgeDocument::GetItemName() const {
  return "document";
}

bool EdgeDocument::IsEdgeDocument() const {
  return true;
}

}  // namespace crux_page_graph
