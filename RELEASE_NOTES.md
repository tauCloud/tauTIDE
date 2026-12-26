# tauTIDE 0.1.0 Alpha 1

Compose byte streams, datagrams and IP packets with PACE 1.3.4. Select `--protocol=anytls`, `vless`, `hysteria2`, `vpn` or `all`. VLESS includes REALITY. The VPN target contains WireGuard and IKEv2/ESP protocol implementations.

Account policy and routing live in tauWAVE. Tunnel publication and frp live in tauPORT. Native VPN compatibility remains experimental.

See LICENSE and LICENSING.md for GPL-3.0-only and separate commercial terms. PORT-LINKING-LICENSE.md covers the separate grant for qualifying PORT combinations.

## Build from source

Place [tauFIN](https://github.com/tauCloud/tauFIN/tree/v0.1.0-alpha.1) next to this checkout. The source bundle already includes the required sibling directories.

Use Xmake 3 and a C++23 compiler. From the tauTIDE directory run

```sh
xmake f -c -m release -y
xmake build -a -y
xmake test
```

Verify the source bundle against `SHA256SUMS`. Interfaces and configuration may change before stable release. [Build and integration guide](https://github.com/tauCloud/tauTIDE/blob/v0.1.0-alpha.1/README.md).
