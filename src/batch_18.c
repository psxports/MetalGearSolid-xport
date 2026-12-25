#include "batch.h"

uint32 sub_8003F610(uint32 state_address)
{
    uint32 count;
    uint32 selected;
    sint32 half;
    uint32 offset;
    uint32 slot;
    uint32 live_count;
    uint32 remaining;
    uint32 limit;
    uint32 result;

    FUNCTION_MARKER(0x8003F610, "SLUS_005.94");
    count = r_u32(state_address);
    selected = r_u32(state_address + 4);
    half = (sint32)count / 2;
    w_u16(state_address + (selected << 3) + 36, 0);
    w_u32(state_address + 8, ((uint32)half << 8) + 128);
    for (offset = 1; (sint32)offset <= half; ++offset)
    {
        selected = r_u32(state_address + 4);
        live_count = r_u32(state_address);
        slot = selected + offset;
        if ((sint32)slot >= (sint32)live_count)
            slot -= live_count;
        w_u16(state_address + (slot << 3) + 36, offset << 8);
    }
    remaining = count - 1 - half;
    w_u32(state_address + 12, 0 - ((remaining << 8) + 128));
    result = 0 - remaining;
    if ((sint32)result < 0)
    {
        limit = result;
        offset = 0xFFFFFFFF;
        do
        {
            selected = r_u32(state_address + 4);
            slot = selected + offset;
            if ((sint32)slot < 0)
            {
                live_count = r_u32(state_address);
                slot += live_count;
            }
            w_u16(state_address + (slot << 3) + 36, offset << 8);
            --offset;
            result = (sint32)offset < (sint32)limit;
        }
        while (!result);
    }
    return result;
}

uint32 sub_8003F798(uint32 state_address, uint32 step, uint32 incoming_result)
{
    sint32 count;
    uint32 upper;
    uint32 coordinate_address;
    uint32 value;
    sint32 coordinate;
    uint32 difference;
    uint32 result;

    FUNCTION_MARKER(0x8003F798, "SLUS_005.94");
    count = r_s32(state_address);
    upper = r_u32(state_address + 8);
    result = incoming_result;
    coordinate_address = state_address + 36;
    while (count > 0)
    {
        value = r_u16(coordinate_address) + step;
        w_u16(coordinate_address, value);
        coordinate = (sint16)value;
        result = coordinate < (sint32)upper;
        difference = (uint32)coordinate - upper;
        if (!result)
        {
            result = r_u32(state_address + 12) + difference;
            w_u16(coordinate_address, result);
        }
        --count;
        coordinate_address += 8;
    }
    return result;
}

uint32 sub_8003F7F4(uint32 state_address, uint32 step, uint32 incoming_result)
{
    sint32 count;
    uint32 lower;
    uint32 coordinate_address;
    uint32 value;
    sint32 coordinate;
    uint32 difference;
    uint32 result;

    FUNCTION_MARKER(0x8003F7F4, "SLUS_005.94");
    count = r_s32(state_address);
    lower = r_u32(state_address + 12);
    result = incoming_result;
    coordinate_address = state_address + 36;
    while (count > 0)
    {
        value = r_u16(coordinate_address) + step;
        w_u16(coordinate_address, value);
        coordinate = (sint16)value;
        result = (sint32)lower < coordinate;
        difference = (uint32)coordinate - lower;
        if (!result)
        {
            result = r_u32(state_address + 8) + difference;
            w_u16(coordinate_address, result);
        }
        --count;
        coordinate_address += 8;
    }
    return result;
}
