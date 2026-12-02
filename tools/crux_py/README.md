# crux_py — Rust ports of the Python library modules

`crux_chromium_utils`, `crux_license_helper`, `crux_version_utils` and
`crux_app_bundle_utils` are imported in-process by Python that must stay
Python (PRESUBMIT, the `chromium_src` build-script overrides, and patched
Chromium files such as `//tools/licenses/licenses.py`). They are therefore
built as Rust Python-extension modules (PyO3, stable ABI) under the same
module names, and the compiled `.abi3.so` files live in `../../script/`
where the `.py` files used to be.

Rebuild and reinstall after changing any crate here:

```bash
tools/crux_py/build.sh
```

The stable-ABI build works with CPython >= 3.9 (system Python and
depot_tools' vpython alike) on the build host's architecture.
