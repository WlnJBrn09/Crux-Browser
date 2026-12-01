// Copyright (c) 2025 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

// based on //chrome/browser/ui/webui/whats_new/whats_new_handler.cc

#include "crux/browser/ui/webui/crux_education/crux_education_handler.h"

#include <utility>

CruxEducationHandler::CruxEducationHandler(
    mojo::PendingReceiver<crux_education::mojom::PageHandler> receiver,
    mojo::PendingRemote<crux_education::mojom::Page> page,
    crux_education::EducationPageType page_type)
    : receiver_(this, std::move(receiver)),
      page_(std::move(page)),
      page_type_(page_type) {}

CruxEducationHandler::~CruxEducationHandler() = default;

void CruxEducationHandler::GetServerUrl(GetServerUrlCallback callback) {
  std::move(callback).Run(
      crux_education::GetEducationPageServerURL(page_type_));
}
