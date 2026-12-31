# 选择接口

[English](README.md) · [tauTIDE](../../README.zh-CN.md) · [构建协议库](build.zh-CN.md)

协议能不能用，先看你的程序手里有什么数据。假设要向 `collector.test:9000` 发两条 UDP 消息，`temp=21` 和 `temp=22`，每条要单独到达。

仓库里有个小程序可以列出各协议是否合适。它只用到一个头文件，不连接网络，在仓库根目录运行：

```sh
mkdir -p build
c++ -std=c++23 -Itau_transfer/include docs/tutorial/readings.cpp -o build/readings
./build/readings anytls wireguard
```

```text
anytls -> two datagrams for collector.test:9000
  temp=21
  temp=22
wireguard -> needs IP packets
```

AnyTLS 提供数据报会话，两条消息调用两次 [`send`](../../tau_transfer/include/tau/transfer/datagram.hpp) 就行，协议会记住每条的边界。WireGuard 要的是完整的 IP 包，得自己先加上 IP 头和 UDP 头。

再看两个不合适的例子：

```sh
./build/readings http mixed
```

- `http` 显示 `needs message framing`。它只传字节流，两条消息可能粘在一起，要自己约定分隔方式。
- `mixed` 显示 `inbound only`。它只能接收连接，不能主动发起。

归纳起来：

| 你的数据 | 选择 |
|---|---|
| TCP 字节流 | `tau_proxy` 里的任意协议 |
| 独立的 UDP 消息 | 支持数据报的代理协议，例如 AnyTLS |
| 来自 TUN 设备的 IP 包 | `tau_vpn` |

自己的程序可以在读取配置时用 [`describe`](../../tau_transfer/include/tau/transfer/capabilities.hpp) 做同样的检查，例如要求 `caps.dial && caps.datagram`。名称不认识时，所有标志都是假。没有编译对应的协议库也能查询。

协议只负责保持消息边界，UDP 消息仍可能丢失。需要发现漏报时，给消息加上序号。

选好之后，[构建协议库](build.zh-CN.md)。
