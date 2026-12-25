#include "batch.h"
#include <string.h>

uint32 sub_80044F24(uint32 cursor_address, XportMemoryRef layout, sint32 value)
{
    uint8 *local_layout = (uint8 *)layout.host_pointer;
    uint32 flags;
    uint32 ordering_address;
    uint32 color;
    sint32 remaining;
    sint32 offset;
    sint32 quotient;
    sint32 digit;
    uint32 packet_address;
    uint32 first_packet;
    uint32 words[4];
    uint32 last_word;
    uint32 tag;
    uint32 y;
    uint32 head;
    uint32 result;
    uint32 mode;
    uint32 origin;
    uint32 adjustment;
    uint32 next_packet;
    uint32 coordinate_address;
    uint32 coordinate;

    FUNCTION_MARKER(0x80044F24, "SLUS_005.94");
    offset = 0;
    first_packet = 0;
    if (layout.kind == XPORT_MEMORY_REF_GUEST)
        flags = r_u32(layout.guest_address + 8);
    else
        memcpy(&flags, local_layout + 8, sizeof(flags));
    ordering_address = r_u32(cursor_address + 4);
    if (layout.kind == XPORT_MEMORY_REF_GUEST)
        color = r_u32(layout.guest_address + 12);
    else
        memcpy(&color, local_layout + 12, sizeof(color));
    remaining = flags & 0x40 ? (sint32)flags >> 8 : 0;
    do
    {
        packet_address = r_u32(cursor_address);
        offset -= 6;
        w_u32(cursor_address, packet_address + 20);
        quotient = value / 10;
        digit = value - quotient * 10;
        value = quotient;
        if (!first_packet)
            first_packet = packet_address;
        words[0] = r_u32(0x800C0120);
        words[1] = r_u32(0x800C0124);
        words[2] = r_u32(0x800C0128);
        words[3] = r_u32(0x800C012C);
        w_u32(packet_address, words[0]);
        w_u32(packet_address + 4, words[1]);
        w_u32(packet_address + 8, words[2]);
        w_u32(packet_address + 12, words[3]);
        last_word = r_u32(0x800C0130);
        w_u32(packet_address + 16, last_word);
        tag = r_u32(packet_address);
        w_u32(packet_address + 4, color);
        w_u16(packet_address + 8, offset);
        if (layout.kind == XPORT_MEMORY_REF_GUEST)
            y = r_u32(layout.guest_address + 4);
        else
            memcpy(&y, local_layout + 4, sizeof(y));
        --remaining;
        w_u8(packet_address + 12, digit * 6 - 100);
        w_u16(packet_address + 10, y);
        head = r_u32(ordering_address);
        w_u32(packet_address, (tag & 0xFF000000) | (head & 0x00FFFFFF));
        head = r_u32(ordering_address);
        result = packet_address & 0x00FFFFFF;
        w_u32(ordering_address, (head & 0xFF000000) | result);
    }
    while (value > 0 || remaining > 0);
    if (first_packet)
    {
        if (layout.kind == XPORT_MEMORY_REF_GUEST)
            flags = r_u32(layout.guest_address + 8);
        else
            memcpy(&flags, local_layout + 8, sizeof(flags));
        mode = flags & 15;
        if (layout.kind == XPORT_MEMORY_REF_GUEST)
            origin = r_u32(layout.guest_address);
        else
            memcpy(&origin, local_layout, sizeof(origin));
        if (mode == 1)
        {
            adjustment = origin;
            origin += (uint32)offset;
            if (layout.kind == XPORT_MEMORY_REF_GUEST)
                w_u32(layout.guest_address, origin);
            else
                memcpy(local_layout, &origin, sizeof(origin));
        }
        else if (mode == 2)
            adjustment = origin - (uint32)(offset / 2);
        else
        {
            adjustment = origin - (uint32)offset;
            if (layout.kind == XPORT_MEMORY_REF_GUEST)
                w_u32(layout.guest_address, adjustment);
            else
                memcpy(local_layout, &adjustment, sizeof(adjustment));
        }
        next_packet = first_packet;
        result = next_packet < r_u32(cursor_address);
        coordinate_address = next_packet + 8;
        while (result)
        {
            coordinate = r_u16(coordinate_address);
            next_packet += 20;
            w_u16(coordinate_address, coordinate + adjustment);
            result = next_packet < r_u32(cursor_address);
            coordinate_address += 20;
        }
    }
    return result;
}
