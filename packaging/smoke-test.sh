#!/usr/bin/env bash
# Install the built packages in clean distro containers and check that the
# browser runs: every shared library resolves, --version works, and a
# headless page load renders. (--dump-dom is not used: it never returns in
# Crux headless mode.) Runs as an unprivileged user with the sandbox
# on (seccomp=unconfined lets the namespace sandbox create user namespaces).
#
# Usage: packaging/smoke-test.sh <crux-browser.pkg.tar.zst> <crux-browser.deb>
# Needs docker.
set -euo pipefail

ARCH_PKG="$(realpath "$1")"
DEB="$(realpath "$2")"

check='
set -e
useradd -m tester
if ldd /opt/crux-browser/crux | grep "not found"; then
  echo "FAIL: missing shared libraries"; exit 1
fi
su tester -c "crux-browser --version"
# A page title only appears once a sandboxed renderer has parsed the page.
su tester -c "crux-browser --headless=new --disable-gpu --remote-debugging-port=9222 \
  \"data:text/html,<title>crux-smoke-ok</title>\" >/tmp/browser.log 2>&1 &"
for _ in $(seq 1 120); do
  if curl -s localhost:9222/json/list | grep -q "\"title\": \"crux-smoke-ok\""; then
    echo PASS; exit 0
  fi
  sleep 0.5
done
echo "FAIL: page never rendered"; tail -20 /tmp/browser.log; exit 1
'

run() {
  local image="$1" install="$2" pkg="$3"
  echo "=== $image"
  docker run --rm --shm-size=1g --security-opt seccomp=unconfined \
    -v "$pkg:/pkg/$(basename "$pkg"):ro" "$image" \
    bash -c "$install && $check"
}

status=0
run archlinux:latest \
  "pacman -Syu --noconfirm curl >/dev/null && pacman -U --noconfirm /pkg/$(basename "$ARCH_PKG") >/dev/null" \
  "$ARCH_PKG" || status=1
for image in debian:12 ubuntu:22.04 ubuntu:24.04; do
  run "$image" \
    "apt-get update -qq && DEBIAN_FRONTEND=noninteractive apt-get install -y -qq curl /pkg/$(basename "$DEB") >/dev/null" \
    "$DEB" || status=1
done
exit $status
