# 按数据路径构建协议库

[English](build.md) · [温度上报教程](README.zh-CN.md) · [首页](../../README.zh-CN.md)

[温度上报示例](readings.cpp)只用到 `capabilities.hpp`。要接入实际的 AnyTLS 客户端，还要构建 `tau_proxy`。下面选择 `anytls` 即可。如果应用已经在处理完整 IP 包，可以选择 `vpn`。

![两类协议库都使用公共接口，代理库还依赖 tau_endpoint。](../diagrams/targets.svg)

## 首次准备

在 Linux 或 macOS 上全新检出 tauTIDE。准备好 Git、Xmake 3 或更新版本和 C++23 工具链。以下命令为 PACE 1.4.1 选定[已验证的配方版本](https://github.com/tauCloud/tauRepo/tree/1dc7b795ba8f2af410d3f49719e8ed2cbe3522a9)。请在仓库根目录用同一个终端操作。

```sh
git clone --no-checkout https://github.com/tauCloud/tauRepo.git build/deps/tauRepo
git -C build/deps/tauRepo checkout --detach 1dc7b795ba8f2af410d3f49719e8ed2cbe3522a9
export TAUCLOUD_LOCAL="$PWD/build/deps"
```

下面选一种构建即可。`-a` 会同时编译 Xmake 默认跳过的测试程序。

## AnyTLS 客户端

[代理库](../../tau_proxy/README.md)通过 FIN 的端点编解码处理 `collector.test:9000` 一类的地址。`--fin_dir` 要指向包含 `net/endpoint.lua` 的目录。

```sh
git clone --depth 1 --branch v0.1.0-alpha.2 https://github.com/tauCloud/tauFIN.git build/deps/tauFIN
xmake f -c -m release --protocol=anytls --fin_dir="$PWD/build/deps/tauFIN" -o build-anytls -y
xmake build -a -y
xmake test
```

结果中应有 `tau_proxy_tests/default` 和 `passed`。在自己的 Xmake 工程中加载[代理库目标](../../tau_proxy/xmake.lua)后，把 `add_deps("tau_proxy")` 加入应用目标即可引用该库。

## 只构建 VPN

[VPN 库](../../tau_vpn/README.md)处理 IP 包，可以跳过检出 FIN 的步骤。

```sh
xmake f -c -m release --protocol=vpn -o build-vpn -y
xmake build -a -y
xmake test
```

预期 `tau_vpn_tests/default` 通过。套接字、计时器和地址策略由应用提供。

## 同时构建两类库

沿用 AnyTLS 小节检出的 FIN。选择 `all`，就能通过[聚合目标 `tau_transfer`](../../tau_transfer/xmake.lua) 一次引用两个独立的静态库。

```sh
xmake f -c -m release --protocol=all --fin_dir="$PWD/build/deps/tauFIN" -o build-all -y
xmake build -a -y
xmake test
```

预期两个测试套件都通过。如果只看到一个，请检查 `--protocol` 并带 `-c` 重新配置。完成后关闭终端或执行 `unset TAUCLOUD_LOCAL`，避免其他项目沿用本次配方目录。

[← 回到温度上报示例](README.zh-CN.md) · [传输接口](../../tau_transfer/README.md)
