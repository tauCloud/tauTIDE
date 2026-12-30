# 选择传输接口并验证构建

[English](README.md) · [项目首页](../../README.zh-CN.md) · [传输接口](../../tau_transfer/README.md)

从一个本地 C++ 小程序开始，最后运行协议库测试。准备 Linux 或 macOS、POSIX shell 和 C++23 编译器。在 tauTIDE 仓库根目录执行下列命令。无需创建 TUN 接口、配置远端节点或注册服务账号。

## 1. 查看协议能承载什么

用 [capabilities.hpp](../../tau_transfer/include/tau/transfer/capabilities.hpp) 和 [connection.hpp](../../tau_transfer/include/tau/transfer/connection.hpp) 编译小程序。这两个头文件只使用标准库。`stream.hpp` 等其他头文件还需要 PACE。

```sh
lab=$(mktemp -d)
cat > "$lab/inspect.cpp" <<'CPP'
#include <tau/transfer/capabilities.hpp>
#include <tau/transfer/connection.hpp>
#include <iostream>
#include <string_view>

int main(int argc, char** argv) {
    using namespace tau::transfer;
    if (argc != 2) return 2;
    const std::string_view name = argv[1];
    const auto caps = describe(name);
    std::cout << name << " stream=" << caps.stream
              << " datagram=" << caps.datagram
              << " ip_packet=" << caps.ip_packet << '\n';
    if (!caps.accept) return 1;
    const auto first = next_connection_id();
    const auto second = next_connection_id();
    std::cout << "carriers=" << first << ',' << second << '\n';
}
CPP
c++ -std=c++23 -Itau_transfer/include "$lab/inspect.cpp" -o "$lab/inspect"
"$lab/inspect" anytls
"$lab/inspect" wireguard
```

预期输出四行。

```text
anytls stream=1 datagram=1 ip_packet=0
carriers=1,2
wireguard stream=0 datagram=0 ip_packet=1
carriers=1,2
```

AnyTLS 可以向调用方交付字节流或数据报会话，WireGuard 交付的是 IP 包。这些标志描述的是协议接口。要确认网络可达、目标已编译或账号有权限，还需分别验证。

每次执行 `inspect` 都会启动新进程，所以计数器重新从 1 开始。服务端应为**每条接入连接**分配一个标识。同一连接承载十条流时，这十条流共用同一个标识。0 表示没有报告连接标识。

**再试一种输入。** 执行 `"$lab/inspect" unknown`。三个标志都会变成 0，示例在分配标识之前以状态码 1 结束。名称拼错也会得到相同结果。可以打开 `describe` 查看支持的名称。实验结束后，用下方命令清理两个临时文件。

```sh
rm "$lab/inspect" "$lab/inspect.cpp"
rmdir "$lab"
```

## 2. 先构建处理 IP 包的库

安装 Git 和 Xmake 3 或更新版本。首次配置可能会下载依赖。PACE 1.4.1 提供运行时，单元测试使用 doctest。只构建 VPN 时不需要 FIN。若要使用本教程验证过的配方，请在全新检出的仓库中选择[这个配方版本](https://github.com/tauCloud/tauRepo/tree/1dc7b795ba8f2af410d3f49719e8ed2cbe3522a9)。

```sh
git clone --no-checkout https://github.com/tauCloud/tauRepo.git build/deps/tauRepo
git -C build/deps/tauRepo checkout --detach 1dc7b795ba8f2af410d3f49719e8ed2cbe3522a9
export TAUCLOUD_LOCAL="$PWD/build/deps"
xmake f -c -m release --protocol=vpn -o build-vpn -y
xmake build -a -y
xmake test
```

测试结果中应有 `tau_vpn_tests/default` 和 `passed`。默认构建会跳过测试程序，所以这里使用 `-a`。请留在同一个终端继续。`TAUCLOUD_LOCAL` 指向 `tauRepo` 的**上级目录**。

## 3. 加入字节流和数据报

完整配置增加了 FIN 的端点编解码。检出已验证的版本，使用 `--fin_dir` 指向包含 `net/endpoint.lua` 的目录。

```sh
git clone --depth 1 --branch v0.1.0-alpha.2 https://github.com/tauCloud/tauFIN.git build/deps/tauFIN
xmake f -c -m release --protocol=all --fin_dir="$PWD/build/deps/tauFIN" -o build-all -y
xmake build -a -y
xmake test
```

现在应同时看到 `tau_proxy_tests/default` 和 `tau_vpn_tests/default`。[聚合目标](../../tau_transfer/xmake.lua)让调用方一次引入两类库，构建产物仍然是两个独立静态库。只需要一种代理时可改用 `--protocol=anytls`、`--protocol=vless` 或 `--protocol=hysteria2`，这三种配置只构建代理测试套件。

![两类协议库都使用公共接口，代理库还依赖 tau_endpoint。](../diagrams/targets.svg)

## 4. 跟踪一次请求如何交给应用

| 交付对象 | 调用方负责什么 |
|---|---|
| [字节流](../../tau_proxy/include/tau/proxy/session.hpp) | `handle_stream` 收到流、目标和用户。检查路由并在结束时关闭流。如果还需要底层连接信息，同时重写 `handle_stream_from`。 |
| [数据报会话](../../tau_transfer/include/tau/transfer/datagram.hpp) | 每个报文都携带对端信息。在会话所属的上下文中，最多同时挂起一个发送和一个接收操作。 |
| [IP 包](../../tau_transfer/include/tau/transfer/packet.hpp) | `packet_route` 只在调用期间借用数据视图。需要延后处理时先复制字节。未返回目标时，应用不得把包转给其他对端。 |

如果找不到目标，用 `-c` 和所需的 `--protocol` 重新配置。缺少 `net/endpoint.lua` 时，检查 FIN 的检出目录和 `--fin_dir`。完成后关闭这个终端或执行 `unset TAUCLOUD_LOCAL`，避免其他项目沿用本次的配方目录。

[传输接口](../../tau_transfer/README.md) · [代理库](../../tau_proxy/README.md) · [VPN 库](../../tau_vpn/README.md)
