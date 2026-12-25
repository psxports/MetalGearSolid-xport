#include "batch.h"

uint32 sub_8003C0BC(uint32 packet_address, uint32 x, uint32 y, uint32 template_address, uint32 color)
{
    uint32 value;
    uint32 clut;

    FUNCTION_MARKER(0x8003C0BC, "SLUS_005.94");
    w_u16(packet_address + 8, x);
    w_u16(packet_address + 10, y);
    value = r_u8(template_address);
    w_u8(packet_address + 12, value);
    value = r_u8(template_address + 1);
    w_u8(packet_address + 13, value);
    value = r_u8(template_address + 2);
    w_u16(packet_address + 16, value);
    value = r_u8(template_address + 3);
    w_u16(packet_address + 18, value);
    clut = r_u16(0x800ADC20);
    w_u8(packet_address + 3, 4);
    w_u32(packet_address + 4, color);
    w_u8(packet_address + 7, 0x66);
    w_u16(packet_address + 14, clut);
    return 0x66;
}

uint32 sub_8003C114(uint32 cursor_address, uint32 sprite_address, uint32 template_address)
{
    uint32 first_packet;
    uint32 second_packet;
    uint32 x;
    uint32 packet_x;
    uint32 y;
    uint32 width;
    uint32 height;
    uint32 color;
    uint32 ordering_address;
    uint32 tag;
    uint32 head;
    uint32 word0;
    uint32 word1;
    uint32 word2;
    uint32 word3;
    uint32 result;

    FUNCTION_MARKER(0x8003C114, "SLUS_005.94");
    first_packet = r_u32(cursor_address);
    x = (uint32)r_s16(sprite_address + 8);
    w_u32(cursor_address, first_packet + 16);
    w_u16(first_packet + 8, 0xFFDE);
    packet_x = r_u16(first_packet + 8);
    y = r_u16(sprite_address + 10);
    width = x - packet_x;
    w_u16(first_packet + 10, y);
    w_u16(first_packet + 12, width);
    height = r_u8(template_address + 3);
    w_u16(first_packet + 14, height);
    color = r_u32(sprite_address + 4);
    w_u8(first_packet + 3, 3);
    w_u32(first_packet + 4, color);
    w_u8(first_packet + 7, 0x62);
    ordering_address = r_u32(cursor_address + 4);
    tag = r_u32(first_packet);
    head = r_u32(ordering_address);
    w_u32(first_packet, (tag & 0xFF000000) | (head & 0x00FFFFFF));
    ordering_address = r_u32(cursor_address + 4);
    head = r_u32(ordering_address);
    w_u32(ordering_address, (head & 0xFF000000) | (first_packet & 0x00FFFFFF));
    second_packet = r_u32(cursor_address);
    w_u32(cursor_address, second_packet + 16);
    word0 = r_u32(first_packet);
    word1 = r_u32(first_packet + 4);
    word2 = r_u32(first_packet + 8);
    word3 = r_u32(first_packet + 12);
    w_u32(second_packet, word0);
    w_u32(second_packet + 4, word1);
    w_u32(second_packet + 8, word2);
    w_u32(second_packet + 12, word3);
    width = r_u8(template_address + 2);
    x += width;
    width = 69 - x;
    w_u16(second_packet + 8, x);
    w_u16(second_packet + 12, width);
    ordering_address = r_u32(cursor_address + 4);
    tag = r_u32(second_packet);
    head = r_u32(ordering_address);
    w_u32(second_packet, (tag & 0xFF000000) | (head & 0x00FFFFFF));
    ordering_address = r_u32(cursor_address + 4);
    head = r_u32(ordering_address);
    result = (head & 0xFF000000) | (second_packet & 0x00FFFFFF);
    w_u32(ordering_address, result);
    return result;
}

uint32 sub_8003CCD4(uint32 cursor_address, sint32 position, uint32 style)
{
    uint32 packet_address;
    uint32 color;
    uint32 ordering_address;
    uint32 tag;
    uint32 head;
    uint32 result;

    FUNCTION_MARKER(0x8003CCD4, "SLUS_005.94");
    packet_address = r_u32(cursor_address);
    w_u32(cursor_address, packet_address + 20);
    color = r_u32(0x800A0B0C + (style << 2));
    sub_8003C0BC(packet_address, (uint32)position - 34, 0xFFFFFFF4, 0x800A0A60 + (style << 3), color);
    ordering_address = r_u32(cursor_address + 4);
    tag = r_u32(packet_address);
    head = r_u32(ordering_address);
    w_u32(packet_address, (tag & 0xFF000000) | (head & 0x00FFFFFF));
    ordering_address = r_u32(cursor_address + 4);
    head = r_u32(ordering_address);
    result = (head & 0xFF000000) | (packet_address & 0x00FFFFFF);
    w_u32(ordering_address, result);
    return result;
}
