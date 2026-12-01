/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_THIRD_PARTY_BLINK_RENDERER_CORE_CRUX_PAGE_GRAPH_GRAPH_ITEM_NODE_ACTOR_NODE_PARSER_H_
#define CRUX_THIRD_PARTY_BLINK_RENDERER_CORE_CRUX_PAGE_GRAPH_GRAPH_ITEM_NODE_ACTOR_NODE_PARSER_H_

#include "crux/third_party/blink/renderer/core/crux_page_graph/graph_item/node/actor/node_actor.h"
#include "third_party/blink/renderer/platform/wtf/casting.h"

namespace crux_page_graph {

class NodeParser final : public NodeActor {
 public:
  explicit NodeParser(GraphItemContext* context);
  ~NodeParser() override;

  ItemName GetItemName() const override;

  bool IsNodeParser() const override;
};

}  // namespace crux_page_graph

namespace blink {

template <>
struct DowncastTraits<crux_page_graph::NodeParser> {
  static bool AllowFrom(const crux_page_graph::NodeActor& actor_node) {
    return actor_node.IsNodeParser();
  }
  static bool AllowFrom(const crux_page_graph::GraphNode& node) {
    return IsA<crux_page_graph::NodeParser>(
        DynamicTo<crux_page_graph::GraphNode>(node));
  }
  static bool AllowFrom(const crux_page_graph::GraphItem& graph_item) {
    return IsA<crux_page_graph::NodeParser>(
        DynamicTo<crux_page_graph::GraphNode>(graph_item));
  }
};

}  // namespace blink

#endif  // CRUX_THIRD_PARTY_BLINK_RENDERER_CORE_CRUX_PAGE_GRAPH_GRAPH_ITEM_NODE_ACTOR_NODE_PARSER_H_
