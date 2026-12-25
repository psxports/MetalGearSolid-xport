#include "batch.h"

static void inventory_coordinates(uint32 target, uint32 descriptor_address, sint32 distance, uint32 *x, uint32 *y)
{
    switch (target)
    {
    case 0x8003F9E8:
        sub_8003F9E8(descriptor_address, distance, xport_host_ref(x), xport_host_ref(y));
        return;
    case 0x8003FA48:
        sub_8003FA48(descriptor_address, distance, xport_host_ref(x), xport_host_ref(y), target);
        return;
    case 0x8003FAA0:
        sub_8003FAA0(descriptor_address, distance, xport_host_ref(x), xport_host_ref(y), target);
        return;
    default:
        fprintf(stderr, "Unmapped inventory coordinate callback %08X\n", target);
        abort();
    }
}

static uint32 draw_inventory_callback(uint32 target, uint32 actor_address, uint32 ordering_address, uint32 x, uint32 y, uint32 entry_address)
{
    switch (target)
    {
    case 0x8003DC54:
        return sub_8003DC54(actor_address, ordering_address, x, y, entry_address);
    case 0x80040524:
        return sub_80040524(actor_address, ordering_address, x, y, entry_address);
    default:
        fprintf(stderr, "Unmapped inventory drawing callback %08X\n", target);
        abort();
    }
}

uint32 sub_8003FC30(uint32 actor_address, uint32 ordering_address, uint32 state_address)
{
    uint32 list_address;
    uint32 descriptor_address;
    uint32 index;
    uint32 entry_address;
    uint32 total;
    uint32 remaining;
    uint32 offset;
    uint32 target;
    sint32 distance;
    sint32 limit;
    uint32 x;
    uint32 y;

    FUNCTION_MARKER(0x8003FC30, "SLUS_005.94");
    sub_8003F29C();
    list_address = r_u32(state_address + 12);
    index = r_u32(list_address + 4);
    descriptor_address = r_u32(state_address + 8);
    entry_address = list_address + 32 + (index << 3);
    distance = r_s16(entry_address + 4);
    total = r_u32(list_address);
    if (distance < 0)
    {
        distance = -distance;
        target = r_u32(descriptor_address + 20);
    }
    else
        target = r_u32(descriptor_address + 16);
    inventory_coordinates(target, descriptor_address, distance, &x, &y);
    target = r_u32(descriptor_address + 24);
    draw_inventory_callback(target, actor_address, ordering_address, x, y, entry_address);
    limit = r_s32(list_address + 8);
    remaining = total - 1;
    if (limit > 1024)
        limit = 1152;
    offset = 1;
    while ((sint32)remaining > 0)
    {
        index = r_u32(list_address + 4) + offset;
        total = r_u32(list_address);
        if ((sint32)index >= (sint32)total)
            index -= total;
        entry_address = list_address + 32 + (index << 3);
        distance = r_s16(entry_address + 4);
        if (distance < 0 || limit < distance)
            break;
        ++offset;
        target = r_u32(descriptor_address + 16);
        --remaining;
        inventory_coordinates(target, descriptor_address, distance, &x, &y);
        target = r_u32(descriptor_address + 24);
        draw_inventory_callback(target, actor_address, ordering_address, x, y, entry_address);
    }
    limit = r_s32(list_address + 12);
    if ((sint32)(0 - (uint32)limit) > 1024)
        limit = -1152;
    offset = 0xFFFFFFFF;
    while ((sint32)remaining > 0)
    {
        index = r_u32(list_address + 4) + offset;
        if ((sint32)index < 0)
            index += r_u32(list_address);
        entry_address = list_address + 32 + (index << 3);
        distance = r_s16(entry_address + 4);
        if (distance > 0 || distance < limit)
            break;
        distance = -distance;
        --offset;
        target = r_u32(descriptor_address + 20);
        --remaining;
        inventory_coordinates(target, descriptor_address, distance, &x, &y);
        target = r_u32(descriptor_address + 24);
        draw_inventory_callback(target, actor_address, ordering_address, x, y, entry_address);
    }
    return sub_8003F2A8();
}

uint32 sub_8003FE64(uint32 actor_address, uint32 ordering_address, uint32 state_address)
{
    uint32 result;
    uint32 descriptor_address;
    uint32 x;
    uint32 y;
    uint32 target;

    FUNCTION_MARKER(0x8003FE64, "SLUS_005.94");
    result = r_u32(0x800ADB44) & 0x1020;
    if (result == 0x20)
        return result;
    descriptor_address = r_u32(state_address + 8);
    x = r_s16(descriptor_address);
    y = r_s16(descriptor_address + 2);
    target = r_u32(descriptor_address + 24);
    return draw_inventory_callback(target, actor_address, ordering_address, x, y, state_address);
}

uint32 sub_8003FEB8(uint32 actor_address, uint32 ordering_address, uint32 state_address, sint32 x_offset, sint32 y_offset)
{
    uint32 descriptor_address;
    uint32 x;
    uint32 y;
    uint32 target;

    FUNCTION_MARKER(0x8003FEB8, "SLUS_005.94");
    descriptor_address = r_u32(state_address + 8);
    x = r_s16(descriptor_address);
    y = r_s16(descriptor_address + 2);
    target = r_u32(descriptor_address + 24);
    return draw_inventory_callback(target, actor_address, ordering_address, x + x_offset, y + y_offset, state_address);
}
