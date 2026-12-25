#include "batch.h"

uint32 sub_8009114C(void)
{
    uint32 seed;
    uint32 result;

    FUNCTION_MARKER(0x8009114C, "SLUS_005.94");
    seed = r_u32(0x800C3C98);
    result = psyq_rand_next(&seed);
    w_u32(0x800C3C98, seed);
    return result;
}

uint32 sub_800176AC(uint32 mask_size)
{
    uint32 result;

    FUNCTION_MARKER(0x800176AC, "SLUS_005.94");
    result = sub_8009114C();
    return result & (mask_size - 1);
}

uint32 sub_8003B284(uint32 actor_address, uint32 ordering_address, XportMemoryRef descriptor, uint32 x, uint32 y, uint32 center_color, uint32 edge_color, uint32 scale)
{
    const uint8 *local_descriptor = (const uint8 *)descriptor.host_pointer;
    uint8 forward[6];
    uint8 positive[6];
    uint8 negative[6];
    uint32 product;
    uint32 angle;
    uint32 extent;
    uint32 direction;
    uint32 cursor;
    uint32 packet;
    uint32 tag;
    uint32 head;
    uint32 result;
    sint32 radius;

    FUNCTION_MARKER(0x8003B284, "SLUS_005.94");
    extent = descriptor.kind == XPORT_MEMORY_REF_GUEST
        ? r_u16(descriptor.guest_address + 2) : xport_load_le16(local_descriptor + 2);
    product = extent * scale;
    radius = ((sint32)product / 4096) * 3 / 2;
    angle = descriptor.kind == XPORT_MEMORY_REF_GUEST
        ? r_u16(descriptor.guest_address) : xport_load_le16(local_descriptor);
    (void)sub_80017534(angle, radius, xport_host_ref(forward));
    extent = descriptor.kind == XPORT_MEMORY_REF_GUEST
        ? r_u16(descriptor.guest_address + 4) : xport_load_le16(local_descriptor + 4);
    angle = descriptor.kind == XPORT_MEMORY_REF_GUEST
        ? r_u16(descriptor.guest_address) : xport_load_le16(local_descriptor);
    direction = sub_80017658(angle, extent >> 1);
    (void)sub_80017534(direction, radius, xport_host_ref(positive));
    extent = descriptor.kind == XPORT_MEMORY_REF_GUEST
        ? r_u16(descriptor.guest_address + 4) : xport_load_le16(local_descriptor + 4);
    angle = descriptor.kind == XPORT_MEMORY_REF_GUEST
        ? r_u16(descriptor.guest_address) : xport_load_le16(local_descriptor);
    direction = sub_80017658(angle, -(sint32)extent / 2);
    (void)sub_80017534(direction, radius, xport_host_ref(negative));
    cursor = r_u32(actor_address + 0x20);
    packet = r_u32(cursor);
    w_u32(cursor, packet + 36);
    w_u16(packet + 8, x - xport_load_le16(negative));
    w_u16(packet + 16, x);
    w_u16(packet + 18, y);
    w_u16(packet + 10, y + xport_load_le16(negative + 4));
    w_u16(packet + 24, x + xport_load_le16(forward));
    w_u16(packet + 26, y + xport_load_le16(forward + 4));
    w_u16(packet + 32, x - xport_load_le16(positive));
    w_u8(packet + 3, 8);
    tag = r_u32(packet);
    w_u32(packet + 12, center_color);
    w_u32(packet + 4, edge_color);
    w_u32(packet + 20, edge_color);
    w_u32(packet + 28, edge_color);
    w_u8(packet + 7, 0x3A);
    w_u16(packet + 34, y + xport_load_le16(positive + 4));
    head = r_u32(ordering_address);
    w_u32(packet, (tag & 0xFF000000) | (head & 0xFFFFFF));
    head = r_u32(ordering_address);
    result = (head & 0xFF000000) | (packet & 0xFFFFFF);
    w_u32(ordering_address, result);
    return result;
}
