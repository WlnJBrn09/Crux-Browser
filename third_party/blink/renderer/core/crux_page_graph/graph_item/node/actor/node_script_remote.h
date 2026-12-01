// Copyright (c) 2024 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef CRUX_THIRD_PARTY_BLINK_RENDERER_CORE_CRUX_PAGE_GRAPH_GRAPH_ITEM_NODE_ACTOR_NODE_SCRIPT_REMOTE_H_
#define CRUX_THIRD_PARTY_BLINK_RENDERER_CORE_CRUX_PAGE_GRAPH_GRAPH_ITEM_NODE_ACTOR_NODE_SCRIPT_REMOTE_H_

#include "crux/third_party/blink/renderer/core/crux_page_graph/graph_item/node/actor/node_script.h"
#include "third_party/blink/renderer/platform/wtf/casting.h"
#include "third_party/blink/renderer/platform/wtf/text/wtf_string.h"

namespace crux_page_graph {

class NodeScriptRemote : public NodeScript {
 public:
  NodeScriptRemote(GraphItemContext* context, const ScriptId script_id);
  ~NodeScriptRemote() override;

  ItemName GetItemName() const override;

  bool IsNodeScriptRemote() const override;
};

}  // namespace crux_page_graph

namespace blink {

template <>
struct DowncastTraits<crux_page_graph::NodeScriptRemote> {
  static bool AllowFrom(const crux_page_graph::NodeActor& actor_node) {
    return actor_node.IsNodeScriptRemote();
  }
  static bool AllowFrom(const crux_page_graph::GraphNode& node) {
    return IsA<crux_page_graph::NodeScriptRemote>(
        DynamicTo<crux_page_graph::GraphNode>(node));
  }
  static bool AllowFrom(const crux_page_graph::GraphItem& graph_item) {
    return IsA<crux_page_graph::NodeScriptRemote>(
        DynamicTo<crux_page_graph::GraphNode>(graph_item));
  }
};

}  // namespace blink

#endif  // CRUX_THIRD_PARTY_BLINK_RENDERER_CORE_CRUX_PAGE_GRAPH_GRAPH_ITEM_NODE_ACTOR_NODE_SCRIPT_REMOTE_H_
