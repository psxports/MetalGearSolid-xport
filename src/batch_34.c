#include "batch.h"

uint32 sub_8003F500(uint32 packet_address, uint32 descriptor_address, uint32 x, uint32 y)
{
    sint32 offset;
    uint32 value;

    FUNCTION_MARKER(0x8003F500, "SLUS_005.94");
    offset = r_s8(descriptor_address + 9);
    w_u16(packet_address + 8, x + offset);
    offset = r_s8(descriptor_address + 10);
    w_u16(packet_address + 10, y + offset);
    value = r_u32(descriptor_address + 12);
    w_u32(packet_address + 12, value);
    value = r_u16(descriptor_address + 16);
    w_u16(packet_address + 16, value);
    value = r_u16(descriptor_address + 18);
    w_u16(packet_address + 18, value);
    return value;
}

uint32 sub_80045AD0(uint32 cursor_address, uint32 x, uint32 y, uint32 descriptor_address)
{
    uint32 packet_address;
    uint32 ordering_address;
    uint32 tag;
    uint32 head;
    uint32 result;

    FUNCTION_MARKER(0x80045AD0, "SLUS_005.94");
    packet_address = r_u32(cursor_address);
    w_u32(cursor_address, packet_address + 20);
    w_u32(packet_address + 4, 0x80808080);
    sub_8003F500(packet_address, descriptor_address, x - 2, y + 6);
    w_u8(packet_address + 3, 4);
    w_u8(packet_address + 7, 0x64);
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

uint32 sub_80045B84(uint32 cursor_address, uint32 x, uint32 y)
{
    FUNCTION_MARKER(0x80045B84, "SLUS_005.94");
    return sub_80045AD0(cursor_address, x, y, 0x800C0180);
}

uint32 sub_80045BAC(uint32 cursor_address, uint32 x, uint32 y)
{
    FUNCTION_MARKER(0x80045BAC, "SLUS_005.94");
    return sub_80045AD0(cursor_address, x, y, 0x800C01A0);
}
