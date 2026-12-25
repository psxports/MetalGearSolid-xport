#include "change.h"

uint32 change_initialize_font_record(uint32 actor_address, uint32 index)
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

    FUNCTION_MARKER(0x800C5D34, "change");
    font_address = actor_address + index * 44 + 0x28;
    region_address = actor_address + index * 224;
    x = r_u32(actor_address + 0x68C);
    y = r_u32(actor_address + 0x690);
    rectangle_words[0] = (uint16)x | ((uint32)(uint16)y << 16);
    rectangle_words[1] = 0x00140040;
    value = r_u32(actor_address + 0x68C);
    w_u16(region_address + 0x224, value);
    value = r_u32(actor_address + 0x690);
    w_u16(region_address + 0x226, value);
    palette_x = r_u32(actor_address + 0x694);
    value = r_u32(actor_address + 0x690);
    palette_y = r_u32(actor_address + 0x698);
    w_u32(actor_address + 0x690, value + 20);
    rectangle_reference = retain_font_rectangle(rectangle_words);
    font_initialize(xport_guest_ref(font_address), rectangle_reference, palette_x, palette_y);
    value = r_u32(actor_address + 0x694);
    w_u16(region_address + 0x228, value);
    value = r_u32(actor_address + 0x698);
    w_u16(region_address + 0x22A, value);
    value = r_u32(actor_address + 0x698);
    w_u32(actor_address + 0x698, value + 20);
    font_configure(xport_guest_ref(font_address), -1, -1, 0, 6, 2, 0);
    bytes = font_buffer_size(xport_guest_ref(font_address));
    buffer_address = allocate_heap_block(2, bytes);
    font_bind_buffer(xport_guest_ref(font_address), buffer_address);
    color = r_u32(0x800C5988 + index * 12);
    font_set_palette(xport_guest_ref(font_address), 0, color, 0);
    return font_upload_palette(xport_guest_ref(font_address));
}
#include "psx.h"

uint32 change_update_text_record(uint32 actor_address, uint32 index)
{
    uint32 region_address;
    uint32 text_address;
    uint32 font_address;
    uint32 mode;
    uint32 value;
    uint32 coordinate;
    sint32 half_height;

    FUNCTION_MARKER(0x800C5E74, "change");
    region_address = actor_address + index * 224;
    text_address = r_u32(region_address + 0x214);
    if (!text_address)
        return index << 1;
    font_address = actor_address + index * 44 + 0x28;
    font_draw_text(font_address, text_address);
    font_upload_buffer(font_address);
    font_upload_palette(xport_guest_ref(font_address));
    value = r_u8(font_address + 7);
    w_u16(region_address + 0x220, value);
    value = r_u16(font_address + 0x1E);
    w_u16(region_address + 0x222, value - 1);
    mode = r_u32(0x800C5980 + index * 12);
    if (!mode)
    {
        value = r_u16(0x800C5984 + index * 12);
        w_u16(region_address + 0x21C, value);
        value = r_u16(0x800C5986 + index * 12);
        w_u16(region_address + 0x21E, value);
    }
    else if (mode == 1)
    {
        value = r_u8(font_address + 7);
        coordinate = r_u16(0x800C5984 + index * 12);
        w_u16(region_address + 0x21C, coordinate - (value >> 1));
        half_height = r_s16(font_address + 0x1E) / 2;
        coordinate = r_u16(0x800C5986 + index * 12);
        w_u16(region_address + 0x21E, coordinate - (uint32)half_height);
    }
    w_u32(region_address + 0x214, 0);
    w_u16(region_address + 0x218, 1);
    return region_address;
}

uint32 change_draw_text_records(uint32 actor_address, uint32 ordering_address)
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

    FUNCTION_MARKER(0x800C5FD8, "change");
    region_address = actor_address;
    packet_offset = 0x14C;
    any = 0;
    for (pass = 0; pass < 6; ++pass)
    {
        if (r_s16(region_address + 0x218) != 1)
            continue;
        frame = r_u32(0x800AE0A0);
        sprite_address = actor_address + packet_offset + frame * 20;
        w_u32(sprite_address + 4, 0x00808080);
        value = r_u32(region_address + 0x21C);
        any = 1;
        w_u32(sprite_address + 8, value);
        value = r_u32(region_address + 0x220);
        w_u8(sprite_address + 0x0C, 0);
        w_u32(sprite_address + 0x10, value);
        value = r_u16(region_address + 0x226);
        w_u8(sprite_address + 0x0D, value);
        palette_y = r_u16(region_address + 0x22A);
        palette_x = r_u16(region_address + 0x228);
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
            delta = r_s8(0x800C59C8 + offset);
            value = r_u16(shadow_address + 8);
            w_u16(shadow_address + 8, value + (uint32)delta);
            delta = r_s8(0x800C59C9 + offset);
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
    w_u32(actor_address + 0x148, 0xE100041D);
    w_u8(actor_address + 0x147, 1);
    tag = r_u32(actor_address + 0x144);
    head = r_u32(ordering_address);
    w_u32(actor_address + 0x144, (tag & 0xFF000000) | (head & 0x00FFFFFF));
    head = r_u32(ordering_address);
    value = (actor_address + 0x144) & 0x00FFFFFF;
    w_u32(ordering_address, (head & 0xFF000000) | value);
    return value;
}

uint32 change_update_text_palette(uint32 actor_address)
{
    uint32 index;
    uint32 phase;
    uint32 state;
    uint32 level;
    uint32 flag;

    FUNCTION_MARKER(0x800C6268, "change");
    for (index = 0; index < 6; ++index)
        set_font_array_28_palette(actor_address, index, 0);
    if (r_u32(actor_address + 0x6AC))
    {
        phase = r_u32(actor_address + 0x6A4);
        if ((sint32)phase >= 65)
            return phase << 1;
        level = 25 - (uint32)((sint32)(phase * 25) / 64);
        return set_font_array_28_palette(actor_address, 4, (level << 10) | (level << 5) | level);
    }
    flag = r_u32(actor_address + 0x6BC);
    if (!flag)
        return 0;
    state = r_u32(actor_address + 0x6B0);
    switch (state)
    {
    case 0:
    case 1:
    case 2:
        return set_font_array_28_palette(actor_address, 0, 0x6739);
    case 3:
    case 4:
        set_font_array_28_palette(actor_address, 1, 0x6739);
        return set_font_array_28_palette(actor_address, 2, 0x6739);
    case 5:
    case 6:
    case 7:
    case 8:
        return set_font_array_28_palette(actor_address, 3, 0x6739);
    case 9:
        return set_font_array_28_palette(actor_address, 4, 0x6739);
    case 10:
        return set_font_array_28_palette(actor_address, 5, 0x6739);
    default:
        return state << 2;
    }
}

uint32 change_act(uint32 actor_address)
{
    uint32 value;
    uint32 frame;
    uint32 ordering_address;
    uint32 phase;
    uint32 procedure;

    FUNCTION_MARKER(0x800C69A4, "change");
    if (r_u32(actor_address + 0x6AC))
    {
        value = r_u32(actor_address + 0x6A4);
        w_u32(actor_address + 0x6A4, value + 1);
    }
    change_update_text_palette(actor_address);
    frame = r_u32(0x800AE0A0);
    ordering_address = r_u32(0x800B4358 + (frame << 2));
    change_draw_text_records(actor_address, ordering_address);
    change_update_disc_state(actor_address);
    if (!r_u32(actor_address + 0x6BC))
    {
        if (r_s32(actor_address + 0x6A0) >= 160)
            w_u32(actor_address + 0x6BC, 1);
    }
    value = r_u32(actor_address + 0x6A0) + 1;
    phase = r_u32(actor_address + 0x6A4);
    w_u32(actor_address + 0x6A0, value);
    if ((sint32)phase < 72)
        return value;
    procedure = r_u32(actor_address + 0x24);
    gcl_exec_procedure(procedure, 0, NULL);
    return request_actor_destruction(actor_address);
}

uint32 change_destroy_actor(uint32 actor_address)
{
    uint32 index;
    uint32 buffer_address;
    uint32 rectangle_reference;

    FUNCTION_MARKER(0x800C6A70, "change");
    for (index = 0; index < 6; ++index)
    {
        buffer_address = read_record_word_28(actor_address + 0x28 + index * 44);
        rectangle_reference = r_u32(actor_address + 0x30 + index * 44);
        free_heap_block(2, buffer_address);
        release_font_rectangle(rectangle_reference);
    }
    return 0;
}

uint32 change_initialize_actor(uint32 actor_address, uint32 script_context)
{
    uint32 parameter;
    uint32 value;
    uint32 index;
    uint32 region_address;

    FUNCTION_MARKER(0x800C6AD0, "change");
    w_u32(actor_address + 0x20, 0x800B2D60);
    w_u32(actor_address + 0x690, 256);
    w_u32(0x800AE130, script_context);
    w_u32(actor_address + 0x68C, 832);
    w_u32(actor_address + 0x694, 832);
    w_u32(actor_address + 0x698, 275);
    if (gcl_get_option('e'))
    {
        parameter = gcl_next_parameter();
        value = gcl_parameter_to_int(parameter);
        w_u32(actor_address + 0x24, value);
    }
    else
    {
        w_u32(actor_address + 0x24, 0xFFFFFFFF);
    }
    region_address = actor_address;
    for (index = 0; index < 6; ++index)
    {
        parameter = gcl_next_parameter();
        value = gcl_parameter_to_string(parameter);
        w_u32(region_address + 0x214, value);
        w_u16(region_address + 0x218, 0);
        change_initialize_font_record(actor_address, index);
        region_address += 224;
    }
    for (index = 0; index < 6; ++index)
        change_update_text_record(actor_address, index);
    w_u32(actor_address + 0x6B4, 0);
    value = change_create_logo_actor(actor_address + 0x6B4);
    w_u32(actor_address + 0x69C, value);
    w_u32(actor_address + 0x6A0, 0);
    w_u32(actor_address + 0x6AC, 0);
    w_u32(actor_address + 0x6A4, 0);
    w_u32(actor_address + 0x6B0, 0);
    w_u32(actor_address + 0x6A8, 0);
    w_u32(actor_address + 0x6BC, 0);
    return 0;
}

uint32 change_create_actor(uint32 unused_argument, uint32 script_context)
{
    uint32 actor_address;
    uint32 flags;
    uint32 result;

    FUNCTION_MARKER(0x800C6BE8, "change");
    (void)unused_argument;
    flags = r_u32(0x800ADB44);
    w_u32(0x800ADB44, flags | 0x004A6000);
    actor_address = actor_new(1, 0x6C0);
    if (!actor_address)
        return 0;
    actor_set_named(actor_address, 0x800C69A4, 0x800C6A70, 0x800C79C8);
    result = change_initialize_actor(actor_address, script_context);
    if ((sint32)result < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

void change_initialize_logo_vectors(uint32 actor_address)
{
    uint32 previous_address;
    uint32 current_address;
    uint32 output_address;
    uint32 first;
    uint32 second;
    sint32 count;
    sint32 value;

    FUNCTION_MARKER(0x800C75B4, "change");
    previous_address = 0x800C59D2;
    count = r_s16(0x800C59D0);
    w_u16(0x1F800004, 0);
    output_address = actor_address + 0x14A8;
    current_address = 0x800C59D8;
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

uint32 change_create_logo_actor(uint32 signal_address)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800C76A8, "change");
    actor_address = actor_new(1, 0x1660);
    if (!actor_address)
        return 0;
    actor_set_named(actor_address, 0x800C740C, 0x800C75A0, 0x800C79D4);
    w_u16(actor_address + 0x20, 1);
    w_u16(actor_address + 0x22, 0);
    w_u16(actor_address + 0x24, 0);
    w_u32(actor_address + 0x1658, 0);
    w_u32(actor_address + 0x165C, signal_address);
    w_u32(0x8009FBB0, 3);
    function_80034b24(0xFF0000FE, 0);
    function_80034b24(0x01FFFF0B, 0);
    function_8003483c(0, 63, 15);
    change_initialize_logo_vectors(actor_address);
    return actor_address;
}



uint32 change_act_logo(uint32 actor_address)
{
    uint32 frame;
    uint32 ordering_address;
    uint32 value;
    uint32 signal_address;
    sint32 phase;
    sint32 color;
    sint32 status;

    FUNCTION_MARKER(0x800C740C, "change");
    w_u32(0x8009FBB0, 3);
    frame = r_u32(0x800AE0A0);
    phase = r_s16(actor_address + 0x22);
    ordering_address = r_u32(0x800B4358 + (frame << 2));
    if (phase < 256)
    {
        change_draw_logo(actor_address, ordering_address);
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
        change_draw_logo(actor_address, ordering_address);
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
    change_draw_logo(actor_address, ordering_address);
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

uint32 change_draw_logo(uint32 actor_address, uint32 ordering_address)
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

    FUNCTION_MARKER(0x800C6E20, "change");
    vector_address = actor_address + 0x14A8;
    count = r_s16(0x800C59D0);
    frame = r_u32(0x800AE0A0);
    previous_address = 0x800C59D2;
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
    current_address = 0x800C59D8;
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

/* Native ready-medium replacement retains the disc-two game transition */
void change_update_disc_state(uint32 actor_address)
{
    uint32 state;
    uint32 pressed;
    uint32 counter;

    state = r_u32(actor_address + 0x6B0);
    pressed = r_u16(r_u32(actor_address + 0x20) + 2);
    switch (state)
    {
    case 0:
    case 1:
    case 2:
    case 3:
        w_u32(actor_address + 0x6B0, 4);
        w_u32(actor_address + 0x6A8, 0);
        return;
    case 4:
        if (!r_u32(actor_address + 0x6BC) || !(pressed & 0x800))
            return;
        w_u32(actor_address + 0x6B0, 5);
        diagnostic_print(0x800C7848);
        function_8003483c(0, 63, 32);
        w_u32(actor_address + 0x6A8, 0);
        return;
    case 5:
    case 6:
    case 7:
    case 8:
        if (load_native_disc_resources(2) != 1)
        {
            diagnostic_print(0x800C7964);
            w_u32(actor_address + 0x6B0, 10);
            w_u32(actor_address + 0x6B8, 0);
            return;
        }
        diagnostic_print(0x800C7950);
        w_u32(actor_address + 0x6B0, 9);
        w_u32(0x800AF370, 1);
        return;
    case 9:
        w_u32(actor_address + 0x6AC, 1);
        w_u32(actor_address + 0x6B4, 1);
        diagnostic_print(0x800C797C);
        return;
    case 10:
        counter = r_u32(actor_address + 0x6B8);
        w_u32(actor_address + 0x6B8, counter + 1);
        diagnostic_print(0x800C7988);
        if (r_s32(actor_address + 0x6B8) >= 30)
            w_u32(actor_address + 0x6B0, 0);
        return;
    default:
        return;
    }
}
