#include "brf.h"
#include "batch.h"
#include "common.h"
#include <stdlib.h>

uint32 brf_reset_graph_sequence(uint32 actor_address)
{
    uint32 index;
    uint32 result;
    sint32 count;

    FUNCTION_MARKER(0x800CF03C, "brf");
    w_u32(actor_address + 0xAD5C, 0);
    w_u32(actor_address + 0xADB8, 0);
    w_u32(actor_address + 0xADBC, 0);
    for (index = 1; index < 15; ++index)
        w_u8(actor_address + index + 0xA9A7, 0);
    function_8003483c(0, 63, 193);
    count = r_s16(0x800C5C70 + (r_u32(actor_address + 0xA588) << 1));
    index = 0;
    if (count > 0)
    {
        do
        {
            w_u8(actor_address + index + 0xA597, 0);
            count = r_s16(0x800C5C70 + (r_u32(actor_address + 0xA588) << 1));
            ++index;
        } while ((sint32)index < count);
    }
    result = sub_800176AC(8) + 8;
    w_u32(actor_address + 0xADC0, result);
    return result;
}

uint32 brf_begin_face_graph_input(uint32 actor_address)
{
    uint32 pressed;

    FUNCTION_MARKER(0x800D2650, "brf");
    pressed = r_u16(r_u32(actor_address + 0xAD00) + 2);
    if (pressed & 0x20)
    {
        w_u32(actor_address + 0xADA4, 2);
        brf_reset_graph_face_transition(actor_address);
        return function_8003483c(0, 63, 176);
    }
    if (pressed)
    {
        w_u32(actor_address + 0xADA4, 1);
        return brf_update_face_graph_input(actor_address);
    }
    return 1;
}

void brf_update_interactive_face_graph(uint32 actor_address)
{
    sint32 state;

    FUNCTION_MARKER(0x800DB0CC, "brf");
    state = r_s32(actor_address + 0xAD20);
    if (state == -1 || state == 2)
    {
        brf_finish_graph(actor_address);
        return;
    }
    if (state != 1)
        return;
    if (r_u32(actor_address + 0xAD5C))
    {
        function_80039fd4();
        brf_reset_choice_states(actor_address);
        brf_reset_graph_transition(actor_address);
        w_u32(actor_address + 0xADA4, 0);
        w_u32(actor_address + 0xAD9C, 0);
        w_u32(actor_address + 0xADA0, 0);
        w_u32(actor_address + 0xAD78, 0);
        w_u32(actor_address + 0xAD7C, 30);
        w_u32(actor_address + 0xAD80, 240);
        w_u32(actor_address + 0xAD84, 0);
        w_u32(actor_address + 0xAD88, 30);
        w_u32(actor_address + 0xAD8C, 240);
        w_u32(actor_address + 0xAD90, 0);
        w_u32(actor_address + 0xAD94, 30);
        w_u32(actor_address + 0xAD98, 240);
        brf_scale_graph_quads(actor_address, 0, 30, 200, 240, 6, 0x800C6074);
        w_u8(actor_address + 0xA597, 12);
        w_u8(actor_address + 0xA598, 12);
        w_u8(actor_address + 0xA599, 8);
        w_u8(actor_address + 0xA59A, 8);
        w_u8(actor_address + 0xA59B, 10);
        w_u8(actor_address + 0xA59C, 10);
    }
    if (r_u32(actor_address + 0xADA4))
        brf_update_face_graph_input(actor_address);
    else
    {
        brf_begin_face_graph_input(actor_address);
        brf_update_cue_texture(actor_address, actor_address + 0x32C, 4);
        brf_update_graph_numbers(actor_address, actor_address + 0x28C, actor_address + 0x2B4);
    }
}

void brf_update_face_sequence_graph(uint32 actor_address)
{
    sint32 state;

    FUNCTION_MARKER(0x800DCDE4, "brf");
    state = r_s32(actor_address + 0xAD20);
    switch (state)
    {
    case -1:
    case 5:
        brf_finish_graph(actor_address);
        return;
    case 1:
    case 3:
        if (r_u32(actor_address + 0xAD5C))
        {
            if (state == 1)
            {
                function_80039fd4();
                brf_reset_choice_states(actor_address);
            }
            brf_reset_graph_face_transition(actor_address);
            if (state == 1)
                brf_scale_graph_quads(actor_address, 0, 0, 250, 400, 2, 0x800C611C);
            w_u8(actor_address + 0xA597, 10);
            w_u8(actor_address + 0xA598, 10);
        }
        brf_update_cue_texture(actor_address, actor_address + 0x2B4, 5);
        brf_update_blink(actor_address, actor_address + 0x28C, 0);
        brf_update_graph_numbers(actor_address, actor_address + 0x28C, actor_address + 0x2B4);
        return;
    case 2:
        if (r_u32(actor_address + 0xAD5C))
        {
            brf_reset_graph_sequence(actor_address);
            w_u32(actor_address + 0xAD30, 575);
            w_u32(actor_address + 0xAD38, 0);
            w_u8(actor_address + 0xA599, 12);
        }
        brf_animate_face_sequence(actor_address);
        return;
    case 4:
        if (r_u32(actor_address + 0xAD5C))
        {
            brf_clear_selected_choice_flags(actor_address);
            w_u32(actor_address + 0xAD30, 0);
            w_u8(actor_address + 0xA597, 10);
            w_u8(actor_address + 0xA598, 10);
        }
        brf_update_cue_texture(actor_address, actor_address + 0x2B4, 5);
        brf_animate_face(actor_address, actor_address + 0x28C);
        brf_update_graph_numbers(actor_address, actor_address + 0x28C, actor_address + 0x2B4);
        return;
    default:
        return;
    }
}

sint32 brf_clear_status_bytes(uint32 record_address)
{
    uint32 cursor = record_address + 8;
    sint32 remaining = 8;

    FUNCTION_MARKER(0x800C8DA8, "brf");
    do
    {
        w_u8(cursor + 0x58, 0);
        --remaining;
        --cursor;
    } while (remaining >= 0);
    return remaining;
}

void brf_clear_four_words(uint32 record_address)
{
    FUNCTION_MARKER(0x800C8E00, "brf");
    w_u32(record_address + 0xFD4, 0);
    w_u32(record_address + 0xFD8, 0);
    w_u32(record_address + 0xFDC, 0);
    w_u32(record_address + 0xFE0, 0);
}

void brf_clear_display_bytes(uint32 record_address)
{
    FUNCTION_MARKER(0x800CA8AC, "brf");
    w_u8(record_address + 0x35, 0);
    w_u8(record_address + 0x36, 0);
    w_u8(record_address + 0x45, 0);
    w_u8(record_address + 0x46, 0);
    w_u8(record_address + 0x47, 0);
    w_u8(record_address + 0x48, 0);
}

uint32 brf_normalize_selection(uint32 value)
{
    FUNCTION_MARKER(0x800CF1C0, "brf");
    if (value >= 10)
    {
        return 0;
    }
    return value;
}

uint32 brf_shift_two_halfwords(uint32 unused_context, uint32 record_address)
{
    uint32 first;
    uint32 second;

    FUNCTION_MARKER(0x800DF84C, "brf");
    (void)unused_context;
    first = r_u16(record_address + 0x0A);
    second = r_u16(record_address + 0x12);
    first += 12;
    second += 12;
    w_u16(record_address + 0x0A, (uint16)first);
    w_u16(record_address + 0x12, (uint16)second);
    return first;
}

sint32 brf_clear_text_state(uint32 record_address)
{
    uint32 cursor = record_address + 43;
    sint32 remaining = 43;

    FUNCTION_MARKER(0x800C8DC8, "brf");
    do
    {
        w_u8(cursor + 0x2C, 0);
        --remaining;
        --cursor;
    } while (remaining >= 0);
    return brf_clear_status_bytes(record_address);
}

sint32 brf_clear_two_word_arrays(uint32 record_address)
{
    uint32 cursor;
    sint32 remaining;

    FUNCTION_MARKER(0x800C871C, "brf");
    w_u32(record_address + 0x528, 0);
    cursor = record_address + 0xFC;
    remaining = 63;
    do
    {
        w_u32(cursor + 0x428, 0);
        --remaining;
        cursor -= 4;
    } while (remaining >= 0);
    w_u32(record_address + 0x72C, 0);
    cursor = record_address + 0xFC;
    remaining = 63;
    do
    {
        w_u32(cursor + 0x62C, 0);
        --remaining;
        cursor -= 4;
    } while (remaining >= 0);
    return remaining;
}

uint32 brf_position_two_quads(uint32 record_address, uint32 first_index, uint32 second_index, uint32 y, uint32 height)
{
    uint32 packet;
    uint32 upper = y + 3;
    uint32 lower = y + 4;
    sint16 left;
    sint16 right;

    FUNCTION_MARKER(0x800C910C, "brf");
    packet = record_address + 0x780 + first_index * 40;
    left = r_s16(packet + 8);
    right = r_s16(packet + 0x20);
    w_u16(packet + 0x0A, (uint16)upper);
    w_u16(packet + 0x12, (uint16)upper);
    w_u16(packet + 0x1A, (uint16)lower);
    w_u16(packet + 0x22, (uint16)lower);
    w_u16(packet + 8, (uint16)left);
    w_u16(packet + 0x10, (uint16)right);
    w_u16(packet + 0x18, (uint16)left);
    w_u16(packet + 0x20, (uint16)right);

    packet = record_address + 0x780 + second_index * 40;
    left = r_s16(packet + 8);
    right = r_s16(packet + 0x20);
    w_u16(packet + 0x1A, (uint16)upper);
    w_u16(packet + 0x22, (uint16)upper);
    lower = y - height;
    w_u16(packet + 0x0A, (uint16)lower);
    w_u16(packet + 0x12, (uint16)lower);
    w_u16(packet + 8, (uint16)left);
    w_u16(packet + 0x10, (uint16)right);
    w_u16(packet + 0x18, (uint16)left);
    w_u16(packet + 0x20, (uint16)right);
    return packet;
}

uint32 brf_position_quad(uint32 record_address, uint32 index, uint32 y, uint32 advance, uint32 top_margin, uint32 bottom_margin)
{
    uint32 packet = record_address + 0x780 + index * 40;
    uint32 upper;
    uint32 lower;
    sint16 left;
    sint16 right;

    FUNCTION_MARKER(0x800C9194, "brf");
    left = r_s16(packet + 8);
    right = r_s16(packet + 0x20);
    w_u16(packet + 8, (uint16)left);
    w_u16(packet + 0x10, (uint16)right);
    w_u16(packet + 0x18, (uint16)left);
    w_u16(packet + 0x20, (uint16)right);
    upper = y - top_margin;
    lower = y + bottom_margin + 5;
    w_u16(packet + 0x0A, (uint16)upper);
    w_u16(packet + 0x12, (uint16)upper);
    w_u16(packet + 0x1A, (uint16)lower);
    w_u16(packet + 0x22, (uint16)lower);
    return y + advance;
}

uint32 brf_set_fade_quads(uint32 record_address, sint32 start, sint32 end)
{
    sint32 frame;
    uint32 intensity;

    FUNCTION_MARKER(0x800C91EC, "brf");
    frame = r_s32(record_address + 0xD0);
    if (frame < start)
    {
        return end < frame;
    }
    if (end < frame)
    {
        return 3;
    }
    w_u8(record_address + 0x2C, 3);
    w_u8(record_address + 0x2D, 3);
    w_u8(record_address + 0x57, 3);
    w_u16(record_address + 0x788, (uint16)-160);
    w_u16(record_address + 0x798, (uint16)-160);
    intensity = ((uint32)frame - (uint32)start) << 3;
    w_u16(record_address + 0x78A, (uint16)-112);
    w_u16(record_address + 0x790, 0);
    w_u16(record_address + 0x792, (uint16)-112);
    w_u16(record_address + 0x79A, 112);
    w_u16(record_address + 0x7A0, 0);
    w_u16(record_address + 0x7A2, 112);
    w_u8(record_address + 0x784, (uint8)intensity);
    w_u8(record_address + 0x785, (uint8)intensity);
    w_u8(record_address + 0x786, (uint8)intensity);
    w_u16(record_address + 0x7B0, 0);
    w_u16(record_address + 0x7B2, (uint16)-112);
    w_u16(record_address + 0x7B8, 160);
    w_u16(record_address + 0x7BA, (uint16)-112);
    w_u16(record_address + 0x7C0, 0);
    w_u16(record_address + 0x7C2, 0);
    w_u16(record_address + 0x7C8, 160);
    w_u16(record_address + 0x7CA, 0);
    w_u8(record_address + 0x7AC, (uint8)intensity);
    w_u8(record_address + 0x7AD, (uint8)intensity);
    w_u8(record_address + 0x7AE, (uint8)intensity);
    w_u16(record_address + 0xE40, 0);
    w_u16(record_address + 0xE42, 0);
    w_u16(record_address + 0xE48, 160);
    w_u16(record_address + 0xE4A, 0);
    w_u16(record_address + 0xE50, 0);
    w_u16(record_address + 0xE52, 112);
    w_u16(record_address + 0xE58, 160);
    w_u16(record_address + 0xE5A, 112);
    w_u8(record_address + 0xE3C, (uint8)intensity);
    w_u8(record_address + 0xE3D, (uint8)intensity);
    w_u8(record_address + 0xE3E, (uint8)intensity);
    return intensity;
}

uint32 brf_slide_horizontal_quads(uint32 record_address, sint32 start, sint32 end)
{
    sint32 frame;
    uint32 left;
    uint32 right;

    FUNCTION_MARKER(0x800C92BC, "brf");
    frame = r_s32(record_address + 0xD0);
    if (frame < start || end < frame)
    {
        return end < frame;
    }
    left = (uint32)-70 - ((uint32)frame - (uint32)start) * 24;
    right = left + 140;
    w_u16(record_address + 0x7D8, (uint16)left);
    w_u16(record_address + 0x7DA, (uint16)-12);
    w_u16(record_address + 0x7E0, (uint16)right);
    w_u16(record_address + 0x7E2, (uint16)-12);
    w_u16(record_address + 0x7E8, (uint16)left);
    w_u16(record_address + 0x7EA, 0);
    w_u16(record_address + 0x7F0, (uint16)right);
    w_u16(record_address + 0x7F2, 0);
    w_u16(record_address + 0x800, (uint16)left);
    w_u16(record_address + 0x802, (uint16)-12);
    w_u16(record_address + 0x808, (uint16)right);
    w_u16(record_address + 0x80A, (uint16)-12);
    w_u16(record_address + 0x810, (uint16)left);
    w_u16(record_address + 0x812, 0);
    w_u16(record_address + 0x818, (uint16)right);
    w_u16(record_address + 0x81A, 0);
    return (uint32)-12;
}

uint32 brf_slide_vertical_quads(uint32 record_address, sint32 start, sint32 end)
{
    sint32 frame;
    uint32 scaled;
    sint64 product;
    uint32 quotient;
    uint32 top;
    uint32 bottom;

    FUNCTION_MARKER(0x800C9340, "brf");
    frame = r_s32(record_address + 0xD0);
    if (frame < start || end < frame)
    {
        return end < frame;
    }
    scaled = ((uint32)frame - (uint32)start) * 83;
    product = (sint64)(sint32)scaled * 0x55555556;
    w_u16(record_address + 0x7E0, (uint16)-2);
    w_u16(record_address + 0x7F0, (uint16)-2);
    w_u16(record_address + 0x808, (uint16)-2);
    w_u16(record_address + 0x818, (uint16)-2);
    w_u16(record_address + 0x7D8, (uint16)-142);
    w_u16(record_address + 0x7E8, (uint16)-142);
    w_u16(record_address + 0x800, (uint16)-142);
    w_u16(record_address + 0x810, (uint16)-142);
    quotient = (uint32)((uint64)product >> 32) - ((sint32)scaled < 0 ? 0xFFFFFFFF : 0);
    top = (uint32)-12 - quotient;
    bottom = top + 12;
    w_u16(record_address + 0x7DA, (uint16)top);
    w_u16(record_address + 0x7E2, (uint16)top);
    w_u16(record_address + 0x7EA, (uint16)bottom);
    w_u16(record_address + 0x7F2, (uint16)bottom);
    w_u16(record_address + 0x802, (uint16)top);
    w_u16(record_address + 0x80A, (uint16)top);
    w_u16(record_address + 0x812, (uint16)bottom);
    w_u16(record_address + 0x81A, (uint16)bottom);
    return bottom;
}

uint32 brf_slide_panel_0(uint32 record_address, sint32 start, sint32 end)
{
    sint32 frame;
    uint32 offset;
    uint32 top;
    uint32 bottom;

    FUNCTION_MARKER(0x800C93EC, "brf");
    frame = r_s32(record_address + 0xD0);
    if (frame < start || end < frame)
    {
        return end < frame;
    }
    w_u8(record_address + 0x30, 1);
    offset = ((uint32)frame - (uint32)start) * 13;
    top = offset - 95;
    bottom = offset - 78;
    w_u16(record_address + 0x828, (uint16)-142);
    w_u16(record_address + 0x82A, (uint16)top);
    w_u16(record_address + 0x830, (uint16)-30);
    w_u16(record_address + 0x832, (uint16)top);
    w_u16(record_address + 0x838, (uint16)-142);
    w_u16(record_address + 0x83A, (uint16)bottom);
    w_u16(record_address + 0x840, (uint16)-30);
    w_u16(record_address + 0x842, (uint16)bottom);
    return bottom;
}

uint32 brf_slide_panel_1(uint32 record_address, sint32 start, sint32 end)
{
    sint32 frame;
    uint32 scaled;
    sint64 product;
    uint32 offset;
    uint32 top;
    uint32 bottom;

    FUNCTION_MARKER(0x800C945C, "brf");
    frame = r_s32(record_address + 0xD0);
    if (frame < start || end < frame)
    {
        return end < frame;
    }
    scaled = ((uint32)frame - (uint32)start) * 46;
    product = (sint64)(sint32)scaled * 0x55555556;
    w_u8(record_address + 0x31, 1);
    w_u16(record_address + 0x850, (uint16)-142);
    w_u16(record_address + 0x858, (uint16)-38);
    w_u16(record_address + 0x860, (uint16)-142);
    w_u16(record_address + 0x868, (uint16)-38);
    offset = (uint32)((uint64)product >> 32) - ((sint32)scaled < 0 ? 0xFFFFFFFF : 0);
    top = offset - 95;
    bottom = offset - 78;
    w_u16(record_address + 0x852, (uint16)top);
    w_u16(record_address + 0x85A, (uint16)top);
    w_u16(record_address + 0x862, (uint16)bottom);
    w_u16(record_address + 0x86A, (uint16)bottom);
    return bottom;
}

uint32 brf_slide_panel_2(uint32 record_address, sint32 start, sint32 end)
{
    sint32 frame;
    uint32 scaled;
    uint32 offset;
    uint32 top;
    uint32 bottom;

    FUNCTION_MARKER(0x800C94E8, "brf");
    frame = r_s32(record_address + 0xD0);
    if (frame < start || end < frame)
    {
        return end < frame;
    }
    w_u8(record_address + 0x32, 1);
    scaled = ((uint32)frame - (uint32)start) * 66;
    offset = (uint32)((sint32)scaled / 4);
    top = offset - 95;
    bottom = offset - 78;
    w_u16(record_address + 0x878, (uint16)-142);
    w_u16(record_address + 0x87A, (uint16)top);
    w_u16(record_address + 0x880, (uint16)-30);
    w_u16(record_address + 0x882, (uint16)top);
    w_u16(record_address + 0x888, (uint16)-142);
    w_u16(record_address + 0x88A, (uint16)bottom);
    w_u16(record_address + 0x890, (uint16)-30);
    w_u16(record_address + 0x892, (uint16)bottom);
    return bottom;
}

uint32 brf_slide_panel_3(uint32 record_address, sint32 start, sint32 end)
{
    sint32 frame;
    uint32 scaled;
    sint64 product;
    uint32 high;
    uint32 offset;
    uint32 top;
    uint32 bottom;

    FUNCTION_MARKER(0x800C9560, "brf");
    frame = r_s32(record_address + 0xD0);
    if (frame < start || end < frame)
    {
        return end < frame;
    }
    scaled = ((uint32)frame - (uint32)start) * 86;
    product = (sint64)(sint32)scaled * 0x66666667;
    w_u8(record_address + 0x33, 1);
    w_u16(record_address + 0x8A0, (uint16)-142);
    w_u16(record_address + 0x8A8, (uint16)-26);
    w_u16(record_address + 0x8B0, (uint16)-142);
    w_u16(record_address + 0x8B8, (uint16)-26);
    high = (uint32)((uint64)product >> 32);
    offset = ((high >> 1) | (high & 0x80000000)) - ((sint32)scaled < 0 ? 0xFFFFFFFF : 0);
    top = offset - 95;
    bottom = offset - 78;
    w_u16(record_address + 0x8A2, (uint16)top);
    w_u16(record_address + 0x8AA, (uint16)top);
    w_u16(record_address + 0x8B2, (uint16)bottom);
    w_u16(record_address + 0x8BA, (uint16)bottom);
    return bottom;
}

uint32 brf_slide_panel_4(uint32 record_address, sint32 start, sint32 end)
{
    sint32 frame;
    uint32 offset;
    uint32 top;
    uint32 bottom;

    FUNCTION_MARKER(0x800C95F0, "brf");
    frame = r_s32(record_address + 0xD0);
    if (frame < start || end < frame)
    {
        return end < frame;
    }
    w_u8(record_address + 0x34, 1);
    offset = ((uint32)frame - (uint32)start) * 23;
    top = offset - 95;
    bottom = offset - 83;
    w_u16(record_address + 0x8C8, (uint16)-142);
    w_u16(record_address + 0x8CA, (uint16)top);
    w_u16(record_address + 0x8D0, (uint16)-86);
    w_u16(record_address + 0x8D2, (uint16)top);
    w_u16(record_address + 0x8D8, (uint16)-142);
    w_u16(record_address + 0x8DA, (uint16)bottom);
    w_u16(record_address + 0x8E0, (uint16)-86);
    w_u16(record_address + 0x8E2, (uint16)bottom);
    return bottom;
}

uint32 brf_enable_display_bytes(uint32 record_address)
{
    uint32 mode;

    FUNCTION_MARKER(0x800CA8C8, "brf");
    mode = r_u32(record_address + 0x80);
    w_u8(record_address + 0x35, 1);
    if (mode == 1)
    {
        w_u8(record_address + 0x36, 1);
        w_u8(record_address + 0x47, 1);
        w_u8(record_address + 0x48, 1);
    }
    w_u8(record_address + 0x45, 1);
    w_u8(record_address + 0x46, 1);
    return 1;
}

void brf_clear_secondary_display_bytes(uint32 record_address)
{
    FUNCTION_MARKER(0x800CA8F4, "brf");
    w_u8(record_address + 0x37, 0);
    w_u8(record_address + 0x38, 0);
    w_u8(record_address + 0x39, 0);
    w_u8(record_address + 0x3A, 0);
    w_u8(record_address + 0x3B, 0);
    w_u8(record_address + 0x49, 0);
    w_u8(record_address + 0x4A, 0);
    w_u8(record_address + 0x4B, 0);
    w_u8(record_address + 0x4C, 0);
    w_u8(record_address + 0x53, 0);
    w_u8(record_address + 0x54, 0);
}

uint32 brf_enable_secondary_display_bytes(uint32 record_address)
{
    uint32 first_mode;
    uint32 second_mode;

    FUNCTION_MARKER(0x800CA924, "brf");
    first_mode = r_u32(record_address + 0x88);
    w_u8(record_address + 0x37, 1);
    w_u8(record_address + 0x39, 1);
    w_u8(record_address + 0x3B, 1);
    if (first_mode == 1)
    {
        w_u8(record_address + 0x38, 1);
        w_u8(record_address + 0x49, 1);
        w_u8(record_address + 0x4A, 1);
    }
    second_mode = r_u32(record_address + 0x90);
    if (second_mode == 1)
    {
        w_u8(record_address + 0x3A, 1);
        w_u8(record_address + 0x4B, 1);
        w_u8(record_address + 0x4C, 1);
    }
    w_u8(record_address + 0x53, 1);
    w_u8(record_address + 0x54, 1);
    return second_mode;
}

void brf_clear_tertiary_display_bytes(uint32 record_address)
{
    FUNCTION_MARKER(0x800CA974, "brf");
    w_u8(record_address + 0x3C, 0);
    w_u8(record_address + 0x3D, 0);
    w_u8(record_address + 0x3E, 0);
    w_u8(record_address + 0x3F, 0);
    w_u8(record_address + 0x40, 0);
    w_u8(record_address + 0x41, 0);
    w_u8(record_address + 0x42, 0);
    w_u8(record_address + 0x43, 0);
    w_u8(record_address + 0x44, 0);
    w_u8(record_address + 0x4D, 0);
    w_u8(record_address + 0x4E, 0);
    w_u8(record_address + 0x4F, 0);
    w_u8(record_address + 0x50, 0);
    w_u8(record_address + 0x51, 0);
    w_u8(record_address + 0x52, 0);
    w_u8(record_address + 0x55, 0);
    w_u8(record_address + 0x56, 0);
}

uint32 brf_enable_tertiary_display_bytes(uint32 record_address)
{
    uint32 first_mode;
    uint32 second_mode;
    uint32 third_mode;

    FUNCTION_MARKER(0x800CA9BC, "brf");
    first_mode = r_u32(record_address + 0xA4);
    w_u8(record_address + 0x3C, 1);
    w_u8(record_address + 0x3D, 1);
    w_u8(record_address + 0x3E, 1);
    if (first_mode == 1)
    {
        w_u8(record_address + 0x3F, 1);
        w_u8(record_address + 0x4D, 1);
        w_u8(record_address + 0x4E, 1);
    }
    second_mode = r_u32(record_address + 0xB0);
    w_u8(record_address + 0x40, 1);
    w_u8(record_address + 0x41, 1);
    if (second_mode == 1)
    {
        w_u8(record_address + 0x42, 1);
        w_u8(record_address + 0x4F, 1);
        w_u8(record_address + 0x50, 1);
    }
    third_mode = r_u32(record_address + 0xB8);
    w_u8(record_address + 0x43, 1);
    if (third_mode == 1)
    {
        w_u8(record_address + 0x44, 1);
        w_u8(record_address + 0x51, 1);
        w_u8(record_address + 0x52, 1);
    }
    w_u8(record_address + 0x55, 1);
    w_u8(record_address + 0x56, 1);
    return third_mode;
}

uint32 brf_create(uint32 unused_name, uint32 where, sint32 unused_argc, uint32 unused_argv)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800CD510, "brf");
    (void)unused_name;
    (void)unused_argc;
    (void)unused_argv;
    w_u32(0x800ADB44, r_u32(0x800ADB44) | 0x000A6000);
    actor_address = actor_new(1, 0xFE8);
    if (actor_address == 0)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800CC068, 0x800CC0BC, 0x800E6CCC);
    if (brf_load_resources(actor_address, where) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 brf_reset_choice_states(uint32 record_address)
{
    uint32 index;

    FUNCTION_MARKER(0x800CEC64, "brf");
    w_u8(record_address + 0xA595, 0);
    w_u8(record_address + 0xA9A7, 0);
    for (index = 1; index < 15; ++index)
    {
        w_u8(record_address + index + 0xA9A7, 2);
    }
    return 0;
}

uint32 brf_clear_selected_choice_flags(uint32 record_address)
{
    uint32 selection;
    uint32 count;
    sint32 limit;

    FUNCTION_MARKER(0x800CF13C, "brf");
    selection = r_u32(record_address + 0xA588);
    w_u32(record_address + 0xAD5C, 0);
    limit = r_s16(0x800C5C70 + (selection << 1));
    if (limit <= 0)
    {
        return (uint32)limit;
    }
    count = 0;
    do
    {
        w_u8(record_address + count + 0xA597, 0);
        selection = r_u32(record_address + 0xA588);
        limit = r_s16(0x800C5C70 + (selection << 1));
        ++count;
    } while ((sint32)count < limit);
    return record_address + count;
}

uint32 brf_raise_quad(uint32 record_address, uint32 index)
{
    uint32 packet;
    uint32 first;
    uint32 second;
    uint32 third;
    uint32 fourth;

    FUNCTION_MARKER(0x800D0694, "brf");
    packet = record_address + 0x28C + index * 40;
    first = r_u16(packet + 0x0A);
    second = r_u16(packet + 0x12);
    first -= 12;
    w_u16(packet + 0x0A, (uint16)first);
    third = r_u16(packet + 0x1A);
    second -= 12;
    w_u16(packet + 0x12, (uint16)second);
    fourth = r_u16(packet + 0x22);
    third -= 12;
    fourth -= 12;
    w_u16(packet + 0x1A, (uint16)third);
    w_u16(packet + 0x22, (uint16)fourth);
    return packet;
}

uint32 brf_destroy(uint32 actor_address)
{
    uint32 primitive_address;
    uint32 stage_code;

    FUNCTION_MARKER(0x800CC0BC, "brf");
    primitive_address = r_u32(actor_address + 0x20);
    if (primitive_address != 0)
    {
        graphics_dequeue_primitive(primitive_address);
        graphics_free_primitive(primitive_address);
    }
    primitive_address = r_u32(actor_address + 0x24);
    if (primitive_address != 0)
    {
        graphics_dequeue_primitive(primitive_address);
        graphics_free_primitive(primitive_address);
    }
    restore_resident_memory_top();
    clear_cached_resource_keys();
    reset_graphics_cache();
    stage_code = string_code(0x800E6B90);
    stage_set_request(stage_code, 0x800E6B90);
    w_u32(0x800ADB48, 1);
    return 1;
}

uint32 brf_copy_render_packets(uint32 actor_address)
{
    uint32 bank;
    uint32 frame;
    uint32 primitive;
    uint32 packet;
    uint32 source_packet;
    uint32 flag_offset;
    uint32 packet_count;
    uint32 index;
    uint32 block;
    uint32 source;
    uint32 destination;
    uint32 word_0;
    uint32 word_1;
    uint32 word_2;
    uint32 word_3;
    uint32 flag;

    FUNCTION_MARKER(0x800CBF3C, "brf");
    for (bank = 0; bank < 2; ++bank)
    {
        source_packet = actor_address + (bank == 0 ? 0x780 : 0xE60);
        flag_offset = bank == 0 ? 0x2C : 0x58;
        packet_count = bank == 0 ? 44 : 9;
        frame = r_u32(0x800AE0A0);
        primitive = r_u32(actor_address + (bank == 0 ? 0x20 : 0x24));
        packet = r_u32(primitive + (frame << 2) + 0x40);
        for (index = 0; index < packet_count; ++index)
        {
            source = source_packet;
            destination = packet;
            for (block = 0; block < 2; ++block)
            {
                word_0 = r_u32(source);
                word_1 = r_u32(source + 4);
                word_2 = r_u32(source + 8);
                word_3 = r_u32(source + 0x0C);
                w_u32(destination, word_0);
                w_u32(destination + 4, word_1);
                w_u32(destination + 8, word_2);
                w_u32(destination + 0x0C, word_3);
                source += 0x10;
                destination += 0x10;
            }
            word_0 = r_u32(source);
            word_1 = r_u32(source + 4);
            w_u32(destination, word_0);
            w_u32(destination + 4, word_1);
            source_packet += 0x28;
            flag = r_u8(actor_address + index + flag_offset);
            w_u16(packet, (uint16)(flag << 8));
            packet += 0x28;
        }
    }
    return 0;
}

uint32 brf_crossfade_quads(uint32 actor_address, sint32 duration, uint32 first_index, uint32 second_index)
{
    sint32 counter;
    uint32 numerator;
    uint32 ratio;
    uint32 packet;
    uint32 complement;
    uint32 result;

    FUNCTION_MARKER(0x800D06DC, "brf");
    counter = r_s32(actor_address + 0xAD30);
    if (duration >= counter)
    {
        numerator = (uint32)counter << 7;
        if (duration == 0)
        {
            xport_mips_break(7);
        }
        if (duration == -1 && numerator == 0x80000000)
        {
            xport_mips_break(6);
        }
        ratio = (uint32)((sint64)(sint32)numerator / duration);
        packet = actor_address + 0x28C + first_index * 40;
        complement = 128 - ratio;
        w_u8(packet + 4, (uint8)complement);
        w_u8(packet + 5, (uint8)complement);
        w_u8(packet + 6, (uint8)complement);
        packet = actor_address + 0x28C + second_index * 40;
        w_u8(packet + 4, (uint8)ratio);
        w_u8(packet + 5, (uint8)ratio);
        w_u8(packet + 6, (uint8)ratio);
    }
    result = r_u32(actor_address + 0xAD30) + 1;
    w_u32(actor_address + 0xAD30, result);
    return result;
}

uint32 brf_fade_three_quads(uint32 actor_address, uint32 first_index, uint32 second_index, uint32 third_index)
{
    sint32 counter;
    uint32 factor;
    uint32 first_packet;
    uint32 second_packet;
    uint32 third_packet;
    uint32 product;
    uint32 first_color;
    uint32 second_color;
    uint32 third_color;

    FUNCTION_MARKER(0x800D0794, "brf");
    counter = r_s32(actor_address + 0xAD30);
    if (counter >= 17)
    {
        return 0;
    }
    first_packet = actor_address + 0x28C + first_index * 40;
    factor = 16 - (uint32)counter;
    product = (uint32)r_u8(first_packet + 4) * factor;
    first_color = (uint32)((sint32)product / 16);
    third_color = (uint32)counter << 3;
    second_packet = actor_address + 0x28C + second_index * 40;
    product = (uint32)r_u8(second_packet + 4) * factor;
    second_color = (uint32)((sint32)product / 16);
    w_u8(first_packet + 4, (uint8)first_color);
    w_u8(first_packet + 5, (uint8)first_color);
    w_u8(first_packet + 6, (uint8)first_color);
    w_u8(second_packet + 4, (uint8)second_color);
    w_u8(second_packet + 5, (uint8)second_color);
    w_u8(second_packet + 6, (uint8)second_color);
    third_packet = actor_address + 0x28C + third_index * 40;
    w_u8(third_packet + 4, (uint8)third_color);
    w_u8(third_packet + 5, (uint8)third_color);
    w_u8(third_packet + 6, (uint8)third_color);
    return third_packet;
}

uint32 brf_fade_two_quads(uint32 actor_address, uint32 first_index, uint32 second_index)
{
    sint32 counter;
    uint32 factor;
    uint32 first_packet;
    uint32 second_packet;
    uint32 product;
    uint32 first_color;
    uint32 second_color;

    FUNCTION_MARKER(0x800D084C, "brf");
    counter = r_s32(actor_address + 0xAD30);
    if (counter >= 17)
    {
        return 0;
    }
    first_packet = actor_address + 0x28C + first_index * 40;
    factor = 16 - (uint32)counter;
    product = (uint32)r_u8(first_packet + 4) * factor;
    first_color = (uint32)((sint32)product / 16);
    second_packet = actor_address + 0x28C + second_index * 40;
    product = (uint32)r_u8(second_packet + 4) * factor;
    second_color = (uint32)((sint32)product / 16);
    w_u8(first_packet + 4, (uint8)first_color);
    w_u8(first_packet + 5, (uint8)first_color);
    w_u8(first_packet + 6, (uint8)first_color);
    w_u8(second_packet + 4, (uint8)second_color);
    w_u8(second_packet + 5, (uint8)second_color);
    w_u8(second_packet + 6, (uint8)second_color);
    return second_color;
}

uint32 brf_brighten_quad(uint32 actor_address, uint32 index)
{
    sint32 counter;
    uint32 color;
    uint32 packet;

    FUNCTION_MARKER(0x800D08E4, "brf");
    counter = r_s32(actor_address + 0xAD30);
    if (counter >= 17)
    {
        return 0;
    }
    color = (uint32)counter << 3;
    packet = actor_address + 0x28C + index * 40;
    w_u8(packet + 4, (uint8)color);
    w_u8(packet + 5, (uint8)color);
    w_u8(packet + 6, (uint8)color);
    return packet;
}

uint32 brf_initialize_textured_quad(uint32 actor_address, uint32 texture_hash, uint32 packet_address, uint32 x0, uint32 y0, uint32 x1, uint32 y1, uint32 semi_transparent, uint32 uv_mode)
{
    uint32 texture_address;
    uint32 u0;
    uint32 v0;
    uint32 width;
    uint32 height;
    uint32 u1;
    uint32 v1;
    uint32 result;

    FUNCTION_MARKER(0x800CC1D8, "brf");
    initialize_quad(actor_address, packet_address, x0, y0, x1, y1, semi_transparent);
    texture_address = find_texture(texture_hash);
    if (uv_mode > 3)
        return 3;

    u0 = r_u8(texture_address + 8);
    width = r_u8(texture_address + 0x0A);
    v0 = r_u8(texture_address + 9);
    height = r_u8(texture_address + 0x0B);
    u1 = u0 + width + (uv_mode < 2 ? 1 : 0);
    w_u8(packet_address + 0x0D, v0);
    w_u8(packet_address + 0x15, v0);
    v1 = v0 + height + ((uv_mode & 1) == 0 ? 1 : 0);
    w_u8(packet_address + 0x0C, u0);
    w_u8(packet_address + 0x14, u1);
    w_u8(packet_address + 0x1C, u0);
    w_u8(packet_address + 0x1D, v1);
    w_u8(packet_address + 0x24, u1);
    w_u8(packet_address + 0x25, v1);
    result = r_u16(texture_address + 4);
    w_u16(packet_address + 0x16, result);
    result = r_u16(texture_address + 6);
    w_u16(packet_address + 0x0E, result);
    return result;
}

sint32 brf_load_resources(uint32 actor_address, uint32 where)
{
    static const struct QUAD_SETUP
    {
        uint32 name_address;
        sint32 x0;
        sint32 y0;
        sint32 x1;
        sint32 y1;
        uint32 semi_transparent;
        uint32 uv_mode;
    } quads[53] =
    {
        { 0x800E6B98, 0, 0, 0, 0, 0, 0 },
        { 0x800E6BA4, 0, 0, 0, 0, 0, 0 },
        { 0x800E6BB0, 0, 0, 0, 0, 1, 0 },
        { 0x800E6BB0, 0, 0, 0, 0, 1, 0 },
        { 0x800E6BB8, 0, 0, 0, 0, 1, 0 },
        { 0x800E6BC0, 0, 0, 0, 0, 1, 0 },
        { 0x800E6BC8, 0, 0, 0, 0, 1, 0 },
        { 0x800E6BD0, 0, 0, 0, 0, 1, 0 },
        { 0x800E6BD8, 0, 0, 0, 0, 1, 0 },
        { 0x800E6BE0, 0, 0, 0, 0, 1, 0 },
        { 0x800E6BE8, 29, 0, 81, 0, 1, 0 },
        { 0x800E6BF0, 10, -47, 122, -34, 1, 0 },
        { 0x800E6BF8, 29, 0, 101, 0, 1, 0 },
        { 0x800E6C00, 10, -27, 82, -14, 1, 0 },
        { 0x800E6C08, 29, 0, 61, 0, 1, 0 },
        { 0x800E6C10, 10, -7, 62, 6, 1, 0 },
        { 0x800E6C18, 10, -67, 58, -54, 1, 0 },
        { 0x800E6C20, 10, -47, 102, -34, 1, 0 },
        { 0x800E6C28, 10, -7, 130, 6, 1, 0 },
        { 0x800E6C30, 29, 0, 149, 0, 1, 0 },
        { 0x800E6C38, 10, -27, 138, -14, 1, 0 },
        { 0x800E6C40, 10, 13, 130, 26, 1, 0 },
        { 0x800E6C48, 29, 0, 145, 0, 1, 0 },
        { 0x800E6C50, 10, 33, 94, 46, 1, 0 },
        { 0x800E6C58, 29, 0, 97, 0, 1, 0 },
        { 0x800E6C60, 0, 0, 0, 0, 1, 2 },
        { 0x800E6C6C, 0, 0, 0, 0, 1, 1 },
        { 0x800E6C60, 14, 0, 22, 0, 1, 2 },
        { 0x800E6C6C, 13, 0, 17, 0, 1, 1 },
        { 0x800E6C60, 14, 0, 22, 0, 1, 2 },
        { 0x800E6C6C, 13, 0, 17, 0, 1, 1 },
        { 0x800E6C60, 14, 0, 22, 0, 1, 2 },
        { 0x800E6C6C, 13, 0, 17, 0, 1, 1 },
        { 0x800E6C60, 14, 0, 22, 0, 1, 2 },
        { 0x800E6C6C, 13, 0, 17, 0, 1, 1 },
        { 0x800E6C60, 14, 0, 22, 0, 1, 2 },
        { 0x800E6C6C, 13, 0, 17, 0, 1, 1 },
        { 0x800E6C60, 14, 0, 22, 0, 1, 2 },
        { 0x800E6C6C, 13, 0, 17, 0, 1, 1 },
        { 0x800E6C60, 0, 0, 0, 0, 1, 2 },
        { 0x800E6C6C, 0, 0, 0, 0, 1, 1 },
        { 0x800E6C60, 0, 0, 0, 0, 1, 2 },
        { 0x800E6C6C, 0, 0, 0, 0, 1, 1 },
        { 0x800E6C78, 0, 0, 0, 0, 0, 0 },
        { 0x800E6C84, 0, 0, 0, 0, 1, 0 },
        { 0x800E6C8C, 0, 0, 0, 0, 1, 0 },
        { 0x800E6C94, 0, 0, 0, 0, 1, 0 },
        { 0x800E6C9C, 0, 0, 0, 0, 1, 0 },
        { 0x800E6CA4, 0, 0, 0, 0, 1, 2 },
        { 0x800E6CAC, 0, 0, 0, 0, 1, 2 },
        { 0x800E6CB4, 0, 0, 0, 0, 1, 1 },
        { 0x800E6CBC, 0, 0, 0, 0, 1, 1 },
        { 0x800E6CC4, 0, 0, 0, 0, 1, 3 }
    };
    uint32 index;
    uint32 parameter_address;
    uint32 value;
    uint32 primitive_address;
    uint32 packet_address;
    uint32 texture_hash;
    uint32 red;
    uint32 green;
    uint32 blue;

    FUNCTION_MARKER(0x800CC360, "brf");
    w_u32(0x800AE130, where);
    w_u32(actor_address + 0x28, 0x800B2D60);
    w_u32(actor_address + 0xE0, where);
    if (gcl_get_option('v'))
    {
        for (index = 0; index < 19; ++index)
        {
            parameter_address = gcl_next_parameter();
            value = gcl_parameter_to_int(parameter_address);
            w_u32(actor_address + 0x730 + index * 4, value);
        }
    }
    if (gcl_get_option('l'))
    {
        parameter_address = gcl_next_parameter();
        value = gcl_parameter_to_int(parameter_address);
        w_u32(actor_address + 0x78, value);
        w_u32(actor_address + 0xD4, value);
    }
    if (gcl_get_option('z'))
    {
        parameter_address = gcl_next_parameter();
        value = gcl_parameter_to_int(parameter_address);
        w_u32(actor_address + 0x7C, value);
    }
    if (gcl_get_option('f'))
    {
        for (index = 0; index < 16; ++index)
        {
            parameter_address = gcl_next_parameter();
            value = gcl_parameter_to_int(parameter_address);
            w_u32(actor_address + 0x80 + index * 4, value);
        }
    }
    if (gcl_get_option('g'))
    {
        parameter_address = gcl_next_parameter();
        value = gcl_parameter_to_int(parameter_address);
        w_u32(actor_address + 0xFCC, value);
    }
    if (gcl_get_option('h'))
    {
        parameter_address = gcl_next_parameter();
        value = gcl_parameter_to_int(parameter_address);
        w_u32(actor_address + 0xFD0, value);
    }
    if (gcl_get_option('e'))
    {
        parameter_address = gcl_next_parameter();
        value = gcl_parameter_to_int(parameter_address);
    }
    else
        value = 0xFFFFFFFF;
    w_u32(actor_address + 0xFC8, value);

    primitive_address = graphics_new_primitive(0x812, 44, 0, 0, 0);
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

    for (index = 0; index < 53; ++index)
    {
        texture_hash = string_code(quads[index].name_address);
        packet_address = actor_address + 0x780 + index * 40;
        brf_initialize_textured_quad(actor_address, texture_hash, packet_address,
            (uint32)quads[index].x0, (uint32)quads[index].y0,
            (uint32)quads[index].x1, (uint32)quads[index].y1,
            quads[index].semi_transparent, quads[index].uv_mode);
        if (index >= 2 && index <= 42)
        {
            if (index <= 4)
            {
                red = 90;
                green = 105;
                blue = 95;
            }
            else if (index <= 24)
            {
                red = 120;
                green = 190;
                blue = 155;
            }
            else
            {
                red = 100;
                green = 150;
                blue = 115;
            }
            w_u8(packet_address + 4, red);
            w_u8(packet_address + 5, green);
            w_u8(packet_address + 6, blue);
        }
        if (index < 52)
            w_u8(actor_address + 0x2C + index, 0);
    }
    value = r_u32(actor_address + 0x78);
    w_u32(actor_address + 0x68, 11);
    w_u8(actor_address + 0x60, 0);
    w_u32(actor_address + 0x64, 9);
    w_u32(actor_address + 0x6C, 16);
    w_u32(actor_address + 0xCC, 0);
    if (value)
    {
        w_u32(actor_address + 0x70, 25);
        brf_dim_completed_entries(actor_address);
    }
    else
        w_u32(actor_address + 0x70, 0);
    w_u32(actor_address + 0x74, 5);
    w_u32(actor_address + 0xD0, 0);
    w_u32(actor_address + 0xFE4, 0);
    brf_clear_four_words(actor_address);
    brf_clear_two_word_arrays(actor_address);
    function_80034b24(0xFF000007, 0);
    return 0;
}

uint32 brf_dim_completed_entries(uint32 actor_address)
{
    static const uint32 pair_flags[6] = { 0x84, 0x8C, 0x94, 0xA8, 0xB4, 0xBC };
    uint32 index;
    uint32 packet_address;
    uint32 result;
    uint32 last_flag;

    FUNCTION_MARKER(0x800C8E14, "brf");
    for (index = 0; index < 16; ++index)
    {
        if (r_u32(actor_address + 0x80 + index * 4) == 1)
        {
            packet_address = actor_address + 0x8E8 + index * 40;
            w_u8(packet_address + 4, 90);
            w_u8(packet_address + 5, 105);
            w_u8(packet_address + 6, 95);
        }
    }
    for (index = 0; index < 6; ++index)
    {
        if (r_u32(actor_address + pair_flags[index]) == 1)
        {
            packet_address = actor_address + 0xBB8 + index * 80;
            w_u8(packet_address + 4, 90);
            w_u8(packet_address + 5, 105);
            w_u8(packet_address + 6, 95);
            w_u8(packet_address + 44, 90);
            w_u8(packet_address + 45, 105);
            w_u8(packet_address + 46, 95);
        }
    }
    if (r_u32(actor_address + 0x80) == 1 && r_u32(actor_address + 0x84) == 1)
    {
        w_u8(actor_address + 0x84C, 90);
        w_u8(actor_address + 0x84D, 105);
        w_u8(actor_address + 0x84E, 95);
    }
    if (r_u32(actor_address + 0x88) == 1 && r_u32(actor_address + 0x8C) == 1 &&
        r_u32(actor_address + 0x90) == 1 && r_u32(actor_address + 0x94) == 1 &&
        r_u32(actor_address + 0x98) == 1)
    {
        w_u8(actor_address + 0x874, 90);
        w_u8(actor_address + 0x875, 105);
        w_u8(actor_address + 0x876, 95);
    }

    if (r_u32(actor_address + 0x9C) != 1)
        return 1;
    result = r_u32(actor_address + 0xA0);
    if (result != 1)
        return result;
    if (r_u32(actor_address + 0xA4) != 1)
        return result;
    result = r_u32(actor_address + 0xA8);
    if (result != 1)
        return result;
    if (r_u32(actor_address + 0xAC) != 1)
        return result;
    result = r_u32(actor_address + 0xB0);
    if (result != 1)
        return result;
    if (r_u32(actor_address + 0xB4) != 1)
        return result;
    if (r_u32(actor_address + 0xB8) != 1)
        return result;
    last_flag = r_u32(actor_address + 0xBC);
    result = 90;
    if (last_flag == 1)
    {
        w_u8(actor_address + 0x89C, 90);
        w_u8(actor_address + 0x89D, 105);
        w_u8(actor_address + 0x89E, 95);
        result = 95;
    }
    return result;
}

uint32 brf_create_choice_actors(uint32 actor_address)
{
    uint32 selection;
    uint32 parameters0;
    uint32 parameters1;
    uint32 frame_count;
    uint32 second_count;
    uint32 first_count;
    uint32 where;
    uint32 result;

    FUNCTION_MARKER(0x800C7998, "brf");
    selection = r_u32(actor_address + 0xCC);
    parameters0 = r_u32(0x800C5BD8 + selection * 8);
    parameters1 = r_u32(0x800C5BDC + selection * 8);
    frame_count = r_u32(0x800C5B4C + selection * 4);
    w_u32(actor_address + 0x77C, frame_count);
    frame_count = r_u32(actor_address + 0x77C);
    second_count = r_u32(actor_address + 0x72C);
    where = r_u32(actor_address + 0xE0);
    first_count = r_u32(actor_address + 0x528);
    result = brf_create_graph(where, first_count, actor_address + 0x428,
        actor_address + 0x128, selection, frame_count, second_count,
        actor_address + 0x62C, actor_address + 0x52C);
    frame_count = r_u32(actor_address + 0x77C);
    w_u32(actor_address + 0xD8, result);
    frame_count -= 100;
    where = r_u32(actor_address + 0xE0);
    result = brf_create_counter(where, parameters0 & 0xFF, (parameters0 >> 8) & 0xFF,
        (parameters0 >> 16) & 0xFF, frame_count, parameters0 >> 24,
        (sint16)(uint16)parameters1, (sint16)(uint16)(parameters1 >> 16));
    w_u32(actor_address + 0xDC, result);
    return result;
}

uint32 brf_create_graph(uint32 where, uint32 first_count, uint32 first_array_address, uint32 records_address, uint32 selection, uint32 frame_count, uint32 second_count, uint32 second_array_address, uint32 extra_array_address)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800E565C, "brf");
    actor_address = actor_new(5, 0xADC8);
    if (!actor_address)
        return 0;
    actor_set_named(actor_address, 0x800E342C, 0x800E3498, 0x800E7DBC);
    if (brf_load_graph(actor_address, where, first_count, first_array_address,
        records_address, selection, frame_count, second_count,
        second_array_address, extra_array_address) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 brf_create_counter(uint32 where, uint32 value0, uint32 value1, uint32 value2, uint32 frame_count, uint32 value3, sint32 value4, sint32 value5)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800E6764, "brf");
    actor_address = actor_new(5, 0x2EC);
    if (!actor_address)
        return 0;
    actor_set_named(actor_address, 0x800E5BB0, 0x800E5F20, 0x800E7DF0);
    if (brf_load_counter(actor_address, where, value0, value1, value2,
        frame_count, value3, value4, value5) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

sint32 brf_load_graph(uint32 actor_address, uint32 where, uint32 first_count, uint32 first_array_address, uint32 records_address, uint32 selection, uint32 frame_count, uint32 second_count, uint32 second_array_address, uint32 extra_array_address)
{
    FUNCTION_MARKER(0x800E5548, "brf");
    (void)frame_count;
    w_u32(actor_address + 0xAD10, first_count);
    w_u32(actor_address + 0xAD0C, first_array_address);
    w_u32(actor_address + 0xAD00, 0x800B2D60);
    w_u32(actor_address + 0xAD04, where);
    w_u32(actor_address + 0xAD28, 0);
    w_u32(actor_address + 0xAD5C, 0);
    w_u32(actor_address + 0xADB0, 0);
    w_u32(actor_address + 0xADB8, 100);
    w_u8(actor_address + 0xADC4, 0);
    w_u32(0x800AE130, where);
    w_u32(actor_address + 0xA588, selection);
    w_u32(actor_address + 0xAD08, records_address);
    w_u32(actor_address + 0xAD14, second_count);
    w_u32(actor_address + 0xAD18, second_array_address);
    w_u32(actor_address + 0xAD1C, extra_array_address);
    brf_load_graph_primitives(actor_address);
    brf_build_graph_entries(actor_address, selection);
    return 0;
}

uint32 brf_initialize_counter_quad(uint32 texture_hash, uint32 packet_address, uint32 x0, uint32 y0, uint32 x1, uint32 y1, uint32 semi_transparent, uint32 uv_mode)
{
    uint32 texture_address;
    uint32 u0;
    uint32 v0;
    uint32 width;
    uint32 height;
    uint32 u1;
    uint32 v1;
    uint32 result;

    FUNCTION_MARKER(0x800E5F60, "brf");
    texture_address = find_texture(texture_hash);
    w_u8(packet_address + 3, 9);
    w_u8(packet_address + 7, 0x2C);
    w_u8(packet_address + 4, 255);
    w_u16(packet_address + 0x0A, y0);
    w_u16(packet_address + 0x12, y0);
    w_u8(packet_address + 5, 208);
    w_u8(packet_address + 6, 208);
    w_u16(packet_address + 8, x0);
    w_u16(packet_address + 0x18, x0);
    w_u16(packet_address + 0x10, x1);
    w_u16(packet_address + 0x1A, y1);
    w_u16(packet_address + 0x20, x1);
    w_u16(packet_address + 0x22, y1);
    SetSemiTrans(psx_addr(packet_address, 8), semi_transparent);
    if (uv_mode > 2)
        return 2;
    if (uv_mode == 1)
    {
        width = r_u8(texture_address + 0x0A) + 1;
        height = r_u8(texture_address + 0x0B) + 1;
        u0 = r_u8(texture_address + 8);
        v0 = r_u8(texture_address + 9);
        w_u8(packet_address + 0x0C, u0);
        w_u8(packet_address + 0x1C, u0);
        w_u8(packet_address + 0x0D, v0);
        w_u8(packet_address + 0x15, v0);
        v1 = v0 + height;
        w_u8(packet_address + 0x1D, v1);
        w_u8(packet_address + 0x25, v1);
        u1 = u0 + width / 10;
        w_u8(packet_address + 0x14, u1);
        w_u8(packet_address + 0x24, u1);
    }
    else
    {
        u0 = r_u8(texture_address + 8);
        width = r_u8(texture_address + 0x0A);
        v0 = r_u8(texture_address + 9);
        height = r_u8(texture_address + 0x0B);
        u1 = u0 + width + 1;
        w_u8(packet_address + 0x0D, v0);
        w_u8(packet_address + 0x15, v0);
        v1 = v0 + height + (uv_mode == 0 ? 1 : 0);
        w_u8(packet_address + 0x0C, u0);
        w_u8(packet_address + 0x14, u1);
        w_u8(packet_address + 0x1C, u0);
        w_u8(packet_address + 0x1D, v1);
        w_u8(packet_address + 0x24, u1);
        w_u8(packet_address + 0x25, v1);
    }
    result = r_u16(texture_address + 4);
    w_u16(packet_address + 0x16, result);
    result = r_u16(texture_address + 6);
    w_u16(packet_address + 0x0E, result);
    return result;
}

uint32 brf_set_counter_digit(uint32 actor_address, uint32 packet_address, uint32 digit, sint32 segments)
{
    uint32 width;
    uint32 product;
    uint32 left;
    uint32 right;
    uint32 u0;
    uint32 v0;
    uint32 height;
    uint32 result;

    FUNCTION_MARKER(0x800E57AC, "brf");
    width = r_u32(actor_address + 0x58);
    product = width * digit;
    if (segments == 0)
        xport_mips_break(7);
    if (segments == -1 && product == 0x80000000)
        xport_mips_break(6);
    left = (uint32)((sint64)(sint32)product / segments);
    product = width * (digit + 1);
    if (segments == 0)
        xport_mips_break(7);
    if (segments == -1 && product == 0x80000000)
        xport_mips_break(6);
    right = (uint32)((sint64)(sint32)product / segments);
    u0 = r_u32(actor_address + 0x54);
    v0 = r_u32(actor_address + 0x5C);
    height = r_u32(actor_address + 0x60);
    w_u8(packet_address + 0x0D, v0);
    w_u8(packet_address + 0x15, v0);
    result = v0 + height;
    w_u8(packet_address + 0x1D, result);
    w_u8(packet_address + 0x25, result);
    left += u0;
    w_u8(packet_address + 0x0C, left);
    w_u8(packet_address + 0x1C, left);
    right += u0;
    w_u8(packet_address + 0x14, right);
    w_u8(packet_address + 0x24, right);
    return result;
}

sint32 brf_load_counter(uint32 actor_address, uint32 where, uint32 value0, uint32 value1, uint32 value2, uint32 frame_count, uint32 value3, sint32 value4, sint32 value5)
{
    static const struct COUNTER_QUAD_SETUP
    {
        uint32 name_address;
        sint32 x0;
        sint32 y0;
        sint32 x1;
        sint32 y1;
        uint32 uv_mode;
    } extra_quads[4] =
    {
        { 0x800E7DD4, -160, -104, 160, -54, 2 },
        { 0x800E7DD4, -160, -104, 160, -103, 2 },
        { 0x800E7DDC, 36, -80, 120, -69, 0 },
        { 0x800E7DE4, 20, -65, 120, -54, 0 }
    };
    static const uint32 digit_packets[8] = { 0x68, 0x90, 0xE0, 0x108, 0x158, 0x180, 0x1D0, 0x1F8 };
    uint32 primitive_address;
    uint32 texture_hash;
    uint32 texture_address;
    uint32 packet_address;
    uint32 index;
    uint32 mode;
    uint32 value;
    sint32 x0;
    sint32 quotient;

    FUNCTION_MARKER(0x800E6134, "brf");
    w_u32(0x800AE130, where);
    primitive_address = graphics_new_primitive(0x812, 15, 0, 0, 0);
    if (primitive_address)
    {
        graphics_queue_primitive(primitive_address);
        value = r_u32(0x800AE130);
        w_u16(primitive_address + 0x28, value);
    }
    w_u32(actor_address + 0x20, primitive_address);
    for (index = 0; index < 11; ++index)
    {
        mode = index % 3 == 2 ? 0 : 1;
        texture_hash = string_code(mode ? 0x800E7DC8 : 0x800E7DD0);
        packet_address = actor_address + 0x68 + index * 40;
        x0 = -30 - (sint32)index * 12;
        brf_initialize_counter_quad(texture_hash, packet_address, (uint32)x0,
            (uint32)-100, (uint32)(x0 + 12), (uint32)-87, 1, mode);
        w_u8(actor_address + 0x24 + index, 1);
    }
    texture_hash = string_code(0x800E7DC8);
    texture_address = find_texture(texture_hash);
    value = r_u8(texture_address + 8);
    w_u32(actor_address + 0x54, value);
    value = r_u8(texture_address + 0x0A) + 1;
    w_u32(actor_address + 0x58, value);
    value = r_u8(texture_address + 9);
    w_u32(actor_address + 0x5C, value);
    value = r_u8(texture_address + 0x0B) + 1;
    w_u32(actor_address + 0x60, value);
    for (index = 0; index < 4; ++index)
    {
        texture_hash = string_code(extra_quads[index].name_address);
        packet_address = actor_address + 0x220 + index * 40;
        brf_initialize_counter_quad(texture_hash, packet_address,
            (uint32)extra_quads[index].x0, (uint32)extra_quads[index].y0,
            (uint32)extra_quads[index].x1, (uint32)extra_quads[index].y1,
            1, extra_quads[index].uv_mode);
        if (index < 2)
        {
            w_u8(packet_address + 4, 15);
            w_u8(packet_address + 5, 15);
            w_u8(packet_address + 6, 15);
        }
        else
        {
            w_u8(packet_address + 4, 255);
            w_u8(packet_address + 5, 208);
            w_u8(packet_address + 6, 208);
        }
        w_u8(actor_address + 0x2F + index, 0);
    }
    w_u32(actor_address + 0x34, 0);
    w_u32(actor_address + 0x38, 1);
    quotient = (sint32)value2 / 10;
    w_u32(actor_address + 0x40, (uint32)quotient);
    w_u32(actor_address + 0x3C, value2 - (uint32)quotient * 10);
    quotient = (sint32)value1 / 10;
    w_u32(actor_address + 0x44, value1 - (uint32)quotient * 10);
    w_u32(actor_address + 0x48, (uint32)quotient);
    quotient = (sint32)value0 / 10;
    w_u32(actor_address + 0x50, (uint32)quotient);
    w_u32(actor_address + 0x4C, value0 - (uint32)quotient * 10);
    for (index = 0; index < 8; ++index)
    {
        value = index < 2 ? 0 : r_u32(actor_address + 0x3C + (index - 2) * 4);
        brf_set_counter_digit(actor_address, actor_address + digit_packets[index], value, 10);
    }
    w_u32(actor_address + 0x2C0, 0x800B2D60);
    w_u32(actor_address + 0x2C4, 0);
    w_u32(actor_address + 0x2C8, frame_count);
    w_u32(actor_address + 0x2CC, 0);
    w_u32(actor_address + 0x2E8, 0);
    w_u32(actor_address + 0x2D0, value3);
    w_u32(actor_address + 0x2D4, (uint32)value4);
    w_u32(actor_address + 0x2D8, (uint32)value5);
    w_u32(actor_address + 0x2E4, 0);
    return 0;
}

uint32 brf_check_counter_skip(uint32 actor_address)
{
    sint32 age;
    uint32 pad_address;
    uint32 buttons;
    uint32 ended;

    FUNCTION_MARKER(0x800E5758, "brf");
    age = r_s32(actor_address + 0x34);
    pad_address = r_u32(actor_address + 0x2C0);
    buttons = r_u16(pad_address + 2);
    if (age < 51)
        return 1;
    ended = r_u32(actor_address + 0x2CC);
    buttons &= 0x40;
    if (ended)
        return buttons;
    if (buttons)
    {
        w_u32(actor_address + 0x2C4, 0);
        w_u32(actor_address + 0x2CC, 1);
        w_u32(actor_address + 0x2E8, 0);
        w_u8(actor_address + 0x2F, 0);
        w_u8(actor_address + 0x30, 0);
        w_u8(actor_address + 0x31, 0);
        w_u8(actor_address + 0x32, 0);
    }
    return 1;
}

uint32 brf_scroll_counter_panel(uint32 unused_actor, uint32 packet_address)
{
    uint32 y0;
    uint32 y1;
    uint32 y2;
    uint32 result;
    sint32 top;

    FUNCTION_MARKER(0x800E5964, "brf");
    (void)unused_actor;
    y0 = r_u16(packet_address + 0x0A);
    y2 = r_u16(packet_address + 0x1A);
    w_u16(packet_address + 0x0A, y0 + 1);
    y1 = r_u16(packet_address + 0x12);
    w_u16(packet_address + 0x1A, y2 + 1);
    top = r_s16(packet_address + 0x0A);
    w_u16(packet_address + 0x12, y1 + 1);
    result = r_u16(packet_address + 0x22) + 1;
    w_u16(packet_address + 0x22, result);
    if (top >= 128)
    {
        w_u16(packet_address + 0x0A, (uint16)-154);
        w_u16(packet_address + 0x12, (uint16)-154);
        w_u16(packet_address + 0x1A, (uint16)-104);
        w_u16(packet_address + 0x22, (uint16)-104);
        return (uint32)-104;
    }
    return result;
}

uint32 brf_scroll_counter_line(uint32 actor_address, uint32 packet_address)
{
    uint32 step;
    uint32 y0;
    uint32 y1;
    uint32 y2;
    uint32 y3;

    FUNCTION_MARKER(0x800E59C0, "brf");
    step = (r_u32(actor_address + 0x34) & 1) ? 2 : 1;
    y0 = r_u16(packet_address + 0x0A);
    y1 = r_u16(packet_address + 0x12);
    w_u16(packet_address + 0x0A, y0 + step);
    y2 = r_u16(packet_address + 0x1A);
    w_u16(packet_address + 0x12, y1 + step);
    y3 = r_u16(packet_address + 0x22);
    w_u16(packet_address + 0x1A, y2 + step);
    w_u16(packet_address + 0x22, y3 + step);
    if (r_s16(packet_address + 0x0A) >= 128)
    {
        w_u16(packet_address + 0x0A, (uint16)-128);
        w_u16(packet_address + 0x12, (uint16)-128);
        w_u16(packet_address + 0x1A, (uint16)-127);
        w_u16(packet_address + 0x22, (uint16)-127);
        return (uint32)-127;
    }
    return (uint32)-128;
}

uint32 brf_pulse_counter_label(uint32 actor_address, uint32 index)
{
    uint32 state;
    uint32 counter;
    uint32 step;
    uint32 packet_address;
    uint32 result;

    FUNCTION_MARKER(0x800E5A60, "brf");
    if (r_s32(actor_address + 0x34) < 50)
        return 1;
    state = r_u32(actor_address + 0x2DC);
    packet_address = actor_address + 0x68 + index * 40;
    switch (state)
    {
    case 0:
        w_u8(packet_address + 4, 255);
        w_u8(packet_address + 5, 208);
        w_u8(packet_address + 6, 208);
        if (r_s32(actor_address + 0x2E0) >= 40)
        {
            w_u32(actor_address + 0x2DC, 1);
            w_u32(actor_address + 0x2E0, 0);
        }
        break;
    case 1:
        counter = r_u32(actor_address + 0x2E0);
        step = counter * 6;
        w_u8(packet_address + 4, ~step);
        w_u8(packet_address + 5, 208 - step);
        w_u8(packet_address + 6, 208 - step);
        if (r_s32(actor_address + 0x2E0) >= 32)
        {
            w_u32(actor_address + 0x2DC, 2);
            w_u32(actor_address + 0x2E0, 0);
        }
        break;
    case 2:
        counter = r_u32(actor_address + 0x2E0);
        step = counter * 6;
        w_u8(packet_address + 4, step + 63);
        w_u8(packet_address + 5, step + 16);
        w_u8(packet_address + 6, step + 16);
        if (r_s32(actor_address + 0x2E0) >= 32)
        {
            w_u32(actor_address + 0x2DC, 0);
            w_u32(actor_address + 0x2E0, 0);
        }
        break;
    }
    result = r_u32(actor_address + 0x2E0) + 1;
    w_u32(actor_address + 0x2E0, result);
    return result;
}

uint32 brf_copy_counter_packets(uint32 actor_address)
{
    uint32 frame;
    uint32 primitive_address;
    uint32 destination;
    uint32 source;
    uint32 index;
    uint32 block;
    uint32 offset;
    uint32 word0;
    uint32 word1;
    uint32 word2;
    uint32 word3;
    uint32 color;
    sint32 fade_counter;

    FUNCTION_MARKER(0x800E5870, "brf");
    frame = r_u32(0x800AE0A0);
    primitive_address = r_u32(actor_address + 0x20);
    destination = r_u32(primitive_address + 0x40 + frame * 4);
    source = actor_address + 0x68;
    for (index = 0; index < 15; ++index)
    {
        for (block = 0; block < 2; ++block)
        {
            offset = block * 16;
            word0 = r_u32(source + offset);
            word1 = r_u32(source + offset + 4);
            word2 = r_u32(source + offset + 8);
            word3 = r_u32(source + offset + 12);
            w_u32(destination + offset, word0);
            w_u32(destination + offset + 4, word1);
            w_u32(destination + offset + 8, word2);
            w_u32(destination + offset + 12, word3);
        }
        word0 = r_u32(source + 32);
        word1 = r_u32(source + 36);
        w_u32(destination + 32, word0);
        w_u32(destination + 36, word1);
        if (r_u32(actor_address + 0x2CC))
        {
            fade_counter = r_s32(actor_address + 0x2E8);
            if (fade_counter >= 64)
            {
                color = fade_counter < 96 ? 128 - 4 * ((uint32)fade_counter - 63) : 0;
                w_u8(destination + 4, color);
                w_u8(destination + 5, color);
                w_u8(destination + 6, color);
            }
        }
        source += 40;
        color = r_u8(actor_address + 0x24 + index);
        w_u16(destination, color << 8);
        destination += 40;
    }
    return 0;
}

uint32 brf_update_counter(uint32 actor_address)
{
    uint32 value;
    uint32 mode;
    uint32 ended;
    uint32 clock;
    uint32 carry10;
    uint32 carry6;
    uint32 saved_units;
    sint32 age;
    sint32 deadline;
    sint32 quotient;

    FUNCTION_MARKER(0x800E5BB0, "brf");
    value = r_u32(actor_address + 0x34) + 1;
    w_u32(actor_address + 0x34, value);
    if (value == 50)
    {
        mode = r_u32(actor_address + 0x2D0);
        w_u32(actor_address + 0x2C4, 1);
        if (mode)
        {
            w_u8(actor_address + 0x2F, 6);
            w_u8(actor_address + 0x30, 6);
        }
        if (r_u32(actor_address + 0x2D4))
        {
            w_u8(actor_address + 0x31, 1);
            w_u32(actor_address + 0x2E0, 0);
            w_u32(actor_address + 0x2DC, 0);
        }
        if (r_u32(actor_address + 0x2D8))
        {
            w_u8(actor_address + 0x32, 1);
            w_u32(actor_address + 0x2E0, 0);
            w_u32(actor_address + 0x2DC, 0);
        }
    }
    if (!r_u32(actor_address + 0x2CC))
    {
        age = r_s32(actor_address + 0x34);
        deadline = r_s32(actor_address + 0x2C8);
        if (age >= deadline)
        {
            w_u32(actor_address + 0x2C4, 0);
            w_u32(actor_address + 0x2CC, 1);
            w_u32(actor_address + 0x2E8, 0);
            w_u8(actor_address + 0x2F, 0);
            w_u8(actor_address + 0x30, 0);
            w_u8(actor_address + 0x31, 0);
            w_u8(actor_address + 0x32, 0);
        }
    }
    brf_check_counter_skip(actor_address);
    if (r_u32(actor_address + 0x2D4))
        brf_pulse_counter_label(actor_address, 13);
    if (r_u32(actor_address + 0x2D8))
        brf_pulse_counter_label(actor_address, 14);
    if (r_u32(actor_address + 0x2C4))
    {
        brf_scroll_counter_panel(actor_address, actor_address + 0x220);
        brf_scroll_counter_line(actor_address, actor_address + 0x248);
    }
    ended = r_u32(actor_address + 0x2CC);
    clock = r_u32(actor_address + 0x38);
    if (ended)
    {
        value = r_u32(actor_address + 0x2E8) + 1;
        w_u32(actor_address + 0x2E8, value);
    }
    else
        w_u32(actor_address + 0x38, clock + 1);
    quotient = (sint32)clock / 10;
    brf_set_counter_digit(actor_address, actor_address + 0x68, clock - (uint32)quotient * 10, 10);
    brf_set_counter_digit(actor_address, actor_address + 0x90, (uint32)quotient, 10);
    if (r_u32(actor_address + 0x38) != 30)
        goto render_counter;

    value = r_u32(actor_address + 0x3C) + 1;
    w_u32(actor_address + 0x3C, value);
    value = r_u32(actor_address + 0x3C);
    w_u32(actor_address + 0x38, 2);
    brf_set_counter_digit(actor_address, actor_address + 0xE0, value, 10);
    carry10 = r_u32(actor_address + 0x3C);
    if (carry10 != 10)
        goto render_counter;
    w_u32(actor_address + 0x38, 0);
    w_u32(actor_address + 0x3C, 0);
    brf_set_counter_digit(actor_address, actor_address + 0xE0, 0, 10);
    value = r_u32(actor_address + 0x40) + 1;
    w_u32(actor_address + 0x40, value);
    brf_set_counter_digit(actor_address, actor_address + 0x108, value, 10);
    carry6 = r_u32(actor_address + 0x40);
    if (carry6 != 6)
        goto render_counter;
    w_u32(actor_address + 0x40, 0);
    brf_set_counter_digit(actor_address, actor_address + 0x108, 0, 10);
    value = r_u32(actor_address + 0x44) + 1;
    w_u32(actor_address + 0x44, value);
    brf_set_counter_digit(actor_address, actor_address + 0x158, value, 10);
    saved_units = r_u32(actor_address + 0x44);
    if (saved_units != carry10)
        goto render_counter;
    w_u32(actor_address + 0x44, 0);
    brf_set_counter_digit(actor_address, actor_address + 0x158, 0, 10);
    value = r_u32(actor_address + 0x48) + 1;
    w_u32(actor_address + 0x48, value);
    brf_set_counter_digit(actor_address, actor_address + 0x180, value, 10);
    if (r_u32(actor_address + 0x48) != carry6)
        goto render_counter;
    w_u32(actor_address + 0x48, 0);
    brf_set_counter_digit(actor_address, actor_address + 0x180, 0, 10);
    value = r_u32(actor_address + 0x4C) + 1;
    w_u32(actor_address + 0x4C, value);
    brf_set_counter_digit(actor_address, actor_address + 0x1D0, value, 10);
    if (r_u32(actor_address + 0x4C) != saved_units)
        goto render_counter;
    w_u32(actor_address + 0x4C, 0);
    brf_set_counter_digit(actor_address, actor_address + 0x1D0, 0, 10);
    value = r_u32(actor_address + 0x50) + 1;
    w_u32(actor_address + 0x50, value);
    brf_set_counter_digit(actor_address, actor_address + 0x1F8, value, 10);

render_counter:
    return brf_copy_counter_packets(actor_address);
}

void brf_scale_quad_rows(uint32 packets_address, sint32 count, uint32 rows_address, uint32 x_offset, uint32 y_offset, uint32 scale, sint32 denominator)
{
    uint32 index;
    uint32 component;
    uint32 offset;
    uint32 product;
    uint32 quotients[4];
    uint32 packet_index;
    uint32 packet_address;

    FUNCTION_MARKER(0x800D0928, "brf");
    for (index = 0; (sint32)index < count; ++index)
    {
        for (component = 0; component < 4; ++component)
        {
            offset = (component & 1) ? y_offset : x_offset;
            product = ((uint32)r_s16(rows_address + 4 + component * 2) + offset) * scale;
            if (denominator == 0)
                xport_mips_break(7);
            if (denominator == -1 && product == 0x80000000)
                xport_mips_break(6);
            quotients[component] = (uint32)((sint64)(sint32)product / denominator);
        }
        packet_index = r_u32(rows_address);
        packet_address = packets_address + packet_index * 40;
        quotients[0] -= x_offset;
        w_u16(packet_address + 8, quotients[0]);
        w_u16(packet_address + 0x18, quotients[0]);
        quotients[1] -= y_offset;
        w_u16(packet_address + 0x0A, quotients[1]);
        w_u16(packet_address + 0x12, quotients[1]);
        quotients[2] -= x_offset;
        w_u16(packet_address + 0x10, quotients[2]);
        w_u16(packet_address + 0x20, quotients[2]);
        quotients[3] -= y_offset;
        w_u16(packet_address + 0x1A, quotients[3]);
        w_u16(packet_address + 0x22, quotients[3]);
        rows_address += 12;
    }
}

void brf_scale_graph_quads(uint32 actor_address, uint32 x_offset, uint32 y_offset, sint32 denominator, uint32 scale, sint32 count, uint32 rows_address)
{
    FUNCTION_MARKER(0x800D26D4, "brf");
    brf_scale_quad_rows(actor_address + 0x28C, count, rows_address,
        x_offset, y_offset, scale, denominator);
}

uint32 brf_initialize_graph_quad(uint32 actor_address, uint32 texture_hash, uint32 packet_address, uint32 x0, uint32 y0, uint32 x1, uint32 y1, uint32 semi_transparent, sint32 uv_mode, uint32 resident_texture)
{
    uint32 texture_address;
    uint32 u0;
    uint32 v0;
    uint32 width;
    uint32 height;
    uint32 u1;
    uint32 v1;
    uint32 result;

    FUNCTION_MARKER(0x800E3650, "brf");
    initialize_quad(actor_address, packet_address, x0, y0, x1, y1, semi_transparent);
    if (resident_texture)
        texture_address = find_texture(texture_hash);
    else
        texture_address = brf_find_graph_texture(actor_address, texture_hash);
    if (uv_mode < 0)
        return 1;
    if (uv_mode > 2)
        return 2;
    u0 = r_u8(texture_address + 8);
    width = r_u8(texture_address + 0x0A);
    v0 = r_u8(texture_address + 9);
    height = r_u8(texture_address + 0x0B);
    u1 = u0 + width + (uv_mode == 2 ? 0 : 1);
    w_u8(packet_address + 0x0D, v0);
    w_u8(packet_address + 0x15, v0);
    v1 = v0 + height + (uv_mode == 1 ? 0 : 1);
    w_u8(packet_address + 0x0C, u0);
    w_u8(packet_address + 0x14, u1);
    w_u8(packet_address + 0x1C, u0);
    w_u8(packet_address + 0x1D, v1);
    w_u8(packet_address + 0x24, u1);
    w_u8(packet_address + 0x25, v1);
    result = r_u16(texture_address + 4);
    w_u16(packet_address + 0x16, result);
    result = r_u16(texture_address + 6);
    w_u16(packet_address + 0x0E, result);
    return result;
}

uint32 brf_initialize_graph_glyph(uint32 unused_actor, uint32 texture_hash, uint32 packet_address, uint32 x0, uint32 y0, uint32 x1, uint32 y1, uint32 semi_transparent, sint32 segments)
{
    uint32 texture_address;
    uint32 width;
    uint32 slice_width;
    uint32 u0;
    uint32 v0;
    uint32 height;
    uint32 result;

    FUNCTION_MARKER(0x800E37FC, "brf");
    initialize_quad(unused_actor, packet_address, x0, y0, x1, y1, semi_transparent);
    texture_address = find_texture(texture_hash);
    width = r_u8(texture_address + 0x0A) + 1;
    if (segments == 0)
        xport_mips_break(7);
    if (segments == -1 && width == 0x80000000)
        xport_mips_break(6);
    slice_width = (uint32)((sint64)width / segments);
    v0 = r_u8(texture_address + 9);
    height = r_u8(texture_address + 0x0B) + 1;
    u0 = r_u8(texture_address + 8);
    w_u8(packet_address + 0x0D, v0);
    w_u8(packet_address + 0x15, v0);
    w_u8(packet_address + 0x1D, v0 + height);
    w_u8(packet_address + 0x25, v0 + height);
    w_u8(packet_address + 0x0C, u0);
    w_u8(packet_address + 0x1C, u0);
    w_u8(packet_address + 0x14, u0 + slice_width);
    w_u8(packet_address + 0x24, u0 + slice_width);
    result = r_u16(texture_address + 4);
    w_u16(packet_address + 0x16, result);
    result = r_u16(texture_address + 6);
    w_u16(packet_address + 0x0E, result);
    return result;
}

uint32 brf_initialize_flat_quad(uint32 unused_actor, uint32 packet_address, uint32 x0, uint32 y0, uint32 x1, uint32 y1, uint32 semi_transparent, uint32 color)
{
    FUNCTION_MARKER(0x800E3A88, "brf");
    (void)unused_actor;
    w_u8(packet_address + 3, 5);
    w_u8(packet_address + 7, 0x28);
    w_u16(packet_address + 8, x0);
    w_u16(packet_address + 0x0A, y0);
    w_u16(packet_address + 0x0E, y0);
    w_u16(packet_address + 0x10, x0);
    w_u8(packet_address + 4, color);
    w_u8(packet_address + 5, color);
    w_u8(packet_address + 6, color);
    w_u16(packet_address + 0x0C, x1);
    w_u16(packet_address + 0x12, y1);
    w_u16(packet_address + 0x14, x1);
    w_u16(packet_address + 0x16, y1);
    SetSemiTrans(psx_addr(packet_address, 8), semi_transparent);
    return semi_transparent ? 0x2A : 0x28;
}

uint32 brf_load_graph_primitives(uint32 actor_address)
{
    static const uint32 primitive_types[4] = { 0x812, 0x812, 0x80E, 0x812 };
    static const uint32 primitive_counts[4] = { 2, 15, 5, 0 };
    static const uint32 primitive_fields[4] = { 0x24, 0x2C, 0x20, 0x28 };
    static const sint32 border_rectangles[5][4] =
    {
        { -160, -112, -127, 112 },
        { 127, -112, 160, 112 },
        { -127, 73, 127, 112 },
        { -127, -112, 127, -104 },
        { -160, -112, 160, 112 }
    };
    static const struct GRAPH_LABEL_SETUP
    {
        uint32 name_address;
        sint32 x0;
        sint32 y0;
        sint32 x1;
        sint32 y1;
        sint32 segments;
    } labels[15] =
    {
        { 0x800E7D3C, -140, -80, -104, -70, 0 },
        { 0x800E7D44, -150, -80, -94, -69, 0 },
        { 0x800E7674, -94, -80, -86, -69, 3 },
        { 0x800E7D4C, -150, -65, -142, -54, 0 },
        { 0x800E7D50, -142, -65, -134, -54, 0 },
        { 0x800E7678, -134, -65, -126, -54, 10 },
        { 0x800E7678, -126, -65, -118, -54, 10 },
        { 0x800E7D54, -113, -65, -105, -54, 0 },
        { 0x800E7D50, -105, -65, -97, -54, 0 },
        { 0x800E7678, -97, -65, -89, -54, 10 },
        { 0x800E7678, -89, -65, -81, -54, 10 },
        { 0x800E7D58, -76, -65, -68, -54, 0 },
        { 0x800E7D50, -68, -65, -60, -54, 0 },
        { 0x800E7678, -60, -65, -52, -54, 10 },
        { 0x800E7678, -52, -65, -44, -54, 10 }
    };
    uint32 selection;
    uint32 count;
    uint32 primitive_address;
    uint32 line_primitive;
    uint32 bank0;
    uint32 bank1;
    uint32 packet_address;
    uint32 texture_hash;
    uint32 value;
    uint32 index;

    FUNCTION_MARKER(0x800E3AF8, "brf");
    selection = r_u32(actor_address + 0xA588);
    for (index = 0; index < 4; ++index)
    {
        count = index == 3 ? (uint32)(sint32)r_s16(0x800C5C70 + selection * 2) : primitive_counts[index];
        primitive_address = graphics_new_primitive(primitive_types[index], count, 0, 0, 0);
        if (primitive_address)
        {
            graphics_queue_primitive(primitive_address);
            value = r_u32(0x800AE130);
            w_u16(primitive_address + 0x28, value);
        }
        w_u32(actor_address + primitive_fields[index], primitive_address);
    }
    line_primitive = graphics_new_primitive(0x812, 200, 0, 0, 0);
    if (line_primitive)
    {
        graphics_queue_primitive(line_primitive);
        value = r_u32(0x800AE130);
        w_u16(line_primitive + 0x28, value);
    }
    primitive_address = r_u32(actor_address + 0x24);
    w_u32(actor_address + 0x30, line_primitive);
    bank0 = r_u32(primitive_address + 0x40);
    bank1 = r_u32(primitive_address + 0x44);
    texture_hash = string_code(0x800E7D24);
    brf_initialize_graph_quad(actor_address, texture_hash, bank0,
        (uint32)-127, (uint32)-104, 127, 88, 0, 1, 1);
    bank0 += 40;
    texture_hash = string_code(0x800E7D24);
    brf_initialize_graph_quad(actor_address, texture_hash, bank1,
        (uint32)-127, (uint32)-104, 127, 88, 0, 1, 1);
    w_u8(bank1 + 4, 120);
    w_u8(bank1 + 5, 120);
    w_u8(bank1 + 6, 120);
    bank1 += 40;
    w_u8(actor_address + 0xA595, 6);
    texture_hash = string_code(0x800E7D30);
    brf_initialize_graph_quad(actor_address, texture_hash, bank0,
        (uint32)-160, (uint32)-104, 160, 88, 1, 2, 1);
    w_u8(bank0 + 4, 64);
    w_u8(bank0 + 5, 64);
    w_u8(bank0 + 6, 64);
    texture_hash = string_code(0x800E7D30);
    brf_initialize_graph_quad(actor_address, texture_hash, bank1,
        (uint32)-160, (uint32)-104, 160, 88, 1, 2, 1);
    w_u8(bank1 + 4, 48);
    w_u8(bank1 + 5, 48);
    w_u8(bank1 + 6, 48);
    w_u8(actor_address + 0xA596, 4);

    for (index = 0; index < 5; ++index)
    {
        packet_address = actor_address + 0xA510 + index * 24;
        brf_initialize_flat_quad(actor_address, packet_address,
            (uint32)border_rectangles[index][0], (uint32)border_rectangles[index][1],
            (uint32)border_rectangles[index][2], (uint32)border_rectangles[index][3], 0, 0);
        if (index == 4)
        {
            w_u8(packet_address + 4, 59);
            w_u8(packet_address + 5, 46);
            w_u8(packet_address + 6, 52);
        }
        w_u8(actor_address + 0xA590 + index, index < 4 ? 4 : 0);
    }
    for (index = 0; index < 15; ++index)
    {
        texture_hash = string_code(labels[index].name_address);
        packet_address = actor_address + 0x34 + index * 40;
        if (labels[index].segments)
        {
            brf_initialize_graph_glyph(actor_address, texture_hash, packet_address,
                (uint32)labels[index].x0, (uint32)labels[index].y0,
                (uint32)labels[index].x1, (uint32)labels[index].y1,
                1, labels[index].segments);
        }
        else
        {
            brf_initialize_graph_quad(actor_address, texture_hash, packet_address,
                (uint32)labels[index].x0, (uint32)labels[index].y0,
                (uint32)labels[index].x1, (uint32)labels[index].y1, 1, 0, 1);
        }
        w_u8(packet_address + 4, 255);
        w_u8(packet_address + 5, 208);
        w_u8(packet_address + 6, 208);
        w_u8(actor_address + 0xA9A7 + index, index == 0 ? 2 : 0);
    }
    for (index = 0; index < 200; ++index)
    {
        texture_hash = string_code(0x800E7D5C);
        brf_initialize_graph_quad(actor_address, texture_hash, actor_address + 0x85CC + index * 40,
            index - 160, index, index, index + 1, 1, 1, 1);
        w_u8(actor_address + 0xA8DF + index, 0);
    }
    return 0;
}

uint32 brf_find_graph_texture(uint32 actor_address, uint32 texture_hash)
{
    sint32 count;
    uint32 hashes_address;
    uint32 index;
    uint32 base_address;

    FUNCTION_MARKER(0x800CD5B0, "brf");
    count = r_s32(actor_address + 0xAD10);
    if (count > 0)
    {
        hashes_address = r_u32(actor_address + 0xAD0C);
        for (index = 0; (sint32)index < count; ++index)
        {
            if (r_u32(hashes_address) == texture_hash)
            {
                base_address = r_u32(actor_address + 0xAD08);
                return base_address + index * 12;
            }
            hashes_address += 4;
        }
    }
    diagnostic_print(0x800E750C, texture_hash);
    return 0;
}

uint32 brf_glyph_index(uint32 character)
{
    FUNCTION_MARKER(0x800D04B4, "brf");
    character &= 0xFF;
    if (character >= '0' && character <= '9')
        return character - '0';
    switch (character)
    {
    case ':': return 10;
    case '.': return 11;
    case ',': return 12;
    case '(': return 13;
    case ')': return 14;
    case '\'': return 15;
    case '-': return 16;
    case ' ': return 26;
    }
    return character - 'A';
}

uint32 brf_find_glyph_texture(uint32 actor_address, uint32 character)
{
    uint32 name_address;
    uint32 hash;

    FUNCTION_MARKER(0x800D05B0, "brf");
    character &= 0xFF;
    if ((character >= '0' && character <= '9') || character == ':' ||
        character == '.' || character == ',' || character == '(' ||
        character == ')' || character == '\'' || character == '-')
        name_address = 0x800E7680;
    else
        name_address = 0x800E7674;
    hash = string_code(name_address);
    return brf_find_graph_texture(actor_address, hash);
}

uint32 brf_initialize_tinted_quad(uint32 unused_actor, uint32 packet_address, uint32 x0, uint32 y0, uint32 x1, uint32 y1, uint32 semi_transparent)
{
    FUNCTION_MARKER(0x800E35DC, "brf");
    (void)unused_actor;
    w_u8(packet_address + 3, 9);
    w_u8(packet_address + 7, 0x2C);
    w_u8(packet_address + 4, 255);
    w_u8(packet_address + 5, 208);
    w_u8(packet_address + 6, 208);
    w_u16(packet_address + 8, x0);
    w_u16(packet_address + 0x0A, y0);
    w_u16(packet_address + 0x12, y0);
    w_u16(packet_address + 0x18, x0);
    w_u16(packet_address + 0x10, x1);
    w_u16(packet_address + 0x1A, y1);
    w_u16(packet_address + 0x20, x1);
    w_u16(packet_address + 0x22, y1);
    SetSemiTrans(psx_addr(packet_address, 8), semi_transparent);
    return semi_transparent ? 0x2E : 0x2C;
}

uint32 brf_initialize_character_quad(uint32 actor_address, uint32 character, uint32 packet_address, uint32 x0, uint32 y0, uint32 x1, uint32 y1, uint32 semi_transparent, uint32 index)
{
    uint32 glyph_index;
    uint32 texture_address;
    uint32 width;
    uint32 height;
    uint32 u0;
    uint32 v0;
    uint32 left;
    uint32 right;
    uint32 result;

    FUNCTION_MARKER(0x800E38F0, "brf");
    character &= 0xFF;
    glyph_index = brf_glyph_index(character);
    texture_address = brf_find_glyph_texture(actor_address, character);
    w_u8(actor_address + 0xA9B6 + index, character != ' ');
    brf_initialize_tinted_quad(actor_address, packet_address, x0, y0, x1, y1, semi_transparent);
    width = r_u8(texture_address + 0x0A) + 1;
    left = (uint32)((sint32)(width * glyph_index) / 27);
    right = (uint32)((sint32)(width * (glyph_index + 1)) / 27);
    height = r_u8(texture_address + 0x0B) + 1;
    u0 = r_u8(texture_address + 8);
    v0 = r_u8(texture_address + 9);
    w_u8(packet_address + 0x0D, v0);
    w_u8(packet_address + 0x15, v0);
    w_u8(packet_address + 0x1D, v0 + height);
    w_u8(packet_address + 0x25, v0 + height);
    w_u8(packet_address + 0x0C, u0 + left);
    w_u8(packet_address + 0x1C, u0 + left);
    w_u8(packet_address + 0x14, u0 + right);
    w_u8(packet_address + 0x24, u0 + right);
    result = r_u16(texture_address + 4);
    w_u16(packet_address + 0x16, result);
    result = r_u16(texture_address + 6);
    w_u16(packet_address + 0x0E, result);
    return result;
}

static void append_graph_text_line(uint32 actor_address, uint32 line_address, sint32 x_origin, uint32 y0, uint32 *packet_address, uint32 *entry_index, uint32 *flag_address)
{
    sint32 count;
    uint32 index;
    uint32 text_address;
    uint32 character;
    uint32 packet;
    uint32 original_index;
    uint32 x0;

    count = r_s32(line_address);
    for (index = 0; (sint32)index < count; ++index)
    {
        text_address = r_u32(line_address + 4);
        character = r_u8(text_address + index);
        packet = *packet_address;
        *packet_address += 40;
        original_index = *entry_index;
        ++*entry_index;
        x0 = (index << 3) + (uint32)x_origin;
        brf_initialize_character_quad(actor_address, character, packet,
            x0, y0, x0 + 8, y0 + 11, 1, original_index);
        w_u8(*flag_address, 0);
        ++*flag_address;
    }
}

uint32 brf_build_graph_entries(uint32 actor_address, uint32 selection)
{
    static const sint32 case6_x[3] = { 17, 45, -113 };
    static const uint32 case6_y[3] = { 40, 54, 40 };
    static const sint32 case8_x[8] = { -89, -89, -33, 53, 45, -21, -97, -89 };
    static const uint32 case8_y[8] = { 34, 49, 34, 34, 49, 34, 34, 49 };
    static const uint32 case9_names[4] = { 0x800E7D80, 0x800E7D80, 0x800E770C, 0x800E7700 };
    static const sint32 case9_rectangles[4][4] =
    {
        { 18, 27, 54, 70 },
        { 76, 27, 112, 70 },
        { -127, -104, 127, 0 },
        { -127, 0, 127, 88 }
    };
    uint32 packet_address = actor_address + 0x28C;
    uint32 entry_index = 0;
    uint32 flag_address = actor_address + 0xA597;
    uint32 rows_address;
    uint32 row_address;
    uint32 kind;
    uint32 x0;
    uint32 y0;
    uint32 x1;
    uint32 y1;
    uint32 semi_transparent;
    uint32 texture_hash;
    uint32 line_base;
    uint32 line_count;
    uint32 line_index;
    uint32 selection_value;
    uint32 settings_address;
    uint32 value;
    sint32 x_origin;
    uint32 line_y;

    FUNCTION_MARKER(0x800E4548, "brf");
    if (r_s16(0x800C5C70 + selection * 2) > 0)
    {
        do
        {
            rows_address = r_u32(0x800C7048 + selection * 4);
            row_address = rows_address + entry_index * 16;
            kind = (uint32)r_s16(row_address);
            x0 = (uint32)r_s16(row_address + 4);
            y0 = (uint32)r_s16(row_address + 6);
            x1 = (uint32)r_s16(row_address + 8);
            y1 = (uint32)r_s16(row_address + 0x0A);
            semi_transparent = (uint32)r_s16(row_address + 2);
            texture_hash = r_u32(row_address + 0x0C);
            if (kind == 1 || kind == 3)
            {
                brf_initialize_graph_quad(actor_address, texture_hash, packet_address,
                    x0, y0, x1, y1, semi_transparent, kind == 3 ? 1 : 0, 0);
                packet_address += 40;
            }
            else if (kind == 2)
            {
                initialize_quad(actor_address, packet_address, x0, y0, x1, y1, semi_transparent);
                packet_address += 40;
            }
            else if (kind >= 4 && kind <= 9)
            {
                if (kind == 9)
                {
                    for (line_index = 0; line_index < 4; ++line_index)
                    {
                        texture_hash = string_code(case9_names[line_index]);
                        brf_initialize_graph_quad(actor_address, texture_hash, packet_address,
                            (uint32)case9_rectangles[line_index][0], (uint32)case9_rectangles[line_index][1],
                            (uint32)case9_rectangles[line_index][2], (uint32)case9_rectangles[line_index][3], 1, 0, 0);
                        packet_address += 40;
                        w_u8(flag_address, 0);
                        ++flag_address;
                        ++entry_index;
                    }
                }
                switch (kind)
                {
                case 4: line_base = 0x800C7464; line_count = 40; break;
                case 5: line_base = 0x800C75A4; line_count = 16; break;
                case 6: line_base = 0x800C7624; line_count = 3; break;
                case 7: line_base = 0x800C763C; line_count = 1; break;
                case 8: line_base = 0x800C7644; line_count = 8; break;
                default: line_base = 0x800C7684; line_count = 35; break;
                }
                for (line_index = 0; line_index < line_count; ++line_index)
                {
                    switch (kind)
                    {
                    case 4:
                        x_origin = line_index == 0 ? 33 : line_index == 1 ? 29 : -150;
                        line_y = line_index == 0 ? 40 : line_index == 1 ? 54 : 20;
                        break;
                    case 5:
                        x_origin = line_index == 0 ? -85 : line_index == 1 ? -109 : -56;
                        line_y = line_index == 0 ? 40 : line_index == 1 ? 54 : 20;
                        break;
                    case 6:
                        x_origin = case6_x[line_index];
                        line_y = case6_y[line_index];
                        break;
                    case 7:
                        x_origin = 33;
                        line_y = 55;
                        break;
                    case 8:
                        x_origin = case8_x[line_index];
                        line_y = case8_y[line_index];
                        break;
                    default:
                        x_origin = line_index == 0 ? -113 : -60;
                        line_y = line_index == 0 ? 54 : 10;
                        break;
                    }
                    append_graph_text_line(actor_address, line_base + line_index * 8,
                        x_origin, line_y, &packet_address, &entry_index, &flag_address);
                }
                if (kind == 6)
                {
                    ++entry_index;
                    texture_hash = string_code(0x800E7AE4);
                    brf_initialize_graph_quad(actor_address, texture_hash, packet_address,
                        (uint32)-127, (uint32)-104, 127, 0, 0, 0, 0);
                    packet_address += 40;
                    w_u8(flag_address, 0);
                    ++flag_address;
                    texture_hash = string_code(0x800E7D64);
                    brf_initialize_graph_quad(actor_address, texture_hash, packet_address,
                        (uint32)-127, (uint32)-104, 127, 0, 0, 0, 0);
                    w_u8(flag_address, 0);
                }
                else if (kind == 8)
                {
                    ++entry_index;
                    texture_hash = string_code(0x800E7D70);
                    brf_initialize_graph_quad(actor_address, texture_hash, packet_address,
                        (uint32)-127, (uint32)-104, 127, 0, 0, 0, 0);
                    packet_address += 40;
                    w_u8(flag_address, 0);
                    ++flag_address;
                }
                packet_address += 40;
            }
            else
                packet_address += 40;
            w_u8(flag_address, 0);
            value = (uint32)(sint32)r_s16(0x800C5C70 + selection * 2);
            ++entry_index;
            ++flag_address;
        } while ((sint32)entry_index < (sint32)value);
    }
    selection_value = r_u32(actor_address + 0xA588);
    settings_address = r_u32(0x800C7418 + selection_value * 4);
    value = (uint32)r_s16(settings_address + 2);
    selection_value = r_u32(actor_address + 0xA588);
    w_u32(actor_address + 0xAD20, value);
    settings_address = r_u32(0x800C7418 + selection_value * 4);
    value = (uint32)r_s16(settings_address + 4);
    selection_value = r_u32(actor_address + 0xA588);
    w_u32(actor_address + 0xAD54, value);
    settings_address = r_u32(0x800C7418 + selection_value * 4);
    value = (uint32)r_s16(settings_address + 6);
    w_u32(actor_address + 0xAD50, 2);
    w_u32(actor_address + 0xAD58, value);
    return 2;
}

uint32 brf_release_graph_memory(uint32 actor_address)
{
    sint32 count;
    uint32 index = 0;
    uint32 blocks_address;
    uint32 block_address;

    FUNCTION_MARKER(0x800E339C, "brf");
    count = r_s32(actor_address + 0xAD14);
    while ((sint32)index < count)
    {
        blocks_address = r_u32(actor_address + 0xAD1C);
        block_address = r_u32(blocks_address + index * 4);
        ++index;
        free_heap2_block(block_address);
        count = r_s32(actor_address + 0xAD14);
    }
    return diagnostic_print(0x800E7D00);
}

uint32 brf_destroy_graph(uint32 actor_address)
{
    static const uint32 fields[5] = { 0x28, 0x2C, 0x20, 0x24, 0x30 };
    uint32 index;
    uint32 primitive_address;

    FUNCTION_MARKER(0x800E3498, "brf");
    for (index = 0; index < 5; ++index)
    {
        primitive_address = r_u32(actor_address + fields[index]);
        if (primitive_address)
        {
            graphics_dequeue_primitive(primitive_address);
            graphics_free_primitive(primitive_address);
        }
    }
    return brf_release_graph_memory(actor_address);
}

uint32 brf_advance_graph_timeline(uint32 actor_address)
{
    uint32 counter;
    uint32 deadline;
    uint32 next_state;
    uint32 selection;
    uint32 phase;
    uint32 phase_again;
    uint32 settings_address;
    uint32 value;
    uint32 result;

    FUNCTION_MARKER(0x800E2E08, "brf");
    counter = r_u32(actor_address + 0xAD28);
    deadline = r_u32(actor_address + 0xAD54);
    ++counter;
    w_u32(actor_address + 0xAD28, counter);
    if (counter != deadline)
        return counter;
    if (r_u32(actor_address + 0xAD20) == 0xFFFFFFFF)
        return 1;
    next_state = r_u32(actor_address + 0xAD58);
    selection = r_u32(actor_address + 0xA588);
    w_u32(actor_address + 0xAD5C, 1);
    phase = r_u32(actor_address + 0xAD50);
    w_u32(actor_address + 0xAD20, next_state);
    settings_address = r_u32(0x800C7418 + selection * 4);
    value = (uint32)r_s16(settings_address + phase * 4);
    selection = r_u32(actor_address + 0xA588);
    w_u32(actor_address + 0xAD54, value);
    phase = r_u32(actor_address + 0xAD50);
    settings_address = r_u32(0x800C7418 + selection * 4);
    phase_again = r_u32(actor_address + 0xAD50);
    value = (uint32)r_s16(settings_address + phase * 4 + 2);
    result = phase_again + 1;
    w_u32(actor_address + 0xAD50, result);
    w_u32(actor_address + 0xAD58, value);
    return result;
}

uint32 brf_check_graph_skip(uint32 actor_address)
{
    uint32 pad_address;
    uint32 locked;
    uint32 buttons;

    FUNCTION_MARKER(0x800E2F24, "brf");
    pad_address = r_u32(actor_address + 0xAD00);
    locked = r_u8(actor_address + 0xADC4);
    buttons = r_u16(pad_address + 2) & 0x40;
    if (locked == 1 || buttons == 0)
        return buttons;
    if (r_s32(actor_address + 0xAD28) >= 51)
    {
        w_u32(actor_address + 0xAD20, 0xFFFFFFFF);
        w_u32(actor_address + 0xAD5C, 1);
    }
    return 0xFFFFFFFF;
}

uint32 brf_scale_packet_rgb(uint32 packet_address, uint32 factor)
{
    uint32 red_product;
    uint32 green_product;
    uint32 blue_product;
    uint32 result;

    FUNCTION_MARKER(0x800E2F90, "brf");
    red_product = r_u8(packet_address + 4) * factor;
    green_product = r_u8(packet_address + 5) * factor;
    w_u8(packet_address + 4, (uint32)((sint32)red_product / 128));
    blue_product = r_u8(packet_address + 6) * factor;
    w_u8(packet_address + 5, (uint32)((sint32)green_product / 128));
    result = (uint32)((sint32)blue_product / 128);
    w_u8(packet_address + 6, result);
    return result;
}

static void copy_graph_packet_words(uint32 destination, uint32 source, uint32 blocks)
{
    uint32 block;
    uint32 offset;
    uint32 word0;
    uint32 word1;
    uint32 word2;
    uint32 word3;

    for (block = 0; block < blocks; ++block)
    {
        offset = block * 16;
        word0 = r_u32(source + offset);
        word1 = r_u32(source + offset + 4);
        word2 = r_u32(source + offset + 8);
        word3 = r_u32(source + offset + 12);
        w_u32(destination + offset, word0);
        w_u32(destination + offset + 4, word1);
        w_u32(destination + offset + 8, word2);
        w_u32(destination + offset + 12, word3);
    }
    offset = blocks * 16;
    word0 = r_u32(source + offset);
    word1 = r_u32(source + offset + 4);
    w_u32(destination + offset, word0);
    w_u32(destination + offset + 4, word1);
}

uint32 brf_copy_graph_packets(uint32 actor_address)
{
    uint32 frame;
    uint32 primitive_address;
    uint32 destination;
    uint32 source;
    uint32 index;
    uint32 flag;
    uint32 selection;
    uint32 factor;
    sint32 count;
    sint32 phase;
    sint32 mode;

    FUNCTION_MARKER(0x800E2FF8, "brf");
    frame = r_u32(0x800AE0A0);
    primitive_address = r_u32(actor_address + 0x24);
    destination = r_u32(primitive_address + 0x40 + frame * 4);
    for (index = 0; index < 2; ++index)
    {
        flag = r_u8(actor_address + 0xA595 + index);
        w_u16(destination, flag << 8);
        destination += 40;
    }
    source = actor_address + 0x85CC;
    frame = r_u32(0x800AE0A0);
    primitive_address = r_u32(actor_address + 0x30);
    destination = r_u32(primitive_address + 0x40 + frame * 4);
    for (index = 0; index < 200; ++index)
    {
        copy_graph_packet_words(destination, source, 2);
        destination += 40;
        flag = r_u8(actor_address + 0xA8DF + index);
        w_u16(source, flag << 8);
        source += 40;
        w_u8(actor_address + 0xA8DF + index, 0);
    }
    frame = r_u32(0x800AE0A0);
    primitive_address = r_u32(actor_address + 0x28);
    mode = r_s32(actor_address + 0xADB8);
    destination = r_u32(primitive_address + 0x40 + frame * 4);
    if (mode < 5)
    {
        w_u32(actor_address + 0xA50C, 0x8018E800);
        source = 0x8018E800;
    }
    else
        source = actor_address + 0x28C;
    selection = r_u32(actor_address + 0xA588);
    count = r_s16(0x800C5C70 + selection * 2);
    index = 0;
    while ((sint32)index < count)
    {
        copy_graph_packet_words(destination, source, 2);
        phase = r_s32(actor_address + 0xAD28) % 16;
        factor = 128 - (uint32)(2 * (phase >= 9 ? 16 - phase : phase));
        brf_scale_packet_rgb(destination, factor);
        source += 40;
        flag = r_u8(actor_address + 0xA597 + index);
        w_u16(destination, flag << 8);
        selection = r_u32(actor_address + 0xA588);
        ++index;
        count = r_s16(0x800C5C70 + selection * 2);
        destination += 40;
    }
    source = actor_address + 0xA510;
    frame = r_u32(0x800AE0A0);
    primitive_address = r_u32(actor_address + 0x20);
    destination = r_u32(primitive_address + 0x40 + frame * 4);
    for (index = 0; index < 5; ++index)
    {
        copy_graph_packet_words(destination, source, 1);
        source += 24;
        flag = r_u8(actor_address + 0xA590 + index);
        w_u16(destination, flag << 8);
        destination += 24;
    }
    source = actor_address + 0x34;
    frame = r_u32(0x800AE0A0);
    primitive_address = r_u32(actor_address + 0x2C);
    destination = r_u32(primitive_address + 0x40 + frame * 4);
    for (index = 0; index < 15; ++index)
    {
        copy_graph_packet_words(destination, source, 2);
        source += 40;
        flag = r_u8(actor_address + 0xA9A7 + index);
        w_u16(destination, flag << 8);
        destination += 40;
    }
    return 0;
}

uint32 brf_update_graph_effects(uint32 actor_address)
{
    uint32 effect;
    sint32 age;
    uint32 selection;
    sint32 count;
    uint32 index;
    uint32 offset;
    uint32 destination;
    uint32 x0;
    uint32 x1;
    uint32 y0;
    uint32 y1;
    uint32 red;
    uint32 green;
    uint32 blue;
    uint32 scale;
    uint32 brightness;
    uint32 delta_x;
    uint32 delta_y;
    uint32 shift;
    uint32 packet;
    uint32 result;
    sint32 noise_count;

    FUNCTION_MARKER(0x800CFD60, "brf");
    effect = r_u32(actor_address + 0xADBC);
    age = r_s32(actor_address + 0xADB8);
    if (effect == 0)
    {
        if (age < 5)
        {
            selection = r_u32(actor_address + 0xA588);
            w_u32(actor_address + 0xA50C, 0x8018E800);
            count = r_s16(0x800C5C70 + selection * 2);
            index = 0;
            offset = 0;
            scale = 22 - (uint32)age;
            brightness = (uint32)age + 4;
            while ((sint32)index < count)
            {
                destination = r_u32(actor_address + 0xA50C) + offset;
                copy_graph_packet_words(destination, actor_address + 0x28C + offset, 2);
                destination = r_u32(actor_address + 0xA50C) + offset;
                x0 = (uint32)r_s16(destination + 8);
                x1 = (uint32)r_s16(destination + 0x20);
                y0 = (uint32)r_s16(destination + 0x0A);
                y1 = (uint32)r_s16(destination + 0x22);
                red = r_u8(destination + 4);
                green = r_u8(destination + 5);
                blue = r_u8(destination + 6);
                if (age < 3)
                {
                    shift = r_u32(actor_address + 0xADC0) * (uint32)age;
                    y0 += shift;
                    y1 += shift;
                    x0 = (uint32)((sint32)(x0 * scale) / 20);
                    x1 = (uint32)((sint32)(x1 * scale) / 20);
                }
                red = (uint32)((sint32)(red * brightness) / 8);
                green = (uint32)((sint32)(green * brightness) / 8);
                blue = (uint32)((sint32)(blue * brightness) / 8);
                w_u16(destination + 8, x0);
                w_u16(r_u32(actor_address + 0xA50C) + offset + 0x0A, y0);
                w_u16(r_u32(actor_address + 0xA50C) + offset + 0x10, x1);
                w_u16(r_u32(actor_address + 0xA50C) + offset + 0x12, y0);
                w_u16(r_u32(actor_address + 0xA50C) + offset + 0x18, x0);
                w_u16(r_u32(actor_address + 0xA50C) + offset + 0x1A, y1);
                w_u16(r_u32(actor_address + 0xA50C) + offset + 0x20, x1);
                w_u16(r_u32(actor_address + 0xA50C) + offset + 0x22, y1);
                w_u8(r_u32(actor_address + 0xA50C) + offset + 4, red);
                w_u8(r_u32(actor_address + 0xA50C) + offset + 5, green);
                w_u8(r_u32(actor_address + 0xA50C) + offset + 6, blue);
                selection = r_u32(actor_address + 0xA588);
                ++index;
                count = r_s16(0x800C5C70 + selection * 2);
                offset += 40;
            }
        }
        if (age < 7)
        {
            noise_count = age < 5 ? 200 : 200 * (7 - age) / 3;
            for (index = 0; (sint32)index < noise_count; ++index)
            {
                x0 = sub_800176AC(256) - 128;
                x1 = x0 + sub_800176AC(16);
                result = sub_800176AC(256);
                y0 = result - 128;
                y1 = result - 127;
                brightness = sub_800176AC(16) + 8;
                packet = actor_address + 0x85CC + index * 40;
                w_u16(packet + 8, x0);
                w_u16(packet + 0x0A, y0);
                w_u16(packet + 0x10, x1);
                w_u16(packet + 0x12, y0);
                w_u16(packet + 0x18, x0);
                w_u16(packet + 0x1A, y1);
                w_u16(packet + 0x20, x1);
                w_u16(packet + 0x22, y1);
                w_u8(packet + 4, brightness);
                w_u8(packet + 5, brightness);
                w_u8(packet + 6, brightness);
                w_u8(actor_address + 0xA8DF + index, 3);
            }
        }
    }
    else if (effect == 1 && age <= 0)
    {
        do
        {
            delta_x = sub_800176AC(4) - 2;
        } while (delta_x == 0);
        do
        {
            delta_y = sub_800176AC(4) - 2;
        } while (delta_y == 0);
        selection = r_u32(actor_address + 0xA588);
        count = r_s16(0x800C5C70 + selection * 2);
        index = 0;
        offset = 0;
        while ((sint32)index < count)
        {
            destination = r_u32(actor_address + 0xA50C) + offset;
            copy_graph_packet_words(destination, actor_address + 0x28C + offset, 2);
            destination = r_u32(actor_address + 0xA50C) + offset;
            x0 = (uint32)r_s16(destination + 8);
            x1 = (uint32)r_s16(destination + 0x20);
            y0 = (uint32)r_s16(destination + 0x0A);
            y1 = (uint32)r_s16(destination + 0x22);
            x0 += delta_x;
            w_u16(destination + 8, x0);
            y0 += delta_y;
            w_u16(r_u32(actor_address + 0xA50C) + offset + 0x0A, y0);
            x1 += delta_x;
            w_u16(r_u32(actor_address + 0xA50C) + offset + 0x10, x1);
            w_u16(r_u32(actor_address + 0xA50C) + offset + 0x12, y0);
            w_u16(r_u32(actor_address + 0xA50C) + offset + 0x18, x0);
            y1 += delta_y;
            w_u16(r_u32(actor_address + 0xA50C) + offset + 0x1A, y1);
            w_u16(r_u32(actor_address + 0xA50C) + offset + 0x20, x1);
            w_u16(r_u32(actor_address + 0xA50C) + offset + 0x22, y1);
            selection = r_u32(actor_address + 0xA588);
            ++index;
            count = r_s16(0x800C5C70 + selection * 2);
            offset += 40;
        }
    }
    result = r_u32(actor_address + 0xADB8) + 1;
    w_u32(actor_address + 0xADB8, result);
    return result;
}

uint32 brf_contract_graph_quad(uint32 actor_address, uint32 packet_address)
{
    uint32 phase;
    uint32 factor;
    sint32 denominator;
    sint32 product;
    uint32 x0;
    uint32 x1;
    uint32 y0;
    uint32 y1;

    FUNCTION_MARKER(0x800D0AD0, "brf");
    phase = r_u32(actor_address + 0xAD2C);
    product = r_s16(packet_address + 8);
    factor = 2 * phase + 5;
    product = (sint32)((uint32)product * factor);
    denominator = (sint32)(2 * phase + 3);
    if (denominator == 0)
        xport_mips_break(7);
    if (denominator == -1 && product == (sint32)0x80000000)
        xport_mips_break(6);
    x0 = (uint32)((sint64)product / denominator);
    product = (sint32)((uint32)r_s16(packet_address + 0x10) * factor);
    if (denominator == 0)
        xport_mips_break(7);
    if (denominator == -1 && product == (sint32)0x80000000)
        xport_mips_break(6);
    x1 = (uint32)((sint64)product / denominator);
    factor = 3 - phase;
    product = r_s16(packet_address + 0x0A);
    product = (sint32)((uint32)product * factor);
    denominator = (sint32)(factor + 1);
    if (denominator == 0)
        xport_mips_break(7);
    if (denominator == -1 && product == (sint32)0x80000000)
        xport_mips_break(6);
    y0 = (uint32)((sint64)product / denominator);
    product = (sint32)((uint32)r_s16(packet_address + 0x1A) * factor);
    if (denominator == 0)
        xport_mips_break(7);
    if (denominator == -1 && product == (sint32)0x80000000)
        xport_mips_break(6);
    y1 = (uint32)((sint64)product / denominator);
    w_u16(packet_address + 8, x0);
    w_u16(packet_address + 0x18, x0);
    w_u16(packet_address + 0x10, x1);
    w_u16(packet_address + 0x20, x1);
    w_u16(packet_address + 0x0A, y0);
    w_u16(packet_address + 0x12, y0);
    w_u16(packet_address + 0x1A, y1);
    w_u16(packet_address + 0x22, y1);
    return y1;
}

uint32 brf_finish_graph(uint32 actor_address)
{
    sint32 phase;
    uint32 selection;
    sint32 count;
    uint32 index;
    uint32 texture;
    uint32 u0;
    uint32 v0;
    uint32 u1;
    uint32 v1;
    uint32 palette;
    uint32 color;
    uint32 fraction;
    uint32 green;
    uint32 red;
    uint32 blue;
    uint32 frame;
    uint32 primitive;
    uint32 packet;
    uint32 result;

    FUNCTION_MARKER(0x800D27F8, "brf");
    if (r_u32(actor_address + 0xAD5C) != 0)
    {
        w_u32(actor_address + 0xAD5C, 0);
        w_u32(actor_address + 0xAD2C, 0);
        function_80034b24(0x01FFFF0B, 0);
        function_8003483c(0, 0x3F, 0xC0);
        w_u32(actor_address + 0xADB8, 0);
        w_u32(actor_address + 0xADBC, 0);
        w_u8(actor_address + 0xADC4, 1);
    }
    phase = r_s32(actor_address + 0xAD2C);
    if (phase < 3)
    {
        selection = r_u32(actor_address + 0xA588);
        count = r_s16(0x800C5C70 + selection * 2);
        index = 0;
        packet = actor_address + 0x28C;
        while ((sint32)index < count)
        {
            if (r_u8(actor_address + 0xA597 + index) != 0)
                brf_contract_graph_quad(actor_address, packet);
            selection = r_u32(actor_address + 0xA588);
            count = r_s16(0x800C5C70 + selection * 2);
            ++index;
            packet += 40;
        }
    }
    else if (phase == 3 || phase == 33)
    {
        if (phase == 3)
            w_u8(actor_address + 0xA594, 14);
        texture = find_texture(string_code(phase == 3 ? 0x800E7738 : 0x800E7740));
        u0 = r_u8(texture + 8);
        u1 = r_u8(texture + 0x0A);
        v0 = r_u8(texture + 9);
        v1 = r_u8(texture + 0x0B);
        u1 = u0 + u1 + 1;
        w_u8(actor_address + 0x41, v0);
        w_u8(actor_address + 0x49, v0);
        v1 = v0 + v1 + 1;
        w_u8(actor_address + 0x40, u0);
        w_u8(actor_address + 0x48, u1);
        w_u8(actor_address + 0x50, u0);
        w_u8(actor_address + 0x51, v1);
        w_u8(actor_address + 0x58, u1);
        w_u8(actor_address + 0x59, v1);
        palette = r_u16(texture + 4);
        w_u16(actor_address + 0x4A, palette);
        palette = r_u16(texture + 6);
        if (phase == 3)
            w_u8(actor_address + 0xA9A7, 2);
        w_u16(actor_address + 0x42, palette);
        if (phase == 3)
        {
            for (index = 1; index < 15; ++index)
                w_u8(actor_address + 0xA9A7 + index, 0);
            selection = r_u32(actor_address + 0xA588);
            count = r_s16(0x800C5C70 + selection * 2);
            index = 0;
            while ((sint32)index < count)
            {
                w_u8(actor_address + 0xA597 + index, 0);
                selection = r_u32(actor_address + 0xA588);
                count = r_s16(0x800C5C70 + selection * 2);
                ++index;
            }
        }
    }
    else if (phase >= 64 && phase < 96)
    {
        color = 128 - ((uint32)phase - 63) * 4;
        fraction = r_u32(actor_address + 0xAD2C) - 63;
        w_u8(actor_address + 0x38, color);
        w_u8(actor_address + 0x39, color);
        w_u8(actor_address + 0x3A, color);
        red = 59 - (uint32)((sint32)(fraction * 59) / 32);
        green = 46 - (uint32)((sint32)(fraction * 46) / 32);
        blue = 52 - (uint32)((sint32)(fraction * 52) / 32);
        w_u8(actor_address + 0xA575, green);
        w_u8(actor_address + 0xA574, red);
        w_u8(actor_address + 0xA576, blue);
        frame = r_u32(0x800AE0A0);
        primitive = r_u32(actor_address + 0x24);
        fraction = r_u32(actor_address + 0xAD2C) - 63;
        packet = r_u32(primitive + 0x40 + frame * 4) + 40;
        color = 64 - fraction * 2;
        w_u8(packet + 4, color);
        w_u8(packet + 5, color);
        w_u8(packet + 6, color);
    }
    result = r_u32(actor_address + 0xAD2C) + 1;
    w_u32(actor_address + 0xAD2C, result);
    result = (sint32)result < 34;
    if (result != 0)
        w_u32(actor_address + 0xADB8, 0);
    return result;
}

uint32 brf_animate_graph_scale(uint32 actor_address, uint32 limited, sint32 limit, uint32 x_offset, uint32 y_offset, sint32 denominator, sint32 count, uint32 rows_address)
{
    sint32 phase;
    uint32 result;

    FUNCTION_MARKER(0x800D2714, "brf");
    phase = r_s32(actor_address + 0xAD38);
    if (limited == 0 || phase < limit)
        brf_scale_quad_rows(actor_address + 0x28C, count, rows_address, x_offset, y_offset, (uint32)phase + (uint32)denominator, denominator);
    else if (phase == limit)
    {
        w_u32(actor_address + 0xADB8, 0);
        w_u32(actor_address + 0xADBC, 1);
    }
    result = r_u32(actor_address + 0xAD38) + 1;
    w_u32(actor_address + 0xAD38, result);
    return result;
}

uint32 brf_scroll_graph_rows(uint32 actor_address)
{
    sint32 phase;
    uint32 index;
    uint32 packet;
    uint32 y0;
    uint32 y1;
    uint32 y2;
    uint32 y3;
    uint32 result;

    FUNCTION_MARKER(0x800E1F44, "brf");
    phase = r_s32(actor_address + 0xAD34);
    if (phase % 3 == 0)
    {
        packet = actor_address + 0x28C;
        for (index = 0; index < 8; ++index)
        {
            y0 = r_u16(packet + 0x0A);
            y1 = r_u16(packet + 0x12);
            w_u16(packet + 0x0A, y0 + 1);
            y2 = r_u16(packet + 0x1A);
            w_u16(packet + 0x12, y1 + 1);
            y3 = r_u16(packet + 0x22);
            w_u16(packet + 0x1A, y2 + 1);
            w_u16(packet + 0x22, y3 + 1);
            packet += 40;
        }
    }
    result = r_u32(actor_address + 0xAD34) + 1;
    w_u32(actor_address + 0xAD34, result);
    return result;
}

uint32 brf_pan_graph_portrait(uint32 actor_address, uint32 packet_address)
{
    sint32 phase;
    uint32 displacement;
    uint32 x0;
    uint32 x1;
    uint32 result;

    FUNCTION_MARKER(0x800E1FEC, "brf");
    phase = r_s32(actor_address + 0xAD34);
    if (phase < 11 || (phase >= 59 && phase < 145) ||
        (phase >= 241 && phase < 289) || (phase >= 337 && phase < 385))
    {
        if (phase < 145)
        {
            displacement = 0 - ((uint32)phase - (phase < 11 ? 0 : 48)) * 8;
            x0 = displacement + 127;
            x1 = displacement + 635;
        }
        else
        {
            displacement = ((uint32)phase - (phase < 289 ? 240 : 288)) * 8;
            x0 = displacement - 635;
            x1 = displacement - 127;
        }
        w_u16(packet_address + 0x0A, (uint32)-284);
        w_u16(packet_address + 0x12, (uint32)-284);
        w_u16(packet_address + 8, x0);
        w_u16(packet_address + 0x10, x1);
        w_u16(packet_address + 0x18, x0);
        w_u16(packet_address + 0x1A, 100);
        w_u16(packet_address + 0x20, x1);
        w_u16(packet_address + 0x22, 100);
    }
    phase = r_s32(actor_address + 0xAD34);
    switch (phase)
    {
    case 10: function_8003483c(31, 63, 180); break;
    case 58: function_8003483c(31, 63, 181); break;
    case 88: function_8003483c(10, 63, 180); break;
    case 118: function_8003483c(245, 63, 181); break;
    case 144: function_8003483c(224, 63, 180); break;
    case 240: function_8003483c(224, 63, 191); break;
    case 264: function_8003483c(245, 63, 180); break;
    case 288: function_8003483c(0, 63, 181); break;
    case 336: function_8003483c(0, 63, 191); break;
    case 360: function_8003483c(10, 63, 181); break;
    case 384: function_8003483c(31, 63, 180); break;
    }
    result = r_u32(actor_address + 0xAD34) + 1;
    w_u32(actor_address + 0xAD34, result);
    return result;
}

uint32 brf_pan_graph_portrait_left(uint32 actor_address, uint32 packet_address)
{
    sint32 phase;
    uint32 displacement;
    uint32 x0;
    uint32 x1;
    uint32 result;

    FUNCTION_MARKER(0x800E2208, "brf");
    phase = r_s32(actor_address + 0xAD34);
    if (phase < 71 || (phase >= 129 && phase < 161))
    {
        displacement = 0 - ((uint32)phase - (phase < 71 ? 0 : 58)) * 8;
        x0 = displacement + 127;
        x1 = displacement + 635;
        w_u16(packet_address + 0x0A, (uint32)-284);
        w_u16(packet_address + 0x12, (uint32)-284);
        w_u16(packet_address + 8, x0);
        w_u16(packet_address + 0x10, x1);
        w_u16(packet_address + 0x18, x0);
        w_u16(packet_address + 0x1A, 100);
        w_u16(packet_address + 0x20, x1);
        w_u16(packet_address + 0x22, 100);
        phase = r_s32(actor_address + 0xAD34);
    }
    switch (phase)
    {
    case 0: function_8003483c(31, 63, 180); break;
    case 25: function_8003483c(10, 63, 181); break;
    case 50: function_8003483c(245, 63, 180); break;
    case 70: function_8003483c(230, 63, 181); break;
    case 128: function_8003483c(230, 63, 180); break;
    case 160: function_8003483c(224, 63, 181); break;
    }
    result = r_u32(actor_address + 0xAD34) + 1;
    w_u32(actor_address + 0xAD34, result);
    return result;
}

uint32 brf_pan_graph_portrait_right(uint32 actor_address, uint32 packet_address)
{
    sint32 phase;
    uint32 displacement;
    uint32 x0;
    uint32 x1;
    uint32 result;

    FUNCTION_MARKER(0x800E2364, "brf");
    phase = r_s32(actor_address + 0xAD34);
    if (phase >= 41 && phase < 61)
    {
        displacement = ((uint32)phase - 40) * 8;
        x0 = displacement - 635;
        x1 = displacement - 127;
        w_u16(packet_address + 0x0A, (uint32)-284);
        w_u16(packet_address + 0x12, (uint32)-284);
        w_u16(packet_address + 8, x0);
        w_u16(packet_address + 0x10, x1);
        w_u16(packet_address + 0x18, x0);
        w_u16(packet_address + 0x1A, 100);
        w_u16(packet_address + 0x20, x1);
        w_u16(packet_address + 0x22, 100);
        phase = r_s32(actor_address + 0xAD34);
    }
    if (phase == 40)
        function_8003483c(224, 63, 180);
    else if (phase == 60)
        function_8003483c(235, 63, 181);
    result = r_u32(actor_address + 0xAD34) + 1;
    w_u32(actor_address + 0xAD34, result);
    return result;
}

uint32 brf_set_cue_texture(uint32 actor_address, uint32 packet_address, uint32 repeat, uint32 cue, uint32 bank)
{
    uint32 table;
    uint32 texture;
    uint32 u0;
    uint32 u1;
    uint32 v0;
    uint32 v1;
    uint32 palette;

    FUNCTION_MARKER(0x800CD70C, "brf");
    w_u32(actor_address + 0xAD48, repeat);
    table = r_u32(0x800C77FC + bank * 4);
    texture = brf_find_graph_texture(actor_address, r_u16(table + cue * 2));
    u0 = r_u8(texture + 8);
    u1 = r_u8(texture + 0x0A);
    v0 = r_u8(texture + 9);
    v1 = r_u8(texture + 0x0B);
    u1 += u0 + 1;
    w_u8(packet_address + 0x0D, v0);
    w_u8(packet_address + 0x15, v0);
    v1 += v0 + 1;
    w_u8(packet_address + 0x0C, u0);
    w_u8(packet_address + 0x14, u1);
    w_u8(packet_address + 0x1C, u0);
    w_u8(packet_address + 0x1D, v1);
    w_u8(packet_address + 0x24, u1);
    w_u8(packet_address + 0x25, v1);
    palette = r_u16(texture + 4);
    w_u16(packet_address + 0x16, palette);
    palette = r_u16(texture + 6);
    w_u16(packet_address + 0x0E, palette);
    return palette;
}

uint32 brf_update_cue_texture(uint32 actor_address, uint32 packet_address, uint32 bank)
{
    uint32 cue_word;
    uint32 previous;
    uint32 cue;
    uint32 result;

    FUNCTION_MARKER(0x800CD7BC, "brf");
    cue_word = consume_stream_cue(string_code(0x800E7530));
    previous = r_u32(actor_address + 0xAD44);
    cue = cue_word & 0xFF;
    w_u32(actor_address + 0xAD60, cue_word);
    if (previous != cue)
        result = brf_set_cue_texture(actor_address, packet_address, 0, cue, bank);
    else
    {
        result = r_u32(actor_address + 0xAD48);
        if (result != 0)
            result = brf_set_cue_texture(actor_address, packet_address, 1, cue, bank);
    }
    w_u32(actor_address + 0xAD44, cue);
    return result;
}

uint32 brf_advance_blink(uint32 actor_address, uint32 packet_address, uint32 bank)
{
    uint32 phase;
    uint32 table;
    uint32 texture;
    uint32 u0;
    uint32 u1;
    uint32 v0;
    uint32 v1;
    uint32 palette;
    uint32 result;

    FUNCTION_MARKER(0x800CE508, "brf");
    phase = r_u32(actor_address + 0xAD40) - 1;
    phase = (uint32)((sint32)phase / 2);
    table = r_u32(0x800C7844 + bank * 4);
    texture = brf_find_graph_texture(actor_address, r_u16(table + phase * 2));
    u0 = r_u8(texture + 8);
    u1 = r_u8(texture + 0x0A);
    v0 = r_u8(texture + 9);
    v1 = r_u8(texture + 0x0B);
    u1 += u0 + 1;
    w_u8(packet_address + 0x0D, v0);
    w_u8(packet_address + 0x15, v0);
    v1 += v0 + 1;
    w_u8(packet_address + 0x0C, u0);
    w_u8(packet_address + 0x14, u1);
    w_u8(packet_address + 0x1C, u0);
    w_u8(packet_address + 0x1D, v1);
    w_u8(packet_address + 0x24, u1);
    w_u8(packet_address + 0x25, v1);
    palette = r_u16(texture + 4);
    w_u16(packet_address + 0x16, palette);
    palette = r_u16(texture + 6);
    w_u16(packet_address + 0x0E, palette);
    phase = r_u32(actor_address + 0xAD40) + 1;
    w_u32(actor_address + 0xAD40, phase);
    result = (sint32)phase < 7;
    if (result == 0)
        w_u32(actor_address + 0xAD40, 0);
    return result;
}

uint32 brf_update_blink(uint32 actor_address, uint32 packet_address, uint32 bank)
{
    uint32 result;

    FUNCTION_MARKER(0x800CE608, "brf");
    if ((r_u32(actor_address + 0xAD60) & 0xFFFFFF00) != 0)
    {
        if (r_u32(actor_address + 0xAD40) != 0)
            diagnostic_print(0x800E75AC);
        else
            w_u32(actor_address + 0xAD40, 1);
    }
    result = r_u32(actor_address + 0xAD40);
    if (result != 0)
        result = brf_advance_blink(actor_address, packet_address, bank);
    return result;
}

uint32 brf_animate_face(uint32 actor_address, uint32 packet_address)
{
    sint32 phase;
    uint32 name;
    uint32 texture;
    uint32 u0;
    uint32 u1;
    uint32 v0;
    uint32 v1;
    uint32 palette;
    uint32 result;

    FUNCTION_MARKER(0x800CE91C, "brf");
    phase = r_s32(actor_address + 0xAD30) % 128;
    switch (phase)
    {
    case 0: case 6: case 12: case 18: case 24:
        name = 0x800E75BC;
        break;
    case 3: case 9: case 15: case 21:
        name = 0x800E75CC;
        break;
    default:
        goto advance_phase;
    }
    texture = brf_find_graph_texture(actor_address, string_code(name));
    u0 = r_u8(texture + 8);
    u1 = r_u8(texture + 0x0A);
    v0 = r_u8(texture + 9);
    v1 = r_u8(texture + 0x0B);
    u1 += u0 + 1;
    w_u8(packet_address + 0x0D, v0);
    w_u8(packet_address + 0x15, v0);
    v1 += v0 + 1;
    w_u8(packet_address + 0x0C, u0);
    w_u8(packet_address + 0x14, u1);
    w_u8(packet_address + 0x1C, u0);
    w_u8(packet_address + 0x1D, v1);
    w_u8(packet_address + 0x24, u1);
    w_u8(packet_address + 0x25, v1);
    palette = r_u16(texture + 4);
    w_u16(packet_address + 0x16, palette);
    palette = r_u16(texture + 6);
    w_u16(packet_address + 0x0E, palette);
advance_phase:
    result = r_u32(actor_address + 0xAD30) + 1;
    w_u32(actor_address + 0xAD30, result);
    return result;
}

static uint32 write_graph_digit_uv(uint32 uv_address, uint32 texture, uint32 digit, uint32 order)
{
    uint32 width;
    uint32 height;
    uint32 u0;
    uint32 u1;
    uint32 v0;
    uint32 v1;
    uint32 palette;

    width = r_u8(texture + 0x0A) + 1;
    if (order == 2)
    {
        v0 = r_u8(texture + 9);
        height = r_u8(texture + 0x0B) + 1;
        u0 = r_u8(texture + 8);
    }
    else
    {
        height = r_u8(texture + 0x0B) + 1;
        u0 = r_u8(texture + 8);
        v0 = r_u8(texture + 9);
    }
    u1 = u0 + width * (digit + 1) / 10;
    u0 += width * digit / 10;
    v1 = v0 + height;
    if (order == 3)
    {
        w_u8(uv_address, u0);
        w_u8(uv_address + 0x10, u0);
        w_u8(uv_address + 1, v0);
        w_u8(uv_address + 9, v0);
        w_u8(uv_address + 0x11, v1);
        w_u8(uv_address + 0x19, v1);
        w_u8(uv_address + 8, u1);
        w_u8(uv_address + 0x18, u1);
    }
    else if (order == 1)
    {
        w_u8(uv_address, u0);
        w_u8(uv_address + 1, v0);
        w_u8(uv_address + 9, v0);
        w_u8(uv_address + 0x10, u0);
        w_u8(uv_address + 0x11, v1);
        w_u8(uv_address + 0x19, v1);
        w_u8(uv_address + 8, u1);
        w_u8(uv_address + 0x18, u1);
    }
    else if (order == 2)
    {
        w_u8(uv_address + 1, v0);
        w_u8(uv_address, u0);
        w_u8(uv_address + 8, u1);
        w_u8(uv_address + 9, v0);
        w_u8(uv_address + 0x10, u0);
        w_u8(uv_address + 0x11, v1);
        w_u8(uv_address + 0x18, u1);
        w_u8(uv_address + 0x19, v1);
    }
    else
    {
        w_u8(uv_address + 1, v0);
        w_u8(uv_address + 9, v0);
        w_u8(uv_address + 0x11, v1);
        w_u8(uv_address + 0x19, v1);
        w_u8(uv_address, u0);
        w_u8(uv_address + 0x10, u0);
        w_u8(uv_address + 8, u1);
        w_u8(uv_address + 0x18, u1);
    }
    palette = r_u16(texture + 4);
    w_u16(uv_address + 0x0A, palette);
    palette = r_u16(texture + 6);
    w_u16(uv_address + 2, palette);
    return palette;
}

uint32 brf_update_graph_numbers(uint32 actor_address, uint32 first_packet, uint32 second_packet)
{
    uint32 texture;
    sint32 right;
    sint32 bottom;
    sint32 left;
    sint32 top;
    sint32 other;
    sint32 center_x;
    sint32 center_y;
    sint32 width;
    uint32 digit0;
    uint32 digit1;
    uint32 digit2;
    uint32 digit3;
    uint32 digit4;
    uint32 digit5;

    FUNCTION_MARKER(0x800CF1D8, "brf");
    texture = find_texture(string_code(0x800E7678));
    right = r_s16(first_packet + 0x10);
    bottom = r_s16(first_packet + 0x1A);
    left = r_s16(first_packet + 8);
    other = r_s16(second_packet + 0x10);
    top = r_s16(first_packet + 0x0A);
    if (right < other)
        right = other;
    other = r_s16(second_packet + 0x1A);
    if (bottom < other)
        bottom = other;
    other = r_s16(second_packet + 8);
    if (other < left)
        left = other;
    other = r_s16(second_packet + 0x0A);
    if (other < top)
        top = other;
    center_x = (right + left + 300) / 10;
    center_y = (bottom + top + 250) / 10;
    width = (right - left) / 10;
    digit0 = brf_normalize_selection((uint32)(center_x / 10));
    digit1 = brf_normalize_selection((uint32)(center_x % 10));
    digit2 = brf_normalize_selection((uint32)(center_y / 10));
    digit3 = brf_normalize_selection((uint32)(center_y % 10));
    digit4 = brf_normalize_selection((uint32)(width / 10));
    digit5 = brf_normalize_selection((uint32)(width % 10));
    write_graph_digit_uv(actor_address + 0x108, texture, digit0, 0);
    write_graph_digit_uv(actor_address + 0x130, texture, digit1, 0);
    write_graph_digit_uv(actor_address + 0x1A8, texture, digit2, 1);
    write_graph_digit_uv(actor_address + 0x1D0, texture, digit3, 0);
    write_graph_digit_uv(actor_address + 0x248, texture, digit4, 2);
    return write_graph_digit_uv(actor_address + 0x270, texture, digit5, 0);
}

uint32 brf_upload_graph_texture(uint32 actor_address, uint32 texture_hash)
{
    sint32 count;
    uint32 index;
    uint32 hashes;
    uint32 images;
    uint32 image_address;
    uint32 found;
    sint32 width;
    sint32 height;
    uint32 bytes;
    PSX_RECT *rectangle;
    uint32 *pixels;

    FUNCTION_MARKER(0x800CD64C, "brf");
    count = r_s32(actor_address + 0xAD14);
    found = 0;
    image_address = 0;
    if (count > 0)
    {
        hashes = r_u32(actor_address + 0xAD18);
        for (index = 0; (sint32)index < count; ++index)
        {
            if (r_u32(hashes) == texture_hash)
            {
                images = r_u32(actor_address + 0xAD1C);
                found = 1;
                image_address = r_u32(images + index * 4);
            }
            hashes += 4;
        }
    }
    if (found == 0)
        return diagnostic_print(0x800E750C, texture_hash);
    width = r_s16(image_address + 4);
    height = r_s16(image_address + 6);
    bytes = width > 0 && height > 0 ? (uint32)width * (uint32)height * 2 : 0;
    rectangle = (PSX_RECT *)psx_addr(image_address, 8);
    pixels = (uint32 *)psx_addr(image_address + 8, bytes);
    LoadImagePSX(rectangle, pixels);
    width = r_s16(image_address + 0x20C);
    height = r_s16(image_address + 0x20E);
    bytes = width > 0 && height > 0 ? (uint32)width * (uint32)height * 2 : 0;
    rectangle = (PSX_RECT *)psx_addr(image_address + 0x208, 8);
    pixels = (uint32 *)psx_addr(image_address + 0x210, bytes);
    return (uint32)LoadImagePSX(rectangle, pixels);
}

uint32 brf_set_graph_label(uint32 actor_address, uint32 frame)
{
    uint32 texture;
    uint32 width;
    uint32 base_u;
    uint32 u0;
    uint32 u1;
    uint32 v0;
    uint32 v1;
    uint32 palette;

    FUNCTION_MARKER(0x800CEB80, "brf");
    texture = find_texture(string_code(0x800E7674));
    width = r_u8(texture + 0x0A) + 1;
    u0 = (uint32)((sint32)(width * frame) / 3);
    u1 = (uint32)((sint32)(width * (frame + 1)) / 3);
    base_u = r_u8(texture + 8);
    v1 = r_u8(texture + 0x0B);
    v0 = r_u8(texture + 9);
    v1 += v0 + 1;
    w_u8(actor_address + 0x91, v0);
    w_u8(actor_address + 0x99, v0);
    w_u8(actor_address + 0xA1, v1);
    w_u8(actor_address + 0xA9, v1);
    u0 += base_u;
    w_u8(actor_address + 0x90, u0);
    w_u8(actor_address + 0xA0, u0);
    u1 += base_u;
    w_u8(actor_address + 0x98, u1);
    w_u8(actor_address + 0xA8, u1);
    palette = r_u16(texture + 4);
    w_u16(actor_address + 0x9A, palette);
    palette = r_u16(texture + 6);
    w_u16(actor_address + 0x92, palette);
    return palette;
}

uint32 brf_reset_graph_transition(uint32 actor_address)
{
    uint32 index;
    uint32 selection;
    sint32 count;
    uint32 result;

    FUNCTION_MARKER(0x800CECAC, "brf");
    w_u32(actor_address + 0xAD5C, 0);
    w_u32(actor_address + 0xAD2C, 0);
    w_u32(actor_address + 0xAD44, 0);
    w_u32(actor_address + 0xAD48, 0);
    w_u32(actor_address + 0xADB8, 0);
    w_u32(actor_address + 0xADBC, 0);
    for (index = 1; index < 15; ++index)
        w_u8(actor_address + 0xA9A7 + index, 2);
    brf_set_graph_label(actor_address, 0);
    function_8003483c(0, 63, 193);
    selection = r_u32(actor_address + 0xA588);
    count = r_s16(0x800C5C70 + selection * 2);
    index = 0;
    while ((sint32)index < count)
    {
        w_u8(actor_address + 0xA597 + index, 0);
        selection = r_u32(actor_address + 0xA588);
        count = r_s16(0x800C5C70 + selection * 2);
        ++index;
    }
    result = sub_800176AC(8) + 8;
    w_u32(actor_address + 0xADC0, result);
    return result;
}

uint32 brf_reset_graph_face_transition(uint32 actor_address)
{
    uint32 index;
    uint32 selection;
    sint32 count;
    uint32 result;

    FUNCTION_MARKER(0x800CEDE0, "brf");
    w_u32(actor_address + 0xAD5C, 0);
    w_u32(actor_address + 0xAD40, 0);
    w_u32(actor_address + 0xAD44, 0);
    w_u32(actor_address + 0xAD48, 0);
    w_u32(actor_address + 0xADB8, 0);
    w_u32(actor_address + 0xADBC, 0);
    for (index = 1; index < 15; ++index)
        w_u8(actor_address + 0xA9A7 + index, 2);
    brf_set_graph_label(actor_address, 1);
    function_8003483c(0, 63, 193);
    selection = r_u32(actor_address + 0xA588);
    count = r_s16(0x800C5C70 + selection * 2);
    index = 0;
    while ((sint32)index < count)
    {
        w_u8(actor_address + 0xA597 + index, 0);
        selection = r_u32(actor_address + 0xA588);
        count = r_s16(0x800C5C70 + selection * 2);
        ++index;
    }
    result = sub_800176AC(8) + 8;
    w_u32(actor_address + 0xADC0, result);
    return result;
}

uint32 brf_update_portrait_graph(uint32 actor_address)
{
    uint32 state;
    uint32 packets;
    uint32 texture;
    uint32 packet;
    uint32 u0;
    uint32 u1;
    uint32 v0;
    uint32 v1;
    uint32 palette;

    FUNCTION_MARKER(0x800E244C, "brf");
    state = r_u32(actor_address + 0xAD20);
    packets = actor_address + 0x28C;
    switch (state)
    {
    case 0xFFFFFFFF:
    case 12:
        return brf_finish_graph(actor_address);
    case 0:
        return 0x800E2D30;
    case 1:
        if (r_u32(actor_address + 0xAD5C) != 0)
        {
            function_80039fd4();
            brf_reset_choice_states(actor_address);
            brf_reset_graph_transition(actor_address);
            w_u32(actor_address + 0xAD34, 0);
            brf_scale_graph_quads(actor_address, (uint32)-50, (uint32)-20, 250, 400, 8, 0x800C6200);
            w_u8(actor_address + 0xA597, 8);
            w_u8(actor_address + 0xA598, 8);
            w_u8(actor_address + 0xA599, 12);
            w_u8(actor_address + 0xA59A, 10);
            w_u8(actor_address + 0xA59B, 10);
            w_u8(actor_address + 0xA59E, 10);
        }
        brf_scroll_graph_rows(actor_address);
        break;
    case 2:
        if (r_u32(actor_address + 0xAD5C) != 0)
        {
            brf_clear_selected_choice_flags(actor_address);
            w_u32(actor_address + 0xADBC, 1);
            w_u8(actor_address + 0xA597, 8);
            w_u8(actor_address + 0xA598, 8);
            w_u8(actor_address + 0xA599, 12);
            w_u32(actor_address + 0xAD30, 0);
            w_u32(actor_address + 0xADB8, 0);
            w_u8(actor_address + 0xA59A, 10);
            w_u8(actor_address + 0xA59B, 10);
            w_u8(actor_address + 0xA59C, 10);
            w_u8(actor_address + 0xA59E, 10);
        }
        brf_crossfade_quads(actor_address, 16, 4, 5);
        break;
    case 3:
        if (r_u32(actor_address + 0xAD5C) != 0)
        {
            brf_clear_selected_choice_flags(actor_address);
            w_u8(actor_address + 0xA597, 8);
            w_u8(actor_address + 0xA598, 8);
            w_u8(actor_address + 0xA599, 12);
            w_u32(actor_address + 0xAD30, 0);
            w_u8(actor_address + 0xA59A, 10);
            w_u8(actor_address + 0xA59C, 10);
            w_u8(actor_address + 0xA59D, 10);
            w_u8(actor_address + 0xA59E, 10);
        }
        brf_crossfade_quads(actor_address, 16, 5, 6);
        break;
    case 4:
    case 10:
        if (r_u32(actor_address + 0xAD5C) != 0)
        {
            brf_clear_selected_choice_flags(actor_address);
            w_u8(actor_address + 0xA597, 8);
            w_u8(actor_address + 0xA598, 8);
            w_u8(actor_address + 0xA599, 12);
            w_u8(actor_address + 0xA59A, 10);
            w_u8(actor_address + 0xA59D, 10);
            w_u8(actor_address + 0xA59E, 10);
            if (state == 10)
                w_u8(actor_address + 0xA5A1, 9);
        }
        brf_update_cue_texture(actor_address, packets + 240, 4);
        break;
    case 5:
        if (r_u32(actor_address + 0xAD5C) != 0)
        {
            brf_reset_graph_face_transition(actor_address);
            w_u32(actor_address + 0xAD38, 0);
            brf_upload_graph_texture(actor_address, string_code(0x800E75CC));
            w_u8(actor_address + 0xA59F, 10);
            w_u8(actor_address + 0xA5A0, 10);
        }
        brf_animate_graph_scale(actor_address, 1, 500, 0, (uint32)-10, 600, 2, 0x800C6260);
        brf_update_cue_texture(actor_address, packets + 360, 5);
        brf_update_blink(actor_address, packets + 320, 0);
        return brf_update_graph_numbers(actor_address, packets + 320, packets + 360);
    case 6:
        if (r_u32(actor_address + 0xAD5C) != 0)
        {
            brf_clear_selected_choice_flags(actor_address);
            w_u32(actor_address + 0xAD30, 0);
            w_u8(actor_address + 0xA59F, 10);
            w_u8(actor_address + 0xA5A0, 10);
        }
        brf_animate_graph_scale(actor_address, 1, 500, 0, (uint32)-10, 600, 2, 0x800C6260);
        brf_update_cue_texture(actor_address, packets + 360, 5);
        brf_animate_face(actor_address, packets + 320);
        return brf_update_graph_numbers(actor_address, packets + 320, packets + 360);
    case 7:
        if (r_u32(actor_address + 0xAD5C) != 0)
        {
            brf_reset_graph_transition(actor_address);
            brf_scale_graph_quads(actor_address, 20, 90, 210, 400, 8, 0x800C6278);
            brf_upload_graph_texture(actor_address, string_code(0x800E7AF0));
            texture = brf_find_graph_texture(actor_address, string_code(0x800E7AF0));
            packet = packets + 400;
            u0 = r_u8(texture + 8);
            u1 = r_u8(texture + 0x0A);
            v0 = r_u8(texture + 9);
            v1 = r_u8(texture + 0x0B);
            u1 += u0;
            w_u8(packet + 0x0D, v0);
            w_u8(packet + 0x15, v0);
            v1 += v0;
            w_u8(packet + 0x0C, u0);
            w_u8(packet + 0x14, u1);
            w_u8(packet + 0x1C, u0);
            w_u8(packet + 0x1D, v1);
            w_u8(packet + 0x24, u1);
            w_u8(packet + 0x25, v1);
            palette = r_u16(texture + 4);
            w_u16(packet + 0x16, palette);
            palette = r_u16(texture + 6);
            w_u8(packet + 4, 0x80);
            w_u8(packet + 5, 0xC0);
            w_u8(packet + 6, 0xC0);
            w_u16(packet + 0x0E, palette);
            w_u8(actor_address + 0xA597, 8);
            w_u8(actor_address + 0xA598, 8);
            w_u8(actor_address + 0xA599, 12);
            w_u8(actor_address + 0xA59A, 10);
            w_u8(actor_address + 0xA59D, 10);
            w_u8(actor_address + 0xA59E, 10);
            w_u32(actor_address + 0xAD34, 0);
            w_u8(actor_address + 0xA5A1, 9);
        }
        brf_update_cue_texture(actor_address, packets + 240, 4);
        brf_pan_graph_portrait(actor_address, packets + 400);
        break;
    case 8:
    case 9:
        if (r_u32(actor_address + 0xAD5C) != 0)
        {
            brf_clear_selected_choice_flags(actor_address);
            w_u8(actor_address + 0xA597, 8);
            w_u8(actor_address + 0xA598, 8);
            w_u8(actor_address + 0xA599, 12);
            w_u8(actor_address + 0xA59A, 10);
            w_u8(actor_address + 0xA59D, 10);
            w_u8(actor_address + 0xA59E, 10);
            w_u32(actor_address + 0xAD34, 0);
            w_u8(actor_address + 0xA5A1, 9);
        }
        brf_update_cue_texture(actor_address, packets + 240, 4);
        if (state == 8)
            brf_pan_graph_portrait_left(actor_address, packets + 400);
        else
            brf_pan_graph_portrait_right(actor_address, packets + 400);
        break;
    case 11:
        if (r_u32(actor_address + 0xAD5C) != 0)
        {
            brf_clear_selected_choice_flags(actor_address);
            w_u8(actor_address + 0xA597, 8);
            w_u8(actor_address + 0xA598, 8);
            w_u8(actor_address + 0xA599, 12);
            w_u32(actor_address + 0xAD30, 0);
            w_u8(actor_address + 0xA59A, 10);
            w_u8(actor_address + 0xA59D, 10);
            w_u8(actor_address + 0xA59E, 10);
            w_u8(actor_address + 0xA5A1, 9);
            w_u8(actor_address + 0xA5A2, 10);
        }
        brf_crossfade_quads(actor_address, 16, 6, 11);
        break;
    default:
        return 0;
    }
    return brf_update_graph_numbers(actor_address, packets + 80, packets + 120);
}

uint32 brf_update_single_graph_numbers(uint32 actor_address, uint32 packet_address)
{
    uint32 texture;
    sint32 right;
    sint32 left;
    sint32 bottom;
    sint32 top;
    sint32 center_x;
    sint32 center_y;
    sint32 width;
    uint32 digit0;
    uint32 digit1;
    uint32 digit2;
    uint32 digit3;
    uint32 digit4;
    uint32 digit5;

    FUNCTION_MARKER(0x800CF7CC, "brf");
    texture = find_texture(string_code(0x800E7678));
    right = r_s16(packet_address + 0x10);
    left = r_s16(packet_address + 8);
    bottom = r_s16(packet_address + 0x1A);
    top = r_s16(packet_address + 0x0A);
    center_x = (right + left + 300) / 10;
    center_y = (bottom + top + 250) / 10;
    width = (right - left) / 10;
    digit0 = brf_normalize_selection((uint32)(center_x / 10));
    digit1 = brf_normalize_selection((uint32)(center_x % 10));
    digit2 = brf_normalize_selection((uint32)(center_y / 10));
    digit3 = brf_normalize_selection((uint32)(center_y % 10));
    digit4 = brf_normalize_selection((uint32)(width / 10));
    digit5 = brf_normalize_selection((uint32)(width % 10));
    write_graph_digit_uv(actor_address + 0x108, texture, digit0, 0);
    write_graph_digit_uv(actor_address + 0x130, texture, digit1, 0);
    write_graph_digit_uv(actor_address + 0x1A8, texture, digit2, 3);
    write_graph_digit_uv(actor_address + 0x1D0, texture, digit3, 0);
    write_graph_digit_uv(actor_address + 0x248, texture, digit4, 2);
    return write_graph_digit_uv(actor_address + 0x270, texture, digit5, 0);
}

void brf_update_single_graph(uint32 actor_address)
{
    sint32 state;

    FUNCTION_MARKER(0x800D3450, "brf");
    state = r_s32(actor_address + 0xAD20);
    if (state == 1)
    {
        if (r_u32(actor_address + 0xAD5C) != 0)
        {
            function_80039fd4();
            brf_reset_choice_states(actor_address);
            brf_reset_graph_transition(actor_address);
            brf_scale_graph_quads(actor_address, 0, 90, 450, 1100, 4, 0x800C5ED0);
            w_u8(actor_address + 0xA597, 10);
            w_u8(actor_address + 0xA598, 12);
            w_u32(actor_address + 0xAD38, 0);
            w_u32(actor_address + 0xAD30, 0);
            w_u8(actor_address + 0xA599, 8);
            w_u8(actor_address + 0xA59A, 8);
        }
        brf_animate_graph_scale(actor_address, 0, 0, 0, 90, 450, 1, 0x800C5F00);
        brf_update_single_graph_numbers(actor_address, actor_address + 0x2B4);
        brf_update_cue_texture(actor_address, actor_address + 0x28C, 0);
        brf_update_cue_texture(actor_address, actor_address + 0x32C, 0);
    }
    else if (state == -1 || state == 2)
        brf_finish_graph(actor_address);
}

void brf_update_final_graph(uint32 actor_address)
{
    sint32 state;

    FUNCTION_MARKER(0x800E2D50, "brf");
    state = r_s32(actor_address + 0xAD20);
    if (state == 1)
    {
        if (r_u32(actor_address + 0xAD5C) != 0)
        {
            function_80039fd4();
            w_u32(actor_address + 0xAD5C, 0);
        }
    }
    else if (state == -1 || state == 2)
    {
        w_u8(actor_address + 0xA595, 0);
        brf_finish_graph(actor_address);
    }
}

uint32 brf_reset_graph_eye_transition(uint32 actor_address)
{
    uint32 index;
    uint32 selection;
    sint32 count;
    uint32 result;

    FUNCTION_MARKER(0x800CEF14, "brf");
    w_u32(actor_address + 0xAD5C, 0);
    w_u32(actor_address + 0xAD44, 0);
    w_u32(actor_address + 0xAD48, 0);
    w_u32(actor_address + 0xADB8, 0);
    w_u32(actor_address + 0xADBC, 0);
    for (index = 1; index < 15; ++index)
        w_u8(actor_address + 0xA9A7 + index, 2);
    brf_set_graph_label(actor_address, 2);
    function_8003483c(0, 63, 193);
    selection = r_u32(actor_address + 0xA588);
    count = r_s16(0x800C5C70 + selection * 2);
    index = 0;
    while ((sint32)index < count)
    {
        w_u8(actor_address + 0xA597 + index, 0);
        selection = r_u32(actor_address + 0xA588);
        count = r_s16(0x800C5C70 + selection * 2);
        ++index;
    }
    result = sub_800176AC(8) + 8;
    w_u32(actor_address + 0xADC0, result);
    return result;
}

static uint32 write_graph_texture_uv(uint32 packet_address, uint32 texture)
{
    uint32 u0;
    uint32 u1;
    uint32 v0;
    uint32 v1;
    uint32 palette;

    u0 = r_u8(texture + 8);
    u1 = r_u8(texture + 0x0A);
    v0 = r_u8(texture + 9);
    v1 = r_u8(texture + 0x0B);
    u1 += u0 + 1;
    w_u8(packet_address + 0x0D, v0);
    w_u8(packet_address + 0x15, v0);
    v1 += v0 + 1;
    w_u8(packet_address + 0x0C, u0);
    w_u8(packet_address + 0x14, u1);
    w_u8(packet_address + 0x1C, u0);
    w_u8(packet_address + 0x1D, v1);
    w_u8(packet_address + 0x24, u1);
    w_u8(packet_address + 0x25, v1);
    palette = r_u16(texture + 4);
    w_u16(packet_address + 0x16, palette);
    palette = r_u16(texture + 6);
    w_u16(packet_address + 0x0E, palette);
    return palette;
}

uint32 brf_update_eye_graph(uint32 actor_address)
{
    uint32 state;
    uint32 packets;
    uint32 texture;
    uint32 result;

    FUNCTION_MARKER(0x800D2C40, "brf");
    state = r_u32(actor_address + 0xAD20);
    packets = actor_address + 0x28C;
    switch (state)
    {
    case 0xFFFFFFFF:
    case 11:
        return brf_finish_graph(actor_address);
    case 0:
        return 0x800D3434;
    case 1:
        if (r_u32(actor_address + 0xAD5C) != 0)
        {
            function_80039fd4();
            brf_reset_choice_states(actor_address);
            brf_reset_graph_eye_transition(actor_address);
            w_u8(actor_address + 0xA597, 10);
            w_u8(actor_address + 0xA598, 8);
        }
        brf_update_single_graph_numbers(actor_address, packets);
        return brf_update_cue_texture(actor_address, packets + 40, 10);
    case 2:
        if (r_u32(actor_address + 0xAD5C) != 0)
        {
            brf_reset_graph_face_transition(actor_address);
            w_u8(actor_address + 0xA599, 10);
            w_u8(actor_address + 0xA59A, 8);
            w_u8(actor_address + 0xA59B, 8);
        }
        brf_update_single_graph_numbers(actor_address, packets + 80);
        brf_update_cue_texture(actor_address, packets + 160, 7);
        return brf_update_blink(actor_address, packets + 120, 2);
    case 3:
    case 4:
        if (r_u32(actor_address + 0xAD5C) != 0)
        {
            brf_clear_selected_choice_flags(actor_address);
            texture = brf_find_graph_texture(actor_address, string_code(state == 3 ? 0x800E7748 : 0x800E7644));
            write_graph_texture_uv(packets + 120, texture);
            w_u8(actor_address + 0xA599, 10);
            w_u8(actor_address + 0xA59A, 8);
            w_u8(actor_address + 0xA59B, 8);
        }
        brf_update_single_graph_numbers(actor_address, packets + 80);
        result = brf_update_cue_texture(actor_address, packets + 160, 7);
        if (state == 3)
            return result;
        return brf_update_blink(actor_address, packets + 120, 2);
    case 5:
        if (r_u32(actor_address + 0xAD5C) != 0)
        {
            brf_clear_selected_choice_flags(actor_address);
            brf_upload_graph_texture(actor_address, string_code(0x800E7754));
            texture = brf_find_graph_texture(actor_address, string_code(0x800E7754));
            write_graph_texture_uv(packets + 280, texture);
            w_u32(actor_address + 0xAD30, 0);
            w_u8(actor_address + 0xA599, 10);
            w_u8(actor_address + 0xA59C, 10);
        }
        brf_update_single_graph_numbers(actor_address, packets + 80);
        return brf_crossfade_quads(actor_address, 4, 2, 5);
    case 6:
        if (r_u32(actor_address + 0xAD5C) != 0)
        {
            brf_clear_selected_choice_flags(actor_address);
            brf_upload_graph_texture(actor_address, string_code(0x800E7760));
            texture = brf_find_graph_texture(actor_address, string_code(0x800E7760));
            write_graph_texture_uv(packets + 320, texture);
            w_u32(actor_address + 0xAD30, 0);
            w_u8(actor_address + 0xA59C, 10);
            w_u8(actor_address + 0xA59D, 10);
        }
        brf_update_single_graph_numbers(actor_address, packets + 200);
        return brf_crossfade_quads(actor_address, 8, 5, 6);
    case 7:
        if (r_u32(actor_address + 0xAD5C) != 0)
        {
            brf_clear_selected_choice_flags(actor_address);
            brf_upload_graph_texture(actor_address, string_code(0x800E776C));
            texture = brf_find_graph_texture(actor_address, string_code(0x800E776C));
            write_graph_texture_uv(packets + 400, texture);
            w_u32(actor_address + 0xAD30, 0);
            w_u8(actor_address + 0xA59D, 10);
            w_u8(actor_address + 0xA59E, 10);
        }
        brf_update_single_graph_numbers(actor_address, packets + 240);
        return brf_crossfade_quads(actor_address, 4, 6, 7);
    case 8:
        if (r_u32(actor_address + 0xAD5C) != 0)
        {
            brf_reset_graph_transition(actor_address);
            brf_upload_graph_texture(actor_address, string_code(0x800E7774));
            texture = brf_find_graph_texture(actor_address, string_code(0x800E7774));
            write_graph_texture_uv(packets + 360, texture);
            brf_scale_graph_quads(actor_address, 0, 95, 100, 200, 3, 0x800C5EAC);
            w_u8(actor_address + 0xA59F, 10);
            w_u8(actor_address + 0xA5A1, 12);
        }
        return brf_update_single_graph_numbers(actor_address, packets + 320);
    case 9:
        if (r_u32(actor_address + 0xAD5C) != 0)
        {
            brf_clear_selected_choice_flags(actor_address);
            w_u32(actor_address + 0xAD30, 0);
            brf_upload_graph_texture(actor_address, string_code(0x800E7780));
            w_u8(actor_address + 0xA59F, 10);
            w_u8(actor_address + 0xA5A0, 10);
            w_u8(actor_address + 0xA5A1, 12);
        }
        brf_update_single_graph_numbers(actor_address, packets + 320);
        return brf_crossfade_quads(actor_address, 16, 8, 9);
    case 10:
        if (r_u32(actor_address + 0xAD5C) != 0)
        {
            brf_clear_selected_choice_flags(actor_address);
            brf_upload_graph_texture(actor_address, string_code(0x800E778C));
            w_u8(actor_address + 0xA5A0, 10);
            w_u8(actor_address + 0xA5A1, 12);
        }
        brf_update_single_graph_numbers(actor_address, packets + 360);
        return brf_update_cue_texture(actor_address, packets + 360, 0);
    default:
        return 0;
    }
}

uint32 brf_move_hidden_graph_right(uint32 actor_address, uint32 index, sint32 layer, uint32 amount)
{
    uint32 offset;
    uint32 result;

    FUNCTION_MARKER(0x800D15C8, "brf");
    if (r_s16(actor_address + index * 40 + 0x294) >= -127)
        return 2;
    switch (layer)
    {
    case 1: offset = 0xAD78; break;
    case 2: offset = 0xAD84; break;
    case 3: offset = 0xAD90; break;
    default: return layer < 3 ? 1 : 3;
    }
    result = r_u32(actor_address + offset) + amount;
    w_u32(actor_address + offset, result);
    return result;
}

uint32 brf_move_hidden_graph_left(uint32 actor_address, uint32 index, sint32 layer, uint32 amount)
{
    uint32 offset;
    uint32 result;

    FUNCTION_MARKER(0x800D1698, "brf");
    if (r_s16(actor_address + index * 40 + 0x29C) < 128)
        return 2;
    switch (layer)
    {
    case 1: offset = 0xAD78; break;
    case 2: offset = 0xAD84; break;
    case 3: offset = 0xAD90; break;
    default: return layer < 3 ? 1 : 3;
    }
    result = r_u32(actor_address + offset) - amount;
    w_u32(actor_address + offset, result);
    return result;
}

uint32 brf_apply_graph_layer_offsets(uint32 actor_address)
{
    uint32 x_offset;
    uint32 y_offset;
    uint32 scale;
    uint32 scaled_x;
    uint32 result;

    FUNCTION_MARKER(0x800D1068, "brf");
    x_offset = r_u32(actor_address + 0xAD78);
    y_offset = r_u32(actor_address + 0xAD7C);
    scale = r_u32(actor_address + 0xAD80);
    brf_scale_quad_rows(actor_address + 0x28C, 2, 0x800C5D5C, x_offset, y_offset, scale, 200);
    scaled_x = (uint32)((sint32)(x_offset * 12) / 10);
    brf_scale_quad_rows(actor_address + 0x28C, 11, 0x800C5D74, scaled_x, y_offset, scale, 200);
    scaled_x = (uint32)((sint32)(x_offset * 15) / 10);
    brf_scale_quad_rows(actor_address + 0x28C, 2, 0x800C5DF8, scaled_x, y_offset, scale, 200);
    result = r_u32(actor_address + 0xADB0) & 3;
    if (result != 0)
        result = function_8003483c(0, 48, 36);
    return result;
}

uint32 brf_animate_graph_layer_cycle(uint32 actor_address)
{
    sint32 phase;
    uint32 result;

    FUNCTION_MARKER(0x800D35F4, "brf");
    phase = r_s32(actor_address + 0xAD34);
    if (phase < 240)
        brf_move_hidden_graph_left(actor_address, 0, 1, 1);
    else if (phase == 240 || phase == 840)
    {
        w_u32(actor_address + 0xADB8, 0);
        w_u32(actor_address + 0xADBC, 1);
    }
    else if (phase >= 700 && phase < 840)
        brf_move_hidden_graph_right(actor_address, 0, 1, 1);
    brf_apply_graph_layer_offsets(actor_address);
    result = r_u32(actor_address + 0xAD34) + 1;
    w_u32(actor_address + 0xAD34, result);
    return result;
}

uint32 brf_apply_alternate_graph_layer_offsets(uint32 actor_address)
{
    uint32 x_offset;
    uint32 y_offset;
    uint32 scale;
    uint32 scaled_x;
    uint32 result;

    FUNCTION_MARKER(0x800D11B8, "brf");
    x_offset = r_u32(actor_address + 0xAD78);
    y_offset = r_u32(actor_address + 0xAD7C);
    scale = r_u32(actor_address + 0xAD80);
    brf_scale_quad_rows(actor_address + 0x28C, 2, 0x800C5E10, x_offset, y_offset, scale, 200);
    scaled_x = (uint32)((sint32)(x_offset * 12) / 10);
    brf_scale_quad_rows(actor_address + 0x28C, 9, 0x800C5E28, scaled_x, y_offset, scale, 200);
    scaled_x = (uint32)((sint32)(x_offset * 15) / 10);
    brf_scale_quad_rows(actor_address + 0x28C, 2, 0x800C5E94, scaled_x, y_offset, scale, 200);
    result = r_u32(actor_address + 0xADB0) & 3;
    if (result != 0)
        result = function_8003483c(0, 48, 36);
    return result;
}

uint32 brf_update_graph_input(uint32 actor_address, uint32 layout)
{
    uint32 pad;
    uint32 buttons;

    FUNCTION_MARKER(0x800D23F8, "brf");
    pad = r_u32(actor_address + 0xAD00);
    buttons = r_u16(pad + 2);
    if ((buttons & 0x2000) != 0)
    {
        w_u32(actor_address + 0xAD9C, 0);
        w_u32(actor_address + 0xADA0, 1);
    }
    else if ((buttons & 0x8000) != 0)
    {
        w_u32(actor_address + 0xAD9C, 1);
        w_u32(actor_address + 0xADA0, 1);
    }
    else if ((buttons & 0x1000) != 0)
    {
        w_u32(actor_address + 0xAD9C, 2);
        w_u32(actor_address + 0xADA0, 1);
    }
    else if ((buttons & 0x4000) != 0)
    {
        w_u32(actor_address + 0xAD9C, 3);
        w_u32(actor_address + 0xADA0, 1);
    }
    if ((buttons & 0x10) != 0)
    {
        w_u32(actor_address + 0xADA8, 4);
        w_u32(actor_address + 0xADAC, 1);
    }
    else if ((buttons & 0x80) != 0)
    {
        w_u32(actor_address + 0xADA8, 5);
        w_u32(actor_address + 0xADAC, 1);
    }
    if (r_u32(actor_address + 0xADA0) != 0 || r_u32(actor_address + 0xADAC) != 0)
        brf_apply_graph_input(actor_address, 0, 1);
    if (layout == 2)
        return brf_apply_graph_layer_offsets(actor_address);
    if (layout == 3)
        return brf_apply_alternate_graph_layer_offsets(actor_address);
    return 3;
}

uint32 brf_begin_graph_input(uint32 actor_address, uint32 layout)
{
    uint32 pad;

    FUNCTION_MARKER(0x800D254C, "brf");
    pad = r_u32(actor_address + 0xAD00);
    if (r_u16(pad + 2) == 0)
        return 1;
    w_u32(actor_address + 0xADA4, 1);
    return brf_update_graph_input(actor_address, layout);
}

uint32 brf_move_hidden_graph_up(uint32 actor_address, uint32 index, sint32 layer, uint32 amount)
{
    uint32 offset;
    uint32 result;

    FUNCTION_MARKER(0x800D1768, "brf");
    if (r_s16(actor_address + index * 40 + 0x2CE) < 89)
        return 2;
    switch (layer)
    {
    case 1: offset = 0xAD7C; break;
    case 2: offset = 0xAD88; break;
    case 3: offset = 0xAD94; break;
    default: return layer < 3 ? 1 : 3;
    }
    result = r_u32(actor_address + offset) - amount;
    w_u32(actor_address + offset, result);
    return result;
}

uint32 brf_move_hidden_graph_down(uint32 actor_address, uint32 index, sint32 layer, uint32 amount)
{
    uint32 offset;
    uint32 result;

    FUNCTION_MARKER(0x800D1838, "brf");
    if (r_s16(actor_address + index * 40 + 0x296) >= -104)
        return 2;
    switch (layer)
    {
    case 1: offset = 0xAD7C; break;
    case 2: offset = 0xAD88; break;
    case 3: offset = 0xAD94; break;
    default: return layer < 3 ? 1 : 3;
    }
    result = r_u32(actor_address + offset) + amount;
    w_u32(actor_address + offset, result);
    return result;
}

uint32 brf_increase_graph_scale(uint32 actor_address, sint32 layer, uint32 amount)
{
    uint32 offset;
    sint32 scale;
    uint32 result;

    FUNCTION_MARKER(0x800D1908, "brf");
    switch (layer)
    {
    case 1: offset = 0xAD80; break;
    case 2: offset = 0xAD8C; break;
    case 3: offset = 0xAD98; break;
    default: return layer < 3 ? 1 : 3;
    }
    scale = r_s32(actor_address + offset);
    if (scale < 391)
    {
        result = (uint32)scale + amount;
        w_u32(actor_address + offset, result);
        return result;
    }
    result = r_u32(actor_address + 0xADB0);
    if (result != 0)
        w_u32(actor_address + 0xADB0, 0);
    return result;
}

uint32 brf_decrease_graph_scale(uint32 actor_address, sint32 layer, uint32 amount)
{
    uint32 offset;
    sint32 scale;
    uint32 result;

    FUNCTION_MARKER(0x800D19FC, "brf");
    switch (layer)
    {
    case 1: offset = 0xAD80; break;
    case 2: offset = 0xAD8C; break;
    case 3: offset = 0xAD98; break;
    default: return layer < 3 ? 1 : 3;
    }
    scale = r_s32(actor_address + offset);
    if (scale >= 202)
    {
        result = (uint32)scale - amount;
        w_u32(actor_address + offset, result);
        return result;
    }
    result = r_u32(actor_address + 0xADB0);
    if (result != 0)
        w_u32(actor_address + 0xADB0, 0);
    return result;
}

uint32 brf_apply_graph_direction(uint32 actor_address, uint32 index, sint32 layer, uint32 amount)
{
    sint32 direction;

    FUNCTION_MARKER(0x800D1AF0, "brf");
    direction = r_s32(actor_address + 0xAD9C);
    switch (direction)
    {
    case 0: return brf_move_hidden_graph_left(actor_address, index, layer, amount);
    case 1: return brf_move_hidden_graph_right(actor_address, index, layer, amount);
    case 2: return brf_move_hidden_graph_down(actor_address, index, layer, amount);
    case 3: return brf_move_hidden_graph_up(actor_address, index, layer, amount);
    default: return direction < 2 ? 1 : 3;
    }
}

uint32 brf_apply_graph_zoom(uint32 actor_address, sint32 layer, uint32 amount)
{
    uint32 direction;

    FUNCTION_MARKER(0x800D1B8C, "brf");
    direction = r_u32(actor_address + 0xADA8);
    if (direction == 4)
        return brf_increase_graph_scale(actor_address, layer, amount);
    if (direction == 5)
        return brf_decrease_graph_scale(actor_address, layer, amount);
    return 5;
}

uint32 brf_advance_graph_input_state(uint32 actor_address)
{
    uint32 state;
    uint32 pad;
    uint32 buttons;
    uint32 direction;
    uint32 mask;
    uint32 result;

    FUNCTION_MARKER(0x800D130C, "brf");
    state = r_u32(actor_address + 0xADA0);
    pad = r_u32(actor_address + 0xAD00);
    buttons = r_u16(pad);
    if (state - 1 < 2 || state == 3)
    {
        direction = r_u32(actor_address + 0xAD9C);
        mask = 0;
        switch (direction)
        {
        case 0: mask = 0x2000; break;
        case 1: mask = 0x8000; break;
        case 2: mask = 0x1000; break;
        case 3: mask = 0x4000; break;
        }
        if (mask != 0)
        {
            if ((buttons & mask) == 0)
            {
                w_u32(actor_address + 0xADA0, state - 1);
                w_u32(actor_address + 0xADB8, 0);
                w_u32(actor_address + 0xADBC, 1);
            }
            else if (state != 3)
                w_u32(actor_address + 0xADA0, state + 1);
        }
    }
    state = r_u32(actor_address + 0xADAC);
    if (state - 1 < 2)
    {
        direction = r_u32(actor_address + 0xADA8);
        if (direction != 4 && direction != 5)
            return buttons & 0x80;
        mask = direction == 4 ? 0x10 : 0x80;
        if ((buttons & mask) != 0)
        {
            result = r_u32(actor_address + 0xADB0);
            w_u32(actor_address + 0xADAC, state + 1);
            result += 1;
            w_u32(actor_address + 0xADB0, result);
            return result;
        }
        w_u32(actor_address + 0xADAC, state - 1);
    }
    else
    {
        if (state != 3)
            return 4;
        direction = r_u32(actor_address + 0xADA8);
        if (direction != 4 && direction != 5)
            return buttons & 0x80;
        mask = direction == 4 ? 0x10 : 0x80;
        if ((buttons & mask) != 0)
            return 2;
        w_u32(actor_address + 0xADAC, 2);
    }
    w_u32(actor_address + 0xADB0, 0);
    w_u32(actor_address + 0xADB8, 0);
    w_u32(actor_address + 0xADBC, 1);
    return 1;
}

uint32 brf_apply_graph_input(uint32 actor_address, uint32 index, sint32 layer)
{
    uint32 state;
    uint32 amount;

    FUNCTION_MARKER(0x800D1BE4, "brf");
    brf_advance_graph_input_state(actor_address);
    state = r_u32(actor_address + 0xADAC);
    if (state != 0)
    {
        amount = state == 1 ? 1 : state == 2 ? 2 : 3;
        brf_apply_graph_zoom(actor_address, layer, amount);
    }
    state = r_u32(actor_address + 0xADA0);
    if (state == 0)
        return 1;
    amount = state == 1 ? 1 : state == 2 ? 2 : 3;
    return brf_apply_graph_direction(actor_address, index, layer, amount);
}

uint32 brf_cycle_normal_fog(uint32 actor_address, uint32 first_index, uint32 second_index)
{
    sint32 phase;
    uint32 first_packet;
    uint32 second_packet;
    uint32 first_color;
    uint32 second_color;
    uint32 mode;
    uint32 texture;
    uint32 result;

    FUNCTION_MARKER(0x800CD87C, "brf");
    phase = r_s32(actor_address + 0xAD38);
    first_packet = actor_address + 0x28C + first_index * 40;
    second_packet = actor_address + 0x28C + second_index * 40;
    if (phase < 64)
    {
        if (phase < 32)
        {
            second_color = (uint32)phase * 4;
            first_color = 128 - second_color;
        }
        else if (phase == 32)
        {
            mode = r_u32(actor_address + 0xAD74);
            if (mode == 1 || mode == 2)
            {
                texture = brf_find_graph_texture(actor_address, string_code(mode == 1 ? 0x800E753C : 0x800E754C));
                write_graph_texture_uv(first_packet, texture);
            }
            first_color = 0;
            second_color = 128;
        }
        else
        {
            first_color = ((uint32)phase - 32) * 4;
            second_color = 128 - first_color;
        }
        w_u8(first_packet + 4, first_color);
        w_u8(first_packet + 5, first_color);
        w_u8(first_packet + 6, first_color);
        w_u8(second_packet + 4, second_color);
        w_u8(second_packet + 5, second_color);
        w_u8(second_packet + 6, second_color);
        result = r_u32(actor_address + 0xAD38) + 1;
        w_u32(actor_address + 0xAD38, result);
        return result;
    }
    if (phase != 64)
        return 64;
    mode = r_u32(actor_address + 0xAD74);
    if (mode == 1 || mode == 2)
    {
        texture = brf_find_graph_texture(actor_address, string_code(mode == 1 ? 0x800E755C : 0x800E756C));
        write_graph_texture_uv(second_packet, texture);
        w_u32(actor_address + 0xAD74, mode == 1 ? 2 : 1);
    }
    w_u32(actor_address + 0xAD38, 0);
    w_u8(first_packet + 4, 128);
    w_u8(first_packet + 5, 128);
    w_u8(first_packet + 6, 128);
    w_u8(second_packet + 4, 0);
    w_u8(second_packet + 5, 0);
    w_u8(second_packet + 6, 0);
    return second_packet;
}

uint32 brf_cycle_secondary_normal_fog(uint32 actor_address, uint32 first_index, uint32 second_index)
{
    sint32 phase;
    uint32 first_packet;
    uint32 second_packet;
    uint32 first_color;
    uint32 second_color;
    uint32 mode;
    uint32 texture;
    uint32 result;

    FUNCTION_MARKER(0x800CDC5C, "brf");
    phase = r_s32(actor_address + 0xAD38);
    first_packet = actor_address + 0x28C + first_index * 40;
    second_packet = actor_address + 0x28C + second_index * 40;
    if (phase < 64)
    {
        if (phase < 32)
        {
            second_color = (uint32)phase * 4;
            first_color = 128 - second_color;
        }
        else if (phase == 32)
        {
            mode = r_u32(actor_address + 0xAD74);
            if (mode == 1 || mode == 2)
            {
                texture = brf_find_graph_texture(actor_address, string_code(mode == 1 ? 0x800E753C : 0x800E754C));
                write_graph_texture_uv(first_packet, texture);
            }
            first_color = 0;
            second_color = 128;
        }
        else
        {
            first_color = ((uint32)phase - 32) * 4;
            second_color = 128 - first_color;
        }
        w_u8(first_packet + 4, first_color);
        w_u8(first_packet + 5, first_color);
        w_u8(first_packet + 6, first_color);
        w_u8(second_packet + 4, second_color);
        w_u8(second_packet + 5, second_color);
        w_u8(second_packet + 6, second_color);
        result = r_u32(actor_address + 0xAD38) + 1;
        w_u32(actor_address + 0xAD38, result);
        return result;
    }
    if (phase != 64)
        return 64;
    mode = r_u32(actor_address + 0xAD74);
    if (mode == 1 || mode == 2)
    {
        texture = brf_find_graph_texture(actor_address, string_code(mode == 1 ? 0x800E755C : 0x800E756C));
        write_graph_texture_uv(second_packet, texture);
        w_u32(actor_address + 0xAD74, mode == 1 ? 2 : 1);
    }
    w_u32(actor_address + 0xAD38, 0);
    w_u8(first_packet + 4, 128);
    w_u8(first_packet + 5, 128);
    w_u8(first_packet + 6, 128);
    w_u8(second_packet + 4, 0);
    w_u8(second_packet + 5, 0);
    w_u8(second_packet + 6, 0);
    return second_packet;
}

uint32 brf_fade_portrait_labels(uint32 actor_address)
{
    uint32 color;
    uint32 index;
    uint32 packet;
    uint32 result;

    FUNCTION_MARKER(0x800DA550, "brf");
    color = 128 - (r_u32(actor_address + 0xAD30) << 2);
    w_u8(actor_address + 0x420, color);
    w_u8(actor_address + 0x421, color);
    w_u8(actor_address + 0x422, color);
    w_u8(actor_address + 0x448, color);
    w_u8(actor_address + 0x449, color);
    w_u8(actor_address + 0x44A, color);
    packet = actor_address + 0x46C;
    for (index = 12; index < 20; ++index)
    {
        w_u8(packet + 4, color);
        w_u8(packet + 5, color);
        w_u8(packet + 6, color);
        packet += 40;
    }
    result = r_u32(actor_address + 0xAD30) + 1;
    w_u32(actor_address + 0xAD30, result);
    return result;
}

uint32 brf_reveal_next_portrait_label(uint32 actor_address)
{
    uint32 index;
    uint32 result;

    FUNCTION_MARKER(0x800DA5CC, "brf");
    index = r_u32(actor_address + 0xAD34);
    w_u8(actor_address + index + 0xA5A3, 2);
    index = r_u32(actor_address + 0xAD34);
    if (r_u8(actor_address + index + 0xA9C2))
        function_8003483c(0, 48, 182);
    result = r_u32(actor_address + 0xAD34) + 1;
    w_u32(actor_address + 0xAD34, result);
    return result;
}

uint32 brf_advance_eye_closure(uint32 actor_address, uint32 packet_address)
{
    sint32 phase;
    uint32 name;
    uint32 texture;
    uint32 result;

    FUNCTION_MARKER(0x800CEA3C, "brf");
    phase = r_s32(actor_address + 0xAD30);
    name = 0;
    switch (phase)
    {
    case 0:
        name = 0x800E7644;
        break;
    case 4:
        name = 0x800E7650;
        break;
    case 7:
        name = 0x800E765C;
        break;
    case 10:
        name = 0x800E7668;
        break;
    }
    if (name)
    {
        texture = brf_find_graph_texture(actor_address, string_code(name));
        write_graph_texture_uv(packet_address, texture);
    }
    result = r_u32(actor_address + 0xAD30) + 1;
    w_u32(actor_address + 0xAD30, result);
    return result;
}

uint32 brf_update_portrait_label_graph(uint32 actor_address)
{
    uint32 state;
    uint32 packets;
    uint32 texture;
    uint32 index;
    uint32 first_packet;

    FUNCTION_MARKER(0x800DA668, "brf");
    state = r_u32(actor_address + 0xAD20);
    packets = actor_address + 0x28C;
    switch (state)
    {
    case 0xFFFFFFFF:
    case 17:
        return brf_finish_graph(actor_address);
    case 0:
        return 0x800DB0B0;
    case 1:
    case 13:
        if (r_u32(actor_address + 0xAD5C))
        {
            if (state == 1)
            {
                function_80039fd4();
                brf_reset_choice_states(actor_address);
            }
            brf_reset_graph_face_transition(actor_address);
            if (state == 13)
            {
                w_u8(packets + 4, 128);
                w_u8(packets + 5, 128);
                w_u8(packets + 6, 128);
                w_u8(packets + 44, 128);
                w_u8(packets + 45, 128);
                w_u8(packets + 46, 128);
                w_u8(packets + 84, 128);
                w_u8(packets + 85, 128);
                w_u8(packets + 86, 128);
            }
            w_u8(actor_address + 0xA597, 10);
            w_u8(actor_address + 0xA598, 8);
            w_u8(actor_address + 0xA599, 8);
        }
        brf_update_cue_texture(actor_address, packets + 80, 7);
        brf_update_blink(actor_address, packets + 40, 1);
        return brf_update_single_graph_numbers(actor_address, packets);
    case 2:
        if (r_u32(actor_address + 0xAD5C))
        {
            brf_clear_selected_choice_flags(actor_address);
            w_u8(actor_address + 0xA597, 10);
            w_u32(actor_address + 0xAD30, 0);
            w_u8(actor_address + 0xA598, 8);
            w_u8(actor_address + 0xA599, 8);
            w_u8(actor_address + 0xA59A, 8);
        }
        crossfade_three_to_one_graph_quads(actor_address);
        return brf_update_single_graph_numbers(actor_address, packets);
    case 3:
        if (r_u32(actor_address + 0xAD5C))
        {
            brf_clear_selected_choice_flags(actor_address);
            w_u8(actor_address + 0xA59A, 10);
            w_u8(actor_address + 0xA59B, 10);
            w_u32(actor_address + 0xAD30, 0);
            w_u8(actor_address + 0xA59C, 8);
            w_u8(actor_address + 0xA59D, 8);
        }
        crossfade_one_to_three_graph_quads(actor_address);
        return brf_update_single_graph_numbers(actor_address, packets + 120);
    case 4:
    case 5:
        if (r_u32(actor_address + 0xAD5C))
        {
            brf_clear_selected_choice_flags(actor_address);
            if (state == 5)
            {
                texture = brf_find_graph_texture(actor_address, string_code(0x800E7A10));
                write_graph_texture_uv(packets + 200, texture);
            }
            w_u8(actor_address + 0xA59B, 10);
            w_u8(actor_address + 0xA59C, 8);
            w_u8(actor_address + 0xA59D, 8);
        }
        brf_update_cue_texture(actor_address, packets + 240, 6);
        return brf_update_single_graph_numbers(actor_address, packets + 160);
    case 6:
        if (r_u32(actor_address + 0xAD5C))
        {
            brf_reset_graph_eye_transition(actor_address);
            brf_upload_graph_texture(actor_address, string_code(0x800E7A20));
            texture = brf_find_graph_texture(actor_address, string_code(0x800E7A20));
            write_graph_texture_uv(packets + 320, texture);
            w_u8(actor_address + 0xA59E, 12);
            w_u8(actor_address + 0xA5A0, 12);
            w_u8(actor_address + 0xA5A1, 8);
            w_u32(actor_address + 0xAD38, 0);
            w_u8(actor_address + 0xA5A2, 10);
            function_8003483c(0, 63, 188);
        }
        brighten_graph_packet_pair(actor_address, packets + 400, packets + 440);
        brf_update_cue_texture(actor_address, packets + 280, 9);
        first_packet = packets + 280;
        break;
    case 7:
        if (r_u32(actor_address + 0xAD5C))
        {
            brf_clear_selected_choice_flags(actor_address);
            brf_upload_graph_texture(actor_address, string_code(0x800E7A30));
            w_u8(actor_address + 0xA59E, 12);
            w_u8(actor_address + 0xA5A0, 12);
            w_u8(actor_address + 0xA5A1, 8);
            w_u32(actor_address + 0xAD34, 0);
            w_u8(actor_address + 0xA5A2, 10);
        }
        brf_reveal_next_portrait_label(actor_address);
        brf_update_cue_texture(actor_address, packets + 280, 9);
        first_packet = packets + 280;
        break;
    case 8:
        if (r_u32(actor_address + 0xAD5C))
        {
            brf_clear_selected_choice_flags(actor_address);
            brf_upload_graph_texture(actor_address, string_code(0x800E770C));
            w_u8(actor_address + 0xA59E, 12);
            w_u8(actor_address + 0xA5A0, 12);
            w_u8(actor_address + 0xA5A1, 8);
            w_u8(actor_address + 0xA5A2, 10);
            for (index = 12; index < 20; ++index)
                w_u8(actor_address + index + 0xA597, 2);
        }
        brf_update_cue_texture(actor_address, packets + 280, 9);
        first_packet = packets + 280;
        break;
    case 9:
        if (r_u32(actor_address + 0xAD5C))
        {
            brf_clear_selected_choice_flags(actor_address);
            w_u8(actor_address + 0xA59E, 12);
            w_u8(actor_address + 0xA59F, 12);
            w_u8(actor_address + 0xA5A0, 12);
            w_u8(actor_address + 0xA5A1, 8);
            w_u32(actor_address + 0xAD30, 0);
            w_u8(actor_address + 0xA5A2, 10);
            for (index = 12; index < 20; ++index)
                w_u8(actor_address + index + 0xA597, 2);
        }
        brf_crossfade_quads(actor_address, 16, 7, 8);
        first_packet = packets + 280;
        break;
    case 10:
    case 11:
        if (r_u32(actor_address + 0xAD5C))
        {
            brf_clear_selected_choice_flags(actor_address);
            w_u8(actor_address + 0xA59F, 12);
            w_u8(actor_address + 0xA5A0, 12);
            w_u8(actor_address + 0xA5A1, 8);
            if (state == 11)
                w_u32(actor_address + 0xAD30, 0);
            w_u8(actor_address + 0xA5A2, 10);
            for (index = 12; index < 20; ++index)
                w_u8(actor_address + index + 0xA597, 2);
        }
        brf_update_cue_texture(actor_address, packets + 320, 8);
        if (state == 11)
            brf_fade_portrait_labels(actor_address);
        first_packet = packets + 320;
        break;
    case 12:
        if (r_u32(actor_address + 0xAD5C))
        {
            brf_clear_selected_choice_flags(actor_address);
            w_u8(actor_address + 0xA59F, 12);
            w_u8(actor_address + 0xA5A0, 12);
        }
        brf_update_cue_texture(actor_address, packets + 320, 8);
        first_packet = packets + 320;
        break;
    case 14:
        if (r_u32(actor_address + 0xAD5C))
        {
            brf_clear_selected_choice_flags(actor_address);
            w_u8(actor_address + 0xA597, 10);
            w_u32(actor_address + 0xAD34, 0);
            w_u8(actor_address + 0xA598, 8);
            w_u8(actor_address + 0xA599, 8);
        }
        brf_update_cue_texture(actor_address, packets + 80, 7);
        brf_advance_alternate_eye_sequence(actor_address, packets + 40);
        return brf_update_single_graph_numbers(actor_address, packets);
    case 15:
        if (r_u32(actor_address + 0xAD5C))
        {
            brf_clear_selected_choice_flags(actor_address);
            w_u8(actor_address + 0xA597, 10);
            w_u8(actor_address + 0xA598, 8);
            w_u8(actor_address + 0xA599, 8);
        }
        brf_update_cue_texture(actor_address, packets + 80, 7);
        brf_update_blink(actor_address, packets + 40, 2);
        return brf_update_single_graph_numbers(actor_address, packets);
    case 16:
        if (r_u32(actor_address + 0xAD5C))
        {
            brf_clear_selected_choice_flags(actor_address);
            w_u8(actor_address + 0xA597, 10);
            w_u32(actor_address + 0xAD30, 0);
            w_u8(actor_address + 0xA598, 8);
            w_u8(actor_address + 0xA599, 8);
        }
        brf_advance_eye_closure(actor_address, packets + 40);
        brf_update_cue_texture(actor_address, packets + 80, 7);
        return brf_update_single_graph_numbers(actor_address, packets);
    default:
        return 0;
    }
    brf_animate_graph_scale(actor_address, 1, 600, 0, 80, 400, 3, 0x800C6050);
    return brf_update_graph_numbers(actor_address, first_packet, packets + 360);
}

uint32 brf_update_multi_portrait_graph(uint32 actor_address)
{
    uint32 state;
    uint32 packets;
    uint32 packet;
    uint32 texture;
    uint32 u0;
    uint32 u1;
    uint32 v0;
    uint32 v1;
    uint32 palette;

    FUNCTION_MARKER(0x800DB3E4, "brf");
    state = r_u32(actor_address + 0xAD20);
    packets = actor_address + 0x28C;
    switch (state)
    {
    case 0xFFFFFFFF:
    case 19:
        return brf_finish_graph(actor_address);
    case 0:
        return 0x800DBB60;
    case 1:
        if (r_u32(actor_address + 0xAD5C))
        {
            function_80039fd4();
            brf_reset_choice_states(actor_address);
            brf_reset_graph_face_transition(actor_address);
            w_u8(actor_address + 0xA597, 10);
            w_u8(actor_address + 0xA598, 8);
            w_u8(actor_address + 0xA599, 8);
        }
        brf_update_cue_texture(actor_address, packets + 80, 7);
        brf_update_blink(actor_address, packets + 40, 2);
        return brf_update_single_graph_numbers(actor_address, packets);
    case 2:
    case 11:
        if (r_u32(actor_address + 0xAD5C))
        {
            brf_clear_selected_choice_flags(actor_address);
            w_u8(actor_address + 0xA597, 10);
            w_u32(actor_address + 0xAD34, 0);
            w_u8(actor_address + 0xA598, 8);
            w_u8(actor_address + 0xA599, 8);
        }
        brf_advance_eye_sequence(actor_address, packets + 40);
        return brf_update_single_graph_numbers(actor_address, packets);
    case 3:
    case 12:
        if (r_u32(actor_address + 0xAD5C))
        {
            brf_clear_selected_choice_flags(actor_address);
            w_u8(actor_address + 0xA597, 10);
            w_u8(actor_address + 0xA598, 8);
            w_u8(actor_address + 0xA599, 8);
        }
        brf_update_cue_texture(actor_address, packets + 80, 7);
        brf_update_blink(actor_address, packets + 40, 1);
        return brf_update_single_graph_numbers(actor_address, packets);
    case 4:
    case 13:
        if (r_u32(actor_address + 0xAD5C))
        {
            brf_clear_selected_choice_flags(actor_address);
            w_u8(actor_address + 0xA597, 10);
            w_u32(actor_address + 0xAD30, 0);
            w_u8(actor_address + 0xA598, 8);
            w_u8(actor_address + 0xA599, 8);
            w_u8(actor_address + 0xA59A, 8);
        }
        crossfade_three_to_one_graph_quads(actor_address);
        return brf_update_single_graph_numbers(actor_address, packets);
    case 5:
    case 14:
        if (r_u32(actor_address + 0xAD5C))
        {
            brf_clear_selected_choice_flags(actor_address);
            w_u8(actor_address + 0xA59A, 10);
            w_u8(actor_address + 0xA59B, 10);
            w_u32(actor_address + 0xAD30, 0);
            w_u8(actor_address + 0xA59C, 8);
            w_u8(actor_address + 0xA59D, 8);
        }
        crossfade_one_to_three_graph_quads(actor_address);
        return brf_update_single_graph_numbers(actor_address, packets + 160);
    case 6:
    case 15:
        if (r_u32(actor_address + 0xAD5C))
        {
            brf_clear_selected_choice_flags(actor_address);
            w_u8(actor_address + 0xA59B, 10);
            w_u8(actor_address + 0xA59C, 8);
            w_u8(actor_address + 0xA59D, 8);
        }
        brf_update_cue_texture(actor_address, packets + 240, 6);
        return brf_update_single_graph_numbers(actor_address, packets + 160);
    case 7:
        if (r_u32(actor_address + 0xAD5C))
        {
            brf_reset_graph_eye_transition(actor_address);
            w_u8(actor_address + 0xA59F, 10);
            w_u8(actor_address + 0xA5A0, 10);
        }
        return brf_update_graph_numbers(actor_address, packets + 280, packets + 320);
    case 8:
    case 17:
        if (r_u32(actor_address + 0xAD5C))
        {
            brf_clear_selected_choice_flags(actor_address);
            w_u32(actor_address + 0xAD30, 0);
            w_u8(actor_address + 0xA59E, 10);
            w_u8(actor_address + 0xA59F, 10);
            w_u8(actor_address + 0xA5A0, 10);
        }
        brf_crossfade_quads(actor_address, 16, 9, 7);
        if (state == 8)
            return brf_update_graph_numbers(actor_address, packets + 280, packets + 320);
        return brf_update_graph_numbers(actor_address, packets + 320, packets + 360);
    case 9:
    case 18:
        if (r_u32(actor_address + 0xAD5C))
        {
            brf_clear_selected_choice_flags(actor_address);
            w_u8(actor_address + 0xA59E, 10);
            w_u8(actor_address + 0xA59F, 10);
        }
        brf_update_cue_texture(actor_address, packets + 280, 8);
        return brf_update_graph_numbers(actor_address, packets + 280, packets + 320);
    case 10:
        if (r_u32(actor_address + 0xAD5C))
        {
            brf_reset_graph_face_transition(actor_address);
            texture = brf_find_graph_texture(actor_address, string_code(0x800E7644));
            packet = packets + 40;
            u0 = r_u8(texture + 8);
            u1 = r_u8(texture + 0x0A);
            v0 = r_u8(texture + 9);
            v1 = r_u8(texture + 0x0B);
            u1 += u0 + 1;
            w_u8(packet + 0x0D, v0);
            w_u8(packet + 0x15, v0);
            v1 += v0 + 1;
            w_u8(packet + 0x0C, u0);
            w_u8(packet + 0x14, u1);
            w_u8(packet + 0x1C, u0);
            w_u8(packet + 0x1D, v1);
            w_u8(packet + 0x24, u1);
            w_u8(packet + 0x25, v1);
            palette = r_u16(texture + 4);
            w_u16(packet + 0x16, palette);
            palette = r_u16(texture + 6);
            w_u8(packets + 4, 128);
            w_u8(packets + 5, 128);
            w_u8(packets + 6, 128);
            w_u8(packets + 44, 128);
            w_u8(packets + 45, 128);
            w_u8(packets + 46, 128);
            w_u8(packets + 84, 128);
            w_u8(packets + 85, 128);
            w_u8(packets + 86, 128);
            w_u16(packet + 0x0E, palette);
            w_u8(actor_address + 0xA597, 10);
            w_u8(actor_address + 0xA598, 8);
            w_u8(actor_address + 0xA599, 8);
        }
        brf_update_cue_texture(actor_address, packets + 80, 7);
        brf_update_blink(actor_address, packets + 40, 2);
        return brf_update_single_graph_numbers(actor_address, packets);
    case 16:
        if (r_u32(actor_address + 0xAD5C))
        {
            brf_reset_graph_eye_transition(actor_address);
            w_u8(packets + 364, 128);
            w_u8(packets + 365, 128);
            w_u8(packets + 366, 128);
            w_u8(actor_address + 0xA59F, 10);
            w_u8(actor_address + 0xA5A0, 10);
        }
        return brf_update_graph_numbers(actor_address, packets + 320, packets + 360);
    default:
        return 0;
    }
}

uint32 brf_shift_cue_quad(uint32 actor_address, uint32 cue_hash, uint32 index)
{
    uint32 cue;
    uint32 value;
    uint32 previous;
    uint32 packet;
    uint32 step;
    uint32 y0;
    uint32 y1;
    uint32 y2;
    uint32 y3;
    uint32 result;

    FUNCTION_MARKER(0x800D0C18, "brf");
    cue = consume_stream_cue(cue_hash);
    previous = r_u32(actor_address + 0xAD70);
    value = cue & 0xFF;
    w_u32(actor_address + 0xAD6C, cue);
    if (previous == value)
    {
        if (!r_u32(actor_address + 0xAD48))
        {
            w_u32(actor_address + 0xAD70, value);
            return 1;
        }
        w_u32(actor_address + 0xAD48, 0);
    }
    else
        w_u32(actor_address + 0xAD48, 1);
    if (value == 1 || value == 2)
    {
        packet = actor_address + 0x28C + 40 * index;
        step = value == 1 ? 2 : (uint32)-2;
        y0 = r_u16(packet + 0x0A);
        y1 = r_u16(packet + 0x12);
        w_u16(packet + 0x0A, y0 + step);
        y2 = r_u16(packet + 0x1A);
        w_u16(packet + 0x12, y1 + step);
        y3 = r_u16(packet + 0x22);
        w_u16(packet + 0x1A, y2 + step);
        w_u16(packet + 0x22, y3 + step);
        result = packet;
    }
    else
        result = value < 2 ? 2 : index << 2;
    w_u32(actor_address + 0xAD70, value);
    return result;
}

uint32 brf_slide_tinted_portrait(uint32 actor_address)
{
    sint32 phase;
    uint32 left;
    uint32 right;
    uint32 packets;
    uint32 result;

    FUNCTION_MARKER(0x800DBB7C, "brf");
    phase = r_s32(actor_address + 0xAD34);
    if (phase < 201)
    {
        right = (uint32)phase * 3 - 650;
        left = (uint32)phase * 3 - 904;
    }
    else
    {
        right = (uint32)-50;
        left = (uint32)-304;
    }
    packets = actor_address + 0x28C;
    w_u16(packets + 0x14A, (uint32)-150);
    w_u16(packets + 0x152, (uint32)-150);
    w_u16(packets + 0x148, left);
    w_u16(packets + 0x150, right);
    w_u16(packets + 0x158, left);
    w_u16(packets + 0x15A, 105);
    w_u16(packets + 0x160, right);
    w_u16(packets + 0x162, 105);
    phase = r_s32(actor_address + 0xAD34);
    if (phase == 168)
        function_8003483c(224, 63, 178);
    else if (phase == 136)
        function_8003483c(224, 48, 177);
    else if (phase == 200)
        function_8003483c(235, 63, 177);
    result = r_u32(actor_address + 0xAD34) + 1;
    w_u32(actor_address + 0xAD34, result);
    return result;
}

uint32 brf_update_portrait_slide_graph(uint32 actor_address)
{
    uint32 state;
    uint32 packets;
    uint32 packet;
    uint32 texture;
    uint32 u0;
    uint32 u1;
    uint32 v0;
    uint32 v1;
    uint32 palette;

    FUNCTION_MARKER(0x800DBC8C, "brf");
    state = r_u32(actor_address + 0xAD20);
    packets = actor_address + 0x28C;
    switch (state)
    {
    case 0xFFFFFFFF:
    case 9:
        return brf_finish_graph(actor_address);
    case 0:
        return 0x800DC2E8;
    case 1:
        if (r_u32(actor_address + 0xAD5C))
        {
            function_80039fd4();
            brf_reset_choice_states(actor_address);
            brf_reset_graph_eye_transition(actor_address);
            brf_scale_graph_quads(actor_address, 50, 90, 300, 450, 3, 0x800C60BC);
            w_u8(actor_address + 0xA598, 10);
            w_u8(actor_address + 0xA599, 10);
        }
        brf_update_cue_texture(actor_address, packets + 80, 9);
        return brf_update_graph_numbers(actor_address, packets + 40, packets + 80);
    case 2:
        if (r_u32(actor_address + 0xAD5C))
        {
            brf_clear_selected_choice_flags(actor_address);
            w_u32(actor_address + 0xAD30, 0);
            w_u8(actor_address + 0xA597, 10);
            w_u8(actor_address + 0xA598, 10);
            w_u8(actor_address + 0xA599, 10);
        }
        brf_crossfade_quads(actor_address, 16, 2, 0);
        return brf_update_graph_numbers(actor_address, packets + 40, packets + 80);
    case 3:
        if (r_u32(actor_address + 0xAD5C))
        {
            brf_clear_selected_choice_flags(actor_address);
            brf_upload_graph_texture(actor_address, string_code(0x800E7AE4));
            texture = brf_find_graph_texture(actor_address, string_code(0x800E7AE4));
            write_graph_texture_uv(packets + 240, texture);
            w_u8(actor_address + 0xA597, 10);
            w_u8(actor_address + 0xA598, 10);
        }
        brf_update_cue_texture(actor_address, packets, 8);
        return brf_update_graph_numbers(actor_address, packets, packets + 40);
    case 4:
        if (r_u32(actor_address + 0xAD5C))
        {
            brf_reset_graph_transition(actor_address);
            brf_scale_graph_quads(actor_address, 40, 90, 300, 750, 5, 0x800C60E0);
            w_u32(actor_address + 0xAD34, 0);
            brf_upload_graph_texture(actor_address, string_code(0x800E7AF0));
            texture = brf_find_graph_texture(actor_address, string_code(0x800E7AF0));
            packet = packets + 320;
            u0 = r_u8(texture + 8);
            u1 = r_u8(texture + 0x0A);
            v0 = r_u8(texture + 9);
            v1 = r_u8(texture + 0x0B);
            u1 += u0 + 1;
            w_u8(packet + 0x0D, v0);
            w_u8(packet + 0x15, v0);
            v1 += v0 + 1;
            w_u8(packet + 0x0C, u0);
            w_u8(packet + 0x14, u1);
            w_u8(packet + 0x1C, u0);
            w_u8(packet + 0x1D, v1);
            w_u8(packet + 0x24, u1);
            w_u8(packet + 0x25, v1);
            palette = r_u16(texture + 4);
            w_u16(packet + 0x16, palette);
            palette = r_u16(texture + 6);
            w_u8(packet + 4, 128);
            w_u8(packet + 5, 192);
            w_u8(packet + 6, 192);
            w_u16(packet + 0x0E, palette);
            w_u8(actor_address + 0xA59A, 10);
            w_u8(actor_address + 0xA59B, 10);
            w_u8(actor_address + 0xA59D, 12);
            w_u8(actor_address + 0xA59E, 12);
            w_u8(actor_address + 0xA59F, 8);
        }
        brf_update_cue_texture(actor_address, packets + 120, 4);
        brf_update_graph_numbers(actor_address, packets + 240, packets + 280);
        return brf_slide_tinted_portrait(actor_address);
    case 5:
    case 7:
        if (r_u32(actor_address + 0xAD5C))
        {
            brf_clear_selected_choice_flags(actor_address);
            w_u8(actor_address + 0xA59A, 10);
            w_u8(actor_address + 0xA59B, 10);
            w_u8(actor_address + 0xA59C, 10);
            w_u8(actor_address + 0xA59D, 12);
            w_u8(actor_address + 0xA59E, 12);
            w_u32(actor_address + 0xAD30, 0);
            w_u8(actor_address + 0xA59F, 8);
        }
        brf_crossfade_quads(actor_address, 16, state == 5 ? 3 : 5, state == 5 ? 5 : 3);
        return brf_update_graph_numbers(actor_address, packets + 240, packets + 280);
    case 6:
        if (r_u32(actor_address + 0xAD5C))
        {
            brf_clear_selected_choice_flags(actor_address);
            w_u8(actor_address + 0xA59B, 10);
            w_u8(actor_address + 0xA59C, 10);
            w_u8(actor_address + 0xA59D, 12);
            w_u8(actor_address + 0xA59E, 12);
            w_u8(actor_address + 0xA59F, 8);
        }
        brf_update_cue_texture(actor_address, packets + 200, 3);
        brf_update_graph_numbers(actor_address, packets + 240, packets + 280);
        return brf_shift_cue_quad(actor_address, string_code(0x800E7AF8), 8);
    case 8:
        if (r_u32(actor_address + 0xAD5C))
        {
            brf_clear_selected_choice_flags(actor_address);
            w_u8(actor_address + 0xA59A, 10);
            w_u8(actor_address + 0xA59B, 10);
            w_u8(actor_address + 0xA59D, 12);
            w_u8(actor_address + 0xA59E, 12);
            w_u8(actor_address + 0xA59F, 8);
        }
        brf_update_cue_texture(actor_address, packets + 120, 4);
        return brf_update_graph_numbers(actor_address, packets + 240, packets + 280);
    default:
        return 0;
    }
}

uint32 brf_set_eye_sequence_frame(uint32 actor_address, uint32 packet_address, sint32 frame)
{
    uint32 texture;
    uint32 hash;

    FUNCTION_MARKER(0x800CE6BC, "brf");
    hash = r_u16(0x800C7850 + ((uint32)(frame / 3) << 1));
    texture = brf_find_graph_texture(actor_address, hash);
    return write_graph_texture_uv(packet_address, texture);
}

uint32 brf_set_alternate_eye_sequence_frame(uint32 actor_address, uint32 packet_address, sint32 frame)
{
    uint32 texture;
    uint32 hash;

    FUNCTION_MARKER(0x800CE768, "brf");
    hash = r_u16(0x800C785C + ((uint32)(frame / 3) << 1));
    texture = brf_find_graph_texture(actor_address, hash);
    return write_graph_texture_uv(packet_address, texture);
}

uint32 brf_advance_eye_sequence(uint32 actor_address, uint32 packet_address)
{
    sint32 phase;
    uint32 result;

    FUNCTION_MARKER(0x800CE814, "brf");
    phase = r_s32(actor_address + 0xAD34);
    if ((uint32)(phase / 3) * 3 == (uint32)phase - 2)
        brf_set_eye_sequence_frame(actor_address, packet_address, phase);
    result = r_u32(actor_address + 0xAD34) + 1;
    w_u32(actor_address + 0xAD34, result);
    return result;
}

uint32 brf_advance_alternate_eye_sequence(uint32 actor_address, uint32 packet_address)
{
    sint32 phase;
    uint32 result;

    FUNCTION_MARKER(0x800CE898, "brf");
    phase = r_s32(actor_address + 0xAD34);
    if ((uint32)(phase / 3) * 3 == (uint32)phase - 2)
        brf_set_alternate_eye_sequence_frame(actor_address, packet_address, phase);
    result = r_u32(actor_address + 0xAD34) + 1;
    w_u32(actor_address + 0xAD34, result);
    return result;
}

uint32 brf_update_eye_expression_graph(uint32 actor_address)
{
    uint32 state;
    uint32 packets;
    uint32 texture;

    FUNCTION_MARKER(0x800D9D50, "brf");
    state = r_u32(actor_address + 0xAD20);
    packets = actor_address + 0x28C;
    switch (state)
    {
    case 0xFFFFFFFF:
    case 12:
        return brf_finish_graph(actor_address);
    case 0:
        return 0x800DA3EC;
    case 1:
        if (r_u32(actor_address + 0xAD5C))
        {
            function_80039fd4();
            brf_reset_choice_states(actor_address);
            brf_reset_graph_face_transition(actor_address);
            w_u8(actor_address + 0xA597, 10);
            w_u8(actor_address + 0xA598, 8);
            w_u8(actor_address + 0xA599, 8);
        }
        brf_update_cue_texture(actor_address, packets + 80, 7);
        brf_update_blink(actor_address, packets + 40, 2);
        return brf_update_single_graph_numbers(actor_address, packets);
    case 2:
    case 3:
        if (r_u32(actor_address + 0xAD5C))
        {
            brf_clear_selected_choice_flags(actor_address);
            texture = brf_find_graph_texture(actor_address, string_code(state == 2 ? 0x800E7748 : 0x800E7644));
            write_graph_texture_uv(packets + 40, texture);
            w_u8(actor_address + 0xA597, 10);
            w_u8(actor_address + 0xA598, 8);
            w_u8(actor_address + 0xA599, 8);
        }
        brf_update_cue_texture(actor_address, packets + 80, 7);
        if (state == 3)
            brf_update_blink(actor_address, packets + 40, 2);
        return brf_update_single_graph_numbers(actor_address, packets);
    case 4:
        if (r_u32(actor_address + 0xAD5C))
        {
            brf_reset_graph_transition(actor_address);
            brf_scale_graph_quads(actor_address, 0, 80, 100, 160, 6, 0x800C6008);
            w_u8(actor_address + 0xA59A, 10);
            w_u8(actor_address + 0xA59C, 10);
            w_u8(actor_address + 0xA59D, 8);
            w_u8(actor_address + 0xA59E, 8);
            w_u8(actor_address + 0xA59F, 12);
        }
        brf_update_cue_texture(actor_address, packets + 120, 4);
        return brf_update_single_graph_numbers(actor_address, packets + 320);
    case 5:
    case 6:
        if (r_u32(actor_address + 0xAD5C))
        {
            brf_clear_selected_choice_flags(actor_address);
            w_u8(actor_address + 0xA59A, 10);
            w_u8(actor_address + 0xA59B, 10);
            w_u8(actor_address + 0xA59C, 10);
            w_u8(actor_address + 0xA59D, 8);
            w_u8(actor_address + 0xA59E, 8);
            w_u32(actor_address + 0xAD30, 0);
            w_u8(actor_address + 0xA59F, 12);
        }
        brf_crossfade_quads(actor_address, 16, state == 5 ? 3 : 4, state == 5 ? 4 : 3);
        return brf_update_single_graph_numbers(actor_address, packets + 320);
    case 7:
        if (r_u32(actor_address + 0xAD5C))
        {
            brf_reset_graph_face_transition(actor_address);
            w_u8(actor_address + 0xA597, 10);
            w_u8(actor_address + 0xA598, 8);
            w_u8(actor_address + 0xA599, 8);
        }
        brf_update_cue_texture(actor_address, packets + 80, 7);
        brf_update_blink(actor_address, packets + 40, 1);
        return brf_update_single_graph_numbers(actor_address, packets);
    case 8:
    case 10:
    case 11:
        if (r_u32(actor_address + 0xAD5C))
        {
            brf_clear_selected_choice_flags(actor_address);
            w_u8(actor_address + 0xA597, 10);
            w_u32(actor_address + 0xAD34, 0);
            w_u8(actor_address + 0xA598, 8);
            w_u8(actor_address + 0xA599, 8);
        }
        if (state == 8)
            brf_advance_alternate_eye_sequence(actor_address, packets + 40);
        else if (state == 10)
            brf_advance_eye_sequence(actor_address, packets + 40);
        else
            brf_update_blink(actor_address, packets + 40, 1);
        return brf_update_single_graph_numbers(actor_address, packets);
    case 9:
        if (r_u32(actor_address + 0xAD5C))
        {
            brf_clear_selected_choice_flags(actor_address);
            w_u8(actor_address + 0xA597, 10);
            w_u8(actor_address + 0xA598, 8);
            w_u8(actor_address + 0xA599, 8);
        }
        brf_update_blink(actor_address, packets + 40, 2);
        return brf_update_single_graph_numbers(actor_address, packets);
    default:
        return 0;
    }
}

uint32 brf_begin_paired_face_graph_input(uint32 actor_address, uint32 alternate)
{
    uint32 pressed;
    uint32 mode;

    FUNCTION_MARKER(0x800D2598, "brf");
    pressed = r_u16(r_u32(actor_address + 0xAD00) + 2);
    if (pressed & 0x20)
    {
        w_u32(actor_address + 0xADA4, alternate ? 1 : 3);
        if (alternate)
            brf_reset_graph_transition(actor_address);
        else
            brf_reset_graph_eye_transition(actor_address);
        return function_8003483c(0, 63, 176);
    }
    mode = alternate ? 3 : 2;
    if (pressed)
    {
        w_u32(actor_address + 0xADA4, mode);
        return brf_update_face_graph_input(actor_address);
    }
    return mode;
}

uint32 brf_update_paired_face_graph(uint32 actor_address)
{
    uint32 state;
    uint32 packets;
    uint32 x;
    uint32 y;
    uint32 scale;
    uint32 texture;

    FUNCTION_MARKER(0x800D97A0, "brf");
    state = r_u32(actor_address + 0xAD20);
    packets = actor_address + 0x28C;
    switch (state)
    {
    case 0xFFFFFFFF:
    case 3:
        return brf_finish_graph(actor_address);
    case 0:
        return 0x800D9D30;
    case 1:
        if (r_u32(actor_address + 0xAD5C))
        {
            function_80039fd4();
            brf_reset_choice_states(actor_address);
            brf_reset_graph_eye_transition(actor_address);
            w_u32(actor_address + 0xAD84, 0);
            x = r_u32(actor_address + 0xAD84);
            w_u32(actor_address + 0xAD88, 30);
            y = r_u32(actor_address + 0xAD88);
            w_u32(actor_address + 0xAD7C, 30);
            w_u32(actor_address + 0xAD8C, 240);
            w_u32(actor_address + 0xAD94, 30);
            scale = r_u32(actor_address + 0xAD8C);
            w_u32(actor_address + 0xAD80, 240);
            w_u32(actor_address + 0xAD98, 240);
            w_u32(actor_address + 0xADA4, 0);
            w_u32(actor_address + 0xAD9C, 0);
            w_u32(actor_address + 0xADA0, 0);
            w_u32(actor_address + 0xAD78, 0);
            w_u32(actor_address + 0xAD90, 0);
            brf_scale_graph_quads(actor_address, x, y, 200, scale, 2, 0x800C5FD8);
            x = r_u32(actor_address + 0xAD90);
            y = r_u32(actor_address + 0xAD94);
            scale = r_u32(actor_address + 0xAD98);
            brf_scale_graph_quads(actor_address, x, y, 200, scale, 2, 0x800C5FF0);
            brf_upload_graph_texture(actor_address, string_code(0x800E7700));
            texture = brf_find_graph_texture(actor_address, string_code(0x800E770C));
            write_graph_texture_uv(packets + 320, texture);
            texture = brf_find_graph_texture(actor_address, string_code(0x800E7700));
            write_graph_texture_uv(packets + 360, texture);
            w_u8(actor_address + 0xA59F, 10);
            w_u8(actor_address + 0xA5A0, 10);
        }
        if (r_u32(actor_address + 0xADA4))
            return brf_update_face_graph_input(actor_address);
        brf_begin_paired_face_graph_input(actor_address, 1);
        brf_update_cue_texture(actor_address, packets + 320, 8);
        return brf_update_graph_numbers(actor_address, packets + 320, packets + 360);
    case 2:
        if (r_u32(actor_address + 0xAD5C))
        {
            if (r_u32(actor_address + 0xADA4))
                return brf_update_face_graph_input(actor_address);
            brf_reset_graph_face_transition(actor_address);
            w_u32(actor_address + 0xAD88, 30);
            w_u32(actor_address + 0xAD84, 0);
            w_u32(actor_address + 0xAD8C, 280);
            brf_upload_graph_texture(actor_address, string_code(0x800E76E0));
            texture = brf_find_graph_texture(actor_address, string_code(0x800E75BC));
            write_graph_texture_uv(packets + 240, texture);
            texture = brf_find_graph_texture(actor_address, string_code(0x800E76F0));
            write_graph_texture_uv(packets + 280, texture);
            x = r_u32(actor_address + 0xAD84);
            y = r_u32(actor_address + 0xAD88);
            scale = r_u32(actor_address + 0xAD8C);
            brf_scale_graph_quads(actor_address, x, y, 200, scale, 2, 0x800C5FD8);
            x = r_u32(actor_address + 0xAD90);
            y = r_u32(actor_address + 0xAD94);
            scale = r_u32(actor_address + 0xAD98);
            brf_scale_graph_quads(actor_address, x, y, 200, scale, 2, 0x800C5FF0);
            w_u8(actor_address + 0xA59D, 10);
            w_u8(actor_address + 0xA59E, 10);
        }
        if (r_u32(actor_address + 0xADA4))
            return brf_update_face_graph_input(actor_address);
        brf_begin_paired_face_graph_input(actor_address, 0);
        brf_update_cue_texture(actor_address, packets + 280, 5);
        brf_update_blink(actor_address, packets + 240, 0);
        return brf_update_graph_numbers(actor_address, packets + 240, packets + 280);
    default:
        return 0;
    }
}

uint32 brf_fade_face_graph_entries(uint32 actor_address)
{
    uint32 color;
    uint32 index;
    uint32 packet;
    uint32 result;

    FUNCTION_MARKER(0x800D7A14, "brf");
    color = 128 - (r_u32(actor_address + 0xAD30) << 2);
    w_u8(actor_address + 0x330, color);
    w_u8(actor_address + 0x331, color);
    w_u8(actor_address + 0x332, color);
    w_u8(actor_address + 0x358, color);
    w_u8(actor_address + 0x359, color);
    w_u8(actor_address + 0x35A, color);
    packet = actor_address + 0x37C;
    for (index = 6; index < 22; ++index)
    {
        w_u8(actor_address + index + 0xA597, 2);
        w_u8(packet + 4, color);
        w_u8(packet + 5, color);
        w_u8(packet + 6, color);
        packet += 40;
    }
    packet = actor_address + 0x1EAC;
    for (index = 180; index < 291; ++index)
    {
        w_u8(actor_address + index + 0xA597, 2);
        w_u8(packet + 4, color);
        w_u8(packet + 5, color);
        w_u8(packet + 6, color);
        packet += 40;
    }
    result = r_u32(actor_address + 0xAD30) + 1;
    w_u32(actor_address + 0xAD30, result);
    return result;
}

void brf_reveal_face_graph_prefix(uint32 actor_address)
{
    sint32 count;
    sint32 index;

    FUNCTION_MARKER(0x800D7AE0, "brf");
    count = r_s32(actor_address + 0xAD3C);
    for (index = 0; index < count; ++index)
    {
        w_u8(actor_address + (uint32)index + 0xA59D, 2);
        if (r_u8(actor_address + (uint32)index + 0xA9BC))
            function_8003483c(0, 48, 182);
    }
}

uint32 brf_extend_face_graph_range(uint32 actor_address, uint32 start_frame, sint32 first, sint32 end)
{
    sint32 count;
    sint32 index;
    uint32 result;
    uint32 entry;

    FUNCTION_MARKER(0x800D7B8C, "brf");
    count = (sint32)(r_u32(actor_address + 0xAD3C) - start_frame);
    for (index = 0; index < 285; ++index)
        w_u8(actor_address + (uint32)index + 0xA59D, 0);
    for (index = 0; index < 16; ++index)
        w_u8(actor_address + (uint32)index + 0xA59D, 2);
    for (index = first; index < end; ++index)
        w_u8(actor_address + (uint32)index + 0xA597, 2);
    result = actor_address + (uint32)index;
    for (index = 0; index < count; ++index)
    {
        entry = (uint32)end + (uint32)index;
        w_u8(actor_address + entry + 0xA597, 2);
        if (r_u8(actor_address + entry + 0xA9B6))
            function_8003483c(0, 48, 182);
        result = (uint32)end + (uint32)index + 1;
    }
    return result;
}

uint32 brf_raise_face_graph_range(uint32 actor_address, sint32 first, sint32 end)
{
    sint32 index;

    FUNCTION_MARKER(0x800D7CC4, "brf");
    for (index = 0; index < 285; ++index)
        w_u8(actor_address + (uint32)index + 0xA59D, 0);
    for (index = 0; index < 16; ++index)
        w_u8(actor_address + (uint32)index + 0xA59D, 2);
    if (first >= end)
        return 0;
    for (index = first; index < end; ++index)
    {
        w_u8(actor_address + (uint32)index + 0xA597, 2);
        brf_raise_quad(actor_address, (uint32)index);
    }
    return actor_address + (uint32)index;
}

uint32 brf_advance_face_graph_reveal(uint32 actor_address)
{
    sint32 phase;
    uint32 index;
    uint32 result;

    FUNCTION_MARKER(0x800D7D94, "brf");
    phase = r_s32(actor_address + 0xAD3C);
    if (phase < 17)
        brf_reveal_face_graph_prefix(actor_address);
    else if (phase < 20)
    {
        for (index = 0; index < 16; ++index)
            w_u8(actor_address + index + 0xA59D, 2);
    }
    else if (phase < 43)
        brf_extend_face_graph_range(actor_address, 19, 22, 22);
    else if (phase == 45)
        brf_raise_face_graph_range(actor_address, 22, 45);
    else if (phase < 57)
        brf_extend_face_graph_range(actor_address, 45, 22, 45);
    else if (phase == 59)
        brf_raise_face_graph_range(actor_address, 22, 56);
    else if (phase < 67)
        brf_extend_face_graph_range(actor_address, 59, 22, 56);
    else if (phase == 69)
        brf_raise_face_graph_range(actor_address, 22, 63);
    else if (phase < 86)
        brf_extend_face_graph_range(actor_address, 69, 22, 63);
    else if (phase == 88)
        brf_raise_face_graph_range(actor_address, 22, 79);
    else if (phase < 103)
        brf_extend_face_graph_range(actor_address, 88, 22, 79);
    else if (phase == 105)
        brf_raise_face_graph_range(actor_address, 22, 93);
    else if (phase == 108)
        brf_raise_face_graph_range(actor_address, 45, 93);
    else if (phase < 133)
        brf_extend_face_graph_range(actor_address, 108, 45, 93);
    else if (phase == 135)
        brf_raise_face_graph_range(actor_address, 56, 117);
    else if (phase < 153)
        brf_extend_face_graph_range(actor_address, 135, 56, 117);
    else if (phase == 155)
        brf_raise_face_graph_range(actor_address, 63, 134);
    else if (phase == 158)
        brf_raise_face_graph_range(actor_address, 79, 134);
    else if (phase < 181)
        brf_extend_face_graph_range(actor_address, 158, 79, 134);
    else if (phase == 183)
        brf_raise_face_graph_range(actor_address, 93, 156);
    else if (phase < 208)
        brf_extend_face_graph_range(actor_address, 183, 93, 156);
    else if (phase == 210)
        brf_raise_face_graph_range(actor_address, 93, 180);
    else if (phase < 232)
        brf_extend_face_graph_range(actor_address, 210, 93, 180);
    else if (phase == 234)
        brf_raise_face_graph_range(actor_address, 117, 201);
    else if (phase < 251)
        brf_extend_face_graph_range(actor_address, 234, 117, 201);
    else if (phase == 253)
        brf_raise_face_graph_range(actor_address, 134, 217);
    else if (phase < 280)
        brf_extend_face_graph_range(actor_address, 253, 134, 217);
    else if (phase == 282)
        brf_raise_face_graph_range(actor_address, 134, 243);
    else if (phase < 305)
        brf_extend_face_graph_range(actor_address, 282, 134, 243);
    else if (phase == 307)
        brf_raise_face_graph_range(actor_address, 156, 265);
    else if (phase < 334)
        brf_extend_face_graph_range(actor_address, 307, 156, 265);
    else if (phase == 336)
        brf_raise_face_graph_range(actor_address, 180, 291);
    result = r_u32(actor_address + 0xAD3C) + 1;
    w_u32(actor_address + 0xAD3C, result);
    return result;
}

uint32 brf_update_face_reveal_graph(uint32 actor_address)
{
    uint32 state;
    uint32 packets;
    uint32 index;

    FUNCTION_MARKER(0x800D81B0, "brf");
    state = r_u32(actor_address + 0xAD20);
    packets = actor_address + 0x28C;
    switch (state)
    {
    case 0xFFFFFFFF:
    case 7:
        return brf_finish_graph(actor_address);
    case 0:
        return 0x800D8684;
    case 1:
        if (r_u32(actor_address + 0xAD5C))
        {
            function_80039fd4();
            brf_reset_choice_states(actor_address);
            brf_reset_graph_face_transition(actor_address);
            w_u8(actor_address + 0xA597, 10);
            w_u8(actor_address + 0xA598, 10);
        }
        break;
    case 2:
        if (r_u32(actor_address + 0xAD5C))
        {
            brf_clear_selected_choice_flags(actor_address);
            w_u8(actor_address + 0xA597, 10);
            w_u8(actor_address + 0xA598, 10);
            w_u8(actor_address + 0xA59B, 8);
            w_u32(actor_address + 0xAD30, 0);
            w_u8(actor_address + 0xA59C, 9);
            function_8003483c(0, 63, 188);
        }
        break;
    case 3:
        if (r_u32(actor_address + 0xAD5C))
        {
            brf_clear_selected_choice_flags(actor_address);
            w_u8(actor_address + 0xA597, 10);
            w_u8(actor_address + 0xA598, 10);
            w_u8(actor_address + 0xA59B, 8);
            w_u32(actor_address + 0xAD34, 0);
            w_u32(actor_address + 0xAD3C, 0);
            w_u8(actor_address + 0xA59C, 9);
        }
        break;
    case 4:
        if (r_u32(actor_address + 0xAD5C))
        {
            brf_clear_selected_choice_flags(actor_address);
            w_u8(actor_address + 0xA597, 10);
            w_u8(actor_address + 0xA598, 10);
            w_u8(actor_address + 0xA59B, 8);
            w_u32(actor_address + 0xAD30, 0);
            w_u32(actor_address + 0xAD38, 0);
            w_u8(actor_address + 0xA59C, 9);
            for (index = 6; index < 22; ++index)
                w_u8(actor_address + index + 0xA597, 7);
        }
        break;
    case 5:
        if (r_u32(actor_address + 0xAD5C))
        {
            brf_clear_selected_choice_flags(actor_address);
            w_u8(actor_address + 0xA597, 10);
            w_u8(actor_address + 0xA598, 10);
        }
        break;
    case 6:
        if (r_u32(actor_address + 0xAD5C))
        {
            brf_clear_selected_choice_flags(actor_address);
            w_u32(actor_address + 0xAD30, 0);
            w_u8(actor_address + 0xA597, 10);
            w_u8(actor_address + 0xA598, 10);
            w_u8(actor_address + 0xA599, 10);
            w_u8(actor_address + 0xA59A, 10);
        }
        break;
    default:
        return 0;
    }
    brf_update_cue_texture(actor_address, packets + 40, 5);
    brf_update_blink(actor_address, packets, 0);
    if (state == 2)
        brighten_graph_packet_pair(actor_address, packets + 160, packets + 200);
    else if (state == 3)
        brf_advance_face_graph_reveal(actor_address);
    else if (state == 4 || state == 5 || state == 6)
    {
        if (state == 4)
            brf_fade_face_graph_entries(actor_address);
        brf_animate_graph_scale(actor_address, 1, 320, (uint32)-30, (uint32)-30, 500, 4, 0x800C5F0C);
        if (state == 6)
        {
            brf_crossfade_quads(actor_address, 16, 0, 2);
            brf_crossfade_quads(actor_address, 16, 1, 3);
        }
    }
    return brf_update_graph_numbers(actor_address, packets, packets + 40);
}

uint32 brf_advance_eye_graph_scale(uint32 actor_address)
{
    sint32 phase;
    uint32 result;

    FUNCTION_MARKER(0x800D86A0, "brf");
    phase = r_s32(actor_address + 0xAD38);
    if (phase < 500)
        brf_scale_quad_rows(actor_address + 0x28C, 6, 0x800C5F3C, 0, 90, 750 - (uint32)phase, 250);
    else if (phase == 500)
    {
        w_u32(actor_address + 0xADB8, 0);
        w_u32(actor_address + 0xADBC, 1);
    }
    result = r_u32(actor_address + 0xAD38) + 1;
    w_u32(actor_address + 0xAD38, result);
    return result;
}

uint32 brf_update_eye_transition_graph(uint32 actor_address)
{
    uint32 state;
    uint32 packets;

    FUNCTION_MARKER(0x800D875C, "brf");
    state = r_u32(actor_address + 0xAD20);
    packets = actor_address + 0x28C;
    switch (state)
    {
    case 0xFFFFFFFF:
    case 5:
        return brf_finish_graph(actor_address);
    case 0:
        return 0x800D89C8;
    case 1:
        if (r_u32(actor_address + 0xAD5C))
        {
            function_80039fd4();
            brf_reset_choice_states(actor_address);
            brf_reset_graph_eye_transition(actor_address);
            w_u8(actor_address + 0xA59C, 10);
            w_u8(actor_address + 0xA59D, 10);
        }
        brf_update_cue_texture(actor_address, packets + 200, 8);
        return brf_update_graph_numbers(actor_address, packets + 200, packets + 240);
    case 2:
        if (r_u32(actor_address + 0xAD5C))
        {
            brf_clear_selected_choice_flags(actor_address);
            w_u32(actor_address + 0xAD30, 0);
            w_u8(actor_address + 0xA59C, 10);
            w_u8(actor_address + 0xA59D, 10);
            w_u8(actor_address + 0xA59E, 10);
        }
        brf_crossfade_quads(actor_address, 16, 5, 7);
        return brf_update_graph_numbers(actor_address, packets + 200, packets + 240);
    case 3:
        if (r_u32(actor_address + 0xAD5C))
        {
            brf_clear_selected_choice_flags(actor_address);
            w_u32(actor_address + 0xAD30, 0);
            w_u8(actor_address + 0xA59D, 10);
            w_u8(actor_address + 0xA59E, 10);
        }
        brf_update_cue_texture(actor_address, packets + 280, 9);
        return brf_update_graph_numbers(actor_address, packets + 240, packets + 280);
    case 4:
        if (r_u32(actor_address + 0xAD5C))
        {
            brf_reset_graph_transition(actor_address);
            w_u8(actor_address + 0xA597, 8);
            w_u8(actor_address + 0xA598, 8);
            w_u32(actor_address + 0xAD38, 0);
            w_u8(actor_address + 0xA599, 12);
            w_u8(actor_address + 0xA59A, 10);
            w_u8(actor_address + 0xA59B, 10);
            w_u8(actor_address + 0xA59F, 12);
        }
        brf_update_cue_texture(actor_address, packets + 120, 2);
        brf_advance_eye_graph_scale(actor_address);
        return brf_update_graph_numbers(actor_address, packets + 80, packets + 320);
    default:
        return 0;
    }
}

uint32 brf_update_smoke_graph(uint32 actor_address)
{
    uint32 state;
    uint32 packets;
    uint32 texture;

    FUNCTION_MARKER(0x800D36CC, "brf");
    state = r_u32(actor_address + 0xAD20);
    packets = actor_address + 0x28C;
    switch (state)
    {
    case 0xFFFFFFFF:
    case 22:
        return brf_finish_graph(actor_address);
    case 0:
        return 0x800D5210;
    case 1:
        if (r_u32(actor_address + 0xAD5C))
        {
            brf_reset_choice_states(actor_address);
            brf_reset_graph_transition(actor_address);
            function_80039fd4();
            w_u32(actor_address + 0xAD74, 1);
            w_u32(actor_address + 0xAD78, 120);
            w_u32(actor_address + 0xAD7C, 100);
            w_u32(actor_address + 0xAD34, 0);
            w_u32(actor_address + 0xAD38, 0);
            w_u32(actor_address + 0xADA4, 0);
            w_u32(actor_address + 0xAD9C, 0);
            w_u32(actor_address + 0xADA0, 0);
            w_u32(actor_address + 0xADA8, 0);
            w_u32(actor_address + 0xADAC, 0);
            w_u32(actor_address + 0xAD80, 350);
            brf_apply_graph_layer_offsets(actor_address);
            w_u8(actor_address + 0xA597, 12);
            w_u8(actor_address + 0xA598, 12);
            w_u8(actor_address + 0xA599, 10);
            w_u8(actor_address + 0xA59B, 9);
            w_u8(actor_address + 0xA59C, 9);
            w_u8(actor_address + 0xA5A1, 11);
            w_u8(actor_address + 0xA5A2, 8);
            w_u8(actor_address + 0xA5A3, 8);
        }
        brf_cycle_normal_fog(actor_address, 4, 5);
        break;
    case 2:
        if (r_u32(actor_address + 0xAD5C))
        {
            brf_clear_selected_choice_flags(actor_address);
            w_u8(actor_address + 0xA597, 12);
            w_u8(actor_address + 0xA598, 12);
            w_u8(actor_address + 0xA599, 10);
            w_u8(actor_address + 0xA59A, 10);
            w_u8(actor_address + 0xA59B, 9);
            w_u8(actor_address + 0xA59C, 9);
            w_u8(actor_address + 0xA5A1, 11);
            w_u32(actor_address + 0xAD30, 0);
            w_u8(actor_address + 0xA5A2, 8);
            w_u8(actor_address + 0xA5A3, 8);
        }
        brf_crossfade_quads(actor_address, 16, 2, 3);
        break;
    case 3:
    case 7:
    case 14:
    case 16:
        if (r_u32(actor_address + 0xAD5C))
        {
            brf_clear_selected_choice_flags(actor_address);
            w_u32(actor_address + 0xAD74, 1);
            w_u8(actor_address + 0xA597, 12);
            w_u8(actor_address + 0xA598, 12);
            if (state == 14)
                w_u8(actor_address + 0xA599, 10);
            else
                w_u8(actor_address + 0xA59A, 10);
            w_u8(actor_address + 0xA59B, 9);
            w_u8(actor_address + 0xA59C, 9);
            w_u8(actor_address + 0xA5A1, 11);
            w_u32(actor_address + 0xAD38, 0);
            w_u8(actor_address + 0xA5A2, 8);
            w_u8(actor_address + 0xA5A3, 8);
        }
        brf_cycle_normal_fog(actor_address, 4, 5);
        break;
    case 4:
    case 17:
        if (r_u32(actor_address + 0xAD5C))
        {
            brf_clear_selected_choice_flags(actor_address);
            w_u32(actor_address + 0xAD30, 0);
            texture = brf_find_graph_texture(actor_address, string_code(0x800E77CC));
            write_graph_texture_uv(packets + 80, texture);
            w_u8(actor_address + 0xA597, 12);
            w_u8(actor_address + 0xA598, 12);
            w_u8(actor_address + 0xA599, 10);
            w_u8(actor_address + 0xA59A, 10);
            w_u8(actor_address + 0xA59B, 9);
            w_u8(actor_address + 0xA59C, 9);
            w_u8(actor_address + 0xA59D, 9);
            w_u8(actor_address + 0xA5A1, 11);
            w_u8(actor_address + 0xA5A2, 8);
            w_u8(actor_address + 0xA5A3, 8);
        }
        brf_crossfade_quads(actor_address, 16, 3, 2);
        brf_fade_three_quads(actor_address, 4, 5, 6);
        break;
    case 5:
        if (r_u32(actor_address + 0xAD5C))
        {
            brf_clear_selected_choice_flags(actor_address);
            w_u32(actor_address + 0xAD74, 1);
            w_u8(actor_address + 0xA597, 12);
            w_u8(actor_address + 0xA598, 12);
            w_u8(actor_address + 0xA599, 10);
            w_u8(actor_address + 0xA59D, 9);
            w_u8(actor_address + 0xA59E, 9);
            w_u8(actor_address + 0xA5A1, 11);
            w_u32(actor_address + 0xAD38, 0);
            w_u8(actor_address + 0xA5A2, 8);
            w_u8(actor_address + 0xA5A3, 8);
        }
        brf_cycle_breath_fog(actor_address, 6, 7);
        break;
    case 6:
        if (r_u32(actor_address + 0xAD5C))
        {
            brf_clear_selected_choice_flags(actor_address);
            w_u32(actor_address + 0xAD30, 0);
            texture = brf_find_graph_texture(actor_address, string_code(0x800E77DC));
            write_graph_texture_uv(packets + 120, texture);
            w_u8(actor_address + 0xA597, 12);
            w_u8(actor_address + 0xA598, 12);
            w_u8(actor_address + 0xA599, 10);
            w_u8(actor_address + 0xA59A, 10);
            w_u8(actor_address + 0xA59B, 9);
            w_u8(actor_address + 0xA59D, 9);
            w_u8(actor_address + 0xA59E, 9);
            w_u8(actor_address + 0xA5A1, 11);
            w_u8(actor_address + 0xA5A2, 8);
            w_u8(actor_address + 0xA5A3, 8);
        }
        brf_crossfade_quads(actor_address, 16, 2, 3);
        brf_fade_three_quads(actor_address, 6, 7, 4);
        break;
    case 8:
        if (r_u32(actor_address + 0xAD5C))
        {
            brf_clear_selected_choice_flags(actor_address);
            w_u32(actor_address + 0xAD30, 0);
            texture = brf_find_graph_texture(actor_address, string_code(0x800E77E8));
            write_graph_texture_uv(packets + 80, texture);
            w_u8(actor_address + 0xA597, 12);
            w_u8(actor_address + 0xA598, 12);
            w_u8(actor_address + 0xA599, 10);
            w_u8(actor_address + 0xA59A, 10);
            w_u8(actor_address + 0xA59B, 9);
            w_u8(actor_address + 0xA59C, 9);
            w_u8(actor_address + 0xA5A1, 11);
            w_u8(actor_address + 0xA5A2, 8);
            w_u8(actor_address + 0xA5A3, 8);
        }
        brf_crossfade_quads(actor_address, 16, 3, 2);
        brf_fade_two_quads(actor_address, 4, 5);
        break;
    case 9:
    case 20:
        if (r_u32(actor_address + 0xAD5C))
        {
            brf_clear_selected_choice_flags(actor_address);
            w_u32(actor_address + 0xAD30, 0);
            texture = brf_find_graph_texture(actor_address, string_code(0x800E77F8));
            write_graph_texture_uv(packets + (state == 9 ? 120 : 80), texture);
            texture = brf_find_graph_texture(actor_address, string_code(0x800E754C));
            write_graph_texture_uv(packets + 520, texture);
            texture = brf_find_graph_texture(actor_address, string_code(0x800E756C));
            write_graph_texture_uv(packets + 560, texture);
            w_u8(actor_address + 0xA597, 12);
            w_u8(actor_address + 0xA598, 12);
            w_u8(actor_address + 0xA599, 10);
            w_u8(actor_address + 0xA59A, 10);
            w_u8(actor_address + 0xA5A1, 11);
            w_u8(actor_address + 0xA5A2, 8);
            w_u8(actor_address + 0xA5A3, 8);
            w_u8(actor_address + 0xA5A4, 9);
        }
        brf_crossfade_quads(actor_address, 16, state == 9 ? 2 : 3, state == 9 ? 3 : 2);
        brf_brighten_quad(actor_address, 13);
        break;
    case 10:
    case 21:
        if (r_u32(actor_address + 0xAD5C))
        {
            brf_clear_selected_choice_flags(actor_address);
            w_u32(actor_address + 0xAD74, 1);
            w_u8(actor_address + 0xA597, 12);
            w_u8(actor_address + 0xA598, 12);
            if (state == 10)
                w_u8(actor_address + 0xA59A, 10);
            else
                w_u8(actor_address + 0xA599, 10);
            w_u8(actor_address + 0xA5A1, 11);
            w_u8(actor_address + 0xA5A2, 8);
            w_u8(actor_address + 0xA5A3, 8);
            w_u32(actor_address + 0xAD38, 0);
            w_u8(actor_address + 0xA5A4, 9);
            w_u8(actor_address + 0xA5A5, 9);
        }
        brf_cycle_secondary_normal_fog(actor_address, 13, 14);
        brf_update_cue_texture(actor_address, packets + (state == 10 ? 120 : 80), 1);
        break;
    case 11:
        if (r_u32(actor_address + 0xAD5C))
        {
            brf_clear_selected_choice_flags(actor_address);
            w_u32(actor_address + 0xAD30, 0);
            texture = brf_find_graph_texture(actor_address, string_code(0x800E77E8));
            write_graph_texture_uv(packets + 80, texture);
            w_u8(actor_address + 0xA597, 12);
            w_u8(actor_address + 0xA598, 12);
            w_u8(actor_address + 0xA599, 10);
            w_u8(actor_address + 0xA59A, 10);
            w_u8(actor_address + 0xA5A1, 11);
            w_u8(actor_address + 0xA5A2, 8);
            w_u8(actor_address + 0xA5A3, 8);
            w_u8(actor_address + 0xA5A4, 9);
            w_u8(actor_address + 0xA5A5, 9);
        }
        brf_crossfade_quads(actor_address, 16, 3, 2);
        brf_fade_two_quads(actor_address, 13, 14);
        break;
    case 12:
    case 13:
        if (r_u32(actor_address + 0xAD5C))
        {
            brf_clear_selected_choice_flags(actor_address);
            w_u32(actor_address + 0xAD30, 0);
            texture = brf_find_graph_texture(actor_address, string_code(state == 12 ? 0x800E77CC : 0x800E77DC));
            write_graph_texture_uv(packets + (state == 12 ? 120 : 80), texture);
            texture = brf_find_graph_texture(actor_address, string_code(0x800E754C));
            write_graph_texture_uv(packets + 160, texture);
            texture = brf_find_graph_texture(actor_address, string_code(0x800E756C));
            write_graph_texture_uv(packets + 200, texture);
            w_u8(actor_address + 0xA597, 12);
            w_u8(actor_address + 0xA598, 12);
            w_u8(actor_address + 0xA599, 10);
            w_u8(actor_address + 0xA59A, 10);
            w_u8(actor_address + 0xA59B, 9);
            w_u8(actor_address + 0xA5A1, 11);
            w_u8(actor_address + 0xA5A2, 8);
            w_u8(actor_address + 0xA5A3, 8);
        }
        brf_crossfade_quads(actor_address, 16, state == 12 ? 2 : 3, state == 12 ? 3 : 2);
        if (state == 13)
            brf_brighten_quad(actor_address, 4);
        break;
    case 15:
    case 19:
        if (r_u32(actor_address + 0xAD5C))
        {
            brf_clear_selected_choice_flags(actor_address);
            w_u32(actor_address + 0xAD30, 0);
            texture = brf_find_graph_texture(actor_address, string_code(state == 15 ? 0x800E780C : 0x800E77E8));
            write_graph_texture_uv(packets + 120, texture);
            w_u8(actor_address + 0xA597, 12);
            w_u8(actor_address + 0xA598, 12);
            w_u8(actor_address + 0xA599, 10);
            w_u8(actor_address + 0xA59A, 10);
            w_u8(actor_address + 0xA59B, 9);
            w_u8(actor_address + 0xA59C, 9);
            w_u8(actor_address + 0xA5A1, 11);
            w_u8(actor_address + 0xA5A2, 8);
            w_u8(actor_address + 0xA5A3, 8);
        }
        brf_crossfade_quads(actor_address, 16, 2, 3);
        if (state == 19)
            brf_fade_two_quads(actor_address, 4, 5);
        break;
    case 18:
        if (r_u32(actor_address + 0xAD5C))
        {
            brf_clear_selected_choice_flags(actor_address);
            w_u32(actor_address + 0xAD38, 0);
            w_u32(actor_address + 0xAD74, 1);
            texture = brf_find_graph_texture(actor_address, string_code(0x800E759C));
            write_graph_texture_uv(packets + 240, texture);
            texture = brf_find_graph_texture(actor_address, string_code(0x800E758C));
            write_graph_texture_uv(packets + 280, texture);
            w_u8(actor_address + 0xA597, 12);
            w_u8(actor_address + 0xA598, 12);
            w_u8(actor_address + 0xA599, 10);
            w_u8(actor_address + 0xA59D, 9);
            w_u8(actor_address + 0xA59E, 9);
            w_u8(actor_address + 0xA5A1, 11);
            w_u8(actor_address + 0xA5A2, 8);
            w_u8(actor_address + 0xA5A3, 8);
        }
        brf_cycle_breath_fog(actor_address, 6, 7);
        break;
    default:
        return 0;
    }
    brf_update_graph_numbers(actor_address, packets, packets + 40);
    if (r_u32(actor_address + 0xADA4))
        return brf_update_graph_input(actor_address, 2);
    brf_begin_graph_input(actor_address, 2);
    return brf_animate_graph_layer_cycle(actor_address);
}

static void position_face_sequence_pair(uint32 packet_address, uint32 elapsed, sint32 left_slope, sint32 top_slope, sint32 right_slope, sint32 bottom_slope, sint32 base_x, sint32 base_y)
{
    uint32 left;
    uint32 top;
    uint32 right;
    uint32 bottom;

    left = (uint32)((sint32)(elapsed * (uint32)left_slope) / 33) + (uint32)base_x;
    top = (uint32)((sint32)(elapsed * (uint32)top_slope) / 33) + (uint32)base_y;
    right = (uint32)((sint32)(elapsed * (uint32)right_slope) / 33) + (uint32)base_x;
    w_u16(packet_address + 8, left);
    w_u16(packet_address + 0x0A, top);
    w_u16(packet_address + 0x10, right);
    w_u16(packet_address + 0x12, top);
    w_u16(packet_address + 0x18, left);
    w_u16(packet_address + 0x20, right);
    w_u16(packet_address + 0x30, left);
    w_u16(packet_address + 0x32, top);
    w_u16(packet_address + 0x38, right);
    w_u16(packet_address + 0x3A, top);
    w_u16(packet_address + 0x40, left);
    w_u16(packet_address + 0x48, right);
    bottom = (uint32)((sint32)(elapsed * (uint32)bottom_slope) / 33) + (uint32)base_y;
    w_u16(packet_address + 0x1A, bottom);
    w_u16(packet_address + 0x22, bottom);
    w_u16(packet_address + 0x42, bottom);
    w_u16(packet_address + 0x4A, bottom);
}

static void fade_face_sequence_pair(uint32 packet_address, uint32 glyphs_address, uint32 count, uint32 color)
{
    uint32 index;

    w_u8(packet_address + 4, color);
    w_u8(packet_address + 5, color);
    w_u8(packet_address + 6, color);
    w_u8(packet_address + 0x2C, color);
    w_u8(packet_address + 0x2D, color);
    w_u8(packet_address + 0x2E, color);
    for (index = 0; index < count; ++index)
    {
        w_u8(glyphs_address + 40 * index + 4, color);
        w_u8(glyphs_address + 40 * index + 5, color);
        w_u8(glyphs_address + 40 * index + 6, color);
    }
}

uint32 brf_animate_face_sequence(uint32 actor_address)
{
    uint32 packets;
    uint32 index;
    uint32 present;
    uint32 result;
    sint32 phase;

    FUNCTION_MARKER(0x800DC304, "brf");
    packets = actor_address + 0x28C;
    phase = r_s32(actor_address + 0xAD30);
    if (phase == 710)
    {
        w_u8(actor_address + 0xA59A, 9);
        w_u8(actor_address + 0xA59B, 10);
        function_8003483c(0, 63, 187);
    }
    else if (phase < 744)
        position_face_sequence_pair(packets + 120, (uint32)phase - 710, -72, -19, 22, 150, -40, -80);
    else if (phase < 756)
    {
        index = (uint32)phase - 744;
        present = r_u8(actor_address + index + 0xA9C3);
        w_u8(actor_address + index + 0xA5A4, 8);
        if (present)
            function_8003483c(0, 48, 182);
    }
    else if (phase >= 793 && phase < 826)
        fade_face_sequence_pair(packets + 120, packets + 520, 12, 128 - 4 * ((uint32)phase - 793));

    phase = r_s32(actor_address + 0xAD30);
    if (phase == 830)
    {
        w_u8(actor_address + 0xA59C, 9);
        w_u8(actor_address + 0xA59D, 10);
        for (index = 0; index < 12; ++index)
            w_u8(actor_address + index + 0xA5A4, 0);
        function_8003483c(0, 63, 187);
    }
    else if (phase < 864)
        position_face_sequence_pair(packets + 200, (uint32)phase - 830, -106, -49, -12, 120, 70, -50);
    else if (phase < 875)
    {
        index = (uint32)phase - 864;
        present = r_u8(actor_address + index + 0xA9CF);
        w_u8(actor_address + index + 0xA5B0, 8);
        if (present)
            function_8003483c(0, 48, 182);
    }
    else if (phase >= 913 && phase < 946)
        fade_face_sequence_pair(packets + 200, packets + 1000, 11, 128 - 4 * ((uint32)phase - 913));

    phase = r_s32(actor_address + 0xAD30);
    if (phase == 950)
    {
        w_u8(actor_address + 0xA59E, 9);
        w_u8(actor_address + 0xA59F, 10);
        for (index = 0; index < 11; ++index)
            w_u8(actor_address + index + 0xA5B0, 0);
        function_8003483c(0, 63, 187);
    }
    else if (phase < 984)
        position_face_sequence_pair(packets + 280, (uint32)phase - 950, -64, -49, 30, 120, 90, -50);
    else if (phase < 996)
    {
        index = (uint32)phase - 984;
        present = r_u8(actor_address + index + 0xA9DA);
        w_u8(actor_address + index + 0xA5BB, 8);
        if (present)
            function_8003483c(0, 48, 182);
    }
    else if (phase >= 1033 && phase < 1066)
        fade_face_sequence_pair(packets + 280, packets + 1440, 12, 128 - 4 * ((uint32)phase - 1033));

    phase = r_s32(actor_address + 0xAD30);
    if (phase == 1070)
    {
        w_u8(actor_address + 0xA5A0, 9);
        w_u8(actor_address + 0xA5A1, 10);
        for (index = 0; index < 12; ++index)
            w_u8(actor_address + index + 0xA5BB, 0);
        function_8003483c(0, 63, 187);
    }
    else if (phase < 1104)
        position_face_sequence_pair(packets + 360, (uint32)phase - 1070, -40, -9, 54, 160, 20, -90);
    else if (phase < 1116)
    {
        index = (uint32)phase - 1104;
        present = r_u8(actor_address + index + 0xA9E6);
        w_u8(actor_address + index + 0xA5C7, 8);
        if (present)
            function_8003483c(0, 48, 182);
    }
    else if (phase >= 1153 && phase < 1186)
        fade_face_sequence_pair(packets + 360, packets + 1920, 12, 128 - 4 * ((uint32)phase - 1153));

    phase = r_s32(actor_address + 0xAD30);
    if (phase == 1190)
    {
        w_u8(actor_address + 0xA5A2, 9);
        w_u8(actor_address + 0xA5A3, 10);
        for (index = 0; index < 12; ++index)
            w_u8(actor_address + index + 0xA5C7, 0);
        function_8003483c(0, 63, 187);
    }
    else if (phase < 1224)
        position_face_sequence_pair(packets + 440, (uint32)phase - 1190, -22, -49, 72, 120, -90, -50);
    else if (phase < 1238)
    {
        index = (uint32)phase - 1224;
        present = r_u8(actor_address + index + 0xA9F2);
        w_u8(actor_address + index + 0xA5D3, 8);
        if (present)
            function_8003483c(0, 48, 182);
    }
    else if (phase >= 1343)
    {
        if (phase < 1376)
            fade_face_sequence_pair(packets + 440, packets + 2400, 14, 128 - 4 * ((uint32)phase - 1343));
        else
        {
            for (index = 0; index < 14; ++index)
                w_u8(actor_address + index + 0xA5D3, 0);
        }
    }
    result = r_u32(actor_address + 0xAD30) + 1;
    w_u32(actor_address + 0xAD30, result);
    return result;
}

uint32 brf_cycle_face_graph_mode(uint32 actor_address)
{
    uint32 mode;

    FUNCTION_MARKER(0x800D0D98, "brf");
    mode = r_u32(actor_address + 0xADA4);
    switch (mode)
    {
    case 1:
    case 4:
        w_u32(actor_address + 0xADA4, 2);
        brf_reset_graph_face_transition(actor_address);
        break;
    case 2:
    case 5:
        w_u32(actor_address + 0xADA4, 3);
        brf_reset_graph_eye_transition(actor_address);
        break;
    case 3:
    case 6:
        w_u32(actor_address + 0xADA4, 1);
        brf_reset_graph_transition(actor_address);
        break;
    default:
        return 0;
    }
    return function_8003483c(0, 63, 176);
}

uint32 brf_apply_face_graph_layer_offsets(uint32 actor_address)
{
    uint32 mode;
    uint32 x;
    uint32 y;
    uint32 scale;
    uint32 result;

    FUNCTION_MARKER(0x800D0E50, "brf");
    mode = r_u32(actor_address + 0xADA4);
    switch (mode)
    {
    case 1:
    case 4:
        x = r_u32(actor_address + 0xAD78);
        y = r_u32(actor_address + 0xAD7C);
        scale = r_u32(actor_address + 0xAD80);
        brf_scale_quad_rows(actor_address + 0x28C, 2, 0x800C5CE4, x, y, scale, 200);
        brf_scale_quad_rows(actor_address + 0x28C, 2, 0x800C5CFC, (uint32)((sint32)(x * 12) / 10), y, scale, 200);
        brf_scale_quad_rows(actor_address + 0x28C, 2, 0x800C5D14, (uint32)((sint32)(x * 14) / 10), y, scale, 200);
        break;
    case 2:
    case 5:
        x = r_u32(actor_address + 0xAD84);
        y = r_u32(actor_address + 0xAD88);
        scale = r_u32(actor_address + 0xAD8C);
        brf_scale_quad_rows(actor_address + 0x28C, 2, 0x800C5D2C, x, y, scale, 200);
        break;
    case 3:
    case 6:
        x = r_u32(actor_address + 0xAD90);
        y = r_u32(actor_address + 0xAD94);
        scale = r_u32(actor_address + 0xAD98);
        brf_scale_quad_rows(actor_address + 0x28C, 2, 0x800C5D44, x, y, scale, 200);
        break;
    default:
        return 0;
    }
    result = r_u32(actor_address + 0xADB0) & 3;
    if (result)
        result = function_8003483c(0, 48, 36);
    return result;
}

uint32 brf_apply_face_graph_input(uint32 actor_address)
{
    uint32 mode;

    FUNCTION_MARKER(0x800D1D14, "brf");
    mode = r_u32(actor_address + 0xADA4);
    switch (mode)
    {
    case 1:
    case 4:
        return brf_apply_graph_input(actor_address, 0, 1);
    case 2:
    case 5:
        return brf_apply_graph_input(actor_address, 6, 2);
    case 3:
    case 6:
        return brf_apply_graph_input(actor_address, 8, 3);
    default:
        return 0;
    }
}

uint32 brf_update_face_graph_input(uint32 actor_address)
{
    uint32 pressed;
    uint32 mode;
    uint32 packets;
    uint32 texture;

    FUNCTION_MARKER(0x800D1D8C, "brf");
    pressed = r_u16(r_u32(actor_address + 0xAD00) + 2);
    packets = actor_address + 0x28C;
    if (pressed & 0x2000)
    {
        w_u32(actor_address + 0xAD9C, 0);
        w_u32(actor_address + 0xADA0, 1);
    }
    else if (pressed & 0x8000)
    {
        w_u32(actor_address + 0xAD9C, 1);
        w_u32(actor_address + 0xADA0, 1);
    }
    else if (pressed & 0x1000)
    {
        w_u32(actor_address + 0xAD9C, 2);
        w_u32(actor_address + 0xADA0, 1);
    }
    else if (pressed & 0x4000)
    {
        w_u32(actor_address + 0xAD9C, 3);
        w_u32(actor_address + 0xADA0, 1);
    }
    if (pressed & 0x10)
    {
        w_u32(actor_address + 0xADA8, 4);
        w_u32(actor_address + 0xADAC, 1);
    }
    else if (pressed & 0x80)
    {
        w_u32(actor_address + 0xADA8, 5);
        w_u32(actor_address + 0xADAC, 1);
    }
    if (pressed & 0x20)
        brf_cycle_face_graph_mode(actor_address);
    if (r_u32(actor_address + 0xADA0) || r_u32(actor_address + 0xADAC))
        brf_apply_face_graph_input(actor_address);
    brf_apply_face_graph_layer_offsets(actor_address);
    mode = r_u32(actor_address + 0xADA4);
    switch (mode)
    {
    case 1:
        w_u8(actor_address + 0xA597, 12);
        w_u8(actor_address + 0xA598, 12);
        w_u8(actor_address + 0xA599, 8);
        w_u8(actor_address + 0xA59A, 8);
        w_u8(actor_address + 0xA59B, 10);
        w_u8(actor_address + 0xA59C, 10);
        w_u8(actor_address + 0xA59D, 0);
        w_u8(actor_address + 0xA59E, 0);
        w_u8(actor_address + 0xA59F, 0);
        w_u8(actor_address + 0xA5A0, 0);
        w_u32(actor_address + 0xADA4, 4);
        texture = brf_find_graph_texture(actor_address, string_code(0x800E76D0));
        write_graph_texture_uv(packets + 160, texture);
        brf_update_graph_numbers(actor_address, packets, packets + 40);
        return brf_update_cue_texture(actor_address, packets + 160, 4);
    case 2:
        w_u8(actor_address + 0xA59D, 10);
        w_u8(actor_address + 0xA59E, 10);
        w_u8(actor_address + 0xA597, 0);
        w_u8(actor_address + 0xA598, 0);
        w_u8(actor_address + 0xA599, 0);
        w_u8(actor_address + 0xA59A, 0);
        w_u8(actor_address + 0xA59B, 0);
        w_u8(actor_address + 0xA59C, 0);
        w_u8(actor_address + 0xA59F, 0);
        w_u8(actor_address + 0xA5A0, 0);
        w_u32(actor_address + 0xADA4, 5);
        brf_upload_graph_texture(actor_address, string_code(0x800E76E0));
        texture = brf_find_graph_texture(actor_address, string_code(0x800E75BC));
        write_graph_texture_uv(packets + 240, texture);
        texture = brf_find_graph_texture(actor_address, string_code(0x800E76F0));
        write_graph_texture_uv(packets + 280, texture);
        brf_update_graph_numbers(actor_address, packets + 240, packets + 280);
        brf_update_cue_texture(actor_address, packets + 280, 5);
        return brf_update_blink(actor_address, packets + 240, 0);
    case 3:
        w_u8(actor_address + 0xA59F, 10);
        w_u8(actor_address + 0xA5A0, 10);
        w_u8(actor_address + 0xA597, 0);
        w_u8(actor_address + 0xA598, 0);
        w_u8(actor_address + 0xA599, 0);
        w_u8(actor_address + 0xA59A, 0);
        w_u8(actor_address + 0xA59B, 0);
        w_u8(actor_address + 0xA59C, 0);
        w_u8(actor_address + 0xA59D, 0);
        w_u8(actor_address + 0xA59E, 0);
        w_u32(actor_address + 0xADA4, 6);
        brf_upload_graph_texture(actor_address, string_code(0x800E7700));
        texture = brf_find_graph_texture(actor_address, string_code(0x800E770C));
        write_graph_texture_uv(packets + 320, texture);
        texture = brf_find_graph_texture(actor_address, string_code(0x800E7700));
        write_graph_texture_uv(packets + 360, texture);
        brf_update_graph_numbers(actor_address, packets + 320, packets + 360);
        return brf_update_cue_texture(actor_address, packets + 320, 8);
    case 4:
        brf_update_graph_numbers(actor_address, packets, packets + 40);
        return brf_update_cue_texture(actor_address, packets + 160, 4);
    case 5:
        brf_update_graph_numbers(actor_address, packets + 240, packets + 280);
        brf_update_cue_texture(actor_address, packets + 280, 5);
        return brf_update_blink(actor_address, packets + 240, 0);
    case 6:
        brf_update_graph_numbers(actor_address, packets + 320, packets + 360);
        return brf_update_cue_texture(actor_address, packets + 320, 8);
    default:
        return 0;
    }
}

uint32 brf_cycle_breath_fog(uint32 actor_address, uint32 first_index, uint32 second_index)
{
    sint32 phase;
    uint32 first_packet;
    uint32 second_packet;
    uint32 first_color;
    uint32 second_color;
    uint32 mode;
    uint32 texture;
    uint32 name;
    uint32 result;

    FUNCTION_MARKER(0x800CE03C, "brf");
    phase = r_s32(actor_address + 0xAD38);
    first_packet = actor_address + 0x28C + first_index * 40;
    second_packet = actor_address + 0x28C + second_index * 40;
    if (phase < 64)
    {
        if (phase < 32)
        {
            second_color = (uint32)phase * 4;
            first_color = 128 - second_color;
        }
        else if (phase == 32)
        {
            mode = r_u32(actor_address + 0xAD74);
            if (mode == 1 || mode == 2 || mode == 3)
            {
                name = mode == 1 ? 0x800E757C : mode == 2 ? 0x800E758C : 0x800E759C;
                texture = brf_find_graph_texture(actor_address, string_code(name));
                write_graph_texture_uv(first_packet, texture);
            }
            first_color = 0;
            second_color = 128;
        }
        else
        {
            first_color = ((uint32)phase - 32) * 4;
            second_color = 128 - first_color;
        }
        w_u8(first_packet + 4, first_color);
        w_u8(first_packet + 5, first_color);
        w_u8(first_packet + 6, first_color);
        w_u8(second_packet + 4, second_color);
        w_u8(second_packet + 5, second_color);
        w_u8(second_packet + 6, second_color);
        result = r_u32(actor_address + 0xAD38) + 1;
        w_u32(actor_address + 0xAD38, result);
        return result;
    }
    if (phase != 64)
        return 64;
    mode = r_u32(actor_address + 0xAD74);
    if (mode == 1 || mode == 2 || mode == 3)
    {
        name = mode == 1 ? 0x800E759C : mode == 2 ? 0x800E757C : 0x800E758C;
        texture = brf_find_graph_texture(actor_address, string_code(name));
        write_graph_texture_uv(second_packet, texture);
        w_u32(actor_address + 0xAD74, mode == 1 ? 2 : 3);
    }
    w_u32(actor_address + 0xAD38, 0);
    w_u8(first_packet + 4, 128);
    w_u8(first_packet + 5, 128);
    w_u8(first_packet + 6, 128);
    w_u8(second_packet + 4, 0);
    w_u8(second_packet + 5, 0);
    w_u8(second_packet + 6, 0);
    return second_packet;
}



uint32 brf_slide_eye_portrait(uint32 actor_address)
{
    uint32 phase;
    uint32 left;
    uint32 next;

    FUNCTION_MARKER(0x800D6CA4, "brf");
    phase = r_u32(actor_address + 0xAD34);
    w_u16(actor_address + 0x30E, (uint32)-150);
    w_u16(actor_address + 0x316, (uint32)-150);
    w_u16(actor_address + 0x31E, 105);
    w_u16(actor_address + 0x326, 105);
    left = 127 - phase * 3;
    next = r_u32(actor_address + 0xAD34);
    w_u16(actor_address + 0x30C, left);
    w_u16(actor_address + 0x314, left + 254);
    w_u16(actor_address + 0x31C, left);
    w_u16(actor_address + 0x324, left + 254);
    ++next;
    w_u32(actor_address + 0xAD34, next);
    return next;
}

uint32 brf_sway_eye_portrait(uint32 actor_address)
{
    sint32 phase;
    uint32 step;
    uint32 x0;
    uint32 x1;
    uint32 x2;
    uint32 x3;
    uint32 texture;
    uint32 next;

    FUNCTION_MARKER(0x800D6D10, "brf");
    phase = r_s32(actor_address + 0xAD38);
    if (phase < 9 || phase >= 12)
    {
        if (phase < 3)
            step = (uint32)-3;
        else if (phase < 6)
            step = (uint32)-2;
        else if (phase < 9)
            step = (uint32)-1;
        else
            step = 3;
        x0 = r_u16(actor_address + 0x30C);
        x1 = r_u16(actor_address + 0x314);
        w_u16(actor_address + 0x30C, x0 + step);
        x2 = r_u16(actor_address + 0x31C);
        w_u16(actor_address + 0x314, x1 + step);
        x3 = r_u16(actor_address + 0x324);
        w_u16(actor_address + 0x31C, x2 + step);
        w_u16(actor_address + 0x324, x3 + step);
    }
    phase = r_s32(actor_address + 0xAD38);
    if (phase == 18 || phase == 24)
    {
        texture = brf_find_graph_texture(actor_address, string_code(phase == 18 ? 0x800E78BC : 0x800E7644));
        write_graph_texture_uv(actor_address + 0x2B4, texture);
    }
    next = r_u32(actor_address + 0xAD38) + 1;
    w_u32(actor_address + 0xAD38, next);
    return next;
}

uint32 brf_play_eye_graph_sounds(uint32 actor_address)
{
    sint32 phase;

    FUNCTION_MARKER(0x800D6EF0, "brf");
    phase = r_s32(actor_address + 0xAD28);
    switch (phase)
    {
    case 64: return function_8003483c(31, 48, 180);
    case 96: return function_8003483c(31, 63, 181);
    case 128: return function_8003483c(25, 63, 180);
    case 160: return function_8003483c(16, 63, 181);
    case 180: return function_8003483c(10, 63, 180);
    case 280: return function_8003483c(10, 63, 181);
    case 320: return function_8003483c(250, 63, 180);
    case 600: return function_8003483c(250, 63, 191);
    case 632: return function_8003483c(10, 63, 180);
    case 664: return function_8003483c(20, 63, 181);
    case 696: return function_8003483c(30, 63, 180);
    case 728: return function_8003483c(31, 48, 181);
    default:
        if (phase < 129)
            return 96;
        if (phase < 281)
            return 180;
        if (phase < 633)
            return 600;
        return phase < 697 ? 664 : 728;
    }
}

uint32 brf_update_eye_motion_graph(uint32 actor_address)
{
    uint32 state;
    uint32 packets;
    uint32 name;
    uint32 texture;
    uint32 packet;
    uint32 u0;
    uint32 u1;
    uint32 v0;
    uint32 v1;
    uint32 palette;

    FUNCTION_MARKER(0x800D7070, "brf");
    state = r_u32(actor_address + 0xAD20);
    packets = actor_address + 0x28C;
    if (state == 0xFFFFFFFF || state == 12)
        return brf_finish_graph(actor_address);
    if (state == 0)
        return 0x800D79A8;
    if (state > 12)
        return 0;
    if (r_u32(actor_address + 0xAD5C) != 0)
    {
        if (state == 1)
        {
            function_80039fd4();
            brf_reset_choice_states(actor_address);
            brf_reset_graph_face_transition(actor_address);
        }
        else
            brf_clear_selected_choice_flags(actor_address);
        name = 0;
        switch (state)
        {
        case 1: name = 0x800E78CC; break;
        case 2: name = 0x800E78DC; break;
        case 3:
        case 11: name = 0x800E7644; break;
        case 4: name = 0x800E78BC; break;
        case 6: name = 0x800E78F8; break;
        case 10: name = 0x800E7748; break;
        }
        if (name != 0)
        {
            texture = brf_find_graph_texture(actor_address, string_code(name));
            packet = packets + 40;
            if (state == 4)
            {
                u0 = r_u8(texture + 8);
                u1 = r_u8(texture + 0x0A);
                v0 = r_u8(texture + 9);
                v1 = r_u8(texture + 0x0B);
                u1 += u0 + 1;
                w_u8(packet + 0x0D, v0);
                w_u8(packet + 0x15, v0);
                v1 += v0 + 1;
                w_u8(packet + 0x0C, u0);
                w_u8(packet + 0x14, u1);
                w_u8(packet + 0x1C, u0);
                w_u8(packet + 0x1D, v1);
                w_u8(packet + 0x24, u1);
                w_u8(packet + 0x25, v1);
                palette = r_u16(texture + 4);
                w_u16(packet + 0x16, palette);
                palette = r_u16(texture + 6);
                w_u8(packets + 124, 128);
                w_u8(packets + 125, 192);
                w_u8(packets + 126, 192);
                w_u16(packet + 0x0E, palette);
            }
            else
                write_graph_texture_uv(packet, texture);
        }
        w_u8(actor_address + 0xA597, 12);
        w_u8(actor_address + 0xA598, 10);
        w_u8(actor_address + 0xA599, 10);
        if (state == 4)
            w_u32(actor_address + 0xAD34, 0);
        if (state == 7 || state == 8)
            w_u32(actor_address + 0xAD38, 0);
        if (state >= 4)
            w_u8(actor_address + 0xA59A, 8);
    }
    brf_update_cue_texture(actor_address, packets + 80, 7);
    switch (state)
    {
    case 3:
    case 9:
    case 11:
        brf_update_blink(actor_address, packets + 40, 2);
        break;
    case 4:
    case 6:
        brf_slide_eye_portrait(actor_address);
        break;
    case 5:
    case 7:
        brf_shift_cue_quad(actor_address, string_code(0x800E78EC), 3);
        break;
    case 8:
        brf_sway_eye_portrait(actor_address);
        break;
    }
    if (state >= 10)
        return brf_update_single_graph_numbers(actor_address, packets);
    brf_update_single_graph_numbers(actor_address, packets);
    return brf_play_eye_graph_sounds(actor_address);
}

uint32 brf_update_smoke_input_graph(uint32 actor_address)
{
    uint32 state;
    uint32 packets;
    uint32 texture;

    FUNCTION_MARKER(0x800D61D8, "brf");
    state = r_u32(actor_address + 0xAD20);
    packets = actor_address + 0x28C;
    if (state == 0xFFFFFFFF || state == 15)
        return brf_finish_graph(actor_address);
    if (state == 0 || (state >= 10 && state <= 14))
        return 0x800D6C8C;
    if (state > 15)
        return 0;
    if (r_u32(actor_address + 0xAD5C) != 0)
    {
        switch (state)
        {
        case 1:
            function_80039fd4();
            brf_reset_choice_states(actor_address);
            brf_reset_graph_transition(actor_address);
            w_u32(actor_address + 0xAD78, (uint32)-80);
            w_u32(actor_address + 0xAD7C, 100);
            w_u32(actor_address + 0xAD38, 0);
            w_u32(actor_address + 0xAD34, 0);
            w_u32(actor_address + 0xADA4, 0);
            w_u32(actor_address + 0xAD9C, 0);
            w_u32(actor_address + 0xADA0, 0);
            w_u32(actor_address + 0xAD80, 200);
            brf_apply_alternate_graph_layer_offsets(actor_address);
            w_u8(actor_address + 0xA597, 12);
            w_u8(actor_address + 0xA598, 12);
            w_u8(actor_address + 0xA599, 10);
            w_u8(actor_address + 0xA59D, 9);
            w_u8(actor_address + 0xA59E, 9);
            w_u8(actor_address + 0xA5A1, 8);
            w_u8(actor_address + 0xA5A2, 8);
            w_u8(actor_address + 0xA5A3, 11);
            break;
        case 2:
            brf_clear_selected_choice_flags(actor_address);
            w_u8(actor_address + 0xA597, 12);
            w_u8(actor_address + 0xA598, 12);
            w_u8(actor_address + 0xA599, 10);
            w_u8(actor_address + 0xA59A, 10);
            w_u8(actor_address + 0xA59D, 9);
            w_u8(actor_address + 0xA59E, 9);
            w_u8(actor_address + 0xA5A1, 8);
            w_u8(actor_address + 0xA5A2, 8);
            w_u32(actor_address + 0xAD30, 0);
            w_u8(actor_address + 0xA5A3, 11);
            break;
        case 3:
        case 4:
        case 6:
        case 8:
            brf_clear_selected_choice_flags(actor_address);
            w_u32(actor_address + 0xAD30, 0);
            texture = brf_find_graph_texture(actor_address, string_code(state == 4 ? 0x800E77DC : (state == 6 ? 0x800E780C : 0x800E77CC)));
            write_graph_texture_uv(packets + (state == 3 || state == 6 ? 80 : 120), texture);
            w_u8(actor_address + 0xA597, 12);
            w_u8(actor_address + 0xA598, 12);
            w_u8(actor_address + 0xA599, 10);
            w_u8(actor_address + 0xA59A, 10);
            if (state != 3)
                w_u8(actor_address + 0xA59B, 9);
            if (state == 6 || state == 8)
                w_u8(actor_address + 0xA59C, 9);
            if (state == 8)
                w_u8(actor_address + 0xA59F, 9);
            w_u8(actor_address + 0xA5A1, 8);
            w_u8(actor_address + 0xA5A2, 8);
            w_u8(actor_address + 0xA5A3, 11);
            if (state == 6 || state == 8)
            {
                w_u8(actor_address + 0xA5A4, 8);
                w_u8(actor_address + 0xA5A5, 8);
            }
            break;
        case 5:
        case 7:
        case 9:
            brf_clear_selected_choice_flags(actor_address);
            w_u8(actor_address + 0xA597, 12);
            w_u8(actor_address + 0xA598, 12);
            if (state == 7)
                w_u8(actor_address + 0xA599, 10);
            else
                w_u8(actor_address + 0xA59A, 10);
            if (state == 9)
            {
                w_u8(actor_address + 0xA59F, 9);
                w_u8(actor_address + 0xA5A0, 9);
                w_u32(actor_address + 0xAD38, 0);
            }
            else
            {
                w_u8(actor_address + 0xA59B, 9);
                w_u8(actor_address + 0xA59C, 9);
                if (state == 5)
                {
                    w_u32(actor_address + 0xAD3C, 0);
                    w_u32(actor_address + 0xAD38, 0);
                }
            }
            w_u8(actor_address + 0xA5A1, 8);
            w_u8(actor_address + 0xA5A2, 8);
            w_u8(actor_address + 0xA5A3, 11);
            w_u8(actor_address + 0xA5A4, 8);
            w_u8(actor_address + 0xA5A5, 8);
            break;
        }
    }
    switch (state)
    {
    case 1:
        brf_update_cue_texture(actor_address, packets + 80, 1);
        brf_cycle_secondary_normal_fog(actor_address, 6, 7);
        break;
    case 2:
        brf_crossfade_quads(actor_address, 16, 2, 3);
        brf_fade_two_quads(actor_address, 6, 7);
        break;
    case 3:
        brf_crossfade_quads(actor_address, 16, 3, 2);
        break;
    case 4:
        brf_crossfade_quads(actor_address, 16, 2, 3);
        brf_brighten_quad(actor_address, 4);
        break;
    case 6:
        brf_crossfade_quads(actor_address, 16, 3, 2);
        brf_cycle_normal_fog(actor_address, 4, 5);
        brf_animate_smoke_graph_labels(actor_address);
        break;
    case 5:
    case 7:
        brf_cycle_normal_fog(actor_address, 4, 5);
        brf_animate_smoke_graph_labels(actor_address);
        break;
    case 8:
        brf_crossfade_quads(actor_address, 16, 2, 3);
        brf_fade_three_quads(actor_address, 4, 5, 8);
        brf_animate_smoke_graph_labels(actor_address);
        break;
    case 9:
        brf_cycle_breath_fog(actor_address, 8, 9);
        brf_animate_smoke_graph_labels(actor_address);
        break;
    }
    brf_update_graph_numbers(actor_address, packets, packets + 40);
    if (r_u32(actor_address + 0xADA4) != 0)
        return brf_update_graph_input(actor_address, 3);
    brf_begin_graph_input(actor_address, 3);
    return brf_advance_smoke_graph_input(actor_address);
}

uint32 brf_advance_smoke_graph_input(uint32 actor_address)
{
    sint32 phase;
    uint32 next;

    FUNCTION_MARKER(0x800D5228, "brf");
    phase = r_s32(actor_address + 0xAD34);
    if (phase < 190)
        brf_increase_graph_scale(actor_address, 1, 1);
    else if (phase == 190)
    {
        w_u32(actor_address + 0xADB8, 0);
        w_u32(actor_address + 0xADBC, 1);
    }
    brf_apply_alternate_graph_layer_offsets(actor_address);
    next = r_u32(actor_address + 0xAD34) + 1;
    w_u32(actor_address + 0xAD34, next);
    return next;
}

uint32 brf_brighten_smoke_label_pair(uint32 actor_address, uint32 first_index, uint32 second_index)
{
    uint32 color;
    uint32 packet;

    FUNCTION_MARKER(0x800D52C4, "brf");
    color = r_u32(actor_address + 0xAD3C) << 2;
    packet = actor_address + 0x28C + first_index * 40;
    w_u8(packet + 4, color);
    w_u8(packet + 5, color);
    w_u8(packet + 6, color);
    packet = actor_address + 0x28C + second_index * 40;
    w_u8(packet + 4, color);
    w_u8(packet + 5, color);
    w_u8(packet + 6, color);
    return packet;
}

uint32 brf_reveal_smoke_label_prefix(uint32 actor_address)
{
    uint32 phase;
    uint32 count;
    uint32 index;

    FUNCTION_MARKER(0x800D5314, "brf");
    phase = r_u32(actor_address + 0xAD3C);
    count = phase - 32;
    if ((sint32)count <= 0)
        return phase;
    for (index = 0; (sint32)index < (sint32)count; ++index)
    {
        w_u8(actor_address + index + 0xA5A6, 2);
        if (r_u8(actor_address + index + 0xA9C5) != 0)
            function_8003483c(0, 48, 182);
    }
    return actor_address + index;
}

uint32 brf_reveal_smoke_label_range(uint32 actor_address, uint32 start_frame, sint32 first, sint32 end)
{
    uint32 count;
    uint32 index;
    uint32 result;

    FUNCTION_MARKER(0x800D53C4, "brf");
    count = r_u32(actor_address + 0xAD3C) - start_frame;
    for (index = 0; index < 820; ++index)
        w_u8(actor_address + index + 0xA5A6, 0);
    for (index = 0; index < 17; ++index)
        w_u8(actor_address + index + 0xA5A6, 2);
    index = (uint32)first;
    while ((sint32)index < end)
    {
        w_u8(actor_address + index + 0xA597, 2);
        ++index;
    }
    result = actor_address + index;
    if ((sint32)count > 0)
    {
        for (index = 0; (sint32)index < (sint32)count; ++index)
        {
            result = actor_address + index + (uint32)end;
            w_u8(result + 0xA597, 2);
            if (r_u8(result + 0xA9B6) != 0)
                function_8003483c(0, 48, 182);
        }
        result = index + (uint32)end;
    }
    return result;
}

uint32 brf_position_smoke_label_range(uint32 actor_address, sint32 first, sint32 end)
{
    uint32 index;

    FUNCTION_MARKER(0x800D54FC, "brf");
    for (index = 0; index < 821; ++index)
        w_u8(actor_address + index + 0xA5A6, 0);
    for (index = 0; index < 17; ++index)
        w_u8(actor_address + index + 0xA5A6, 2);
    if (first >= end)
        return 0;
    index = (uint32)first;
    do
    {
        w_u8(actor_address + index + 0xA597, 2);
        brf_raise_quad(actor_address, index);
        ++index;
    }
    while ((sint32)index < end);
    return actor_address + index;
}

uint32 brf_fade_smoke_labels(uint32 actor_address)
{
    sint32 phase;
    uint32 color;
    uint32 index;
    uint32 packet;

    FUNCTION_MARKER(0x800D55CC, "brf");
    phase = r_s32(actor_address + 0xAD3C);
    if (phase < 1001)
        return 1;
    if (phase >= 1033)
    {
        for (index = 0; index < 821; ++index)
            w_u8(actor_address + index + 0xA5A6, 0);
        return actor_address + index;
    }
    color = 128 - (((uint32)phase - 1000) << 2);
    for (index = 0; index < 821; ++index)
        w_u8(actor_address + index + 0xA5A6, 0);
    packet = actor_address + 0x494;
    for (index = 13; index < 32; ++index)
    {
        w_u8(actor_address + index + 0xA597, 2);
        w_u8(packet + 4, color);
        w_u8(packet + 5, color);
        w_u8(packet + 6, color);
        packet += 40;
    }
    packet = actor_address + 0x767C;
    for (index = 742; index < 836; ++index)
    {
        w_u8(actor_address + index + 0xA597, 2);
        w_u8(packet + 4, color);
        w_u8(packet + 5, color);
        w_u8(packet + 6, color);
        packet += 40;
    }
    return 0;
}

uint32 brf_animate_smoke_graph_labels(uint32 actor_address)
{
    static const sint32 ranges[][5] =
    {
        {79, 91, 32, 56, 56},
        {93, 101, 32, 67, 67},
        {103, 126, 32, 74, 74},
        {128, 143, 32, 96, 96},
        {148, 156, 56, 110, 110},
        {158, 181, 67, 117, 117},
        {183, 208, 74, 139, 139},
        {210, 237, 96, 163, 163},
        {239, 264, 110, 189, 189},
        {266, 290, 110, 213, 213},
        {292, 319, 117, 236, 236},
        {321, 348, 139, 262, 262},
        {350, 378, 163, 288, 288},
        {380, 398, 189, 315, 315},
        {400, 423, 213, 332, 332},
        {425, 443, 236, 354, 354},
        {445, 471, 262, 371, 371},
        {473, 501, 288, 396, 396},
        {503, 530, 315, 423, 423},
        {532, 552, 332, 449, 449},
        {554, 582, 354, 468, 468},
        {584, 599, 371, 495, 495},
        {601, 625, 396, 509, 509},
        {627, 655, 423, 532, 532},
        {657, 672, 449, 559, 560},
        {674, 700, 468, 573, 573},
        {702, 730, 495, 598, 598},
        {732, 751, 509, 625, 625},
        {753, 771, 532, 643, 643},
        {773, 790, 559, 660, 660},
        {792, 819, 573, 676, 676},
        {821, 842, 598, 702, 702},
        {844, 864, 625, 722, 722},
        {866, 890, 643, 741, 741},
        {892, 913, 660, 764, 764},
        {915, 940, 676, 784, 784},
        {942, 970, 702, 808, 808}
    };
    sint32 phase;
    uint32 index;
    uint32 next;
    uint32 selected;

    FUNCTION_MARKER(0x800D56C8, "brf");
    phase = r_s32(actor_address + 0xAD3C);
    if (phase < 33)
    {
        if (phase == 1)
            function_8003483c(0, 63, 188);
        brf_brighten_smoke_label_pair(actor_address, 13, 14);
    }
    else if (phase < 50)
        brf_reveal_smoke_label_prefix(actor_address);
    else if (phase < 53)
    {
        for (index = 0; index < 17; ++index)
            w_u8(actor_address + index + 0xA5A6, 2);
    }
    else if (phase < 77)
        brf_reveal_smoke_label_range(actor_address, 54, 32, 32);
    else if (phase == 145)
        brf_position_smoke_label_range(actor_address, 32, 110);
    else
    {
        selected = 0;
        for (index = 0; index < sizeof(ranges) / sizeof(ranges[0]); ++index)
        {
            if (phase == ranges[index][0])
            {
                brf_position_smoke_label_range(actor_address, ranges[index][2], ranges[index][4]);
                selected = 1;
                break;
            }
            if (phase < ranges[index][1])
            {
                brf_reveal_smoke_label_range(actor_address, (uint32)ranges[index][0], ranges[index][2], ranges[index][3]);
                selected = 1;
                break;
            }
        }
        if (!selected)
        {
            if (phase == 972)
                brf_position_smoke_label_range(actor_address, 722, 835);
            else
                brf_fade_smoke_labels(actor_address);
        }
    }
    next = r_u32(actor_address + 0xAD3C) + 1;
    w_u32(actor_address + 0xAD3C, next);
    return next;
}

uint32 brf_fade_graph_callout_labels(uint32 actor_address)
{
    uint32 color;
    uint32 packet;
    uint32 index;
    uint32 next;

    FUNCTION_MARKER(0x800D8A38, "brf");
    color = 128 - (r_u32(actor_address + 0xAD30) << 2);
    w_u8(actor_address + 0x2E0, color);
    w_u8(actor_address + 0x2E1, color);
    w_u8(actor_address + 0x2E2, color);
    w_u8(actor_address + 0x308, color);
    w_u8(actor_address + 0x309, color);
    w_u8(actor_address + 0x30A, color);
    w_u8(actor_address + 0x3A8, color);
    w_u8(actor_address + 0x3A9, color);
    w_u8(actor_address + 0x3AA, color);
    w_u8(actor_address + 0x3D0, color);
    w_u8(actor_address + 0x3D1, color);
    w_u8(actor_address + 0x3D2, color);
    packet = actor_address + 0x3F4;
    for (index = 9; index < 38; ++index)
    {
        w_u8(packet + 4, color);
        w_u8(packet + 5, color);
        w_u8(packet + 6, color);
        packet += 40;
    }
    next = r_u32(actor_address + 0xAD30) + 1;
    w_u32(actor_address + 0xAD30, next);
    return next;
}

uint32 brf_reveal_first_graph_callout_label(uint32 actor_address)
{
    uint32 index;
    uint32 next;

    FUNCTION_MARKER(0x800D8ACC, "brf");
    index = r_u32(actor_address + 0xAD34);
    w_u8(actor_address + index + 0xA5A0, 2);
    index = r_u32(actor_address + 0xAD34);
    if (r_u8(actor_address + index + 0xA9BF) != 0)
        function_8003483c(0, 48, 182);
    next = r_u32(actor_address + 0xAD34) + 1;
    w_u32(actor_address + 0xAD34, next);
    return next;
}

uint32 brf_reveal_second_graph_callout_label(uint32 actor_address)
{
    uint32 index;
    uint32 next;

    FUNCTION_MARKER(0x800D8B68, "brf");
    index = r_u32(actor_address + 0xAD34);
    w_u8(actor_address + index + 0xA5B1, 2);
    index = r_u32(actor_address + 0xAD34);
    if (r_u8(actor_address + index + 0xA9D0) != 0)
        function_8003483c(0, 48, 182);
    next = r_u32(actor_address + 0xAD34) + 1;
    w_u32(actor_address + 0xAD34, next);
    return next;
}

uint32 brf_update_callout_graph(uint32 actor_address)
{
    uint32 state;
    uint32 packets;
    uint32 index;

    FUNCTION_MARKER(0x800D8C04, "brf");
    state = r_u32(actor_address + 0xAD20);
    packets = actor_address + 0x28C;
    if (state == 0xFFFFFFFF || state == 12)
        return brf_finish_graph(actor_address);
    if (state == 0)
        return 0x800D9788;
    if (state > 12)
        return 0;
    if (r_u32(actor_address + 0xAD5C) != 0)
    {
        if (state == 1)
        {
            brf_reset_choice_states(actor_address);
            brf_reset_graph_transition(actor_address);
            function_80039fd4();
        }
        else
            brf_clear_selected_choice_flags(actor_address);
        if (state <= 9)
        {
            w_u8(actor_address + 0xA597, 12);
            w_u8(actor_address + 0xA598, 12);
            if (state >= 4 && state <= 8)
                w_u8(actor_address + 0xA599, 8);
            if (state >= 3 && state <= 8)
                w_u8(actor_address + 0xA59A, 8);
            w_u8(actor_address + 0xA59C, 7);
            w_u8(actor_address + 0xA59D, 7);
            if (state == 6 || state == 7)
                w_u32(actor_address + 0xAD34, 0);
            if (state == 8)
                w_u32(actor_address + 0xAD30, 0);
            if (state >= 4 && state <= 8)
                w_u8(actor_address + 0xA59E, 10);
            if (state >= 3 && state <= 8)
                w_u8(actor_address + 0xA59F, 10);
            if (state == 1)
                w_u32(actor_address + 0xAD38, 0);
            if (state == 3 || state == 4)
                w_u32(actor_address + 0xAD30, 0);
            if (state == 4)
                w_u32(actor_address + 0xAD34, 0);
            if (state >= 5 && state <= 8)
            {
                for (index = 9; index < (state <= 6 ? 26u : 38u); ++index)
                    w_u8(actor_address + index + 0xA597, 2);
            }
        }
        else
        {
            if (state == 10)
                w_u8(actor_address + 0xA597, 10);
            w_u8(actor_address + 0xA598, 10);
            w_u8(actor_address + 0xA59B, 10);
            w_u8(actor_address + 0xA59C, 7);
            w_u8(actor_address + 0xA59D, 7);
            if (state == 10)
                w_u32(actor_address + 0xAD30, 0);
        }
        w_u8(actor_address + 0xA5BD, 14);
        w_u8(actor_address + 0xA5BE, 14);
        if (state == 3 || state == 4)
            function_8003483c(0, 63, 188);
    }
    brf_animate_graph_scale(actor_address, 0, 0, 0, 95, 380, 7, 0x800C5F84);
    switch (state)
    {
    case 3:
        brighten_graph_packet_pair(actor_address, packets + 120, packets + 320);
        break;
    case 4:
        brighten_graph_packet_pair(actor_address, packets + 80, packets + 280);
        brf_reveal_first_graph_callout_label(actor_address);
        break;
    case 5:
        brighten_graph_packet_pair(actor_address, packets + 80, packets + 280);
        break;
    case 6:
        brf_reveal_second_graph_callout_label(actor_address);
        break;
    case 8:
        brf_fade_graph_callout_labels(actor_address);
        break;
    case 10:
        brf_crossfade_quads(actor_address, 16, 0, 4);
        break;
    }
    if (state <= 9)
        brf_update_cue_texture(actor_address, packets, 4);
    return brf_update_graph_numbers(actor_address, packets + 1520, packets + 1560);
}

uint32 brf_update_photo_sequence_graph(uint32 actor_address)
{
    uint32 state;
    uint32 packets;
    uint32 name;
    uint32 texture;
    uint32 duration;

    FUNCTION_MARKER(0x800DE260, "brf");
    state = r_u32(actor_address + 0xAD20);
    packets = actor_address + 0x28C;
    if (state == 0xFFFFFFFF || state == 20)
        return brf_finish_graph(actor_address);
    if (state == 0)
        return 0x800DF128;
    if (state > 20)
        return 0;
    if (r_u32(actor_address + 0xAD5C) != 0)
    {
        switch (state)
        {
        case 1:
            function_80039fd4();
            brf_reset_choice_states(actor_address);
            brf_reset_graph_face_transition(actor_address);
            break;
        case 3:
            brf_reset_graph_transition(actor_address);
            brf_scale_graph_quads(actor_address, 90, 90, 450, 1100, 2, 0x800C6134);
            break;
        case 6:
            brf_reset_graph_eye_transition(actor_address);
            brf_upload_graph_texture(actor_address, string_code(0x800E7A30));
            brf_upload_graph_texture(actor_address, string_code(0x800E770C));
            texture = brf_find_graph_texture(actor_address, string_code(0x800E770C));
            write_graph_texture_uv(packets + 560, texture);
            w_u8(actor_address + 0xA5A5, 10);
            w_u8(actor_address + 0xA5A6, 10);
            break;
        case 12:
            brf_reset_graph_face_transition(actor_address);
            break;
        default:
            brf_clear_selected_choice_flags(actor_address);
            break;
        }
        if (state >= 3 && state <= 5)
        {
            w_u8(actor_address + 0xA59B, 12);
            w_u8(actor_address + 0xA59C, 10);
            if (state == 3)
                w_u32(actor_address + 0xAD3C, 0);
            w_u32(actor_address + 0xAD38, 0);
            w_u8(actor_address + 0xA59F, 9);
            w_u8(actor_address + 0xA5A0, 9);
            w_u8(actor_address + 0xA5A1, 8);
            w_u8(actor_address + 0xA5A2, 8);
            w_u8(actor_address + 0xA5A3, 9);
            w_u8(actor_address + 0xA5A4, 9);
            if (state == 3)
                function_8003483c(0, 63, 188);
        }
        else if (state == 7)
        {
            w_u32(actor_address + 0xAD30, 0);
            w_u8(actor_address + 0xA59E, 10);
            w_u8(actor_address + 0xA5A5, 10);
            w_u8(actor_address + 0xA5A6, 10);
        }
        else if (state >= 8 && state <= 11)
        {
            w_u32(actor_address + 0xAD30, 0);
            if (state != 8)
            {
                name = state == 9 ? 0x800E7B4C : (state == 10 ? 0x800E7B58 : 0x800E7B64);
                brf_upload_graph_texture(actor_address, string_code(name));
                texture = brf_find_graph_texture(actor_address, string_code(name));
                write_graph_texture_uv(packets + (state == 10 ? 240 : 280), texture);
                if (state == 9)
                    function_8003483c(0, 48, 179);
            }
            w_u8(actor_address + 0xA59D, 10);
            w_u8(actor_address + 0xA59E, 10);
        }
        else if (state == 14)
            w_u8(actor_address + 0xA59A, 9);
        else if (state != 6)
        {
            name = 0;
            switch (state)
            {
            case 2:
            case 17: name = 0x800E7748; break;
            case 12:
            case 15: name = 0x800E7668; break;
            case 13: name = 0x800E7B70; break;
            case 18: name = 0x800E7644; break;
            }
            if (state == 13 || state == 15)
                w_u32(actor_address + 0xAD30, 0);
            if (state == 18)
                w_u32(actor_address + 0xAD34, 0);
            if (name != 0)
            {
                if (state == 13)
                    brf_upload_graph_texture(actor_address, string_code(name));
                texture = brf_find_graph_texture(actor_address, string_code(name));
                write_graph_texture_uv(packets + (state == 13 ? 120 : 40), texture);
            }
            w_u8(actor_address + 0xA597, 12);
            w_u8(actor_address + 0xA598, 10);
            w_u8(actor_address + 0xA599, 10);
            if (state == 13 || state == 15)
                w_u8(actor_address + 0xA59A, 9);
        }
    }
    switch (state)
    {
    case 3:
    case 4:
    case 5:
        brf_update_cue_texture(actor_address, packets + 200, 4);
        brf_pan_photo_graph_layers(actor_address);
        if (state == 3)
            brf_brighten_photo_graph_labels(actor_address);
        else if (state == 4)
            brf_animate_photo_graph_labels(actor_address);
        else
            brf_fade_photo_graph_labels(actor_address);
        return brf_update_single_graph_numbers(actor_address, packets + 160);
    case 6:
        brf_update_cue_texture(actor_address, packets + 560, 8);
        return brf_update_graph_numbers(actor_address, packets + 560, packets + 600);
    case 7:
        brf_crossfade_eye_photo_graph(actor_address);
        return brf_update_single_graph_numbers(actor_address, packets + 280);
    case 8:
    case 9:
    case 10:
    case 11:
        duration = state == 9 ? 16 : (state == 11 ? 12 : 10);
        brf_crossfade_quads(actor_address, (sint32)duration, state == 9 || state == 11 ? 6 : 7, state == 9 || state == 11 ? 7 : 6);
        return brf_update_single_graph_numbers(actor_address, packets + 240);
    case 13:
        crossfade_three_to_one_graph_quads(actor_address);
        break;
    case 14:
        return brf_update_single_graph_numbers(actor_address, packets + 120);
    case 15:
        brf_crossfade_from_photo_graph(actor_address);
        break;
    case 1:
    case 2:
    case 16:
    case 17:
    case 18:
    case 19:
        brf_update_cue_texture(actor_address, packets + 80, 7);
        if (state == 18)
            brf_advance_eye_sequence(actor_address, packets + 40);
        else if (state == 1 || state == 2 || state == 19)
            brf_update_blink(actor_address, packets + 40, state == 19 ? 1 : 2);
        break;
    }
    return brf_update_single_graph_numbers(actor_address, packets);
}

uint32 brf_crossfade_from_photo_graph(uint32 actor_address)
{
    sint32 phase;
    uint32 incoming;
    uint32 outgoing;
    uint32 next;

    FUNCTION_MARKER(0x800DD3DC, "brf");
    phase = r_s32(actor_address + 0xAD30);
    if (phase < 17)
    {
        incoming = (uint32)phase << 3;
        outgoing = 128 - incoming;
        w_u8(actor_address + 0x290, incoming);
        w_u8(actor_address + 0x291, incoming);
        w_u8(actor_address + 0x292, incoming);
        w_u8(actor_address + 0x2B8, incoming);
        w_u8(actor_address + 0x2B9, incoming);
        w_u8(actor_address + 0x2BA, incoming);
        w_u8(actor_address + 0x2E0, incoming);
        w_u8(actor_address + 0x2E1, incoming);
        w_u8(actor_address + 0x2E2, incoming);
        w_u8(actor_address + 0x308, outgoing);
        w_u8(actor_address + 0x309, outgoing);
        w_u8(actor_address + 0x30A, outgoing);
    }
    next = r_u32(actor_address + 0xAD30) + 1;
    w_u32(actor_address + 0xAD30, next);
    return next;
}

uint32 brf_crossfade_eye_photo_graph(uint32 actor_address)
{
    sint32 phase;
    uint32 incoming;
    uint32 outgoing;
    uint32 next;

    FUNCTION_MARKER(0x800DD458, "brf");
    phase = r_s32(actor_address + 0xAD30);
    if (phase < 13)
    {
        incoming = (uint32)((sint32)((uint32)phase << 7) / 12);
        outgoing = 128 - incoming;
        w_u8(actor_address + 0x4C0, outgoing);
        w_u8(actor_address + 0x4C1, outgoing);
        w_u8(actor_address + 0x4C2, outgoing);
        w_u8(actor_address + 0x4E8, outgoing);
        w_u8(actor_address + 0x4E9, outgoing);
        w_u8(actor_address + 0x4EA, outgoing);
        w_u8(actor_address + 0x3A8, incoming);
        w_u8(actor_address + 0x3A9, incoming);
        w_u8(actor_address + 0x3AA, incoming);
    }
    next = r_u32(actor_address + 0xAD30) + 1;
    w_u32(actor_address + 0xAD30, next);
    return next;
}

uint32 brf_pan_photo_graph_layers(uint32 actor_address)
{
    sint32 phase;
    uint32 step;
    uint32 x0;
    uint32 x1;
    uint32 x2;
    uint32 x3;
    uint32 next;

    FUNCTION_MARKER(0x800DD048, "brf");
    phase = r_s32(actor_address + 0xAD3C);
    if (phase < 600 || (phase >= 800 && phase < 1400))
    {
        step = phase < 600 ? (uint32)-1 : 1;
        if (((uint32)phase & 3) == 0)
        {
            x0 = r_u16(actor_address + 0x334);
            x1 = r_u16(actor_address + 0x33C);
            w_u16(actor_address + 0x334, x0 + step);
            x2 = r_u16(actor_address + 0x344);
            w_u16(actor_address + 0x33C, x1 + step);
            x3 = r_u16(actor_address + 0x34C);
            w_u16(actor_address + 0x344, x2 + step);
            w_u16(actor_address + 0x34C, x3 + step);
        }
        phase = r_s32(actor_address + 0xAD3C);
        if (phase % 3 == 0)
        {
            x0 = r_u16(actor_address + 0x35C);
            x1 = r_u16(actor_address + 0x364);
            w_u16(actor_address + 0x35C, x0 + step);
            x2 = r_u16(actor_address + 0x36C);
            w_u16(actor_address + 0x364, x1 + step);
            x3 = r_u16(actor_address + 0x374);
            w_u16(actor_address + 0x36C, x2 + step);
            w_u16(actor_address + 0x374, x3 + step);
        }
    }
    else if (phase == 600 || phase == 1400)
    {
        w_u32(actor_address + 0xADB8, 0);
        w_u32(actor_address + 0xADBC, 1);
    }
    else if (phase == 1600)
        w_u32(actor_address + 0xAD3C, 0);
    next = r_u32(actor_address + 0xAD3C) + 1;
    w_u32(actor_address + 0xAD3C, next);
    return next;
}

uint32 brf_brighten_photo_graph_labels(uint32 actor_address)
{
    sint32 phase;
    uint32 color;
    uint32 index;
    uint32 packet;
    uint32 next;

    FUNCTION_MARKER(0x800DD228, "brf");
    phase = r_s32(actor_address + 0xAD38);
    if (phase < 33)
    {
        color = (uint32)phase << 2;
        packet = actor_address + 0x3CC;
        for (index = 8; index < 14; ++index)
        {
            w_u8(packet + 4, color);
            w_u8(packet + 5, color);
            w_u8(packet + 6, color);
            packet += 40;
        }
    }
    next = r_u32(actor_address + 0xAD38) + 1;
    w_u32(actor_address + 0xAD38, next);
    return next;
}

uint32 brf_fade_photo_graph_labels(uint32 actor_address)
{
    sint32 phase;
    uint32 color;
    uint32 index;
    uint32 packet;
    uint32 next;

    FUNCTION_MARKER(0x800DD2B4, "brf");
    phase = r_s32(actor_address + 0xAD38);
    if (phase < 33)
    {
        color = 128 - ((uint32)phase << 2);
        packet = actor_address + 0x3CC;
        for (index = 8; index < 14; ++index)
        {
            w_u8(packet + 4, color);
            w_u8(packet + 5, color);
            w_u8(packet + 6, color);
            packet += 40;
        }
        packet = actor_address + 0x50C;
        for (index = 16; index < 28; ++index)
        {
            w_u8(packet + 4, color);
            w_u8(packet + 5, color);
            w_u8(packet + 6, color);
            w_u8(actor_address + index + 0xA597, 2);
            packet += 40;
        }
    }
    next = r_u32(actor_address + 0xAD38) + 1;
    w_u32(actor_address + 0xAD38, next);
    return next;
}

void brf_reveal_photo_label_prefix(uint32 actor_address)
{
    sint32 count;
    uint32 index;

    FUNCTION_MARKER(0x800DD4E4, "brf");
    count = r_s32(actor_address + 0xAD38);
    for (index = 0; (sint32)index < count; ++index)
    {
        w_u8(actor_address + index + 0xA5A7, 2);
        if (r_u8(actor_address + index + 0xA9C6) != 0)
            function_8003483c(0, 48, 182);
    }
}

uint32 brf_reveal_photo_label_range(uint32 actor_address, uint32 start_frame, sint32 first, sint32 end)
{
    uint32 count;
    uint32 index;
    uint32 result;

    FUNCTION_MARKER(0x800DD590, "brf");
    count = r_u32(actor_address + 0xAD38) - start_frame;
    for (index = 0; index < 668; ++index)
        w_u8(actor_address + index + 0xA5A7, 0);
    for (index = 0; index < 12; ++index)
        w_u8(actor_address + index + 0xA5A7, 2);
    index = (uint32)first;
    while ((sint32)index < end)
    {
        w_u8(actor_address + index + 0xA597, 2);
        ++index;
    }
    result = actor_address + index;
    if ((sint32)count > 0)
    {
        for (index = 0; (sint32)index < (sint32)count; ++index)
        {
            result = actor_address + (uint32)end + index;
            w_u8(result + 0xA597, 2);
            if (r_u8(result + 0xA9B6) != 0)
                function_8003483c(0, 48, 182);
        }
        result = index + (uint32)end;
    }
    return result;
}

uint32 brf_position_photo_label_range(uint32 actor_address, sint32 first, sint32 end)
{
    uint32 index;

    FUNCTION_MARKER(0x800DD6C8, "brf");
    for (index = 0; index < 668; ++index)
        w_u8(actor_address + index + 0xA5A7, 0);
    for (index = 0; index < 12; ++index)
        w_u8(actor_address + index + 0xA5A7, 2);
    if (first >= end)
        return 0;
    index = (uint32)first;
    do
    {
        w_u8(actor_address + index + 0xA597, 2);
        brf_raise_quad(actor_address, index);
        ++index;
    }
    while ((sint32)index < end);
    return actor_address + index;
}

uint32 brf_finish_photo_label_timeline(uint32 actor_address)
{
    uint32 index;
    sint32 phase;
    uint32 color;
    uint32 packet;

    FUNCTION_MARKER(0x800DD798, "brf");
    for (index = 0; index < 668; ++index)
        w_u8(actor_address + index + 0xA5A7, 0);
    for (index = 0; index < 12; ++index)
        w_u8(actor_address + index + 0xA5A7, 2);
    phase = r_s32(actor_address + 0xAD38);
    if (phase < 901)
    {
        for (index = 592; index < 684; ++index)
            w_u8(actor_address + index + 0xA597, 2);
        return actor_address + index;
    }
    if (phase >= 933)
        return (uint32)phase - 900;
    color = 128 - (((uint32)phase - 900) << 2);
    packet = actor_address + 0x5F0C;
    for (index = 592; index < 684; ++index)
    {
        w_u8(packet + 4, color);
        w_u8(packet + 5, color);
        w_u8(packet + 6, color);
        w_u8(actor_address + index + 0xA597, 2);
        packet += 40;
    }
    return 0;
}

uint32 brf_animate_photo_graph_labels(uint32 actor_address)
{
    static const sint32 ranges[][4] =
    {
        {41,55,28,51}, {57,67,28,64}, {69,78,28,73},
        {80,106,28,81}, {108,123,28,106}, {128,136,64,120},
        {138,160,73,127}, {162,185,81,148}, {187,205,106,170},
        {207,227,120,187}, {229,251,120,206}, {253,280,127,227},
        {282,309,148,253}, {311,337,170,279}, {339,359,187,304},
        {361,386,206,323}, {388,414,227,347}, {416,444,253,372},
        {446,462,279,399}, {464,488,304,414}, {490,511,323,437},
        {513,534,347,457}, {536,551,372,477}, {553,579,399,491},
        {581,602,414,516}, {604,628,437,536}, {630,647,457,559},
        {652,670,491,575}, {672,694,516,592}, {696,722,536,613},
        {724,744,559,638}, {746,765,575,657}, {767,777,575,675}
    };
    sint32 phase;
    uint32 index;
    uint32 selected;
    uint32 next;

    FUNCTION_MARKER(0x800DD888, "brf");
    phase = r_s32(actor_address + 0xAD38);
    if (phase < 13)
        brf_reveal_photo_label_prefix(actor_address);
    else if (phase < 16)
    {
        for (index = 0; index < 12; ++index)
            w_u8(actor_address + index + 0xA5A7, 2);
    }
    else if (phase < 39)
        brf_reveal_photo_label_range(actor_address, 15, 28, 28);
    else if (phase == 125)
        brf_position_photo_label_range(actor_address, 51, 120);
    else if (phase == 649)
        brf_position_photo_label_range(actor_address, 477, 575);
    else
    {
        selected = 0;
        for (index = 0; index < sizeof(ranges) / sizeof(ranges[0]); ++index)
        {
            if (phase == ranges[index][0])
            {
                brf_position_photo_label_range(actor_address, ranges[index][2], ranges[index][3]);
                selected = 1;
                break;
            }
            if (phase < ranges[index][1])
            {
                brf_reveal_photo_label_range(actor_address, (uint32)ranges[index][0], ranges[index][2], ranges[index][3]);
                selected = 1;
                break;
            }
        }
        if (!selected)
        {
            if (phase == 779)
                brf_position_photo_label_range(actor_address, 592, 684);
            else
                brf_finish_photo_label_timeline(actor_address);
        }
    }
    next = r_u32(actor_address + 0xAD38) + 1;
    w_u32(actor_address + 0xAD38, next);
    return next;
}

uint32 brf_update_injection_graph(uint32 actor_address)
{
    uint32 state;
    uint32 packets;
    uint32 texture;
    uint32 packet;
    uint32 name;
    uint32 u0;
    uint32 u1;
    uint32 v0;
    uint32 v1;
    uint32 palette;

    FUNCTION_MARKER(0x800E0C58, "brf");
    state = r_u32(actor_address + 0xAD20);
    packets = actor_address + 0x28C;
    if (state == 0xFFFFFFFF || state == 24)
        return brf_finish_graph(actor_address);
    if (state == 0)
        return 0x800E1F28;
    if (state > 24)
        return 0;
    if (r_u32(actor_address + 0xAD5C) != 0)
    {
        switch (state)
        {
        case 1:
            brf_reset_choice_states(actor_address);
            function_80039fd4();
            brf_reset_graph_transition(actor_address);
            w_u32(actor_address + 0xAD24, 0);
            w_u32(actor_address + 0xAD38, 0);
            brf_scale_graph_quads(actor_address, 0, 95, 250, 500, 10, 0x800C614C);
            w_u8(actor_address + 0xA599, 12);
            w_u8(actor_address + 0xA59A, 10);
            w_u8(actor_address + 0xA59B, 10);
            break;
        case 2:
        case 3:
            brf_clear_selected_choice_flags(actor_address);
            w_u8(actor_address + 0xA599, 12);
            if (state == 2)
                w_u8(actor_address + 0xA59A, 10);
            w_u8(actor_address + 0xA59C, 10);
            if (state == 3)
                w_u8(actor_address + 0xA59D, 10);
            w_u32(actor_address + 0xAD30, 0);
            packet = packets + (state == 2 ? 120 : 200);
            w_u8(packet + 4, 128);
            w_u8(packet + 5, 128);
            w_u8(packet + 6, 128);
            packet = packets + (state == 2 ? 200 : 240);
            w_u8(packet + 4, 0);
            w_u8(packet + 5, 0);
            w_u8(packet + 6, 0);
            w_u8(packets + 1244, 128);
            w_u8(packets + 1245, 128);
            w_u8(packets + 1246, 128);
            break;
        case 4:
            brf_clear_selected_choice_flags(actor_address);
            brf_upload_graph_texture(actor_address, string_code(0x800E7AF0));
            texture = brf_find_graph_texture(actor_address, string_code(0x800E7AF0));
            packet = packets + 280;
            u0 = r_u8(texture + 8);
            u1 = r_u8(texture + 0x0A);
            v0 = r_u8(texture + 9);
            v1 = r_u8(texture + 0x0B);
            u1 += u0;
            w_u8(packet + 0x0D, v0);
            w_u8(packet + 0x15, v0);
            v1 += v0;
            w_u8(packet + 0x0C, u0);
            w_u8(packet + 0x14, u1);
            w_u8(packet + 0x1C, u0);
            w_u8(packet + 0x1D, v1);
            w_u8(packet + 0x24, u1);
            w_u8(packet + 0x25, v1);
            palette = r_u16(texture + 4);
            w_u16(packet + 0x16, palette);
            palette = r_u16(texture + 6);
            w_u8(packet + 5, 192);
            w_u8(packet + 6, 192);
            w_u8(packet + 4, 128);
            w_u16(packet + 0x0E, palette);
            w_u8(actor_address + 0xA599, 12);
            w_u8(actor_address + 0xA59D, 10);
            w_u8(actor_address + 0xA5B5, 12);
            w_u8(packets + 244, 128);
            w_u8(packets + 245, 128);
            w_u8(packets + 246, 128);
            break;
        case 5:
        case 7:
            brf_clear_selected_choice_flags(actor_address);
            w_u8(actor_address + 0xA599, 12);
            w_u8(actor_address + 0xA59D, 10);
            w_u8(actor_address + 0xA5B5, 12);
            break;
        case 6:
            brf_clear_selected_choice_flags(actor_address);
            brf_upload_graph_texture(actor_address, string_code(0x800E7BD8));
            texture = brf_find_graph_texture(actor_address, string_code(0x800E7BD8));
            write_graph_texture_uv(packets + 360, texture);
            w_u8(actor_address + 0xA59D, 10);
            w_u32(actor_address + 0xAD34, 0);
            w_u8(actor_address + 0xA599, 12);
            w_u8(actor_address + 0xA59E, 7);
            w_u8(actor_address + 0xA5B5, 12);
            break;
        case 8:
        case 22:
            brf_reset_graph_face_transition(actor_address);
            texture = brf_find_graph_texture(actor_address, string_code(0x800E7748));
            write_graph_texture_uv(packets + 440, texture);
            break;
        case 9:
            brf_clear_selected_choice_flags(actor_address);
            texture = brf_find_graph_texture(actor_address, string_code(0x800E7644));
            write_graph_texture_uv(packets + 440, texture);
            w_u32(actor_address + 0xAD34, 0);
            brf_upload_graph_texture(actor_address, string_code(0x800E7BE0));
            texture = brf_find_graph_texture(actor_address, string_code(0x800E7BE0));
            write_graph_texture_uv(packets + 480, texture);
            brf_upload_graph_texture(actor_address, string_code(0x800E7BE8));
            texture = brf_find_graph_texture(actor_address, string_code(0x800E7BE8));
            write_graph_texture_uv(packets + 600, texture);
            w_u8(actor_address + 0xA59E, 7);
            break;
        case 10:
        case 11:
            brf_clear_selected_choice_flags(actor_address);
            if (state == 10)
                w_u32(actor_address + 0xAD34, 0);
            name = state == 10 ? 0x800E7BF0 : 0x800E7C04;
            brf_upload_graph_texture(actor_address, string_code(name));
            texture = brf_find_graph_texture(actor_address, string_code(name));
            write_graph_texture_uv(packets + (state == 10 ? 520 : 560), texture);
            w_u8(actor_address + 0xA59E, 7);
            break;
        case 12:
            brf_clear_selected_choice_flags(actor_address);
            brf_upload_graph_texture(actor_address, string_code(0x800E7C18));
            w_u8(actor_address + 0xA59E, 7);
            break;
        case 13:
            brf_clear_selected_choice_flags(actor_address);
            w_u32(actor_address + 0xAD34, 0);
            brf_upload_graph_texture(actor_address, string_code(0x800E7C2C));
            texture = brf_find_graph_texture(actor_address, string_code(0x800E7644));
            write_graph_texture_uv(packets + 440, texture);
            w_u8(actor_address + 0xA59E, 7);
            break;
        case 14:
            brf_clear_selected_choice_flags(actor_address);
            w_u8(actor_address + 0xA59E, 7);
            break;
        case 15:
            brf_clear_selected_choice_flags(actor_address);
            texture = brf_find_graph_texture(actor_address, string_code(0x800E7C40));
            write_graph_texture_uv(packets + 440, texture);
            w_u8(actor_address + 0xA59E, 7);
            break;
        case 16:
            brf_reset_graph_eye_transition(actor_address);
            brf_scale_graph_quads(actor_address, 80, 50, 10, 16, 5, 0x800C61C4);
            w_u8(actor_address + 0xA5A3, 10);
            w_u8(actor_address + 0xA5A6, 10);
            break;
        case 17:
        case 19:
            brf_clear_selected_choice_flags(actor_address);
            w_u32(actor_address + 0xAD30, 0);
            w_u8(actor_address + (state == 17 ? 0xA5A3 : 0xA5A4), 10);
            w_u8(actor_address + (state == 17 ? 0xA5A4 : 0xA5A5), 10);
            w_u8(actor_address + 0xA5A6, 10);
            break;
        case 18:
            brf_clear_selected_choice_flags(actor_address);
            brf_upload_graph_texture(actor_address, string_code(0x800E7C50));
            texture = brf_find_graph_texture(actor_address, string_code(0x800E7C50));
            write_graph_texture_uv(packets + 1160, texture);
            w_u8(actor_address + 0xA5A4, 10);
            w_u8(actor_address + 0xA5A6, 8);
            break;
        case 20:
            brf_clear_selected_choice_flags(actor_address);
            brf_upload_graph_texture(actor_address, string_code(0x800E7C5C));
            texture = brf_find_graph_texture(actor_address, string_code(0x800E7C5C));
            write_graph_texture_uv(packets + 640, texture);
            w_u32(actor_address + 0xAD30, 0);
            w_u8(actor_address + 0xA5A5, 10);
            w_u8(actor_address + 0xA5A6, 10);
            w_u8(actor_address + 0xA5B4, 10);
            break;
        case 21:
            brf_reset_graph_sequence(actor_address);
            w_u8(actor_address + 0xA5A7, 14);
            w_u8(actor_address + 0xA5A8, 8);
            w_u32(actor_address + 0xAD30, 0);
            w_u8(actor_address + 0xA5AE, 6);
            break;
        case 23:
            brf_clear_selected_choice_flags(actor_address);
            texture = brf_find_graph_texture(actor_address, string_code(0x800E7644));
            write_graph_texture_uv(packets + 440, texture);
            break;
        }
        if ((state >= 8 && state <= 15) || state == 22 || state == 23)
        {
            w_u8(actor_address + 0xA5A0, 10);
            if (state == 14)
                w_u32(actor_address + 0xAD34, 0);
            w_u8(actor_address + 0xA5A1, 8);
            w_u8(actor_address + 0xA5A2, 8);
            if (state == 11)
                function_8003483c(0, 63, 186);
        }
    }
    if (state <= 7)
    {
        switch (state)
        {
        case 1: brf_cycle_injection_portrait_quads(actor_address, 3, 4, 31, 32); break;
        case 2: brf_crossfade_quads(actor_address, 16, 3, 5); break;
        case 3: brf_crossfade_quads(actor_address, 16, 5, 6); break;
        case 4:
        case 5:
        case 7: brf_update_cue_texture(actor_address, packets + 240, 4); break;
        case 6:
            brf_update_cue_texture(actor_address, packets + 240, 4);
            brf_pan_injection_portrait(actor_address, packets + 280);
            break;
        }
        return brf_update_graph_numbers(actor_address, packets + 80, packets + 1200);
    }
    if (state >= 16 && state <= 20)
    {
        if (state == 17)
            brf_crossfade_quads(actor_address, 16, 12, 13);
        if (state == 18)
            brf_update_cue_texture(actor_address, packets + 520, 11);
        if (state == 19)
            brf_crossfade_quads(actor_address, 16, 13, 14);
        if (state == 20)
            brf_crossfade_quads(actor_address, 16, 14, 29);
        return brf_update_graph_numbers(actor_address, packets + (state <= 17 ? 480 : (state <= 19 ? 520 : 560)), packets + 600);
    }
    if (state == 21)
        return brf_animate_injection_sequence(actor_address);
    brf_update_cue_texture(actor_address, packets + 400, 7);
    if (state == 13)
        brf_advance_eye_sequence(actor_address, packets + 440);
    else if (state != 8 && state != 15 && state != 22)
        brf_update_blink(actor_address, packets + 440, state == 14 ? 1 : 2);
    if (state == 9)
        brf_slide_injection_portrait(actor_address, packets + 280);
    if (state == 10)
        brf_jitter_injection_portrait(actor_address, packets + 280);
    if (state == 11)
        brf_shift_two_halfwords(actor_address, packets + 280);
    if (state == 14)
    {
        brf_update_single_graph_numbers(actor_address, packets + 360);
        return brf_shift_cue_quad(actor_address, string_code(0x800E7AF8), 7);
    }
    return brf_update_single_graph_numbers(actor_address, packets + 360);
}

uint32 brf_cycle_injection_portrait_quads(uint32 actor_address, uint32 first_index, uint32 second_index, uint32 third_index, uint32 fourth_index)
{
    uint32 state;
    uint32 phase;
    uint32 first_color;
    uint32 second_color;
    uint32 indices[4];
    uint32 index;
    uint32 packet;
    uint32 color;
    uint32 next;

    FUNCTION_MARKER(0x800DF144, "brf");
    state = r_u32(actor_address + 0xAD24);
    if (state <= 3)
    {
        phase = r_u32(actor_address + 0xAD2C);
        switch (state)
        {
        case 0:
            first_color = phase << 2;
            second_color = 128 - first_color;
            break;
        case 1:
            first_color = (phase & 1) ? 128 : 120;
            second_color = 0;
            break;
        case 2:
            second_color = phase << 2;
            first_color = 128 - second_color;
            break;
        default:
            second_color = (phase & 1) ? 128 : 120;
            first_color = 0;
            break;
        }
        indices[0] = second_index;
        indices[1] = fourth_index;
        indices[2] = first_index;
        indices[3] = third_index;
        for (index = 0; index < 4; ++index)
        {
            packet = actor_address + 0x28C + indices[index] * 40;
            color = index < 2 ? second_color : first_color;
            w_u8(packet + 4, color);
            w_u8(packet + 5, color);
            w_u8(packet + 6, color);
        }
        phase = r_u32(actor_address + 0xAD2C);
        if (phase == ((state & 1) ? 48u : 32u))
        {
            w_u32(actor_address + 0xAD24, (state + 1) & 3);
            w_u32(actor_address + 0xAD2C, 0);
        }
    }
    next = r_u32(actor_address + 0xAD2C) + 1;
    w_u32(actor_address + 0xAD2C, next);
    return next;
}

uint32 brf_pan_injection_portrait(uint32 actor_address, uint32 packet_address)
{
    sint32 phase;
    uint32 position;
    uint32 left;
    uint32 right;
    uint32 next;

    FUNCTION_MARKER(0x800DF504, "brf");
    phase = r_s32(actor_address + 0xAD34);
    if (phase >= 33 && phase < 49)
    {
        left = (uint32)-257;
        right = 251;
    }
    else
    {
        position = (uint32)phase;
        if (phase >= 49)
            position -= 16;
        position = 0 - position * 12;
        left = position + 127;
        right = position + 635;
    }
    w_u16(packet_address + 8, left);
    w_u16(packet_address + 0x0A, (uint32)-284);
    w_u16(packet_address + 0x10, right);
    w_u16(packet_address + 0x12, (uint32)-284);
    w_u16(packet_address + 0x18, left);
    w_u16(packet_address + 0x1A, 100);
    w_u16(packet_address + 0x20, right);
    w_u16(packet_address + 0x22, 100);
    phase = r_s32(actor_address + 0xAD34);
    switch (phase)
    {
    case 16: function_8003483c(25, 63, 180); break;
    case 32: function_8003483c(0, 63, 181); break;
    case 64: function_8003483c(0, 63, 180); break;
    case 80: function_8003483c(230, 63, 181); break;
    }
    next = r_u32(actor_address + 0xAD34) + 1;
    w_u32(actor_address + 0xAD34, next);
    return next;
}

uint32 brf_slide_injection_portrait(uint32 actor_address, uint32 packet_address)
{
    sint32 phase;
    uint32 left;
    uint32 right;
    uint32 count;
    uint32 index;
    uint32 next;

    FUNCTION_MARKER(0x800DF644, "brf");
    phase = r_s32(actor_address + 0xAD34);
    if (phase < 48)
    {
        left = 127 - (uint32)phase * 12;
        right = 635 - (uint32)phase * 12;
    }
    else if (phase < 61)
    {
        left = (uint32)-437;
        count = (uint32)phase - 48;
        for (index = 0; index < count; ++index)
            left += index - 12;
        right = left + 508;
    }
    else
    {
        left = (uint32)-515;
        right = (uint32)-7;
    }
    w_u16(packet_address + 8, left);
    w_u16(packet_address + 0x0A, (uint32)-284);
    w_u16(packet_address + 0x10, right);
    w_u16(packet_address + 0x12, (uint32)-284);
    w_u16(packet_address + 0x18, left);
    w_u16(packet_address + 0x1A, 100);
    w_u16(packet_address + 0x20, right);
    w_u16(packet_address + 0x22, 100);
    phase = r_s32(actor_address + 0xAD34);
    switch (phase)
    {
    case 12: function_8003483c(25, 63, 177); break;
    case 24: function_8003483c(0, 63, 178); break;
    case 36: function_8003483c(235, 63, 177); break;
    }
    next = r_u32(actor_address + 0xAD34) + 1;
    w_u32(actor_address + 0xAD34, next);
    return next;
}

uint32 brf_jitter_injection_portrait(uint32 actor_address, uint32 packet_address)
{
    sint32 remainder;
    uint32 step;
    uint32 first;
    uint32 second;
    uint32 next;

    FUNCTION_MARKER(0x800DF794, "brf");
    remainder = r_s32(actor_address + 0xAD34) % 4;
    if (remainder >= 0)
    {
        step = remainder == 0 || remainder == 3 ? 12 : (uint32)-12;
        first = r_u16(packet_address + 0x0A);
        second = r_u16(packet_address + 0x12);
        w_u16(packet_address + 0x0A, first + step);
        w_u16(packet_address + 0x12, second + step);
    }
    next = r_u32(actor_address + 0xAD34) + 1;
    w_u32(actor_address + 0xAD34, next);
    return next;
}

/* Native packet writer preserving each original UV store order */
static uint32 write_injection_texture_uv(uint32 packet, uint32 texture, uint32 u_extra, uint32 v_extra, uint32 order, uint32 defer_palette)
{
    uint32 u0;
    uint32 width;
    uint32 v0;
    uint32 height;
    uint32 u1;
    uint32 v1;
    uint32 palette;

    u0 = r_u8(texture + 8);
    width = r_u8(texture + 0x0A);
    v0 = r_u8(texture + 9);
    height = r_u8(texture + 0x0B);
    u1 = u0 + width + u_extra;
    v1 = v0 + height + v_extra;
    w_u8(packet + 0x0D, v0);
    w_u8(packet + 0x15, v0);
    if (order == 1)
    {
        w_u8(packet + 0x1D, v1);
        w_u8(packet + 0x25, v1);
        w_u8(packet + 0x0C, u0);
        w_u8(packet + 0x14, u1);
        w_u8(packet + 0x1C, u0);
        w_u8(packet + 0x24, u1);
    }
    else
    {
        w_u8(packet + 0x0C, u0);
        if (order == 2)
        {
            w_u8(packet + 0x1C, u0);
            w_u8(packet + 0x14, u1);
        }
        else
        {
            w_u8(packet + 0x14, u1);
            w_u8(packet + 0x1C, u0);
        }
        w_u8(packet + 0x1D, v1);
        w_u8(packet + 0x24, u1);
        w_u8(packet + 0x25, v1);
    }
    palette = r_u16(texture + 4);
    w_u16(packet + 0x16, palette);
    palette = r_u16(texture + 6);
    if (!defer_palette)
        w_u16(packet + 0x0E, palette);
    return palette;
}

/* Native writer for a complete crosshair quad */
static void position_injection_crosshair(uint32 packets, sint32 x, sint32 y)
{
    w_u16(packets + 0x3C8, x);
    w_u16(packets + 0x3CA, y);
    w_u16(packets + 0x3D0, x + 8);
    w_u16(packets + 0x3D2, y);
    w_u16(packets + 0x3D8, x);
    w_u16(packets + 0x3DA, y + 8);
    w_u16(packets + 0x3E0, x + 8);
    w_u16(packets + 0x3E2, y + 8);
}

uint32 brf_animate_injection_sequence(uint32 actor_address)
{
    sint32 phase;
    sint32 q;
    sint32 x;
    sint32 y;
    uint32 packets;
    uint32 texture;
    uint32 palette;
    uint32 table;
    uint32 sound;
    uint32 next;

    FUNCTION_MARKER(0x800DF868, "brf");
    phase = r_s32(actor_address + 0xAD30);
    packets = actor_address + 0x28C;
    sound = 0;
    if ((phase >= 31 && phase <= 33) || (phase >= 43 && phase <= 45) || (phase >= 49 && phase <= 51))
    {
        w_u16(actor_address + 0x62C, (uint32)-117);
        w_u16(actor_address + 0x634, (uint32)-77);
        w_u16(actor_address + 0x63C, (uint32)-117);
        w_u16(actor_address + 0x644, (uint32)-77);
        if (phase <= 33)
        {
            q = 14 * (phase - 30) / 3;
            y = -83;
        }
        else if (phase <= 45)
        {
            q = 14 * (phase - 42) / 3;
            y = -69;
        }
        else
        {
            q = 14 * (phase - 48) / 3;
            y = -55;
        }
        w_u16(actor_address + 0x63E, q + y + 9);
        w_u16(actor_address + 0x646, q + y + 9);
        w_u16(actor_address + 0x62E, q + y);
        w_u16(actor_address + 0x636, q + y);
        if (phase == 33 || phase == 45 || phase == 51)
            sound = 105;
    }
    else if ((phase >= 72 && phase <= 74) || (phase >= 78 && phase <= 80))
    {
        w_u16(actor_address + 0x634, (uint32)-77);
        w_u16(actor_address + 0x644, (uint32)-77);
        w_u16(actor_address + 0x62C, (uint32)-117);
        w_u16(actor_address + 0x63C, (uint32)-117);
        if (phase <= 74)
        {
            y = -41 - 14 * (phase - 71) / 3;
            w_u16(actor_address + 0x63E, y + 9);
            w_u16(actor_address + 0x646, y + 9);
            w_u16(actor_address + 0x62E, y);
            w_u16(actor_address + 0x636, y);
            if (phase == 74)
                sound = 105;
        }
        else
        {
            y = -55 - 14 * (phase - 77) / 3;
            w_u16(actor_address + 0x62E, y);
            w_u16(actor_address + 0x636, y);
            w_u16(actor_address + 0x63E, y + 9);
            w_u16(actor_address + 0x646, y + 9);
        }
    }
    else if (phase == 83)
        sound = 105;
    else if (phase >= 87 && phase <= 97)
    {
        if (phase == 87)
            function_8003483c(0, 63, 32);
        w_u8(actor_address + 0xA5AB, 7);
        w_u8(actor_address + 0xA5AE, 0);
        w_u16(actor_address + 0x5B4, (uint32)-75);
        w_u16(actor_address + 0x5B6, (uint32)-70);
        w_u16(actor_address + 0x5BC, (uint32)-33);
        w_u16(actor_address + 0x5BE, (uint32)-70);
        w_u16(actor_address + 0x5C4, (uint32)-75);
        w_u16(actor_address + 0x5CC, (uint32)-33);
        q = 50 * (phase - 86) / 11;
        w_u16(actor_address + 0x5C6, q - 70);
        w_u16(actor_address + 0x5CE, q - 70);
    }
    else if (phase >= 98 && phase <= 103)
        w_u8(actor_address + 0xA5AD, 6);
    else if ((phase >= 104 && phase <= 106) || (phase >= 109 && phase <= 111) || (phase >= 121 && phase <= 123))
    {
        w_u16(packets + 0x378, (uint32)-75);
        w_u16(packets + 0x380, (uint32)-33);
        w_u16(packets + 0x388, (uint32)-75);
        w_u16(packets + 0x390, (uint32)-33);
        if (phase <= 106)
        {
            q = 10 * (phase - 103) / 3;
            y = -69;
        }
        else if (phase <= 111)
        {
            q = 10 * (phase - 108) / 3;
            y = -59;
        }
        else
        {
            q = 10 * (phase - 120) / 3;
            y = -49;
        }
        w_u16(packets + 0x38A, q + y + 9);
        w_u16(packets + 0x392, q + y + 9);
        w_u16(packets + 0x37A, q + y);
        w_u16(packets + 0x382, q + y);
        if (phase == 106 || phase == 111 || phase == 123)
            sound = 105;
    }
    else if (phase >= 132 && phase <= 146)
    {
        w_u8(actor_address + 0xA5AD, (phase & 1) ? 6 : 0);
        if (phase == 132)
            sound = 105;
    }
    else if (phase == 147)
    {
        w_u8(actor_address + 0xA5A9, 9);
        w_u8(actor_address + 0xA5AB, 0);
        w_u8(actor_address + 0xA5AD, 0);
        w_u8(actor_address + 0xA5B8, 12);
        w_u8(actor_address + 0xA5B9, 12);
        w_u8(actor_address + 0xA5BA, 12);
        w_u8(actor_address + 0xA5BB, 12);
        texture = brf_find_graph_texture(actor_address, 19399);
        write_injection_texture_uv(packets + 0x528, texture, 0, 1, 0, 0);
        texture = brf_find_graph_texture(actor_address, 19400);
        write_injection_texture_uv(packets + 0x550, texture, 0, 1, 0, 0);
        texture = brf_find_graph_texture(actor_address, 19401);
        write_injection_texture_uv(packets + 0x578, texture, 1, 0, 0, 0);
        texture = brf_find_graph_texture(actor_address, 19402);
        x = r_s16(packets + 0x2D8);
        y = r_s16(packets + 0x2DA);
        palette = write_injection_texture_uv(packets + 0x5A0, texture, 1, 0, 1, 1);
        w_u16(packets + 0x530, (uint32)-160);
        w_u16(packets + 0x540, (uint32)-160);
        w_u16(packets + 0x532, y + 4);
        w_u16(packets + 0x53A, y + 4);
        w_u16(packets + 0x55A, y + 4);
        w_u16(packets + 0x562, y + 4);
        w_u16(packets + 0x538, x);
        w_u16(packets + 0x542, y + 5);
        w_u16(packets + 0x548, x);
        w_u16(packets + 0x54A, y + 5);
        w_u16(packets + 0x558, x + 8);
        w_u16(packets + 0x560, 160);
        w_u16(packets + 0x568, x + 8);
        w_u16(packets + 0x56A, y + 5);
        w_u16(packets + 0x570, 160);
        w_u16(packets + 0x5AE, palette);
        w_u16(packets + 0x572, y + 5);
        w_u16(packets + 0x582, (uint32)-112);
        w_u16(packets + 0x58A, (uint32)-112);
        w_u16(packets + 0x592, y);
        w_u16(packets + 0x59A, y);
        w_u16(packets + 0x5AA, y + 8);
        w_u16(packets + 0x5B2, y + 8);
        w_u16(packets + 0x580, x + 4);
        w_u16(packets + 0x588, x + 8);
        w_u16(packets + 0x590, x + 4);
        w_u16(packets + 0x598, x + 8);
        w_u16(packets + 0x5A8, x + 4);
        w_u16(packets + 0x5B0, x + 8);
        w_u16(packets + 0x5B8, x + 4);
        w_u16(packets + 0x5BA, 112);
        w_u16(packets + 0x5C0, x + 8);
        w_u16(packets + 0x5C2, 112);
    }
    else if (phase >= 152 && phase <= 180)
    {
        w_u16(packets + 0x530, (uint32)-160);
        w_u16(packets + 0x540, (uint32)-160);
        w_u16(packets + 0x560, 160);
        w_u16(packets + 0x570, 160);
        q = 46 * (phase - 151) / 29;
        w_u16(packets + 0x2D8, q);
        w_u16(packets + 0x2E8, q);
        x = r_s16(packets + 0x2D8);
        w_u16(packets + 0x2E0, q + 8);
        w_u16(packets + 0x2F0, q + 8);
        w_u16(packets + 0x538, x);
        w_u16(packets + 0x548, x);
        w_u16(packets + 0x558, x + 8);
        w_u16(packets + 0x568, x + 8);
        w_u16(packets + 0x588, x + 8);
        w_u16(packets + 0x598, x + 8);
        q = -4 - 83 * (phase - 151) / 29;
        w_u16(packets + 0x2DA, q);
        w_u16(packets + 0x2E2, q);
        y = r_s16(packets + 0x2DA);
        w_u16(packets + 0x582, (uint32)-112);
        w_u16(packets + 0x58A, (uint32)-112);
        w_u16(packets + 0x2EA, q + 8);
        w_u16(packets + 0x2F2, q + 8);
        w_u16(packets + 0x532, y + 4);
        w_u16(packets + 0x53A, y + 4);
        w_u16(packets + 0x55A, y + 4);
        w_u16(packets + 0x562, y + 4);
        w_u16(packets + 0x542, y + 5);
        w_u16(packets + 0x54A, y + 5);
        w_u16(packets + 0x56A, y + 5);
        w_u16(packets + 0x572, y + 5);
        w_u16(packets + 0x580, x + 4);
        w_u16(packets + 0x590, x + 4);
        w_u16(packets + 0x592, y);
        w_u16(packets + 0x59A, y);
        w_u16(packets + 0x5AA, y + 8);
        w_u16(packets + 0x5B2, y + 8);
        w_u16(packets + 0x5A8, x + 4);
        w_u16(packets + 0x5B0, x + 4);
        w_u16(packets + 0x5B8, x + 4);
        w_u16(packets + 0x5BA, 112);
        w_u16(packets + 0x5C0, x + 8);
        w_u16(packets + 0x5C2, 112);
    }
    else if (phase >= 201 && phase <= 207)
    {
        w_u8(actor_address + 0xA5AC, (phase & 1) ? 10 : 0);
        if (phase == 201)
            sound = 189;
    }
    else if (phase == 208)
    {
        w_u8(actor_address + 0xA5A9, 0);
        w_u8(actor_address + 0xA5AC, 0);
    }
    else if (phase >= 209 && phase <= 219)
    {
        w_u8(actor_address + 0xA5B2, 11);
        w_u16(packets + 0x442, (uint32)-86);
        w_u16(packets + 0x44A, (uint32)-86);
        x = (124 * (phase - 208) / 11) / 2;
        y = 94 * (phase - 208) / 11;
        w_u16(packets + 0x440, 47 - x);
        w_u16(packets + 0x450, 47 - x);
        w_u16(packets + 0x448, 47 + x);
        w_u16(packets + 0x458, 47 + x);
        w_u16(packets + 0x452, y - 86);
        w_u16(packets + 0x45A, y - 86);
        if (phase == 209)
            sound = 187;
        if (phase == 218)
            w_u8(actor_address + 0xA5AF, 5);
    }
    else if (phase >= 220 && phase <= 227)
    {
        w_u8(actor_address + 0xA5AA, 10);
        w_u16(packets + 0x302, 8);
        w_u16(packets + 0x30A, 8);
        w_u16(packets + 0x300, (uint32)-15);
        w_u16(packets + 0x308, 109);
        w_u16(packets + 0x310, (uint32)-15);
        w_u16(packets + 0x312, 3 * (phase - 218) + 8);
        w_u16(packets + 0x318, 109);
        w_u16(packets + 0x31A, 3 * (phase - 218) + 8);
    }
    else if (phase >= 452 && phase <= 460)
    {
        w_u16(packets + 0x300, (uint32)-15);
        w_u16(packets + 0x310, (uint32)-15);
        w_u16(packets + 0x302, 8);
        w_u16(packets + 0x30A, 8);
        q = 35 - 3 * (phase - 451);
        w_u16(packets + 0x308, 109);
        w_u16(packets + 0x312, q);
        w_u16(packets + 0x318, 109);
        w_u16(packets + 0x31A, q);
    }
    else if (phase >= 461 && phase <= 507)
        w_u8(actor_address + 0xA5AA, 0);
    else if (phase >= 508 && phase <= 510)
    {
        q = 3 * (phase - 507);
        w_u16(packets + 0x3C8, 88 - q);
        w_u16(packets + 0x3D8, 88 - q);
        w_u16(packets + 0x3CA, (uint32)-13);
        w_u16(packets + 0x3D0, 96 - q);
        w_u16(packets + 0x3D2, (uint32)-13);
        w_u16(packets + 0x3DA, (uint32)-5);
        w_u16(packets + 0x3E0, 96 - q);
        w_u16(packets + 0x3E2, (uint32)-5);
    }
    else if (phase >= 511 && phase <= 514)
    {
        q = 9 * (phase - 510) / 4;
        w_u16(packets + 0x3CA, q - 13);
        w_u16(packets + 0x3D2, q - 13);
        w_u16(packets + 0x3DA, q - 5);
        w_u16(packets + 0x3E2, q - 5);
        w_u16(packets + 0x3C8, 79);
        w_u16(packets + 0x3D0, 87);
        w_u16(packets + 0x3D8, 79);
        w_u16(packets + 0x3E0, 87);
        if (phase == 514)
            sound = 189;
    }
    else if (phase >= 518 && phase <= 521)
    {
        w_u8(actor_address + 0xA5AB, 7);
        x = 11 * (phase - 517);
        y = 50 * (phase - 517) / 4;
        w_u16(packets + 0x328, 87 - x);
        w_u16(packets + 0x338, 87 - x);
        w_u16(packets + 0x33A, y - 5);
        w_u16(packets + 0x342, y - 5);
        w_u16(packets + 0x32A, (uint32)-5);
        w_u16(packets + 0x330, 87);
        w_u16(packets + 0x332, (uint32)-5);
        w_u16(packets + 0x340, 87);
        if (phase == 518)
            sound = 32;
    }
    else if (phase >= 525 && phase <= 529)
    {
        if (phase == 525)
        {
            texture = brf_find_graph_texture(actor_address, 26514);
            write_injection_texture_uv(packets + 0x3C0, texture, 0, 1, 0, 0);
        }
        w_u16(packets + 0x3CA, (uint32)-4);
        w_u16(packets + 0x3D2, (uint32)-4);
        w_u16(packets + 0x3D0, 87);
        w_u16(packets + 0x3DA, 4);
        w_u16(packets + 0x3E0, 87);
        w_u16(packets + 0x3E2, 4);
        q = 34 * (phase - 524) / 5;
        w_u16(packets + 0x3C8, 79 - q);
        w_u16(packets + 0x3D8, 79 - q);
    }
    else if ((phase >= 530 && phase <= 532) || (phase >= 535 && phase <= 537) || (phase >= 540 && phase <= 542))
    {
        w_u16(packets + 0x3C8, 45);
        w_u16(packets + 0x3D0, 87);
        w_u16(packets + 0x3D8, 45);
        w_u16(packets + 0x3E0, 87);
        if (phase <= 532)
        {
            q = 10 * (phase - 529) / 3;
            y = -4;
        }
        else if (phase <= 537)
        {
            q = 10 * (phase - 534) / 3;
            y = 6;
        }
        else
        {
            q = 10 * (phase - 539) / 3;
            y = 16;
        }
        w_u16(packets + 0x3CA, q + y);
        w_u16(packets + 0x3D2, q + y);
        w_u16(packets + 0x3DA, q + y + 8);
        w_u16(packets + 0x3E2, q + y + 8);
        if (phase == 532 || phase == 537 || phase == 542)
            sound = 105;
    }
    else if (phase >= 555 && phase <= 565)
    {
        w_u8(actor_address + 0xA5AF, (phase & 1) ? 0 : 5);
        if (phase == 555)
            sound = 105;
    }
    else if (phase == 566)
    {
        w_u8(actor_address + 0xA5AF, 5);
        texture = brf_find_graph_texture(actor_address, 26514);
        palette = write_injection_texture_uv(packets + 0x3C0, texture, 1, 1, 2, 1);
        w_u16(packets + 0x3CA, (uint32)-4);
        w_u16(packets + 0x3D2, (uint32)-4);
        w_u16(packets + 0x3C8, 79);
        w_u16(packets + 0x3D0, 87);
        w_u16(packets + 0x3D8, 79);
        w_u16(packets + 0x3DA, 4);
        w_u16(packets + 0x3E0, 87);
        w_u16(packets + 0x3E2, 4);
        w_u16(packets + 0x3CE, palette);
    }
    else if (phase >= 567 && phase <= 570)
    {
        x = 44 - 11 * (phase - 566);
        y = 45 - 50 * (phase - 566) / 4;
        w_u16(packets + 0x328, 87 - x);
        w_u16(packets + 0x338, 87 - x);
        w_u16(packets + 0x32A, (uint32)-5);
        w_u16(packets + 0x330, 87);
        w_u16(packets + 0x332, (uint32)-5);
        w_u16(packets + 0x33A, y);
        w_u16(packets + 0x340, 87);
        w_u16(packets + 0x342, y);
    }
    else if (phase >= 571 && phase <= 578)
        w_u8(actor_address + 0xA5AB, 0);
    else if ((phase >= 579 && phase <= 625) || (phase >= 683 && phase <= 694) || (phase >= 714 && phase <= 729))
    {
        if (phase <= 625)
            table = 0x800C7868 + (uint32)(phase - 579) * 4;
        else if (phase <= 694)
            table = 0x800C7928 + (uint32)(phase - 683) * 4;
        else
            table = 0x800C7958 + (uint32)(phase - 714) * 4;
        x = r_s16(table);
        y = r_s16(table + 2);
        position_injection_crosshair(packets, x, y);
    }
    else if (phase >= 626 && phase <= 637)
    {
        w_u8(actor_address + 0xA5AF, (phase & 1) ? 5 : 0);
        if (phase == 626)
            sound = 189;
    }
    else if (phase >= 638 && phase <= 654)
    {
        w_u8(actor_address + 0xA5B1, 10);
        w_u8(actor_address + 0xA5AF, 0);
        w_u16(packets + 0x420, 15);
        w_u16(packets + 0x430, 15);
        w_u16(packets + 0x41A, (uint32)-55);
        w_u16(packets + 0x422, (uint32)-55);
        x = 124 * (phase - 637) / 17;
        y = 94 * (phase - 637) / 17;
        w_u16(packets + 0x418, 15 - x);
        w_u16(packets + 0x428, 15 - x);
        w_u16(packets + 0x42A, y - 55);
        w_u16(packets + 0x432, y - 55);
        if (phase == 638)
            sound = 187;
    }
    else if (phase >= 655 && phase <= 682)
    {
        w_u8(actor_address + 0xA5AF, 5);
        w_u16(packets + 0x3CA, 19);
        w_u16(packets + 0x3D2, 19);
        w_u16(packets + 0x3C8, (uint32)-6);
        w_u16(packets + 0x3D0, 2);
        w_u16(packets + 0x3D8, (uint32)-6);
        w_u16(packets + 0x3DA, 27);
        w_u16(packets + 0x3E0, 2);
        w_u16(packets + 0x3E2, 27);
    }
    else if (phase >= 740 && phase <= 752)
    {
        w_u8(actor_address + 0xA5AF, (phase & 1) ? 5 : 0);
        if (phase == 740)
            sound = 189;
    }
    else if (phase >= 761 && phase <= 779)
    {
        w_u8(actor_address + 0xA5B0, 9);
        w_u16(packets + 0x3F2, (uint32)-35);
        w_u16(packets + 0x3FA, (uint32)-35);
        w_u16(packets + 0x3F0, (uint32)-5);
        w_u16(packets + 0x400, (uint32)-5);
        x = 124 * (phase - 760) / 19;
        y = 94 * (phase - 760) / 19;
        w_u16(packets + 0x402, y - 35);
        w_u16(packets + 0x40A, y - 35);
        w_u16(packets + 0x3F8, x - 5);
        w_u16(packets + 0x408, x - 5);
        if (phase == 761)
            sound = 187;
    }
    if (sound)
        function_8003483c(0, 63, sound);
    next = r_u32(actor_address + 0xAD30) + 1;
    w_u32(actor_address + 0xAD30, next);
    return next;
}

uint32 brf_update_graph(uint32 actor_address)
{
    uint32 selection;
    uint32 target;

    FUNCTION_MARKER(0x800E342C, "brf");
    brf_advance_graph_timeline(actor_address);
    brf_check_graph_skip(actor_address);
    brf_copy_graph_packets(actor_address);
    selection = r_u32(actor_address + 0xA588);
    target = r_u32(0x800C5C98 + selection * 4);
    psx_dispatch_guest_call(target, 1, actor_address, 0, 0);
    return brf_update_graph_effects(actor_address);
}

uint32 brf_start_choice(uint32 actor_address, uint32 selection, uint32 next_state)
{
    uint32 stream;
    uint32 previous_state;

    FUNCTION_MARKER(0x800C89FC, "brf");
    function_8003483c(0, 63, 183);
    brf_prepare_choice_stream(actor_address);
    stream = r_u32(actor_address + selection * 4 + 0x730);
    function_8003a10c(stream, 0x40000000);
    previous_state = r_u32(actor_address + 0x70);
    w_u32(actor_address + 0x70, next_state);
    w_u32(actor_address + 0xD0, 0);
    w_u32(actor_address + 0xCC, selection);
    w_u32(actor_address + 0x74, previous_state);
    return function_80034b24(0x01FFFF0B, 0);
}

uint32 brf_start_menu_transition(uint32 actor_address, uint32 mode, uint32 next_state, uint32 direction)
{
    uint32 previous_state;

    FUNCTION_MARKER(0x800C90C8, "brf");
    previous_state = r_u32(actor_address + 0x70);
    w_u32(actor_address + 0xFD4, mode);
    w_u32(actor_address + 0xFDC, next_state);
    w_u32(actor_address + 0x70, next_state);
    w_u32(actor_address + 0xD0, 0);
    w_u32(actor_address + 0xFE0, direction);
    w_u32(actor_address + 0xFD8, previous_state);
    return function_8003483c(0, 63, 31);
}

void brf_hide_primary_choices(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CAA28, "brf");
    brf_clear_display_bytes(actor_address);
}

uint32 brf_show_primary_choices(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CAA48, "brf");
    return brf_enable_display_bytes(actor_address);
}

void brf_hide_tertiary_choices(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CAA68, "brf");
    brf_clear_tertiary_display_bytes(actor_address);
}

uint32 brf_show_tertiary_choices(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CAA88, "brf");
    return brf_enable_tertiary_display_bytes(actor_address);
}

uint32 brf_select_secondary_choices(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CAAA8, "brf");
    brf_clear_display_bytes(actor_address);
    return brf_enable_secondary_display_bytes(actor_address);
}

uint32 brf_select_primary_choices(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CAAD8, "brf");
    brf_clear_secondary_display_bytes(actor_address);
    return brf_enable_display_bytes(actor_address);
}

uint32 brf_select_tertiary_choices(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CAB08, "brf");
    brf_clear_secondary_display_bytes(actor_address);
    return brf_enable_tertiary_display_bytes(actor_address);
}

uint32 brf_return_to_secondary_choices(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CAB38, "brf");
    brf_clear_tertiary_display_bytes(actor_address);
    return brf_enable_secondary_display_bytes(actor_address);
}

uint32 brf_exit_menu(uint32 actor_address)
{
    uint32 can_exit;
    uint32 missing;
    uint32 index;
    uint32 result;

    FUNCTION_MARKER(0x800CAB68, "brf");
    can_exit = r_u32(actor_address + 0xD4);
    w_u32(actor_address + 0x70, 8);
    if (!can_exit)
        return brf_start_choice(actor_address, 17, 31);
    if (r_u32(actor_address + 0x7C) == 0)
    {
        missing = 0;
        for (index = 0; index < 16; ++index)
        {
            if (r_u32(actor_address + 0x80 + index * 4) == 0)
                missing = 1;
        }
        if (!missing)
            return brf_start_choice(actor_address, 18, 34);
    }
    w_u32(actor_address + 0x70, 29);
    function_8003483c(0, 63, 33);
    result = (uint32)brf_clear_status_bytes(actor_address);
    w_u32(actor_address + 0xD0, 0);
    return result;
}

uint32 brf_position_menu_frame(uint32 actor_address, uint32 x, uint32 y, uint32 width, uint32 height, uint32 color, uint32 mode)
{
    /* Native carrier indices for the nine ordered quad writes */
    static const uint8 corners[9][8] = {
        { 0, 1, 2, 1, 0, 3, 2, 3 },
        { 4, 1, 5, 1, 4, 3, 5, 3 },
        { 0, 6, 2, 6, 0, 7, 2, 7 },
        { 4, 6, 5, 6, 4, 7, 5, 7 },
        { 2, 1, 4, 1, 2, 3, 4, 3 },
        { 2, 6, 4, 6, 2, 7, 4, 7 },
        { 0, 3, 2, 3, 0, 6, 2, 6 },
        { 4, 3, 5, 3, 4, 6, 5, 6 },
        { 2, 3, 4, 3, 2, 6, 4, 6 }
    };
    static const uint8 offsets[8] = { 8, 10, 16, 18, 24, 26, 32, 34 };
    uint32 coordinate[8];
    uint32 packets;
    uint32 packet;
    uint32 index;
    uint32 vertex;
    uint32 result;

    FUNCTION_MARKER(0x800C8A88, "brf");
    packets = actor_address + 0xE60;
    packet = packets;
    for (index = 0; index < 9; ++index)
    {
        w_u8(actor_address + 0x58 + index, 2);
        w_u8(packet + 4, color);
        w_u8(packet + 5, color);
        w_u8(packet + 6, color);
        packet += 40;
    }
    if (mode == 0)
    {
        coordinate[0] = x - 8;
        coordinate[1] = y - 8;
        coordinate[2] = x;
        coordinate[3] = y;
        coordinate[4] = x + width;
        coordinate[5] = x + width + 8;
        coordinate[6] = y + height;
        coordinate[7] = y + height + 8;
        result = y + height;
        w_u16(packets + 0x30, coordinate[4]);
        w_u16(packets + 0x5A, coordinate[6]);
        w_u16(packets + 0x62, coordinate[6]);
    }
    else if (mode == 1)
    {
        coordinate[0] = x - 6;
        coordinate[1] = y - 6;
        coordinate[2] = x + 2;
        coordinate[3] = y + 2;
        coordinate[4] = x + width - 2;
        coordinate[5] = x + width + 6;
        coordinate[6] = y + height - 2;
        coordinate[7] = y + height + 6;
        result = y + height + 6;
    }
    else if (mode == 2)
    {
        coordinate[0] = x - 4;
        coordinate[1] = y - 4;
        coordinate[2] = x + 4;
        coordinate[3] = y + 4;
        coordinate[4] = x + width - 4;
        coordinate[5] = x + width + 4;
        coordinate[6] = y + height - 4;
        coordinate[7] = y + height + 4;
        result = y + height + 4;
    }
    else
        return 2;
    for (index = 0; index < 9; ++index)
    {
        for (vertex = 0; vertex < 8; ++vertex)
        {
            if (mode == 0 && ((index == 1 && vertex == 0) || (index == 2 && (vertex == 1 || vertex == 3))))
                continue;
            w_u16(packets + index * 40 + offsets[vertex], coordinate[corners[index][vertex]]);
        }
    }
    return result;
}

uint32 brf_process_primary_texture_archive(uint32 actor_address)
{
    uint32 cursor;
    uint32 count;
    uint32 name;
    uint32 value;
    uint32 bytes;
    uint32 hash;

    FUNCTION_MARKER(0x800C858C, "brf");
    cursor = r_u32(actor_address + 0xE4);
    count = r_u32(cursor);
    cursor += 4;
    do
    {
        value = r_u8(cursor);
        ++cursor;
        name = actor_address + 0xE9;
        w_u8(actor_address + 0xE8, value);
        if (value)
        {
            do
            {
                value = r_u8(cursor);
                ++cursor;
                w_u8(name, value);
                ++name;
            } while (value);
        }
        cursor += (4 - (cursor & 3)) & 3;
        bytes = r_u32(cursor);
        cursor += 4;
        hash = string_code(actor_address + 0xE8);
        brf_process_primary_texture(actor_address, cursor, hash);
        --count;
        cursor += bytes + 1;
    } while ((sint32)count > 0);
    return diagnostic_print(0x800E69F0);
}

uint32 brf_process_secondary_texture_archive(uint32 actor_address)
{
    uint32 cursor;
    uint32 count;
    uint32 name;
    uint32 value;
    uint32 bytes;
    uint32 hash;

    FUNCTION_MARKER(0x800C8654, "brf");
    cursor = r_u32(actor_address + 0xE4);
    count = r_u32(cursor);
    cursor += 4;
    do
    {
        value = r_u8(cursor);
        ++cursor;
        name = actor_address + 0xE9;
        w_u8(actor_address + 0xE8, value);
        if (value)
        {
            do
            {
                value = r_u8(cursor);
                ++cursor;
                w_u8(name, value);
                ++name;
            } while (value);
        }
        cursor += (4 - (cursor & 3)) & 3;
        bytes = r_u32(cursor);
        cursor += 4;
        hash = string_code(actor_address + 0xE8);
        brf_process_secondary_texture(actor_address, cursor, hash);
        --count;
        cursor += bytes + 1;
    } while ((sint32)count > 0);
    return diagnostic_print(0x800E6A14);
}

uint32 brf_reload_primary_textures(uint32 actor_address, uint32 selection)
{
    FUNCTION_MARKER(0x800C875C, "brf");
    brf_load_primary_texture_archive(actor_address, selection);
    return brf_process_primary_texture_archive(actor_address);
}

uint32 brf_reload_secondary_textures(uint32 actor_address, uint32 selection)
{
    FUNCTION_MARKER(0x800C878C, "brf");
    brf_load_secondary_texture_archive(actor_address, selection);
    return brf_process_secondary_texture_archive(actor_address);
}

uint32 brf_reload_menu_textures(uint32 actor_address)
{
    uint32 entry;
    uint32 word;
    sint32 mode;
    uint32 selection;

    FUNCTION_MARKER(0x800C87BC, "brf");
    entry = 0x800C5B74 + r_u32(actor_address + 0x70) * 4;
    word = r_u32(entry);
    mode = (sint16)(uint16)word;
    selection = (uint32)(sint16)(uint16)(word >> 16);
    if (mode == 0)
        return brf_reload_primary_textures(actor_address, selection);
    if (mode == 1)
    {
        brf_reload_primary_textures(actor_address, selection);
        return brf_reload_secondary_textures(actor_address, selection);
    }
    return 1;
}

uint32 brf_reload_choice_textures(uint32 actor_address, uint32 mode, uint32 selection)
{
    FUNCTION_MARKER(0x800C8858, "brf");
    if (mode == 0)
        return brf_reload_primary_textures(actor_address, selection);
    if (mode == 1)
    {
        brf_reload_primary_textures(actor_address, selection);
        return brf_reload_secondary_textures(actor_address, selection);
    }
    return 1;
}

uint32 brf_prepare_choice_stream(uint32 actor_address)
{
    uint32 state;
    uint32 missing;
    uint32 index;

    FUNCTION_MARKER(0x800C88BC, "brf");
    w_u32(0x800AE0A8, r_u32(0x800AE0A8) | 1);
    function_80018bac();
    function_80014ca8();
    brf_clear_two_word_arrays(actor_address);
    state = r_u32(actor_address + 0x70);
    if (state == 0 || state == 4)
        brf_reload_choice_textures(actor_address, 1, 16);
    else if (state == 8)
    {
        if (r_u32(actor_address + 0xD4) == 0)
            brf_reload_choice_textures(actor_address, 1, 17);
        else
        {
            missing = 0;
            for (index = 0; index < 16; ++index)
            {
                if (r_u32(actor_address + 0x80 + index * 4) == 0)
                    missing = 1;
            }
            if (!missing)
                brf_reload_choice_textures(actor_address, 0, 18);
        }
    }
    else
        brf_reload_menu_textures(actor_address);
    function_80014ca8();
    w_u32(0x800AE0A8, r_u32(0x800AE0A8) & 0xFFFFFFFE);
    return function_80018c28();
}

/* Native division preserving the original explicit BREAK paths */
static uint32 divide_menu_interpolation(uint32 product, sint32 denominator)
{
    if (denominator == 0)
        xport_mips_break(7);
    if (denominator == -1 && product == 0x80000000)
        xport_mips_break(6);
    return (uint32)((sint64)(sint32)product / denominator);
}

uint32 brf_animate_menu_transition(uint32 actor_address)
{
    uint32 previous;
    uint32 incoming;
    uint32 old_x;
    uint32 new_x;
    uint32 old_y;
    uint32 new_y;
    uint32 old_width;
    uint32 new_width;
    uint32 old_height;
    uint32 new_height;
    uint32 phase;
    uint32 x;
    uint32 y;
    uint32 width;
    uint32 height;
    uint32 product;
    uint32 step;
    uint32 mode;
    sint32 denominator;
    sint32 counter;
    sint32 limit;

    FUNCTION_MARKER(0x800CA4C4, "brf");
    previous = actor_address + r_u32(actor_address + 0xFD8) * 40 + 0x780;
    incoming = r_u32(actor_address + 0xFDC);
    old_x = (uint32)r_s16(previous + 8);
    incoming = actor_address + incoming * 40 + 0x780;
    new_x = (uint32)r_s16(incoming + 8);
    phase = r_u32(actor_address + 0xD0);
    product = (new_x - old_x) * phase;
    denominator = r_s32(actor_address + 0xFE0);
    step = divide_menu_interpolation(product, denominator);
    x = old_x + step;
    old_y = (uint32)r_s16(previous + 0x0A);
    new_y = (uint32)r_s16(incoming + 0x0A);
    step = divide_menu_interpolation((new_y - old_y) * phase, denominator);
    y = old_y + step;
    new_width = (uint32)r_s16(incoming + 0x20) - new_x;
    old_width = (uint32)r_s16(previous + 0x20) - old_x;
    step = divide_menu_interpolation((new_width - old_width) * phase, denominator);
    width = old_width + step;
    new_height = (uint32)r_s16(incoming + 0x22) - new_y;
    old_height = (uint32)r_s16(previous + 0x22) - old_y;
    step = divide_menu_interpolation((new_height - old_height) * phase, denominator);
    height = old_height + step;
    mode = r_u32(actor_address + 0xFD4);
    switch (mode)
    {
    case 1:
    case 3:
    case 9:
        counter = r_s32(actor_address + 0xD0);
        limit = r_s32(actor_address + 0xFE0);
        if (limit < counter)
        {
            w_u32(actor_address + 0xFD4, 0);
            w_u32(actor_address + 0xD0, 0);
            return 1;
        }
        if (mode != 1)
        {
            x = new_x;
            width = new_width;
        }
        return brf_position_menu_frame(actor_address, x, y, width, height, 128, 1);
    case 2:
    case 8:
        brf_position_menu_frame(actor_address, x, old_y, width, old_height, 128, 1);
        counter = r_s32(actor_address + 0xD0);
        limit = r_s32(actor_address + 0xFE0);
        if (counter < limit)
            return mode == 2 ? 3 : 9;
        w_u32(actor_address + 0xFD4, mode == 2 ? 3 : 9);
        w_u32(actor_address + 0xD0, 0);
        w_u32(actor_address + 0xFE0, mode == 2 ? 3 : 2);
        return mode == 2 ? 3 : 2;
    case 4:
    case 6:
        brf_position_menu_frame(actor_address, old_x, y, old_width, height, 128, 1);
        counter = r_s32(actor_address + 0xD0);
        limit = r_s32(actor_address + 0xFE0);
        if (counter < limit)
            return mode == 4 ? 5 : 7;
        w_u32(actor_address + 0xFD4, mode == 4 ? 5 : 7);
        w_u32(actor_address + 0xD0, 0);
        w_u32(actor_address + 0xFE0, mode == 4 ? 3 : 1);
        return mode == 4 ? 3 : 7;
    case 5:
    case 7:
        counter = r_s32(actor_address + 0xD0);
        limit = r_s32(actor_address + 0xFE0);
        if (limit < counter)
        {
            w_u32(actor_address + 0xFD4, 0);
            w_u32(actor_address + 0xD0, 0);
            return 1;
        }
        return brf_position_menu_frame(actor_address, x, new_y, width, new_height, 128, 1);
    default:
        return 0;
    }
}

uint32 brf_update_menu(uint32 actor_address)
{
    uint32 result;

    FUNCTION_MARKER(0x800CC068, "brf");
    if (r_u32(0x800AE0A8) == 8)
        return 8;
    brf_update_menu_state(actor_address);
    brf_copy_render_packets(actor_address);
    result = r_u32(actor_address + 0xD0) + 1;
    w_u32(actor_address + 0xD0, result);
    return result;
}

void brf_update_menu_state(uint32 actor_address)
{
    sint32 saved_frame;
    sint32 frame;
    sint32 deadline;
    sint32 denominator;
    uint32 state;
    uint32 buttons;
    uint32 packets;
    uint32 mode;
    uint32 next_state;
    uint32 selection;
    uint32 previous;
    uint32 offset;
    uint32 color;
    uint32 red;
    uint32 green;
    uint32 blue;
    uint32 factor;
    uint32 packet;
    uint32 index;
    uint32 child;
    uint32 procedure;
    uint32 settings[2];
    uint32 primary[8];
    uint32 secondary[8];
    uint32 destroy_children;

    FUNCTION_MARKER(0x800CAC2C, "brf");
    saved_frame = r_s32(actor_address + 0xD0);
    state = r_u32(actor_address + 0x70);
    buttons = r_u16(r_u32(actor_address + 0x28) + 2);
    packets = actor_address + 0x780;
    if (state >= 4 && state <= 24)
    {
        if (r_u32(actor_address + 0xFD4))
        {
            brf_animate_menu_transition(actor_address);
            return;
        }
        if (state >= 9 && (buttons & 0x8000))
        {
            next_state = state <= 10 ? 5 : (state <= 15 ? 6 : 7);
            brf_start_menu_transition(actor_address, 4, next_state, 3);
            w_u32(actor_address + (state <= 10 ? 0x64 : (state <= 15 ? 0x68 : 0x6C)), state);
            return;
        }
        switch (state)
        {
        case 4:
            if (buttons & 0x4000)
            {
                brf_start_menu_transition(actor_address, 1, 5, 1);
                brf_show_primary_choices(actor_address);
                return;
            }
            selection = 16;
            goto select_or_exit;
        case 5:
        case 6:
        case 7:
            if (buttons & 0x2000)
            {
                selection = r_u32(actor_address + (state == 5 ? 0x64 : (state == 6 ? 0x68 : 0x6C)));
                brf_start_menu_transition(actor_address, 2, selection, 3);
                return;
            }
            if (buttons & 0x1000)
            {
                brf_start_menu_transition(actor_address, 1, state - 1, 1);
                if (state == 5)
                    brf_hide_primary_choices(actor_address);
                else if (state == 6)
                    brf_select_primary_choices(actor_address);
                else
                    brf_return_to_secondary_choices(actor_address);
                return;
            }
            if (buttons & 0x4000)
            {
                brf_start_menu_transition(actor_address, 1, state + 1, state == 7 ? 3 : 1);
                if (state == 5)
                    brf_select_secondary_choices(actor_address);
                else if (state == 6)
                    brf_select_tertiary_choices(actor_address);
                else
                    brf_hide_tertiary_choices(actor_address);
                return;
            }
            goto cancel_only;
        case 8:
            if (buttons & 0x1000)
            {
                brf_start_menu_transition(actor_address, 1, 7, 3);
                brf_show_tertiary_choices(actor_address);
                return;
            }
            if (buttons & 0x60)
                brf_exit_menu(actor_address);
            return;
        case 9:
            if (buttons & 0x4000)
            {
                if (r_u32(actor_address + 0x80) == 1)
                    brf_start_menu_transition(actor_address, 6, 10, 2);
                return;
            }
            break;
        case 10:
            if (buttons & 0x1000)
            {
                mode = 8; next_state = 9;
                goto transition_one;
            }
            break;
        case 11:
            if (buttons & 0x4000)
            {
                mode = r_u32(actor_address + 0x88) == 1 ? 6 : 1;
                next_state = mode == 6 ? 12 : 13;
                goto transition_two;
            }
            break;
        case 12:
            if (buttons & 0x1000)
            {
                mode = 8; next_state = 11;
                goto transition_one;
            }
            if (buttons & 0x4000)
            {
                mode = 8; next_state = 13;
                goto transition_one;
            }
            break;
        case 13:
            if (buttons & 0x1000)
            {
                mode = r_u32(actor_address + 0x88) == 1 ? 6 : 1;
                next_state = mode == 6 ? 12 : 11;
                goto transition_two;
            }
            if (buttons & 0x4000)
            {
                mode = r_u32(actor_address + 0x90) == 1 ? 6 : 1;
                next_state = mode == 6 ? 14 : 15;
                goto transition_two;
            }
            break;
        case 14:
            if (buttons & 0x1000)
            {
                mode = 8; next_state = 13;
                goto transition_one;
            }
            if (buttons & 0x4000)
            {
                mode = 8; next_state = 15;
                goto transition_one;
            }
            break;
        case 15:
            if (buttons & 0x1000)
            {
                mode = r_u32(actor_address + 0x90) == 1 ? 6 : 1;
                next_state = mode == 6 ? 14 : 13;
                goto transition_one;
            }
            break;
        case 16:
            if (buttons & 0x4000)
            {
                mode = 1; next_state = 17;
                goto transition_one;
            }
            break;
        case 17:
            if (buttons & 0x1000)
            {
                mode = 1; next_state = 16;
                goto transition_one;
            }
            if (buttons & 0x4000)
            {
                mode = 1; next_state = 20;
                goto transition_one;
            }
            break;
        case 18:
            if (buttons & 0x1000)
            {
                mode = 1; next_state = 20;
                goto transition_two;
            }
            if (buttons & 0x4000)
            {
                mode = r_u32(actor_address + 0xA4) == 1 ? 6 : 1;
                next_state = mode == 6 ? 19 : 21;
                goto transition_two;
            }
            break;
        case 19:
            if (buttons & 0x1000)
            {
                mode = 8; next_state = 18;
                goto transition_two;
            }
            if (buttons & 0x4000)
            {
                mode = 8; next_state = 21;
                goto transition_two;
            }
            break;
        case 20:
            if (buttons & 0x1000)
            {
                mode = 1; next_state = 17;
                goto transition_one;
            }
            if (buttons & 0x4000)
            {
                mode = 1; next_state = 18;
                goto transition_one;
            }
            break;
        case 21:
            if (buttons & 0x1000)
            {
                mode = r_u32(actor_address + 0xA4) == 1 ? 8 : 1;
                next_state = mode == 8 ? 19 : 18;
                goto transition_two;
            }
            if (buttons & 0x4000)
            {
                mode = r_u32(actor_address + 0xB0) == 1 ? 6 : 1;
                next_state = mode == 6 ? 22 : 23;
                goto transition_two;
            }
            break;
        case 22:
            if (buttons & 0x1000)
            {
                mode = 8; next_state = 21;
                goto transition_one;
            }
            if (buttons & 0x4000)
            {
                mode = 8; next_state = 23;
                goto transition_one;
            }
            break;
        case 23:
            if (buttons & 0x1000)
            {
                mode = r_u32(actor_address + 0xB0) == 1 ? 8 : 1;
                next_state = mode == 8 ? 22 : 21;
                goto transition_two;
            }
            if (buttons & 0x4000)
            {
                if (r_u32(actor_address + 0xB8) == 1)
                    brf_start_menu_transition(actor_address, 6, 24, 2);
                return;
            }
            break;
        case 24:
            if (buttons & 0x1000)
            {
                mode = 8; next_state = 23;
                goto transition_one;
            }
            break;
        }
        selection = state - 9;
select_or_exit:
        if (buttons & 0x20)
            brf_start_choice(actor_address, selection, 26);
        else
        {
cancel_only:
            if (buttons & 0x40)
                brf_exit_menu(actor_address);
        }
        return;
transition_one:
        brf_start_menu_transition(actor_address, mode, next_state, 1);
        return;
transition_two:
        brf_start_menu_transition(actor_address, mode, next_state, 2);
        return;
    }
    switch (state)
    {
    case 0:
        brf_start_choice(actor_address, 16, 1);
        brf_clear_text_state(actor_address);
        w_u32(actor_address + 0x74, 5);
        return;
    case 1:
        if (r_s32(actor_address + 0xD0) < 30)
            return;
        w_u32(actor_address + 0xD0, 0);
        w_u32(actor_address + 0x70, 2);
        brf_create_choice_actors(actor_address);
        return;
    case 2:
        frame = r_s32(actor_address + 0xD0);
        deadline = r_s32(actor_address + 0x77C);
        if (frame >= deadline)
        {
            w_u32(actor_address + 0x70, 25);
            w_u32(actor_address + 0x78, 1);
            w_u32(actor_address + 0xD0, 0);
            function_80034b24(0x01000001, 0);
            brf_dim_completed_entries(actor_address);
            function_8003a020();
            goto destroy_choice_actors;
        }
        if ((buttons & 0x40) && frame >= 50)
        {
            w_u32(actor_address + 0x70, 30);
            w_u32(actor_address + 0xD0, 0);
            w_u32(actor_address + 0x78, 1);
            function_8003a020();
        }
        return;
    case 3:
        if (r_s32(actor_address + 0xD0) < 50)
            return;
        destroy_children = 1;
        goto capture_settings;
    case 25:
        if (r_u32(actor_address + 0xFE4))
        {
            if (saved_frame >= 17)
            {
                previous = r_u32(actor_address + 0x74);
                w_u32(actor_address + 0xD0, 0);
                w_u32(actor_address + 0x70, previous);
                brf_clear_four_words(actor_address);
            }
            else
            {
                w_u8(actor_address + 0x2C, 3);
                w_u8(actor_address + 0x2D, 3);
                for (index = 0x2E; index <= 0x34; ++index)
                    w_u8(actor_address + index, 1);
                w_u8(actor_address + 0x57, 3);
                brf_layout_menu_choices(actor_address, 1);
                brf_extend_menu_group_rule(actor_address, 2, 8);
                brf_slide_menu_group_tick(actor_address, 2, 8);
                brf_reveal_menu_choice_labels(actor_address, 9, 15);
                brf_restore_menu_frame(actor_address, 16);
            }
            return;
        }
        if (saved_frame < 9)
        {
            offset = (uint32)saved_frame * 30;
            w_u8(actor_address + 0x2E, 1);
            w_u8(actor_address + 0x2F, 1);
            w_u16(packets + 0x58, 170 - offset);
            w_u16(packets + 0x68, 170 - offset);
            w_u16(packets + 0x60, 310 - offset);
            w_u16(packets + 0x70, 310 - offset);
            w_u16(packets + 0x5A, (uint32)-12);
            w_u16(packets + 0x62, (uint32)-12);
            w_u16(packets + 0x82, (uint32)-12);
            w_u16(packets + 0x8A, (uint32)-12);
            w_u16(packets + 0x6A, 0);
            w_u16(packets + 0x72, 0);
            w_u8(packets + 0x54, 70);
            w_u8(packets + 0x55, 80);
            w_u8(packets + 0x56, 75);
            w_u16(packets + 0x80, offset - 310);
            w_u16(packets + 0x88, offset - 170);
            w_u16(packets + 0x90, offset - 310);
            w_u16(packets + 0x92, 0);
            w_u16(packets + 0x98, offset - 170);
            w_u16(packets + 0x9A, 0);
            w_u8(packets + 0x7C, 70);
            w_u8(packets + 0x7D, 80);
            w_u8(packets + 0x7E, 75);
            if (saved_frame == 1)
                function_8003483c(0, 63, 125);
            return;
        }
        if (saved_frame < 13)
            return;
        if (saved_frame < 29)
        {
            color = saved_frame < 17 ? (uint32)(saved_frame - 12) * 32 : 128;
            if (saved_frame >= 25)
                color = 128 - (uint32)(saved_frame - 24) * 32;
            brf_position_menu_frame(actor_address, (uint32)-70, (uint32)-12, 140, 12, color, 0);
            return;
        }
        if (saved_frame >= 64)
        {
            previous = r_u32(actor_address + 0x74);
            w_u32(actor_address + 0xFE4, 1);
            w_u32(actor_address + 0xD0, 0);
            w_u32(actor_address + 0x70, previous);
            brf_clear_four_words(actor_address);
            return;
        }
        brf_set_fade_quads(actor_address, 28, 44);
        brf_slide_horizontal_quads(actor_address, 28, 31);
        brf_slide_vertical_quads(actor_address, 31, 34);
        brf_slide_panel_0(actor_address, 35, 37);
        brf_slide_panel_1(actor_address, 36, 39);
        brf_slide_panel_2(actor_address, 37, 41);
        brf_slide_panel_3(actor_address, 38, 43);
        brf_slide_panel_4(actor_address, 39, 46);
        brf_layout_menu_choices(actor_address, 48);
        brf_extend_menu_group_rule(actor_address, 49, 55);
        brf_slide_menu_group_tick(actor_address, 49, 55);
        brf_reveal_menu_choice_labels(actor_address, 56, 62);
        brf_restore_menu_frame(actor_address, 63);
        return;
    case 26:
    case 31:
    case 34:
        if (r_s32(actor_address + 0xD0) < 30)
            return;
        w_u32(actor_address + 0xD0, 0);
        brf_clear_text_state(actor_address);
        w_u32(actor_address + 0x70, state + 1);
        brf_create_choice_actors(actor_address);
        return;
    case 27:
    case 32:
    case 35:
        frame = r_s32(actor_address + 0xD0);
        deadline = r_s32(actor_address + 0x77C);
        if (frame >= deadline)
        {
            if (state == 27)
            {
                selection = r_u32(actor_address + 0xCC);
                w_u32(actor_address + 0x70, 28);
                w_u32(actor_address + 0xD0, 0);
                if (selection != 16)
                    w_u32(actor_address + 0xD4, 1);
                function_8003a020();
                request_actor_destruction(r_u32(actor_address + 0xD8));
                request_actor_destruction(r_u32(actor_address + 0xDC));
                selection = r_u32(actor_address + 0xCC);
                w_u32(actor_address + 0x80 + selection * 4, 1);
                w_u32(actor_address + 0xCC, 0);
                return;
            }
            w_u32(actor_address + 0x70, state + 1);
            w_u32(actor_address + 0xD0, 0);
            w_u32(actor_address + 0xD4, 1);
            if (state == 35)
                w_u32(actor_address + 0x7C, 1);
            function_8003a020();
            goto destroy_choice_actors;
        }
        if ((buttons & 0x40) && frame >= 50 && (sint32)((uint32)deadline - 100) >= frame)
        {
            w_u32(actor_address + 0x70, state == 27 ? 30 : 37);
            w_u32(actor_address + 0xD0, 0);
            function_8003a020();
        }
        return;
    case 28:
        w_u32(actor_address + 0xD0, 0);
        w_u32(actor_address + 0x70, 25);
        function_80034b24(0x01000001, 0);
        brf_dim_completed_entries(actor_address);
        return;
    case 29:
        if (r_s32(actor_address + 0xD0) >= 17)
        {
            destroy_children = 0;
            goto capture_settings;
        }
        packet = packets;
        for (index = 0; index < 44; ++index)
        {
            frame = r_s32(actor_address + 0xD0);
            red = r_u8(packet + 4);
            factor = 16 - (uint32)frame;
            denominator = (sint32)(17 - (uint32)frame);
            red = divide_menu_interpolation(red * factor, denominator);
            green = divide_menu_interpolation(r_u8(packet + 5) * factor, denominator);
            blue = divide_menu_interpolation(r_u8(packet + 6) * factor, denominator);
            w_u8(packet + 4, red);
            w_u8(packet + 5, green);
            w_u8(packet + 6, blue);
            packet += 40;
        }
        return;
    case 30:
    case 37:
        if (r_s32(actor_address + 0xD0) < 100)
            return;
        child = r_u32(actor_address + 0xD8);
        w_u32(actor_address + 0x70, state == 30 ? 28 : 33);
        request_actor_destruction(child);
        request_actor_destruction(r_u32(actor_address + 0xDC));
        return;
    case 33:
    case 36:
        w_u32(actor_address + 0xD0, 16);
        w_u32(actor_address + 0x70, 29);
        return;
    default:
        return;
    }
destroy_choice_actors:
    request_actor_destruction(r_u32(actor_address + 0xD8));
    request_actor_destruction(r_u32(actor_address + 0xDC));
    return;
capture_settings:
    settings[0] = r_u32(actor_address + 0x78);
    settings[1] = r_u32(actor_address + 0x7C);
    for (index = 0; index < 8; ++index)
        primary[index] = r_u32(actor_address + 0x80 + index * 4);
    for (index = 0; index < 8; ++index)
        secondary[index] = r_u32(actor_address + 0xA0 + index * 4);
    if (destroy_children)
    {
        request_actor_destruction(r_u32(actor_address + 0xD8));
        request_actor_destruction(r_u32(actor_address + 0xDC));
    }
    procedure = r_u32(actor_address + 0xFCC);
    gcl_exec_procedure(procedure, 8, primary);
    procedure = r_u32(actor_address + 0xFD0);
    gcl_exec_procedure(procedure, 8, secondary);
    procedure = r_u32(actor_address + 0xFC8);
    gcl_exec_procedure(procedure, 2, settings);
    request_actor_destruction(actor_address);
}

uint32 brf_restore_menu_frame(uint32 actor_address, sint32 start_frame)
{
    sint32 frame;
    uint32 selection;
    uint32 packet;
    uint32 x;
    uint32 right;
    uint32 y;
    uint32 bottom;

    FUNCTION_MARKER(0x800CA458, "brf");
    frame = r_s32(actor_address + 0xD0);
    selection = r_u32(actor_address + 0x74);
    if (frame < start_frame)
        return 1;
    packet = actor_address + 0x780 + selection * 40;
    x = (uint32)r_s16(packet + 8);
    right = (uint32)r_s16(packet + 0x20);
    y = (uint32)r_s16(packet + 0x0A);
    bottom = (uint32)r_s16(packet + 0x22);
    return brf_position_menu_frame(actor_address, x, y, right - x, bottom - y, 128, 1);
}

uint32 brf_layout_menu_choices(uint32 actor_address, sint32 frame)
{
    uint32 current;
    uint32 packets;
    uint32 count;
    uint32 groups;
    uint32 half;
    uint32 y;
    uint32 cursor;
    uint32 spacing;
    uint32 height;
    uint32 first;
    uint32 second;
    uint32 previous;

    FUNCTION_MARKER(0x800C9660, "brf");
    current = r_u32(actor_address + 0xD0);
    if (current != (uint32)frame)
        return current;
    packets = actor_address + 0x780;
    count = r_u32(actor_address + 0x80) == 1 ? 2 : 1;
    half = (20 * count - 15) / 2;
    y = (uint32)-41 - half;
    w_u16(actor_address + 0xB72, (uint32)-41);
    w_u16(actor_address + 0xB7A, (uint32)-41);
    w_u16(actor_address + 0xB82, (uint32)-40);
    w_u16(actor_address + 0xB8A, (uint32)-40);
    w_u16(actor_address + 0xB70, (uint32)-38);
    w_u16(actor_address + 0xB80, (uint32)-38);
    w_u16(actor_address + 0xB9A, y - 4);
    w_u16(actor_address + 0xBA2, y - 4);
    w_u16(actor_address + 0xB78, 0);
    w_u16(actor_address + 0xB88, 0);
    w_u16(actor_address + 0xB98, (uint32)-1);
    w_u16(actor_address + 0xBA0, 3);
    w_u16(actor_address + 0xBA8, (uint32)-1);
    w_u16(actor_address + 0xBAA, half - 36);
    w_u16(actor_address + 0xBB0, 3);
    w_u16(actor_address + 0xBB2, half - 36);
    cursor = brf_position_quad(actor_address, 9, y, 20, 3, 0);
    if (r_u32(actor_address + 0x80) == 1)
    {
        brf_position_two_quads(actor_address, 27, 28, cursor, 10);
        brf_position_quad(actor_address, 10, cursor, 20, 2, 0);
    }
    first = r_u32(actor_address + 0x88);
    second = r_u32(actor_address + 0x90);
    count = (first == 1) + (second == 1);
    spacing = count ? 17 : 20;
    height = count ? 7 : 10;
    half = (count ? 17 * (count + 3) - 2 : 55) / 2;
    y = (uint32)-21 - half;
    w_u16(packets + 0x622, (uint32)-21);
    w_u16(packets + 0x62A, (uint32)-21);
    w_u16(packets + 0x632, (uint32)-20);
    w_u16(packets + 0x63A, (uint32)-20);
    w_u16(packets + 0x650, 3);
    w_u16(packets + 0x620, (uint32)-32);
    w_u16(packets + 0x628, 0);
    w_u16(packets + 0x630, (uint32)-32);
    w_u16(packets + 0x638, 0);
    w_u16(packets + 0x648, (uint32)-1);
    w_u16(packets + 0x64A, y - 4);
    w_u16(packets + 0x652, y - 4);
    w_u16(packets + 0x658, (uint32)-1);
    w_u16(packets + 0x65A, half - 16);
    w_u16(packets + 0x660, 3);
    w_u16(packets + 0x662, half - 16);
    cursor = brf_position_quad(actor_address, 11, y, spacing | 10, 3, 12);
    if (r_u32(actor_address + 0x88) == 1)
    {
        brf_position_two_quads(actor_address, 29, 30, cursor, height + 8);
        cursor = brf_position_quad(actor_address, 12, cursor, spacing, 2, 2);
    }
    cursor = brf_position_quad(actor_address, 13, cursor, spacing, 3, 2);
    if (r_u32(actor_address + 0x90) == 1)
    {
        brf_position_two_quads(actor_address, 31, 32, cursor, height);
        cursor = brf_position_quad(actor_address, 14, cursor, spacing, 4, 3);
    }
    brf_position_quad(actor_address, 15, cursor, spacing, 3, 1);
    count = 6;
    groups = 1;
    if (r_u32(actor_address + 0xA4) == 1)
        count = 7;
    if (r_u32(actor_address + 0xB0) == 1)
    {
        ++count;
        groups = 2;
    }
    if (r_u32(actor_address + 0xB8) == 1)
        ++count;
    half = (16 * count + 10 * groups - 11) / 2;
    y = 9 - half;
    w_u16(packets + 0x670, (uint32)-27);
    w_u16(packets + 0x680, (uint32)-27);
    w_u16(packets + 0x6A0, 3);
    w_u16(packets + 0x672, (uint32)-1);
    w_u16(packets + 0x678, 0);
    w_u16(packets + 0x67A, (uint32)-1);
    w_u16(packets + 0x682, 0);
    w_u16(packets + 0x688, 0);
    w_u16(packets + 0x68A, 0);
    w_u16(packets + 0x698, (uint32)-1);
    w_u16(packets + 0x69A, y - 4);
    w_u16(packets + 0x6A2, y - 4);
    w_u16(packets + 0x6A8, (uint32)-1);
    w_u16(packets + 0x6AA, half + 14);
    w_u16(packets + 0x6B0, 3);
    w_u16(packets + 0x6B2, half + 14);
    cursor = brf_position_quad(actor_address, 16, y, 16, 3, 2);
    cursor = brf_position_quad(actor_address, 17, cursor, 16, 3, 2);
    cursor = brf_position_quad(actor_address, 20, cursor, 16, 2, 0);
    cursor = brf_position_quad(actor_address, 18, cursor, 16, 3, 0);
    if (r_u32(actor_address + 0xA4) == 1)
    {
        brf_position_two_quads(actor_address, 33, 34, cursor, 6);
        cursor = brf_position_quad(actor_address, 19, cursor, 16, 2, 2);
    }
    cursor = brf_position_quad(actor_address, 21, cursor, 26, 2, 12);
    if (r_u32(actor_address + 0xB0) == 1)
    {
        brf_position_two_quads(actor_address, 35, 36, cursor, 14);
        cursor = brf_position_quad(actor_address, 22, cursor, 26, 2, 12);
    }
    cursor = brf_position_quad(actor_address, 23, cursor, 16, 2, 0);
    if (r_u32(actor_address + 0xB8) == 1)
    {
        brf_position_two_quads(actor_address, 37, 38, cursor, 6);
        brf_position_quad(actor_address, 24, cursor, 16, 2, 2);
    }
    previous = r_u32(actor_address + 0x74);
    if (previous == 4 || previous == 8)
    {
        w_u32(actor_address + 0xD0, 63);
        return 63;
    }
    return 8;
}

uint32 brf_extend_menu_group_rule(uint32 actor_address, sint32 start, sint32 end)
{
    sint32 frame;
    uint32 previous;
    uint32 base;
    uint32 flag;
    uint32 amount;
    uint32 top;
    uint32 bottom;
    uint32 right;

    FUNCTION_MARKER(0x800C9BF0, "brf");
    frame = r_s32(actor_address + 0xD0);
    if (frame < start || end < frame)
        return 1;
    previous = r_u32(actor_address + 0x74);
    if (previous == 5 || previous == 9 || previous == 10)
    {
        base = actor_address + 0x780 + 0x3F0; flag = 0x45; amount = 39;
    }
    else if (previous >= 11 && previous <= 15)
    {
        base = actor_address + 0x780 + 0x620; flag = 0x53; amount = 32;
    }
    else
    {
        base = actor_address + 0x780 + 0x670; flag = 0x55; amount = 27;
    }
    w_u8(actor_address + flag, 1);
    top = (uint32)r_s16(base + 2);
    bottom = (uint32)r_s16(base + 0x1A);
    w_u16(base, 0 - amount);
    w_u16(base + 0x10, 0 - amount);
    w_u16(base + 2, top);
    w_u16(base + 0x0A, top);
    w_u16(base + 0x12, bottom);
    w_u16(base + 0x1A, bottom);
    right = divide_menu_interpolation(((uint32)frame - (uint32)start) * amount, 6) - amount;
    w_u16(base + 8, right);
    w_u16(base + 0x18, right);
    return right;
}

uint32 brf_slide_menu_group_tick(uint32 actor_address, sint32 start, sint32 end)
{
    sint32 frame;
    uint32 previous;
    uint32 base;
    uint32 flag;
    uint32 amount;
    uint32 top;
    uint32 bottom;
    uint32 step;
    uint32 left;
    uint32 right;

    FUNCTION_MARKER(0x800C9D78, "brf");
    frame = r_s32(actor_address + 0xD0);
    if (frame < start || end < frame)
        return 1;
    previous = r_u32(actor_address + 0x74);
    if (previous == 5 || previous == 9 || previous == 10)
    {
        base = actor_address + 0x780 + 0x418; flag = 0x46; amount = 39;
    }
    else if (previous >= 11 && previous <= 15)
    {
        base = actor_address + 0x780 + 0x648; flag = 0x54; amount = 32;
    }
    else
    {
        base = actor_address + 0x780 + 0x698; flag = 0x56; amount = 27;
    }
    w_u8(actor_address + flag, 1);
    top = (uint32)r_s16(base + 2);
    bottom = (uint32)r_s16(base + 0x1A);
    w_u16(base + 2, top);
    w_u16(base + 0x0A, top);
    w_u16(base + 0x12, bottom);
    w_u16(base + 0x1A, bottom);
    step = divide_menu_interpolation(((uint32)frame - (uint32)start) * amount, 6);
    left = step - amount - 1;
    right = step - amount + 3;
    w_u16(base, left);
    w_u16(base + 8, right);
    w_u16(base + 0x10, left);
    w_u16(base + 0x18, right);
    return right;
}

/* Native quad writer preserving the three original coordinate orders */
static void write_menu_label_quad(uint32 base, uint32 left, uint32 right, uint32 order)
{
    uint32 top;
    uint32 bottom;

    top = (uint32)r_s16(base + 2);
    bottom = (uint32)r_s16(base + 0x1A);
    w_u16(base, left);
    if (order == 1)
        w_u16(base + 8, right);
    w_u16(base + 0x10, left);
    if (order == 1)
        w_u16(base + 0x18, right);
    w_u16(base + 2, top);
    w_u16(base + 0x0A, top);
    w_u16(base + 0x12, bottom);
    w_u16(base + 0x1A, bottom);
    if (order == 0)
    {
        w_u16(base + 8, right);
        w_u16(base + 0x18, right);
    }
}

uint32 brf_reveal_menu_choice_labels(uint32 actor_address, sint32 start, sint32 end)
{
    sint32 frame;
    uint32 packets;
    uint32 previous;
    uint32 delta;
    uint32 right;
    uint32 result;

    FUNCTION_MARKER(0x800C9EFC, "brf");
    frame = r_s32(actor_address + 0xD0);
    if (frame < start || end < frame)
        return 1;
    packets = actor_address + 0x780;
    previous = r_u32(actor_address + 0x74);
    delta = (uint32)frame - (uint32)start;
    if (previous == 5 || previous == 9 || previous == 10)
    {
        w_u8(actor_address + 0x35, 1);
        right = divide_menu_interpolation(delta * 100, 6) + 10;
        write_menu_label_quad(packets + 0x170, 10, right, 0);
        result = delta * 12;
        if (r_u32(actor_address + 0x80) == 1)
        {
            w_u8(actor_address + 0x36, 1);
            w_u8(actor_address + 0x47, 1);
            w_u8(actor_address + 0x48, 1);
            result = divide_menu_interpolation(delta * 52, 6) + 29;
            write_menu_label_quad(packets + 0x198, 29, result, 0);
        }
        return result;
    }
    if (previous >= 11 && previous <= 15)
    {
        w_u8(actor_address + 0x37, 1);
        right = divide_menu_interpolation(delta * 112, 6) + 10;
        write_menu_label_quad(packets + 0x1C0, 10, right, 0);
        right = delta * 12 + 10;
        w_u8(actor_address + 0x39, 1);
        w_u16(packets + 0x218, right);
        w_u16(packets + 0x228, right);
        write_menu_label_quad(packets + 0x210, 10, right, 2);
        w_u8(actor_address + 0x3B, 1);
        right = divide_menu_interpolation(delta * 52, 6) + 10;
        write_menu_label_quad(packets + 0x260, 10, right, 0);
        if (r_u32(actor_address + 0x88) == 1)
        {
            w_u8(actor_address + 0x38, 1);
            w_u8(actor_address + 0x49, 1);
            w_u8(actor_address + 0x4A, 1);
            write_menu_label_quad(packets + 0x1E8, 29, delta * 12 + 29, 1);
        }
        result = r_u32(actor_address + 0x90);
        if (result == 1)
        {
            w_u8(actor_address + 0x3A, 1);
            w_u8(actor_address + 0x4B, 1);
            w_u8(actor_address + 0x4C, 1);
            result = divide_menu_interpolation(delta * 32, 6) + 29;
            write_menu_label_quad(packets + 0x238, 29, result, 0);
        }
        return result;
    }
    right = delta * 8 + 10;
    w_u8(actor_address + 0x3C, 1);
    w_u16(packets + 0x290, right);
    w_u16(packets + 0x2A0, right);
    write_menu_label_quad(packets + 0x288, 10, right, 2);
    w_u8(actor_address + 0x3D, 1);
    right = divide_menu_interpolation(delta * 92, 6) + 10;
    write_menu_label_quad(packets + 0x2B0, 10, right, 0);
    w_u8(actor_address + 0x3E, 1);
    write_menu_label_quad(packets + 0x2D8, 10, delta * 20 + 10, 1);
    if (r_u32(actor_address + 0xA4) == 1)
    {
        w_u8(actor_address + 0x3F, 1);
        w_u8(actor_address + 0x4D, 1);
        w_u8(actor_address + 0x4E, 1);
        write_menu_label_quad(packets + 0x300, 29, delta * 20 + 29, 1);
    }
    w_u8(actor_address + 0x40, 1);
    right = divide_menu_interpolation(delta * 128, 6) + 10;
    write_menu_label_quad(packets + 0x328, 10, right, 0);
    w_u8(actor_address + 0x41, 1);
    write_menu_label_quad(packets + 0x350, 10, delta * 20 + 10, 1);
    if (r_u32(actor_address + 0xB0) == 1)
    {
        w_u8(actor_address + 0x42, 1);
        w_u8(actor_address + 0x4F, 1);
        w_u8(actor_address + 0x50, 1);
        right = divide_menu_interpolation(delta * 116, 6) + 29;
        write_menu_label_quad(packets + 0x378, 29, right, 0);
    }
    w_u8(actor_address + 0x43, 1);
    write_menu_label_quad(packets + 0x3A0, 10, delta * 14 + 10, 1);
    result = delta * 16;
    if (r_u32(actor_address + 0xB8) == 1)
    {
        w_u8(actor_address + 0x44, 1);
        w_u8(actor_address + 0x51, 1);
        w_u8(actor_address + 0x52, 1);
        result = divide_menu_interpolation(delta * 68, 6) + 29;
        write_menu_label_quad(packets + 0x3C8, 29, result, 0);
    }
    return result;
}

/* Native expansion core shared by the two original allocation paths */
static void expand_briefing_texture(uint32 data, uint32 buffer, uint32 width, uint32 height, uint32 advance_ring, uint32 ring_end)
{
    uint32 value;
    uint32 source;
    uint32 destination;
    uint32 index;
    sint32 palette_count;
    uint32 encoding;
    uint32 run_bits;
    uint32 value_bits;
    uint32 runs_per_word;
    uint32 values_per_word;
    uint32 runs;
    uint32 run_words;
    uint32 run_source;
    uint32 value_source;
    uint32 run_index;
    uint32 value_index;
    uint32 run_word;
    uint32 value_word;
    uint32 run_mask;
    uint32 value_mask;
    uint32 repeat;
    uint32 pixel;
    uint32 count;
    uint32 half;
    uint32 packed;

    value = r_u16(data + 0x0E);
    w_u16(buffer, value);
    value = r_u16(data + 0x10);
    w_u16(buffer + 2, value);
    value = r_u16(data + 2);
    w_u16(buffer + 6, 1);
    w_u16(buffer + 4, value);
    value = r_u16(data + 0x0A);
    if (advance_ring)
        w_u32(0x800C5980, ring_end);
    w_u16(buffer + 0x208, value);
    value = r_u16(data + 0x0C);
    w_u16(buffer + 0x20C, width >> 1);
    palette_count = r_s16(buffer + 4);
    w_u16(buffer + 0x20E, height);
    w_u16(buffer + 0x20A, value);
    source = data + 0x14;
    destination = buffer + 8;
    index = 0;
    if (palette_count > 0)
    {
        do
        {
            value = r_u16(source);
            source += 2;
            ++index;
            w_u16(destination, value);
            palette_count = r_s16(buffer + 4);
            destination += 2;
        } while ((sint32)index < palette_count);
    }
    if (r_u16(data + 2) & 1)
        source += 2;
    encoding = r_u8(data + 1);
    run_bits = encoding & 15;
    if (!run_bits)
        xport_mips_break(7);
    runs_per_word = 32 / run_bits;
    runs = r_u16(data + 0x12);
    run_words = runs / runs_per_word;
    if (runs % runs_per_word)
        ++run_words;
    value_bits = encoding >> 4;
    if (!value_bits)
        xport_mips_break(7);
    values_per_word = 32 / value_bits;
    run_source = source;
    value_source = source + (run_words & 0xFFFF) * 4;
    run_index = runs_per_word;
    value_index = values_per_word;
    run_word = 0;
    value_word = 0;
    half = 0;
    packed = 0;
    destination = buffer + 0x210;
    if (!runs)
        return;
    run_mask = 0xFFFFFFFF >> ((32 - run_bits) & 31);
    value_mask = 0xFFFFFFFF >> ((32 - value_bits) & 31);
    for (index = 0; index < runs; ++index)
    {
        if (run_index == runs_per_word)
        {
            run_word = r_u32(run_source);
            run_source += 4;
            run_index = 0;
        }
        repeat = (run_word >> ((run_bits * run_index) & 31)) & run_mask;
        ++run_index;
        if (value_index == values_per_word)
        {
            value_word = r_u32(value_source);
            value_source += 4;
            value_index = 0;
        }
        pixel = (value_word >> ((value_bits * value_index) & 31)) & value_mask;
        ++value_index;
        repeat += 1;
        if (r_u8(data))
        {
            for (count = 0; count < repeat; ++count)
            {
                w_u8(destination, pixel);
                ++destination;
            }
        }
        else
        {
            for (count = 0; count < repeat; ++count)
            {
                packed += pixel << 4;
                if (half)
                {
                    w_u8(destination, packed);
                    ++destination;
                    half = 0;
                }
                else
                {
                    packed = pixel;
                    half = 1;
                }
            }
        }
    }
}

/* Native boundary to the existing reviewed image upload API */
static void upload_briefing_rectangle(uint32 rectangle_address)
{
    sint32 width;
    sint32 height;
    uint32 bytes;
    PSX_RECT *rectangle;
    uint32 *pixels;

    width = r_s16(rectangle_address + 4);
    height = r_s16(rectangle_address + 6);
    bytes = width > 0 && height > 0 ? (uint32)width * (uint32)height * 2 : 0;
    rectangle = (PSX_RECT *)psx_addr(rectangle_address, 8);
    pixels = (uint32 *)psx_addr(rectangle_address + 8, bytes);
    LoadImagePSX(rectangle, pixels);
}

uint32 brf_process_primary_texture(uint32 actor_address, uint32 data_address, uint32 texture_hash)
{
    uint32 flags;
    uint32 width;
    uint32 height;
    uint32 size;
    uint32 span;
    uint32 buffer;
    uint32 end;
    uint32 palette_count;

    FUNCTION_MARKER(0x800C7E68, "brf");
    flags = r_u16(data_address + 8);
    width = r_u16(data_address + 4);
    height = r_u16(data_address + 6);
    if (!(flags & 1))
        width >>= 1;
    size = width * height + 0x210;
    span = ((uint32)((sint32)size / 4) + 1) * 4;
    end = r_u32(0x800C5980) + span;
    if (end > 0x801DFFFF)
        w_u32(0x800C5980, 0x801CD000);
    buffer = r_u32(0x800C5980);
    expand_briefing_texture(data_address, buffer, width, height, 1, buffer + span);
    upload_briefing_rectangle(buffer);
    upload_briefing_rectangle(buffer + 0x208);
    if (texture_hash)
    {
        palette_count = (uint32)r_s16(buffer + 4);
        brf_register_primary_texture(actor_address, texture_hash & 0xFFFF, flags & 1, (flags & 0x30) >> 4, buffer + 0x208, buffer, palette_count);
    }
    return 1;
}

uint32 brf_process_secondary_texture(uint32 actor_address, uint32 data_address, uint32 texture_hash)
{
    uint32 flags;
    uint32 width;
    uint32 height;
    uint32 size;
    uint32 buffer;
    uint32 palette_count;

    FUNCTION_MARKER(0x800C8218, "brf");
    flags = r_u16(data_address + 8);
    width = r_u16(data_address + 4);
    height = r_u16(data_address + 6);
    if (!(flags & 1))
        width >>= 1;
    size = width * height + 0x210;
    buffer = allocate_heap2_block(size);
    if (!buffer)
    {
        diagnostic_print(0x800E69C4, size);
        return 0;
    }
    expand_briefing_texture(data_address, buffer, width, height, 0, 0);
    if (texture_hash)
    {
        palette_count = (uint32)r_s16(buffer + 4);
        brf_register_secondary_texture(actor_address, texture_hash & 0xFFFF, flags & 1, (flags & 0x30) >> 4, buffer + 0x208, buffer, palette_count, buffer);
    }
    return 1;
}

/* Native record tail shared by the two original registration paths */
static uint32 write_briefing_texture_record(uint32 record, uint32 texture_hash, uint32 depth, uint32 blend, uint32 texture_rectangle, uint32 palette_rectangle, uint32 palette_count)
{
    sint32 x;
    sint32 y;
    uint32 palette_x;
    uint32 palette_y;
    sint32 palette_column;
    sint32 page_x;
    uint32 page;
    uint32 clut;
    uint32 width;
    sint32 height;
    uint32 scale;

    w_u16(record, texture_hash);
    w_u8(record + 3, palette_count);
    x = r_s16(texture_rectangle);
    palette_x = r_u16(palette_rectangle);
    y = r_s16(texture_rectangle + 2);
    palette_y = (uint32)r_s16(palette_rectangle + 2);
    page_x = x / 64;
    page = (uint32)(page_x + 16 * (y / 256)) | (depth << 7) | (blend << 5);
    w_u16(record + 4, page);
    palette_column = (sint16)(uint16)palette_x;
    palette_column = palette_column >= 0 ? palette_column / 16 : (palette_column - 15) / 16;
    clut = (palette_y << 6) | (uint32)palette_column;
    w_u16(record + 6, clut);
    width = (uint32)r_s16(texture_rectangle + 4);
    height = r_s16(texture_rectangle + 6);
    scale = depth ? 2 : 4;
    w_u8(record + 8, (uint32)(x - page_x * 64) * scale);
    w_u8(record + 9, (uint32)(y - (y / 256) * 256));
    w_u8(record + 0x0A, width * scale - 1);
    w_u8(record + 0x0B, (uint32)height - 1);
    return (uint32)height - 1;
}

uint32 brf_register_primary_texture(uint32 actor_address, uint32 texture_hash, uint32 depth, uint32 blend, uint32 texture_rectangle, uint32 palette_rectangle, uint32 palette_count)
{
    uint32 index;
    uint32 record;

    FUNCTION_MARKER(0x800C7C20, "brf");
    index = r_u32(actor_address + 0x528);
    w_u32(actor_address + 0x428 + index * 4, texture_hash);
    index = r_u32(actor_address + 0x528);
    w_u32(actor_address + 0x528, index + 1);
    record = actor_address + 0x128 + index * 12;
    return write_briefing_texture_record(record, texture_hash, depth, blend, texture_rectangle, palette_rectangle, palette_count);
}

uint32 brf_register_secondary_texture(uint32 actor_address, uint32 texture_hash, uint32 depth, uint32 blend, uint32 texture_rectangle, uint32 palette_rectangle, uint32 palette_count, uint32 allocation)
{
    uint32 index;
    uint32 count;
    uint32 primary;
    uint32 record;

    FUNCTION_MARKER(0x800C7D2C, "brf");
    index = r_u32(actor_address + 0x72C);
    w_u32(actor_address + 0x62C + index * 4, texture_hash);
    index = r_u32(actor_address + 0x72C);
    w_u32(actor_address + 0x52C + index * 4, allocation);
    count = r_u32(actor_address + 0x72C);
    primary = r_u32(actor_address + 0x528);
    w_u32(actor_address + 0x72C, count + 1);
    w_u32(actor_address + 0x428 + primary * 4, texture_hash);
    index = r_u32(actor_address + 0x528);
    w_u32(actor_address + 0x528, index + 1);
    record = actor_address + 0x128 + index * 12;
    return write_briefing_texture_record(record, texture_hash, depth, blend, texture_rectangle, palette_rectangle, palette_count);
}

sint32 brf_load_primary_texture_archive(uint32 actor_address, uint32 selection)
{
    uint32 record;
    uint32 name;
    uint32 sector;
    uint32 bytes;

    FUNCTION_MARKER(0x800C7AD0, "brf");
    record = 0x800C5984 + selection * 12;
    name = r_u32(record);
    diagnostic_print(0x800E69A4, name);
    w_u32(actor_address + 0xE4, 0x80182000);
    sector = r_u32(record + 4);
    bytes = r_u32(record + 8);
    return load_briefing_archive_extent(sector, bytes, 0x80182000);
}

sint32 brf_load_secondary_texture_archive(uint32 actor_address, uint32 selection)
{
    uint32 record;
    uint32 name;
    uint32 sector;
    uint32 bytes;

    FUNCTION_MARKER(0x800C7B78, "brf");
    record = 0x800C5A68 + selection * 12;
    name = r_u32(record);
    diagnostic_print(0x800E69A4, name);
    w_u32(actor_address + 0xE4, 0x80182000);
    sector = r_u32(record + 4);
    bytes = r_u32(record + 8);
    return load_briefing_archive_extent(sector, bytes, 0x80182000);
}
