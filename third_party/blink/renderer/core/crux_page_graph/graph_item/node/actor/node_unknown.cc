// Copyright (c) 2024 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#include "crux/third_party/blink/renderer/core/crux_page_graph/graph_item/node/actor/node_unknown.h"

namespace crux_page_graph {

NodeUnknown::NodeUnknown(GraphItemContext* context) : NodeActor(context) {}

NodeUnknown::~NodeUnknown() = default;

ItemName NodeUnknown::GetItemName() const {
  return "unknown actor";
}

bool NodeUnknown::IsNodeUnknown() const {
  return true;
}

}  // namespace crux_page_graph
