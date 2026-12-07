#include "Reports.hpp"

namespace ARLL::DualSense
{
    ASYSDefineGet(UsbReadReport, ID, ID);

    ASYSDefineGet(UsbReadReport, LeftStickX, LeftStickX);
    ASYSDefineGet(UsbReadReport, LeftStickY, LeftStickY);

    ASYSDefineGet(UsbReadReport, RightStickX, RightStickX);
    ASYSDefineGet(UsbReadReport, RightStickY, RightStickY);

    ASYSDefineGet(UsbReadReport, L2Analogue, L2);
    ASYSDefineGet(UsbReadReport, R2Analogue, R2);

    ASYSDefineGet(UsbReadReport, SequenceNumber, SequenceNumber);

    ASYSDefineGet(UsbReadReport, DPadUp, GetDPadButtonValue(0, 1, 7));
    ASYSDefineGet(UsbReadReport, DPadRight, GetDPadButtonValue(1, 2, 3));
    ASYSDefineGet(UsbReadReport, DPadDown, GetDPadButtonValue(3, 4, 5));
    ASYSDefineGet(UsbReadReport, DPadLeft, GetDPadButtonValue(5, 6, 7));
    ASYSDefineGet(UsbReadReport, IsDPadNeutral, GetDPadButtonValue(8));

    ASYSDefineGet(UsbReadReport, IsSquarePressed, GetNormalButtonValue(3));
    ASYSDefineGet(UsbReadReport, IsCrossPressed, GetNormalButtonValue(4));
    ASYSDefineGet(UsbReadReport, IsCirclePressed, GetNormalButtonValue(5));
    ASYSDefineGet(UsbReadReport, IsTrianglePressed, GetNormalButtonValue(6));

    ASYSDefineGet(UsbReadReport, IsL1Pressed, GetSpecialButtonValue(0));
    ASYSDefineGet(UsbReadReport, IsR1Pressed, GetSpecialButtonValue(1));

    ASYSDefineGet(UsbReadReport, IsL2Pressed, GetSpecialButtonValue(2));
    ASYSDefineGet(UsbReadReport, IsR2Pressed, GetSpecialButtonValue(3));

    ASYSDefineGet(UsbReadReport, IsCreatePressed, GetSpecialButtonValue(4));
    ASYSDefineGet(UsbReadReport, IsOptionsPressed, GetSpecialButtonValue(5));

    ASYSDefineGet(UsbReadReport, IsL3Pressed, GetSpecialButtonValue(6));
    ASYSDefineGet(UsbReadReport, IsR3Pressed, GetSpecialButtonValue(7));

    ASYSDefineGet(UsbReadReport, IsPSPressed, GetUniqueButtonValue(0));
    ASYSDefineGet(UsbReadReport, IsTouchpadPressed, GetUniqueButtonValue(0));
    ASYSDefineGet(UsbReadReport, IsMicMute, GetUniqueButtonValue(0));

    auto UsbReadReport::GetButtonValue(const std::uint8_t index,
        const std::uint8_t bit) const noexcept -> bool
    {
        return Buttons[index] & (1 << bit);
    }

    template <class... _Values>
    auto UsbReadReport::GetDPadButtonValue(const _Values... values)
        const noexcept -> bool
    {
        const auto buttonsLowerBits = Buttons[0] & 0xFu;

        return ((buttonsLowerBits == values) || ...); 
    }

    auto UsbReadReport::GetNormalButtonValue(const std::uint8_t bit)
        const noexcept -> bool
    {
        return GetButtonValue(0, bit);
    }

    auto UsbReadReport::GetSpecialButtonValue(const std::uint8_t bit)
        const noexcept -> bool
    {
        return GetButtonValue(1, bit);
    }
    auto UsbReadReport::GetUniqueButtonValue(const std::uint8_t bit)
        const noexcept -> bool
    {
        return GetButtonValue(2, bit);
    }
};
