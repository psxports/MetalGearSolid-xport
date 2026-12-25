#include "batch.h"

uint32 sub_80041124(uint32 state_address)
{
    sint32 current;
    sint32 target;
    sint32 timer;

    FUNCTION_MARKER(0x80041124, "SLUS_005.94");
    current = r_s16(state_address + 6);
    target = r_s16(0x800B752E);
    if (current == target)
    {
        w_u16(state_address + 10, 10);
        return 0;
    }
    if (target < current)
    {
        timer = r_s16(state_address + 10);
        if (timer == 0)
            w_u16(state_address + 6, current - 64);
        else
            w_u16(state_address + 10, timer - 1);
    }
    target = r_s16(0x800B752E);
    current = r_s16(state_address + 6);
    if (current < target)
        w_u16(state_address + 6, target);
    return 1;
}

uint32 sub_80041778(uint32 cursor_address, uint32 state_address)
{
    sint32 x;
    sint32 y;
    sint32 lagged;
    sint32 life;
    sint32 maximum;
    sint32 oxygen;
    sint32 timer;
    uint32 flags;
    uint32 title = 0x800A0D4C;

    FUNCTION_MARKER(0x80041778, "SLUS_005.94");
    y = r_s16(state_address + 4);
    flags = r_u32(0x800ADB44);
    w_u32(0x800AE270, y);
    if (flags & 0x02000000)
    {
        w_u32(0x800ADD78, 8);
        w_u32(0x800ADB44, flags & 0xFDFFFFFF);
    }
    timer = r_s32(0x800ADD78);
    if (timer > 0)
    {
        w_u32(0x800ADD78, timer - 1);
        title &= 0x7FFFFFFF;
    }
    x = r_s16(state_address + 2);
    y = r_s16(state_address + 4);
    lagged = r_s16(state_address + 6);
    life = r_s16(0x800B752E);
    maximum = r_s16(0x800B7530);
    (void)sub_800411B0(cursor_address, x, y, lagged, life, maximum, title);
    if (r_u8(state_address + 1) == 0)
        return 0;
    x = r_s16(state_address + 2);
    y = r_s16(state_address + 4);
    oxygen = r_s16(0x800AE1B4);
    return sub_800411B0(cursor_address, x, y + 12, oxygen, oxygen, 1024, 0x800A0D58);
}

uint32 sub_800419A0(uint32 actor_address)
{
    uint32 state_address = actor_address + 0x204;
    uint32 changed;
    uint32 mode;
    uint32 flags;
    uint32 result;
    uint32 opening;
    uint32 refresh;
    uint32 hold;
    uint32 timer;
    uint32 cursor;
    sint32 oxygen;
    sint32 maximum;
    sint32 life;
    sint16 position;

    FUNCTION_MARKER(0x800419A0, "SLUS_005.94");
    changed = sub_80041124(state_address);
    oxygen = r_s16(0x800AE1B4);
    mode = r_u8(actor_address + 0x2A);
    result = oxygen < 1024;
    if (oxygen < 1024)
    {
        changed = 1;
        result = 150;
        w_u8(state_address + 1, 150);
    }
    if (mode)
        return result;
    flags = r_u32(0x800ADB44);
    if (flags & 0x10000)
        w_u8(state_address, 3);
    mode = r_u8(state_address);
    if (mode == 0 || mode == 3)
    {
        opening = changed != 0;
        if (!opening)
        {
            opening = (r_u32(0x800ADB44) & 0x8000) != 0;
            if (!opening)
            {
                maximum = r_s16(0x800B7530);
                life = r_s16(0x800B752E);
                opening = maximum / 2 >= life;
            }
        }
        if (opening)
        {
            if (r_u8(state_address) == 0)
                w_u16(state_address + 4, -48);
            w_u8(state_address, 1);
            w_u32(0x800ADD78, 0);
        }
    }
    mode = r_u8(state_address);
    if (mode == 0)
        return 2;
    switch (mode)
    {
    case 1:
        position = (sint16)(r_u16(state_address + 4) + 8);
        w_u16(state_address + 4, position);
        if (position >= 16)
        {
            w_u16(state_address + 4, 16);
            w_u8(state_address, 2);
            w_u16(state_address + 8, 150);
        }
        break;
    case 3:
        position = (sint16)(r_u16(state_address + 4) - 8);
        w_u16(state_address + 4, position);
        if (position < -47)
        {
            w_u8(state_address, 0);
            flags = r_u32(0x800ADB44);
            w_u16(state_address + 4, -48);
            if (flags & 0x10000)
                w_u32(0x800ADB44, (flags & 0xFFFEFFFF) | 0x20000);
            oxygen = r_s16(0x800AE1B4);
            if (oxygen == 1024)
                w_u8(state_address + 1, 0);
            return 1024;
        }
        break;
    case 2:
        refresh = changed != 0;
        if (!refresh)
        {
            maximum = r_s16(0x800B7530);
            life = r_s16(0x800B752E);
            refresh = maximum / 2 >= life;
            if (!refresh)
                refresh = (r_u32(0x800ADB44) & 0x8000) != 0;
        }
        if (refresh)
        {
            hold = r_u8(state_address + 1);
            w_u16(state_address + 8, 150);
            if (hold)
                w_u8(state_address + 1, hold - 1);
        }
        else
        {
            timer = r_u16(state_address + 8) - 1;
            w_u16(state_address + 8, timer);
            if ((sint16)timer <= 0)
                w_u8(state_address, 3);
        }
        break;
    case 4:
        w_u8(state_address, 0);
        w_u16(state_address + 4, -48);
        break;
    }
    cursor = r_u32(actor_address + 0x20);
    return sub_80041778(cursor, state_address);
}
