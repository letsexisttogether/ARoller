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

struct RGB
{
    std::uint8_t Red{};
    std::uint8_t Green{};
    std::uint8_t Blue{};
};

auto FetchRGB(const std::int32_t argc, char** argv) -> RGB;

auto main(std::int32_t argc, char** argv) -> std::int32_t
{
    try
    {
        auto fileDesc = ARLL::DualSense::GetFileDesctiptor();

        std::cout << "Press L2 to change the color\n";

        while (true)
        {
            auto usbReadReport = ARLL::DualSense::UsbReadReport{};

            const auto reportSize = ::read(*fileDesc,
                &usbReadReport, sizeof(usbReadReport));

            if (reportSize > 0 && usbReadReport.L2)
            {
                break;
            }
        }

        auto usbWriteReport = ARLL::DualSense::UsbWriteReport{};

        const auto rgb = FetchRGB(argc, argv);

        usbWriteReport.ValidFlag1 |= 0x4;
        usbWriteReport.LightbarRed = rgb.Red;
        usbWriteReport.LightbarGreen = rgb.Green;
        usbWriteReport.LightbarBlue = rgb.Blue;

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

auto FetchRGB(const std::int32_t argc, char** argv) -> RGB
{
    auto rgb = RGB{};

    auto FetchSubRGB = [&](std::uint8_t& subRgb, const std::uint8_t index)
    {
        subRgb = ((argc > index) ? (std::atoi(argv[index])) : (subRgb));
    };

    try
    {
        FetchSubRGB(rgb.Red, 1);
        FetchSubRGB(rgb.Green, 2);
        FetchSubRGB(rgb.Blue, 3);
    }
    catch (...)
    {
        throw std::runtime_error{ "Can't fetch colors from the params" };
    }

    return rgb;
}
