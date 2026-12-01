/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_THIRD_PARTY_BLINK_RENDERER_CORE_CRUX_PAGE_GRAPH_GRAPH_ITEM_NODE_FILTER_NODE_TRACKER_FILTER_H_
#define CRUX_THIRD_PARTY_BLINK_RENDERER_CORE_CRUX_PAGE_GRAPH_GRAPH_ITEM_NODE_FILTER_NODE_TRACKER_FILTER_H_

#include "crux/third_party/blink/renderer/core/crux_page_graph/graph_item/node/filter/node_filter.h"
#include "third_party/blink/renderer/platform/wtf/text/wtf_string.h"

namespace crux_page_graph {

class NodeTrackerFilter : public NodeFilter {
 public:
  NodeTrackerFilter(GraphItemContext* context, const blink::String& host);

  ~NodeTrackerFilter() override;

  const blink::String& GetHost() const { return host_; }

  ItemName GetItemName() const override;
  ItemDesc GetItemDesc() const override;

  void AddGraphMLAttributes(xmlDocPtr doc,
                            xmlNodePtr parent_node) const override;

  bool IsNodeTrackerFilter() const override;

 private:
  const blink::String host_;
};

}  // namespace crux_page_graph

namespace blink {

template <>
struct DowncastTraits<crux_page_graph::NodeTrackerFilter> {
  static bool AllowFrom(const crux_page_graph::NodeFilter& filter_node) {
    return filter_node.IsNodeTrackerFilter();
  }
  static bool AllowFrom(const crux_page_graph::GraphNode& node) {
    return IsA<crux_page_graph::NodeTrackerFilter>(
        DynamicTo<crux_page_graph::NodeFilter>(node));
  }
  static bool AllowFrom(const crux_page_graph::GraphItem& graph_item) {
    return IsA<crux_page_graph::NodeTrackerFilter>(
        DynamicTo<crux_page_graph::GraphNode>(graph_item));
  }
};

}  // namespace blink

#endif  // CRUX_THIRD_PARTY_BLINK_RENDERER_CORE_CRUX_PAGE_GRAPH_GRAPH_ITEM_NODE_FILTER_NODE_TRACKER_FILTER_H_
