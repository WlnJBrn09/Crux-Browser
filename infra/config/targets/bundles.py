# Copyright (c) 2026 The Brave Authors. All rights reserved.
# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this file,
# You can obtain one at https://mozilla.org/MPL/2.0/.
"""The bundles builders compile and test."""

from lib.config import targets

# The Linux members of the `crux_all_unit_tests` group in //crux/BUILD.gn.
targets.bundle(
    name='crux_all_unit_tests_linux',
    targets=[
        'crux_components_unittests',
        'crux_unit_tests',
        'crux_installer_unittests',
        'crux_updater_unittests',
    ],
)

# The Linux members of the `chromium_unit_tests` group in //crux/BUILD.gn.
targets.bundle(
    name='chromium_unit_tests_linux',
    targets=[
        'base_unittests',
        'net_unittests',
        'services_unittests',
        'unit_tests',
        'content_unittests',
        'components_unittests',
    ],
)
