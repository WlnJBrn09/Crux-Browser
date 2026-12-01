# Copyright (c) 2023 The Brave Authors. All rights reserved.
# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this file,
# You can obtain one at https://mozilla.org/MPL/2.0/.

import override_utils

# pylint: disable=undefined-variable, function-redefined


def _add_crux_metrics(options):
    options.ExtendTimelineBasedMetric(['cruxNavigationMetric'])
    tracing_categories = options.config.chrome_trace_config.category_filter
    tracing_categories.AddIncludedCategory('crux')
    tracing_categories.AddIncludedCategory('crux.adblock')
    tracing_categories.AddIncludedCategory('crux.ads')
    tracing_categories.AddIncludedCategory('crux.news')
    return options


@override_utils.override_method(MobileCommonSystemHealth)
def CreateCoreTimelineBasedMeasurementOptions(self, original_method):
    return _add_crux_metrics(original_method(self))


@override_utils.override_method(DesktopCommonSystemHealth)
def CreateCoreTimelineBasedMeasurementOptions(  # noqa: F811
    self, original_method
):
    return _add_crux_metrics(original_method(self))
