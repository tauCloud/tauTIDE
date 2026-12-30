// Dry run. Compare the outbound interfaces before opening a connection.
#include <tau/transfer/capabilities.hpp>

#include <iostream>
#include <string_view>

namespace
{
void plan(std::string_view protocol)
{
    const auto caps = tau::transfer::describe(protocol);
    std::cout << protocol << " -> ";
    if (!caps.dial)
    {
        std::cout << (caps.accept ? "inbound only" : "unknown protocol") << '\n';
    }
    else if (caps.datagram)
    {
        std::cout << "two datagrams for collector.test:9000\n";
        for (const auto reading : {"temp=21", "temp=22"})
        {
            std::cout << "  " << reading << '\n';
        }
    }
    else if (caps.ip_packet)
    {
        std::cout << "needs IP packets\n";
    }
    else
    {
        std::cout << "needs message framing\n";
    }
}
} // namespace

int main(int argc, char** argv)
{
    if (argc < 2)
    {
        std::cerr << "usage: readings PROTOCOL [PROTOCOL ...]\n";
        return 2;
    }
    for (int i = 1; i < argc; ++i)
    {
        plan(argv[i]);
    }
}
