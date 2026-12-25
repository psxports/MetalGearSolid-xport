#include "demosel.h"

uint32 demosel_initialize_font_record(uint32 actor_address, uint32 index)
{
    uint32 font_address;
    uint32 region_address;
    uint32 rectangle_words[2];
    uint32 rectangle_reference;
    uint32 value;
    uint32 x;
    uint32 y;
    uint32 palette_x;
    uint32 palette_y;
    uint32 bytes;
    uint32 buffer_address;
    uint32 color;
    uint32 result;

    FUNCTION_MARKER(0x800C5D64, "demosel");
    font_address = actor_address + index * 44 + 0x324;
    region_address = actor_address + index * 224;
    x = r_u32(actor_address + 0xDB8);
    y = r_u32(actor_address + 0xDBC);
    rectangle_words[0] = (uint16)x | ((uint32)(uint16)y << 16);
    rectangle_words[1] = 0x00140040;
    value = r_u32(actor_address + 0xDB8);
    w_u16(region_address + 0x5D0, value);
    value = r_u32(actor_address + 0xDBC);
    w_u16(region_address + 0x5D2, value);
    palette_x = r_u32(actor_address + 0xDC0);
    value = r_u32(actor_address + 0xDBC);
    palette_y = r_u32(actor_address + 0xDC4);
    w_u32(actor_address + 0xDBC, value + 20);
    rectangle_reference = retain_font_rectangle(rectangle_words);
    font_initialize(xport_guest_ref(font_address), rectangle_reference, palette_x, palette_y);
    value = r_u32(actor_address + 0xDC0);
    w_u16(region_address + 0x5D4, value);
    value = r_u32(actor_address + 0xDC4);
    w_u16(region_address + 0x5D6, value);
    value = r_u32(actor_address + 0xDC4);
    w_u32(actor_address + 0xDC4, value + 20);
    font_configure(xport_guest_ref(font_address), -1, -1, 0, 6, 2, 0);
    bytes = font_buffer_size(xport_guest_ref(font_address));
    buffer_address = allocate_heap_block(2, bytes);
    font_bind_buffer(xport_guest_ref(font_address), buffer_address);
    color = r_u32(0x800C5988 + index * 12);
    font_set_palette(xport_guest_ref(font_address), 0, color, 0);
    result = font_upload_palette(xport_guest_ref(font_address));
    release_font_rectangle(rectangle_reference);
    return result;
}

#include "psx.h"
#include <stdlib.h>

uint32 demosel_update_text_record(uint32 actor_address, uint32 index)
{
    uint32 region_address;
    uint32 text_address;
    uint32 font_address;
    uint32 mode;
    uint32 value;
    uint32 coordinate;
    sint32 half_height;

    FUNCTION_MARKER(0x800C5EA4, "demosel");
    region_address = actor_address + index * 224;
    text_address = r_u32(region_address + 0x5C0);
    if (!text_address)
        return index << 1;
    font_address = actor_address + index * 44 + 0x324;
    font_draw_text(font_address, text_address);
    font_upload_buffer(font_address);
    font_upload_palette(xport_guest_ref(font_address));
    value = r_u8(font_address + 7);
    w_u16(region_address + 0x5CC, value);
    value = r_u16(font_address + 0x1E);
    w_u16(region_address + 0x5CE, value - 1);
    mode = r_u32(0x800C5980 + index * 12);
    if (!mode)
    {
        value = r_u16(0x800C5984 + index * 12);
        w_u16(region_address + 0x5C8, value);
        value = r_u16(0x800C5986 + index * 12);
        w_u16(region_address + 0x5CA, value);
    }
    else if (mode == 1)
    {
        value = r_u8(font_address + 7);
        coordinate = r_u16(0x800C5984 + index * 12);
        w_u16(region_address + 0x5C8, coordinate - (value >> 1));
        half_height = r_s16(font_address + 0x1E) / 2;
        coordinate = r_u16(0x800C5986 + index * 12);
        w_u16(region_address + 0x5CA, coordinate - (uint32)half_height);
    }
    w_u32(region_address + 0x5C0, 0);
    w_u16(region_address + 0x5C4, 1);
    return region_address;
}

uint32 demosel_draw_text_records(uint32 actor_address, uint32 ordering_address)
{
    uint32 region_address;
    uint32 packet_offset;
    uint32 frame;
    uint32 sprite_address;
    uint32 shadow_address;
    uint32 tag;
    uint32 head;
    uint32 value;
    uint32 first;
    uint32 second;
    uint32 third;
    uint32 fourth;
    uint32 palette_x;
    uint32 palette_y;
    uint32 pass;
    uint32 offset;
    uint32 any;
    sint32 delta;

    FUNCTION_MARKER(0x800C6008, "demosel");
    region_address = actor_address;
    packet_offset = 0x4F8;
    any = 0;
    for (pass = 0; pass < 10; ++pass)
    {
        if (r_s16(region_address + 0x5C4) != 1)
            continue;
        frame = r_u32(0x800AE0A0);
        sprite_address = actor_address + packet_offset + frame * 20;
        w_u32(sprite_address + 4, 0x00808080);
        value = r_u32(region_address + 0x5C8);
        any = 1;
        w_u32(sprite_address + 8, value);
        value = r_u32(region_address + 0x5CC);
        w_u8(sprite_address + 0x0C, 0);
        w_u32(sprite_address + 0x10, value);
        value = r_u16(region_address + 0x5D2);
        w_u8(sprite_address + 0x0D, value);
        palette_y = r_u16(region_address + 0x5D6);
        palette_x = r_u16(region_address + 0x5D4);
        w_u8(sprite_address + 3, 4);
        tag = r_u32(sprite_address);
        w_u8(sprite_address + 7, 0x64);
        frame = r_u32(0x800AE0A0);
        shadow_address = actor_address + packet_offset + frame * 80 + 40;
        w_u16(sprite_address + 0x0E, (palette_y << 6) | ((palette_x >> 4) & 0x3F));
        head = r_u32(ordering_address);
        w_u32(sprite_address, (tag & 0xFF000000) | (head & 0x00FFFFFF));
        head = r_u32(ordering_address);
        w_u32(ordering_address, (head & 0xFF000000) | (sprite_address & 0x00FFFFFF));
        for (offset = 0; offset < 8; offset += 2)
        {
            first = r_u32(sprite_address);
            second = r_u32(sprite_address + 4);
            third = r_u32(sprite_address + 8);
            fourth = r_u32(sprite_address + 0x0C);
            w_u32(shadow_address, first);
            w_u32(shadow_address + 4, second);
            w_u32(shadow_address + 8, third);
            w_u32(shadow_address + 0x0C, fourth);
            value = r_u32(sprite_address + 0x10);
            w_u32(shadow_address + 0x10, value);
            w_u32(shadow_address + 4, 0x64000000);
            delta = r_s8(0x800C59F8 + offset);
            value = r_u16(shadow_address + 8);
            w_u16(shadow_address + 8, value + (uint32)delta);
            delta = r_s8(0x800C59F9 + offset);
            value = r_u16(shadow_address + 10);
            w_u16(shadow_address + 10, value + (uint32)delta);
            tag = r_u32(shadow_address);
            head = r_u32(ordering_address);
            w_u32(shadow_address, (tag & 0xFF000000) | (head & 0x00FFFFFF));
            head = r_u32(ordering_address);
            w_u32(ordering_address, (head & 0xFF000000) | (shadow_address & 0x00FFFFFF));
            shadow_address += 20;
        }
        packet_offset += 224;
        region_address += 224;
    }
    if (!any)
        return 0;
    w_u32(actor_address + 0x4F4, 0xE100041D);
    w_u8(actor_address + 0x4F3, 1);
    tag = r_u32(actor_address + 0x4F0);
    head = r_u32(ordering_address);
    w_u32(actor_address + 0x4F0, (tag & 0xFF000000) | (head & 0x00FFFFFF));
    head = r_u32(ordering_address);
    value = (actor_address + 0x4F0) & 0x00FFFFFF;
    w_u32(ordering_address, (head & 0xFF000000) | value);
    return value;
}

uint32 demosel_update_text_palette(uint32 actor_address)
{
    uint32 index;
    uint32 phase;
    uint32 state;
    uint32 level;
    uint32 flag;

    FUNCTION_MARKER(0x800C628C, "demosel");
    for (index = 0; index < 10; ++index)
        set_font_array_324_palette(actor_address, index, 0);
    if (r_u32(actor_address + 0xDD8))
    {
        phase = r_u32(actor_address + 0xDE4);
        if ((sint32)phase >= 65)
            return phase << 1;
        level = 25 - (uint32)((sint32)(phase * 25) / 64);
        return set_font_array_324_palette(actor_address, 4, (level << 10) | (level << 5) | level);
    }
    flag = r_u32(actor_address + 0xDDC);
    if (!flag)
        return 0;
    state = r_u32(actor_address + 0xDD4);
    switch (state)
    {
    case 0:
    case 1:
    case 2:
        return set_font_array_324_palette(actor_address, 0, 0x6739);
    case 3:
    case 4:
        set_font_array_324_palette(actor_address, 1, 0x6739);
        return set_font_array_324_palette(actor_address, 2, 0x6739);
    case 5:
    case 6:
    case 7:
    case 8:
        return set_font_array_324_palette(actor_address, 3, 0x6739);
    case 9:
        return set_font_array_324_palette(actor_address, 4, 0x6739);
    case 10:
        return set_font_array_324_palette(actor_address, 5, 0x6739);
    default:
        return state << 2;
    }
}

uint32 demosel_update_disc_exit(uint32 actor_address)
{
    uint32 phase;
    uint32 result;
    uint32 selection;
    uint32 arguments[3];

    FUNCTION_MARKER(0x800C69C0, "demosel");
    if (r_u32(actor_address + 0xDD8))
    {
        phase = r_u32(actor_address + 0xDE4);
        w_u32(actor_address + 0xDE4, phase + 1);
    }
    demosel_update_text_palette(actor_address);
    demosel_update_disc_check(actor_address);
    if (!r_u32(actor_address + 0xDDC) && r_s32(actor_address + 0xDE0) >= 160)
        w_u32(actor_address + 0xDDC, 1);
    result = r_u32(actor_address + 0xDE0) + 1;
    phase = r_u32(actor_address + 0xDE4);
    w_u32(actor_address + 0xDE0, result);
    if ((sint32)phase < 72)
        return result;
    selection = r_u32(actor_address + 0xDF0);
    /* State 11 retains the originating menu choice 7 through 10 */
    if (selection < 7 || selection > 10)
        abort();
    arguments[0] = selection == 8 || selection == 10;
    arguments[1] = selection >= 9 ? 3 : 0;
    arguments[2] = r_u32(actor_address + 0xDCC);
    gcl_exec_procedure(r_u32(actor_address + 0x31C), 3, arguments);
    return request_actor_destruction(actor_address);
}

uint32 demosel_clear_words_2d4(uint32 actor_address)
{
    uint32 address;
    sint32 index;

    FUNCTION_MARKER(0x800C6AFC, "demosel");
    address = actor_address + 0x2F0;
    for (index = 7; index >= 0; --index)
    {
        w_u32(address, 0);
        address -= 4;
    }
    return 0xFFFFFFFF;
}

uint32 demosel_clear_words_2f4(uint32 actor_address)
{
    uint32 address;
    sint32 index;

    FUNCTION_MARKER(0x800C6B1C, "demosel");
    address = actor_address + 0x314;
    for (index = 8; index >= 0; --index)
    {
        w_u32(address, 0);
        address -= 4;
    }
    return 0xFFFFFFFF;
}

uint32 demosel_clear_text_palettes(uint32 actor_address)
{
    uint32 index;

    FUNCTION_MARKER(0x800C6B3C, "demosel");
    for (index = 0; index < 10; ++index)
        set_font_array_324_palette(actor_address, index, 0);
    return 0;
}

uint32 demosel_set_panel_geometry(uint32 actor_address, uint32 x, uint32 y, uint32 width, uint32 height, uint32 shade, uint32 style)
{
    static const uint8 left_index[9] = { 0, 2, 0, 2, 1, 1, 0, 2, 1 };
    static const uint8 right_index[9] = { 1, 3, 1, 3, 2, 2, 1, 3, 2 };
    static const uint8 top_index[9] = { 0, 0, 2, 2, 0, 2, 1, 1, 1 };
    static const uint8 bottom_index[9] = { 1, 1, 3, 3, 1, 3, 2, 2, 2 };
    uint32 horizontal[4];
    uint32 vertical[4];
    uint32 index;
    uint32 vertex;
    uint32 relative;
    uint32 packet_address;
    uint32 left;
    uint32 right;
    uint32 top;
    uint32 bottom;

    FUNCTION_MARKER(0x800C6B8C, "demosel");
    packet_address = actor_address + 0x16C;
    for (index = 0; index < 9; ++index)
    {
        w_u32(actor_address + 0x2F4 + index * 4, 512);
        w_u8(packet_address + 4, shade);
        w_u8(packet_address + 5, shade);
        w_u8(packet_address + 6, shade);
        packet_address += 40;
    }
    if (style > 1)
        return 1;
    if (!style)
    {
        horizontal[0] = x - 8;
        horizontal[1] = x;
        horizontal[2] = x + width;
        horizontal[3] = x + width + 8;
        vertical[0] = y - 8;
        vertical[1] = y;
        vertical[2] = y + height;
        vertical[3] = y + height + 8;
        w_u16(actor_address + 0x19C, horizontal[2]);
        w_u16(actor_address + 0x1C6, vertical[2]);
        w_u16(actor_address + 0x1CE, vertical[2]);
    }
    else
    {
        horizontal[0] = x - 6;
        horizontal[1] = x + 2;
        horizontal[2] = x + width - 2;
        horizontal[3] = x + width + 6;
        vertical[0] = y - 6;
        vertical[1] = y + 2;
        vertical[2] = y + height - 2;
        vertical[3] = y + height + 6;
    }
    for (index = 0; index < 9; ++index)
    {
        left = horizontal[left_index[index]];
        right = horizontal[right_index[index]];
        top = vertical[top_index[index]];
        bottom = vertical[bottom_index[index]];
        for (vertex = 0; vertex < 4; ++vertex)
        {
            relative = index * 40 + 8 + vertex * 8;
            if (style || relative != 0x30)
                w_u16(actor_address + 0x16C + relative, (vertex & 1) ? right : left);
            if (style || (relative + 2 != 0x5A && relative + 2 != 0x62))
                w_u16(actor_address + 0x16C + relative + 2, vertex < 2 ? top : bottom);
        }
    }
    return y + height + (style ? 6 : 0);
}

static void demosel_copy_draw_packet(uint32 destination_address, uint32 source_address)
{
    uint32 offset;
    uint32 first;
    uint32 second;
    uint32 third;
    uint32 fourth;

    for (offset = 0; offset < 32; offset += 16)
    {
        first = r_u32(source_address + offset);
        second = r_u32(source_address + offset + 4);
        third = r_u32(source_address + offset + 8);
        fourth = r_u32(source_address + offset + 12);
        w_u32(destination_address + offset, first);
        w_u32(destination_address + offset + 4, second);
        w_u32(destination_address + offset + 8, third);
        w_u32(destination_address + offset + 12, fourth);
    }
    first = r_u32(source_address + 32);
    second = r_u32(source_address + 36);
    w_u32(destination_address + 32, first);
    w_u32(destination_address + 36, second);
}

uint32 demosel_copy_draw_packets(uint32 actor_address)
{
    uint32 group;
    uint32 index;
    uint32 frame;
    uint32 primitive_address;
    uint32 destination_address;
    uint32 source_address;
    uint32 state;
    uint32 phase;
    uint32 red;
    uint32 green;
    uint32 blue;
    uint32 product;
    uint32 value;

    FUNCTION_MARKER(0x800C6E78, "demosel");
    for (group = 0; group < 2; ++group)
    {
        frame = r_u32(0x800AE0A0);
        primitive_address = r_u32(actor_address + 0x24 + group * 4);
        destination_address = r_u32(primitive_address + 0x40 + (frame << 2));
        source_address = actor_address + (group ? 0x16C : 0x2C);
        for (index = 0; index < (group ? 9u : 8u); ++index)
        {
            demosel_copy_draw_packet(destination_address, source_address);
            if (!group)
            {
                state = r_u32(actor_address + 0x320);
                if (state - 6 < 2 || state - 8 < 2 || state == 10)
                {
                    red = r_u8(destination_address + 4);
                    phase = r_u32(actor_address + 0xDC8);
                    green = r_u8(destination_address + 5);
                    blue = r_u8(destination_address + 6);
                    product = red * phase;
                    w_u8(destination_address + 4, red - (uint32)((sint32)product / 16));
                    phase = r_u32(actor_address + 0xDC8);
                    product = green * phase;
                    w_u8(destination_address + 5, green - (uint32)((sint32)product / 16));
                    phase = r_u32(actor_address + 0xDC8);
                    product = blue * phase;
                    w_u8(destination_address + 6, blue - (uint32)((sint32)product / 16));
                }
            }
            value = r_u16(actor_address + (group ? 0x2F4 : 0x2D4) + index * 4);
            w_u16(destination_address, value);
            source_address += 40;
            destination_address += 40;
        }
    }
    return 0;
}



void demosel_initialize_logo_vectors(uint32 actor_address)
{
    uint32 previous_address;
    uint32 current_address;
    uint32 output_address;
    uint32 first;
    uint32 second;
    sint32 count;
    sint32 value;

    FUNCTION_MARKER(0x800C9310, "demosel");
    previous_address = 0x800C5A02;
    count = r_s16(0x800C5A00);
    w_u16(0x1F800004, 0);
    output_address = actor_address + 0x14A8;
    current_address = 0x800C5A08;
    while (count > 0)
    {
        first = r_u16(previous_address);
        second = r_u16(current_address - 2);
        w_u16(0x1F800000, first - second);
        first = r_u16(current_address - 4);
        second = r_u16(current_address);
        w_u16(0x1F800002, first - second);
        VectorNormalSS((SVECTOR *)psx_addr(0x1F800000, 8), (SVECTOR *)psx_addr(0x1F800008, 8));
        value = -r_s16(0x1F800008);
        w_u16(output_address, (uint32)(value / 8));
        value = -r_s16(0x1F80000A);
        w_u16(output_address + 2, (uint32)(value / 8));
        current_address += 8;
        previous_address += 8;
        --count;
        output_address += 4;
    }
}

uint32 demosel_create_logo_actor(uint32 signal_address)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800C9404, "demosel");
    actor_address = actor_new(1, 0x1660);
    if (!actor_address)
        return 0;
    actor_set_named(actor_address, 0x800C9168, 0x800C92FC, 0x800C9884);
    w_u16(actor_address + 0x20, 1);
    w_u16(actor_address + 0x22, 0);
    w_u16(actor_address + 0x24, 0);
    w_u32(actor_address + 0x1658, 0);
    w_u32(actor_address + 0x165C, signal_address);
    w_u32(0x8009FBB0, 3);
    function_80034b24(0xFF0000FE, 0);
    function_80034b24(0x01FFFF0B, 0);
    function_8003483c(0, 63, 15);
    demosel_initialize_logo_vectors(actor_address);
    return actor_address;
}

uint32 demosel_act_logo(uint32 actor_address)
{
    uint32 frame;
    uint32 ordering_address;
    uint32 value;
    uint32 signal_address;
    sint32 phase;
    sint32 color;
    sint32 status;

    FUNCTION_MARKER(0x800C9168, "demosel");
    w_u32(0x8009FBB0, 3);
    frame = r_u32(0x800AE0A0);
    phase = r_s16(actor_address + 0x22);
    ordering_address = r_u32(0x800B4358 + (frame << 2));
    if (phase < 256)
    {
        demosel_draw_logo(actor_address, ordering_address);
        color = r_s16(actor_address + 0x22);
        link_fullscreen_shade(actor_address, ordering_address, (uint32)color);
        value = r_u16(actor_address + 0x22) + 3;
        w_u16(actor_address + 0x22, value);
        if ((sint16)value < 256)
            return 1;
        if (r_s16(actor_address + 0x20) > 0)
        {
            w_u16(actor_address + 0x22, 255);
            return 255;
        }
        w_u16(actor_address + 0x22, 256);
        return function_8003483c(0, 63, 123);
    }
    if (phase == 256)
    {
        demosel_draw_logo(actor_address, ordering_address);
        if (!r_u32(actor_address + 0x1658))
        {
            value = r_u16(actor_address + 0x24);
            w_u16(actor_address + 0x24, value + 1);
        }
        signal_address = r_u32(actor_address + 0x165C);
        if (r_u32(signal_address) != 1)
            return 257;
        w_u16(actor_address + 0x22, 257);
        w_u16(actor_address + 0x24, 32);
        return 32;
    }
    color = phase - 256;
    if (color >= 256)
        color = 255;
    link_fullscreen_shade(actor_address, ordering_address, (uint32)color);
    demosel_draw_logo(actor_address, ordering_address);
    value = r_u16(actor_address + 0x22) + 4;
    w_u16(actor_address + 0x22, value);
    if ((sint16)value < 543)
        return 542;
    w_u16(actor_address + 0x22, 542);
    status = stream_playback_status();
    if (status == -1)
        return request_actor_destruction(actor_address);
    return (uint32)status;
}

uint32 demosel_draw_logo(uint32 actor_address, uint32 ordering_address)
{
    uint32 previous_address;
    uint32 current_address;
    uint32 vector_address;
    uint32 line_address;
    uint32 quad_address;
    uint32 second_quad;
    uint32 packet_address;
    uint32 frame;
    uint32 tag;
    uint32 head;
    uint32 value;
    uint32 age;
    uint32 color;
    uint32 x1_outer;
    sint32 count;
    sint32 progress;
    sint32 animate;
    sint32 dx;
    sint32 dy;
    sint32 nx;
    sint32 ny;
    sint32 x0;
    sint32 x1;
    sint32 y0;
    sint32 y1;
    sint32 intensity0;
    sint32 intensity1;
    sint32 distance0;
    sint32 distance1;
    sint32 middle_x;
    sint32 middle_y;
    sint32 offset_x;
    sint32 offset_y;
    sint32 shift;
    sint32 result;

    FUNCTION_MARKER(0x800C8B7C, "demosel");
    vector_address = actor_address + 0x14A8;
    count = r_s16(0x800C5A00);
    frame = r_u32(0x800AE0A0);
    previous_address = 0x800C5A02;
    progress = r_s16(actor_address + 0x20);
    line_address = actor_address + frame * 2160 + 0x388;
    quad_address = actor_address + frame * 432 + 0x28;
    if (progress > 0)
    {
        if (progress < count + 16)
            w_u16(actor_address + 0x20, (uint32)progress + 2);
        else
            w_u16(actor_address + 0x20, 0);
    }
    animate = progress != 0;
    if (!animate)
        progress = 16;
    current_address = 0x800C5A08;
    while (count > 0)
    {
        dx = 0;
        dy = 0;
        if (animate)
        {
            if (progress < 8)
            {
                nx = r_s16(vector_address);
                ny = r_s16(vector_address + 2);
                dx = nx >> ((uint32)progress & 31);
                dy = ny >> ((uint32)progress & 31);
                if ((count / 4) * 4 == count - 2)
                {
                    dx = -dx;
                    dy = -dy;
                }
            }
            --progress;
            if (progress < 0)
                break;
        }
        x1 = r_s16(current_address - 2);
        y1 = r_s16(current_address);
        x1 += dx * 2;
        x0 = r_s16(previous_address);
        y0 = r_s16(current_address - 4);
        w_u16(line_address + 16, (uint32)x1);
        x0 += dx;
        y0 += dy;
        y1 += dy * 2;
        w_u16(line_address + 8, (uint32)x0);
        w_u16(line_address + 10, (uint32)y0);
        w_u16(line_address + 18, (uint32)y1);
        distance0 = x0 - 160;
        distance1 = x1 - 160;
        if (distance0 < 0)
            distance0 = -distance0;
        if (distance1 < 0)
            distance1 = -distance1;
        intensity0 = 255 - distance0;
        intensity1 = 255 - distance1;
        if (intensity0 >= 256)
            intensity0 = 255;
        if (intensity1 >= 256)
            intensity1 = 255;
        value = sub_800D102C((uint32)intensity0, (uint32)progress);
        w_u32(line_address + 4, value);
        value = sub_800D102C((uint32)intensity1, (uint32)progress);
        w_u32(line_address + 12, value);
        w_u8(line_address + 3, 4);
        w_u8(line_address + 7, 0x50);
        head = r_u32(ordering_address);
        tag = r_u32(line_address);
        w_u32(line_address, (tag & 0xFF000000) | (head & 0x00FFFFFF));
        head = r_u32(ordering_address);
        w_u32(ordering_address, (head & 0xFF000000) | (line_address & 0x00FFFFFF));
        line_address += 20;
        if ((uint32)(progress - 8) < 6)
        {
            middle_x = (x0 + x1) / 2;
            middle_y = (y0 + y1) / 2;
            ny = r_s16(vector_address + 2);
            nx = r_s16(vector_address);
            w_u16(quad_address + 24, (uint32)middle_x);
            w_u16(quad_address + 26, (uint32)middle_y);
            w_u32(quad_address + 4, 0);
            w_u32(quad_address + 12, 0);
            w_u32(quad_address + 28, 0);
            w_u32(quad_address + 20, 0x00804000);
            w_u8(quad_address + 3, 8);
            shift = progress - 6;
            offset_x = -(ny >> ((uint32)shift & 31));
            offset_y = nx >> ((uint32)shift & 31);
            w_u8(quad_address + 7, 0x3A);
            x1_outer = (uint32)(x1 - offset_x);
            w_u16(quad_address + 16, (uint32)(x0 - offset_x));
            w_u16(quad_address + 10, (uint32)(y1 - offset_y));
            w_u16(quad_address + 18, (uint32)(y0 - offset_y));
            w_u16(quad_address + 32, (uint32)(x0 + offset_x));
            w_u16(quad_address + 34, (uint32)(y0 + offset_y));
            w_u16(quad_address + 8, x1_outer);
            tag = r_u32(quad_address);
            head = r_u32(ordering_address);
            w_u32(quad_address, (tag & 0xFF000000) | (head & 0x00FFFFFF));
            head = r_u32(ordering_address);
            w_u32(ordering_address, (head & 0xFF000000) | (quad_address & 0x00FFFFFF));
            second_quad = quad_address + 36;
            w_u16(second_quad + 16, (uint32)(x1 + offset_x));
            w_u16(second_quad + 10, (uint32)(y1 - offset_y));
            w_u16(second_quad + 18, (uint32)(y1 + offset_y));
            w_u16(second_quad + 24, (uint32)middle_x);
            w_u16(second_quad + 8, x1_outer);
            w_u16(second_quad + 26, (uint32)middle_y);
            w_u16(second_quad + 32, (uint32)(x0 + offset_x));
            w_u16(second_quad + 34, (uint32)(y0 + offset_y));
            w_u32(second_quad + 4, 0);
            w_u32(second_quad + 12, 0);
            w_u32(second_quad + 28, 0);
            w_u32(second_quad + 20, 0x00804000);
            w_u8(second_quad + 3, 8);
            w_u8(second_quad + 7, 0x3A);
            tag = r_u32(second_quad);
            head = r_u32(ordering_address);
            w_u32(second_quad, (tag & 0xFF000000) | (head & 0x00FFFFFF));
            head = r_u32(ordering_address);
            w_u32(ordering_address, (head & 0xFF000000) | (second_quad & 0x00FFFFFF));
            quad_address += 72;
        }
        current_address += 8;
        vector_address += 4;
        --count;
        previous_address += 8;
    }
    frame = r_u32(0x800AE0A0);
    packet_address = actor_address + (frame << 3) + 0x1468;
    w_u32(packet_address + 4, 0xE1000620);
    w_u8(packet_address + 3, 1);
    tag = r_u32(packet_address);
    head = r_u32(ordering_address);
    w_u32(packet_address, (tag & 0xFF000000) | (head & 0x00FFFFFF));
    head = r_u32(ordering_address);
    w_u32(ordering_address, (head & 0xFF000000) | (packet_address & 0x00FFFFFF));
    result = r_s16(actor_address + 0x20);
    if (result)
        return (uint32)result;
    age = r_u16(actor_address + 0x24);
    if (r_u32(actor_address + 0x1658))
        value = 160;
    else
        value = (uint32)((sint32)(sint16)age * 4);
    if (r_s16(actor_address + 0x24) == 40)
        w_u32(actor_address + 0x1658, 1);
    color = (value << 8) | (value << 16);
    frame = r_u32(0x800AE0A0);
    return draw_textured_sprite(actor_address + frame * 432 + 0x28, 106, 126, 0x3F37, color, ordering_address);
}

uint32 demosel_initialize_textured_quad(uint32 unused_actor, uint32 texture_hash, uint32 packet_address, uint32 x0, uint32 y0, uint32 x1, uint32 y1, uint32 semi_transparent, uint32 uv_mode)
{
    uint32 texture_address;
    uint32 u;
    uint32 width;
    uint32 v;
    uint32 height;
    uint32 right;
    uint32 bottom;
    uint32 palette;
    uint32 texture_page;

    FUNCTION_MARKER(0x800C80D0, "demosel");
    initialize_quad(unused_actor, packet_address, x0, y0, x1, y1, semi_transparent);
    texture_address = find_texture(texture_hash);
    if (uv_mode > 3)
    {
        return 3;
    }
    u = r_u8(texture_address + 8);
    width = r_u8(texture_address + 0x0A);
    v = r_u8(texture_address + 9);
    height = r_u8(texture_address + 0x0B);
    right = u + width;
    if (uv_mode == 0 || uv_mode == 1)
    {
        ++right;
    }
    w_u8(packet_address + 0x0D, v);
    w_u8(packet_address + 0x15, v);
    bottom = v + height;
    if (uv_mode == 0 || uv_mode == 2)
    {
        ++bottom;
    }
    w_u8(packet_address + 0x0C, u);
    w_u8(packet_address + 0x14, right);
    w_u8(packet_address + 0x1C, u);
    w_u8(packet_address + 0x1D, bottom);
    w_u8(packet_address + 0x24, right);
    w_u8(packet_address + 0x25, bottom);
    texture_page = r_u16(texture_address + 4);
    w_u16(packet_address + 0x16, texture_page);
    palette = r_u16(texture_address + 6);
    w_u16(packet_address + 0x0E, palette);
    return palette;
}

uint32 demosel_create_actor(uint32 unused_argument, uint32 script_context)
{
    uint32 actor_address;
    uint32 flags;
    uint32 result;

    FUNCTION_MARKER(0x800C8944, "demosel");
    (void)unused_argument;
    flags = r_u32(0x800ADB44);
    w_u32(0x800ADB44, flags | 0x004A6000);
    actor_address = actor_new(1, 0xE08);
    if (!actor_address)
        return 0;
    actor_set_named(actor_address, 0x800C7F90, 0x800C7FF4, 0x800C9878);
    result = demosel_initialize_actor(actor_address, script_context);
    if ((sint32)result < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 demosel_act(uint32 actor_address)
{
    uint32 frame;
    uint32 ordering_address;
    uint32 phase;

    FUNCTION_MARKER(0x800C7F90, "demosel");
    demosel_update_menu(actor_address);
    frame = r_u32(0x800AE0A0);
    ordering_address = r_u32(0x800B4358 + (frame << 2));
    demosel_draw_text_records(actor_address, ordering_address);
    demosel_copy_draw_packets(actor_address);
    phase = r_u32(actor_address + 0xDC8) + 1;
    w_u32(actor_address + 0xDC8, phase);
    return phase;
}

typedef struct DEMOSEL_TEXTURE_SETUP
{
    uint32 name_address;
    sint32 x0;
    sint32 y0;
    sint32 x1;
    sint32 y1;
    uint32 semi_transparent;
    uint32 uv_mode;
    uint32 visibility;
} DEMOSEL_TEXTURE_SETUP;

uint32 demosel_initialize_actor(uint32 actor_address, uint32 script_context)
{
    static const DEMOSEL_TEXTURE_SETUP textures[17] = {
        { 0x800C97C8, -160, -112, 0, 112, 0, 0, 768 },
        { 0x800C97D4, 0, -112, 160, 112, 0, 0, 768 },
        { 0x800C97E0, -56, -94, 56, -82, 1, 0, 256 },
        { 0x800C97EC, -28, -58, 28, -52, 1, 0, 0 },
        { 0x800C97F4, -28, -32, 28, -26, 1, 0, 0 },
        { 0x800C97FC, -28, -6, 28, 0, 1, 0, 0 },
        { 0x800C9808, -28, 20, 28, 26, 1, 0, 0 },
        { 0x800C9814, -28, 56, 28, 68, 1, 0, 0 },
        { 0x800C9820, 0, 0, 0, 0, 1, 0, 0 },
        { 0x800C9828, 0, 0, 0, 0, 1, 0, 0 },
        { 0x800C9830, 0, 0, 0, 0, 1, 0, 0 },
        { 0x800C9838, 0, 0, 0, 0, 1, 0, 0 },
        { 0x800C9840, 0, 0, 0, 0, 1, 2, 0 },
        { 0x800C9848, 0, 0, 0, 0, 1, 2, 0 },
        { 0x800C9850, 0, 0, 0, 0, 1, 1, 0 },
        { 0x800C9858, 0, 0, 0, 0, 1, 1, 0 },
        { 0x800C9860, 0, 0, 0, 0, 1, 3, 0 },
    };
    static const uint32 options[3] = { 'e', 'd', 'g' };
    static const uint32 option_offsets[3] = { 0x318, 0x31C, 0xDCC };
    uint32 primitive_address;
    uint32 packet_address;
    uint32 value;
    uint32 parameter;
    uint32 texture_hash;
    uint32 region_address;
    uint32 index;

    FUNCTION_MARKER(0x800C8258, "demosel");
    w_u32(0x800AE130, script_context);
    w_u32(actor_address + 0xDB8, 832);
    w_u32(actor_address + 0xDC0, 832);
    w_u32(actor_address + 0xDBC, 256);
    w_u32(actor_address + 0xDC4, 275);
    primitive_address = graphics_new_primitive(0x812, 8, 0, 0, 0);
    if (primitive_address)
    {
        graphics_queue_primitive(primitive_address);
        value = r_u32(0x800AE130);
        w_u16(primitive_address + 0x28, value);
    }
    w_u32(actor_address + 0x24, primitive_address);
    primitive_address = graphics_new_primitive(0x812, 9, 0, 0, 0);
    if (primitive_address)
    {
        graphics_queue_primitive(primitive_address);
        value = r_u32(0x800AE130);
        w_u16(primitive_address + 0x28, value);
    }
    w_u32(actor_address + 0x28, primitive_address);
    for (index = 0; index < 17; ++index)
    {
        packet_address = actor_address + 0x2C + index * 40;
        texture_hash = string_code(textures[index].name_address);
        demosel_initialize_textured_quad(actor_address, texture_hash, packet_address,
            (uint32)textures[index].x0, (uint32)textures[index].y0,
            (uint32)textures[index].x1, (uint32)textures[index].y1,
            textures[index].semi_transparent, textures[index].uv_mode);
        if (index >= 2 && index < 8)
        {
            w_u8(packet_address + 4, 86);
            w_u8(packet_address + 5, 137);
            w_u8(packet_address + 6, 116);
        }
        w_u32(actor_address + 0x2D4 + index * 4, textures[index].visibility);
    }
    for (index = 0; index < 3; ++index)
    {
        if (gcl_get_option(options[index]))
        {
            parameter = gcl_next_parameter();
            value = gcl_parameter_to_int(parameter);
        }
        else
        {
            value = 0xFFFFFFFF;
        }
        w_u32(actor_address + option_offsets[index], value);
    }
    value = r_u32(actor_address + 0xDCC);
    diagnostic_print(0x800C9868, value);
    if (r_s32(actor_address + 0xDCC) >= 3)
        w_u32(actor_address + 0xDCC, 3);
    region_address = actor_address;
    for (index = 0; index < 10; ++index)
    {
        parameter = gcl_next_parameter();
        value = gcl_parameter_to_string(parameter);
        w_u32(region_address + 0x5C0, value);
        w_u16(region_address + 0x5C4, 0);
        demosel_initialize_font_record(actor_address, index);
        region_address += 224;
    }
    for (index = 0; index < 10; ++index)
        demosel_update_text_record(actor_address, index);
    for (index = 0; index < 10; ++index)
        set_font_array_324_palette(actor_address, index, 0);
    w_u32(actor_address + 0x20, 0x800B2D60);
    w_u32(actor_address + 0x320, 0);
    w_u32(actor_address + 0xDC8, 0);
    return 0;
}


void demosel_update_menu(uint32 actor_address)
{
    uint32 state;
    uint32 pressed;
    uint32 mode;
    uint32 next_state;
    uint32 old_palette;
    uint32 new_palette;
    uint32 height;
    uint32 panel_value;
    uint32 arguments[3];
    uint32 procedure;
    sint32 y;

    FUNCTION_MARKER(0x800C705C, "demosel");
    state = r_u32(actor_address + 0x320);
    pressed = r_u16(r_u32(actor_address + 0x20) + 2);
    switch (state)
    {
    case 0:
      switch(r_u32(actor_address + 0xDCC)) {
      case 1:
        panel_value = 0xfffffff1;
        w_u32(actor_address + 0x2d4, 0x300);
        w_u32(actor_address + 0x2d8, 0x300);
        w_u32(actor_address + 0x2dc, 0x100);
        w_u32(actor_address + 0x2e0, 0x100);
        w_u32(actor_address + 0x2f0, 0x100);
        w_u32(actor_address + 0x320, 1);
        w_u32(actor_address + 0x2e4, 0);
        w_u32(actor_address + 0x2e8, 0);
        w_u32(actor_address + 0x2ec, 0);
        w_u16(actor_address + 0xae, 0xfff1);
        w_u16(actor_address + 0xb6, 0xfff1);
        w_u16(actor_address + 0xbe, 0xfff7);
        w_u16(actor_address + 0xc6, 0xfff7);
        w_u16(actor_address + 0xac, 0xffe4);
        w_u16(actor_address + 0xb4, 0x1c);
        w_u16(actor_address + 0xbc, 0xffe4);
        w_u16(actor_address + 0xc4, 0x1c);
        goto initial_panel;
      case 2:
        w_u32(actor_address + 0x320, 2);
        w_u32(actor_address + 0x2d4, 0x300);
        w_u32(actor_address + 0x2d8, 0x300);
        w_u32(actor_address + 0x2dc, 0x100);
        w_u32(actor_address + 0x2e4, 0x100);
        w_u32(actor_address + 0x2f0, 0x100);
        w_u32(actor_address + 0x2e0, 0);
        w_u32(actor_address + 0x2e8, 0);
        w_u32(actor_address + 0x2ec, 0);
        w_u16(actor_address + 0xd6, 0xfff1);
        w_u16(actor_address + 0xde, 0xfff1);
        w_u16(actor_address + 0xe6, 0xfff7);
        w_u16(actor_address + 0xee, 0xfff7);
        w_u16(actor_address + 0xd4, 0xffe4);
        w_u16(actor_address + 0xdc, 0x1c);
        w_u16(actor_address + 0xe4, 0xffe4);
        w_u16(actor_address + 0xec, 0x1c);
        demosel_set_panel_geometry(actor_address,0xffffffe4,0xfffffff1,0x38,6,0xff,1);
        panel_value = 7;
        goto initial_palette;
      case 3:
        panel_value = 0xffffffd6;
        w_u32(actor_address + 0x2d4, 0x300);
        w_u32(actor_address + 0x2d8, 0x300);
        w_u32(actor_address + 0x2dc, 0x100);
        w_u32(actor_address + 0x2e0, 0x100);
        w_u32(actor_address + 0x2e4, 0x100);
        w_u32(actor_address + 0x2f0, 0x100);
        w_u32(actor_address + 0x320, 1);
        w_u32(actor_address + 0x2e8, 0);
        w_u32(actor_address + 0x2ec, 0);
        w_u16(actor_address + 0xae, 0xffd6);
        w_u16(actor_address + 0xb6, 0xffd6);
        w_u16(actor_address + 0xbe, 0xffdc);
        w_u16(actor_address + 0xc6, 0xffdc);
        w_u16(actor_address + 0xd6, 1);
        w_u16(actor_address + 0xde, 1);
        w_u16(actor_address + 0xe6, 7);
        w_u16(actor_address + 0xee, 7);
        w_u16(actor_address + 0xac, 0xffe4);
        w_u16(actor_address + 0xb4, 0x1c);
        w_u16(actor_address + 0xbc, 0xffe4);
        w_u16(actor_address + 0xc4, 0x1c);
        w_u16(actor_address + 0xd4, 0xffe4);
        w_u16(actor_address + 0xdc, 0x1c);
        w_u16(actor_address + 0xe4, 0xffe4);
        w_u16(actor_address + 0xec, 0x1c);
        goto initial_panel;
      case 4:
        w_u32(actor_address + 0x2d4, 0x300);
        w_u32(actor_address + 0x2d8, 0x300);
        w_u32(actor_address + 0x2dc, 0x100);
        w_u32(actor_address + 0x2e0, 0x100);
        w_u32(actor_address + 0x2e4, 0x100);
        w_u32(actor_address + 0x2e8, 0x100);
        w_u32(actor_address + 0x2f0, 0x100);
        w_u32(actor_address + 0x320, 1);
        w_u32(actor_address + 0x2ec, 0);
        break;
      case 5:
        w_u32(actor_address + 0x2d4, 0x300);
        w_u32(actor_address + 0x2d8, 0x300);
        w_u32(actor_address + 0x2dc, 0x100);
        w_u32(actor_address + 0x2e0, 0x100);
        w_u32(actor_address + 0x2e4, 0x100);
        w_u32(actor_address + 0x2ec, 0x100);
        w_u32(actor_address + 0x2f0, 0x100);
        w_u32(actor_address + 0x320, 1);
        w_u32(actor_address + 0x2e8, 0);
        break;
      case 6:
        w_u32(actor_address + 0x2d4, 0x300);
        w_u32(actor_address + 0x2d8, 0x300);
        w_u32(actor_address + 0x2dc, 0x100);
        w_u32(actor_address + 0x2e0, 0x100);
        w_u32(actor_address + 0x2e4, 0x100);
        w_u32(actor_address + 0x2e8, 0x100);
        w_u32(actor_address + 0x2ec, 0x100);
        w_u32(actor_address + 0x2f0, 0x100);
        w_u32(actor_address + 0x320, 1);
        break;
      default:
        return;
      }
      panel_value = 0xffffffc6;
  initial_panel:
      demosel_set_panel_geometry(actor_address,0xffffffe4,panel_value,0x38,6,0xff,1);
      panel_value = 6;
  initial_palette:
      set_font_array_324_palette(actor_address,panel_value,0x6739);
      return;
    case 1:
        if (pressed & 0x4000)
        {
            mode = r_u32(actor_address + 0xDCC);
            old_palette = 6;
            if (mode == 1)
                goto bottom_option;
            if (mode == 3)
                y = 1;
            else if (mode >= 4 && mode <= 6)
                y = -32;
            else
                return;
            next_state = 2;
            new_palette = 7;
            goto move_option;
        }
        goto selection_input;
    case 2:
        if (pressed & 0x4000)
        {
            mode = r_u32(actor_address + 0xDCC);
            old_palette = 7;
            if (mode == 2 || mode == 3)
                goto bottom_option;
            if (mode == 4 || mode == 6)
            {
                next_state = 3;
                y = -6;
                new_palette = 8;
            }
            else if (mode == 5)
            {
                next_state = 4;
                y = 20;
                new_palette = 9;
            }
            else
                return;
            goto move_option;
        }
        if (pressed & 0x1000)
        {
            mode = r_u32(actor_address + 0xDCC);
            if (mode == 3)
                y = -42;
            else if (mode >= 4 && mode <= 6)
                y = -58;
            else
                return;
            next_state = 1;
            old_palette = 7;
            new_palette = 6;
            goto move_option;
        }
        goto selection_input;
    case 3:
        if (pressed & 0x4000)
        {
            mode = r_u32(actor_address + 0xDCC);
            old_palette = 8;
            if (mode == 4)
                goto bottom_option;
            if (mode != 6)
                return;
            next_state = 4;
            y = 20;
            new_palette = 9;
            goto move_option;
        }
        if (pressed & 0x1000)
        {
            mode = r_u32(actor_address + 0xDCC);
            if (mode != 4 && mode != 6)
                return;
            next_state = 2;
            y = -32;
            old_palette = 8;
            new_palette = 7;
            goto move_option;
        }
        goto selection_input;
    case 4:
        if (pressed & 0x4000)
        {
            mode = r_u32(actor_address + 0xDCC);
            if (mode != 5 && mode != 6)
                return;
            old_palette = 9;
            goto bottom_option;
        }
        if (pressed & 0x1000)
        {
            mode = r_u32(actor_address + 0xDCC);
            if (mode == 5)
            {
                next_state = 2;
                y = -32;
                new_palette = 7;
            }
            else if (mode == 6)
            {
                next_state = 3;
                y = -6;
                new_palette = 8;
            }
            else
                return;
            old_palette = 9;
            goto move_option;
        }
selection_input:
        if (pressed & 0x40)
            goto cancel_selection;
        if (!(pressed & 0x20))
            return;
        w_u32(actor_address + 0x320, state + 6);
        w_u32(actor_address + 0xDC8, 0);
        demosel_clear_words_2f4(actor_address);
        demosel_clear_text_palettes(actor_address);
        function_8003483c(0, 63, 32);
        mode = r_u32(actor_address + 0xDCC);
        w_u32(actor_address + 0xDFC, state == 2 || state == 4);
        w_u32(actor_address + 0xE00, state >= 3 ? 3 : 0);
        w_u32(actor_address + 0xE04, mode);
        return;
    case 5:
        if (!(pressed & 0x1000))
        {
            if (pressed & 0x60)
                goto cancel_selection;
            return;
        }
        mode = r_u32(actor_address + 0xDCC);
        switch (mode)
        {
        case 1:
            next_state = 1;
            y = -15;
            new_palette = 6;
            break;
        case 2:
            next_state = 2;
            y = -15;
            new_palette = 7;
            break;
        case 3:
            next_state = 2;
            y = 1;
            new_palette = 7;
            break;
        case 4:
            next_state = 3;
            y = -6;
            new_palette = 8;
            break;
        case 5:
        case 6:
            next_state = 4;
            y = 20;
            new_palette = 9;
            break;
        default:
            return;
        }
        w_u32(actor_address + 0x320, next_state);
        demosel_set_panel_geometry(actor_address, -28, (uint32)y, 56, 6, 255, 1);
        goto highlight_option;
    case 6:
        if (r_s32(actor_address + 0xDC8) < 16)
            return;
        procedure = r_u32(actor_address + 0x318);
        gcl_exec_procedure(procedure, 0, NULL);
        request_actor_destruction(actor_address);
        return;
    case 7:
    case 8:
    case 9:
    case 10:
        if (r_s32(actor_address + 0xDC8) < 16)
            return;
        demosel_clear_words_2d4(actor_address);
        if (r_u32(0x800AF370))
        {
            state = r_u32(actor_address + 0x320);
            w_u32(actor_address + 0xDD0, 1);
            w_u32(actor_address + 0xDD4, 0);
            w_u32(actor_address + 0xDE0, 0);
            w_u32(actor_address + 0xDE4, 0);
            w_u32(actor_address + 0xDE8, 0);
            w_u32(actor_address + 0xDD8, 0);
            w_u32(actor_address + 0xDDC, 0);
            w_u32(actor_address + 0x320, 11);
            w_u32(actor_address + 0xDF0, state);
            return;
        }
        arguments[0] = r_u32(actor_address + 0xDFC);
        arguments[1] = r_u32(actor_address + 0xE00);
        arguments[2] = r_u32(actor_address + 0xE04);
        diagnostic_print(0x800C9724, arguments[0], arguments[1], arguments[2]);
        procedure = r_u32(actor_address + 0x31C);
        arguments[0] = r_u32(actor_address + 0xDFC);
        arguments[1] = r_u32(actor_address + 0xE00);
        arguments[2] = r_u32(actor_address + 0xE04);
        gcl_exec_procedure(procedure, 3, arguments);
        request_actor_destruction(actor_address);
        return;
    case 11:
        if (r_u32(actor_address + 0xDD0))
        {
            demosel_clear_words_2d4(actor_address);
            w_u32(actor_address + 0xDD0, 0);
            w_u32(actor_address + 0xDF8, 0);
            panel_value = demosel_create_logo_actor(actor_address + 0xDF8);
            w_u32(actor_address + 0xDF4, panel_value);
        }
        demosel_update_disc_exit(actor_address);
        return;
    default:
        return;
    }

bottom_option:
    next_state = 5;
    y = 56;
    height = 12;
    w_u32(actor_address + 0x320, next_state);
    demosel_set_panel_geometry(actor_address, -28, (uint32)y, 56, height, 255, 1);
    set_font_array_324_palette(actor_address, old_palette, 0);
    goto navigation_sound;

move_option:
    w_u32(actor_address + 0x320, next_state);
    demosel_set_panel_geometry(actor_address, -28, (uint32)y, 56, 6, 255, 1);
    set_font_array_324_palette(actor_address, old_palette, 0);
highlight_option:
    set_font_array_324_palette(actor_address, new_palette, 0x6739);
navigation_sound:
    function_8003483c(0, 63, 31);
    return;

cancel_selection:
    w_u32(actor_address + 0x320, 6);
    w_u32(actor_address + 0xDC8, 0);
    demosel_clear_words_2f4(actor_address);
    demosel_clear_text_palettes(actor_address);
    function_8003483c(0, 63, 33);
}

/* Native ready-medium progress retains confirmation and completion signals */
sint32 demosel_update_disc_check(uint32 actor_address)
{
    uint32 state;
    uint32 pressed;
    uint32 counter;

    state = r_u32(actor_address + 0xDD4);
    pressed = r_u16(r_u32(actor_address + 0x20) + 2);
    switch (state)
    {
    case 0:
    case 1:
    case 2:
    case 3:
        w_u32(actor_address + 0xDD4, 4);
        w_u32(actor_address + 0xDEC, 0);
        return 0;
    case 4:
        if (!r_u32(actor_address + 0xDDC) || !(pressed & 0x800))
            return 0;
        w_u32(actor_address + 0xDD4, 5);
        diagnostic_print(0x800C95A4);
        function_8003483c(0, 63, 32);
        w_u32(actor_address + 0xDEC, 0);
        return 0;
    case 5:
    case 6:
    case 7:
    case 8:
        if (load_native_disc_resources(1) != 0)
        {
            diagnostic_print(0x800C96C0);
            w_u32(actor_address + 0xDD4, 10);
            w_u32(actor_address + 0xDE8, 0);
            return -1;
        }
        diagnostic_print(0x800C96AC);
        w_u32(actor_address + 0xDD4, 9);
        w_u32(0x800AF370, 0);
        return 0;
    case 9:
        w_u32(actor_address + 0xDD8, 1);
        w_u32(actor_address + 0xDF8, 1);
        diagnostic_print(0x800C96D8);
        return 1;
    case 10:
        counter = r_u32(actor_address + 0xDE8);
        w_u32(actor_address + 0xDE8, counter + 1);
        diagnostic_print(0x800C96E4);
        if (r_s32(actor_address + 0xDE8) >= 30)
            w_u32(actor_address + 0xDD4, 0);
        return 0;
    default:
        return 0;
    }
}
