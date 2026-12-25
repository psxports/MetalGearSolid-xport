#include "batch.h"

uint32 sub_8003C228(uint32 cursor_address, uint32 y, uint32 style)
{
    sint32 frame;
    sint32 phase;
    sint32 x;
    uint32 color;
    uint32 template_address;
    uint32 packet_address;
    uint32 ordering_address;
    uint32 tag;
    uint32 head;
    uint32 height;
    uint32 second_y;

    FUNCTION_MARKER(0x8003C228, "SLUS_005.94");
    frame = r_s32(0x800ADA50);
    color = r_u32(0x800A0B0C + (style << 2));
    phase = frame % 16;
    if (phase < 8)
    {
        xport_gte_write_control(21, 0);
        xport_gte_write_control(22, 0);
        xport_gte_write_control(23, 0);
        xport_gte_write_data(8, (uint32)phase << 9);
        xport_gte_write_data(6, color);
        xport_gte_execute(0x780010);
        color = xport_gte_read_data(22);
    }
    template_address = 0x800A0A64 + (style << 3);
    packet_address = r_u32(cursor_address);
    w_u32(cursor_address, packet_address + 20);
    x = -(sint32)r_u8(template_address + 2) / 2;
    sub_8003C0BC(packet_address, x, y, template_address, color);
    ordering_address = r_u32(cursor_address + 4);
    tag = r_u32(packet_address);
    head = r_u32(ordering_address);
    w_u32(packet_address, (tag & 0xFF000000) | (head & 0x00FFFFFF));
    ordering_address = r_u32(cursor_address + 4);
    head = r_u32(ordering_address);
    w_u32(ordering_address, (head & 0xFF000000) | (packet_address & 0x00FFFFFF));
    sub_8003C114(cursor_address, packet_address, template_address);
    height = r_u8(template_address + 3);
    template_address = 0x800A0A80;
    packet_address = r_u32(cursor_address);
    second_y = y + height;
    w_u32(cursor_address, packet_address + 20);
    x = -(sint32)r_u8(0x800A0A82) / 2;
    sub_8003C0BC(packet_address, x, second_y, template_address, color);
    ordering_address = r_u32(cursor_address + 4);
    tag = r_u32(packet_address);
    head = r_u32(ordering_address);
    w_u32(packet_address, (tag & 0xFF000000) | (head & 0x00FFFFFF));
    ordering_address = r_u32(cursor_address + 4);
    head = r_u32(ordering_address);
    w_u32(ordering_address, (head & 0xFF000000) | (packet_address & 0x00FFFFFF));
    return sub_8003C114(cursor_address, packet_address, template_address);
}
