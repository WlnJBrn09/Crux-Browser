/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_THIRD_PARTY_BLINK_RENDERER_CORE_CRUX_PAGE_GRAPH_GRAPH_ITEM_EDGE_REQUEST_EDGE_REQUEST_RESPONSE_H_
#define CRUX_THIRD_PARTY_BLINK_RENDERER_CORE_CRUX_PAGE_GRAPH_GRAPH_ITEM_EDGE_REQUEST_EDGE_REQUEST_RESPONSE_H_

#include "crux/third_party/blink/renderer/core/crux_page_graph/graph_item/edge/request/edge_request.h"
#include "third_party/blink/renderer/platform/wtf/casting.h"

namespace crux_page_graph {

class GraphNode;
class NodeResource;

class EdgeRequestResponse : public EdgeRequest {
 public:
  EdgeRequestResponse(GraphItemContext* context,
                      NodeResource* out_node,
                      GraphNode* in_node,
                      const InspectorId request_id,
                      const FrameId& frame_id,
                      const RequestStatus request_status);

  ~EdgeRequestResponse() override;

  NodeResource* GetResourceNode() const override;
  GraphNode* GetRequestingNode() const override;

  bool IsEdgeRequestResponse() const override;

  virtual bool IsEdgeRequestComplete() const;
  virtual bool IsEdgeRequestRedirect() const;
  virtual bool IsEdgeRequestError() const;
};

}  // namespace crux_page_graph

namespace blink {

template <>
struct DowncastTraits<crux_page_graph::EdgeRequestResponse> {
  static bool AllowFrom(const crux_page_graph::EdgeRequest& request_edge) {
    return request_edge.IsEdgeRequestResponse();
  }
  static bool AllowFrom(const crux_page_graph::GraphEdge& edge) {
    return IsA<crux_page_graph::EdgeRequestResponse>(
        DynamicTo<crux_page_graph::EdgeRequest>(edge));
  }
  static bool AllowFrom(const crux_page_graph::GraphItem& graph_item) {
    return IsA<crux_page_graph::EdgeRequestResponse>(
        DynamicTo<crux_page_graph::GraphEdge>(graph_item));
  }
};

}  // namespace blink

#endif  // CRUX_THIRD_PARTY_BLINK_RENDERER_CORE_CRUX_PAGE_GRAPH_GRAPH_ITEM_EDGE_REQUEST_EDGE_REQUEST_RESPONSE_H_
