# tauTIDE

[English](README.md) · 简体中文　|　[动手教程](docs/tutorial/README.zh-CN.md) · [版本说明](RELEASE_NOTES.md) · [许可](LICENSING.md)

**Transport Implementations for Data Exchange** 是一组基于 [PACE](https://github.com/TabNahida/PACE) 的 C++23 库。应用可以用 tauTIDE 收发字节流、数据报或隧道中的 IP 包。谁能使用服务、流量送往哪里，由调用方决定。

> [0.1.0 Alpha 2](RELEASE_NOTES.md) 是测试预览版。开发分支固定使用 PACE 1.4.1。较早版本的说明见 [Alpha 1](https://github.com/tauCloud/tauTIDE/releases/tag/v0.1.0-alpha.1)。

## 先按数据类型选接口

| 应用需要处理什么 | Xmake 目标 | 从这里开始 |
|---|---|---|
| 字节流、数据报、IP 包或连接标识 | `tau_transfer_core` | [公共接口](tau_transfer/README.md) |
| AnyTLS、VLESS（含 Vision 或 REALITY）、Hysteria 2 | `tau_proxy` | [客户端与服务端接口](tau_proxy/README.md) |
| WireGuard 或 IKEv2/IPsec 的协议状态与报文 | `tau_vpn` | [报文与握手接口](tau_vpn/README.md) |
| 同时使用两类协议库 | `tau_transfer` | 默认 `all` 配置的[聚合目标](tau_transfer/xmake.lua) |

![应用选择 tau_proxy 或 tau_vpn，两者共享 tau_transfer_core 和 PACE，只有代理库需要 FIN 的端点编解码。](docs/diagrams/targets.svg)

聚合目标把两个独立静态库传给调用方。`tau_transfer_core` 提供公共头文件和 PACE 依赖。代理服务器通过[回调接口](tau_proxy/include/tau/proxy/session.hpp)交付请求。VPN 调用方负责驱动对端状态、调度计时器和投递报文。

## 本地试用

温度计发来两条读数，采集端约定每个 UDP 数据报只收一条。[运行这个示例](docs/tutorial/README.zh-CN.md)，就能看到为什么 AnyTLS 可以直接接收读数，而 WireGuard 需要完整 IP 包。只需 C++23 编译器。

构建协议库时，按[编译与测试说明](docs/tutorial/build.zh-CN.md)使用 Xmake 3 或更新版本。`--protocol` 可选 `anytls`、`vless`（含 REALITY）、`hysteria2`、`vpn` 或默认的 `all`。可以加 `--tests=n` 跳过测试目标。

单独构建 VPN 时无需检出 FIN。代理库需要将 [tauFIN Alpha 2](https://github.com/tauCloud/tauFIN/tree/v0.1.0-alpha.2) 放在本仓库的同级目录，或通过 `--fin_dir` 指向其根目录。构建只引用 `net/endpoint.lua` 的 `tau_endpoint` 目标，不引入接口路由、协议栈或 TUN 设备。

## 在哪里配置服务

账号策略、设备接入与路径选择见 [tauWAVE](https://github.com/tauCloud/tauWAVE)，反向隧道与 frp 见 [tauPORT](https://github.com/tauCloud/tauPORT)，网站与网关见 [tauEDGE](https://github.com/tauCloud/tauEDGE)。TIDE 管理 WireGuard 对端等协议状态，可以独立于这些服务构建。

## 许可

可以选择 [GPL-3.0-only](LICENSE) 或另行取得[商业许可](LICENSING.md)。[PORT 专用链接许可](PORT-LINKING-LICENSE.md)单独适用于使用未经修改的 TIDE 且满足条件的 PORT 构建。该许可不改变任何人的 GPL 条款，包括修改 TIDE 的用户。

最初从 [tauEDGE 的 bf26abe 提交](https://github.com/tauCloud/tauEDGE/tree/bf26abeb8a3093207a5defbce70d31a6b39485a6)拆分。更早发布的内容仍适用各自原有的许可条款。
