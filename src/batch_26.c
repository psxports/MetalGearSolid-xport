#include "batch.h"

uint32 sub_80045528(uint32 actor_address, uint32 ordering_address, uint32 x, uint32 y, sint32 value, uint32 flags)
{
    uint32 layout[4];
    uint32 cursor_address;

    FUNCTION_MARKER(0x80045528, "SLUS_005.94");
    (void)ordering_address;
    layout[0] = x;
    layout[1] = y;
    layout[3] = 0x64808080;
    layout[2] = flags;
    cursor_address = r_u32(actor_address + 0x20);
    sub_80044F24(cursor_address, xport_host_ref(layout), value);
    return layout[0];
}
