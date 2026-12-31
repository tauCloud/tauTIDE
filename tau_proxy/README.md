# tau_proxy

[tauTIDE](../README.md) · [中文首页](../README.zh-CN.md) · [Choose an interface](../docs/tutorial/README.md) · [选择接口](../docs/tutorial/README.zh-CN.md)

**代理协议库**　客户端向调用方返回流或数据报会话，服务端在认证后通过 [`server_handler`](include/tau/proxy/session.hpp) 交付请求。路由和账号策略由使用该库的程序管理。构建需要 tauFIN 的端点编解码，详见[代理库构建](../docs/tutorial/build.zh-CN.md#anytls-客户端)。

[AnyTLS](include/tau/proxy/anytls/) · [VLESS](include/tau/proxy/vless/) · [REALITY](include/tau/proxy/reality/) · [Hysteria 2](include/tau/proxy/hysteria2/)

Encrypted proxy protocols for tauCloud projects. The current library implements AnyTLS, VLESS with
REALITY and Vision, Hysteria 2. See [the roadmap](https://github.com/tauCloud/tauEDGE/blob/ddd48e4be06cadb7695f8850147c31f5d3563514/docs/PLAN.md) for planned protocols and transports.

Uses [tau_transfer](../tau_transfer/README.md) and [PACE](https://github.com/TabNahida/PACE). It has no configuration format, no accounts and no
routing: callers pass C++ structs and receive callbacks. Namespace `tau::proxy`, xmake target `tau_proxy`.

## Common interfaces / 共享接口

| Header | Purpose |
|---|---|
| [address.hpp](include/tau/proxy/address.hpp) | Destinations and SOCKS/VLESS address codecs |
| [uuid.hpp](include/tau/proxy/uuid.hpp) | UUIDs, including Xray's UUIDv5 mapping of non-UUID IDs |
| [session.hpp](include/tau/proxy/session.hpp) | Type-erased `stream`, full-cone `datagram_session` and the `server_handler` callback for authenticated requests |

Servers never route or dial; clients return streams and datagram sessions and can run over a caller-provided transport
(outbound chaining).

## AnyTLS

The library implements version 2 of anytls-go / sing-anytls. The server terminates TLS (users
{name, password}, certificate and key from PEM, ALPN), pushes its padding scheme, demultiplexes streams to
`handle_stream` and hands sing-box UDP-over-TCP (v2 and legacy) to `handle_datagram`; an optional fallback receives
the decrypted bytes of a failed login replayed. The client runs over TCP or a caller's transport with TLS (SNI, CA,
pin or insecure), idle-session reuse, padding of the first packets, optional heartbeats and UDP-over-TCP. As in the
reference, a slow stream consumer stops its session from reading (bounded per-stream buffer), and FIN closes a stream
in both directions.

## VLESS

The server and client implement the VLESS wire format over any byte stream. The server covers the tcp and
udp commands and Mux.Cool with XUDP (full cone, GlobalID rebinding within the same account and context),
applies Xray's user and flow rules, and returns connections that fail before authentication so the caller can fall back.

**XTLS Vision**
(`xtls-rprx-vision`) pads the inner TLS handshake and switches each direction to raw copy, as Xray does; it runs on
REALITY or PACE TLS 1.3 connections. The client does TCP, udp-command UDP, XUDP,
and TCP with Vision over an `xtls_connection`.

## REALITY

The server runs on caller-accepted TCP streams. It authenticates the ClientHello (SNI,
sealed session id, version, clock, short id), answers authenticated clients with a TLS 1.3 handshake mirrored from
the borrowed site (its ServerHello and record sizes, with the HMAC-signed Ed25519 certificate), and splices everyone
else to the real site. Its TLS 1.3 server side is a minimal key schedule and record layer on `pace::crypto`.
Migration to the PACE 1.1 server hooks is pending. The [REALITY client](https://github.com/tauCloud/tauEDGE/blob/ddd48e4be06cadb7695f8850147c31f5d3563514/docs/REALITY.md)
uses the PACE Chrome preset, authenticates the peer proof and supports VLESS with or without Vision.

## Hysteria 2

The library uses native QUIC and HTTP/3 from PACE. The server authenticates with the HTTP/3
`POST https://hysteria/auth` exchange (status 233), by password or "name:password"; every other request gets a 404
or the caller's masquerade `pace::http::handler`. TCP streams (frame 0x401) go to `handle_stream`, UDP sessions in
QUIC DATAGRAMs (wire-compatible fragmentation, with up to 16 interleaved packet IDs per session for five seconds, 256 fragment slots and 65,535 pending payload bytes) to `handle_datagram`. The client keeps one
connection per server, reopened after loss, with fast open, keep-alive, certificate pinning, port hopping and
chaining over a `datagram_session`. Both ends support Salamander obfuscation (a PACE packet transform) and bandwidth
negotiation. A negotiated rate selects Brutal. Without one, the CLI server defaults to CUBIC and the client
uses BBR. Set `congestion_control = "bbr"` on the inbound to restore BBR, or `ignore_client_bandwidth = true`
to force automatic bandwidth detection on both ends. Library users can opt into CUBIC with `server_options::use_cubic`.
Use `server::bind` for a native PACE listener without obfuscation or a Salamander listener when configured. PACE 1.3.3 provides HTTP/3 handoff,
QUIC PINGs and port switching. Bidirectional UDP and fragmented replies are covered in [tauEDGE integration tests](https://github.com/tauCloud/tauEDGE/blob/ddd48e4be06cadb7695f8850147c31f5d3563514/scripts/interop.sh).
The Hysteria 2 server sets a fallback peer frame limit of 1200 bytes when the official client omits it
with Chrome emulation disabled. Explicit limits take precedence. The client keeps standard negotiation
([PACE #59](https://github.com/TabNahida/PACE/issues/59)).

For application-owned UDP ports, `server::listen_on` accepts a PACE injected port. Its owner feeds QUIC packets to the listener on the same event loop and handles discovery separately. The [cross-project loopback test](https://github.com/tauCloud/tauEDGE/blob/ddd48e4be06cadb7695f8850147c31f5d3563514/edge/tests/hysteria2_peer_tests.cpp) exercises an ICE path supplied by tauWAVE. The [Realms v1 library](include/tau/proxy/hysteria2/realm.hpp) provides the Hello/ACK exchange for authorized numeric endpoints. Use `realm::open` in a client transport factory and keep the original server name for certificate verification. A single-peer server can call `realm::punch` before starting QUIC. Rendezvous signaling and concurrent attempt dispatch are still pending.

## Test targets / 测试目标

The libFuzzer targets in `fuzz/` cover AnyTLS, Hysteria 2 and VLESS (`xmake f --fuzz=y` with clang).
