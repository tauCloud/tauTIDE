#pragma once

// Hysteria 2 client and server over loopback QUIC.
#include <pace/http3.hpp>
#include <pace/runtime.hpp>
#include "data/certs.hpp"

#include <array>
#include <chrono>
#include <cstddef>
#include <cstring>
#include <set>
#include <string>
#include <vector>

#include <doctest/doctest.h>
#include <tau/proxy/hysteria2/client.hpp>
#include <tau/proxy/hysteria2/protocol.hpp>
#include <tau/proxy/hysteria2/realm.hpp>
#include <tau/proxy/hysteria2/server.hpp>

namespace hy2 = tau::proxy::hysteria2;
using namespace std::chrono_literals;
using tau::proxy::destination;

namespace
{
std::span<const std::byte> bytes(std::string_view text)
{
    return std::as_bytes(std::span(text.data(), text.size()));
}

std::string text(std::span<const std::byte> in)
{
    return {reinterpret_cast<const char*>(in.data()), in.size()};
}

// Echoes TCP streams and UDP datagrams; refuses TCP port 9 by dropping the stream untouched.
struct echo_handler final : tau::proxy::server_handler
{
    std::vector<destination> targets;
    std::vector<std::string> users;
    int sessions = 0;

    pace::task<void> handle_stream(
        std::unique_ptr<tau::proxy::stream> client,
        destination target,
        std::string user
    ) override
    {
        targets.push_back(target);
        users.push_back(user);
        if (target.port == 9)
        {
            client->close();
            co_return;
        }
        std::array<std::byte, 4096> buffer{};
        for (;;)
        {
            const auto count = co_await client->read_some(buffer);
            if (count == 0)
            {
                break;
            }
            co_await client->write_all(std::span(buffer).first(count));
        }
        co_await client->shutdown_write();
        client->close();
    }

    pace::task<void> handle_datagram(std::unique_ptr<tau::proxy::datagram_session> session, std::string user) override
    {
        users.push_back(user);
        ++sessions;
        std::vector<std::byte> buffer(65536);
        for (;;)
        {
            const auto received = co_await session->receive(buffer);
            co_await session->send(received.peer, std::span(buffer).first(received.size));
        }
    }
};

pace::udp::endpoint loopback(std::uint16_t port)
{
    pace::udp::endpoint endpoint;
    endpoint.address = "127.0.0.1";
    endpoint.port = port;
    return endpoint;
}

std::shared_ptr<const pace::crypto::trust_store> test_trust()
{
    auto store = std::make_shared<pace::crypto::trust_store>(pace::crypto::trust_roots::none);
    store->add_root(pace::crypto::certificates_from_pem(hysteria2_test::ca_pem).front());
    return store;
}

hy2::server_options server_settings()
{
    hy2::server_options options;
    options.certificate_pem = hysteria2_test::localhost_pem;
    options.private_key_pem = hysteria2_test::localhost_key;
    options.users = {{"alice", "alice-secret"}, {"Bob", "bob-secret"}};
    return options;
}

hy2::client_options client_settings(std::uint16_t port)
{
    hy2::client_options options;
    options.server = loopback(port);
    options.server_name = "localhost";
    options.trust = test_trust();
    options.auth = "alice-secret";
    return options;
}

pace::task<std::string> read_all(tau::proxy::stream& stream)
{
    std::string out;
    std::array<std::byte, 4096> buffer{};
    for (;;)
    {
        const auto count = co_await stream.read_some(buffer);
        if (count == 0)
        {
            co_return out;
        }
        out += text(std::span(buffer).first(count));
    }
}

// The error a task fails with, if any. Keeps co_await out of doctest's macros.
template <class Task>
pace::task<std::optional<std::error_code>> failure_of(Task work)
{
    try
    {
        (void)co_await std::move(work);
    }
    catch (const std::system_error& error)
    {
        co_return error.code();
    }
    co_return std::nullopt;
}

pace::task<std::string> echo(tau::proxy::stream& stream, std::string_view payload)
{
    co_await stream.write_all(bytes(payload));
    co_await stream.shutdown_write();
    co_return co_await read_all(stream);
}
} // namespace
