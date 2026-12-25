#include "rank.h"

uint32 rank_initialize_font(uint32 actor_address, uint32 font_index)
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

    FUNCTION_MARKER(0x800C5B88, "rank");
    font_address = actor_address + font_index * 44 + 0x4B8;
    value = r_u32(actor_address + 0x5E4) + 20;
    if ((sint32)value >= 512)
    {
        w_u32(actor_address + 0x5E4, 256);
        w_u32(actor_address + 0x5E0, 960);
        value = r_u32(actor_address + 0x5E0);
        w_u32(actor_address + 0x5EC, 275);
        w_u32(actor_address + 0x5E8, value);
    }
    region_address = actor_address + font_index * 224;
    x = r_u32(actor_address + 0x5E0);
    y = r_u32(actor_address + 0x5E4);
    rectangle_words[0] = (uint16)x | ((uint32)(uint16)y << 16);
    rectangle_words[1] = 0x00140040;
    value = r_u32(actor_address + 0x5E0);
    w_u16(region_address + 0x5D8, value);
    value = r_u32(actor_address + 0x5E4);
    w_u16(region_address + 0x5DA, value);
    palette_x = r_u32(actor_address + 0x5E8);
    value = r_u32(actor_address + 0x5E4);
    palette_y = r_u32(actor_address + 0x5EC);
    w_u32(actor_address + 0x5E4, value + 20);
    rectangle_reference = retain_font_rectangle(rectangle_words);
    font_initialize(xport_guest_ref(font_address), rectangle_reference, palette_x, palette_y);
    value = r_u32(actor_address + 0x5E8);
    w_u16(region_address + 0x5DC, value);
    value = r_u32(actor_address + 0x5EC);
    w_u16(region_address + 0x5DE, value);
    value = r_u32(actor_address + 0x5EC);
    w_u32(actor_address + 0x5EC, value + 20);
    font_configure(xport_guest_ref(font_address), -1, -1, 0, 6, 2, 0);
    bytes = font_buffer_size(xport_guest_ref(font_address));
    buffer_address = allocate_heap_block(2, bytes);
    font_bind_buffer(xport_guest_ref(font_address), buffer_address);
    color = r_u32(0x800C5990 + font_index * 12);
    font_set_palette(xport_guest_ref(font_address), 0, color, 0);
    return font_upload_palette(xport_guest_ref(font_address));
}
#include "psx.h"

uint32 rank_draw_fading_results(uint32 actor_address)
{
    static const uint32 row_y[6][4] = {
        { 60, 57, 53, 47 },
        { 74, 68, 64, 58 },
        { 88, 79, 75, 69 },
        { 102, 90, 86, 80 },
        { 116, 101, 97, 91 },
        { 130, 112, 108, 102 }
    };
    static const uint32 time_x[8] = { 172, 181, 193, 199, 208, 220, 226, 235 };
    static const uint32 statistic_address[5] = { 0x800B75C8, 0x800B75C6, 0x800B75B4, 0x800B75B6, 0x800B75C4 };
    static const uint32 label_address[5] = { 0x800CC8BC, 0x800CC8CC, 0x800CC8D8, 0x800CC8E8, 0x800CC8FC };
    static const uint32 suffix_address[5] = { 0x800CC8C4, 0x800CC8C4, 0x800CC8C4, 0x800CC8F4, 0x800CC908 };
    static const uint32 difficulty_name[4] = { 0x800CC920, 0x800CC928, 0x800CC930, 0x800CC938 };
    uint32 phase;
    uint32 label_red;
    uint32 label_green;
    uint32 label_blue;
    uint32 digit_green;
    uint32 category;
    uint32 row;
    uint32 digit;
    uint32 count;
    uint32 item;
    uint32 rank;
    uint32 half_width;
    sint32 hours;
    sint32 minutes;
    sint32 seconds;
    sint32 value;
    sint32 difficulty;
    sint32 time_digits[8];
    sint32 digits[3];

    FUNCTION_MARKER(0x800C7F34, "rank");
    phase = r_u32(actor_address + 0x480);
    label_red = 82 - (uint32)((sint32)(phase * 82) / 32);
    label_green = 140 - (uint32)((sint32)(phase * 140) / 32);
    label_blue = 123 - (uint32)((sint32)(phase * 123) / 32);
    digit_green = 181 - (uint32)((sint32)(phase * 181) / 32);
    if ((sint32)phase >= 33)
        return 0;
    category = r_u32(actor_address + 0x498);
    if (category < 4)
        set_ui_text_position(164, row_y[0][category], 17);
    set_ui_text_color(label_red, label_green, label_blue);
    draw_ui_text(0x800CC8A8, NULL, 0);
    hours = r_s32(actor_address + 0x488);
    minutes = r_s32(actor_address + 0x48C);
    seconds = r_s32(actor_address + 0x490);
    if (hours >= 100)
    {
        hours = 99;
        minutes = 99;
        seconds = 99;
    }
    time_digits[0] = hours / 10;
    time_digits[1] = hours % 10;
    time_digits[2] = 0;
    time_digits[3] = minutes / 10;
    time_digits[4] = minutes % 10;
    time_digits[5] = 0;
    time_digits[6] = seconds / 10;
    time_digits[7] = seconds % 10;
    for (digit = 0; digit < 8; ++digit)
    {
        category = r_u32(actor_address + 0x498);
        if (category < 4)
            set_ui_text_position(time_x[digit], row_y[0][category], 16);
        set_ui_text_color(label_green, digit_green, digit_green);
        if (digit == 2 || digit == 5)
            draw_ui_text(0x800CC8B8, NULL, 0);
        else
            {
                uint32 text_arguments[1];
                text_arguments[0] = time_digits[digit];
                draw_ui_text(0x800CC8B4, text_arguments, 1);
            }
    }
    for (row = 0; row < 5; ++row)
    {
        category = r_u32(actor_address + 0x498);
        if (category < 4)
            set_ui_text_position(164, row_y[row + 1][category], 17);
        set_ui_text_color(label_red, label_green, label_blue);
        draw_ui_text(label_address[row], NULL, 0);
        value = r_s16(statistic_address[row]);
        if (value >= 1000)
            value = 999;
        digits[0] = value / 100;
        digits[1] = value % 100 / 10;
        digits[2] = value % 10;
        for (digit = 0; digit < 3; ++digit)
        {
            if (digit == 0 && !digits[0])
                continue;
            if (digit == 1 && !digits[0] && !digits[1])
                continue;
            category = r_u32(actor_address + 0x498);
            if (category < 4)
                set_ui_text_position(172 + digit * 9, row_y[row + 1][category], 16);
            set_ui_text_color(label_green, digit_green, digit_green);
            {
                uint32 text_arguments[1];
                text_arguments[0] = digits[digit];
                draw_ui_text(0x800CC8B4, text_arguments, 1);
            }
        }
        category = r_u32(actor_address + 0x498);
        if (category < 4)
            set_ui_text_position(214, row_y[row + 1][category], 16);
        set_ui_text_color(label_red, label_green, label_blue);
        draw_ui_text(suffix_address[row], NULL, 0);
    }
    count = r_u32(actor_address + 0x498);
    if (count == 1)
    {
        if (r_u32(actor_address + 0x49C))
        {
            set_ui_text_position(164, 46, 17);
            set_ui_text_color(label_red, label_green, label_blue);
            draw_ui_text(0x800CC910, NULL, 0);
            set_ui_text_position(172, 46, 16);
            set_ui_text_color(label_green, digit_green, digit_green);
            difficulty = r_s16(0x800B751A);
            if (difficulty >= 0 && difficulty <= 3)
                draw_ui_text(difficulty_name[difficulty], NULL, 0);
            goto footer;
        }
        item = r_u32(actor_address + 0x4A0);
        set_ui_text_position(164, 112, 17);
        set_ui_text_color(label_red, label_green, label_blue);
        draw_ui_text(0x800CC940, NULL, 0);
        set_ui_text_position(172, 112, 16);
        set_ui_text_color(label_green, digit_green, digit_green);
        draw_ui_text(item ? 0x800CC94C : 0x800CC954, NULL, 0);
    }
    else if (count == 2)
    {
        if (r_u32(actor_address + 0x49C))
        {
            set_ui_text_position(164, 42, 17);
            set_ui_text_color(label_red, label_green, label_blue);
            draw_ui_text(0x800CC910, NULL, 0);
            set_ui_text_position(172, 42, 16);
            set_ui_text_color(label_green, digit_green, digit_green);
            difficulty = r_s16(0x800B751A);
            if (difficulty >= 0 && difficulty <= 3)
                draw_ui_text(difficulty_name[difficulty], NULL, 0);
            item = r_u32(actor_address + 0x4A0);
            set_ui_text_position(164, 119, 17);
            set_ui_text_color(label_red, label_green, label_blue);
            draw_ui_text(0x800CC940, NULL, 0);
            set_ui_text_position(172, 119, 16);
            set_ui_text_color(label_green, digit_green, digit_green);
            draw_ui_text(item ? 0x800CC94C : 0x800CC954, NULL, 0);
        }
        else
        {
            set_ui_text_position(164, 108, 17);
            set_ui_text_color(label_red, label_green, label_blue);
            draw_ui_text(0x800CC95C, NULL, 0);
            set_ui_text_position(172, 108, 16);
            set_ui_text_color(label_green, digit_green, digit_green);
            draw_ui_text(0x800CC94C, NULL, 0);
            set_ui_text_position(172, 119, 16);
            set_ui_text_color(label_green, digit_green, digit_green);
            draw_ui_text(0x800CC954, NULL, 0);
        }
    }
    else if (count)
    {
        set_ui_text_position(164, 36, 17);
        set_ui_text_color(label_red, label_green, label_blue);
        draw_ui_text(0x800CC910, NULL, 0);
        set_ui_text_position(172, 36, 16);
        set_ui_text_color(label_green, digit_green, digit_green);
        difficulty = r_s16(0x800B751A);
        if (difficulty >= 0 && difficulty <= 3)
            draw_ui_text(difficulty_name[difficulty], NULL, 0);
        set_ui_text_position(164, 113, 17);
        set_ui_text_color(label_red, label_green, label_blue);
        draw_ui_text(0x800CC95C, NULL, 0);
        set_ui_text_position(172, 113, 16);
        set_ui_text_color(label_green, digit_green, digit_green);
        draw_ui_text(0x800CC94C, NULL, 0);
        set_ui_text_position(172, 124, 16);
        set_ui_text_color(label_green, digit_green, digit_green);
        draw_ui_text(0x800CC954, NULL, 0);
    }
footer:
    rank = r_u32(actor_address + 0x494);
    half_width = r_u8(0x800C5994 + rank);
    set_ui_text_position(115 - half_width, 143, 16);
    set_ui_text_color(label_red, label_green, label_blue);
    draw_ui_text(0x800CC96C, NULL, 0);
    set_ui_text_position(107, 163, 16);
    set_ui_text_color(label_red, label_green, label_blue);
    return draw_ui_text(0x800CC978, NULL, 0);
}

uint32 rank_draw_results(uint32 actor_address)
{
    static const uint32 row_y[6][4] = {
        { 60, 57, 53, 47 },
        { 74, 68, 64, 58 },
        { 88, 79, 75, 69 },
        { 102, 90, 86, 80 },
        { 116, 101, 97, 91 },
        { 130, 112, 108, 102 }
    };
    static const uint32 time_x[8] = { 172, 181, 193, 199, 208, 220, 226, 235 };
    static const uint32 statistic_address[5] = { 0x800B75C8, 0x800B75C6, 0x800B75B4, 0x800B75B6, 0x800B75C4 };
    static const uint32 label_address[5] = { 0x800CC8BC, 0x800CC8CC, 0x800CC8D8, 0x800CC8E8, 0x800CC8FC };
    static const uint32 suffix_address[5] = { 0x800CC8C4, 0x800CC8C4, 0x800CC8C4, 0x800CC8F4, 0x800CC908 };
    static const uint32 difficulty_name[4] = { 0x800CC920, 0x800CC928, 0x800CC930, 0x800CC938 };
    uint32 category;
    uint32 row;
    uint32 digit;
    uint32 count;
    uint32 item;
    uint32 rank;
    uint32 half_width;
    sint32 hours;
    sint32 minutes;
    sint32 seconds;
    sint32 value;
    sint32 difficulty;
    sint32 time_digits[8];
    sint32 digits[3];

    FUNCTION_MARKER(0x800C6234, "rank");
    category = r_u32(actor_address + 0x498);
    if (category < 4)
        set_ui_text_position(164, row_y[0][category], 17);
    set_ui_text_color(82, 140, 123);
    draw_ui_text(0x800CC8A8, NULL, 0);
    hours = r_s32(actor_address + 0x488);
    minutes = r_s32(actor_address + 0x48C);
    seconds = r_s32(actor_address + 0x490);
    if (hours >= 100)
    {
        hours = 99;
        minutes = 99;
        seconds = 99;
    }
    time_digits[0] = hours / 10;
    time_digits[1] = hours % 10;
    time_digits[2] = 0;
    time_digits[3] = minutes / 10;
    time_digits[4] = minutes % 10;
    time_digits[5] = 0;
    time_digits[6] = seconds / 10;
    time_digits[7] = seconds % 10;
    for (digit = 0; digit < 8; ++digit)
    {
        category = r_u32(actor_address + 0x498);
        if (category < 4)
            set_ui_text_position(time_x[digit], row_y[0][category], 16);
        set_ui_text_color(140, 181, 181);
        if (digit == 2 || digit == 5)
            draw_ui_text(0x800CC8B8, NULL, 0);
        else
            {
                uint32 text_arguments[1];
                text_arguments[0] = time_digits[digit];
                draw_ui_text(0x800CC8B4, text_arguments, 1);
            }
    }
    for (row = 0; row < 5; ++row)
    {
        category = r_u32(actor_address + 0x498);
        if (category < 4)
            set_ui_text_position(164, row_y[row + 1][category], 17);
        set_ui_text_color(82, 140, 123);
        draw_ui_text(label_address[row], NULL, 0);
        value = r_s16(statistic_address[row]);
        if (value >= 1000)
            value = 999;
        digits[0] = value / 100;
        digits[1] = value % 100 / 10;
        digits[2] = value % 10;
        for (digit = 0; digit < 3; ++digit)
        {
            if (digit == 0 && !digits[0])
                continue;
            if (digit == 1 && !digits[0] && !digits[1])
                continue;
            category = r_u32(actor_address + 0x498);
            if (category < 4)
                set_ui_text_position(172 + digit * 9, row_y[row + 1][category], 16);
            set_ui_text_color(140, 181, 181);
            {
                uint32 text_arguments[1];
                text_arguments[0] = digits[digit];
                draw_ui_text(0x800CC8B4, text_arguments, 1);
            }
        }
        category = r_u32(actor_address + 0x498);
        if (category < 4)
            set_ui_text_position(214, row_y[row + 1][category], 16);
        set_ui_text_color(82, 140, 123);
        draw_ui_text(suffix_address[row], NULL, 0);
    }
    count = r_u32(actor_address + 0x498);
    if (count == 1)
    {
        if (r_u32(actor_address + 0x49C))
        {
            set_ui_text_position(164, 46, 17);
            set_ui_text_color(82, 140, 123);
            draw_ui_text(0x800CC910, NULL, 0);
            set_ui_text_position(172, 46, 16);
            set_ui_text_color(140, 181, 181);
            difficulty = r_s16(0x800B751A);
            if (difficulty >= 0 && difficulty <= 3)
                draw_ui_text(difficulty_name[difficulty], NULL, 0);
            goto footer;
        }
        item = r_u32(actor_address + 0x4A0);
        set_ui_text_position(164, 112, 17);
        set_ui_text_color(82, 140, 123);
        draw_ui_text(0x800CC940, NULL, 0);
        set_ui_text_position(172, 112, 16);
        set_ui_text_color(140, 181, 181);
        draw_ui_text(item ? 0x800CC94C : 0x800CC954, NULL, 0);
    }
    else if (count == 2)
    {
        if (r_u32(actor_address + 0x49C))
        {
            set_ui_text_position(164, 42, 17);
            set_ui_text_color(82, 140, 123);
            draw_ui_text(0x800CC910, NULL, 0);
            set_ui_text_position(172, 42, 16);
            set_ui_text_color(140, 181, 181);
            difficulty = r_s16(0x800B751A);
            if (difficulty >= 0 && difficulty <= 3)
                draw_ui_text(difficulty_name[difficulty], NULL, 0);
            item = r_u32(actor_address + 0x4A0);
            set_ui_text_position(164, 119, 17);
            set_ui_text_color(82, 140, 123);
            draw_ui_text(0x800CC940, NULL, 0);
            set_ui_text_position(172, 119, 16);
            set_ui_text_color(140, 181, 181);
            draw_ui_text(item ? 0x800CC94C : 0x800CC954, NULL, 0);
        }
        else
        {
            set_ui_text_position(164, 108, 17);
            set_ui_text_color(82, 140, 123);
            draw_ui_text(0x800CC95C, NULL, 0);
            set_ui_text_position(172, 108, 16);
            set_ui_text_color(140, 181, 181);
            draw_ui_text(0x800CC94C, NULL, 0);
            set_ui_text_position(172, 119, 16);
            set_ui_text_color(140, 181, 181);
            draw_ui_text(0x800CC954, NULL, 0);
        }
    }
    else if (count)
    {
        set_ui_text_position(164, 36, 17);
        set_ui_text_color(82, 140, 123);
        draw_ui_text(0x800CC910, NULL, 0);
        set_ui_text_position(172, 36, 16);
        set_ui_text_color(140, 181, 181);
        difficulty = r_s16(0x800B751A);
        if (difficulty >= 0 && difficulty <= 3)
            draw_ui_text(difficulty_name[difficulty], NULL, 0);
        set_ui_text_position(164, 113, 17);
        set_ui_text_color(82, 140, 123);
        draw_ui_text(0x800CC95C, NULL, 0);
        set_ui_text_position(172, 113, 16);
        set_ui_text_color(140, 181, 181);
        draw_ui_text(0x800CC94C, NULL, 0);
        set_ui_text_position(172, 124, 16);
        set_ui_text_color(140, 181, 181);
        draw_ui_text(0x800CC954, NULL, 0);
    }
footer:
    rank = r_u32(actor_address + 0x494);
    half_width = r_u8(0x800C5994 + rank);
    set_ui_text_position(115 - half_width, 143, 16);
    set_ui_text_color(82, 140, 123);
    draw_ui_text(0x800CC96C, NULL, 0);
    set_ui_text_position(107, 163, 16);
    set_ui_text_color(82, 140, 123);
    return draw_ui_text(0x800CC978, NULL, 0);
}

sint32 rank_initialize_actor(uint32 actor_address, uint32 context_address)
{
    uint32 primitive_address;
    uint32 value;
    uint32 texture;
    uint32 text_address;
    uint32 index;
    sint32 time_part;

    FUNCTION_MARKER(0x800CBDA8, "rank");
    w_u32(0x800AE130, context_address);
    w_u32(actor_address + 0x5E0, 0x380);
    w_u32(actor_address + 0x5E8, 0x380);
    w_u32(actor_address + 0x5E4, 0x100);
    w_u32(actor_address + 0x5EC, 0x113);
    primitive_address = graphics_new_primitive(0x812, 16, 0, 0, 0);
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
    texture = string_code(0x800CCA5C);
    rank_initialize_textured_quad(actor_address, texture, actor_address + 0x2C, (uint32)-160, (uint32)-112, 0, 112, 0, 0);
    w_u32(actor_address + 0x41C, 0);
    texture = string_code(0x800CCA64);
    rank_initialize_textured_quad(actor_address, texture, actor_address + 0x54, 0, (uint32)-112, 160, 112, 0, 0);
    w_u32(actor_address + 0x420, 0);
    texture = string_code(0x800CCA6C);
    rank_initialize_textured_quad(actor_address, texture, actor_address + 0x7C, (uint32)-34, (uint32)-94, 34, (uint32)-82, 1, 0);
    w_u8(actor_address + 0x80, 46);
    w_u8(actor_address + 0x81, 72);
    w_u8(actor_address + 0x82, 61);
    w_u32(actor_address + 0x424, 0);
    texture = string_code(0x800CCA6C);
    rank_initialize_textured_quad(actor_address, texture, actor_address + 0xA4, (uint32)-34, (uint32)-94, 34, (uint32)-82, 1, 0);
    w_u8(actor_address + 0xA8, 46);
    w_u8(actor_address + 0xA9, 72);
    w_u8(actor_address + 0xAA, 61);
    w_u32(actor_address + 0x428, 0);
    texture = string_code(0x800CCA78);
    rank_initialize_textured_quad(actor_address, texture, actor_address + 0xCC, 125, (uint32)-57, 129, 13, 0, 1);
    w_u8(actor_address + 0xD0, 82);
    w_u8(actor_address + 0xD1, 140);
    w_u8(actor_address + 0xD2, 123);
    w_u32(actor_address + 0x42C, 0);
    texture = string_code(0x800CCA78);
    rank_initialize_textured_quad(actor_address, texture, actor_address + 0xF4, (uint32)-125, (uint32)-57, (uint32)-121, 13, 0, 1);
    w_u8(actor_address + 0xF8, 82);
    w_u8(actor_address + 0xF9, 140);
    w_u8(actor_address + 0xFA, 123);
    w_u32(actor_address + 0x430, 0);
    texture = string_code(0x800CCA84);
    rank_initialize_textured_quad(actor_address, texture, actor_address + 0x11C, 8, (uint32)-52, 90, (uint32)-51, 0, 2);
    w_u8(actor_address + 0x120, 140);
    w_u8(actor_address + 0x121, 181);
    w_u8(actor_address + 0x122, 181);
    w_u32(actor_address + 0x434, 0);
    texture = string_code(0x800CCA84);
    rank_initialize_textured_quad(actor_address, texture, actor_address + 0x144, 8, (uint32)-38, 44, (uint32)-37, 0, 2);
    w_u8(actor_address + 0x148, 140);
    w_u8(actor_address + 0x149, 181);
    w_u8(actor_address + 0x14A, 181);
    w_u32(actor_address + 0x438, 0);
    texture = string_code(0x800CCA84);
    rank_initialize_textured_quad(actor_address, texture, actor_address + 0x16C, 8, (uint32)-24, 44, (uint32)-23, 0, 2);
    w_u8(actor_address + 0x170, 140);
    w_u8(actor_address + 0x171, 181);
    w_u8(actor_address + 0x172, 181);
    w_u32(actor_address + 0x43C, 0);
    texture = string_code(0x800CCA84);
    rank_initialize_textured_quad(actor_address, texture, actor_address + 0x194, 8, (uint32)-10, 44, (uint32)-9, 0, 2);
    w_u8(actor_address + 0x198, 140);
    w_u8(actor_address + 0x199, 181);
    w_u8(actor_address + 0x19A, 181);
    w_u32(actor_address + 0x440, 0);
    texture = string_code(0x800CCA84);
    rank_initialize_textured_quad(actor_address, texture, actor_address + 0x1BC, 8, 4, 44, 5, 0, 2);
    w_u8(actor_address + 0x1C0, 140);
    w_u8(actor_address + 0x1C1, 181);
    w_u8(actor_address + 0x1C2, 181);
    w_u32(actor_address + 0x444, 0);
    texture = string_code(0x800CCA84);
    rank_initialize_textured_quad(actor_address, texture, actor_address + 0x1E4, 8, 18, 44, 19, 0, 2);
    w_u8(actor_address + 0x1E8, 140);
    w_u8(actor_address + 0x1E9, 181);
    w_u8(actor_address + 0x1EA, 181);
    w_u32(actor_address + 0x448, 0);
    texture = string_code(0x800CCA90);
    rank_initialize_textured_quad(actor_address, texture, actor_address + 0x20C, (uint32)-22, 34, 22, 42, 0, 0);
    w_u8(actor_address + 0x210, 165);
    w_u8(actor_address + 0x211, 74);
    w_u8(actor_address + 0x212, 74);
    w_u32(actor_address + 0x44C, 0);
    texture = string_code(0x800CCA9C);
    rank_initialize_textured_quad(actor_address, texture, actor_address + 0x234, (uint32)-22, 33, 22, 42, 0, 0);
    w_u8(actor_address + 0x238, 74);
    w_u8(actor_address + 0x239, 107);
    w_u8(actor_address + 0x23A, 148);
    w_u32(actor_address + 0x450, 0);
    texture = string_code(0x800CCAAC);
    rank_initialize_textured_quad(actor_address, texture, actor_address + 0x25C, (uint32)-22, 33, 22, 42, 0, 0);
    w_u8(actor_address + 0x260, 74);
    w_u8(actor_address + 0x261, 107);
    w_u8(actor_address + 0x262, 148);
    w_u32(actor_address + 0x454, 0);
    texture = string_code(0x800CCAC0);
    rank_initialize_textured_quad(actor_address, texture, actor_address + 0x284, (uint32)-22, 33, 22, 42, 0, 0);
    w_u8(actor_address + 0x288, 74);
    w_u8(actor_address + 0x289, 107);
    w_u8(actor_address + 0x28A, 148);
    w_u32(actor_address + 0x458, 0);
    texture = string_code(0x800CCAD0);
    rank_initialize_textured_quad(actor_address, texture, actor_address + 0x2AC, 0, 0, 0, 0, 1, 0);
    w_u32(actor_address + 0x45C, 0);
    texture = string_code(0x800CCAD8);
    rank_initialize_textured_quad(actor_address, texture, actor_address + 0x2D4, 0, 0, 0, 0, 1, 0);
    w_u32(actor_address + 0x460, 0);
    texture = string_code(0x800CCAE0);
    rank_initialize_textured_quad(actor_address, texture, actor_address + 0x2FC, 0, 0, 0, 0, 1, 0);
    w_u32(actor_address + 0x464, 0);
    texture = string_code(0x800CCAE8);
    rank_initialize_textured_quad(actor_address, texture, actor_address + 0x324, 0, 0, 0, 0, 1, 0);
    w_u32(actor_address + 0x468, 0);
    texture = string_code(0x800CCAF0);
    rank_initialize_textured_quad(actor_address, texture, actor_address + 0x34C, 0, 0, 0, 0, 1, 2);
    w_u32(actor_address + 0x46C, 0);
    texture = string_code(0x800CCAF8);
    rank_initialize_textured_quad(actor_address, texture, actor_address + 0x374, 0, 0, 0, 0, 1, 2);
    w_u32(actor_address + 0x470, 0);
    texture = string_code(0x800CCB00);
    rank_initialize_textured_quad(actor_address, texture, actor_address + 0x39C, 0, 0, 0, 0, 1, 1);
    w_u32(actor_address + 0x474, 0);
    texture = string_code(0x800CCB08);
    rank_initialize_textured_quad(actor_address, texture, actor_address + 0x3C4, 0, 0, 0, 0, 1, 1);
    w_u32(actor_address + 0x478, 0);
    texture = string_code(0x800CCB10);
    rank_initialize_textured_quad(actor_address, texture, actor_address + 0x3EC, 0, 0, 0, 0, 1, 3);
    w_u32(actor_address + 0x47C, 0);
    w_u32(actor_address + 0x20, 0x800B2D60);
    if (gcl_get_option(120))
    {
        value = gcl_next_parameter();
        value = gcl_parameter_to_int(value);
    }
    else
        value = 0;
    w_u32(actor_address + 0x5F8, value);
    if (gcl_get_option(101))
    {
        value = gcl_next_parameter();
        value = gcl_parameter_to_int(value);
    }
    else
        value = 0xFFFFFFFF;
    w_u32(actor_address + 0x414, value);
    if (gcl_get_option(116))
    {
        value = gcl_next_parameter();
        value = gcl_parameter_to_int(value);
    }
    else
        value = 0xFFFFFFFF;
    w_u32(actor_address + 0x418, value);
    value = gcl_next_parameter();
    text_address = gcl_parameter_to_string(value);
    w_u32(actor_address + 0x5C8, text_address);
    w_u16(actor_address + 0x5CC, 0);
    rank_initialize_font(actor_address, 0);
    rank_update_text_record(actor_address, 0);
    rank_set_font_palette(actor_address, 0, 0);
    value = r_u32(actor_address + 0x5F8);
    if (!value)
    {
        w_u32(actor_address + 0x480, 0);
        w_u32(actor_address + 0x484, 0);
        value = (uint32)r_s16(0x800B75CE);
        w_u32(actor_address + 0x488, value);
        time_part = r_s16(0x800B75D0) / 60;
        w_u32(actor_address + 0x48C, (uint32)time_part);
        time_part = r_s16(0x800B75D0);
        w_u32(actor_address + 0x498, 0);
        w_u32(actor_address + 0x49C, 0);
        w_u32(actor_address + 0x4A0, 0);
        w_u32(actor_address + 0x4A4, 0);
        w_u32(actor_address + 0x4A8, 0);
        w_u32(actor_address + 0x4AC, 0);
        w_u32(actor_address + 0x4B0, 0);
        w_u32(actor_address + 0x4B4, 0);
        w_u32(actor_address + 0x5F4, 0);
        w_u32(actor_address + 0x490, (uint32)(time_part % 60));
        rank_calculate_result(actor_address);
    }
    else if (value == 1)
    {
        for (index = 0; index < 16; ++index)
            w_u32(actor_address + 0x458 - index * 4, 0);
        rank_set_font_palette(actor_address, 0, 0);
        w_u32(actor_address + 0x484, 3);
        w_u32(actor_address + 0x5F0, 0);
        w_u32(actor_address + 0x5F4, 0);
    }
    return 0;
}

uint32 rank_calculate_result(uint32 actor_address)
{
    sint32 time_part;
    sint32 metric_b6;
    sint32 metric_ce;
    sint32 metric_c8;
    sint32 metric_c6;
    sint32 metric_b4;
    sint32 metric_c4;
    sint32 ratio;
    sint32 difficulty;
    sint32 special;
    uint32 base;
    uint32 value;
    uint32 texture;
    uint32 half_width;
    uint32 first;
    uint32 second;
    uint32 third;

    FUNCTION_MARKER(0x800C9DA4, "rank");
    time_part = r_s16(0x800B75D0) / 60;
    metric_b6 = r_s16(0x800B75B6);
    metric_ce = r_s16(0x800B75CE);
    metric_c8 = r_s16(0x800B75C8);
    metric_c6 = r_s16(0x800B75C6);
    metric_b4 = r_s16(0x800B75B4);
    metric_c4 = r_s16(0x800B75C4);
    ratio = metric_b6 > 25 ? metric_b4 * 10 / (metric_b6 - 25) : 1000;
    if (!metric_c6 && metric_b4 < 5 && metric_b6 < 26 && metric_c4 < 2 && metric_ce < 3)
        base = 0;
    else if (metric_ce < 2 || (metric_ce == 2 && time_part < 30))
        base = 4;
    else if (metric_b6 >= 250)
        base = 8;
    else if (metric_ce >= 18 && metric_c4 >= 130 && metric_c8 >= 80)
        base = 24;
    else if (metric_c4 >= 130)
        base = 12;
    else if (metric_c8 >= 80)
        base = 16;
    else if (metric_ce >= 18)
        base = 20;
    else if (metric_b4 < 31)
        base = ratio < 9 ? 28 : ratio < 17 ? 36 : 40;
    else if (metric_b4 < 56)
        base = ratio < 5 ? 32 : ratio < 21 ? 36 : 44;
    else
        base = ratio < 9 ? 32 : ratio < 17 ? 36 : 44;
    difficulty = r_s16(0x800B751A);
    if (difficulty >= 0 && difficulty <= 3)
        w_u32(actor_address + 0x494, base + (uint32)difficulty);
    value = r_u32(actor_address + 0x494);
    diagnostic_print(0x800CC994, value);
    value = r_u32(actor_address + 0x494);
    if (value == 3)
    {
        texture = string_code(0x800CC9A8);
        set_quad_texture(texture, actor_address + 0x2C);
        texture = string_code(0x800CC9B4);
        set_quad_texture(texture, actor_address + 0x54);
    }
    value = r_u32(actor_address + 0x494);
    half_width = r_u8(0x800C5994 + value);
    w_u16(actor_address + 0x216, 30);
    w_u16(actor_address + 0x21E, 30);
    w_u16(actor_address + 0x226, 38);
    w_u16(actor_address + 0x22E, 38);
    w_u16(actor_address + 0x214, 40 - half_width);
    w_u16(actor_address + 0x21C, 40 + half_width);
    w_u16(actor_address + 0x224, 40 - half_width);
    w_u16(actor_address + 0x22C, 40 + half_width);
    value = r_u32(actor_address + 0x494);
    texture = r_u32(0x800C59C4 + value * 4);
    set_quad_texture(texture, actor_address + 0x20C);
    value = r_u32(actor_address + 0x498);
    w_u32(actor_address + 0x49C, 1);
    w_u32(actor_address + 0x498, value + 1);
    if (r_s16(0x800B7576) > 0)
    {
        value = r_u32(actor_address + 0x498);
        w_u32(actor_address + 0x4A0, 1);
        w_u32(actor_address + 0x498, value + 1);
    }
    if (r_s16(0x800B7578) > 0)
    {
        value = r_u32(actor_address + 0x498);
        w_u32(actor_address + 0x4A4, 1);
        w_u32(actor_address + 0x498, value + 1);
    }
    value = r_u32(actor_address + 0x498);
    diagnostic_print(0x800CC9C0, value);
    first = r_u32(actor_address + 0x49C);
    second = r_u32(actor_address + 0x4A0);
    third = r_u32(actor_address + 0x4A4);
    diagnostic_print(0x800CC9CC, first, second, third);
    if (r_s16(0x800B757A) >= 0)
    {
        value = r_u32(actor_address + 0x4A8);
        w_u32(actor_address + 0x4AC, 1);
        w_u32(actor_address + 0x4A8, value + 1);
    }
    special = r_s16(0x800B751E);
    if (special == 2 || special >= 3)
    {
        value = r_u32(actor_address + 0x4A8);
        w_u32(actor_address + 0x4B0, 1);
        w_u32(actor_address + 0x4A8, value + 1);
    }
    special = r_s16(0x800B751E);
    if (special == 1 || special >= 3)
    {
        value = r_u32(actor_address + 0x4A8);
        w_u32(actor_address + 0x4B4, 1);
        w_u32(actor_address + 0x4A8, value + 1);
    }
    value = r_u32(actor_address + 0x4A8);
    diagnostic_print(0x800CC9EC, value);
    first = r_u32(actor_address + 0x4AC);
    second = r_u32(actor_address + 0x4B0);
    third = r_u32(actor_address + 0x4B4);
    return diagnostic_print(0x800CC9FC, first, second, third);
}

uint32 rank_animate_intro(uint32 actor_address)
{
    uint32 phase;
    uint32 position;
    uint32 color;
    uint32 category;
    uint32 top;
    uint32 bottom;
    uint32 index;
    uint32 half_width;
    uint32 flags;
    uint32 first;

    FUNCTION_MARKER(0x800CAA24, "rank");
    phase = r_u32(actor_address + 0x480);
    if ((sint32)phase < 9)
    {
        position = phase * 30;
        w_u16(actor_address + 0x84, 206 - position);
        w_u16(actor_address + 0x94, 206 - position);
        w_u32(actor_address + 0x424, 0x300);
        w_u32(actor_address + 0x428, 0x300);
        w_u16(actor_address + 0x86, (uint32)-17);
        w_u16(actor_address + 0x8E, (uint32)-17);
        w_u16(actor_address + 0xAE, (uint32)-17);
        w_u16(actor_address + 0xB6, (uint32)-17);
        w_u16(actor_address + 0x8C, 274 - position);
        w_u16(actor_address + 0x96, (uint32)-5);
        w_u16(actor_address + 0x9C, 274 - position);
        w_u16(actor_address + 0x9E, (uint32)-5);
        w_u16(actor_address + 0xAC, position - 274);
        w_u16(actor_address + 0xB4, position - 206);
        w_u16(actor_address + 0xBC, position - 274);
        w_u16(actor_address + 0xBE, (uint32)-5);
        w_u16(actor_address + 0xC4, position - 206);
        w_u16(actor_address + 0xC6, (uint32)-5);
        if (phase == 1)
            return function_8003483c(0, 63, 125);
        return 1;
    }
    if ((sint32)phase < 13)
        return 1;
    if ((sint32)phase < 29)
    {
        if ((sint32)phase < 17)
            color = (uint32)((sint32)((phase - 12) * 255) / 4);
        else if ((sint32)phase < 25)
            color = 255;
        else
            color = 255 - (uint32)((sint32)((phase - 24) * 255) / 4);
        return rank_layout_panel(actor_address, (uint32)-34, (uint32)-17, 68, 12, color, 0);
    }
    if ((sint32)phase < 33)
    {
        top = (uint32)-17 - (phase - 28) * 20;
        bottom = top + 12;
        w_u16(actor_address + 0x86, top);
        w_u16(actor_address + 0x8E, top);
        w_u16(actor_address + 0x84, (uint32)-34);
        w_u16(actor_address + 0x8C, 34);
        w_u16(actor_address + 0x94, (uint32)-34);
        w_u16(actor_address + 0x96, bottom);
        w_u16(actor_address + 0x9C, 34);
        w_u16(actor_address + 0x9E, bottom);
        w_u16(actor_address + 0xAC, (uint32)-34);
        w_u16(actor_address + 0xAE, top);
        w_u16(actor_address + 0xB4, 34);
        w_u16(actor_address + 0xB6, top);
        w_u16(actor_address + 0xBC, (uint32)-34);
        w_u16(actor_address + 0xBE, bottom);
        w_u16(actor_address + 0xC4, 34);
        w_u16(actor_address + 0xC6, bottom);
        return bottom;
    }
    if ((sint32)phase < 43)
    {
        w_u32(actor_address + 0x41C, 0x300);
        w_u32(actor_address + 0x420, 0x300);
        w_u32(actor_address + 0x424, 0x100);
        w_u32(actor_address + 0x428, 0x100);
        w_u16(actor_address + 0x34, (uint32)-160);
        w_u16(actor_address + 0x44, (uint32)-160);
        w_u16(actor_address + 0x36, (uint32)-112);
        w_u16(actor_address + 0x3C, 0);
        w_u16(actor_address + 0x3E, (uint32)-112);
        w_u16(actor_address + 0x46, 112);
        w_u16(actor_address + 0x4C, 0);
        w_u16(actor_address + 0x4E, 112);
        w_u16(actor_address + 0x5C, 0);
        w_u16(actor_address + 0x5E, (uint32)-112);
        w_u16(actor_address + 0x64, 160);
        w_u16(actor_address + 0x66, (uint32)-112);
        w_u16(actor_address + 0x6C, 0);
        w_u16(actor_address + 0x6E, 112);
        w_u16(actor_address + 0x74, 160);
        w_u16(actor_address + 0x76, 112);
        color = (uint32)((sint32)((phase - 32) * 64) / 10);
        w_u8(actor_address + 0x30, color);
        w_u8(actor_address + 0x31, color);
        w_u8(actor_address + 0x32, color);
        w_u8(actor_address + 0x58, color);
        w_u8(actor_address + 0x59, color);
        w_u8(actor_address + 0x5A, color);
        return color;
    }
    category = r_u32(actor_address + 0x498);
    w_u32(actor_address + 0x484, 1);
    w_u32(actor_address + 0x42C, 0x100);
    w_u32(actor_address + 0x430, 0x100);
    if (category < 4)
    {
        top = category == 3 ? (uint32)-73 : category == 2 ? (uint32)-67 : (uint32)-63;
        bottom = category == 0 ? 8 : category == 1 ? 5 : category == 2 ? 12 : 16;
        w_u16(actor_address + 0xD4, 125);
        w_u16(actor_address + 0xE4, 125);
        w_u16(actor_address + 0xDC, 129);
        w_u16(actor_address + 0xEC, 129);
        w_u16(actor_address + 0xD6, top);
        w_u16(actor_address + 0xDE, top);
        w_u16(actor_address + 0xE6, bottom);
        w_u16(actor_address + 0xEE, bottom);
        w_u16(actor_address + 0xFC, (uint32)-125);
        w_u16(actor_address + 0xFE, top);
        w_u16(actor_address + 0x104, (uint32)-121);
        w_u16(actor_address + 0x106, top);
        w_u16(actor_address + 0x10C, (uint32)-125);
        w_u16(actor_address + 0x10E, bottom);
        w_u16(actor_address + 0x114, (uint32)-121);
        w_u16(actor_address + 0x116, bottom);
    }
    index = r_u32(actor_address + 0x494);
    w_u32(actor_address + 0x44C, 0x100);
    half_width = r_u8(0x800C5994 + index);
    w_u16(actor_address + 0x216, 30);
    w_u16(actor_address + 0x21E, 30);
    w_u16(actor_address + 0x226, 38);
    w_u16(actor_address + 0x22E, 38);
    w_u16(actor_address + 0x214, 40 - half_width);
    w_u16(actor_address + 0x21C, 40 + half_width);
    w_u16(actor_address + 0x224, 40 - half_width);
    w_u16(actor_address + 0x22C, 40 + half_width);
    flags = r_u32(actor_address + 0x4A8);
    if (flags == 1)
    {
        if (r_u32(actor_address + 0x4AC) == 1)
        {
            w_u32(actor_address + 0x450, 0x100);
            w_u16(actor_address + 0x23E, 65);
            w_u16(actor_address + 0x246, 65);
            w_u16(actor_address + 0x23C, (uint32)-34);
            w_u16(actor_address + 0x244, 34);
            w_u16(actor_address + 0x24C, (uint32)-34);
            w_u16(actor_address + 0x24E, 74);
            w_u16(actor_address + 0x254, 34);
            w_u16(actor_address + 0x256, 74);
            return 74;
        }
        if (r_u32(actor_address + 0x4B0) == 1)
        {
            w_u32(actor_address + 0x454, 0x100);
            w_u16(actor_address + 0x264, (uint32)-38);
            w_u16(actor_address + 0x274, (uint32)-38);
            w_u16(actor_address + 0x266, 65);
            w_u16(actor_address + 0x26C, 38);
            w_u16(actor_address + 0x26E, 65);
            w_u16(actor_address + 0x276, 74);
            w_u16(actor_address + 0x27C, 38);
            w_u16(actor_address + 0x27E, 74);
            return 74;
        }
        if (r_u32(actor_address + 0x4B4) != 1)
            return (uint32)-38;
        w_u32(actor_address + 0x458, 0x100);
        w_u16(actor_address + 0x28C, (uint32)-38);
        w_u16(actor_address + 0x29C, (uint32)-38);
        w_u16(actor_address + 0x28E, 65);
        w_u16(actor_address + 0x294, 38);
        w_u16(actor_address + 0x296, 65);
        w_u16(actor_address + 0x29E, 74);
        w_u16(actor_address + 0x2A4, 38);
        w_u16(actor_address + 0x2A6, 74);
        return 74;
    }
    if (flags == 2)
    {
        first = 0;
        if (r_u32(actor_address + 0x4AC) == 1)
        {
            first = 1;
            w_u32(actor_address + 0x450, 0x100);
            w_u16(actor_address + 0x23E, 65);
            w_u16(actor_address + 0x246, 65);
            w_u16(actor_address + 0x23C, (uint32)-34);
            w_u16(actor_address + 0x244, 34);
            w_u16(actor_address + 0x24C, (uint32)-34);
            w_u16(actor_address + 0x24E, 74);
            w_u16(actor_address + 0x254, 34);
            w_u16(actor_address + 0x256, 74);
        }
        if (r_u32(actor_address + 0x4B0) == 1)
        {
            w_u32(actor_address + 0x454, 0x100);
            top = first ? 77 : 65;
            bottom = first ? 86 : 74;
            w_u16(actor_address + 0x264, (uint32)-38);
            w_u16(actor_address + 0x274, (uint32)-38);
            w_u16(actor_address + 0x266, top);
            w_u16(actor_address + 0x26C, 38);
            w_u16(actor_address + 0x26E, top);
            w_u16(actor_address + 0x276, bottom);
            w_u16(actor_address + 0x27C, 38);
            w_u16(actor_address + 0x27E, bottom);
        }
        if (r_u32(actor_address + 0x4B4) != 1)
            return 0x100;
        w_u32(actor_address + 0x458, 0x100);
        w_u16(actor_address + 0x28E, 77);
        w_u16(actor_address + 0x296, 77);
        w_u16(actor_address + 0x28C, (uint32)-38);
        w_u16(actor_address + 0x294, 38);
        w_u16(actor_address + 0x29C, (uint32)-38);
        w_u16(actor_address + 0x29E, 86);
        w_u16(actor_address + 0x2A4, 38);
        w_u16(actor_address + 0x2A6, 86);
        return 86;
    }
    w_u32(actor_address + 0x450, 0x100);
    w_u32(actor_address + 0x454, 0x100);
    w_u32(actor_address + 0x458, 0x100);
    w_u16(actor_address + 0x23E, 65);
    w_u16(actor_address + 0x246, 65);
    w_u16(actor_address + 0x244, 34);
    w_u16(actor_address + 0x254, 34);
    w_u16(actor_address + 0x24E, 74);
    w_u16(actor_address + 0x256, 74);
    w_u16(actor_address + 0x266, 77);
    w_u16(actor_address + 0x26E, 77);
    w_u16(actor_address + 0x276, 86);
    w_u16(actor_address + 0x27E, 86);
    w_u16(actor_address + 0x28E, 89);
    w_u16(actor_address + 0x296, 89);
    w_u16(actor_address + 0x23C, (uint32)-34);
    w_u16(actor_address + 0x24C, (uint32)-34);
    w_u16(actor_address + 0x264, (uint32)-38);
    w_u16(actor_address + 0x26C, 38);
    w_u16(actor_address + 0x274, (uint32)-38);
    w_u16(actor_address + 0x27C, 38);
    w_u16(actor_address + 0x28C, (uint32)-38);
    w_u16(actor_address + 0x294, 38);
    w_u16(actor_address + 0x29C, (uint32)-38);
    w_u16(actor_address + 0x29E, 98);
    w_u16(actor_address + 0x2A4, 38);
    w_u16(actor_address + 0x2A6, 98);
    return 98;
}


uint32 rank_update_save_prompt(uint32 actor_address)
{
    uint32 frame;
    uint32 ordering_address;
    uint32 input_address;
    uint32 selection;
    uint32 buttons;
    uint32 phase;
    uint32 delta;
    uint32 x;
    uint32 y;
    uint32 width;
    uint32 procedure;
    uint32 exit_requested;

    FUNCTION_MARKER(0x800CB388, "rank");
    frame = r_u32(0x800AE0A0);
    ordering_address = r_u32(0x800B4358 + frame * 4);
    input_address = r_u32(actor_address + 0x20);
    selection = r_u32(actor_address + 0x5F0);
    buttons = r_u16(input_address + 2);
    if (selection > 2)
        goto finish;
    if (selection == 0)
    {
        phase = r_u32(actor_address + 0x5F4);
        if ((sint32)phase < 10)
        {
            y = (sint32)phase < 5 ? 90 : 90 - (phase - 4) * 8;
            set_ui_text_position(45, y, 16);
            set_ui_text_color(86, 137, 116);
            draw_ui_text(0x800CCA20, NULL, 0);
            rank_layout_panel(actor_address, (uint32)-115, (uint32)-27, 230, 15, 255, 1);
            goto finish;
        }
        if ((sint32)phase >= 14)
            w_u32(actor_address + 0x5F0, 1);
    }
    set_ui_text_position(45, 50, 16);
    set_ui_text_color(86, 137, 116);
    draw_ui_text(0x800CCA20, NULL, 0);
    set_ui_text_position(100, 105, 16);
    if (selection == 2)
        set_ui_text_color(46, 72, 61);
    else
        set_ui_text_color(192, 192, 192);
    draw_ui_text(0x800CCA40, NULL, 0);
    set_ui_text_position(200, 105, 16);
    if (selection == 2)
        set_ui_text_color(192, 192, 192);
    else
        set_ui_text_color(46, 72, 61);
    draw_ui_text(0x800CCA44, NULL, 0);
    if (selection == 0)
    {
        if ((sint32)phase < 11)
            rank_layout_panel(actor_address, (uint32)-115, (uint32)-27, 230, 15, 255, 1);
        else if ((sint32)phase < 14)
        {
            delta = r_u32(actor_address + 0x5F4) - 10;
            x = (uint32)((sint32)(delta * 47) / 3) - 115;
            y = delta * 5 - 27;
            width = 230 - (uint32)((sint32)(delta * 190) / 3);
            rank_layout_panel(actor_address, x, y, width, 15, 255, 1);
        }
        else
        {
            rank_layout_panel(actor_address, (uint32)-68, (uint32)-12, 40, 15, 255, 1);
            rank_set_font_palette(actor_address, 0, 0x6739);
        }
        goto finish;
    }
    rank_layout_panel(actor_address, selection == 1 ? (uint32)-68 : 28, (uint32)-12, 40, 15, 255, 1);
    exit_requested = 0;
    if (selection == 1)
    {
        if (buttons & 0x2000)
        {
            w_u32(actor_address + 0x5F0, 2);
            function_8003483c(0, 63, 31);
        }
        else if (buttons & 0x20)
        {
            procedure = r_u32(actor_address + 0x414);
            gcl_exec_procedure(procedure, 0, NULL);
            request_actor_destruction(actor_address);
        }
        else if (buttons & 0x40)
            exit_requested = 1;
    }
    else
    {
        if (buttons & 0x8000)
        {
            w_u32(actor_address + 0x5F0, 1);
            function_8003483c(0, 63, 31);
        }
        else if (buttons & 0x60)
            exit_requested = 1;
    }
    if (exit_requested)
    {
        function_8003483c(0, 63, 33);
        w_u32(actor_address + 0x484, 4);
        w_u32(actor_address + 0x480, 0);
        rank_clear_secondary_visibility(actor_address);
    }
finish:
    rank_draw_text_records(actor_address, ordering_address);
    phase = r_u32(actor_address + 0x5F4) + 1;
    w_u32(actor_address + 0x5F4, phase);
    return phase;
}

uint32 rank_fade_primary_packets(uint32 actor_address)
{
    uint32 phase;
    uint32 index;
    uint32 red;
    uint32 green;
    uint32 blue;

    FUNCTION_MARKER(0x800CB08C, "rank");
    phase = r_u32(actor_address + 0x480);
    if ((sint32)phase >= 33)
    {
        for (index = 0; index < 16; ++index)
            w_u32(actor_address + 0x458 - index * 4, 0);
        rank_set_font_palette(actor_address, 0, 0);
        w_u32(actor_address + 0x484, 3);
        w_u32(actor_address + 0x5F0, 0);
        w_u32(actor_address + 0x5F4, 0);
        return 3;
    }
    red = 64 - phase * 2;
    w_u8(actor_address + 0x30, red);
    w_u8(actor_address + 0x31, red);
    w_u8(actor_address + 0x32, red);
    w_u8(actor_address + 0x58, red);
    w_u8(actor_address + 0x59, red);
    w_u8(actor_address + 0x5A, red);
    red = 46 - (uint32)((sint32)(phase * 46) / 32);
    green = 72 - (uint32)((sint32)(phase * 72) / 32);
    blue = 61 - (uint32)((sint32)(phase * 61) / 32);
    w_u8(actor_address + 0x80, red);
    w_u8(actor_address + 0x81, green);
    w_u8(actor_address + 0x82, blue);
    w_u8(actor_address + 0xA8, red);
    w_u8(actor_address + 0xA9, green);
    w_u8(actor_address + 0xAA, blue);
    red = 82 - (uint32)((sint32)(phase * 82) / 32);
    green = 140 - (uint32)((sint32)(phase * 140) / 32);
    blue = 123 - (uint32)((sint32)(phase * 123) / 32);
    w_u8(actor_address + 0xD0, red);
    w_u8(actor_address + 0xD1, green);
    w_u8(actor_address + 0xD2, blue);
    w_u8(actor_address + 0xF8, red);
    w_u8(actor_address + 0xF9, green);
    w_u8(actor_address + 0xFA, blue);
    red = green;
    green = 181 - (uint32)((sint32)(phase * 181) / 32);
    for (index = 0; index < 6; ++index)
    {
        w_u8(actor_address + 0x120 + index * 40, red);
        w_u8(actor_address + 0x121 + index * 40, green);
        w_u8(actor_address + 0x122 + index * 40, green);
    }
    red = 165 - (uint32)((sint32)(phase * 165) / 32);
    green = 74 - (uint32)((sint32)(phase * 74) / 32);
    w_u8(actor_address + 0x210, red);
    w_u8(actor_address + 0x211, green);
    w_u8(actor_address + 0x212, green);
    red = green;
    green = 107 - (uint32)((sint32)(phase * 107) / 32);
    blue = 148 - (uint32)((sint32)(phase * 148) / 32);
    for (index = 0; index < 3; ++index)
    {
        w_u8(actor_address + 0x238 + index * 40, red);
        w_u8(actor_address + 0x239 + index * 40, green);
        w_u8(actor_address + 0x23A + index * 40, blue);
    }
    return 148;
}

uint32 rank_initialize_textured_quad(uint32 actor_address, uint32 texture_hash, uint32 packet_address, uint32 x0, uint32 y0, uint32 x1, uint32 y1, uint32 semi_transparent, uint32 edge_mode)
{
    uint32 texture_address;
    uint32 u;
    uint32 v;
    uint32 width;
    uint32 height;
    uint32 right;
    uint32 bottom;
    uint32 value;

    FUNCTION_MARKER(0x800CBC20, "rank");
    rank_initialize_quad(actor_address, packet_address, x0, y0, x1, y1, semi_transparent);
    texture_address = find_texture(texture_hash);
    if (edge_mode > 3)
        return 3;
    u = r_u8(texture_address + 8);
    width = r_u8(texture_address + 10);
    v = r_u8(texture_address + 9);
    height = r_u8(texture_address + 11);
    right = u + width + (edge_mode < 2 ? 1 : 0);
    w_u8(packet_address + 13, v);
    w_u8(packet_address + 21, v);
    bottom = v + height + ((edge_mode == 0 || edge_mode == 2) ? 1 : 0);
    w_u8(packet_address + 12, u);
    w_u8(packet_address + 20, right);
    w_u8(packet_address + 28, u);
    w_u8(packet_address + 29, bottom);
    w_u8(packet_address + 36, right);
    w_u8(packet_address + 37, bottom);
    value = r_u16(texture_address + 4);
    w_u16(packet_address + 22, value);
    value = r_u16(texture_address + 6);
    w_u16(packet_address + 14, value);
    return value;
}

uint32 rank_layout_panel(uint32 actor_address, uint32 x, uint32 y, uint32 width, uint32 height, uint32 color, uint32 mode)
{
    uint32 index;
    uint32 packet_address;
    uint32 right;
    uint32 bottom;

    FUNCTION_MARKER(0x800CA738, "rank");
    packet_address = actor_address + 0x2AC;
    for (index = 0; index < 9; ++index)
    {
        w_u32(actor_address + 0x45C + index * 4, 0x200);
        w_u8(packet_address + index * 40 + 4, color);
        w_u8(packet_address + index * 40 + 5, color);
        w_u8(packet_address + index * 40 + 6, color);
    }
    right = x + width;
    bottom = y + height;
    if (mode == 0)
    {
        w_u16(packet_address + 0x30, right);
        w_u16(packet_address + 0x5A, bottom);
        w_u16(packet_address + 0x62, bottom);
        w_u16(packet_address + 0x8, x - 8);
        w_u16(packet_address + 0xA, y - 8);
        w_u16(packet_address + 0x10, x);
        w_u16(packet_address + 0x12, y - 8);
        w_u16(packet_address + 0x18, x - 8);
        w_u16(packet_address + 0x1A, y);
        w_u16(packet_address + 0x20, x);
        w_u16(packet_address + 0x22, y);
        w_u16(packet_address + 0x32, y - 8);
        w_u16(packet_address + 0x38, right + 8);
        w_u16(packet_address + 0x3A, y - 8);
        w_u16(packet_address + 0x40, right);
        w_u16(packet_address + 0x42, y);
        w_u16(packet_address + 0x48, right + 8);
        w_u16(packet_address + 0x4A, y);
        w_u16(packet_address + 0x58, x - 8);
        w_u16(packet_address + 0x60, x);
        w_u16(packet_address + 0x68, x - 8);
        w_u16(packet_address + 0x6A, bottom + 8);
        w_u16(packet_address + 0x70, x);
        w_u16(packet_address + 0x72, bottom + 8);
        w_u16(packet_address + 0x80, right);
        w_u16(packet_address + 0x82, bottom);
        w_u16(packet_address + 0x88, right + 8);
        w_u16(packet_address + 0x8A, bottom);
        w_u16(packet_address + 0x90, right);
        w_u16(packet_address + 0x92, bottom + 8);
        w_u16(packet_address + 0x98, right + 8);
        w_u16(packet_address + 0x9A, bottom + 8);
        w_u16(packet_address + 0xA8, x);
        w_u16(packet_address + 0xAA, y - 8);
        w_u16(packet_address + 0xB0, right);
        w_u16(packet_address + 0xB2, y - 8);
        w_u16(packet_address + 0xB8, x);
        w_u16(packet_address + 0xBA, y);
        w_u16(packet_address + 0xC0, right);
        w_u16(packet_address + 0xC2, y);
        w_u16(packet_address + 0xD0, x);
        w_u16(packet_address + 0xD2, bottom);
        w_u16(packet_address + 0xD8, right);
        w_u16(packet_address + 0xDA, bottom);
        w_u16(packet_address + 0xE0, x);
        w_u16(packet_address + 0xE2, bottom + 8);
        w_u16(packet_address + 0xE8, right);
        w_u16(packet_address + 0xEA, bottom + 8);
        w_u16(packet_address + 0xF8, x - 8);
        w_u16(packet_address + 0xFA, y);
        w_u16(packet_address + 0x100, x);
        w_u16(packet_address + 0x102, y);
        w_u16(packet_address + 0x108, x - 8);
        w_u16(packet_address + 0x10A, bottom);
        w_u16(packet_address + 0x110, x);
        w_u16(packet_address + 0x112, bottom);
        w_u16(packet_address + 0x120, right);
        w_u16(packet_address + 0x122, y);
        w_u16(packet_address + 0x128, right + 8);
        w_u16(packet_address + 0x12A, y);
        w_u16(packet_address + 0x130, right);
        w_u16(packet_address + 0x132, bottom);
        w_u16(packet_address + 0x138, right + 8);
        w_u16(packet_address + 0x13A, bottom);
        w_u16(packet_address + 0x148, x);
        w_u16(packet_address + 0x14A, y);
        w_u16(packet_address + 0x150, right);
        w_u16(packet_address + 0x152, y);
        w_u16(packet_address + 0x158, x);
        w_u16(packet_address + 0x15A, bottom);
        w_u16(packet_address + 0x160, right);
        w_u16(packet_address + 0x162, bottom);
        return bottom;
    }
    if (mode == 1)
    {
        w_u16(packet_address + 0x8, x - 6);
        w_u16(packet_address + 0xA, y - 6);
        w_u16(packet_address + 0x10, x + 2);
        w_u16(packet_address + 0x12, y - 6);
        w_u16(packet_address + 0x18, x - 6);
        w_u16(packet_address + 0x1A, y + 2);
        w_u16(packet_address + 0x20, x + 2);
        w_u16(packet_address + 0x22, y + 2);
        w_u16(packet_address + 0x30, right - 2);
        w_u16(packet_address + 0x32, y - 6);
        w_u16(packet_address + 0x38, right + 6);
        w_u16(packet_address + 0x3A, y - 6);
        w_u16(packet_address + 0x40, right - 2);
        w_u16(packet_address + 0x42, y + 2);
        w_u16(packet_address + 0x48, right + 6);
        w_u16(packet_address + 0x4A, y + 2);
        w_u16(packet_address + 0x58, x - 6);
        w_u16(packet_address + 0x5A, bottom - 2);
        w_u16(packet_address + 0x60, x + 2);
        w_u16(packet_address + 0x62, bottom - 2);
        w_u16(packet_address + 0x68, x - 6);
        w_u16(packet_address + 0x6A, bottom + 6);
        w_u16(packet_address + 0x70, x + 2);
        w_u16(packet_address + 0x72, bottom + 6);
        w_u16(packet_address + 0x80, right - 2);
        w_u16(packet_address + 0x82, bottom - 2);
        w_u16(packet_address + 0x88, right + 6);
        w_u16(packet_address + 0x8A, bottom - 2);
        w_u16(packet_address + 0x90, right - 2);
        w_u16(packet_address + 0x92, bottom + 6);
        w_u16(packet_address + 0x98, right + 6);
        w_u16(packet_address + 0x9A, bottom + 6);
        w_u16(packet_address + 0xA8, x + 2);
        w_u16(packet_address + 0xAA, y - 6);
        w_u16(packet_address + 0xB0, right - 2);
        w_u16(packet_address + 0xB2, y - 6);
        w_u16(packet_address + 0xB8, x + 2);
        w_u16(packet_address + 0xBA, y + 2);
        w_u16(packet_address + 0xC0, right - 2);
        w_u16(packet_address + 0xC2, y + 2);
        w_u16(packet_address + 0xD0, x + 2);
        w_u16(packet_address + 0xD2, bottom - 2);
        w_u16(packet_address + 0xD8, right - 2);
        w_u16(packet_address + 0xDA, bottom - 2);
        w_u16(packet_address + 0xE0, x + 2);
        w_u16(packet_address + 0xE2, bottom + 6);
        w_u16(packet_address + 0xE8, right - 2);
        w_u16(packet_address + 0xEA, bottom + 6);
        w_u16(packet_address + 0xF8, x - 6);
        w_u16(packet_address + 0xFA, y + 2);
        w_u16(packet_address + 0x100, x + 2);
        w_u16(packet_address + 0x102, y + 2);
        w_u16(packet_address + 0x108, x - 6);
        w_u16(packet_address + 0x10A, bottom - 2);
        w_u16(packet_address + 0x110, x + 2);
        w_u16(packet_address + 0x112, bottom - 2);
        w_u16(packet_address + 0x120, right - 2);
        w_u16(packet_address + 0x122, y + 2);
        w_u16(packet_address + 0x128, right + 6);
        w_u16(packet_address + 0x12A, y + 2);
        w_u16(packet_address + 0x130, right - 2);
        w_u16(packet_address + 0x132, bottom - 2);
        w_u16(packet_address + 0x138, right + 6);
        w_u16(packet_address + 0x13A, bottom - 2);
        w_u16(packet_address + 0x148, x + 2);
        w_u16(packet_address + 0x14A, y + 2);
        w_u16(packet_address + 0x150, right - 2);
        w_u16(packet_address + 0x152, y + 2);
        w_u16(packet_address + 0x158, x + 2);
        w_u16(packet_address + 0x15A, bottom - 2);
        w_u16(packet_address + 0x160, right - 2);
        w_u16(packet_address + 0x162, bottom - 2);
        return bottom + 6;
    }
    return 1;
}

sint32 rank_clear_secondary_visibility(uint32 actor_address)
{
    sint32 index;
    uint32 address;

    FUNCTION_MARKER(0x800CB368, "rank");
    address = actor_address + 0x47C;
    for (index = 8; index >= 0; --index)
    {
        w_u32(address, 0);
        address -= 4;
    }
    return index;
}

uint32 rank_draw_text_records(uint32 actor_address, uint32 ordering_address)
{
    uint32 packet_address;
    uint32 shadow_address;
    uint32 shadow;
    uint32 value;
    uint32 palette_x;
    uint32 palette_y;
    uint32 tag;
    uint32 head;
    uint32 word0;
    uint32 word1;
    uint32 word2;
    uint32 word3;
    uint32 result;
    sint32 delta;

    FUNCTION_MARKER(0x800C5E60, "rank");
    if (r_s16(actor_address + 0x5CC) != 1)
        return 1;
    packet_address = actor_address + 0x500 + r_u32(0x800AE0A0) * 20;
    w_u32(packet_address + 4, 0x00808080);
    value = r_u32(actor_address + 0x5D0);
    w_u32(packet_address + 8, value);
    value = r_u32(actor_address + 0x5D4);
    w_u8(packet_address + 12, 0);
    w_u32(packet_address + 16, value);
    value = r_u16(actor_address + 0x5DA);
    w_u8(packet_address + 13, value);
    palette_y = r_u16(actor_address + 0x5DE);
    palette_x = r_u16(actor_address + 0x5DC);
    w_u8(packet_address + 3, 4);
    tag = r_u32(packet_address);
    w_u8(packet_address + 7, 100);
    value = r_u32(0x800AE0A0);
    shadow_address = actor_address + 0x500 + value * 80 + 40;
    w_u16(packet_address + 14, (palette_y << 6) | ((palette_x >> 4) & 63));
    head = r_u32(ordering_address);
    w_u32(packet_address, (tag & 0xFF000000) | (head & 0xFFFFFF));
    head = r_u32(ordering_address);
    w_u32(ordering_address, (head & 0xFF000000) | (packet_address & 0xFFFFFF));
    for (shadow = 0; shadow < 4; ++shadow)
    {
        word0 = r_u32(packet_address);
        word1 = r_u32(packet_address + 4);
        word2 = r_u32(packet_address + 8);
        word3 = r_u32(packet_address + 12);
        w_u32(shadow_address, word0);
        w_u32(shadow_address + 4, word1);
        w_u32(shadow_address + 8, word2);
        w_u32(shadow_address + 12, word3);
        value = r_u32(packet_address + 16);
        w_u32(shadow_address + 16, value);
        w_u32(shadow_address + 4, 0x64000000);
        delta = r_s8(0x800C5A8C + shadow * 2);
        value = r_u16(shadow_address + 8);
        w_u16(shadow_address + 8, value + (uint32)delta);
        delta = r_s8(0x800C5A8D + shadow * 2);
        value = r_u16(shadow_address + 10);
        w_u16(shadow_address + 10, value + (uint32)delta);
        tag = r_u32(shadow_address);
        head = r_u32(ordering_address);
        w_u32(shadow_address, (tag & 0xFF000000) | (head & 0xFFFFFF));
        head = r_u32(ordering_address);
        w_u32(ordering_address, (head & 0xFF000000) | (shadow_address & 0xFFFFFF));
        shadow_address += 20;
    }
    packet_address = actor_address + 0x4F8;
    w_u32(packet_address + 4, 0xE100041E);
    w_u8(packet_address + 3, 1);
    tag = r_u32(packet_address);
    head = r_u32(ordering_address);
    w_u32(packet_address, (tag & 0xFF000000) | (head & 0xFFFFFF));
    head = r_u32(ordering_address);
    result = (head & 0xFF000000) | (packet_address & 0xFFFFFF);
    w_u32(ordering_address, result);
    return result;
}

uint32 rank_initialize_quad(uint32 unused_actor, uint32 packet_address, uint32 x0, uint32 y0, uint32 x1, uint32 y1, uint32 semi_transparent)
{
    FUNCTION_MARKER(0x800CBBB0, "rank");
    w_u8(packet_address + 3, 9);
    w_u8(packet_address + 7, 44);
    w_u8(packet_address + 4, 64);
    w_u8(packet_address + 5, 64);
    w_u8(packet_address + 6, 64);
    w_u16(packet_address + 8, x0);
    w_u16(packet_address + 10, y0);
    w_u16(packet_address + 18, y0);
    w_u16(packet_address + 24, x0);
    w_u16(packet_address + 16, x1);
    w_u16(packet_address + 26, y1);
    w_u16(packet_address + 32, x1);
    w_u16(packet_address + 34, y1);
    SetSemiTrans(psx_addr(packet_address, 8), semi_transparent);
    return semi_transparent ? 46 : 44;
}

uint32 rank_destroy_actor(uint32 actor_address)
{
    uint32 index;
    uint32 primitive_address;
    uint32 buffer_address;
    uint32 rectangle_reference;
    uint32 result;

    FUNCTION_MARKER(0x800CBB14, "rank");
    for (index = 0; index < 2; ++index)
    {
        primitive_address = r_u32(actor_address + 0x24 + index * 4);
        if (primitive_address)
        {
            graphics_dequeue_primitive(primitive_address);
            graphics_free_primitive(primitive_address);
        }
    }
    buffer_address = read_record_word_28(actor_address + 0x4B8);
    rectangle_reference = r_u32(actor_address + 0x4C0);
    result = free_heap_block(2, buffer_address);
    release_font_rectangle(rectangle_reference);
    return result;
}

uint32 rank_create_actor(uint32 unused_argument, uint32 context_address)
{
    uint32 actor_address;
    uint32 flags;

    FUNCTION_MARKER(0x800CC800, "rank");
    flags = r_u32(0x800ADB44);
    w_u32(0x800ADB44, flags | 0x4A6000);
    actor_address = actor_new(1, 0x5FC);
    if (!actor_address)
        return 0;
    actor_set_named(actor_address, 0x800CBA54, 0x800CBB14, 0x800CCB18);
    if (rank_initialize_actor(actor_address, context_address) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 rank_act(uint32 actor_address)
{
    uint32 state;
    uint32 phase;

    FUNCTION_MARKER(0x800CBA54, "rank");
    state = r_u32(actor_address + 0x484);
    switch (state)
    {
    case 0:
        rank_animate_intro(actor_address);
        break;
    case 1:
        rank_draw_results(actor_address);
        rank_handle_dismiss_input(actor_address);
        break;
    case 2:
        rank_fade_primary_packets(actor_address);
        rank_draw_fading_results(actor_address);
        break;
    case 3:
        rank_update_save_prompt(actor_address);
        break;
    case 4:
        rank_handle_exit(actor_address);
        break;
    }
    rank_copy_draw_packets(actor_address);
    phase = r_u32(actor_address + 0x480) + 1;
    w_u32(actor_address + 0x480, phase);
    return phase;
}

uint32 rank_handle_exit(uint32 actor_address)
{
    uint32 phase;
    uint32 frame;
    uint32 ordering_address;
    uint32 product;
    uint32 level;
    uint32 color;
    uint32 procedure;

    FUNCTION_MARKER(0x800CB974, "rank");
    phase = r_u32(actor_address + 0x480);
    frame = r_u32(0x800AE0A0);
    product = phase * 25;
    ordering_address = r_u32(0x800B4358 + frame * 4);
    level = 25 - (uint32)((sint32)product / 16);
    color = (level << 10) | (level << 5) | level;
    if ((sint32)phase < 17)
        rank_set_font_palette(actor_address, 0, color);
    else
    {
        procedure = r_u32(actor_address + 0x418);
        gcl_exec_procedure(procedure, 0, NULL);
        request_actor_destruction(actor_address);
    }
    return rank_draw_text_records(actor_address, ordering_address);
}

uint32 rank_update_text_record(uint32 actor_address, uint32 index)
{
    uint32 region_address;
    uint32 text_address;
    uint32 font_address;
    uint32 mode;
    uint32 value;
    uint32 coordinate;
    sint32 half_height;

    FUNCTION_MARKER(0x800C5CFC, "rank");
    region_address = actor_address + index * 224;
    text_address = r_u32(region_address + 0x5C8);
    if (!text_address)
        return index << 1;
    font_address = actor_address + index * 44 + 0x4B8;
    font_draw_text(font_address, text_address);
    font_upload_buffer(font_address);
    font_upload_palette(xport_guest_ref(font_address));
    value = r_u8(font_address + 7);
    w_u16(region_address + 0x5D4, value);
    value = r_u16(font_address + 0x1E);
    w_u16(region_address + 0x5D6, value - 1);
    mode = r_u32(0x800C5988 + index * 12);
    if (!mode)
    {
        value = r_u16(0x800C598C + index * 12);
        w_u16(region_address + 0x5D0, value);
        value = r_u16(0x800C598E + index * 12);
        w_u16(region_address + 0x5D2, value);
    }
    else if (mode == 1)
    {
        value = r_u8(font_address + 7);
        coordinate = r_u16(0x800C598C + index * 12);
        w_u16(region_address + 0x5D0, coordinate - (value >> 1));
        half_height = r_s16(font_address + 0x1E) / 2;
        coordinate = r_u16(0x800C598E + index * 12);
        w_u16(region_address + 0x5D2, coordinate - (uint32)half_height);
    }
    w_u32(region_address + 0x5C8, 0);
    w_u16(region_address + 0x5CC, 1);
    return region_address;
}

uint32 rank_copy_draw_packets(uint32 actor_address)
{
    uint32 group;
    uint32 index;
    uint32 chunk;
    uint32 count;
    uint32 source_address;
    uint32 destination_address;
    uint32 visibility_offset;
    uint32 frame;
    uint32 primitive_address;
    uint32 word0;
    uint32 word1;
    uint32 word2;
    uint32 word3;
    uint32 value;

    FUNCTION_MARKER(0x800C6108, "rank");
    for (group = 0; group < 2; ++group)
    {
        source_address = actor_address + (group ? 0x2AC : 0x2C);
        visibility_offset = group ? 0x45C : 0x41C;
        count = group ? 9 : 16;
        frame = r_u32(0x800AE0A0);
        primitive_address = r_u32(actor_address + 0x24 + group * 4);
        destination_address = r_u32(primitive_address + frame * 4 + 0x40);
        for (index = 0; index < count; ++index)
        {
            for (chunk = 0; chunk < 32; chunk += 16)
            {
                word0 = r_u32(source_address + chunk);
                word1 = r_u32(source_address + chunk + 4);
                word2 = r_u32(source_address + chunk + 8);
                word3 = r_u32(source_address + chunk + 12);
                w_u32(destination_address + chunk, word0);
                w_u32(destination_address + chunk + 4, word1);
                w_u32(destination_address + chunk + 8, word2);
                w_u32(destination_address + chunk + 12, word3);
            }
            word0 = r_u32(source_address + 32);
            word1 = r_u32(source_address + 36);
            w_u32(destination_address + 32, word0);
            w_u32(destination_address + 36, word1);
            value = r_u16(actor_address + visibility_offset + index * 4);
            w_u16(destination_address, value);
            source_address += 40;
            destination_address += 40;
        }
    }
    return 0;
}

uint32 rank_create_demo_loader(void)
{
    uint32 request_id;
    uint32 script_address;
    uint32 actor_address;

    FUNCTION_MARKER(0x800C5B18, "rank");
    request_id = gcl_next_integer();
    script_address = gcl_next_parameter();
    queue_demo_request(request_id, script_address, 2);
    actor_address = actor_new(1, 32);
    if (actor_address)
    {
        actor_set_named(actor_address, 0x800C5AE0, 0, 0x800CC8A0);
    }
    return actor_address;
}

uint32 rank_set_font_palette(uint32 actor_address, uint32 font_index, uint32 color)
{
    uint32 font_address;

    FUNCTION_MARKER(0x800C60A8, "rank");
    font_address = actor_address + font_index * 44u + 0x4B8;
    font_set_palette(xport_guest_ref(font_address), 0, color, 0);
    return font_upload_palette(xport_guest_ref(font_address));
}

uint32 rank_handle_dismiss_input(uint32 actor_address)
{
    uint32 input_address;

    FUNCTION_MARKER(0x800CB064, "rank");
    input_address = r_u32(actor_address + 0x20);
    if (r_u16(input_address + 2))
    {
        w_u32(actor_address + 0x484, 2);
        w_u32(actor_address + 0x480, 0);
    }
    return 2;
}
