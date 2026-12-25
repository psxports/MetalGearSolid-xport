#include "preope.h"

uint32 preope_initialize_font_record(uint32 actor_address, uint32 index)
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

    FUNCTION_MARKER(0x800C5A38, "preope");
    font_address = actor_address + index * 44 + 0x2C8;
    region_address = actor_address + index * 224;
    x = r_u32(actor_address + 0xCB14);
    y = r_u32(actor_address + 0xCB18);
    rectangle_words[0] = (uint16)x | ((uint32)(uint16)y << 16);
    rectangle_words[1] = 0x00140040;
    value = r_u32(actor_address + 0xCB14);
    w_u16(region_address + 0x46C, value);
    value = r_u32(actor_address + 0xCB18);
    w_u16(region_address + 0x46E, value);
    palette_x = r_u32(actor_address + 0xCB1C);
    value = r_u32(actor_address + 0xCB18);
    palette_y = r_u32(actor_address + 0xCB20);
    w_u32(actor_address + 0xCB18, value + 20);
    rectangle_reference = retain_font_rectangle(rectangle_words);
    font_initialize(xport_guest_ref(font_address), rectangle_reference, palette_x, palette_y);
    value = r_u32(actor_address + 0xCB1C);
    w_u16(region_address + 0x470, value);
    value = r_u32(actor_address + 0xCB20);
    w_u16(region_address + 0x472, value);
    value = r_u32(actor_address + 0xCB20);
    w_u32(actor_address + 0xCB20, value + 20);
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


uint32 preope_first_child_initialize_font_record(uint32 actor_address, uint32 index)
{
    uint32 font_address;
    uint32 rectangle_words[2];
    uint32 rectangle_reference;
    uint32 x;
    uint32 y;
    uint32 value;
    uint32 palette_x;
    uint32 palette_y;
    uint32 bytes;
    uint32 buffer_address;
    uint32 color;

    FUNCTION_MARKER(0x800C7720, "preope");
    font_address = actor_address + 0x2D0 + index * 44;
    x = r_u32(actor_address + 0xBBA4);
    y = r_u32(actor_address + 0xBBA8);
    rectangle_words[0] = (uint16)x | ((uint32)(uint16)y << 16);
    rectangle_words[1] = 0x00140080;
    palette_x = r_u32(actor_address + 0xBBAC);
    value = r_u32(actor_address + 0xBBA8);
    palette_y = r_u32(actor_address + 0xBBB0);
    w_u32(actor_address + 0xBBA8, value + 20);
    rectangle_reference = retain_font_rectangle(rectangle_words);
    font_initialize(xport_guest_ref(font_address), rectangle_reference, palette_x, palette_y);
    value = r_u32(actor_address + 0xBBB0);
    w_u32(actor_address + 0xBBB0, value + 20);
    font_configure(xport_guest_ref(font_address), -1, -1, 0, 6, 2, 0);
    bytes = font_buffer_size(xport_guest_ref(font_address));
    buffer_address = allocate_heap_block(2, bytes);
    font_bind_buffer(xport_guest_ref(font_address), buffer_address);
    color = r_u32(0x800C59BC + index * 8);
    font_set_palette(xport_guest_ref(font_address), 0, color, 0);
    return font_upload_palette(xport_guest_ref(font_address));
}

uint32 preope_second_child_initialize_font_record(uint32 actor_address, uint32 index)
{
    uint32 font_address;
    uint32 rectangle_words[2];
    uint32 rectangle_reference;
    uint32 x;
    uint32 y;
    uint32 value;
    uint32 palette_x;
    uint32 palette_y;
    uint32 bytes;
    uint32 buffer_address;
    uint32 color;

    FUNCTION_MARKER(0x800C997C, "preope");
    font_address = actor_address + 0x2D0 + index * 44;
    x = r_u32(actor_address + 0x1104C);
    y = r_u32(actor_address + 0x11050);
    rectangle_words[0] = (uint16)x | ((uint32)(uint16)y << 16);
    rectangle_words[1] = 0x00140080;
    palette_x = r_u32(actor_address + 0x11054);
    value = r_u32(actor_address + 0x11050);
    palette_y = r_u32(actor_address + 0x11058);
    w_u32(actor_address + 0x11050, value + 20);
    rectangle_reference = retain_font_rectangle(rectangle_words);
    font_initialize(xport_guest_ref(font_address), rectangle_reference, palette_x, palette_y);
    value = r_u32(actor_address + 0x11058);
    w_u32(actor_address + 0x11058, value + 20);
    font_configure(xport_guest_ref(font_address), -1, -1, 0, 6, 2, 0);
    bytes = font_buffer_size(xport_guest_ref(font_address));
    buffer_address = allocate_heap_block(2, bytes);
    font_bind_buffer(xport_guest_ref(font_address), buffer_address);
    color = r_u32(0x800C59FC + index * 8);
    font_set_palette(xport_guest_ref(font_address), 0, color, 0);
    return font_upload_palette(xport_guest_ref(font_address));
}

sint32 preope_initialize_first_child(uint32 actor_address, uint32 script_context, uint32 completion_address, uint32 data_address)
{
    typedef struct CHILD_TEXTURE_SETUP
    {
        uint32 name_address;
        sint32 x0;
        sint32 y0;
        sint32 x1;
        sint32 y1;
        uint32 semi_transparent;
        uint32 uv_mode;
    } CHILD_TEXTURE_SETUP;
    static const CHILD_TEXTURE_SETUP textures[15] =
    {
        { 0x800CBC94, -160, -112, 0, -82, 0, 0 },
        { 0x800CBCA0, 0, -112, 160, -82, 0, 0 },
        { 0x800CBCAC, -160, 82, 0, 112, 0, 0 },
        { 0x800CBCB8, 0, 82, 160, 112, 0, 0 },
        { 0x800CBCC4, -160, -82, 0, 82, 0, 0 },
        { 0x800CBCD0, 0, -82, 160, 82, 0, 0 },
        { 0x800CBCDC, 0, 0, 0, 0, 1, 0 },
        { 0x800CBCE4, 0, 0, 0, 0, 1, 0 },
        { 0x800CBCEC, 0, 0, 0, 0, 1, 0 },
        { 0x800CBCF4, 0, 0, 0, 0, 1, 0 },
        { 0x800CBCFC, 0, 0, 0, 0, 1, 2 },
        { 0x800CBD04, 0, 0, 0, 0, 1, 2 },
        { 0x800CBD0C, 0, 0, 0, 0, 1, 1 },
        { 0x800CBD14, 0, 0, 0, 0, 1, 1 },
        { 0x800CBD1C, 0, 0, 0, 0, 1, 3 }
    };
    uint32 primitive_address;
    uint32 packet_address;
    uint32 texture_hash;
    uint32 value;
    uint32 page;
    uint32 index;
    uint32 record_index;
    uint32 record_address;
    uint32 source_address;

    FUNCTION_MARKER(0x800C9264, "preope");
    w_u32(0x800AE130, script_context);
    primitive_address = graphics_new_primitive(0x812, 6, 0, 0, 0);
    if (primitive_address)
    {
        graphics_queue_primitive(primitive_address);
        value = r_u32(0x800AE130);
        w_u16(primitive_address + 0x28, value);
    }
    w_u32(actor_address + 0x20, primitive_address);
    primitive_address = graphics_new_primitive(0x812, 9, 0, 0, 0);
    if (primitive_address)
    {
        graphics_queue_primitive(primitive_address);
        value = r_u32(0x800AE130);
        w_u16(primitive_address + 0x28, value);
    }
    w_u32(actor_address + 0x24, primitive_address);
    for (index = 0; index < 15; ++index)
    {
        packet_address = actor_address + 0x68 + index * 40;
        texture_hash = string_code(textures[index].name_address);
        preope_first_child_initialize_textured_quad(actor_address, texture_hash, packet_address,
            (uint32)textures[index].x0, (uint32)textures[index].y0,
            (uint32)textures[index].x1, (uint32)textures[index].y1,
            textures[index].semi_transparent, textures[index].uv_mode);
        if (index < 6)
        {
            w_u8(packet_address + 4, 86);
            w_u8(packet_address + 5, 137);
            w_u8(packet_address + 6, 116);
        }
        w_u32(actor_address + 0x28 + index * 4, index < 6 ? 768 : 0);
    }
    w_u32(actor_address + 0x2C4, completion_address);
    w_u32(actor_address + 0x2C0, 0x800B2D60);
    w_u32(actor_address + 0x2C8, 0);
    w_u32(actor_address + 0x2CC, 1);
    w_u32(actor_address + 0x64, 0);
    record_index = 0;
    for (page = 0; page < 13; ++page)
    {
        source_address = data_address + page * 1568;
        record_address = actor_address + record_index * 516;
        w_u32(actor_address + 0xBBA8, 256);
        w_u32(actor_address + 0xBBA4, 704);
        w_u32(actor_address + 0xBBAC, 704);
        w_u32(actor_address + 0xBBB0, 275);
        for (index = 0; index < 7; ++index)
        {
            value = r_u32(source_address + 200);
            w_u16(record_address + 0x61C, 0);
            w_u32(record_address + 0x618, value);
            preope_first_child_place_font_record(actor_address, record_index);
            ++record_index;
            record_address += 516;
            source_address += 224;
        }
    }
    w_u32(actor_address + 0xBBA4, 704);
    w_u32(actor_address + 0xBBAC, 704);
    w_u32(actor_address + 0xBBA8, 256);
    w_u32(actor_address + 0xBBB0, 275);
    for (index = 0; index < 7; ++index)
        preope_first_child_initialize_font_record(actor_address, index);
    for (index = 0; index < 7; ++index)
        preope_first_child_update_text_record(actor_address, index);
    for (index = 0; index < 7; ++index)
        set_font_array_2d0_palette(actor_address, index, 0x6739);
    w_u32(actor_address + 0xBBB4, 0);
    w_u32(actor_address + 0xBBB8, 0);
    return 0;
}

uint32 preope_first_child_update_menu(uint32 actor_address)
{
    uint32 state;
    uint32 input_address;
    uint32 buttons;
    uint32 page;
    uint32 phase;
    uint32 displacement;
    uint32 completion_address;
    uint32 index;
    uint32 result;

    FUNCTION_MARKER(0x800C8680, "preope");
    state = r_u32(actor_address + 0x2C8);
    input_address = r_u32(actor_address + 0x2C0);
    buttons = r_u16(input_address + 2);
    switch (state)
    {
    case 0:
        if (r_u32(actor_address + 0x64) != 16)
            return 16;
        w_u32(actor_address + 0x64, 0);
        w_u32(actor_address + 0x2C8, 1);
        return preope_first_child_set_panel_geometry(actor_address, 30, 86, 16, 14, 255, 1);
    case 1:
        if (buttons & 0x8000)
        {
            w_u32(actor_address + 0x2C8, 2);
            preope_first_child_set_panel_geometry(actor_address, (uint32)-46, 86, 16, 14, 255, 1);
            return function_8003483c(0, 63, 31);
        }
        if (buttons & 0x2000)
        {
            w_u32(actor_address + 0x2C8, 3);
            preope_first_child_set_panel_geometry(actor_address, 90, 87, 54, 12, 255, 1);
            return function_8003483c(0, 63, 31);
        }
        if (buttons & 0x28)
        {
            if (r_u32(actor_address + 0x2CC) == 13)
                return 13;
            w_u32(actor_address + 0x2C8, 4);
            goto play_page_sound;
        }
        if (buttons & 4)
        {
            page = r_u32(actor_address + 0x2CC);
            if (page == 1)
                return page;
            w_u32(actor_address + 0x2C8, 5);
            preope_first_child_set_panel_geometry(actor_address, (uint32)-46, 86, 16, 14, 255, 1);
            goto play_page_sound;
        }
        goto cancel_or_toggle;
    case 2:
        if (buttons & 0x2000)
            goto select_next;
        if (buttons & 0x24)
        {
            if (r_u32(actor_address + 0x2CC) == 1)
                return 1;
            w_u32(actor_address + 0x2C8, 5);
            goto play_page_sound;
        }
        if (buttons & 8)
            goto next_page;
        goto cancel_or_toggle;
    case 3:
        if (buttons & 0x8000)
            goto select_next;
        if (buttons & 0x20)
            goto finish;
        if (buttons & 4)
        {
            page = r_u32(actor_address + 0x2CC);
            if (page == 1)
                return page;
            w_u32(actor_address + 0x2C8, 5);
            function_8003483c(0, 63, 176);
            result = preope_first_child_set_panel_geometry(actor_address, (uint32)-46, 86, 16, 14, 255, 1);
            w_u32(actor_address + 0x64, 0);
            return result;
        }
        if (buttons & 8)
            goto next_page;
        goto cancel_or_toggle;
    case 4:
    case 5:
        phase = r_u32(actor_address + 0x64);
        if ((sint32)phase < 9)
        {
            displacement = phase * 40;
            if (state == 4)
                displacement = 0 - displacement;
        }
        else if (phase == 9 || phase == 11)
        {
            for (index = 0; index < 7; ++index)
                set_font_array_2d0_palette(actor_address, index, phase == 9 ? 0 : 0x6739);
            return 0;
        }
        else if (phase == 10)
        {
            page = r_u32(actor_address + 0x2CC);
            w_u32(actor_address + 0x2CC, state == 4 ? page + 1 : page - 1);
            for (index = 0; index < 7; ++index)
                preope_first_child_update_text_record(actor_address, index);
            w_u32(actor_address + 0xBBB8, 0);
            return 0;
        }
        else if ((sint32)phase < 20)
        {
            displacement = (19 - phase) * 40;
            if (state == 5)
                displacement = 0 - displacement;
        }
        else
        {
            result = state == 4 ? 1 : 2;
            w_u32(actor_address + 0xBBB4, 0);
            w_u32(actor_address + 0x2C8, result);
            return result;
        }
        w_u32(actor_address + 0xBBB4, displacement);
        return displacement;
    default:
        return state << 2;
    }

cancel_or_toggle:
    if (buttons & 0x40)
        goto finish;
    if (!(buttons & 0x100))
        return 0;
    if (!r_u32(actor_address + 0xBBB8))
        w_u32(actor_address + 0xBBB8, 1);
    else
        w_u32(actor_address + 0xBBB8, 0);
    return 1;

finish:
    completion_address = r_u32(actor_address + 0x2C4);
    w_u32(completion_address, 1);
    w_u32(actor_address + 0x64, 0);
    clear_nine_panel_flags(actor_address);
    return function_8003483c(0, 63, 33);

select_next:
    w_u32(actor_address + 0x2C8, 1);
    preope_first_child_set_panel_geometry(actor_address, 30, 86, 16, 14, 255, 1);
    return function_8003483c(0, 63, 31);

play_page_sound:
    result = function_8003483c(0, 63, 176);
    w_u32(actor_address + 0x64, 0);
    return result;

next_page:
    if (r_u32(actor_address + 0x2CC) == 13)
        return 13;
    w_u32(actor_address + 0x2C8, 4);
    function_8003483c(0, 63, 176);
    w_u32(actor_address + 0x64, 0);
    return preope_first_child_set_panel_geometry(actor_address, 30, 86, 16, 14, 255, 1);
}

static void preope_initialize_text_sprite(uint32 packet_address)
{
    uint32 command;

    w_u8(packet_address + 7, 0x64);
    command = r_u8(packet_address + 7);
    w_u8(packet_address + 3, 4);
    w_u8(packet_address + 4, 128);
    w_u8(packet_address + 5, 128);
    w_u8(packet_address + 6, 128);
    w_u8(packet_address + 7, command | 2);
}

static uint32 preope_link_text_draw_mode(uint32 packet_address, uint32 command, uint32 ordering_address)
{
    uint32 tag;
    uint32 head;
    uint32 result;

    w_u32(packet_address + 4, command);
    w_u8(packet_address + 3, 1);
    tag = r_u32(packet_address);
    head = r_u32(ordering_address);
    w_u32(packet_address, (tag & 0xFF000000) | (head & 0x00FFFFFF));
    head = r_u32(ordering_address);
    result = (head & 0xFF000000) | (packet_address & 0x00FFFFFF);
    w_u32(ordering_address, result);
    return result;
}

uint32 preope_first_child_draw_text_records(uint32 actor_address, uint32 ordering_address)
{
    static const uint32 coordinate_offset[2] = { 0x620, 0x624 };
    static const uint32 size_offset[2] = { 0x628, 0x634 };
    static const uint32 texture_v_offset[2] = { 0x62E, 0x63A };
    static const uint32 draw_mode[2] = { 0xE100043B, 0xE100043C };
    static const uint32 shadow_draw_mode[2] = { 0xE100045B, 0xE100045C };
    uint32 page_offset;
    uint32 region_address;
    uint32 packet_offset;
    uint32 packet_address;
    uint32 sprite_address;
    uint32 shadow_address;
    uint32 layer;
    uint32 pass;
    uint32 offset;
    uint32 frame;
    uint32 value;
    uint32 palette_x;
    uint32 palette_y;
    uint32 displacement;
    uint32 coordinate;
    uint32 tag;
    uint32 head;
    uint32 first;
    uint32 second;
    uint32 third;
    uint32 fourth;
    uint32 result;
    sint32 delta;

    FUNCTION_MARKER(0x800C7A58, "preope");
    page_offset = (r_u32(actor_address + 0x2CC) - 1) * 3612;
    for (layer = 0; layer < 2; ++layer)
    {
        region_address = actor_address + page_offset;
        packet_offset = page_offset + 0x438;
        for (pass = 0; pass < 7; ++pass)
        {
            if (r_s16(region_address + 0x61C) != 1)
                continue;
            frame = r_u32(0x800AE0A0);
            packet_address = actor_address + packet_offset + frame * 20 + layer * 200;
            preope_initialize_text_sprite(packet_address);
            value = r_u32(region_address + coordinate_offset[layer]);
            w_u32(packet_address + 8, value);
            value = r_u32(region_address + size_offset[layer]);
            w_u8(packet_address + 0x0C, 0);
            w_u32(packet_address + 0x10, value);
            value = r_u16(region_address + texture_v_offset[layer]);
            w_u8(packet_address + 0x0D, value);
            palette_y = r_u16(region_address + 0x632);
            palette_x = r_u16(region_address + 0x630);
            w_u16(packet_address + 0x0E, (palette_y << 6) | ((palette_x >> 4) & 0x3F));
            displacement = r_u32(actor_address + 0xBBB4);
            coordinate = r_u16(packet_address + 8);
            tag = r_u32(packet_address);
            w_u16(packet_address + 8, coordinate + displacement);
            head = r_u32(ordering_address);
            w_u32(packet_address, (tag & 0xFF000000) | (head & 0x00FFFFFF));
            head = r_u32(ordering_address);
            w_u32(ordering_address, (head & 0xFF000000) | (packet_address & 0x00FFFFFF));
            region_address += 516;
            packet_offset += 516;
        }
        preope_link_text_draw_mode(actor_address + 0x418 + layer * 8, draw_mode[layer], ordering_address);
    }
    result = 0;
    for (layer = 0; layer < 2; ++layer)
    {
        region_address = actor_address + page_offset;
        packet_offset = page_offset + 0x438;
        for (pass = 0; pass < 7; ++pass)
        {
            if (r_s16(region_address + 0x61C) != 1)
                continue;
            frame = r_u32(0x800AE0A0);
            sprite_address = actor_address + packet_offset + frame * 20 + layer * 200;
            shadow_address = actor_address + packet_offset + frame * 80 + 40 + layer * 200;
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
                preope_initialize_text_sprite(shadow_address);
                delta = r_s8(0x800C59F0 + offset);
                coordinate = r_u16(shadow_address + 8);
                w_u16(shadow_address + 8, coordinate + (uint32)delta);
                delta = r_s8(0x800C59F1 + offset);
                coordinate = r_u16(shadow_address + 10);
                w_u16(shadow_address + 10, coordinate + (uint32)delta);
                tag = r_u32(shadow_address);
                head = r_u32(ordering_address);
                w_u32(shadow_address, (tag & 0xFF000000) | (head & 0x00FFFFFF));
                head = r_u32(ordering_address);
                w_u32(ordering_address, (head & 0xFF000000) | (shadow_address & 0x00FFFFFF));
                shadow_address += 20;
            }
            region_address += 516;
            packet_offset += 516;
        }
        result = preope_link_text_draw_mode(actor_address + 0x428 + layer * 8, shadow_draw_mode[layer], ordering_address);
    }
    return result;
}

sint32 preope_initialize_actor(uint32 actor_address, uint32 script_context)
{
    typedef struct PREOPE_TEXTURE_SETUP
    {
        uint32 name_address;
        sint32 x0;
        sint32 y0;
        sint32 x1;
        sint32 y1;
        uint32 semi_transparent;
        uint32 uv_mode;
        uint32 visibility;
    } PREOPE_TEXTURE_SETUP;
    static const PREOPE_TEXTURE_SETUP textures[15] =
    {
        { 0x800CBBDC, -160, -112, 0, 112, 0, 0, 768 },
        { 0x800CBBE8, 0, -112, 160, 112, 0, 0, 768 },
        { 0x800CBBF4, -82, -94, 82, -82, 1, 0, 256 },
        { 0x800CBBFC, -42, -42, 42, -36, 1, 0, 256 },
        { 0x800CBC04, -90, 6, 90, 12, 1, 0, 256 },
        { 0x800CBC10, -28, 46, 28, 58, 1, 0, 256 },
        { 0x800CBC1C, 0, 0, 0, 0, 1, 0, 0 },
        { 0x800CBC24, 0, 0, 0, 0, 1, 0, 0 },
        { 0x800CBC2C, 0, 0, 0, 0, 1, 0, 0 },
        { 0x800CBC34, 0, 0, 0, 0, 1, 0, 0 },
        { 0x800CBC3C, 0, 0, 0, 0, 1, 2, 0 },
        { 0x800CBC44, 0, 0, 0, 0, 1, 2, 0 },
        { 0x800CBC4C, 0, 0, 0, 0, 1, 1, 0 },
        { 0x800CBC54, 0, 0, 0, 0, 1, 1, 0 },
        { 0x800CBC5C, 0, 0, 0, 0, 1, 3, 0 }
    };
    uint32 primitive_address;
    uint32 packet_address;
    uint32 texture_hash;
    uint32 value;
    uint32 parameter;
    uint32 region_address;
    uint32 index;

    FUNCTION_MARKER(0x800C6FE4, "preope");
    w_u32(0x800AE130, script_context);
    w_u32(actor_address + 0xCB40, script_context);
    w_u32(actor_address + 0xCB14, 832);
    w_u32(actor_address + 0xCB1C, 832);
    w_u32(actor_address + 0xCB18, 256);
    w_u32(actor_address + 0xCB20, 275);
    primitive_address = graphics_new_primitive(0x812, 6, 0, 0, 0);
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
    for (index = 0; index < 15; ++index)
    {
        packet_address = actor_address + 0x2C + index * 40;
        texture_hash = string_code(textures[index].name_address);
        preope_initialize_textured_quad(actor_address, texture_hash, packet_address,
            (uint32)textures[index].x0, (uint32)textures[index].y0,
            (uint32)textures[index].x1, (uint32)textures[index].y1,
            textures[index].semi_transparent, textures[index].uv_mode);
        if (index >= 2 && index < 6)
        {
            w_u8(packet_address + 4, 86);
            w_u8(packet_address + 5, 137);
            w_u8(packet_address + 6, 116);
        }
        w_u32(actor_address + 0x284 + index * 4, textures[index].visibility);
    }
    value = 0xFFFFFFFF;
    if (gcl_get_option('e'))
    {
        parameter = gcl_next_parameter();
        value = gcl_parameter_to_int(parameter);
    }
    w_u32(actor_address + 0x2C0, value);
    region_address = actor_address;
    for (index = 0; index < 4; ++index)
    {
        parameter = gcl_next_parameter();
        value = gcl_parameter_to_string(parameter);
        w_u32(region_address + 0x45C, value);
        w_u16(region_address + 0x460, 0);
        preope_initialize_font_record(actor_address, index);
        region_address += 224;
    }
    region_address = actor_address;
    for (index = 0; index < 91; ++index)
    {
        parameter = gcl_next_parameter();
        value = gcl_parameter_to_string(parameter);
        w_u32(region_address + 0x7DC, value);
        region_address += 224;
    }
    region_address = actor_address;
    for (index = 0; index < 133; ++index)
    {
        parameter = gcl_next_parameter();
        value = gcl_parameter_to_string(parameter);
        w_u32(region_address + 0x577C, value);
        region_address += 224;
    }
    for (index = 0; index < 4; ++index)
        preope_update_text_record(actor_address, index);
    w_u32(actor_address + 0x20, 0x800B2D60);
    w_u32(actor_address + 0x2C4, 0);
    preope_set_panel_geometry(actor_address, (uint32)-42, (uint32)-42, 84, 6, 255, 0);
    w_u32(actor_address + 0xCB24, 0);
    return 0;
}

uint32 preope_create_first_child(uint32 script_context, uint32 completion_address, uint32 data_address)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800C98D8, "preope");
    actor_address = actor_new(5, 0xBBBC);
    if (!actor_address)
        return 0;
    actor_set_named(actor_address, 0x800C8F3C, 0x800C8FCC, 0x800CBD24);
    if (preope_initialize_first_child(actor_address, script_context, completion_address, data_address) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 preope_create_second_child(uint32 script_context, uint32 completion_address, uint32 data_address)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800CBB34, "preope");
    actor_address = actor_new(5, 0x11064);
    if (!actor_address)
        return 0;
    actor_set_named(actor_address, 0x800CB198, 0x800CB228, 0x800CBDE4);
    if (preope_initialize_second_child(actor_address, script_context, completion_address, data_address) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 preope_update_menu(uint32 actor_address)
{
    uint32 input_address;
    uint32 buttons;
    sint32 state;
    uint32 procedure;

    FUNCTION_MARKER(0x800C681C, "preope");
    input_address = r_u32(actor_address + 0x20);
    state = r_s32(actor_address + 0x2C4);
    buttons = r_u16(input_address + 2);
    if (state == 0)
    {
        if (buttons & 0x4000)
            goto select_second;
        if (buttons & 0x20)
        {
            w_u32(actor_address + 0x2C4, 4);
            w_u32(actor_address + 0xCB28, 0);
            goto open_child;
        }
    }
    else if (state == 1)
    {
        if (buttons & 0x4000)
        {
            w_u32(actor_address + 0x2C4, 2);
            preope_set_panel_geometry(actor_address, (uint32)-28, 46, 56, 12, 255, 1);
            return function_8003483c(0, 63, 31);
        }
        if (buttons & 0x1000)
        {
            w_u32(actor_address + 0x2C4, 0);
            preope_set_panel_geometry(actor_address, (uint32)-42, (uint32)-42, 84, 6, 255, 0);
            return function_8003483c(0, 63, 31);
        }
        if (buttons & 0x20)
        {
            w_u32(actor_address + 0x2C4, 5);
            w_u32(actor_address + 0xCB2C, 0);
            goto open_child;
        }
    }
    else if (state == 2)
    {
        if (buttons & 0x1000)
            goto select_second;
        if (buttons & 0x20)
            goto exit_menu;
    }
    else if (state == 3)
    {
        if (r_s32(actor_address + 0xCB24) < 17)
            return 1;
        procedure = r_u32(actor_address + 0x2C0);
        gcl_exec_procedure(procedure, 0, NULL);
        return request_actor_destruction(actor_address);
    }
    else
    {
        return state < 2 ? buttons & 0x4000 : 3;
    }
    if (!(buttons & 0x40))
        return 0;

exit_menu:
    w_u32(actor_address + 0x2C4, 3);
    function_8003483c(0, 63, 33);
    w_u32(actor_address + 0xCB24, 0);
    return (uint32)preope_clear_nine_slots(actor_address);

open_child:
    w_u32(actor_address + 0xCB24, 0);
    preope_clear_nine_slots(actor_address);
    return function_8003483c(0, 63, 32);

select_second:
    w_u32(actor_address + 0x2C4, 1);
    preope_set_panel_geometry(actor_address, (uint32)-90, 6, 180, 6, 255, 0);
    return function_8003483c(0, 63, 31);
}

uint32 preope_update_child_actors(uint32 actor_address)
{
    uint32 state;
    uint32 child_state;
    uint32 state_offset;
    uint32 completion_offset;
    uint32 child_offset;
    uint32 phase;
    uint32 script_context;
    uint32 child_address;
    uint32 result;

    FUNCTION_MARKER(0x800C6A28, "preope");
    state = r_u32(actor_address + 0x2C4);
    if (state != 4 && state != 5)
        return 5;
    state_offset = state == 4 ? 0xCB28 : 0xCB2C;
    completion_offset = state == 4 ? 0xCB38 : 0xCB3C;
    child_offset = state == 4 ? 0xCB30 : 0xCB34;
    child_state = r_u32(actor_address + state_offset);
    if (child_state == 1)
    {
        if (r_u32(actor_address + completion_offset) != 1)
            return 2;
        w_u32(actor_address + state_offset, 2);
        w_u32(actor_address + 0xCB24, 0);
        return 2;
    }
    if (child_state == 0)
    {
        if (r_u32(actor_address + 0xCB24) != 16)
            return 16;
        preope_clear_six_slots(actor_address);
        script_context = r_u32(actor_address + 0xCB40);
        w_u32(actor_address + completion_offset, 0);
        if (state == 4)
            result = preope_create_first_child(script_context, actor_address + completion_offset, actor_address + 0x714);
        else
            result = preope_create_second_child(script_context, actor_address + completion_offset, actor_address + 0x56B4);
        w_u32(actor_address + child_offset, result);
        w_u32(actor_address + state_offset, 1);
        return result;
    }
    if (child_state != 2)
        return 16;
    phase = r_u32(actor_address + 0xCB24);
    if (phase == 16)
    {
        child_address = r_u32(actor_address + child_offset);
        w_u32(actor_address + 0x284, 768);
        w_u32(actor_address + 0x288, 768);
        w_u32(actor_address + 0x28C, 256);
        w_u32(actor_address + 0x290, 256);
        w_u32(actor_address + 0x294, 256);
        w_u32(actor_address + 0x298, 256);
        return request_actor_destruction(child_address);
    }
    if (phase != 32)
        return 32;
    if (state == 4)
    {
        w_u32(actor_address + 0x2C4, 0);
        result = preope_set_panel_geometry(actor_address, (uint32)-42, (uint32)-42, 84, 6, 255, 0);
    }
    else
    {
        w_u32(actor_address + 0x2C4, 1);
        result = preope_set_panel_geometry(actor_address, (uint32)-90, 6, 180, 6, 255, 0);
    }
    w_u32(actor_address + 0xCB24, 0);
    return result;
}

static void preope_copy_draw_packet(uint32 destination, uint32 source)
{
    uint32 offset;
    uint32 first;
    uint32 second;
    uint32 third;
    uint32 fourth;

    for (offset = 0; offset < 32; offset += 16)
    {
        first = r_u32(source + offset);
        second = r_u32(source + offset + 4);
        third = r_u32(source + offset + 8);
        fourth = r_u32(source + offset + 12);
        w_u32(destination + offset, first);
        w_u32(destination + offset + 4, second);
        w_u32(destination + offset + 8, third);
        w_u32(destination + offset + 12, fourth);
    }
    first = r_u32(source + 32);
    second = r_u32(source + 36);
    w_u32(destination + 32, first);
    w_u32(destination + 36, second);
}

uint32 preope_copy_draw_packets(uint32 actor_address)
{
    uint32 frame;
    uint32 primitive_address;
    uint32 destination;
    uint32 source;
    uint32 index;
    uint32 state;
    uint32 phase;
    uint32 red;
    uint32 green;
    uint32 blue;
    uint32 product;
    uint32 value;

    FUNCTION_MARKER(0x800C62F0, "preope");
    frame = r_u32(0x800AE0A0);
    primitive_address = r_u32(actor_address + 0x24);
    destination = r_u32(primitive_address + frame * 4 + 0x40);
    source = actor_address + 0x2C;
    for (index = 0; index < 6; ++index)
    {
        preope_copy_draw_packet(destination, source);
        state = r_u32(actor_address + 0x2C4);
        if (state == 3)
            goto fade_out;
        if (state == 4 && r_u32(actor_address + 0xCB28) == 0)
            goto fade_out;
        state = r_u32(actor_address + 0x2C4);
        if (state == 5)
        {
            if (r_u32(actor_address + 0xCB2C) == 0)
                goto fade_out;
            state = r_u32(actor_address + 0x2C4);
        }
        if (state == 4 && r_u32(actor_address + 0xCB28) == 2)
        {
            phase = r_u32(actor_address + 0xCB24);
            if ((sint32)phase >= 16)
                goto fade_in;
        }
        state = r_u32(actor_address + 0x2C4);
        if (state == 5 && r_u32(actor_address + 0xCB2C) == 2)
        {
            phase = r_u32(actor_address + 0xCB24);
            if ((sint32)phase >= 16)
                goto fade_in;
        }
        goto copied;

fade_out:
        red = r_u8(destination + 4);
        phase = r_u32(actor_address + 0xCB24);
        product = red * phase;
        green = r_u8(destination + 5);
        blue = r_u8(destination + 6);
        w_u8(destination + 4, red - (uint32)((sint32)product / 16));
        phase = r_u32(actor_address + 0xCB24);
        product = green * phase;
        w_u8(destination + 5, green - (uint32)((sint32)product / 16));
        phase = r_u32(actor_address + 0xCB24);
        product = blue * phase;
        w_u8(destination + 6, blue - (uint32)((sint32)product / 16));
        goto copied;

fade_in:
        red = r_u8(destination + 4);
        product = red * (phase - 16);
        green = r_u8(destination + 5);
        blue = r_u8(destination + 6);
        w_u8(destination + 4, (uint32)((sint32)product / 16));
        phase = r_u32(actor_address + 0xCB24);
        product = green * (phase - 16);
        w_u8(destination + 5, (uint32)((sint32)product / 16));
        phase = r_u32(actor_address + 0xCB24);
        product = blue * (phase - 16);
        w_u8(destination + 6, (uint32)((sint32)product / 16));

copied:
        value = r_u16(actor_address + 0x284 + index * 4);
        w_u16(destination, value);
        source += 40;
        destination += 40;
    }
    source = actor_address + 0x11C;
    frame = r_u32(0x800AE0A0);
    primitive_address = r_u32(actor_address + 0x28);
    destination = r_u32(primitive_address + frame * 4 + 0x40);
    for (index = 0; index < 9; ++index)
    {
        preope_copy_draw_packet(destination, source);
        value = r_u16(actor_address + 0x29C + index * 4);
        w_u16(destination, value);
        source += 40;
        destination += 40;
    }
    return 0;
}

uint32 preope_update_text_record(uint32 actor_address, uint32 index)
{
    uint32 region_address;
    uint32 text_address;
    uint32 font_address;
    uint32 mode;
    uint32 value;
    uint32 coordinate;
    sint32 half_height;

    FUNCTION_MARKER(0x800C5BDC, "preope");
    region_address = actor_address + index * 224;
    text_address = r_u32(region_address + 0x45C);
    if (!text_address)
        return index << 1;
    font_address = actor_address + index * 44 + 0x2C8;
    font_draw_text(font_address, text_address);
    font_upload_buffer(font_address);
    font_upload_palette(xport_guest_ref(font_address));
    value = r_u8(font_address + 7);
    w_u16(region_address + 0x468, value);
    value = r_u16(font_address + 0x1E);
    w_u16(region_address + 0x46A, value - 1);
    mode = r_u32(0x800C5980 + index * 12);
    if (!mode)
    {
        value = r_u16(0x800C5984 + index * 12);
        w_u16(region_address + 0x464, value);
        value = r_u16(0x800C5986 + index * 12);
        w_u16(region_address + 0x466, value);
    }
    else if (mode == 1)
    {
        value = r_u8(font_address + 7);
        coordinate = r_u16(0x800C5984 + index * 12);
        w_u16(region_address + 0x464, coordinate - (value >> 1));
        half_height = r_s16(font_address + 0x1E) / 2;
        coordinate = r_u16(0x800C5986 + index * 12);
        w_u16(region_address + 0x466, coordinate - (uint32)half_height);
    }
    w_u32(region_address + 0x45C, 0);
    w_u16(region_address + 0x460, 1);
    return region_address;
}

uint32 preope_update_text_palette(uint32 actor_address)
{
    uint32 index;
    sint32 state;

    FUNCTION_MARKER(0x800C676C, "preope");
    for (index = 0; index < 4; ++index)
        preope_set_font_palette(actor_address, index, 0);
    state = r_s32(actor_address + 0x2C4);
    if (state == 1)
    {
        preope_set_font_palette(actor_address, 1, 0x6739);
        return preope_set_font_palette(actor_address, 2, 0x6739);
    }
    if (state < 2)
    {
        if (state == 0)
            return preope_set_font_palette(actor_address, 0, 0x6739);
        return 1;
    }
    if (state == 2)
        return preope_set_font_palette(actor_address, 3, 0x6739);
    return 2;
}

uint32 preope_act(uint32 actor_address)
{
    uint32 frame;
    uint32 ordering_address;
    uint32 timer;

    FUNCTION_MARKER(0x800C6CFC, "preope");
    preope_update_menu(actor_address);
    preope_update_child_actors(actor_address);
    preope_update_text_palette(actor_address);
    frame = r_u32(0x800AE0A0);
    ordering_address = r_u32(0x800B4358 + frame * 4);
    preope_draw_text_records(actor_address, ordering_address);
    preope_copy_draw_packets(actor_address);
    timer = r_u32(actor_address + 0xCB24) + 1;
    w_u32(actor_address + 0xCB24, timer);
    return timer;
}

uint32 preope_create_actor(uint32 unused_argument, uint32 script_context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800C7680, "preope");
    (void)unused_argument;
    w_u32(0x800ADB44, r_u32(0x800ADB44) | 0x4A6000);
    actor_address = actor_new(1, 0xCB44);
    if (!actor_address)
        return 0;
    actor_set_named(actor_address, 0x800C6CFC, 0x800C6D80, 0x800CBC64);
    if (preope_initialize_actor(actor_address, script_context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 preope_set_font_palette(uint32 actor_address, uint32 font_index, uint32 color)
{
    uint32 font_address;

    FUNCTION_MARKER(0x800C5F70, "preope");
    font_address = actor_address + font_index * 44u + 0x2C8;
    font_set_palette(xport_guest_ref(font_address), 0, color, 0);
    return font_upload_palette(xport_guest_ref(font_address));
}

sint32 preope_clear_six_slots(uint32 actor_address)
{
    uint32 slot_address;
    sint32 index;

    FUNCTION_MARKER(0x800C5FC4, "preope");
    slot_address = actor_address + 0x298;
    index = 5;
    do
    {
        w_u32(slot_address, 0);
        --index;
        slot_address -= 4;
    }
    while (index >= 0);
    return index;
}

sint32 preope_clear_nine_slots(uint32 actor_address)
{
    uint32 slot_address;
    sint32 index;

    FUNCTION_MARKER(0x800C5FE4, "preope");
    slot_address = actor_address + 0x2BC;
    index = 8;
    do
    {
        w_u32(slot_address, 0);
        --index;
        slot_address -= 4;
    }
    while (index >= 0);
    return index;
}

uint32 preope_draw_text_records(uint32 actor_address, uint32 ordering_address)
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

    FUNCTION_MARKER(0x800C5D40, "preope");
    region_address = actor_address;
    packet_offset = 0x394;
    any = 0;
    for (pass = 0; pass < 4; ++pass)
    {
        if (r_s16(region_address + 0x460) != 1)
            continue;
        frame = r_u32(0x800AE0A0);
        sprite_address = actor_address + packet_offset + frame * 20;
        w_u32(sprite_address + 4, 0x00808080);
        value = r_u32(region_address + 0x464);
        any = 1;
        w_u32(sprite_address + 8, value);
        value = r_u32(region_address + 0x468);
        w_u8(sprite_address + 0x0C, 0);
        w_u32(sprite_address + 0x10, value);
        value = r_u16(region_address + 0x46E);
        w_u8(sprite_address + 0x0D, value);
        palette_y = r_u16(region_address + 0x472);
        palette_x = r_u16(region_address + 0x470);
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
            delta = r_s8(0x800C59B0 + offset);
            value = r_u16(shadow_address + 8);
            w_u16(shadow_address + 8, value + (uint32)delta);
            delta = r_s8(0x800C59B1 + offset);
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
    w_u32(actor_address + 0x390, 0xE100041D);
    w_u8(actor_address + 0x38F, 1);
    tag = r_u32(actor_address + 0x38C);
    head = r_u32(ordering_address);
    w_u32(actor_address + 0x38C, (tag & 0xFF000000) | (head & 0x00FFFFFF));
    head = r_u32(ordering_address);
    value = (actor_address + 0x38C) & 0x00FFFFFF;
    w_u32(ordering_address, (head & 0xFF000000) | value);
    return value;
}

uint32 preope_set_panel_geometry(uint32 actor_address, uint32 x, uint32 y, uint32 width, uint32 height, uint32 shade, uint32 style)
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

    FUNCTION_MARKER(0x800C6004, "preope");
    packet_address = actor_address + 0x11C;
    for (index = 0; index < 9; ++index)
    {
        w_u32(actor_address + 0x29C + index * 4, 512);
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
        w_u16(actor_address + 0x14C, horizontal[2]);
        w_u16(actor_address + 0x176, vertical[2]);
        w_u16(actor_address + 0x17E, vertical[2]);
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
                w_u16(actor_address + 0x11C + relative, (vertex & 1) ? right : left);
            if (style || (relative + 2 != 0x5A && relative + 2 != 0x62))
                w_u16(actor_address + 0x11C + relative + 2, vertex < 2 ? top : bottom);
        }
    }
    return y + height + (style ? 6 : 0);
}

uint32 preope_first_child_act(uint32 actor_address)
{
    uint32 completion_address;
    uint32 frame;
    uint32 ordering_address;
    uint32 timer;

    FUNCTION_MARKER(0x800C8F3C, "preope");
    completion_address = r_u32(actor_address + 0x2C4);
    if (!r_u32(completion_address))
        preope_first_child_update_menu(actor_address);
    preope_first_child_update_text_palette(actor_address);
    preope_first_child_draw_counter(actor_address);
    frame = r_u32(0x800AE0A0);
    ordering_address = r_u32(0x800B4358 + frame * 4);
    preope_first_child_draw_text_records(actor_address, ordering_address);
    preope_first_child_copy_draw_packets(actor_address);
    timer = r_u32(actor_address + 0x64) + 1;
    w_u32(actor_address + 0x64, timer);
    return timer;
}

uint32 preope_first_child_destroy(uint32 actor_address)
{
    uint32 primitive_address;
    uint32 buffer_address;
    uint32 rectangle_reference;
    uint32 index;

    FUNCTION_MARKER(0x800C8FCC, "preope");
    primitive_address = r_u32(actor_address + 0x20);
    if (primitive_address)
    {
        graphics_dequeue_primitive(primitive_address);
        graphics_free_primitive(primitive_address);
    }
    primitive_address = r_u32(actor_address + 0x24);
    if (primitive_address)
    {
        graphics_dequeue_primitive(primitive_address);
        graphics_free_primitive(primitive_address);
    }
    for (index = 0; index < 7; ++index)
    {
        buffer_address = read_record_word_28(actor_address + 0x2D0 + index * 44);
        rectangle_reference = r_u32(actor_address + 0x2D8 + index * 44);
        free_heap_block(2, buffer_address);
        release_font_rectangle(rectangle_reference);
    }
    return 0;
}

uint32 preope_first_child_update_text_palette(uint32 actor_address)
{
    uint32 completion_address;
    uint32 phase;
    uint32 level;
    uint32 color;
    uint32 index;

    FUNCTION_MARKER(0x800C8C34, "preope");
    if (!r_u32(actor_address + 0x2C8))
    {
        phase = r_u32(actor_address + 0x64);
        level = (uint32)((sint32)(phase * 25) / 16);
        color = (level << 10) | (level << 5) | level;
    }
    else
    {
        completion_address = r_u32(actor_address + 0x2C4);
        color = 0x6739;
        if (r_u32(completion_address) == 1)
        {
            phase = r_u32(actor_address + 0x64);
            level = 25 - (uint32)((sint32)(phase * 25) / 16);
            color = (level << 10) | (level << 5) | level;
        }
    }
    if (r_u32(actor_address + 0xBBB8) == 1)
        color = 0;
    for (index = 0; index < 7; ++index)
        set_font_array_2d0_palette(actor_address, index, color);
    return 0;
}

uint32 preope_second_child_act(uint32 actor_address)
{
    uint32 completion_address;
    uint32 frame;
    uint32 ordering_address;
    uint32 timer;

    FUNCTION_MARKER(0x800CB198, "preope");
    completion_address = r_u32(actor_address + 0x2C4);
    if (!r_u32(completion_address))
        preope_second_child_update_menu(actor_address);
    preope_second_child_update_text_palette(actor_address);
    preope_second_child_draw_counter(actor_address);
    frame = r_u32(0x800AE0A0);
    ordering_address = r_u32(0x800B4358 + frame * 4);
    preope_second_child_draw_text_records(actor_address, ordering_address);
    preope_second_child_copy_draw_packets(actor_address);
    timer = r_u32(actor_address + 0x64) + 1;
    w_u32(actor_address + 0x64, timer);
    return timer;
}

uint32 preope_second_child_destroy(uint32 actor_address)
{
    uint32 primitive_address;
    uint32 buffer_address;
    uint32 rectangle_reference;
    uint32 index;

    FUNCTION_MARKER(0x800CB228, "preope");
    primitive_address = r_u32(actor_address + 0x20);
    if (primitive_address)
    {
        graphics_dequeue_primitive(primitive_address);
        graphics_free_primitive(primitive_address);
    }
    primitive_address = r_u32(actor_address + 0x24);
    if (primitive_address)
    {
        graphics_dequeue_primitive(primitive_address);
        graphics_free_primitive(primitive_address);
    }
    for (index = 0; index < 7; ++index)
    {
        buffer_address = read_record_word_28(actor_address + 0x2D0 + index * 44);
        rectangle_reference = r_u32(actor_address + 0x2D8 + index * 44);
        free_heap_block(2, buffer_address);
        release_font_rectangle(rectangle_reference);
    }
    return 0;
}

uint32 preope_second_child_update_text_palette(uint32 actor_address)
{
    uint32 completion_address;
    uint32 phase;
    uint32 level;
    uint32 color;
    uint32 index;

    FUNCTION_MARKER(0x800CAE90, "preope");
    if (!r_u32(actor_address + 0x2C8))
    {
        phase = r_u32(actor_address + 0x64);
        level = (uint32)((sint32)(phase * 25) / 16);
        color = (level << 10) | (level << 5) | level;
    }
    else
    {
        completion_address = r_u32(actor_address + 0x2C4);
        color = 0x6739;
        if (r_u32(completion_address) == 1)
        {
            phase = r_u32(actor_address + 0x64);
            level = 25 - (uint32)((sint32)(phase * 25) / 16);
            color = (level << 10) | (level << 5) | level;
        }
    }
    if (r_u32(actor_address + 0x11060) == 1)
        color = 0;
    for (index = 0; index < 7; ++index)
        set_font_array_2d0_palette(actor_address, index, color);
    return 0;
}

uint32 preope_first_child_draw_counter(uint32 actor_address)
{
    uint32 completion_address;
    uint32 phase;
    uint32 red;
    uint32 green;
    uint32 blue;
    uint32 count;

    FUNCTION_MARKER(0x800C8D3C, "preope");
    if (!r_u32(actor_address + 0x2C8))
    {
        phase = r_u32(actor_address + 0x64);
        red = (uint32)((sint32)(phase * 86) / 16);
        green = (uint32)((sint32)(phase * 137) / 16);
        blue = (uint32)((sint32)(phase * 116) / 16);
    }
    else
    {
        completion_address = r_u32(actor_address + 0x2C4);
        red = 86;
        green = 137;
        blue = 116;
        if (r_u32(completion_address) == 1)
        {
            phase = r_u32(actor_address + 0x64);
            red -= (uint32)((sint32)(phase * 86) / 16);
            green -= (uint32)((sint32)(phase * 137) / 16);
            blue -= (uint32)((sint32)(phase * 116) / 16);
        }
    }
    set_ui_text_position(134, 202, 16);
    set_ui_text_color(red, green, blue);
    count = r_u32(actor_address + 0x2CC);
    {
        uint32 text_arguments[1];
        text_arguments[0] = count;
        draw_ui_text(0x800CBC88, text_arguments, 1);
    }
    set_ui_text_position(156, 202, 16);
    set_ui_text_color(red, green, blue);
    draw_ui_text(0x800CBC8C, NULL, 0);
    set_ui_text_position(167, 202, 16);
    set_ui_text_color(red, green, blue);
    {
        uint32 text_arguments[1];
        text_arguments[0] = 13;
        return draw_ui_text(0x800CBC90, text_arguments, 1);
    }
}

uint32 preope_second_child_draw_counter(uint32 actor_address)
{
    uint32 completion_address;
    uint32 phase;
    uint32 red;
    uint32 green;
    uint32 blue;
    uint32 count;

    FUNCTION_MARKER(0x800CAF98, "preope");
    if (!r_u32(actor_address + 0x2C8))
    {
        phase = r_u32(actor_address + 0x64);
        red = (uint32)((sint32)(phase * 86) / 16);
        green = (uint32)((sint32)(phase * 137) / 16);
        blue = (uint32)((sint32)(phase * 116) / 16);
    }
    else
    {
        completion_address = r_u32(actor_address + 0x2C4);
        red = 86;
        green = 137;
        blue = 116;
        if (r_u32(completion_address) == 1)
        {
            phase = r_u32(actor_address + 0x64);
            red -= (uint32)((sint32)(phase * 86) / 16);
            green -= (uint32)((sint32)(phase * 137) / 16);
            blue -= (uint32)((sint32)(phase * 116) / 16);
        }
    }
    set_ui_text_position(134, 202, 16);
    set_ui_text_color(red, green, blue);
    count = r_u32(actor_address + 0x2CC);
    {
        uint32 text_arguments[1];
        text_arguments[0] = count;
        draw_ui_text(0x800CBD48, text_arguments, 1);
    }
    set_ui_text_position(156, 202, 16);
    set_ui_text_color(red, green, blue);
    draw_ui_text(0x800CBD4C, NULL, 0);
    set_ui_text_position(167, 202, 16);
    set_ui_text_color(red, green, blue);
    {
        uint32 text_arguments[1];
        text_arguments[0] = 19;
        return draw_ui_text(0x800CBD50, text_arguments, 1);
    }
}

uint32 preope_initialize_textured_quad(uint32 unused_actor, uint32 texture_hash, uint32 packet_address, uint32 x0, uint32 y0, uint32 x1, uint32 y1, uint32 semi_transparent, uint32 uv_mode)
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

    FUNCTION_MARKER(0x800C6E5C, "preope");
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

uint32 preope_first_child_copy_draw_packets(uint32 actor_address)
{
    uint32 frame;
    uint32 primitive_address;
    uint32 destination;
    uint32 source;
    uint32 completion_address;
    uint32 completion;
    uint32 fade_out;
    uint32 phase;
    uint32 red;
    uint32 green;
    uint32 blue;
    uint32 product;
    uint32 value;
    uint32 index;

    FUNCTION_MARKER(0x800C842C, "preope");
    frame = r_u32(0x800AE0A0);
    primitive_address = r_u32(actor_address + 0x20);
    destination = r_u32(primitive_address + frame * 4 + 0x40);
    source = actor_address + 0x68;
    for (index = 0; index < 6; ++index)
    {
        preope_copy_draw_packet(destination, source);
        completion_address = r_u32(actor_address + 0x2C4);
        completion = r_u32(completion_address);
        fade_out = completion == 1;
        if (fade_out || !r_u32(actor_address + 0x2C8))
        {
            red = r_u8(destination + 4);
            phase = r_u32(actor_address + 0x64);
            product = red * phase;
            green = r_u8(destination + 5);
            blue = r_u8(destination + 6);
            value = (uint32)((sint32)product / 16);
            w_u8(destination + 4, fade_out ? red - value : value);
            phase = r_u32(actor_address + 0x64);
            product = green * phase;
            value = (uint32)((sint32)product / 16);
            w_u8(destination + 5, fade_out ? green - value : value);
            phase = r_u32(actor_address + 0x64);
            product = blue * phase;
            value = (uint32)((sint32)product / 16);
            w_u8(destination + 6, fade_out ? blue - value : value);
        }
        value = r_u16(actor_address + 0x28 + index * 4);
        w_u16(destination, value);
        destination += 40;
        source += 40;
    }
    source = actor_address + 0x158;
    frame = r_u32(0x800AE0A0);
    primitive_address = r_u32(actor_address + 0x24);
    destination = r_u32(primitive_address + frame * 4 + 0x40);
    for (index = 0; index < 9; ++index)
    {
        preope_copy_draw_packet(destination, source);
        value = r_u16(actor_address + 0x40 + index * 4);
        w_u16(destination, value);
        destination += 40;
        source += 40;
    }
    return 0;
}

uint32 preope_second_child_copy_draw_packets(uint32 actor_address)
{
    uint32 frame;
    uint32 primitive_address;
    uint32 destination;
    uint32 source;
    uint32 completion_address;
    uint32 completion;
    uint32 fade_out;
    uint32 phase;
    uint32 red;
    uint32 green;
    uint32 blue;
    uint32 product;
    uint32 value;
    uint32 index;

    FUNCTION_MARKER(0x800CA688, "preope");
    frame = r_u32(0x800AE0A0);
    primitive_address = r_u32(actor_address + 0x20);
    destination = r_u32(primitive_address + frame * 4 + 0x40);
    source = actor_address + 0x68;
    for (index = 0; index < 6; ++index)
    {
        preope_copy_draw_packet(destination, source);
        completion_address = r_u32(actor_address + 0x2C4);
        completion = r_u32(completion_address);
        fade_out = completion == 1;
        if (fade_out || !r_u32(actor_address + 0x2C8))
        {
            red = r_u8(destination + 4);
            phase = r_u32(actor_address + 0x64);
            product = red * phase;
            green = r_u8(destination + 5);
            blue = r_u8(destination + 6);
            value = (uint32)((sint32)product / 16);
            w_u8(destination + 4, fade_out ? red - value : value);
            phase = r_u32(actor_address + 0x64);
            product = green * phase;
            value = (uint32)((sint32)product / 16);
            w_u8(destination + 5, fade_out ? green - value : value);
            phase = r_u32(actor_address + 0x64);
            product = blue * phase;
            value = (uint32)((sint32)product / 16);
            w_u8(destination + 6, fade_out ? blue - value : value);
        }
        value = r_u16(actor_address + 0x28 + index * 4);
        w_u16(destination, value);
        destination += 40;
        source += 40;
    }
    source = actor_address + 0x158;
    frame = r_u32(0x800AE0A0);
    primitive_address = r_u32(actor_address + 0x24);
    destination = r_u32(primitive_address + frame * 4 + 0x40);
    for (index = 0; index < 9; ++index)
    {
        preope_copy_draw_packet(destination, source);
        value = r_u16(actor_address + 0x40 + index * 4);
        w_u16(destination, value);
        destination += 40;
        source += 40;
    }
    return 0;
}

uint32 preope_second_child_draw_text_records(uint32 actor_address, uint32 ordering_address)
{
    static const uint32 coordinate_offset[2] = { 0x620, 0x624 };
    static const uint32 size_offset[2] = { 0x628, 0x634 };
    static const uint32 texture_v_offset[2] = { 0x62E, 0x63A };
    static const uint32 draw_mode[2] = { 0xE100043B, 0xE100043C };
    static const uint32 shadow_draw_mode[2] = { 0xE100045B, 0xE100045C };
    uint32 page_offset;
    uint32 region_address;
    uint32 packet_offset;
    uint32 packet_address;
    uint32 sprite_address;
    uint32 shadow_address;
    uint32 layer;
    uint32 pass;
    uint32 offset;
    uint32 frame;
    uint32 value;
    uint32 palette_x;
    uint32 palette_y;
    uint32 displacement;
    uint32 coordinate;
    uint32 tag;
    uint32 head;
    uint32 first;
    uint32 second;
    uint32 third;
    uint32 fourth;
    uint32 result;
    sint32 delta;

    FUNCTION_MARKER(0x800C9CB4, "preope");
    page_offset = (r_u32(actor_address + 0x2CC) - 1) * 3612;
    for (layer = 0; layer < 2; ++layer)
    {
        region_address = actor_address + page_offset;
        packet_offset = page_offset + 0x438;
        for (pass = 0; pass < 7; ++pass)
        {
            if (r_s16(region_address + 0x61C) != 1)
                continue;
            frame = r_u32(0x800AE0A0);
            packet_address = actor_address + packet_offset + frame * 20 + layer * 200;
            preope_initialize_text_sprite(packet_address);
            value = r_u32(region_address + coordinate_offset[layer]);
            w_u32(packet_address + 8, value);
            value = r_u32(region_address + size_offset[layer]);
            w_u8(packet_address + 0x0C, 0);
            w_u32(packet_address + 0x10, value);
            value = r_u16(region_address + texture_v_offset[layer]);
            w_u8(packet_address + 0x0D, value);
            palette_y = r_u16(region_address + 0x632);
            palette_x = r_u16(region_address + 0x630);
            w_u16(packet_address + 0x0E, (palette_y << 6) | ((palette_x >> 4) & 0x3F));
            displacement = r_u32(actor_address + 0x1105C);
            coordinate = r_u16(packet_address + 8);
            tag = r_u32(packet_address);
            w_u16(packet_address + 8, coordinate + displacement);
            head = r_u32(ordering_address);
            w_u32(packet_address, (tag & 0xFF000000) | (head & 0x00FFFFFF));
            head = r_u32(ordering_address);
            w_u32(ordering_address, (head & 0xFF000000) | (packet_address & 0x00FFFFFF));
            region_address += 516;
            packet_offset += 516;
        }
        preope_link_text_draw_mode(actor_address + 0x418 + layer * 8, draw_mode[layer], ordering_address);
    }
    result = 0;
    for (layer = 0; layer < 2; ++layer)
    {
        region_address = actor_address + page_offset;
        packet_offset = page_offset + 0x438;
        for (pass = 0; pass < 7; ++pass)
        {
            if (r_s16(region_address + 0x61C) != 1)
                continue;
            frame = r_u32(0x800AE0A0);
            sprite_address = actor_address + packet_offset + frame * 20 + layer * 200;
            shadow_address = actor_address + packet_offset + frame * 80 + 40 + layer * 200;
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
                preope_initialize_text_sprite(shadow_address);
                delta = r_s8(0x800C5A30 + offset);
                coordinate = r_u16(shadow_address + 8);
                w_u16(shadow_address + 8, coordinate + (uint32)delta);
                delta = r_s8(0x800C5A31 + offset);
                coordinate = r_u16(shadow_address + 10);
                w_u16(shadow_address + 10, coordinate + (uint32)delta);
                tag = r_u32(shadow_address);
                head = r_u32(ordering_address);
                w_u32(shadow_address, (tag & 0xFF000000) | (head & 0x00FFFFFF));
                head = r_u32(ordering_address);
                w_u32(ordering_address, (head & 0xFF000000) | (shadow_address & 0x00FFFFFF));
                shadow_address += 20;
            }
            region_address += 516;
            packet_offset += 516;
        }
        result = preope_link_text_draw_mode(actor_address + 0x428 + layer * 8, shadow_draw_mode[layer], ordering_address);
    }
    return result;
}

uint32 preope_first_child_place_font_record(uint32 actor_address, uint32 record_index)
{
    uint32 record_address;
    uint32 value;
    uint32 palette_x;

    FUNCTION_MARKER(0x800C7874, "preope");
    record_address = actor_address + record_index * 516;
    value = r_u32(actor_address + 0xBBA4);
    w_u16(record_address + 0x62C, value);
    value = r_u32(actor_address + 0xBBA8);
    w_u16(record_address + 0x62E, value);
    value = r_u32(actor_address + 0xBBA4);
    w_u16(record_address + 0x638, value + 64);
    value = r_u32(actor_address + 0xBBA8);
    w_u16(record_address + 0x63A, value);
    value = r_u32(actor_address + 0xBBA8);
    palette_x = r_u32(actor_address + 0xBBAC);
    w_u32(actor_address + 0xBBA8, value + 20);
    w_u16(record_address + 0x630, palette_x);
    value = r_u32(actor_address + 0xBBB0);
    w_u16(record_address + 0x632, value);
    value = r_u32(actor_address + 0xBBB0) + 20;
    w_u32(actor_address + 0xBBB0, value);
    return value;
}

uint32 preope_first_child_update_text_record(uint32 actor_address, uint32 index)
{
    uint32 record_offset;
    uint32 record_address;
    uint32 font_address;
    uint32 text_address;
    uint32 value;
    uint32 coordinate;

    FUNCTION_MARKER(0x800C793C, "preope");
    record_offset = ((r_u32(actor_address + 0x2CC) - 1) * 7 + index) * 516;
    record_address = actor_address + record_offset;
    text_address = r_u32(record_address + 0x618);
    if (!text_address)
        return record_offset;
    font_address = actor_address + index * 44 + 0x2D0;
    font_draw_text(font_address, text_address);
    font_upload_buffer(font_address);
    font_upload_palette(xport_guest_ref(font_address));
    w_u16(record_address + 0x628, 256);
    value = r_u16(font_address + 0x1E);
    w_u16(record_address + 0x62A, value - 1);
    coordinate = r_u16(0x800C59B8 + index * 8);
    w_u16(record_address + 0x620, coordinate);
    coordinate = r_u16(0x800C59BA + index * 8);
    w_u16(record_address + 0x634, 128);
    w_u16(record_address + 0x622, coordinate);
    value = r_u16(font_address + 0x1E);
    w_u16(record_address + 0x636, value - 1);
    coordinate = r_u16(0x800C59B8 + index * 8);
    w_u16(record_address + 0x624, coordinate + 256);
    coordinate = r_u16(0x800C59BA + index * 8);
    w_u16(record_address + 0x61C, 1);
    w_u16(record_address + 0x626, coordinate);
    return 1;
}

uint32 preope_second_child_place_font_record(uint32 actor_address, uint32 record_index)
{
    uint32 record_address;
    uint32 value;
    uint32 palette_x;

    FUNCTION_MARKER(0x800C9AD0, "preope");
    record_address = actor_address + record_index * 516;
    value = r_u32(actor_address + 0x1104C);
    w_u16(record_address + 0x62C, value);
    value = r_u32(actor_address + 0x11050);
    w_u16(record_address + 0x62E, value);
    value = r_u32(actor_address + 0x1104C);
    w_u16(record_address + 0x638, value + 64);
    value = r_u32(actor_address + 0x11050);
    w_u16(record_address + 0x63A, value);
    value = r_u32(actor_address + 0x11050);
    palette_x = r_u32(actor_address + 0x11054);
    w_u32(actor_address + 0x11050, value + 20);
    w_u16(record_address + 0x630, palette_x);
    value = r_u32(actor_address + 0x11058);
    w_u16(record_address + 0x632, value);
    value = r_u32(actor_address + 0x11058) + 20;
    w_u32(actor_address + 0x11058, value);
    return value;
}

uint32 preope_second_child_update_text_record(uint32 actor_address, uint32 index)
{
    uint32 record_offset;
    uint32 record_address;
    uint32 font_address;
    uint32 text_address;
    uint32 value;
    uint32 coordinate;

    FUNCTION_MARKER(0x800C9B98, "preope");
    record_offset = ((r_u32(actor_address + 0x2CC) - 1) * 7 + index) * 516;
    record_address = actor_address + record_offset;
    text_address = r_u32(record_address + 0x618);
    if (!text_address)
        return record_offset;
    font_address = actor_address + index * 44 + 0x2D0;
    font_draw_text(font_address, text_address);
    font_upload_buffer(font_address);
    font_upload_palette(xport_guest_ref(font_address));
    w_u16(record_address + 0x628, 256);
    value = r_u16(font_address + 0x1E);
    w_u16(record_address + 0x62A, value - 1);
    coordinate = r_u16(0x800C59F8 + index * 8);
    w_u16(record_address + 0x620, coordinate);
    coordinate = r_u16(0x800C59FA + index * 8);
    w_u16(record_address + 0x634, 128);
    w_u16(record_address + 0x622, coordinate);
    value = r_u16(font_address + 0x1E);
    w_u16(record_address + 0x636, value - 1);
    coordinate = r_u16(0x800C59F8 + index * 8);
    w_u16(record_address + 0x624, coordinate + 256);
    coordinate = r_u16(0x800C59FA + index * 8);
    w_u16(record_address + 0x61C, 1);
    w_u16(record_address + 0x626, coordinate);
    return 1;
}

uint32 preope_first_child_initialize_textured_quad(uint32 unused_actor, uint32 texture_hash, uint32 packet_address, uint32 x0, uint32 y0, uint32 x1, uint32 y1, uint32 semi_transparent, uint32 uv_mode)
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

    FUNCTION_MARKER(0x800C90DC, "preope");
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

uint32 preope_second_child_initialize_textured_quad(uint32 unused_actor, uint32 texture_hash, uint32 packet_address, uint32 x0, uint32 y0, uint32 x1, uint32 y1, uint32 semi_transparent, uint32 uv_mode)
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

    FUNCTION_MARKER(0x800CB338, "preope");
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

uint32 preope_first_child_set_panel_geometry(uint32 actor_address, uint32 x, uint32 y, uint32 width, uint32 height, uint32 shade, uint32 style)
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

    FUNCTION_MARKER(0x800C8140, "preope");
    packet_address = actor_address + 0x158;
    for (index = 0; index < 9; ++index)
    {
        w_u32(actor_address + 0x40 + index * 4, 512);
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
        w_u16(actor_address + 0x188, horizontal[2]);
        w_u16(actor_address + 0x1B2, vertical[2]);
        w_u16(actor_address + 0x1BA, vertical[2]);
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
                w_u16(actor_address + 0x158 + relative, (vertex & 1) ? right : left);
            if (style || (relative + 2 != 0x5A && relative + 2 != 0x62))
                w_u16(actor_address + 0x158 + relative + 2, vertex < 2 ? top : bottom);
        }
    }
    return y + height + (style ? 6 : 0);
}

uint32 preope_second_child_set_panel_geometry(uint32 actor_address, uint32 x, uint32 y, uint32 width, uint32 height, uint32 shade, uint32 style)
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

    FUNCTION_MARKER(0x800CA39C, "preope");
    packet_address = actor_address + 0x158;
    for (index = 0; index < 9; ++index)
    {
        w_u32(actor_address + 0x40 + index * 4, 512);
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
        w_u16(actor_address + 0x188, horizontal[2]);
        w_u16(actor_address + 0x1B2, vertical[2]);
        w_u16(actor_address + 0x1BA, vertical[2]);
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
                w_u16(actor_address + 0x158 + relative, (vertex & 1) ? right : left);
            if (style || (relative + 2 != 0x5A && relative + 2 != 0x62))
                w_u16(actor_address + 0x158 + relative + 2, vertex < 2 ? top : bottom);
        }
    }
    return y + height + (style ? 6 : 0);
}

uint32 preope_second_child_update_menu(uint32 actor_address)
{
    uint32 state;
    uint32 input_address;
    uint32 buttons;
    uint32 page;
    uint32 phase;
    uint32 displacement;
    uint32 completion_address;
    uint32 index;
    uint32 result;

    FUNCTION_MARKER(0x800CA8DC, "preope");
    state = r_u32(actor_address + 0x2C8);
    input_address = r_u32(actor_address + 0x2C0);
    buttons = r_u16(input_address + 2);
    switch (state)
    {
    case 0:
        if (r_u32(actor_address + 0x64) != 16)
            return 16;
        w_u32(actor_address + 0x64, 0);
        w_u32(actor_address + 0x2C8, 1);
        return preope_second_child_set_panel_geometry(actor_address, 30, 86, 16, 14, 255, 1);
    case 1:
        if (buttons & 0x8000)
        {
            w_u32(actor_address + 0x2C8, 2);
            preope_second_child_set_panel_geometry(actor_address, (uint32)-46, 86, 16, 14, 255, 1);
            return function_8003483c(0, 63, 31);
        }
        if (buttons & 0x2000)
        {
            w_u32(actor_address + 0x2C8, 3);
            preope_second_child_set_panel_geometry(actor_address, 90, 87, 54, 12, 255, 1);
            return function_8003483c(0, 63, 31);
        }
        if (buttons & 0x28)
        {
            if (r_u32(actor_address + 0x2CC) == 19)
                return 19;
            w_u32(actor_address + 0x2C8, 4);
            goto play_page_sound;
        }
        if (buttons & 4)
        {
            page = r_u32(actor_address + 0x2CC);
            if (page == 1)
                return page;
            w_u32(actor_address + 0x2C8, 5);
            preope_second_child_set_panel_geometry(actor_address, (uint32)-46, 86, 16, 14, 255, 1);
            goto play_page_sound;
        }
        goto cancel_or_toggle;
    case 2:
        if (buttons & 0x2000)
            goto select_next;
        if (buttons & 0x24)
        {
            if (r_u32(actor_address + 0x2CC) == 1)
                return 1;
            w_u32(actor_address + 0x2C8, 5);
            goto play_page_sound;
        }
        if (buttons & 8)
            goto next_page;
        goto cancel_or_toggle;
    case 3:
        if (buttons & 0x8000)
            goto select_next;
        if (buttons & 0x20)
            goto finish;
        if (buttons & 4)
        {
            page = r_u32(actor_address + 0x2CC);
            if (page == 1)
                return page;
            w_u32(actor_address + 0x2C8, 5);
            function_8003483c(0, 63, 176);
            result = preope_second_child_set_panel_geometry(actor_address, (uint32)-46, 86, 16, 14, 255, 1);
            w_u32(actor_address + 0x64, 0);
            return result;
        }
        if (buttons & 8)
            goto next_page;
        goto cancel_or_toggle;
    case 4:
    case 5:
        phase = r_u32(actor_address + 0x64);
        if ((sint32)phase < 9)
        {
            displacement = phase * 40;
            if (state == 4)
                displacement = 0 - displacement;
        }
        else if (phase == 9 || phase == 11)
        {
            for (index = 0; index < 7; ++index)
                set_font_array_2d0_palette(actor_address, index, phase == 9 ? 0 : 0x6739);
            return 0;
        }
        else if (phase == 10)
        {
            page = r_u32(actor_address + 0x2CC);
            w_u32(actor_address + 0x2CC, state == 4 ? page + 1 : page - 1);
            for (index = 0; index < 7; ++index)
                preope_second_child_update_text_record(actor_address, index);
            w_u32(actor_address + 0x11060, 0);
            return 0;
        }
        else if ((sint32)phase < 20)
        {
            displacement = (19 - phase) * 40;
            if (state == 5)
                displacement = 0 - displacement;
        }
        else
        {
            result = state == 4 ? 1 : 2;
            w_u32(actor_address + 0x1105C, 0);
            w_u32(actor_address + 0x2C8, result);
            return result;
        }
        w_u32(actor_address + 0x1105C, displacement);
        return displacement;
    default:
        return state << 2;
    }

cancel_or_toggle:
    if (buttons & 0x40)
        goto finish;
    if (!(buttons & 0x100))
        return 0;
    if (!r_u32(actor_address + 0x11060))
        w_u32(actor_address + 0x11060, 1);
    else
        w_u32(actor_address + 0x11060, 0);
    return 1;

finish:
    completion_address = r_u32(actor_address + 0x2C4);
    w_u32(completion_address, 1);
    w_u32(actor_address + 0x64, 0);
    clear_nine_panel_flags(actor_address);
    return function_8003483c(0, 63, 33);

select_next:
    w_u32(actor_address + 0x2C8, 1);
    preope_second_child_set_panel_geometry(actor_address, 30, 86, 16, 14, 255, 1);
    return function_8003483c(0, 63, 31);

play_page_sound:
    result = function_8003483c(0, 63, 176);
    w_u32(actor_address + 0x64, 0);
    return result;

next_page:
    if (r_u32(actor_address + 0x2CC) == 19)
        return 19;
    w_u32(actor_address + 0x2C8, 4);
    function_8003483c(0, 63, 176);
    w_u32(actor_address + 0x64, 0);
    return preope_second_child_set_panel_geometry(actor_address, 30, 86, 16, 14, 255, 1);
}

sint32 preope_initialize_second_child(uint32 actor_address, uint32 script_context, uint32 completion_address, uint32 data_address)
{
    typedef struct CHILD_TEXTURE_SETUP
    {
        uint32 name_address;
        sint32 x0;
        sint32 y0;
        sint32 x1;
        sint32 y1;
        uint32 semi_transparent;
        uint32 uv_mode;
    } CHILD_TEXTURE_SETUP;
    static const CHILD_TEXTURE_SETUP textures[15] =
    {
        { 0x800CBD54, -160, -112, 0, -82, 0, 0 },
        { 0x800CBD60, 0, -112, 160, -82, 0, 0 },
        { 0x800CBD6C, -160, 82, 0, 112, 0, 0 },
        { 0x800CBD78, 0, 82, 160, 112, 0, 0 },
        { 0x800CBD84, -160, -82, 0, 82, 0, 0 },
        { 0x800CBD90, 0, -82, 160, 82, 0, 0 },
        { 0x800CBD9C, 0, 0, 0, 0, 1, 0 },
        { 0x800CBDA4, 0, 0, 0, 0, 1, 0 },
        { 0x800CBDAC, 0, 0, 0, 0, 1, 0 },
        { 0x800CBDB4, 0, 0, 0, 0, 1, 0 },
        { 0x800CBDBC, 0, 0, 0, 0, 1, 2 },
        { 0x800CBDC4, 0, 0, 0, 0, 1, 2 },
        { 0x800CBDCC, 0, 0, 0, 0, 1, 1 },
        { 0x800CBDD4, 0, 0, 0, 0, 1, 1 },
        { 0x800CBDDC, 0, 0, 0, 0, 1, 3 }
    };
    uint32 primitive_address;
    uint32 packet_address;
    uint32 texture_hash;
    uint32 value;
    uint32 page;
    uint32 index;
    uint32 record_index;
    uint32 record_address;
    uint32 source_address;

    FUNCTION_MARKER(0x800CB4C0, "preope");
    w_u32(0x800AE130, script_context);
    primitive_address = graphics_new_primitive(0x812, 6, 0, 0, 0);
    if (primitive_address)
    {
        graphics_queue_primitive(primitive_address);
        value = r_u32(0x800AE130);
        w_u16(primitive_address + 0x28, value);
    }
    w_u32(actor_address + 0x20, primitive_address);
    primitive_address = graphics_new_primitive(0x812, 9, 0, 0, 0);
    if (primitive_address)
    {
        graphics_queue_primitive(primitive_address);
        value = r_u32(0x800AE130);
        w_u16(primitive_address + 0x28, value);
    }
    w_u32(actor_address + 0x24, primitive_address);
    for (index = 0; index < 15; ++index)
    {
        packet_address = actor_address + 0x68 + index * 40;
        texture_hash = string_code(textures[index].name_address);
        preope_second_child_initialize_textured_quad(actor_address, texture_hash, packet_address,
            (uint32)textures[index].x0, (uint32)textures[index].y0,
            (uint32)textures[index].x1, (uint32)textures[index].y1,
            textures[index].semi_transparent, textures[index].uv_mode);
        if (index < 6)
        {
            w_u8(packet_address + 4, 86);
            w_u8(packet_address + 5, 137);
            w_u8(packet_address + 6, 116);
        }
        w_u32(actor_address + 0x28 + index * 4, index < 6 ? 768 : 0);
    }
    w_u32(actor_address + 0x2C4, completion_address);
    w_u32(actor_address + 0x2C0, 0x800B2D60);
    w_u32(actor_address + 0x2C8, 0);
    w_u32(actor_address + 0x2CC, 1);
    w_u32(actor_address + 0x64, 0);
    record_index = 0;
    for (page = 0; page < 19; ++page)
    {
        source_address = data_address + page * 1568;
        record_address = actor_address + record_index * 516;
        w_u32(actor_address + 0x11050, 256);
        w_u32(actor_address + 0x1104C, 704);
        w_u32(actor_address + 0x11054, 704);
        w_u32(actor_address + 0x11058, 275);
        for (index = 0; index < 7; ++index)
        {
            value = r_u32(source_address + 200);
            w_u16(record_address + 0x61C, 0);
            w_u32(record_address + 0x618, value);
            preope_second_child_place_font_record(actor_address, record_index);
            ++record_index;
            record_address += 516;
            source_address += 224;
        }
    }
    w_u32(actor_address + 0x1104C, 704);
    w_u32(actor_address + 0x11054, 704);
    w_u32(actor_address + 0x11050, 256);
    w_u32(actor_address + 0x11058, 275);
    for (index = 0; index < 7; ++index)
        preope_second_child_initialize_font_record(actor_address, index);
    for (index = 0; index < 7; ++index)
        preope_second_child_update_text_record(actor_address, index);
    for (index = 0; index < 7; ++index)
        set_font_array_2d0_palette(actor_address, index, 0x6739);
    w_u32(actor_address + 0x1105C, 0);
    w_u32(actor_address + 0x11060, 0);
    return 0;
}
