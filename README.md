# tauTIDE

**Transport Implementations for Data Exchange**

tauTIDE provides reusable client and server implementations of network protocols. Applications can select the protocols they need and exchange byte streams, datagrams or IP packets.

## Scope

- Define common transport interfaces and capabilities over [PACE](https://github.com/TabNahida/PACE).
- Implement proxy protocols including VLESS, AnyTLS and Hysteria 2, and packet tunnels including WireGuard and IKEv2/IPsec.
- Provide protocol framing and session primitives for integrations such as frp.

Applications own account mapping, service registration, routing policy and billing. Protocol implementations can operate independently of TUN devices and the [tauFIN](https://github.com/tauCloud/tauFIN) stack.

## Status

This repository is being prepared for extraction. The current code lives in tauEDGE under [tau_transfer](https://github.com/tauCloud/tauEDGE/tree/bf26abeb8a3093207a5defbce70d31a6b39485a6/libs/tau_transfer), [tau_proxy](https://github.com/tauCloud/tauEDGE/tree/bf26abeb8a3093207a5defbce70d31a6b39485a6/libs/tau_proxy) and [tau_vpn](https://github.com/tauCloud/tauEDGE/tree/bf26abeb8a3093207a5defbce70d31a6b39485a6/libs/tau_vpn). No standalone tauTIDE package has been published.
