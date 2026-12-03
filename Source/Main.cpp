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

        auto usbWriteReport = ARLL::DualSense::UsbWriteReport{};

        usbWriteReport.ValidFlag1 |= 0x4;
        usbWriteReport.LightbarRed = 0;
        usbWriteReport.LightbarGreen = 255;
        usbWriteReport.LightbarBlue = 0;

        if (::write(*fileDesc, &usbWriteReport, sizeof(usbWriteReport)) == -1)
        {
            throw std::runtime_error{ "Write was not cool" };
        }
        std::cout << "Write is cool" << std::endl;
    } 
    catch (const std::exception& exp)
    {
        std::cout << "[ARoller::Error] " << exp.what() << std::endl;

        return EXIT_FAILURE;
    }


    return EXIT_SUCCESS;
}
