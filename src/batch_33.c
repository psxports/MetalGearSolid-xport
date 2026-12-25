#include "batch.h"
#include <string.h>

uint32 sub_8003F9E8(uint32 coordinates_address, sint32 distance, XportMemoryRef output_x, XportMemoryRef output_y)
{
    uint32 x;
    uint32 y;
    uint32 product;
    uint32 result;

    FUNCTION_MARKER(0x8003F9E8, "SLUS_005.94");
    x = r_s16(coordinates_address);
    y = r_s16(coordinates_address + 2);
    if (output_x.kind == XPORT_MEMORY_REF_GUEST)
        w_u32(output_x.guest_address, x);
    else
        memcpy(output_x.host_pointer, &x, sizeof(x));
    result = x;
    if (distance)
    {
        product = (uint32)distance * (r_u32(0x800AE260) * 40);
        if ((sint32)product < 0)
            product += 0xFFFF;
        result = y - ((sint32)product >> 16);
    }
    if (distance)
        y = result;
    if (output_y.kind == XPORT_MEMORY_REF_GUEST)
        w_u32(output_y.guest_address, y);
    else
        memcpy(output_y.host_pointer, &y, sizeof(y));
    return result;
}

uint32 sub_8003FA48(uint32 coordinates_address, sint32 distance, XportMemoryRef output_x, XportMemoryRef output_y, uint32 incoming_result)
{
    uint32 x;
    uint32 y;
    uint32 product;
    uint32 result;

    FUNCTION_MARKER(0x8003FA48, "SLUS_005.94");
    x = r_s16(coordinates_address);
    y = r_s16(coordinates_address + 2);
    result = incoming_result;
    if (distance)
    {
        product = (uint32)distance * (r_u32(0x800AE260) * 56);
        if ((sint32)product < 0)
            product += 0xFFFF;
        x -= (sint32)product >> 16;
        result = x;
    }
    if (output_x.kind == XPORT_MEMORY_REF_GUEST)
        w_u32(output_x.guest_address, x);
    else
        memcpy(output_x.host_pointer, &x, sizeof(x));
    if (output_y.kind == XPORT_MEMORY_REF_GUEST)
        w_u32(output_y.guest_address, y);
    else
        memcpy(output_y.host_pointer, &y, sizeof(y));
    return result;
}

uint32 sub_8003FAA0(uint32 coordinates_address, sint32 distance, XportMemoryRef output_x, XportMemoryRef output_y, uint32 incoming_result)
{
    uint32 x;
    uint32 y;
    uint32 product;
    uint32 result;

    FUNCTION_MARKER(0x8003FAA0, "SLUS_005.94");
    x = r_s16(coordinates_address);
    y = r_s16(coordinates_address + 2);
    result = incoming_result;
    if (distance)
    {
        product = (uint32)distance * (r_u32(0x800AE260) * 56);
        if ((sint32)product < 0)
            product += 0xFFFF;
        x += (sint32)product >> 16;
        result = x;
    }
    if (output_x.kind == XPORT_MEMORY_REF_GUEST)
        w_u32(output_x.guest_address, x);
    else
        memcpy(output_x.host_pointer, &x, sizeof(x));
    if (output_y.kind == XPORT_MEMORY_REF_GUEST)
        w_u32(output_y.guest_address, y);
    else
        memcpy(output_y.host_pointer, &y, sizeof(y));
    return result;
}
