/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_THIRD_PARTY_BLINK_RENDERER_CORE_CRUX_PAGE_GRAPH_GRAPH_ITEM_EDGE_JS_EDGE_JS_CALL_H_
#define CRUX_THIRD_PARTY_BLINK_RENDERER_CORE_CRUX_PAGE_GRAPH_GRAPH_ITEM_EDGE_JS_EDGE_JS_CALL_H_

#include <string>

#include "crux/third_party/blink/renderer/core/crux_page_graph/blink_probe_types.h"
#include "crux/third_party/blink/renderer/core/crux_page_graph/graph_item/edge/js/edge_js.h"

namespace crux_page_graph {

class NodeScript;
class NodeJS;

class EdgeJSCall final : public EdgeJS {
 public:
  EdgeJSCall(GraphItemContext* context,
             NodeScript* out_node,
             NodeJS* in_node,
             const FrameId& frame_id,
             const blink::PageGraphValues& arguments,
             const int script_position);

  ~EdgeJSCall() override;

  const MethodName& GetMethodName() const override;

  const std::string& GetArguments() const { return arguments_; }

  int GetScriptPosition() const { return script_position_; }

  ItemName GetItemName() const override;
  ItemDesc GetItemDesc() const override;

  void AddGraphMLAttributes(xmlDocPtr doc,
                            xmlNodePtr parent_node) const override;

  bool IsEdgeJSCall() const override;

 private:
  const std::string arguments_;
  const int script_position_;
};

}  // namespace crux_page_graph

namespace blink {

template <>
struct DowncastTraits<crux_page_graph::EdgeJSCall> {
  static bool AllowFrom(const crux_page_graph::EdgeJS& edge) {
    return edge.IsEdgeJSCall();
  }
  static bool AllowFrom(const crux_page_graph::GraphEdge& edge) {
    return IsA<crux_page_graph::EdgeJSCall>(
        DynamicTo<crux_page_graph::EdgeJS>(edge));
  }
  static bool AllowFrom(const crux_page_graph::GraphItem& graph_item) {
    return IsA<crux_page_graph::EdgeJSCall>(
        DynamicTo<crux_page_graph::GraphEdge>(graph_item));
  }
};

}  // namespace blink

#endif  // CRUX_THIRD_PARTY_BLINK_RENDERER_CORE_CRUX_PAGE_GRAPH_GRAPH_ITEM_EDGE_JS_EDGE_JS_CALL_H_
