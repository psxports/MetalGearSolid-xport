#include "batch.h"

uint32 sub_800411B0(uint32 cursor_address, sint32 x, sint32 y, sint32 lagged, sint32 life, sint32 maximum, uint32 title_address)
{
    uint32 result;
    uint32 ordering;
    uint32 top;
    uint32 left;
    uint32 right;
    uint32 bottom;
    uint32 layout[4];
    uint32 text;
    uint32 packet;
    uint32 tag;
    uint32 head;
    uint32 code;
    uint32 vertex;
    uint32 channel;
    sint32 height;
    sint32 width;
    sint32 first_x;
    sint32 target_x;
    sint32 origin_x;
    sint32 start;
    sint32 end;
    sint32 product;

    FUNCTION_MARKER(0x800411B0, "SLUS_005.94");
    result = r_u32(0x800ADB44) & 0x80020400;
    if (result)
        return result;
    height = 5 - r_s16(title_address + 10);
    ordering = r_u32(cursor_address + 4);
    top = (uint32)y + 1;
    width = maximum / 8;
    left = (uint32)x + 4;
    layout[0] = left;
    layout[1] = (uint32)y + 4;
    layout[2] = 0;
    layout[3] = (sint32)title_address < 0 ? 0x64FFFFFF : 0x643030FF;
    text = r_u32(title_address);
    (void)draw_ui_glyphs(cursor_address, xport_host_ref(layout), xport_guest_ref(text));
    packet = emit_filled_rectangle(cursor_address, left - 1, layout[1] - 1, layout[0] - left + 2, 7, 0);
    code = r_u8(packet + 7);
    w_u8(packet + 7, code | 2);
    if (maximum < lagged)
        lagged = maximum;
    if (life < lagged)
    {
        packet = r_u32(cursor_address);
        w_u32(cursor_address, packet + 16);
        w_u8(packet + 3, 3);
        w_u8(packet + 7, 0x60);
        w_u16(packet + 8, (uint32)x + life / 8);
        w_u16(packet + 10, top);
        w_u16(packet + 12, (sint32)((uint32)lagged - (uint32)life) / 8);
        tag = r_u32(packet);
        w_u8(packet + 4, 200);
        w_u8(packet + 5, 0);
        w_u8(packet + 6, 0);
        w_u16(packet + 14, height);
        head = r_u32(ordering);
        w_u32(packet, (tag & 0xFF000000) | (head & 0xFFFFFF));
        head = r_u32(ordering);
        w_u32(ordering, (head & 0xFF000000) | (packet & 0xFFFFFF));
    }
    packet = r_u32(cursor_address);
    w_u32(cursor_address, packet + 36);
    w_u16(packet + 8, x);
    w_u16(packet + 10, top);
    right = (uint32)x + (sint32)((uint32)life + 7) / 8;
    w_u16(packet + 16, right);
    w_u16(packet + 18, top);
    w_u16(packet + 24, x);
    bottom = top + height;
    w_u16(packet + 26, bottom);
    w_u16(packet + 32, right);
    w_u16(packet + 34, bottom);
    start = r_u8(title_address + 4);
    first_x = r_s16(packet + 8);
    w_u8(packet + 4, start);
    start = r_u8(title_address + 5);
    w_u8(packet + 5, start);
    start = r_u8(title_address + 6);
    w_u8(packet + 6, start);
    for (vertex = 0; vertex < 3; ++vertex)
    {
        for (channel = 0; channel < 3; ++channel)
        {
            end = r_u8(title_address + 7 + channel);
            start = r_u8(title_address + 4 + channel);
            target_x = r_s16(packet + 16 + vertex * 8);
            origin_x = vertex == 0 && channel == 0 ? first_x : r_s16(packet + 8);
            product = (end - start) * (target_x - origin_x);
            if (vertex == 2 && channel == 2)
                w_u8(packet + 3, 8);
            w_u8(packet + 12 + vertex * 8 + channel, start + product / 128);
        }
    }
    tag = r_u32(packet);
    w_u8(packet + 7, 0x38);
    head = r_u32(ordering);
    w_u32(packet, (tag & 0xFF000000) | (head & 0xFFFFFF));
    head = r_u32(ordering);
    w_u32(ordering, (head & 0xFF000000) | (packet & 0xFFFFFF));
    packet = emit_filled_rectangle(cursor_address, x, top, width, height, 0x181800);
    code = r_u8(packet + 7);
    w_u8(packet + 7, code | 2);
    (void)emit_filled_rectangle(cursor_address, (uint32)x - 1, y, 1, height + 2, 0);
    (void)emit_filled_rectangle(cursor_address, x, y, width, 1, 0);
    (void)emit_filled_rectangle(cursor_address, x, (uint32)y + height + 1, width, 1, 0);
    (void)emit_filled_rectangle(cursor_address, (uint32)x + width, y, 1, height + 2, 0);
    packet = r_u32(cursor_address);
    w_u32(cursor_address, packet + 8);
    w_u8(packet + 3, 1);
    w_u32(packet + 4, 0xE100061F);
    ordering = r_u32(cursor_address + 4);
    tag = r_u32(packet);
    head = r_u32(ordering);
    w_u32(packet, (tag & 0xFF000000) | (head & 0xFFFFFF));
    ordering = r_u32(cursor_address + 4);
    head = r_u32(ordering);
    result = (head & 0xFF000000) | (packet & 0xFFFFFF);
    w_u32(ordering, result);
    return result;
}
