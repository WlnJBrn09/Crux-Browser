/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_THIRD_PARTY_BLINK_RENDERER_CORE_CRUX_PAGE_GRAPH_GRAPH_ITEM_EDGE_REQUEST_EDGE_REQUEST_COMPLETE_H_
#define CRUX_THIRD_PARTY_BLINK_RENDERER_CORE_CRUX_PAGE_GRAPH_GRAPH_ITEM_EDGE_REQUEST_EDGE_REQUEST_COMPLETE_H_

#include "crux/third_party/blink/renderer/core/crux_page_graph/graph_item/edge/request/edge_request_response.h"
#include "third_party/blink/renderer/platform/wtf/casting.h"
#include "third_party/blink/renderer/platform/wtf/text/wtf_string.h"

namespace crux_page_graph {

class GraphNode;
class NodeResource;

class EdgeRequestComplete final : public EdgeRequestResponse {
 public:
  EdgeRequestComplete(GraphItemContext* context,
                      NodeResource* out_node,
                      GraphNode* in_node,
                      const InspectorId request_id,
                      const FrameId& frame_id,
                      const blink::String& resource_type,
                      const blink::String& hash);

  ~EdgeRequestComplete() override;

  const blink::String& GetResourceType() const { return resource_type_; }

  ItemName GetItemName() const override;
  ItemDesc GetItemDesc() const override;

  bool IsEdgeRequestComplete() const override;

 private:
  const blink::String resource_type_;
  const blink::String hash_;
};

}  // namespace crux_page_graph

namespace blink {

template <>
struct DowncastTraits<crux_page_graph::EdgeRequestComplete> {
  static bool AllowFrom(
      const crux_page_graph::EdgeRequestResponse& request_response_edge) {
    return request_response_edge.IsEdgeRequestComplete();
  }
  static bool AllowFrom(const crux_page_graph::EdgeRequest& request_edge) {
    return IsA<crux_page_graph::EdgeRequestComplete>(
        DynamicTo<crux_page_graph::EdgeRequestResponse>(request_edge));
  }
  static bool AllowFrom(const crux_page_graph::GraphEdge& edge) {
    return IsA<crux_page_graph::EdgeRequestComplete>(
        DynamicTo<crux_page_graph::EdgeRequest>(edge));
  }
  static bool AllowFrom(const crux_page_graph::GraphItem& graph_item) {
    return IsA<crux_page_graph::EdgeRequestComplete>(
        DynamicTo<crux_page_graph::GraphEdge>(graph_item));
  }
};

}  // namespace blink

#endif  // CRUX_THIRD_PARTY_BLINK_RENDERER_CORE_CRUX_PAGE_GRAPH_GRAPH_ITEM_EDGE_REQUEST_EDGE_REQUEST_COMPLETE_H_
