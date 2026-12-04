# Crux Browser — Debian/Ubuntu package

Builds `crux-browser_<version>_amd64.deb` (Debian 12+, Ubuntu 22.04+) from
the payload `packaging/arch/stage-dist.sh` stages, so build and stage first
(see `packaging/arch/README.md`), then:

```bash
packaging/debian/build-deb.sh
sudo apt install ./packaging/debian/crux-browser_<version>_amd64.deb
```

It installs the same layout as the Arch package: the payload in
`/opt/crux-browser`, the launcher at `/usr/bin/crux-browser`, a desktop
entry and hicolor icons.

To install-test both packages in clean Arch, Debian 12 and Ubuntu
22.04/24.04 containers (needs docker):

```bash
packaging/smoke-test.sh packaging/arch/crux-browser-<version>-1-x86_64.pkg.tar.zst \
  packaging/debian/crux-browser_<version>_amd64.deb
```
