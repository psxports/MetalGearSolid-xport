#include "batch.h"

uint32 sub_80017298(void)
{
    FUNCTION_MARKER(0x80017298, "SLUS_005.94");
    return r_u32(0x800ADAB0);
}

void sub_800326DC(void)
{
    FUNCTION_MARKER(0x800326DC, "SLUS_005.94");
    w_u32(0x800AE210, 0);
}

void sub_8003F29C(void)
{
    FUNCTION_MARKER(0x8003F29C, "SLUS_005.94");
    w_u32(0x800AE25C, 0);
}

void sub_8003F978(void)
{
    FUNCTION_MARKER(0x8003F978, "SLUS_005.94");
    w_u32(0x800AE260, 0);
}

uint32 sub_8003F984(void)
{
    FUNCTION_MARKER(0x8003F984, "SLUS_005.94");
    return r_u32(0x800AE260);
}

uint32 sub_80040388(sint32 selection)
{
    sint32 item;
    uint32 flags;
    uint32 mask;

    FUNCTION_MARKER(0x80040388, "SLUS_005.94");
    item = r_s16(0x800B7536);
    flags = r_u16(0x8009FCEE + ((uint32)item << 1));
    if (flags & 1)
    {
        flags = r_u16(0x8009FCD6 + ((uint32)selection << 1));
        if (flags & 0x200)
            return 1;
    }
    flags = r_u32(0x800AE1D0);
    if ((flags & 0x10000) && selection == 9)
        return 1;
    flags = r_u32(0x800AE1D0);
    if ((flags & 0x40) && selection == 4)
        return 1;
    flags = r_u32(0x800ADB44);
    if ((flags & 0x800001) && selection == 3)
        return 1;
    flags = r_u32(0x800A1BBC);
    if (flags && (selection == 4 || selection == 9))
        return 1;
    flags = r_u32(0x800AE164);
    mask = (uint32)1 << ((uint32)selection & 31);
    return (flags & mask) != 0;
}

uint32 sub_8003DA30(sint32 selection)
{
    sint32 weapon;
    uint32 flags;
    uint32 mask;

    FUNCTION_MARKER(0x8003DA30, "SLUS_005.94");
    weapon = r_s16(0x800B7534);
    flags = r_u16(0x8009FCD6 + ((uint32)weapon << 1));
    if (flags & 0x200)
    {
        flags = r_u16(0x8009FCEE + ((uint32)selection << 1));
        if (flags & 1)
            return 1;
    }
    flags = r_u32(0x800AE1D0);
    if ((flags & 0x42) && (uint32)selection - 2 < 3)
        return 1;
    flags = r_u32(0x800A1BBC);
    if (flags)
    {
        if ((uint32)selection - 2 < 3 || selection == 1 || selection == 12)
            return 1;
    }
    flags = r_u32(0x800AE1A8);
    mask = (uint32)1 << ((uint32)selection & 31);
    return (flags & mask) != 0;
}

uint32 sub_8003F850(uint32 state_address, sint32 direction)
{
    uint32 count;
    uint32 adjustment;
    uint32 selected;
    uint32 numerator;
    sint32 divisor;

    FUNCTION_MARKER(0x8003F850, "SLUS_005.94");
    count = r_u32(state_address);
    adjustment = direction > 0 ? count - 1 : count + 1;
    selected = r_u32(state_address + 4);
    divisor = r_s32(state_address);
    numerator = selected + adjustment;
    if (!divisor || (divisor == -1 && numerator == 0x80000000))
        abort();
    w_u32(state_address + 4, (sint32)numerator % divisor);
    return numerator;
}

uint32 sub_8003F8A0(uint32 state_address, sint32 direction, sint32 duration)
{
    sint32 dividend;
    sint32 step;
    uint32 callback;

    FUNCTION_MARKER(0x8003F8A0, "SLUS_005.94");
    dividend = (sint32)((uint32)direction << 8);
    if (!duration || (duration == -1 && dividend == (sint32)0x80000000))
        abort();
    step = dividend / duration;
    w_u32(state_address + 16, duration);
    w_u32(state_address + 20, step);
    callback = direction > 0 ? 0x8003F798 : 0x8003F7F4;
    w_u32(state_address + 28, callback);
    sub_8003F850(state_address, direction);
    return play_ui_sound(0, 63, 23);
}

uint32 sub_8003F924(uint32 state_address)
{
    uint32 timer;
    uint32 callback;
    uint32 step;

    FUNCTION_MARKER(0x8003F924, "SLUS_005.94");
    timer = r_u32(state_address + 16);
    if ((sint32)timer <= 0)
        return 0;
    --timer;
    w_u32(state_address + 16, timer);
    if (timer)
    {
        callback = r_u32(state_address + 28);
        step = r_u32(state_address + 20);
        if (callback == 0x8003F798)
            sub_8003F798(state_address, step, callback);
        else if (callback == 0x8003F7F4)
            sub_8003F7F4(state_address, step, callback);
        else
            psx_dispatch_guest_call(callback, 2, state_address, step, 0);
        return 1;
    }
    sub_8003F610(state_address);
    return 0;
}

uint32 sub_8003FB1C(uint32 state_address, uint32 pad_address)
{
    uint32 scrolling_address;
    uint32 descriptor;
    uint32 active;
    uint32 forward;
    uint32 backward;
    uint32 buttons;
    uint32 result;
    uint32 delay_word;
    sint32 delay;
    sint32 direction;

    FUNCTION_MARKER(0x8003FB1C, "SLUS_005.94");
    scrolling_address = r_u32(state_address + 12);
    descriptor = r_u32(state_address + 8);
    active = sub_8003F924(scrolling_address);
    forward = r_u32(descriptor + 8);
    backward = r_u32(descriptor + 12);
    buttons = r_u16(pad_address + 2);
    result = buttons & forward;
    if (buttons & (forward | backward))
    {
        direction = result ? 1 : -1;
        if (!active)
        {
            sub_8003F8A0(scrolling_address, direction, 6);
            result = 10;
            w_u32(scrolling_address + 24, result);
        }
        else
        {
            result = r_u32(scrolling_address + 24);
            if ((sint32)result > 0)
                w_u32(scrolling_address + 24, 0);
        }
    }
    delay = r_s32(scrolling_address + 24);
    if (delay < 0)
        return result;
    forward = r_u32(descriptor + 8);
    backward = r_u32(descriptor + 12);
    buttons = r_u16(pad_address);
    result = buttons & forward;
    if (buttons & (forward | backward))
    {
        direction = result ? 1 : -1;
        delay_word = (uint32)delay - 1;
        result = delay_word;
        if (!active)
        {
            w_u32(scrolling_address + 24, delay_word);
            if ((sint32)delay_word < 0)
            {
                result = sub_8003F8A0(scrolling_address, direction, 4);
                w_u32(scrolling_address + 24, 0);
            }
        }
    }
    else
    {
        result = 10;
        w_u32(scrolling_address + 24, result);
    }
    return result;
}
