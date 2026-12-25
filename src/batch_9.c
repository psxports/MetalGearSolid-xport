#include "batch.h"

uint32 sub_8003FEF4(uint32 state_address, uint32 pad_address)
{
    uint32 descriptor;
    uint32 buttons;
    uint32 mask;

    FUNCTION_MARKER(0x8003FEF4, "SLUS_005.94");
    if (r_u32(0x800B9F70) & 0x101)
        return 0;
    if ((r_u32(0x800ADB44) & 0x1020) == 0x20)
        return 0;
    descriptor = r_u32(state_address + 8);
    buttons = r_u16(pad_address);
    mask = r_u32(descriptor + 4);
    if (!(buttons & mask))
        return 0;
    w_u32(0x800ADD0C, descriptor);
    return 1;
}

uint32 sub_8003FF54(uint32 state_address, uint32 pad_address)
{
    uint32 descriptor;
    uint32 buttons;
    uint32 mask;

    FUNCTION_MARKER(0x8003FF54, "SLUS_005.94");
    descriptor = r_u32(state_address + 8);
    buttons = r_u16(pad_address);
    mask = r_u32(descriptor + 4);
    if (buttons & mask)
        return 0;
    w_u32(0x800ADD0C, 0);
    return 1;
}

uint32 sub_80040DD4(uint32 actor_address, uint32 context_address)
{
    uint32 mode;
    uint32 pad;
    uint32 flags;
    uint32 result;
    sint32 previous;
    sint32 candidate;
    sint32 available;
    sint32 current;
    sint32 clock;

    FUNCTION_MARKER(0x80040DD4, "SLUS_005.94");
    mode = r_u8(actor_address + 0x2A);
    pad = r_u32(actor_address + 0x24);
    if (mode == 0)
    {
        result = r_u32(0x800ADB44) & 0x80400;
        if (result)
            return result;
        if (r_u32(0x800AE1D0) & 0x20408000)
            goto draw_weapon;
        if (sub_8003FEF4(actor_address + 0x1F0, pad))
        {
            if (sub_800408F4(actor_address))
            {
                w_u8(actor_address + 0x2A, 1);
                flags = r_u32(0x800AE0A8);
                w_u32(0x800AE0A8, flags | 4);
                sub_8003F978();
            }
        }
        else
        {
            if (r_u32(0x800ADB44) & 0x40000)
                goto draw_weapon;
            if (!(r_u16(pad + 2) & 8))
                goto draw_weapon;
            previous = r_s16(0x800B7534);
            if (previous >= 0)
                w_u16(0x800B7534, -1);
            else
            {
                candidate = r_s8(actor_address + 0x201);
                if (!sub_80040388(candidate))
                {
                    candidate = r_s8(actor_address + 0x201);
                    available = r_s16(0x800B7534 + candidate * 2 + 6);
                    if (available >= 0)
                        w_u16(0x800B7534, candidate);
                }
            }
            current = r_s16(0x800B7534);
            if (previous != current)
            {
                w_u16(0x800AE158, 1);
                (void)play_ui_sound(0, 63, 20);
            }
        }
        goto draw_weapon;
    }
    if (mode == 1)
    {
        if (sub_8003FF54(actor_address + 0x1F0, pad))
            w_u8(actor_address + 0x200, 3);
        else
        {
            clock = (sint32)sub_8003F984();
            if (clock >= 256)
            {
                (void)sub_8003FB1C(actor_address + 0x1F0, pad);
                if (r_u8(actor_address + 0x200) == 3)
                    w_u8(actor_address + 0x200, 2);
            }
        }
        goto draw_weapon;
    }
    if (mode == 4)
        return 4;
    current = r_s16(0x800B7534);
    result = current;
    if (current >= 0)
    {
        clock = (sint32)sub_8003F984();
        result = clock;
        if (clock >= 255)
            return result;
        result = sub_8003FEB8(actor_address, context_address, actor_address + 0x1F0, clock / 4, 0);
    }
    w_u16(actor_address + 0x202, 0);
    return result;

draw_weapon:
    return sub_80040AB0(actor_address, context_address);
}

uint32 sub_8003ED5C(uint32 actor_address, uint32 context_address)
{
    uint32 mode;
    uint32 pad;
    uint32 flags;
    uint32 result;
    uint32 record;
    uint32 buttons;
    sint32 previous;
    sint32 candidate;
    sint32 available;
    sint32 current;
    sint32 clock;

    FUNCTION_MARKER(0x8003ED5C, "SLUS_005.94");
    mode = r_u8(actor_address + 0x2A);
    pad = r_u32(actor_address + 0x24);
    if (mode == 0)
    {
        result = r_u32(0x800ADB44) & 0x80400;
        if (result)
            return result;
        if (r_u32(0x800AE1D0) & 0x20208000)
            goto draw_item;
        if (sub_8003FEF4(actor_address + 0x1DC, pad))
        {
            if (sub_8003E034(actor_address))
            {
                w_u8(actor_address + 0x2A, 2);
                flags = r_u32(0x800AE0A8);
                w_u32(0x800AE0A8, flags | 4);
            }
        }
        else
        {
            if (r_u32(0x800ADB44) & 0x40000)
                goto draw_item;
            if (!(r_u16(pad + 2) & 4))
                goto draw_item;
            previous = r_s16(0x800B7536);
            if (previous >= 0)
                w_u16(0x800B7536, -1);
            else
            {
                candidate = r_s8(actor_address + 0x1ED);
                if (!sub_8003DA30(candidate))
                {
                    candidate = r_s8(actor_address + 0x1ED);
                    available = r_s16(0x800B7536 + candidate * 2 + 44);
                    if (available > 0)
                        w_u16(0x800B7536, candidate);
                }
            }
            current = r_s16(0x800B7536);
            if (previous != current)
                (void)play_ui_sound(0, 63, 20);
        }
        goto draw_item;
    }
    if (mode == 2)
    {
        if (sub_8003FF54(actor_address + 0x1DC, pad))
            w_u8(actor_address + 0x1EC, 3);
        else
        {
            clock = (sint32)sub_8003F984();
            if (clock >= 256)
            {
                result = sub_8003FB1C(actor_address + 0x1DC, pad);
                record = r_u32(actor_address + 0x1E8);
                buttons = r_u16(pad + 2);
                (void)sub_8003E5B0(record, buttons, result);
            }
        }
        goto draw_item;
    }
    if (mode == 4)
        return 4;
    current = r_s16(0x800B7536);
    result = current;
    if (current >= 0)
    {
        clock = (sint32)sub_8003F984();
        result = 0 - (uint32)clock;
        if (clock >= 255)
            return result;
        result = sub_8003FEB8(actor_address, context_address, actor_address + 0x1DC, (sint32)result / 4, 0);
    }
    w_u16(actor_address + 0x1EE, 0);
    return result;

draw_item:
    (void)sub_8003E278(actor_address, context_address);
    return sub_8003E878();
}
