# Choose an interface

[简体中文](README.zh-CN.md) · [tauTIDE](../../README.md) · [Build the libraries](build.md)

Which protocol fits depends on what data your program has. Say you want to send two UDP messages, `temp=21` and `temp=22`, to `collector.test:9000`, and each has to arrive as its own message.

A small program in the repository shows which protocols can do that. It uses a single header and opens no connections. Run it from the repository root:

```sh
mkdir -p build
c++ -std=c++23 -Itau_transfer/include docs/tutorial/readings.cpp -o build/readings
./build/readings anytls wireguard
```

```text
anytls -> two datagrams for collector.test:9000
  temp=21
  temp=22
wireguard -> needs IP packets
```

AnyTLS offers datagram sessions, so two messages are two calls to [`send`](../../tau_transfer/include/tau/transfer/datagram.hpp) and the protocol keeps them apart. WireGuard wants complete IP packets, so you would have to add the IP and UDP headers yourself.

Here are two that do not fit:

```sh
./build/readings http mixed
```

- `http` prints `needs message framing`. It carries a byte stream, in which two messages can run together, so you would need your own delimiter.
- `mixed` prints `inbound only`. It accepts connections but cannot open one.

In short:

| Your data | Choose |
|---|---|
| A TCP byte stream | Any protocol in `tau_proxy` |
| Separate UDP messages | A proxy protocol with datagrams, such as AnyTLS |
| IP packets from a TUN device | `tau_vpn` |

Your own program can run the same check with [`describe`](../../tau_transfer/include/tau/transfer/capabilities.hpp) when it reads its configuration, for example by requiring `caps.dial && caps.datagram`. For an unknown name every flag is false. It works even if the matching library is not compiled in.

The protocol keeps message boundaries, but a UDP message can still be lost. Add a sequence number if you need to notice that.

Once you have picked one, [build the libraries](build.md).
