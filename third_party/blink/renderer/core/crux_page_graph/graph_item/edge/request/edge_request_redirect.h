/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_THIRD_PARTY_BLINK_RENDERER_CORE_CRUX_PAGE_GRAPH_GRAPH_ITEM_EDGE_REQUEST_EDGE_REQUEST_REDIRECT_H_
#define CRUX_THIRD_PARTY_BLINK_RENDERER_CORE_CRUX_PAGE_GRAPH_GRAPH_ITEM_EDGE_REQUEST_EDGE_REQUEST_REDIRECT_H_

#include "crux/third_party/blink/renderer/core/crux_page_graph/graph_item/edge/request/edge_request_response.h"
#include "third_party/blink/renderer/platform/wtf/casting.h"

namespace crux_page_graph {

class NodeResource;

class EdgeRequestRedirect final : public EdgeRequestResponse {
 public:
  EdgeRequestRedirect(GraphItemContext* context,
                      NodeResource* out_node,
                      NodeResource* in_node,
                      const InspectorId request_id,
                      const FrameId& frame_id);
  ~EdgeRequestRedirect() override;

  ItemName GetItemName() const override;

  bool IsEdgeRequestRedirect() const override;
};

}  // namespace crux_page_graph

namespace blink {

template <>
struct DowncastTraits<crux_page_graph::EdgeRequestRedirect> {
  static bool AllowFrom(
      const crux_page_graph::EdgeRequestResponse& request_response_edge) {
    return request_response_edge.IsEdgeRequestRedirect();
  }
  static bool AllowFrom(const crux_page_graph::EdgeRequest& request_edge) {
    return IsA<crux_page_graph::EdgeRequestRedirect>(
        DynamicTo<crux_page_graph::EdgeRequestResponse>(request_edge));
  }
  static bool AllowFrom(const crux_page_graph::GraphEdge& edge) {
    return IsA<crux_page_graph::EdgeRequestRedirect>(
        DynamicTo<crux_page_graph::EdgeRequest>(edge));
  }
  static bool AllowFrom(const crux_page_graph::GraphItem& graph_item) {
    return IsA<crux_page_graph::EdgeRequestRedirect>(
        DynamicTo<crux_page_graph::GraphEdge>(graph_item));
  }
};

}  // namespace blink

#endif  // CRUX_THIRD_PARTY_BLINK_RENDERER_CORE_CRUX_PAGE_GRAPH_GRAPH_ITEM_EDGE_REQUEST_EDGE_REQUEST_REDIRECT_H_
