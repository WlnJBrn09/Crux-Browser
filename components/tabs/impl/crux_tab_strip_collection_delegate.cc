// Copyright (c) 2025 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#include "crux/components/tabs/public/crux_tab_strip_collection_delegate.h"

#include "components/split_tabs/split_tab_visual_data.h"

namespace tabs {

CruxTabStripCollectionDelegate::CruxTabStripCollectionDelegate(
    CruxTabStripCollection& collection)
    : collection_(collection) {}

CruxTabStripCollectionDelegate::~CruxTabStripCollectionDelegate() = default;

base::PassKey<CruxTabStripCollectionDelegate>
CruxTabStripCollectionDelegate::GetPassKey() const {
  return {};
}

bool CruxTabStripCollectionDelegate::CreateSplit(
    split_tabs::SplitTabId split_id,
    const std::vector<TabInterface*>& tabs,
    split_tabs::SplitTabVisualData visual_data) const {
  return false;
}

bool CruxTabStripCollectionDelegate::Unsplit(split_tabs::SplitTabId split_id) {
  return false;
}

tabs::TabCollection* CruxTabStripCollectionDelegate::GetCollectionForMapping(
    tabs::TabCollection* root_collection) {
  return root_collection;
}

const tree_tab::TreeTabNodeId*
CruxTabStripCollectionDelegate::GetTreeTabNodeIdForGroup(
    tab_groups::TabGroupId group_id) const {
  return nullptr;
}

bool CruxTabStripCollectionDelegate::ShouldDetachAsTreeSubtreeRoot(
    TabInterface* tab,
    const std::vector<TabInterface*>& moving_tabs) {
  return false;
}

}  // namespace tabs
