/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_THIRD_PARTY_BLINK_RENDERER_CORE_CRUX_PAGE_GRAPH_GRAPH_ITEM_EDGE_STORAGE_EDGE_STORAGE_DELETE_H_
#define CRUX_THIRD_PARTY_BLINK_RENDERER_CORE_CRUX_PAGE_GRAPH_GRAPH_ITEM_EDGE_STORAGE_EDGE_STORAGE_DELETE_H_

#include "crux/third_party/blink/renderer/core/crux_page_graph/graph_item/edge/storage/edge_storage.h"
#include "third_party/blink/renderer/platform/wtf/casting.h"
#include "third_party/blink/renderer/platform/wtf/text/wtf_string.h"

namespace crux_page_graph {

class NodeActor;
class NodeStorage;

class EdgeStorageDelete final : public EdgeStorage {
 public:
  EdgeStorageDelete(GraphItemContext* context,
                    NodeActor* out_node,
                    NodeStorage* in_node,
                    const FrameId& frame_id,
                    const blink::String& key);
  ~EdgeStorageDelete() override;

  ItemName GetItemName() const override;

  bool IsEdgeStorageDelete() const override;
};

}  // namespace crux_page_graph

namespace blink {

template <>
struct DowncastTraits<crux_page_graph::EdgeStorageDelete> {
  static bool AllowFrom(const crux_page_graph::EdgeStorage& storage_edge) {
    return storage_edge.IsEdgeStorageDelete();
  }
  static bool AllowFrom(const crux_page_graph::GraphEdge& edge) {
    return IsA<crux_page_graph::EdgeStorageDelete>(
        DynamicTo<crux_page_graph::EdgeStorage>(edge));
  }
  static bool AllowFrom(const crux_page_graph::GraphItem& graph_item) {
    return IsA<crux_page_graph::EdgeStorageDelete>(
        DynamicTo<crux_page_graph::GraphEdge>(graph_item));
  }
};

}  // namespace blink

#endif  // CRUX_THIRD_PARTY_BLINK_RENDERER_CORE_CRUX_PAGE_GRAPH_GRAPH_ITEM_EDGE_STORAGE_EDGE_STORAGE_DELETE_H_
