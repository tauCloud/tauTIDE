#include "hysteria2/write_budget.hpp"

#include <doctest/doctest.h>

TEST_CASE("Hysteria 2 write batches follow the path window without clamping local traffic")
{
    using namespace std::chrono_literals;
    using tau::proxy::hysteria2::detail::write_budget;
    CHECK(write_budget(1ms, 12000, 1ms, 1ms) == 0);
    CHECK(write_budget(80ms, 2400, 80ms, 80ms) == 16384);
    CHECK(write_budget(90ms, 20000, 90ms, 90ms) == 60000);
    CHECK(write_budget(160ms, 256 * 1024, 160ms, 160ms) == 0);
    CHECK(write_budget(160ms, UINT64_MAX, 160ms, 160ms) == 0);
    CHECK(write_budget(90ms, 1024 * 1024, 90ms, 220ms) == 32768);
    CHECK(write_budget(260ms, 1024 * 1024, 90ms, 100ms) == 32768);
    CHECK(write_budget(1ms, 1024 * 1024, 1ms, 4ms) == 0);
    CHECK(write_budget(90ms, UINT64_MAX, 90ms, 90ms, 8) == 73728);
    CHECK(write_budget(90ms, 524288, 90ms, 90ms, 2) > 262144 + 5);
    CHECK(write_budget(200ms, UINT64_MAX, 90ms, 90ms, 8) == 16384);
    CHECK(write_budget(1ms, UINT64_MAX, 1ms, 1ms, 8) == 0);
}
