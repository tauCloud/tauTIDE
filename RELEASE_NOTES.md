# tauTIDE 0.1.0 Alpha 2

Build encrypted stream, datagram and IP-packet transports with PACE 1.3.4. Native VPN compatibility remains experimental.

## Changes since Alpha 1

- A VPN-only build now works without a tauFIN checkout. Run `xmake f -c -m release --protocol=vpn -y` to select WireGuard and IKEv2/ESP.
- Proxy builds use FIN's `tau_endpoint` codecs. They skip interface routing, TUN devices and the packet stack. Choose `--protocol=anytls`, `vless` (including REALITY) or `hysteria2` for one family.
- The repository now follows PACE's clang-format rules.

Account policy and routing live in tauWAVE. Tunnel publication and frp live in tauPORT. See LICENSE and LICENSING.md for GPL-3.0-only and separate commercial terms. PORT-LINKING-LICENSE.md covers the separate grant for qualifying PORT combinations.

## Build from source

For the default build, place [tauFIN](https://github.com/tauCloud/tauFIN/tree/v0.1.0-alpha.2) next to this checkout. The source bundle already includes the required sibling directories.

Use Xmake 3 and a C++23 compiler. From the tauTIDE directory run

```sh
xmake f -c -m release -y
xmake build -a -y
xmake test
```

Verify the source bundle against `SHA256SUMS`. Interfaces and configuration may change before stable release. [Build and integration guide](https://github.com/tauCloud/tauTIDE/blob/v0.1.0-alpha.2/README.md).

[All changes since Alpha 1](https://github.com/tauCloud/tauTIDE/compare/v0.1.0-alpha.1...v0.1.0-alpha.2)
