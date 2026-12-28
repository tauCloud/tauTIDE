#pragma once

#include <algorithm>
#include <chrono>
#include <cstddef>
#include <cstdint>

namespace tau::proxy::hysteria2::detail
{
/// Limit a bulk stream's lead over new streams on a constrained shared QUIC path.
/// Zero leaves batching to the transport on local paths and large windows.
constexpr std::size_t write_budget(
    std::chrono::microseconds rtt,
    std::uint64_t window,
    std::chrono::microseconds baseline,
    std::chrono::microseconds latest,
    std::size_t streams = 1
) noexcept
{
    if (rtt < std::chrono::milliseconds(5))
    {
        return 0;
    }
    // A warm connection can start many new streams before any RTT feedback.
    // Divide the initial burst among them, then tighten it when queuing grows.
    const auto delay = std::max(rtt, latest);
    const auto congested = baseline.count() > 0 && delay > std::chrono::milliseconds(100) && delay / 2 > baseline;
    if (!congested && streams <= 1 && window >= 256 * 1024)
    {
        return 0;
    }
    // Leave room for headers around two concurrent 256 KiB transfers. Forcing
    // a drain for just their last few bytes costs an extra round trip.
    const auto share = (congested ? 128u : 576u) * 1024u / std::max<std::size_t>(1, streams);
    const auto cap = congested ? std::min<std::size_t>(share, 32 * 1024) : share;
    const auto batch = 3 * std::min<std::uint64_t>(window, cap);
    return std::max<std::size_t>(16 * 1024, std::min<std::uint64_t>(cap, batch));
}
} // namespace tau::proxy::hysteria2::detail
