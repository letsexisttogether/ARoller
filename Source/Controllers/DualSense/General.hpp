#pragma once

#include <filesystem>
#include <cstdint>
#include <exception>

#include <fcntl.h>
#include <linux/input.h>
#include <linux/hidraw.h>
#include <sys/ioctl.h>
#include <unistd.h>

namespace ARLL::DualSense
{
    inline auto GetFileDesctiptor() -> std::int32_t
    {
        namespace fs = std::filesystem;

        const auto devDirPath = fs::path("/dev");

        if (!fs::exists(devDirPath) || !fs::is_directory(devDirPath))
        {
            const auto message = devDirPath.string() + " is not found ";
            throw std::runtime_error{ message }; 
        }

        constexpr auto hidrawNaming = "hidraw";

        for (const auto& file : fs::directory_iterator(devDirPath))
        {
            const auto fileName = file.path().string();

            if (!fileName.starts_with("hidraw"))
            {
                continue;
            }

            auto fileDesc = ::open(fileName.c_str(), O_RDONLY);

            auto deviceInfo = hidraw_devinfo{};

            if (::ioctl(fileDesc, HIDIOCGRAWINFO, &deviceInfo) == -1)
            {
                continue;
            }

            constexpr auto busUsbType = 0x3;

            constexpr auto vendorID = 0x054C;
            constexpr auto productID = 0x0CE6;
            // constexpr auto edgeProductID = 0x0DF2;

            if (deviceInfo.bustype == busUsbType
                && deviceInfo.vendor == vendorID
                && deviceInfo.product == productID)
            {
                return fileDesc;
            }

            ::close(fileDesc);
        }

        return -1;
    }
};
