#pragma once

#include <algorithm>
#include <chrono>
#include <cstddef>
#include <cstdint>

namespace tau::proxy::hysteria2::detail
{
/// Limit a bulk stream's lead over new streams on a constrained shared QUIC path.
/// Zero leaves batching to the transport on local paths and large windows.
constexpr std::size_t write_budget(std::chrono::microseconds rtt, std::uint64_t window) noexcept
{
    if (rtt < std::chrono::milliseconds(5) || window >= 256 * 1024)
    {
        return 0;
    }
    return std::max<std::size_t>(16 * 1024, 3 * static_cast<std::size_t>(window));
}
} // namespace tau::proxy::hysteria2::detail
