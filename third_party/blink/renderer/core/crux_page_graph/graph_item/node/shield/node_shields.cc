/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/third_party/blink/renderer/core/crux_page_graph/graph_item/node/shield/node_shields.h"

namespace crux_page_graph {

NodeShields::NodeShields(GraphItemContext* context) : GraphNode(context) {}

NodeShields::~NodeShields() = default;

ItemName NodeShields::GetItemName() const {
  return "Crux Shields";
}

bool NodeShields::IsNodeShields() const {
  return true;
}

}  // namespace crux_page_graph
