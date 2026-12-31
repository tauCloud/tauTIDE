# tau_transfer

[tauTIDE](../README.md) · [中文首页](../README.zh-CN.md) · [Choose an interface](../docs/tutorial/README.md) · [选择接口](../docs/tutorial/README.zh-CN.md)

**公共接口**　先按应用需要处理的数据类型选择头文件。字节流使用 `stream`，独立消息使用 `datagram_session`，需要保留内容的 IP 包使用 `packet`。连接标识只在当前进程内有效。同一底层连接承载的多条流共享标识，设备授权和路由由调用方负责。

Use the xmake target `tau_transfer` for the proxy and VPN libraries together, or `tau_transfer_core` for the public headers and PACE alone. The full build keeps `tau_proxy` and `tau_vpn` as separate archives. The gateway-only build uses the headers without linking the protocol servers.

| Header under `tau/transfer/` | Contract |
|---|---|
| `capabilities.hpp` | `describe(type)` declares dial, accept, reverse-open and payload support. An IP tunnel or a full-duplex stream alone grants no reverse-open capability. |
| `stream.hpp` | `stream` satisfies `pace::byte_stream`. Use `make_stream` to wrap a concrete stream once. |
| `datagram.hpp` | `datagram_session<Peer>` names the peer on each message. Protocol and node addresses retain their own representations. |
| `detour_socket.hpp` | QUIC packet I/O over an existing datagram session for Hysteria 2 and HTTP/3. |
| `packet.hpp` | `packet` owns bytes. The synchronous `packet_route` callback borrows a decrypted IP packet and maps an authenticated ingress index to an optional destination index. |
| `connection.hpp` | `next_connection_id()` identifies one accepted transport for local diagnostics. Copy the ID to all streams on that transport. |

The node owns account mapping, routing policy, device leases and traffic statistics. The IP packet callback does not grant access on its own. The caller supplies the packet switch and enforces the result. See [the roadmap](https://github.com/tauCloud/tauEDGE/blob/ddd48e4be06cadb7695f8850147c31f5d3563514/docs/PLAN.md#142-连接分级路由和可选设备身份).
