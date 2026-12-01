#!/usr/bin/env python3
# Copyright (c) 2026 The Brave Authors. All rights reserved.
# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this file,
# You can obtain one at https://mozilla.org/MPL/2.0/.

from pathlib import PurePath
import sys
import unittest

# Append paths needed to import presubmit modules and shared test mocks.
CRUX_PATH = PurePath(__file__).parent
CHROMIUM_SRC_PATH = CRUX_PATH.parent
sys.path.append(str(CRUX_PATH / 'script'))
sys.path.append(str(CHROMIUM_SRC_PATH))
sys.path.append(str(CRUX_PATH / 'vendor' / 'depot_tools'))

import PRESUBMIT  # noqa: E402

from PRESUBMIT_test_mocks import MockAffectedFile  # noqa: E402
from PRESUBMIT_test_mocks import MockInputApi, MockOutputApi  # noqa: E402


class CheckTypeScriptSuppressionsHaveReasonsTest(unittest.TestCase):
    def testFlagsSuppressionsWithoutReason(self):
        input_api = MockInputApi()
        input_api.files = [
            MockAffectedFile('crux/foo.ts', ['// @ts-expect-error']),
            MockAffectedFile('crux/bar.tsx', ['// @ts-ignore']),
        ]

        errors = PRESUBMIT.CheckTypeScriptSuppressionsHaveReasons(
            input_api, MockOutputApi()
        )

        self.assertEqual(1, len(errors))
        self.assertEqual(2, len(errors[0].items))
        self.assertIn('crux/foo.ts:1: // @ts-expect-error', errors[0].items)
        self.assertIn('crux/bar.tsx:1: // @ts-ignore', errors[0].items)

    def testAllowsSuppressionsWithReason(self):
        input_api = MockInputApi()
        input_api.files = [
            MockAffectedFile(
                'crux/foo.ts',
                ['// @ts-expect-error: This will be fixed in v148.'],
            ),
        ]

        errors = PRESUBMIT.CheckTypeScriptSuppressionsHaveReasons(
            input_api, MockOutputApi()
        )

        self.assertEqual(0, len(errors))

    def testWarnsForTsIgnoreWithReason(self):
        input_api = MockInputApi()
        input_api.files = [
            MockAffectedFile(
                'crux/bar.tsx',
                ['// @ts-ignore because upstream typing is incorrect'],
            ),
        ]

        errors = PRESUBMIT.CheckTypeScriptSuppressionsHaveReasons(
            input_api, MockOutputApi()
        )

        self.assertEqual(1, len(errors))
        self.assertIn(
            'Educational guideline for @ts-ignore usage.', errors[0].message
        )
        self.assertEqual(1, len(errors[0].items))
        self.assertIn(
            'crux/bar.tsx:1: // @ts-ignore because upstream typing is '
            'incorrect',
            errors[0].items,
        )

    def testIgnoresNonTargetExtensions(self):
        input_api = MockInputApi()
        input_api.files = [
            MockAffectedFile('crux/foo.jsx', ['// @ts-expect-error']),
        ]

        errors = PRESUBMIT.CheckTypeScriptSuppressionsHaveReasons(
            input_api, MockOutputApi()
        )

        self.assertEqual(0, len(errors))

    def testIgnoresUnknownTsSuppressionAnnotations(self):
        input_api = MockInputApi()
        input_api.files = [
            MockAffectedFile('crux/foo.ts', ['// @ts-ignore-error']),
        ]

        errors = PRESUBMIT.CheckTypeScriptSuppressionsHaveReasons(
            input_api, MockOutputApi()
        )

        self.assertEqual(0, len(errors))


class CheckJson5ParseErrorsTest(unittest.TestCase):
    def testAcceptsJson5WithCommentsAndTrailingCommas(self):
        input_api = MockInputApi()
        input_api.files = [
            MockAffectedFile(
                'crux/build/mappings.json5',
                [
                    '// libc++ private headers -> public facades',
                    '{',
                    '  "include": [',
                    '    [ "<__algorithm/sort.h>", "private",',
                    '      "<algorithm>", "public" ],  /* trailing comma OK */',
                    '  ],',
                    '}',
                ],
            ),
        ]

        errors = PRESUBMIT.CheckJson5ParseErrors(input_api, MockOutputApi())

        self.assertEqual([], errors)

    def testReportsInvalidJson5(self):
        input_api = MockInputApi()
        input_api.files = [
            MockAffectedFile(
                'crux/build/broken.json5',
                [
                    '{',
                    '  "key": "value"',
                    '  "missing_comma": true',
                    '}',
                ],
            ),
        ]

        errors = PRESUBMIT.CheckJson5ParseErrors(input_api, MockOutputApi())

        self.assertEqual(1, len(errors))
        self.assertIn(
            'crux/build/broken.json5 could not be parsed', errors[0].message
        )

    def testIgnoresNonJson5Files(self):
        input_api = MockInputApi()
        input_api.files = [
            MockAffectedFile(
                'crux/build/mappings.json', ['{ "not-json5": true,, }']
            ),
            MockAffectedFile('crux/foo.ts', ['const x = 1;']),
        ]

        errors = PRESUBMIT.CheckJson5ParseErrors(input_api, MockOutputApi())

        self.assertEqual([], errors)

    def testIgnoresDeletedFiles(self):
        input_api = MockInputApi()
        input_api.files = [
            MockAffectedFile('crux/build/deleted.json5', [], action='D'),
        ]

        errors = PRESUBMIT.CheckJson5ParseErrors(input_api, MockOutputApi())

        self.assertEqual([], errors)


class CheckNoCommittedSecretsFilesTest(unittest.TestCase):
    def testFlagsASecretsGniFile(self):
        input_api = MockInputApi()
        input_api.files = [
            MockAffectedFile(
                'out/linux-x64-asan-crux/secrets.gni',
                ['fake_secret_key = "abc123"'],
            ),
        ]

        errors = PRESUBMIT.CheckNoCommittedSecretsFiles(
            input_api, MockOutputApi()
        )

        self.assertEqual(1, len(errors))
        self.assertIn('secrets.gni', errors[0].message)

    def testIgnoresOtherGniFiles(self):
        input_api = MockInputApi()
        input_api.files = [
            MockAffectedFile(
                'crux/build/args/crux_defaults.gni', ['is_asan = true']
            ),
        ]

        errors = PRESUBMIT.CheckNoCommittedSecretsFiles(
            input_api, MockOutputApi()
        )

        self.assertEqual([], errors)

    def testIgnoresDeletedSecretsFiles(self):
        input_api = MockInputApi()
        input_api.files = [
            MockAffectedFile(
                'out/linux-x64-asan-crux/secrets.gni', [], action='D'
            ),
        ]

        errors = PRESUBMIT.CheckNoCommittedSecretsFiles(
            input_api, MockOutputApi()
        )

        self.assertEqual([], errors)


class CheckTodoBugReferencesTest(unittest.TestCase):
    def _Check(self, line):
        input_api = MockInputApi()
        input_api.files = [MockAffectedFile('crux/foo.cc', [line])]
        # CheckTodoBugReferences is wrapped by @override_check, which injects
        # the _original_check argument at runtime; pylint can't see that.
        # pylint: disable=no-value-for-parameter
        return PRESUBMIT.CheckTodoBugReferences(input_api, MockOutputApi())

    def testAllowsGithubIssueUrl(self):
        line = (
            '// TODO(https://github.com/brave/brave-browser/issues/123): '
            'fix this'
        )
        self.assertEqual([], self._Check(line))

    def testAllowsGithubIssueUrlWithoutScheme(self):
        line = '// TODO(github.com/brave/brave-browser/issues/123): fix this'
        self.assertEqual([], self._Check(line))

    def testAllowsCruxDevBugLink(self):
        self.assertEqual([], self._Check('// TODO(brave.dev/bug/55738): fix'))

    def testAllowsCruxDevShortBugLink(self):
        self.assertEqual([], self._Check('// TODO(brave.dev/b/55738): fix'))

    def testAllowsCruxDevBugLinkWithScheme(self):
        line = '// TODO(https://brave.dev/bug/55738): fix this'
        self.assertEqual([], self._Check(line))

    def testFlagsTodoWithoutBugReference(self):
        warnings = self._Check('// TODO(bbondy): fix this')

        self.assertEqual(1, len(warnings))
        self.assertEqual(1, len(warnings[0].items))
        self.assertIn('crux/foo.cc:1', warnings[0].items[0])

    def testFlagsCruxDevLinkWithoutId(self):
        self.assertEqual(1, len(self._Check('// TODO(brave.dev/bug/): fix')))

    def testIgnoresLinesWithoutTodo(self):
        self.assertEqual([], self._Check('// just a comment, no todo here'))


if __name__ == '__main__':
    unittest.main()
