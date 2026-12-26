#include <algorithm>
#include <charconv>
#include <format>
#include <stdexcept>

#include <tau/proxy/address.hpp>

namespace tau::proxy
{
namespace
{
void put_port(std::vector<std::byte>& out, std::uint16_t port)
{
    out.push_back(static_cast<std::byte>(port >> 8));
    out.push_back(static_cast<std::byte>(port & 0xff));
}

std::uint16_t get_port(std::span<const std::byte> in)
{
    return static_cast<std::uint16_t>(std::to_integer<unsigned>(in[0]) << 8 | std::to_integer<unsigned>(in[1]));
}
} // namespace

void encode_destination(std::vector<std::byte>& out, const destination& value, address_codes codes, port_position order)
{
    if (order == port_position::before_address)
    {
        put_port(out, value.port);
    }
    if (const auto* v4 = std::get_if<ipv4_address>(&value.host))
    {
        out.push_back(static_cast<std::byte>(codes.ipv4));
        for (auto b : v4->bytes)
        {
            out.push_back(static_cast<std::byte>(b));
        }
    }
    else if (const auto* v6 = std::get_if<ipv6_address>(&value.host))
    {
        out.push_back(static_cast<std::byte>(codes.ipv6));
        for (auto b : v6->bytes)
        {
            out.push_back(static_cast<std::byte>(b));
        }
    }
    else
    {
        const auto& domain = std::get<std::string>(value.host);
        if (domain.empty() || domain.size() > 255)
        {
            throw std::length_error("proxy destination domain must be 1..255 bytes");
        }
        out.push_back(static_cast<std::byte>(codes.domain));
        out.push_back(static_cast<std::byte>(domain.size()));
        for (char c : domain)
        {
            out.push_back(static_cast<std::byte>(c));
        }
    }
    if (order == port_position::after_address)
    {
        put_port(out, value.port);
    }
}

std::expected<decoded_destination, decode_error> decode_destination(
    std::span<const std::byte> in,
    address_codes codes,
    port_position order
)
{
    std::size_t offset = 0;
    std::uint16_t port = 0;
    if (order == port_position::before_address)
    {
        if (in.size() < 2)
        {
            return std::unexpected(decode_error::need_more);
        }
        port = get_port(in);
        offset = 2;
    }
    if (in.size() <= offset)
    {
        return std::unexpected(decode_error::need_more);
    }
    const auto type = std::to_integer<std::uint8_t>(in[offset++]);
    destination result;
    if (type == codes.ipv4 || type == codes.ipv6)
    {
        const std::size_t length = type == codes.ipv4 ? 4 : 16;
        if (in.size() < offset + length)
        {
            return std::unexpected(decode_error::need_more);
        }
        if (type == codes.ipv4)
        {
            ipv4_address address;
            std::transform(
                in.begin() + offset,
                in.begin() + offset + 4,
                address.bytes.begin(),
                [](std::byte b) { return std::to_integer<std::uint8_t>(b); }
            );
            result.host = address;
        }
        else
        {
            ipv6_address address;
            std::transform(
                in.begin() + offset,
                in.begin() + offset + 16,
                address.bytes.begin(),
                [](std::byte b) { return std::to_integer<std::uint8_t>(b); }
            );
            result.host = address;
        }
        offset += length;
    }
    else if (type == codes.domain)
    {
        if (in.size() <= offset)
        {
            return std::unexpected(decode_error::need_more);
        }
        const auto length = std::to_integer<std::size_t>(in[offset++]);
        if (length == 0)
        {
            return std::unexpected(decode_error::invalid_domain);
        }
        if (in.size() < offset + length)
        {
            return std::unexpected(decode_error::need_more);
        }
        std::string domain(length, '\0');
        std::transform(
            in.begin() + offset,
            in.begin() + offset + length,
            domain.begin(),
            [](std::byte b) { return static_cast<char>(b); }
        );
        if (domain.find('\0') != std::string::npos)
        {
            return std::unexpected(decode_error::invalid_domain);
        }
        result.host = std::move(domain);
        offset += length;
    }
    else
    {
        return std::unexpected(decode_error::unknown_type);
    }
    if (order == port_position::after_address)
    {
        if (in.size() < offset + 2)
        {
            return std::unexpected(decode_error::need_more);
        }
        port = get_port(in.subspan(offset));
        offset += 2;
    }
    result.port = port;
    return decoded_destination{std::move(result), offset};
}
} // namespace tau::proxy
