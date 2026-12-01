/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_THIRD_PARTY_BLINK_RENDERER_CORE_CRUX_PAGE_GRAPH_GRAPH_ITEM_NODE_STORAGE_NODE_STORAGE_COOKIEJAR_H_
#define CRUX_THIRD_PARTY_BLINK_RENDERER_CORE_CRUX_PAGE_GRAPH_GRAPH_ITEM_NODE_STORAGE_NODE_STORAGE_COOKIEJAR_H_

#include "crux/third_party/blink/renderer/core/crux_page_graph/graph_item/node/storage/node_storage.h"
#include "third_party/blink/renderer/platform/wtf/casting.h"

namespace crux_page_graph {

class NodeStorageCookieJar final : public NodeStorage {
 public:
  explicit NodeStorageCookieJar(GraphItemContext* context);
  ~NodeStorageCookieJar() override;

  ItemName GetItemName() const override;

  bool IsNodeStorageCookieJar() const override;
};

}  // namespace crux_page_graph

namespace blink {

template <>
struct DowncastTraits<crux_page_graph::NodeStorageCookieJar> {
  static bool AllowFrom(const crux_page_graph::NodeStorage& node) {
    return node.IsNodeStorageCookieJar();
  }
  static bool AllowFrom(const crux_page_graph::GraphNode& node) {
    return IsA<crux_page_graph::NodeStorageCookieJar>(
        DynamicTo<crux_page_graph::NodeStorage>(node));
  }
  static bool AllowFrom(const crux_page_graph::GraphItem& graph_item) {
    return IsA<crux_page_graph::NodeStorageCookieJar>(
        DynamicTo<crux_page_graph::GraphNode>(graph_item));
  }
};

}  // namespace blink

#endif  // CRUX_THIRD_PARTY_BLINK_RENDERER_CORE_CRUX_PAGE_GRAPH_GRAPH_ITEM_NODE_STORAGE_NODE_STORAGE_COOKIEJAR_H_
