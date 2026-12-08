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

    ASYSDefineIsGet(UsbReadReport, DPadUp, GetDPadButtonValue(0, 1, 7));
    ASYSDefineIsGet(UsbReadReport, DPadRight, GetDPadButtonValue(1, 2, 3));
    ASYSDefineIsGet(UsbReadReport, DPadDown, GetDPadButtonValue(3, 4, 5));
    ASYSDefineIsGet(UsbReadReport, DPadLeft, GetDPadButtonValue(5, 6, 7));
    ASYSDefineIsGet(UsbReadReport, DPadNeutral, GetDPadButtonValue(8));

    ASYSDefineIsGet(UsbReadReport, SquarePressed, GetNormalButtonValue(4));
    ASYSDefineIsGet(UsbReadReport, CrossPressed, GetNormalButtonValue(5));
    ASYSDefineIsGet(UsbReadReport, CirclePressed, GetNormalButtonValue(6));
    ASYSDefineIsGet(UsbReadReport, TrianglePressed, GetNormalButtonValue(7));

    ASYSDefineIsGet(UsbReadReport, L1Pressed, GetSpecialButtonValue(0));
    ASYSDefineIsGet(UsbReadReport, R1Pressed, GetSpecialButtonValue(1));

    ASYSDefineIsGet(UsbReadReport, L2Pressed, GetSpecialButtonValue(2));
    ASYSDefineIsGet(UsbReadReport, R2Pressed, GetSpecialButtonValue(3));

    ASYSDefineIsGet(UsbReadReport, CreatePressed, GetSpecialButtonValue(4));
    ASYSDefineIsGet(UsbReadReport, OptionsPressed, GetSpecialButtonValue(5));

    ASYSDefineIsGet(UsbReadReport, L3Pressed, GetSpecialButtonValue(6));
    ASYSDefineIsGet(UsbReadReport, R3Pressed, GetSpecialButtonValue(7));

    ASYSDefineIsGet(UsbReadReport, PSPressed, GetUniqueButtonValue(0));
    ASYSDefineIsGet(UsbReadReport, TouchpadPressed, GetUniqueButtonValue(1));
    ASYSDefineIsGet(UsbReadReport, MicMute, GetUniqueButtonValue(2));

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
