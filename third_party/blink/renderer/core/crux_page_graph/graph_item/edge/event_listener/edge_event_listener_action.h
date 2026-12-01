/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_THIRD_PARTY_BLINK_RENDERER_CORE_CRUX_PAGE_GRAPH_GRAPH_ITEM_EDGE_EVENT_LISTENER_EDGE_EVENT_LISTENER_ACTION_H_
#define CRUX_THIRD_PARTY_BLINK_RENDERER_CORE_CRUX_PAGE_GRAPH_GRAPH_ITEM_EDGE_EVENT_LISTENER_EDGE_EVENT_LISTENER_ACTION_H_

#include "base/memory/raw_ptr.h"
#include "crux/third_party/blink/renderer/core/crux_page_graph/graph_item/edge/graph_edge.h"
#include "third_party/blink/renderer/platform/wtf/casting.h"
#include "third_party/blink/renderer/platform/wtf/text/wtf_string.h"

namespace crux_page_graph {

class NodeActor;
class NodeHTMLElement;

class EdgeEventListenerAction : public GraphEdge {
 public:
  EdgeEventListenerAction(GraphItemContext* context,
                          NodeActor* out_node,
                          NodeHTMLElement* in_node,
                          const FrameId& frame_id,
                          const blink::String& event_type,
                          const EventListenerId listener_id,
                          NodeActor* listener_script);

  ~EdgeEventListenerAction() override;

  const blink::String& GetEventType() const { return event_type_; }
  EventListenerId GetListenerId() const { return listener_id_; }
  NodeActor* GetListenerNode() const { return listener_script_; }
  ScriptId GetListenerScriptId() const;

  ItemDesc GetItemDesc() const override;

  void AddGraphMLAttributes(xmlDocPtr doc,
                            xmlNodePtr parent_node) const override;

  bool IsEdgeEventListenerAction() const override;

  virtual bool IsEdgeEventListenerAdd() const;
  virtual bool IsEdgeEventListenerRemove() const;

 private:
  const FrameId frame_id_;
  const blink::String event_type_;
  const EventListenerId listener_id_;
  raw_ptr<NodeActor, UnprotectedInRelease> listener_script_;
};

}  // namespace crux_page_graph

namespace blink {

template <>
struct DowncastTraits<crux_page_graph::EdgeEventListenerAction> {
  static bool AllowFrom(const crux_page_graph::GraphEdge& edge) {
    return edge.IsEdgeEventListenerAction();
  }
  static bool AllowFrom(const crux_page_graph::GraphItem& graph_item) {
    return IsA<crux_page_graph::EdgeEventListenerAction>(
        DynamicTo<crux_page_graph::GraphEdge>(graph_item));
  }
};

}  // namespace blink

#endif  // CRUX_THIRD_PARTY_BLINK_RENDERER_CORE_CRUX_PAGE_GRAPH_GRAPH_ITEM_EDGE_EVENT_LISTENER_EDGE_EVENT_LISTENER_ACTION_H_
