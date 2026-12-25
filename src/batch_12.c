#include "batch.h"

uint32 sub_80017534(uint32 angle, sint32 length, XportMemoryRef vector)
{
    uint8 *local_vector = (uint8 *)vector.host_pointer;
    sint32 sine;
    sint32 cosine;
    sint32 coordinate;
    uint32 product;

    FUNCTION_MARKER(0x80017534, "SLUS_005.94");
    sine = rsin((sint32)angle);
    product = (uint32)length * sine;
    coordinate = (sint32)product / 4096;
    if (vector.kind == XPORT_MEMORY_REF_GUEST)
    {
        w_u16(vector.guest_address, coordinate);
        w_u16(vector.guest_address + 2, 0);
    }
    else
    {
        xport_store_le16(local_vector, coordinate);
        xport_store_le16(local_vector + 2, 0);
    }
    cosine = rcos((sint32)angle);
    product = (uint32)length * cosine;
    coordinate = (sint32)product / 4096;
    if (vector.kind == XPORT_MEMORY_REF_GUEST)
        w_u16(vector.guest_address + 4, coordinate);
    else
        xport_store_le16(local_vector + 4, coordinate);
    return coordinate;
}

uint32 sub_80017658(uint32 angle, sint32 delta)
{
    FUNCTION_MARKER(0x80017658, "SLUS_005.94");
    return (delta - angle) & 0xFFF;
}
