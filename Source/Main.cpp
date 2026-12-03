#include <cstddef>
#include <fcntl.h>
#include <iostream>
#include <cstdint>
#include <array>
#include <unistd.h>

#include <linux/hidraw.h>
#include <sys/ioctl.h>

#include "Controllers/DualSense/General.hpp"
#include "Controllers/DualSense/Reports.hpp"

auto main() -> std::int32_t
{
    try
    {
        auto fileDesc = ARLL::DualSense::GetFileDesctiptor();

        auto usbReadReport = ARLL::DualSense::UsbReadReport{};

        while (true)
        {
            auto report = std::array<std::byte, 256>{};

            const auto reportSize = ::read(*fileDesc,
                &usbReadReport, sizeof(usbReadReport));
            
            if (reportSize <= 0)
            {
                continue;
            }

            std::cout << "Report size: " << reportSize << '\n';

            if (usbReadReport.L2)
            {
                break;
            }
        }

        std::cout << "End of reading" << std::endl;
    } 
    catch (const std::exception& exp)
    {
        std::cout << "[ARoller::Error] " << exp.what() << std::endl;

        return EXIT_FAILURE;
    }


    return EXIT_SUCCESS;
}
