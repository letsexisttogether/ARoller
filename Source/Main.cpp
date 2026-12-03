#include <cstddef>
#include <fcntl.h>
#include <iostream>
#include <cstdint>
#include <array>
#include <unistd.h>

#include <linux/hidraw.h>
#include <sys/ioctl.h>

#include <Controllers/DualSense/General.hpp>

auto main() -> std::int32_t
{
    try
    {
        const auto fileDesc = ARLL::DualSense::GetFileDesctiptor();

        while (true)
        {
            auto report = std::array<std::byte, 256>{};

            const auto reportSize = ::read(fileDesc,
                report.data(), report.size());
            
            if (reportSize <= 0)
            {
                continue;
            }

            std::cout << "Report size: " << reportSize << '\n';

            for (auto i = 0uz, end = static_cast<std::size_t>(reportSize);
                i < end; ++i)
            {
                std::cout << static_cast<std::uint16_t>(report[i]) << ' ';
            }
            std::cout << '\n';

        }
    } catch (const std::exception& exp)
    {
        std::cout << "[ARoller::Error] " << exp.what() << std::endl;

        return EXIT_FAILURE;
    }


    return EXIT_SUCCESS;
}
