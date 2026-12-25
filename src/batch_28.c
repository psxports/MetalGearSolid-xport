#include "batch.h"

uint32 sub_8003E878(void)
{
    uint32 result;
    sint32 frame;
    sint32 phase;
    sint32 current;
    sint32 increment;
    sint32 equipped;
    sint32 limit;
    sint32 lower;
    sint32 status;
    uint32 counter;
    uint32 updated;
    sint32 narrowed;
    uint32 flags;
    uint32 parameters[5];
    uint32 configuration[8];
    uint32 context;
    sint32 x;
    sint32 y;
    sint32 z;

    FUNCTION_MARKER(0x8003E878, "SLUS_005.94");
    result = r_u32(0x800AE0A8);
    if (result)
        return result;
    frame = r_s32(0x800ADA50);
    phase = frame % 30;
    result = (uint32)phase << 2;
    if ((uint32)phase >= 5)
        return result;
    result = r_u32(0x800118AC + ((uint32)phase << 2));
    switch (phase)
    {
    case 0:
        current = r_s16(0x800B757C);
        if (current <= 0)
            return current;
        increment = r_s16(0x800B7598);
        if (!increment)
            increment = 10;
        equipped = r_s16(0x800B7536);
        if (equipped == 13)
        {
            if (increment > 0)
                increment += r_s16(0x800B75A4);
            else
                increment = r_s16(0x800B75A4);
        }
        counter = r_u16(0x800B75A6);
        limit = r_s16(0x800B75A8);
        updated = counter + (uint32)increment;
        w_u16(0x800B75A6, updated);
        if ((sint16)updated < limit)
        {
            status = r_s16(0x800B75A2);
            if (!status)
                w_u16(0x800B75A2, 1);
            w_u16(0x800B75A6, limit);
        }
        current = r_s16(0x800B75A6);
        if (current < 0)
            return 1;
        status = r_s16(0x800B75A2);
        result = 13;
        if (status == 1)
        {
            equipped = r_s16(0x800B7536);
            w_u16(0x800B75A2, 0);
            result = 9;
            if (equipped == 13 || equipped == 9)
                result = play_ui_sound(0, 63, 0x77);
        }
        w_u16(0x800B75A6, 0);
        return result;
    case 1:
        current = r_s16(0x800B7582);
        if (current <= 0)
            return current;
        increment = r_s16(0x800B7598);
        if (!increment)
        {
            status = r_s16(0x800B759A);
            if (!status)
            {
                w_u16(0x800B759C, 0);
                return 0;
            }
            current = r_s16(0x800B759C);
            increment = current < 0 ? 10 : -10;
        }
        counter = r_u16(0x800B759C);
        updated = counter + (uint32)increment;
        w_u16(0x800B759C, updated);
        limit = r_s16(0x800B759E);
        narrowed = (sint16)updated;
        if (limit < narrowed)
        {
            w_u16(0x800B759A, 1);
            w_u16(0x800B759C, limit);
            return 1;
        }
        lower = r_s16(0x800B75A0);
        if (narrowed < lower)
        {
            w_u16(0x800B759A, 2);
            w_u16(0x800B759C, lower);
            return 2;
        }
        if (narrowed >= 0)
        {
            status = r_s16(0x800B759A);
            if (status == 2)
            {
                w_u16(0x800B759A, 0);
                return 2;
            }
            if (narrowed > 0)
                return 2;
        }
        status = r_s16(0x800B759A);
        if (status == 1)
            w_u16(0x800B759A, 0);
        return 1;
    case 2:
        current = r_s16(0x800B7586);
        if (current <= 0)
            return current;
        result = r_u32(0x800ADB44) & 0xDC000000;
        if (result)
            return result;
        result = r_u32(0x800ADB4C);
        if (result)
            return result;
        result = sub_8003DA30(18);
        if (result)
            return result;
        counter = r_u16(0x800B7586);
        updated = counter - 1;
        w_u16(0x800B7586, updated);
        if ((sint16)updated > 0)
        {
            equipped = r_s16(0x800B7536);
            if (equipped == 18)
                return play_ui_sound(0, 63, 0x75);
            return 18;
        }
        flags = r_u32(0x800AE1D0);
        if (flags & 0x800000)
        {
            w_u16(0x800B7586, 1);
            return 1;
        }
        parameters[1] = 5;
        parameters[3] = 2000;
        parameters[0] = 1024;
        parameters[2] = 1024;
        parameters[4] = 10;
        configuration[0] = r_u32(0x8009FB84);
        configuration[1] = r_u32(0x8009FB88);
        configuration[2] = r_u32(0x8009FB8C);
        configuration[3] = r_u32(0x8009FB90);
        configuration[4] = r_u32(0x8009FB94);
        configuration[5] = r_u32(0x8009FB98);
        configuration[6] = r_u32(0x8009FB9C);
        configuration[7] = r_u32(0x8009FBA0);
        context = r_u32(0x800AE18C);
        x = r_s16(0x800AE190);
        y = r_s16(0x800AE192);
        z = r_s16(0x800AE194);
        w_u32(0x800AE130, context);
        configuration[5] = x;
        configuration[6] = y;
        configuration[7] = z;
        sub_800703F0(xport_host_ref(configuration), xport_host_ref(parameters));
        result = r_u16(0x800B7532);
        w_u16(0x800B7536, 0xFFFF);
        result |= 8;
        w_u16(0x800B7532, result);
        return result;
    case 3:
        current = r_s16(0x800B75B2);
        if (current >= 0)
        {
            w_u16(0x800B75AE, 0);
            return current;
        }
        counter = r_u16(0x800B75AE);
        limit = r_s16(0x800B75B0);
        updated = counter - 1;
        w_u16(0x800B75AE, updated);
        if ((sint16)updated >= limit)
            return 0;
        result = r_u16(0x800B7532);
        w_u16(0x800B75AE, limit);
        result |= 1;
        w_u16(0x800B7532, result);
        return result;
    case 4:
        result = r_u16(0x800B75CC) + 1;
        w_u16(0x800B75CC, result);
        return result;
    }
    return result;
}
