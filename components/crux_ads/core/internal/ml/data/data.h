/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ML_DATA_DATA_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ML_DATA_DATA_H_

#include "crux/components/crux_ads/core/internal/ml/data/data_types.h"

namespace crux_ads::ml {

class Data {
 public:
  explicit Data(DataType type);

  Data(const Data&) = delete;
  Data& operator=(const Data&) = delete;

  virtual ~Data();

  DataType GetType() const;

 protected:
  const DataType type_;
};

}  // namespace crux_ads::ml

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ML_DATA_DATA_H_
