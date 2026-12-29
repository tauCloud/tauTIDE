# tauTIDE

[0.1.0 Alpha 2](RELEASE_NOTES.md) is a testing preview. [Alpha 1 release notes](https://github.com/tauCloud/tauTIDE/releases/tag/v0.1.0-alpha.1) remain available.

**Transport Implementations for Data Exchange**

Client and server protocol implementations over [PACE](https://github.com/TabNahida/PACE). Use the `tau_transfer` umbrella target or select the libraries you need.

| Target | Interface |
|---|---|
| [tau_transfer_core](tau_transfer/README.md) | Byte streams, datagrams, IP packets and connection identities |
| [tau_proxy](tau_proxy/README.md) | AnyTLS, VLESS, REALITY, Vision and Hysteria 2 |
| [tau_vpn](tau_vpn/README.md) | WireGuard and IKEv2/IPsec packet and handshake primitives |

Protocol state such as a WireGuard peer belongs here. Account policy and generic path selection belong to [tauWAVE](https://github.com/tauCloud/tauWAVE). Reverse tunnels and frp belong to [tauPORT](https://github.com/tauCloud/tauPORT). TIDE has no dependency on either or on a TUN device.

## Build and test

Use Xmake 3 or later and a C++23 compiler. PACE is pinned to 1.3.11. Proxy targets use the `tau_endpoint` target from [tauFIN](https://github.com/tauCloud/tauFIN). Place [FIN Alpha 2](https://github.com/tauCloud/tauFIN/tree/v0.1.0-alpha.2) with `net/endpoint.lua` next to this repository or set `--fin_dir=PATH`. Interface routes, TUN devices and the packet stack stay out of these builds.

Choose `--protocol=anytls`, `vless` (with REALITY), `hysteria2` or `vpn` for a restricted build. The default `all` enables the umbrella target. A VPN-only build (`xmake f -c -m release --protocol=vpn -y`) needs no FIN checkout.

```sh
xmake f -m debug -y
xmake build -a
xmake test
```

## Licensing

Choose [GPL-3.0-only](LICENSE) or arrange a [separate commercial license](LICENSING.md). The [PORT-specific linking license](PORT-LINKING-LICENSE.md) separately covers eligible PORT builds with unmodified TIDE. It does not change the GPL terms for anyone, including users who modify TIDE.


The first extraction comes from [tauEDGE at bf26abe](https://github.com/tauCloud/tauEDGE/tree/bf26abeb8a3093207a5defbce70d31a6b39485a6). Earlier publications retain their original terms.
