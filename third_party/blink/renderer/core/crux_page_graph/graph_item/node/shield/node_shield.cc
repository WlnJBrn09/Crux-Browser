/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/third_party/blink/renderer/core/crux_page_graph/graph_item/node/shield/node_shield.h"

#include "third_party/blink/renderer/platform/wtf/text/strcat.h"

namespace crux_page_graph {

NodeShield::NodeShield(GraphItemContext* context, const blink::String& type)
    : GraphNode(context), type_(type) {}

NodeShield::~NodeShield() = default;

ItemName NodeShield::GetItemName() const {
  return blink::StrCat({type_, " shield"});
}

bool NodeShield::IsNodeShield() const {
  return true;
}

}  // namespace crux_page_graph
