#pragma once

#include <cstddef>
#include <cstdint>

#include "Utility/GSetters.hpp"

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

    class UsbReadReport
    {
    public:
        ASYSDeclareGet(std::uint8_t, ID);

        ASYSDeclareGet(std::uint8_t, LeftStickX);
        ASYSDeclareGet(std::uint8_t, LeftStickY);

        ASYSDeclareGet(std::uint8_t, RightStickX);
        ASYSDeclareGet(std::uint8_t, RightStickY);

        ASYSDeclareGet(std::uint8_t, L2Analogue);
        ASYSDeclareGet(std::uint8_t, R2Analogue);

        ASYSDeclareGet(std::uint8_t, SequenceNumber);

        ASYSDeclareGet(bool, DPadUp);
        ASYSDeclareGet(bool, DPadRight);
        ASYSDeclareGet(bool, DPadDown);
        ASYSDeclareGet(bool, DPadLeft);
        ASYSDeclareGet(bool, IsDPadNeutral);

        ASYSDeclareGet(bool, IsSquarePressed);
        ASYSDeclareGet(bool, IsCrossPressed);
        ASYSDeclareGet(bool, IsCirclePressed);
        ASYSDeclareGet(bool, IsTrianglePressed);

        ASYSDeclareGet(bool, DPadNeutral);

        ASYSDeclareGet(bool, IsL1Pressed);
        ASYSDeclareGet(bool, IsR1Pressed);

        ASYSDeclareGet(bool, IsL2Pressed);
        ASYSDeclareGet(bool, IsR2Pressed);

        ASYSDeclareGet(bool, IsCreatePressed);
        ASYSDeclareGet(bool, IsOptionsPressed);

        ASYSDeclareGet(bool, IsL3Pressed);
        ASYSDeclareGet(bool, IsR3Pressed);

        ASYSDeclareGet(bool, IsPSPressed);
        ASYSDeclareGet(bool, IsTouchpadPressed);
        ASYSDeclareGet(bool, IsMicMute);

    private:
        auto GetButtonValue(const std::uint8_t index,
            const std::uint8_t bit) const noexcept -> bool;

        template <class... _Values>
        auto GetDPadButtonValue(const _Values... values)
            const noexcept -> bool;

        auto GetNormalButtonValue(const std::uint8_t bit)
            const noexcept -> bool;
        auto GetSpecialButtonValue(const std::uint8_t bit)
            const noexcept -> bool;
        auto GetUniqueButtonValue(const std::uint8_t bit)
            const noexcept -> bool;

    private:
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

        std::uint8_t Status{};

        std::uint8_t Reserved4[10]{};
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
