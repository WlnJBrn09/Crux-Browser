# crux_node — Rust ports of small build-command lib modules

`calculateFileChecksum`, `ciDetect`, `commandsUtils` and `processUtil`
(`build/commands/lib/`) used to be standalone TS/JS. Their logic now lives
in this Rust N-API addon; the original files are thin loaders that
re-export the native implementations under the same names, so importers
and Jest tests are unchanged. The compiled
`build/commands/lib/crux_build_native.node` is checked in, mirroring the
PyO3 `.abi3.so` approach in `tools/crux_py/`.

Rebuild and reinstall after changing the crate:

```bash
tools/crux_node/build.sh
```
