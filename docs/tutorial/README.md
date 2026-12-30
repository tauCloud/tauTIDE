# Can I send two sensor readings as two messages?

[简体中文](README.zh-CN.md) · [Home](../../README.md) · [Build the libraries](build.md)

A sensor reports `temp=21` and then `temp=22`. The collector expects one reading per UDP datagram. Your application already has the destination and both readings. **Which outbound interface takes exactly that input?**

Run this local check from the tauTIDE root with a C++23 compiler. It uses one header and opens no network connections.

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

Pick **AnyTLS** for this input. It exposes a datagram session to your application. WireGuard operates one layer lower. It would require the complete IP packets, including IP and UDP headers.

## Follow the two readings

The output above is a plan. In a running application the path would be

```text
temp=21 ──► send(peer, first)   ──┐                  ┌──► UDP [temp=21]
                                 ├── AnyTLS ────────┤
temp=22 ──► send(peer, second)  ──┘                  └──► UDP [temp=22]
```

1. The application opens an AnyTLS datagram session. It uses the collector's address as `peer` and waits for one [`send`](../../tau_transfer/include/tau/transfer/datagram.hpp) to finish before starting the next.
2. AnyTLS carries the messages over a TCP connection. Its framing tells the other end where each reading stops.
3. The proxy server passes the session to [`handle_datagram`](../../tau_proxy/include/tau/proxy/session.hpp). The receiving application checks the destination and forwards each allowed reading to the collector.

Message boundaries and delivery are different properties. A datagram can still be lost. If the collector must detect a missed reading, include a sequence number in each message.

## Change just the protocol name

```sh
./build/readings http mixed
```

`http` prints `needs message framing`. A byte stream can return both readings in one read or split one reading across reads. Your application would have to agree on a delimiter or length with its peer.

`mixed` prints `inbound only`. It can accept datagrams but cannot initiate this outbound. This is why [the example](readings.cpp) checks `dial` before `datagram`.

## Use the check in your application

At configuration time, call [`describe`](../../tau_transfer/include/tau/transfer/capabilities.hpp) with the configured protocol name. For this sender, accept only `caps.dial && caps.datagram`. An unknown name sets every flag to false.

`describe` knows the interface shape even if the corresponding library is absent. To use the AnyTLS client, [build the proxy target](build.md) and test it before connecting. Account permissions and destination policy remain with your application.

[Read the example](readings.cpp) · [Build and test →](build.md)
