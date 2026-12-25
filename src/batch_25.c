#include "batch.h"

uint32 sub_80041E20(uint32 text_address)
{
    FUNCTION_MARKER(0x80041E20, "SLUS_005.94");
    font_draw_text(0x800C00D8, text_address);
    return font_upload_buffer(0x800C00D8);
}

uint32 sub_8003D974(sint32 selection)
{
    uint32 text_address;
    sint32 status;
    uint32 value;

    FUNCTION_MARKER(0x8003D974, "SLUS_005.94");
    text_address = r_u32(0x800A0B38 + ((uint32)selection << 2));
    status = r_s16(0x800B75A2);
    if (status == 1)
    {
        if (selection == 9)
            text_address = r_u32(0x800A0B9C);
        else if (selection == 13)
            text_address = r_u32(0x800A0B98);
    }
    if (selection == 17)
    {
        value = r_u8(0x800B7584);
        w_u8(text_address + 0x2D, value + 0x30);
    }
    if (selection == 19 && r_s16(0x800B751A) >= 2)
        text_address = 0x800A0BA0;
    return sub_80041E20(text_address);
}

uint32 sub_80040480(sint32 selection)
{
    uint32 text_address;

    FUNCTION_MARKER(0x80040480, "SLUS_005.94");
    if (!selection)
    {
        if (r_s16(0x800B7590))
        {
            text_address = r_u32(0x800A0D24);
            w_u8(text_address + 0x70, 0x90);
            text_address = r_u32(0x800A0D24);
            w_u8(text_address + 0x71, 0xB6);
            text_address = r_u32(0x800A0D24);
            w_u8(text_address + 0x72, 0x91);
        }
        else
        {
            text_address = r_u32(0x800A0D24);
            w_u8(text_address + 0x70, 0xD0);
            text_address = r_u32(0x800A0D24);
            w_u8(text_address + 0x71, 3);
            text_address = r_u32(0x800A0D24);
            w_u8(text_address + 0x72, 0);
        }
    }
    text_address = r_u32(0x800A0D24 + ((uint32)selection << 2));
    return sub_80041E20(text_address);
}

uint32 sub_80041928(uint32 cursor_address, sint32 x, sint32 y)
{
    uint32 flags;
    sint32 life;
    sint32 maximum;

    FUNCTION_MARKER(0x80041928, "SLUS_005.94");
    flags = r_u32(0x800ADB44);
    life = r_s16(0x800B752E);
    maximum = r_s16(0x800B7530);
    w_u32(0x800ADB44, flags | 0x8000);
    return sub_800411B0(cursor_address, x, y, life, life, maximum, 0x800A0D4C);
}

uint32 sub_800456A4(uint32 actor_address, uint32 ordering_address, uint32 x, uint32 y, uint32 text_address, uint32 flags)
{
    uint32 layout[4];
    uint32 cursor_address;

    FUNCTION_MARKER(0x800456A4, "SLUS_005.94");
    (void)ordering_address;
    layout[0] = x;
    layout[1] = y;
    layout[3] = 0x64808080;
    layout[2] = flags;
    cursor_address = r_u32(actor_address + 0x20);
    draw_ui_glyphs(cursor_address, xport_host_ref(layout), xport_guest_ref(text_address));
    return layout[0];
}

uint32 sub_8003DAF4(uint32 actor_address, uint32 ordering_address, sint32 value)
{
    uint32 index;
    uint32 palette_address;
    uint32 image_address;
    PSX_RECT palette_rectangle;
    PSX_RECT image_rectangle;
    uint32 *pixels;
    size_t bytes;
    uint32 cursor_address;
    uint32 packet_address;
    uint32 width;
    uint32 height;
    uint32 tag;
    uint32 head;
    uint32 clut;
    uint32 result;

    FUNCTION_MARKER(0x8003DAF4, "SLUS_005.94");
    index = (uint32)value << 1;
    palette_address = get_sprite_resource(index + 0x21);
    image_address = get_sprite_resource(index + 0x22);
    palette_rectangle.y = 0x150;
    palette_rectangle.w = 16;
    palette_rectangle.x = 960;
    palette_rectangle.h = 1;
    pixels = (uint32 *)psx_addr(palette_address + 4, 32);
    if (!pixels)
        abort();
    LoadImagePSX(&palette_rectangle, pixels);
    image_rectangle.x = 960;
    image_rectangle.y = 0x151;
    width = r_u8(image_address + 2);
    image_rectangle.w = width;
    height = r_u8(image_address + 3);
    image_rectangle.h = height;
    bytes = (size_t)width * height * 2;
    pixels = (uint32 *)psx_addr(image_address + 4, bytes);
    if (!pixels)
        abort();
    LoadImagePSX(&image_rectangle, pixels);
    cursor_address = r_u32(actor_address + 0x20);
    packet_address = r_u32(cursor_address);
    w_u32(cursor_address, packet_address + 20);
    w_u8(packet_address + 13, 0x51);
    w_u16(packet_address + 8, 230);
    w_u8(packet_address + 12, 0);
    w_u16(packet_address + 10, 116);
    width = r_u8(image_address + 2);
    w_u16(packet_address + 16, width << 2);
    height = r_u8(image_address + 3);
    w_u32(packet_address + 4, 0x80808080);
    w_u16(packet_address + 18, height);
    w_u8(packet_address + 3, 4);
    tag = r_u32(packet_address);
    w_u8(packet_address + 7, 0x64);
    clut = ((uint16)palette_rectangle.y << 6) | (((uint16)palette_rectangle.x >> 4) & 0x3F);
    w_u16(packet_address + 14, clut);
    head = r_u32(ordering_address);
    w_u32(packet_address, (tag & 0xFF000000) | (head & 0x00FFFFFF));
    head = r_u32(ordering_address);
    result = (head & 0xFF000000) | (packet_address & 0x00FFFFFF);
    w_u32(ordering_address, result);
    return result;
}

uint32 sub_80041E5C(uint32 actor_address, uint32 ordering_address, uint32 text_address)
{
    uint32 flags;
    uint32 cursor_address;
    uint32 packet_address;
    uint32 words[4];
    uint32 last_word;
    uint32 tag;
    uint32 head;
    sint32 x;
    sint32 width;
    sint32 y;
    sint32 left;
    sint32 background_width;
    uint32 text_end;
    uint32 right;
    uint32 line_y;
    uint32 lower_y;
    uint32 corner;
    uint32 index;

    FUNCTION_MARKER(0x80041E5C, "SLUS_005.94");
    flags = r_u8(actor_address + 0x2B);
    cursor_address = r_u32(actor_address + 0x20);
    w_u8(actor_address + 0x2B, flags | 2);
    packet_address = r_u32(cursor_address);
    w_u32(cursor_address, packet_address + 20);
    words[0] = r_u32(0x800C0108);
    words[1] = r_u32(0x800C010C);
    words[2] = r_u32(0x800C0110);
    words[3] = r_u32(0x800C0114);
    w_u32(packet_address, words[0]);
    w_u32(packet_address + 4, words[1]);
    w_u32(packet_address + 8, words[2]);
    w_u32(packet_address + 12, words[3]);
    last_word = r_u32(0x800C0118);
    w_u32(packet_address + 16, last_word);
    tag = r_u32(packet_address);
    head = r_u32(ordering_address);
    w_u32(packet_address, (tag & 0xFF000000) | (head & 0x00FFFFFF));
    head = r_u32(ordering_address);
    w_u32(ordering_address, (head & 0xFF000000) | (packet_address & 0x00FFFFFF));
    x = r_s16(0x800C0110);
    width = r_s16(0x800C0118);
    y = r_s16(0x800C0112);
    left = x - 10;
    background_width = width + 10;
    text_end = sub_800456A4(actor_address, ordering_address, x - 8, y - 7, text_address, 0);
    cursor_address = r_u32(actor_address + 0x20);
    sub_80041928(cursor_address, left, 24);
    right = (uint32)left + text_end - (uint32)(x - 12);
    for (index = 0; index < 2; ++index)
    {
        cursor_address = r_u32(actor_address + 0x20);
        packet_address = r_u32(cursor_address);
        w_u32(cursor_address, packet_address + 24);
        w_u32(packet_address + 4, 0);
        w_u16(packet_address + 8, left);
        line_y = r_u16(0x800C0112);
        w_u16(packet_address + 12, right);
        w_u16(packet_address + 10, line_y - 9);
        line_y = r_u16(0x800C0112);
        w_u16(packet_address + 16, left);
        w_u16(packet_address + 14, line_y - 9);
        line_y = r_u16(0x800C0112);
        w_u16(packet_address + 20, right);
        w_u16(packet_address + 18, line_y);
        lower_y = r_u16(0x800C0112);
        w_u8(packet_address + 3, 5);
        corner = r_u16(packet_address + 20);
        tag = r_u32(packet_address);
        w_u16(packet_address + 20, corner + 10);
        w_u8(packet_address + 7, 0x2A);
        w_u16(packet_address + 22, lower_y);
        head = r_u32(ordering_address);
        w_u32(packet_address, (tag & 0xFF000000) | (head & 0x00FFFFFF));
        head = r_u32(ordering_address);
        w_u32(ordering_address, (head & 0xFF000000) | (packet_address & 0x00FFFFFF));
        cursor_address = r_u32(actor_address + 0x20);
        packet_address = r_u32(cursor_address);
        w_u32(cursor_address, packet_address + 16);
        w_u32(packet_address + 4, 0);
        w_u16(packet_address + 8, left);
        line_y = r_u16(0x800C0112);
        w_u16(packet_address + 12, background_width);
        w_u16(packet_address + 10, line_y);
        line_y = r_u16(0x800C011A);
        w_u16(packet_address + 14, line_y);
        w_u8(packet_address + 3, 3);
        tag = r_u32(packet_address);
        w_u8(packet_address + 7, 0x62);
        head = r_u32(ordering_address);
        w_u32(packet_address, (tag & 0xFF000000) | (head & 0x00FFFFFF));
        head = r_u32(ordering_address);
        w_u32(ordering_address, (head & 0xFF000000) | (packet_address & 0x00FFFFFF));
    }
    return 0;
}
