# Copyright (c) 2026 The Brave Authors. All rights reserved.
# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this file,
# You can obtain one at https://mozilla.org/MPL/2.0/.
"""Tests for `crux_core_checkout` running a build as a builder, and for the
config validation."""

from __future__ import annotations

from dataclasses import dataclass

import post_process
from recipe_api import RecipeScriptApi
from recipe_modules import (
    crux_core_checkout,
    crux_tests_builder_config,
    chromium_checkout,
    env,
    platform,
)
from recipe_test_api import RecipeTestApi


@dataclass
class DEPS(RecipeScriptApi):
    crux_core_checkout: crux_core_checkout.API
    crux_tests_builder_config: crux_tests_builder_config.API
    env: env.API


@dataclass
class TEST_DEPS(RecipeTestApi):
    crux_core_checkout: crux_core_checkout.TEST_API
    crux_tests_builder_config: crux_tests_builder_config.TEST_API
    chromium_checkout: chromium_checkout.TEST_API
    env: env.TEST_API
    platform: platform.TEST_API


def RunSteps(api: DEPS):
    mode = api.env.get('MODE')
    # Each of these raises.
    if mode == 'crux without builder':
        api.crux_core_checkout.set_config('crux')
    elif mode == 'deprecated':
        api.crux_core_checkout.set_config('deprecated_crux')
    else:
        _run_as_builder(api, mode)


def _run_as_builder(api: DEPS, mode: str) -> None:
    builder = api.crux_tests_builder_config.lookup_builder()
    assert builder is not None
    api.crux_core_checkout.configure_build(*builder)
    if mode == 'deprecated item':
        api.crux_core_checkout.apply_config('deprecated_asan')
    elif mode == 'deprecated target_os':
        api.crux_core_checkout.apply_config('deprecated_android')
    elif mode == 'compile target':
        api.crux_core_checkout.compile(deprecated_target='crux')
    elif mode == 'run_tests':
        api.crux_core_checkout.run_tests()
    elif mode:
        api.crux_core_checkout.ensure_checkout()


def GenTests(api: TEST_DEPS):
    def builder_test(name, *data, mode='ensure_checkout', status='SUCCESS'):
        return api.test(
            name,
            api.env.set('MODE', mode),
            api.crux_core_checkout.with_git_cache(),
            api.crux_core_checkout.git_cache_populated(),
            api.chromium_checkout.existing_checkout(),
            api.platform.name('linux'),
            *data,
            status=status,
        )

    # The `.env` carries only what stays machine-local, and `pnpm` syncs as the
    # builder.
    yield builder_test(
        'builder',
        api.crux_tests_builder_config.ci_build(),
        api.crux_core_checkout.rbe(siso_cache_dir='/b/siso'),
        api.post_process(
            post_process.StepCommandContains,
            'pnpm run sync',
            ['--builder', 'linux-x64-asan-crux'],
        ),
    )
    # The builder's secrets are copied, never read, into `.internal/.env`.
    yield builder_test(
        'secrets',
        api.crux_tests_builder_config.ci_build(),
        api.crux_core_checkout.secrets_dotenv('/b/secrets.env'),
        api.post_process(
            post_process.StepCommandContains,
            'install secrets',
            ['copy', '/b/secrets.env'],
        ),
        api.post_process(post_process.MustRun, 'restrict secrets'),
        api.post_process(post_process.DropExpectation),
    )
    # Without them, nothing is installed.
    yield builder_test(
        'no secrets',
        api.crux_tests_builder_config.ci_build(),
        api.post_process(post_process.DoesNotRun, 'install secrets'),
        api.post_process(post_process.DropExpectation),
    )
    # Cross-compiling, with the host set explicitly.
    yield builder_test(
        'android builder',
        api.crux_tests_builder_config.ci_build(
            builder='android-arm64-rel',
            target_platform='android',
            target_arch='arm',
        ),
        api.post_process(post_process.StatusSuccess),
        api.post_process(post_process.DropExpectation),
    )
    # The deprecated items set what the builder's own configuration does.
    for mode in ('deprecated item', 'deprecated target_os'):
        yield builder_test(
            mode,
            api.crux_tests_builder_config.ci_build(),
            api.post_process(post_process.StatusException),
            api.post_process(post_process.DropExpectation),
            mode=mode,
            status='EXCEPTION',
        )
    # A builder compiles its own targets, and its tests do not run through
    # `pnpm run test`.
    for mode in ('compile target', 'run_tests'):
        yield builder_test(
            mode,
            api.crux_tests_builder_config.ci_build(),
            api.post_process(post_process.DoesNotRun, 'build'),
            api.post_process(post_process.StatusException),
            api.post_process(post_process.DropExpectation),
            mode=mode,
            status='EXCEPTION',
        )
    # The builder runs on another platform.
    yield builder_test(
        'host mismatch',
        api.crux_tests_builder_config.ci_build(host_platform='mac'),
        api.post_process(post_process.DoesNotRun, 'pnpm run sync'),
        api.post_process(post_process.StatusException),
        api.post_process(post_process.DropExpectation),
        status='EXCEPTION',
    )
    # Cross-compiling, without the host set: iOS is expected to build on Mac.
    yield builder_test(
        'implicit cross compile',
        api.crux_tests_builder_config.ci_build(
            target_platform='ios', target_arch='arm', host_platform=None
        ),
        api.post_process(post_process.StatusException),
        api.post_process(post_process.DropExpectation),
        status='EXCEPTION',
    )
    # A target the host cannot build.
    yield api.test(
        'cannot compile',
        api.env.set('MODE', 'ensure_checkout'),
        api.crux_core_checkout.with_git_cache(),
        api.platform.name('mac'),
        api.crux_tests_builder_config.ci_build(
            target_platform='win', host_platform='mac'
        ),
        api.post_process(post_process.StatusException),
        api.post_process(post_process.DropExpectation),
        status='EXCEPTION',
    )
    yield api.test(
        'crux without builder',
        api.env.set('MODE', 'crux without builder'),
        api.crux_core_checkout.with_git_cache(),
        api.post_process(post_process.StatusException),
        api.post_process(post_process.DropExpectation),
        status='EXCEPTION',
    )
    # The switch to try builds without the deprecated mode.
    yield api.test(
        'deprecated mode disabled',
        api.env.set('MODE', 'deprecated'),
        api.crux_core_checkout.with_git_cache(),
        api.crux_core_checkout.disable_deprecated_dotenv(),
        api.post_process(post_process.StatusException),
        api.post_process(post_process.DropExpectation),
        status='EXCEPTION',
    )
