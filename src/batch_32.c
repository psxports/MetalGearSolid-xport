#include "batch.h"

uint32 sub_8003F2A8(void)
{
    uint32 used;
    uint32 allocated;
    uint32 expired;
    uint32 bit;
    uint32 slot_address;
    uint32 record_address;
    uint32 index;

    FUNCTION_MARKER(0x8003F2A8, "SLUS_005.94");
    used = r_u32(0x800AE25C);
    allocated = r_u32(0x800AE258);
    expired = allocated & ~used;
    bit = 1;
    slot_address = 0x800BFEB8;
    for (index = 0; index < 9; ++index)
    {
        if (expired & bit)
        {
            record_address = r_u32(slot_address + 4);
            w_u32(record_address + 12, 0);
            record_address = r_u32(slot_address + 4);
            w_u8(record_address + 8, 0xFF);
            allocated = r_u32(0x800AE258);
            w_u32(slot_address + 4, 0);
            w_u32(0x800AE258, allocated & ~bit);
        }
        bit <<= 1;
        slot_address += 24;
    }
    return 0;
}
