# Running tests

Usually you'll run:

- `pnpm run test [test suite] --filter="..."`

where test suite is any of:

- crux_components_unittests (C++ unit tests in crux/components)
- crux_unit_tests (C++ unit tests anywhere else in crux/)
- crux_browser_tests
- chromium_unit_tests (Chromium C++ unit tests in src/)
- browser_tests (Chromium browser tests in src/)

and `--filter` is the full name of the test (FixtureName.TestName) but you can
use wildcards and combine filters with `:` e.g. `--filter="*Foo*:*Bar*"`

See chromium's docs/testing_in_chromium.md.

## Javascript / Typescript unit tests

Isolated \*.test.ts(x) tests are run via:

- pnpm run test-unit [path blob filter]
