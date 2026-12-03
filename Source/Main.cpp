#include <cstddef>
#include <fcntl.h>
#include <iostream>
#include <cstdint>
#include <array>
#include <unistd.h>

#include <linux/hidraw.h>
#include <sys/ioctl.h>

auto main() -> std::int32_t
{
    try
    {
        auto controllerFileDesc = ::open("/dev/hidraw4", O_RDONLY);

        if (controllerFileDesc == -1)
        {
            throw std::runtime_error
            { 
                "Can't open file for controller" 
            };
        }

        auto deviceInfo = hidraw_devinfo{};

        if (::ioctl(controllerFileDesc, HIDIOCGRAWINFO, &deviceInfo) == -1)
        {
            throw std::runtime_error
            {
                "Can't get controller info"
            };
        }

        std::cout << "Bus type: " << deviceInfo.bustype << " Vendor: "
            << deviceInfo.vendor << " Product: " << deviceInfo.product << '\n';

        /*
        while (true)
        {
            auto report = std::array<std::byte, 256>{};

            const auto reportSize = ::read(controllerFileDesc,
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
        */
    } catch (const std::exception& exp)
    {
        std::cout << "[ARoller::Error] " << exp.what() << std::endl;

        return EXIT_FAILURE;
    }


    return EXIT_SUCCESS;
}
