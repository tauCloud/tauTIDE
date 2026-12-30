# Build the library for your data path

[简体中文](build.zh-CN.md) · [Sensor tutorial](README.md) · [Home](../../README.md)

The [sensor example](readings.cpp) used only `capabilities.hpp`. The AnyTLS client lives in `tau_proxy`. To build it, choose `anytls` below. For an IP packet application choose `vpn` instead.

![Proxy and VPN depend on shared contracts. Proxy additionally uses tau_endpoint.](../diagrams/targets.svg)

## Prepare once

Start in a fresh tauTIDE checkout on macOS or Linux with Git, Xmake 3 or later and a C++23 toolchain. These commands select a known [tauRepo revision](https://github.com/tauCloud/tauRepo/tree/1dc7b795ba8f2af410d3f49719e8ed2cbe3522a9) for PACE 1.4.1. Run all commands in one terminal.

```sh
git clone --no-checkout https://github.com/tauCloud/tauRepo.git build/deps/tauRepo
git -C build/deps/tauRepo checkout --detach 1dc7b795ba8f2af410d3f49719e8ed2cbe3522a9
export TAUCLOUD_LOCAL="$PWD/build/deps"
```

Choose one of the following builds. The `-a` flag includes the test executables that Xmake otherwise skips.

## AnyTLS client

The [proxy library](../../tau_proxy/README.md) uses FIN's endpoint codecs to represent addresses such as `collector.test:9000`. Point `--fin_dir` at the directory containing `net/endpoint.lua`.

```sh
git clone --depth 1 --branch v0.1.0-alpha.2 https://github.com/tauCloud/tauFIN.git build/deps/tauFIN
xmake f -c -m release --protocol=anytls --fin_dir="$PWD/build/deps/tauFIN" -o build-anytls -y
xmake build -a -y
xmake test
```

Look for `tau_proxy_tests/default` and `passed`. Applications integrating the project via Xmake can add `add_deps("tau_proxy")` to their own target once the [library target](../../tau_proxy/xmake.lua) is loaded.

## VPN only

The [VPN library](../../tau_vpn/README.md) accepts IP packets. Skip the FIN checkout.

```sh
xmake f -c -m release --protocol=vpn -o build-vpn -y
xmake build -a -y
xmake test
```

Expect `tau_vpn_tests/default` to pass. The application supplies the sockets, timers and address policy.

## Both libraries

Use the FIN checkout from the AnyTLS section. Configure the `all` profile to expose the [`tau_transfer` umbrella](../../tau_transfer/xmake.lua) and build both static archives.

```sh
xmake f -c -m release --protocol=all --fin_dir="$PWD/build/deps/tauFIN" -o build-all -y
xmake build -a -y
xmake test
```

Expect both suites to pass. If one is missing, check `--protocol` and rerun the configure step with `-c`. When finished, close this terminal or run `unset TAUCLOUD_LOCAL` to avoid carrying the override into other projects.

[← Back to the sensor example](README.md) · [Transfer interfaces](../../tau_transfer/README.md)
