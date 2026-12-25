#include "batch.h"

uint32 sub_80040000(uint32 cursor_address, uint32 x, uint32 y, uint32 active)
{
    uint32 packet_address;
    uint32 ordering_address;
    uint32 value;
    uint32 tag;
    uint32 head;
    uint32 result;

    FUNCTION_MARKER(0x80040000, "SLUS_005.94");
    emit_filled_rectangle(cursor_address, x, y, 47, 1, 0);
    emit_filled_rectangle(cursor_address, x - 4, y, 14, 20, 0);
    emit_filled_rectangle(cursor_address, x + 45, y + 1, 2, 19, 0);
    emit_filled_rectangle(cursor_address, x - 4, y + 20, 51, 9, 0);
    packet_address = emit_filled_rectangle(cursor_address, x + 10, y + 1, 35, 19, active ? 0x800000 : 0);
    value = r_u8(packet_address + 7);
    w_u8(packet_address + 7, value | 2);
    packet_address = r_u32(cursor_address);
    w_u32(cursor_address, packet_address + 8);
    w_u32(packet_address + 4, 0xE100041F);
    w_u8(packet_address + 3, 1);
    ordering_address = r_u32(cursor_address + 4);
    tag = r_u32(packet_address);
    head = r_u32(ordering_address);
    w_u32(packet_address, (tag & 0xFF000000) | (head & 0xFFFFFF));
    ordering_address = r_u32(cursor_address + 4);
    head = r_u32(ordering_address);
    result = (head & 0xFF000000) | (packet_address & 0xFFFFFF);
    w_u32(ordering_address, result);
    return result;
}

uint32 sub_80045570(uint32 actor_address, uint32 x, uint32 y, sint32 quantity, sint32 maximum)
{
    uint32 layout[4];
    uint32 cursor_address;
    uint32 packet_address;
    uint32 ordering_address;
    uint32 words[3];
    uint32 fourth_word;
    uint32 fifth_word;
    uint32 tag;
    uint32 head;

    FUNCTION_MARKER(0x80045570, "SLUS_005.94");
    layout[0] = x;
    layout[1] = y;
    layout[2] = 0;
    layout[3] = quantity ? 0x64575757 : 0x64002080;
    cursor_address = r_u32(actor_address + 0x20);
    sub_80044F24(cursor_address, xport_host_ref(layout), quantity);
    cursor_address = r_u32(actor_address + 0x20);
    packet_address = r_u32(cursor_address);
    w_u32(cursor_address, packet_address + 20);
    words[0] = r_u32(0x800C0120);
    words[1] = r_u32(0x800C0124);
    words[2] = r_u32(0x800C0128);
    w_u32(packet_address, words[0]);
    w_u32(packet_address + 4, words[1]);
    w_u32(packet_address + 8, words[2]);
    fourth_word = r_u32(0x800C012C);
    fifth_word = r_u32(0x800C0130);
    w_u32(packet_address + 12, fourth_word);
    w_u32(packet_address + 16, fifth_word);
    w_u32(packet_address + 4, layout[3]);
    w_u16(packet_address + 8, layout[0]);
    w_u8(packet_address + 12, 0xE0);
    w_u16(packet_address + 10, layout[1]);
    cursor_address = r_u32(actor_address + 0x20);
    ordering_address = r_u32(cursor_address + 4);
    tag = r_u32(packet_address);
    head = r_u32(ordering_address);
    w_u32(packet_address, (tag & 0xFF000000) | (head & 0xFFFFFF));
    cursor_address = r_u32(actor_address + 0x20);
    ordering_address = r_u32(cursor_address + 4);
    head = r_u32(ordering_address);
    w_u32(ordering_address, (head & 0xFF000000) | (packet_address & 0xFFFFFF));
    layout[0] += 6;
    cursor_address = r_u32(actor_address + 0x20);
    sub_80044F24(cursor_address, xport_host_ref(layout), maximum);
    return layout[0];
}
