# 两条温度读数，怎么让采集端分开收到？

[English](README.md) · [首页](../../README.zh-CN.md) · [构建协议库](build.zh-CN.md)

温度计先后上报 `temp=21` 和 `temp=22`，采集端约定每个 UDP 数据报里只放一条读数。你的程序手里有目标地址和两段文本。**选哪个出站接口，才能直接交给它这两段数据？**

在 tauTIDE 仓库根目录，用 C++23 编译器运行下面的本地检查。只用一个头文件，整个过程不连接网络。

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

这份输入可以选 **AnyTLS**。它向程序提供数据报会话，两条读数可以分两次提交。WireGuard 接收的是完整 IP 包，还需要 IP 头和 UDP 头。

## 两条读数怎么走

上面的程序只打印发送计划。接入实际服务后，数据经过下面这条路径。

```text
temp=21 ──► send(peer, first)   ──┐                  ┌──► UDP [temp=21]
                                 ├── AnyTLS ────────┤
temp=22 ──► send(peer, second)  ──┘                  └──► UDP [temp=22]
```

1. 程序建立 AnyTLS 数据报会话。把采集端地址作为 `peer`，用一次 [`send`](../../tau_transfer/include/tau/transfer/datagram.hpp) 提交第一条，等它完成后再提交第二条。
2. AnyTLS 用 TCP 连接传输消息。协议记录每条消息的边界，对端据此分开两条读数。
3. 代理服务端通过 [`handle_datagram`](../../tau_proxy/include/tau/proxy/session.hpp) 把会话交给应用。接收侧应用检查目标是否允许访问，再逐条转发到采集端。

消息边界和送达是两件事。UDP 数据报仍可能丢失。采集端需要发现漏报时，可以给每条读数加上序号。

## 只换协议名再试一次

```sh
./build/readings http mixed
```

`http` 显示 `needs message framing`。从字节流读取时，一次可能读到两条，也可能只读到半条。如果用它传输，收发双方就得约定分隔符或长度字段。

`mixed` 显示 `inbound only`。它能接收数据报，却不能主动建立这条出站连接。因此[示例程序](readings.cpp)会先检查 `dial`，再检查 `datagram`。

## 把判断用到自己的程序里

读取配置时，把协议名交给 [`describe`](../../tau_transfer/include/tau/transfer/capabilities.hpp)。这个温度上报程序只接受满足 `caps.dial && caps.datagram` 的选项。未知名称会让所有标志都为假。

即使当前没有编译对应的协议库，`describe` 也能说明接口支持什么。要真正使用 AnyTLS 客户端，下一步是[构建并测试代理库](build.zh-CN.md)。账号权限和目标访问策略仍由应用负责。

[查看完整示例](readings.cpp) · [构建与测试 →](build.zh-CN.md)
