# tauTIDE

English · [简体中文](README.zh-CN.md)　|　[Hands-on tutorial](docs/tutorial/README.md) · [Release notes](RELEASE_NOTES.md) · [Licensing](LICENSING.md)

**Transport Implementations for Data Exchange** is a set of C++23 libraries built on [PACE](https://github.com/TabNahida/PACE). Use tauTIDE to give your application a stream, a datagram session or a tunnel for IP packets. Your application decides who may use it and where traffic goes.

> [0.1.0 Alpha 2](RELEASE_NOTES.md) is a testing preview. The development branch pins PACE 1.4.1. For older builds, see the [Alpha 1 release notes](https://github.com/tauCloud/tauTIDE/releases/tag/v0.1.0-alpha.1).

## Pick the interface you need

| What your application handles | Xmake target | Start here |
|---|---|---|
| Streams, datagrams, IP packets or connection identities | `tau_transfer_core` | [Public contracts](tau_transfer/README.md) |
| AnyTLS, VLESS with Vision or REALITY, Hysteria 2 | `tau_proxy` | [Client and server interfaces](tau_proxy/README.md) |
| WireGuard or IKEv2/IPsec protocol state and packets | `tau_vpn` | [Packet and handshake APIs](tau_vpn/README.md) |
| Both protocol libraries | `tau_transfer` | [Umbrella target](tau_transfer/xmake.lua) in the default `all` profile |

![An application uses tau_proxy or tau_vpn. Both share tau_transfer_core and PACE. Only the proxy needs FIN endpoint codecs.](docs/diagrams/targets.svg)

The umbrella passes both static archives to consumers. `tau_transfer_core` exports headers and PACE. Each proxy request arrives through a [handler](tau_proxy/include/tau/proxy/session.hpp). A VPN caller drives the peer state, schedules timers and delivers packets.

## Build and test

[Try the tutorial](docs/tutorial/README.md) to inspect the first two headers with a C++23 compiler. For the libraries, install Xmake 3 or later. Run the following from this checkout to build and test the VPN profile on its own.

```sh
xmake f -c -m release --protocol=vpn -o build-vpn -y
xmake build -a -y
xmake test
```

For the full build, put [tauFIN Alpha 2](https://github.com/tauCloud/tauFIN/tree/v0.1.0-alpha.2) beside this checkout or point `--fin_dir` to its root. The proxy needs [tauFIN](https://github.com/tauCloud/tauFIN)'s `net/endpoint.lua` for endpoint codecs. The build omits interface routing, the packet stack and TUN devices.

```sh
xmake f -c -m release --protocol=all --fin_dir=../tauFIN -o build-all -y
xmake build -a -y
xmake test
```

To build one proxy family, replace `all` with `anytls`, `vless` (includes REALITY) or `hysteria2`. Add `--tests=n` only if you want to skip test targets. The [tutorial](docs/tutorial/README.md) explains what to check after switching profiles.

## Where to configure a service

Use [tauWAVE](https://github.com/tauCloud/tauWAVE) for account policy, device access and path selection, [tauPORT](https://github.com/tauCloud/tauPORT) for reverse tunnels and frp, and [tauEDGE](https://github.com/tauCloud/tauEDGE) for a gateway. TIDE owns protocol state such as a WireGuard peer. It builds independently of these services.

## Licensing

Choose [GPL-3.0-only](LICENSE) or arrange a [separate commercial license](LICENSING.md). The [PORT-specific linking license](PORT-LINKING-LICENSE.md) separately covers eligible PORT builds with unmodified TIDE. It does not change the GPL terms for anyone, including users who modify TIDE.

The first extraction comes from [tauEDGE at bf26abe](https://github.com/tauCloud/tauEDGE/tree/bf26abeb8a3093207a5defbce70d31a6b39485a6). Earlier publications retain their original terms.
