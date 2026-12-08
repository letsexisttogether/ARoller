#include "Application.hpp"

#include <iostream>
#include <cstdlib>
#include <exception>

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

namespace
{
    struct RGB
    {
        std::uint8_t Red{};
        std::uint8_t Green{};
        std::uint8_t Blue{};
    };

    auto FetchRGB(const std::int32_t argc, const char* const * const argv) 
        -> RGB;

    auto PrintPressedButtons(const ARLL::DualSense::UsbReadReport& report)
        -> void;
};

namespace ARLL 
{
    auto Application::GetApplication() -> Application&
    {
        static auto app = Application{};

        return app;
    }

    Application::Application() noexcept
    {
        try
        {
            m_IsInit = true;
        }
        catch (std::exception& exp)
        {
            std::cerr << "[AGSR::Init] Failed" << std::endl;
        }
    }

    auto Application::Execute() -> std::int32_t
    {
        if (!m_IsInit)
        {
            return EXIT_FAILURE;
        }

        try
        {
            auto fileDesc = ARLL::DualSense::GetFileDesctiptor();

            std::cout << "Press L2 to change the color\n";

            while (true)
            {
                auto usbReadReport = ARLL::DualSense::UsbReadReport{};

                const auto reportSize = ::read(*fileDesc,
                    &usbReadReport, sizeof(usbReadReport));

                PrintPressedButtons(usbReadReport);

                if (reportSize > 0 && usbReadReport.GetL2Analogue() > 128)
                {
                    break;
                }
            }

            auto usbWriteReport = ARLL::DualSense::UsbWriteReport{};

            const auto rgb = FetchRGB(m_Argc, m_Argv);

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


    auto Application::SetArgs(const std::int32_t argc,
        const char* const * const argv) -> void
    {
        m_Argc = argc;
        m_Argv = argv;
    }
};

namespace
{
    auto FetchRGB(const std::int32_t argc, const char* const * const argv) 
        -> RGB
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

    auto PrintPressedButtons(const ARLL::DualSense::UsbReadReport& report)
        -> void
    {
        auto anyPressed = false;

        const auto Print = [&anyPressed](const bool pressed, const char* name)
        {
            if (!pressed)
            {
                return;
            }

            if (anyPressed)
            {
                std::cout << " + ";
            }

            std::cout << name;
            anyPressed = true;
        };

        std::cout << "Sequence: " << static_cast<std::uint16_t>
            (report.GetSequenceNumber()) << ' ';

        Print(report.IsDPadUp(),    "D-Pad Up");
        Print(report.IsDPadRight(), "D-Pad Right");
        Print(report.IsDPadDown(),  "D-Pad Down");
        Print(report.IsDPadLeft(),  "D-Pad Left");

        Print(report.IsSquarePressed(),   "Square");
        Print(report.IsCrossPressed(),    "Cross");
        Print(report.IsCirclePressed(),   "Circle");
        Print(report.IsTrianglePressed(), "Triangle");

        Print(report.IsL1Pressed(), "L1");
        Print(report.IsR1Pressed(), "R1");

        Print(report.IsL2Pressed(), "L2");
        Print(report.IsR2Pressed(), "R2");

        Print(report.IsCreatePressed(),  "Create");
        Print(report.IsOptionsPressed(), "Options");

        Print(report.IsL3Pressed(), "L3");
        Print(report.IsR3Pressed(), "R3");

        Print(report.IsPSPressed(),       "PS");
        Print(report.IsTouchpadPressed(), "Touchpad");
        Print(report.IsMicMute(),         "Mic");

        if (!anyPressed)
        {
            std::cout << "No buttons pressed";
        }

        std::cout << '\n';
    }
};
