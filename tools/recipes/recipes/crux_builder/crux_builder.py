# Copyright (c) 2026 The Brave Authors. All rights reserved.
# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this file,
# You can obtain one at https://mozilla.org/MPL/2.0/.
"""Check out, build and test Crux, as the builder from the build's
properties."""

from __future__ import annotations

from dataclasses import dataclass

import post_process
from recipe_api import RecipeScriptApi
from recipe_modules import (
    crux_core_checkout,
    crux_tests_builder_config,
    chromium_checkout,
    platform,
    raw_io,
)
from recipe_test_api import RecipeTestApi


@dataclass
class DEPS(RecipeScriptApi):
    crux_core_checkout: crux_core_checkout.API
    crux_tests_builder_config: crux_tests_builder_config.API


@dataclass
class TEST_DEPS(RecipeTestApi):
    crux_core_checkout: crux_core_checkout.TEST_API
    crux_tests_builder_config: crux_tests_builder_config.TEST_API
    chromium_checkout: chromium_checkout.TEST_API
    platform: platform.TEST_API
    raw_io: raw_io.TEST_API


def RunSteps(api: DEPS) -> None:
    builder = api.crux_tests_builder_config.lookup_builder()
    if builder is None:
        _deprecated_run_steps(api)
        return
    builder_id, builder_config = builder
    api.crux_core_checkout.configure_build(builder_id, builder_config)
    api.crux_core_checkout.ensure_checkout()
    api.crux_core_checkout.compile()
    # TODO(http://brave.dev/b/56449): The builder's tests, once they run
    # through the test harness.


def _deprecated_run_steps(api: DEPS) -> None:
    """Deprecated: check out, build and test without a builder."""
    api.crux_core_checkout.set_config('deprecated_crux')
    api.crux_core_checkout.ensure_checkout()
    api.crux_core_checkout.compile()
    api.crux_core_checkout.run_tests()


def GenTests(api: TEST_DEPS):
    # Runs as the builder from its properties: `pnpm` syncs and builds what the
    # builder says, and the `.env` carries only what stays machine-local.
    yield api.test(
        'builder',
        api.crux_tests_builder_config.ci_build(builder='linux-x64-asan-crux'),
        api.crux_core_checkout.with_git_cache(),
        api.crux_core_checkout.git_cache_populated(),
        api.chromium_checkout.existing_checkout(),
        api.crux_core_checkout.rbe(siso_cache_dir='/b/siso'),
        api.platform.name('linux'),
        api.post_process(
            post_process.StepCommandContains,
            'pnpm run sync',
            ['pnpm', 'run', 'sync', '--builder', 'linux-x64-asan-crux'],
        ),
        api.post_process(
            post_process.StepCommandContains,
            'build',
            ['pnpm', 'run', 'build', '--builder', 'linux-x64-asan-crux'],
        ),
        api.post_process(post_process.DoesNotRun, 'test crux_all_unit_tests'),
        api.post_process(post_process.StatusSuccess),
    )
    # Deprecated: fresh workspace without a builder: crux-core and Chromium
    # are deployed and synced, then built and tested.
    yield api.test(
        'fresh',
        api.crux_core_checkout.with_git_cache(),
        api.step_data(
            'git cache populate exists (after)',
            stdout=api.raw_io.output_text('/b/cache/crux-core'),
        ),
        api.step_data(
            'git cache populate exists (after) (2)',
            stdout=api.raw_io.output_text('/b/cache/chromium'),
        ),
        api.crux_core_checkout.crux_core_ref('refs/heads/1.80.x'),
        api.crux_core_checkout.rbe(siso_cache_dir='/b/siso'),
        api.post_process(
            post_process.StepCommandContains,
            'crux-core checkout ref',
            ['origin/1.80.x'],
        ),
        api.post_process(post_process.MustRun, 'write .env'),
        api.post_process(post_process.MustRun, 'pnpm run sync'),
        api.post_process(
            post_process.StepCommandContains, 'build', ['--target=crux:all']
        ),
        api.platform.name('linux'),
        api.post_process(post_process.MustRun, 'test crux_all_unit_tests'),
        api.post_process(post_process.MustRun, 'test crux_browser_tests'),
        api.post_process(
            post_process.MustRun, 'test crux_interactive_ui_tests'
        ),
        api.post_process(post_process.MustRun, 'test crux_network_tests'),
        api.post_process(
            post_process.StepCommandContains,
            'test crux_all_unit_tests',
            ['pnpm', 'run', 'test', 'crux_all_unit_tests'],
        ),
        api.post_process(post_process.StatusSuccess),
    )
    # Deprecated: Chromium already deployed: synced to crux-core's version,
    # then built and tested.
    yield api.test(
        'chromium present',
        api.crux_core_checkout.with_git_cache(),
        api.crux_core_checkout.git_cache_populated(),
        api.chromium_checkout.existing_checkout(),
        api.post_process(post_process.MustRun, 'pnpm run sync'),
        api.platform.name('mac'),
        api.post_process(post_process.MustRun, 'build'),
        api.post_process(
            post_process.StepCommandContains,
            'test crux_network_tests',
            ['pnpm', 'run', 'test', 'crux_network_tests'],
        ),
        api.post_process(post_process.StatusSuccess),
    )
    # A failing suite does not stop the others; the run still fails.
    yield api.test(
        'suite fails',
        api.crux_core_checkout.with_git_cache(),
        api.crux_core_checkout.git_cache_populated(),
        api.chromium_checkout.existing_checkout(),
        api.step_data('test crux_browser_tests', retcode=1),
        api.post_process(
            post_process.MustRun, 'test crux_interactive_ui_tests'
        ),
        api.post_process(post_process.StatusException),
        api.post_process(post_process.DropExpectation),
        status='EXCEPTION',
    )
    # A failing build stops the run before any tests.
    yield api.test(
        'build fails',
        api.crux_core_checkout.with_git_cache(),
        api.crux_core_checkout.git_cache_populated(),
        api.chromium_checkout.existing_checkout(),
        api.step_data('build', retcode=1),
        api.post_process(post_process.DoesNotRun, 'test crux_all_unit_tests'),
        api.post_process(post_process.StatusFailure),
        api.post_process(post_process.DropExpectation),
        status='FAILURE',
    )
