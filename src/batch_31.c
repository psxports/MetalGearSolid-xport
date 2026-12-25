#include "batch.h"

uint32 sub_80018A6C(uint32 primitive_address)
{
    uint32 channel;
    uint32 channel_address;
    sint32 first;
    sint32 end;
    sint32 remaining;
    uint32 array_address;
    uint32 address;
    uint32 result;

    FUNCTION_MARKER(0x80018A6C, "SLUS_005.94");
    channel = r_s16(primitive_address + 0x2C) + 1;
    if (channel >= 3)
        report_assertion(0x800ADAC4, 530);
    channel_address = 0x800B3F80 + channel * 492;
    first = r_s16(channel_address + 0x54);
    end = r_s16(channel_address + 0x52);
    array_address = r_u32(channel_address + 0x58);
    result = (uint32)end << 2;
    remaining = end - first;
    address = array_address + result;
    if (remaining <= 0)
        return report_memory_error(0x800102C8, primitive_address, result);
    address -= 4;
    for (;;)
    {
        result = r_u32(address);
        if (result == primitive_address)
            break;
        --remaining;
        if (remaining <= 0)
            return report_memory_error(0x800102C8, primitive_address, result);
        address -= 4;
    }
    --remaining;
    while (remaining > 0)
    {
        result = r_u32(address - 4);
        --remaining;
        w_u32(address, result);
        address -= 4;
    }
    w_u16(channel_address + 0x54, first + 1);
    return result;
}
