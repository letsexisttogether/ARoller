#pragma once

#include <cstdint>

#pragma pack(push, 1)

namespace ARLL::DualSense
{
    struct TouchPoint
    {
        std::uint8_t Contact{};
        std::uint8_t XLow{};
        std::uint8_t XHighYLow{};
        std::uint8_t YHigh{};
    };
    static_assert(sizeof(TouchPoint) == 4);

    struct UsbReadReport
    {
        std::uint8_t ID{};

        std::uint8_t LeftStickX{};
        std::uint8_t LeftStickY{};

        std::uint8_t RightStickX{};
        std::uint8_t RightStickY{};

        std::uint8_t L2{};
        std::uint8_t R2{};

        std::uint8_t SequenceNumber{};

        std::uint8_t Buttons[4]{};

        std::uint8_t Reserved1[4]{};

        std::int16_t Gyroscope[3]{};
        std::int16_t Accelerometer[3]{};

        std::uint32_t SensorTimestamp{};

        std::uint8_t Reserved2{};

        TouchPoint TouchPoints[2]{};

        std::uint8_t Reserved3[12]{};

        std::uint8_t Status[3]{};

        std::uint8_t Reserved4[8]{};
    };
    static_assert(sizeof(UsbReadReport) == 64);

    struct UsbWriteReport
    {
        std::uint8_t ID{ 0x02 };

        std::uint8_t ValidFlag0{};
        std::uint8_t ValidFlag1{};

        std::uint8_t MotorRight{};
        std::uint8_t MotorLeft{};

        std::uint8_t Reserved1[4]{};

        std::uint8_t MuteButtonLED{};
        std::uint8_t PowerSaveControl{};

        std::uint8_t RightAdaptiveTriggerMode{};
        std::uint8_t RightAdaptiveTriggerParams[10]{};

        std::uint8_t LeftAdaptiveTriggerMode{};
        std::uint8_t LeftAdaptiveTriggerParams[10]{};

        std::uint8_t Reserved2[6]{};

        std::uint8_t ValidFlag2{};

        std::uint8_t Reserved3[2]{};

        std::uint8_t LightbarSetup{};
        std::uint8_t LEDBrightness{};
        std::uint8_t PlayerLEDs{};

        std::uint8_t LightbarRed{};
        std::uint8_t LightbarGreen{};
        std::uint8_t LightbarBlue{};

        std::uint8_t Reserved[15]{};
    };

    static_assert(sizeof(UsbWriteReport) == 63);
};

#pragma pack(pop)
