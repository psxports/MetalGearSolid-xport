#include "batch.h"

uint32 sub_8008ECF0(uint32 port)
{
    uint32 status_address;
    uint32 first;
    uint32 second;

    FUNCTION_MARKER(0x8008ECF0, "SLUS_005.94");
    if (port)
    {
        status_address = 0x800C3C48 + ((port - 1) << 3);
        if (!r_s16(status_address))
            return 0;
        return ~r_u16(status_address + 2) & 0xFFFF;
    }
    if (r_s16(0x800C3C48))
    {
        first = r_u16(0x800C3C4A);
        if (first == 0xFFFF && r_s16(0x800C3C50))
        {
            second = r_u16(0x800C3C52);
            if (second != first)
                return ~second & 0xFFFF;
        }
        return ~r_u16(0x800C3C4A) & 0xFFFF;
    }
    if (!r_s16(0x800C3C50))
        return 0;
    return ~r_u16(0x800C3C52) & 0xFFFF;
}
