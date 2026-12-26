#pragma once

#include <tau/net/endpoint.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <expected>
#include <span>
#include <string>
#include <string_view>
#include <variant>
#include <vector>

namespace tau::proxy
{
using net::destination;
using net::format_host;
using net::host;
using net::ipv4_address;
using net::ipv6_address;
using net::parse_destination;

/// Wire value of each address kind. Protocols disagree: SOCKS5, Trojan, Shadowsocks and Hysteria2's
/// UDP use 1/3/4, VLESS and VMess use 1/2/3.
struct address_codes
{
    std::uint8_t ipv4;
    std::uint8_t domain;
    std::uint8_t ipv6;
};
inline constexpr address_codes socks_address_codes{1, 3, 4};
inline constexpr address_codes vless_address_codes{1, 2, 3};

/// Order of the port relative to the address on the wire.
enum class port_position
{
    after_address,  ///< SOCKS5, Trojan, Shadowsocks: type, address, port
    before_address, ///< VLESS, VMess: port, type, address
};

enum class decode_error
{
    need_more,        ///< The buffer ends inside the address; read more and retry.
    unknown_type,     ///< Address type byte matches none of the codes.
    invalid_domain,   ///< Empty domain, or a domain containing a NUL byte.
};

struct decoded_destination
{
    tau::proxy::destination destination;
    std::size_t consumed = 0; ///< Bytes of the input that belong to the address.
};

/// Append the wire form of `value`. Throws std::length_error for a domain longer than 255 bytes.
void encode_destination(std::vector<std::byte>& out, const destination& value, address_codes codes,
                        port_position order = port_position::after_address);

/// Decode a destination from the start of `in`. `need_more` means the address is incomplete.
[[nodiscard]] std::expected<decoded_destination, decode_error> decode_destination(
    std::span<const std::byte> in, address_codes codes, port_position order = port_position::after_address);
} // namespace tau::proxy
