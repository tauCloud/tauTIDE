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

## 编译与测试

可以先按[动手教程](docs/tutorial/README.zh-CN.md)用 C++23 编译器试用两个头文件。构建完整库还需要 Xmake 3 或更新版本。在仓库根目录执行下面的命令即可单独构建和测试 VPN 库。

```sh
xmake f -c -m release --protocol=vpn -o build-vpn -y
xmake build -a -y
xmake test
```

完整构建需要将 [tauFIN Alpha 2](https://github.com/tauCloud/tauFIN/tree/v0.1.0-alpha.2) 放在本仓库的同级目录，或通过 `--fin_dir` 指向其根目录。代理库只引用 [tauFIN](https://github.com/tauCloud/tauFIN) 的 `net/endpoint.lua` 获取端点编解码，不引入接口路由、协议栈或 TUN 设备。

```sh
xmake f -c -m release --protocol=all --fin_dir=../tauFIN -o build-all -y
xmake build -a -y
xmake test
```

只需要一种代理时，将 `all` 换成 `anytls`、`vless`（包含 REALITY）或 `hysteria2`。不构建测试目标时可加 `--tests=n`。切换配置后的验证步骤见[教程](docs/tutorial/README.zh-CN.md)。

## 在哪里配置服务

账号策略、设备接入与路径选择见 [tauWAVE](https://github.com/tauCloud/tauWAVE)，反向隧道与 frp 见 [tauPORT](https://github.com/tauCloud/tauPORT)，网站与网关见 [tauEDGE](https://github.com/tauCloud/tauEDGE)。TIDE 管理 WireGuard 对端等协议状态，可以独立于这些服务构建。

## 许可

可以选择 [GPL-3.0-only](LICENSE) 或另行取得[商业许可](LICENSING.md)。[PORT 专用链接许可](PORT-LINKING-LICENSE.md)单独适用于使用未经修改的 TIDE 且满足条件的 PORT 构建。该许可不改变任何人的 GPL 条款，包括修改 TIDE 的用户。

最初从 [tauEDGE 的 bf26abe 提交](https://github.com/tauCloud/tauEDGE/tree/bf26abeb8a3093207a5defbce70d31a6b39485a6)拆分。更早发布的内容仍适用各自原有的许可条款。
