# tauTIDE

English · [简体中文](README.zh-CN.md) · [Release notes](RELEASE_NOTES.md) · [Licensing](LICENSING.md)

C++23 libraries for proxy and VPN protocols, built on [PACE](https://github.com/TabNahida/PACE). The library handles the protocol. Your program decides who may use it and where traffic goes.

![Your application uses tau_proxy or tau_vpn. Both depend on the shared interfaces in tau_transfer_core and on PACE. Only tau_proxy also needs tau_endpoint from tauFIN.](docs/diagrams/targets.svg)

| You want to carry | Xmake target | Protocols |
|---|---|---|
| Streams or datagrams | [`tau_proxy`](tau_proxy/README.md) | AnyTLS, VLESS with Vision and REALITY, Hysteria 2 |
| Complete IP packets | [`tau_vpn`](tau_vpn/README.md) | WireGuard, IKEv2/IPsec |
| Both | [`tau_transfer`](tau_transfer/xmake.lua) | Pulls in the two libraries above |

[`tau_transfer_core`](tau_transfer/README.md) is header-only and defines the interfaces they share.

There is no ready-made service here. Use [tauWAVE](https://github.com/tauCloud/tauWAVE) for a proxy or VPN service, [tauPORT](https://github.com/tauCloud/tauPORT) for reverse tunnels and [tauEDGE](https://github.com/tauCloud/tauEDGE) for a gateway.

## Getting started

1. If you are not sure which protocol fits, [choose an interface](docs/tutorial/README.md) first. The example only needs a C++23 compiler.
2. [Build the libraries](docs/tutorial/build.md). `--protocol` accepts `anytls`, `vless`, `hysteria2`, `vpn` or `all`.
3. Start with the [client and server interfaces](tau_proxy/README.md) for proxies, or the [packet and handshake APIs](tau_vpn/README.md) for VPN.

This is [0.1.0 Alpha 2](RELEASE_NOTES.md), a testing preview. The development branch pins PACE 1.4.1.

## License

[GPL-3.0-only](LICENSE) or a [commercial license](LICENSING.md). Eligible tauPORT builds may use unmodified tauTIDE under a [separate linking license](PORT-LINKING-LICENSE.md), which does not change the GPL terms for anyone else. The code was first extracted from [tauEDGE bf26abe](https://github.com/tauCloud/tauEDGE/tree/bf26abeb8a3093207a5defbce70d31a6b39485a6). Earlier publications keep their original terms.
