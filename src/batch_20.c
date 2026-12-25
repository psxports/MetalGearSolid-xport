#include "batch.h"

uint32 sub_8001C65C(uint32 block_address, uint32 incoming_result)
{
    FUNCTION_MARKER(0x8001C65C, "SLUS_005.94");
    if (block_address)
        return defer_heap2_block_free(block_address);
    return incoming_result;
}

uint32 sub_8003F554(uint32 count)
{
    uint32 bytes;
    uint32 state_address;

    FUNCTION_MARKER(0x8003F554, "SLUS_005.94");
    bytes = (count << 3) + 32;
    state_address = allocate_heap2_block(bytes);
    if (state_address)
    {
        function_80016768(state_address, bytes);
        w_u32(state_address, count);
        w_u32(state_address + 16, 0);
    }
    return state_address;
}

void sub_8003F5DC(uint32 record_address, uint32 id, uint32 quantity)
{
    FUNCTION_MARKER(0x8003F5DC, "SLUS_005.94");
    w_u16(record_address, id);
    w_u16(record_address + 2, quantity);
    w_u16(record_address + 6, 0);
}

uint32 sub_8003F700(uint32 state_address, sint32 id)
{
    uint32 index;
    uint32 record_address;
    sint32 record_id;

    FUNCTION_MARKER(0x8003F700, "SLUS_005.94");
    index = r_u32(state_address) - 1;
    w_u32(state_address + 4, 0xFFFFFFFF);
    if ((sint32)index >= 0)
    {
        record_address = state_address + (index << 3) + 32;
        do
        {
            record_id = r_s16(record_address);
            if (record_id == id)
                w_u32(state_address + 4, index);
            --index;
            record_address -= 8;
        }
        while ((sint32)index >= 0);
    }
    if (r_s32(state_address + 4) < 0)
    {
        (void)preserve_result(0xFFFFFFFF);
        w_u32(state_address + 4, 0);
    }
    w_u32(state_address + 24, 0xFFFFFFFF);
    sub_8003F610(state_address);
    return 1;
}

uint32 sub_8003F25C(uint32 pool_address, sint32 count, uint32 incoming_result)
{
    uint32 index;
    uint32 result;

    FUNCTION_MARKER(0x8003F25C, "SLUS_005.94");
    result = incoming_result;
    if (count > 0)
    {
        index = 0;
        do
        {
            w_u8(pool_address + 8, 0xFF);
            w_u32(pool_address + 12, 0);
            ++index;
            result = index < (uint32)count;
            pool_address += 20;
        }
        while (result);
    }
    w_u32(0x800AE258, 0);
    w_u32(0x800AE25C, 0);
    return result;
}
