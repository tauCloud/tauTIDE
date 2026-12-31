# tauTIDE

[English](README.md) · 简体中文 · [版本说明](RELEASE_NOTES.md) · [许可](LICENSING.md)

代理和 VPN 协议的 C++23 库，基于 [PACE](https://github.com/TabNahida/PACE)。协议由库处理，谁能使用、流量去哪里由你的程序决定。

![应用使用 tau_proxy 或 tau_vpn。两者都依赖公共接口 tau_transfer_core 和 PACE，只有 tau_proxy 还需要 tauFIN 的 tau_endpoint。](docs/diagrams/targets.zh-CN.svg)

| 要传输的数据 | Xmake 目标 | 协议 |
|---|---|---|
| 字节流或数据报 | [`tau_proxy`](tau_proxy/README.md) | AnyTLS、VLESS（含 Vision 和 REALITY）、Hysteria 2 |
| 完整的 IP 包 | [`tau_vpn`](tau_vpn/README.md) | WireGuard、IKEv2/IPsec |
| 两种都要 | [`tau_transfer`](tau_transfer/xmake.lua) | 同时引入上面两个库 |

[`tau_transfer_core`](tau_transfer/README.md) 只有头文件，定义两类库共用的接口。

这里没有可以直接运行的服务。需要代理或 VPN 服务时用 [tauWAVE](https://github.com/tauCloud/tauWAVE)，需要反向隧道时用 [tauPORT](https://github.com/tauCloud/tauPORT)，需要网关时用 [tauEDGE](https://github.com/tauCloud/tauEDGE)。

## 使用

1. 不确定用哪种协议时，先看[选择接口](docs/tutorial/README.zh-CN.md)，只要一个 C++23 编译器就能运行示例。
2. 按[构建协议库](docs/tutorial/build.zh-CN.md)编译。`--protocol` 可选 `anytls`、`vless`、`hysteria2`、`vpn` 或 `all`。
3. 代理库从[客户端和服务端接口](tau_proxy/README.md)开始，VPN 库从[报文与握手接口](tau_vpn/README.md)开始。

当前是 [0.1.0 Alpha 2](RELEASE_NOTES.md) 测试预览版，开发分支固定使用 PACE 1.4.1。

## 许可

[GPL-3.0-only](LICENSE) 或[商业许可](LICENSING.md)。满足条件的 tauPORT 构建可以按[专用链接许可](PORT-LINKING-LICENSE.md)使用未修改的 tauTIDE，其他人的 GPL 条款不受影响。代码最初拆分自 [tauEDGE bf26abe](https://github.com/tauCloud/tauEDGE/tree/bf26abeb8a3093207a5defbce70d31a6b39485a6)，更早发布的内容沿用原有条款。
