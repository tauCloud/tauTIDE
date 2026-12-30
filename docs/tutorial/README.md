# Choose a transport and test your build

[简体中文](README.zh-CN.md) · [Project home](../../README.md) · [Transfer contracts](../../tau_transfer/README.md)

This lab starts with a local C++ program and ends with the library test suites. Use a POSIX shell on Linux or macOS and a C++23 compiler. Work from the root of your tauTIDE checkout. No TUN interface, peer or user account is required.

## 1. Ask what a protocol carries

Compile a program using [capabilities.hpp](../../tau_transfer/include/tau/transfer/capabilities.hpp) and [connection.hpp](../../tau_transfer/include/tau/transfer/connection.hpp). These two headers use only the standard library. Other headers such as `stream.hpp` require PACE.

```sh
lab=$(mktemp -d)
cat > "$lab/inspect.cpp" <<'CPP'
#include <tau/transfer/capabilities.hpp>
#include <tau/transfer/connection.hpp>
#include <iostream>
#include <string_view>

int main(int argc, char** argv) {
    using namespace tau::transfer;
    if (argc != 2) return 2;
    const std::string_view name = argv[1];
    const auto caps = describe(name);
    std::cout << name << " stream=" << caps.stream
              << " datagram=" << caps.datagram
              << " ip_packet=" << caps.ip_packet << '\n';
    if (!caps.accept) return 1;
    const auto first = next_connection_id();
    const auto second = next_connection_id();
    std::cout << "carriers=" << first << ',' << second << '\n';
}
CPP
c++ -std=c++23 -Itau_transfer/include "$lab/inspect.cpp" -o "$lab/inspect"
"$lab/inspect" anytls
"$lab/inspect" wireguard
```

Expect four lines.

```text
anytls stream=1 datagram=1 ip_packet=0
carriers=1,2
wireguard stream=0 datagram=0 ip_packet=1
carriers=1,2
```

AnyTLS can hand the caller a stream or a datagram session. WireGuard hands it IP packets. The flags describe the protocol interface. They do not test connectivity, compiled targets or account permissions.

Each invocation of `inspect` starts a fresh process, so its local counter starts at 1 again. In a server, allocate **one ID per accepted transport**. If that transport carries ten streams, copy its ID to all ten. The value 0 represents an unreported identity.

**Try a third case.** Run `"$lab/inspect" unknown`. All three flags are zero and the example exits with status 1 before assigning IDs. A misspelled name has the same result. Inspect `describe` to see the recognized names. Keep the lab directory until you are done, then remove the two files below.

```sh
rm "$lab/inspect" "$lab/inspect.cpp"
rmdir "$lab"
```

## 2. Build the packet library first

Install Git and Xmake 3 or later. The first configure step can download dependencies. PACE 1.4.1 supplies the runtime and doctest runs the unit tests. A VPN-only build skips FIN. To use the same package recipes as this walkthrough, start from a fresh checkout and select the [tested registry revision](https://github.com/tauCloud/tauRepo/tree/1dc7b795ba8f2af410d3f49719e8ed2cbe3522a9).

```sh
git clone --no-checkout https://github.com/tauCloud/tauRepo.git build/deps/tauRepo
git -C build/deps/tauRepo checkout --detach 1dc7b795ba8f2af410d3f49719e8ed2cbe3522a9
export TAUCLOUD_LOCAL="$PWD/build/deps"
xmake f -c -m release --protocol=vpn -o build-vpn -y
xmake build -a -y
xmake test
```

Look for `tau_vpn_tests/default` and `passed`. The `-a` matters because the test executable is excluded from a default build. Keep this terminal open for the next step. `TAUCLOUD_LOCAL` points to the **parent directory** of the `tauRepo` checkout.

## 3. Add streams and datagrams

The full profile adds FIN's endpoint codecs. Download the tested release and point `--fin_dir` at the directory containing `net/endpoint.lua`.

```sh
git clone --depth 1 --branch v0.1.0-alpha.2 https://github.com/tauCloud/tauFIN.git build/deps/tauFIN
xmake f -c -m release --protocol=all --fin_dir="$PWD/build/deps/tauFIN" -o build-all -y
xmake build -a -y
xmake test
```

You should now see both `tau_proxy_tests/default` and `tau_vpn_tests/default`. The [umbrella target](../../tau_transfer/xmake.lua) exposes the two libraries together. The libraries remain separate archives. For a single proxy family use `--protocol=anytls`, `--protocol=vless` or `--protocol=hysteria2`. Each of these builds only the proxy test suite.

![Proxy and VPN depend on shared contracts. Proxy additionally uses tau_endpoint.](../diagrams/targets.svg)

## 4. Follow one request into your application

| Handoff | What the application owns |
|---|---|
| [Stream](../../tau_proxy/include/tau/proxy/session.hpp) | `handle_stream` receives a stream, target and user. Check the route and close the stream when finished. To observe the carrier, override `handle_stream_from` as well. |
| [Datagram session](../../tau_transfer/include/tau/transfer/datagram.hpp) | Each message names a peer. Keep at most one send and one receive outstanding on the session's context. |
| [Packet](../../tau_transfer/include/tau/transfer/packet.hpp) | `packet_route` borrows a view for the duration of the call. Copy the bytes if you need them later. A missing destination means the application must not forward the packet to another peer. |

If a target is missing, reconfigure with `-c` and the intended `--protocol`. If Xmake cannot find `net/endpoint.lua`, check the FIN checkout and `--fin_dir`. When finished, close the terminal or unset `TAUCLOUD_LOCAL` to avoid carrying this recipe override into other projects.

[Transfer contracts](../../tau_transfer/README.md) · [Proxy API](../../tau_proxy/README.md) · [VPN API](../../tau_vpn/README.md)
