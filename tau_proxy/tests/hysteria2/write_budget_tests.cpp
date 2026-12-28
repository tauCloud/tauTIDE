#include "hysteria2/write_budget.hpp"

#include <doctest/doctest.h>

TEST_CASE("Hysteria 2 write batches follow the path window without clamping local traffic")
{
    using namespace std::chrono_literals;
    using tau::proxy::hysteria2::detail::write_budget;
    CHECK(write_budget(1ms, 12000) == 0);
    CHECK(write_budget(80ms, 2400) == 16384);
    CHECK(write_budget(90ms, 20000) == 60000);
    CHECK(write_budget(160ms, 256 * 1024) == 0);
    CHECK(write_budget(160ms, UINT64_MAX) == 0);
}
