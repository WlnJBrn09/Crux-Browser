/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_P3A_HISTOGRAMS_CRUXIZER_H_
#define CRUX_COMPONENTS_P3A_HISTOGRAMS_CRUXIZER_H_

#include <memory>
#include <vector>

#include "base/memory/ref_counted.h"
#include "base/metrics/histogram_base.h"
#include "base/metrics/statistics_recorder.h"

namespace p3a {

class HistogramsCruxizer
    : public base::RefCountedThreadSafe<HistogramsCruxizer> {
 public:
  static scoped_refptr<p3a::HistogramsCruxizer> Create();

  HistogramsCruxizer();

  HistogramsCruxizer(const HistogramsCruxizer&) = delete;
  HistogramsCruxizer& operator=(const HistogramsCruxizer&) = delete;

 private:
  friend class base::RefCountedThreadSafe<HistogramsCruxizer>;
  ~HistogramsCruxizer();

  // Set callbacks for existing Chromium histograms that will be cruxtized,
  // i.e. reemitted using a different name and custom buckets.
  void InitCallbacks();

  void DoHistogramCruxtization(std::string_view histogram_name,
                                uint64_t name_hash,
                                base::HistogramBase::Sample32 sample);

  std::vector<
      std::unique_ptr<base::StatisticsRecorder::ScopedHistogramSampleObserver>>
      histogram_sample_callbacks_;
};

}  // namespace p3a

#endif  // CRUX_COMPONENTS_P3A_HISTOGRAMS_CRUXIZER_H_
