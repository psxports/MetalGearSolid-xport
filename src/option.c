#include "option.h"

uint32 option_initialize_font(uint32 actor_address, uint32 index)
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

    FUNCTION_MARKER(0x800C5AE0, "option");
    font_address = actor_address + index * 44 + 0x8C8;
    if (index == 12 || index == 24)
    {
        w_u32(actor_address + 0x2654, 256);
        w_u32(actor_address + 0x2650, index == 12 ? 832 : 896);
        value = r_u32(actor_address + 0x2650);
        w_u32(actor_address + 0x265C, 275);
        w_u32(actor_address + 0x2658, value);
    }
    region_address = actor_address + index * 224;
    x = r_u32(actor_address + 0x2650);
    y = r_u32(actor_address + 0x2654);
    rectangle_words[0] = (uint16)x | ((uint32)(uint16)y << 16);
    rectangle_words[1] = 0x00140040;
    value = r_u32(actor_address + 0x2650);
    w_u16(region_address + 0xE9C, value);
    value = r_u32(actor_address + 0x2654);
    w_u16(region_address + 0xE9E, value);
    palette_x = r_u32(actor_address + 0x2658);
    value = r_u32(actor_address + 0x2654);
    palette_y = r_u32(actor_address + 0x265C);
    w_u32(actor_address + 0x2654, value + 20);
    rectangle_reference = retain_font_rectangle(rectangle_words);
    font_initialize(xport_guest_ref(font_address), rectangle_reference, palette_x, palette_y);
    value = r_u32(actor_address + 0x2658);
    w_u16(region_address + 0xEA0, value);
    value = r_u32(actor_address + 0x265C);
    w_u16(region_address + 0xEA2, value);
    value = r_u32(actor_address + 0x265C);
    w_u32(actor_address + 0x265C, value + 20);
    font_configure(xport_guest_ref(font_address), -1, -1, 0, 6, 2, 0);
    bytes = font_buffer_size(xport_guest_ref(font_address));
    buffer_address = allocate_heap_block(2, bytes);
    font_bind_buffer(xport_guest_ref(font_address), buffer_address);
    color = r_u32(0x800C5988 + index * 12);
    font_set_palette(xport_guest_ref(font_address), 0, color, 0);
    return font_upload_palette(xport_guest_ref(font_address));
}

sint32 option_initialize_actor(uint32 actor_address, uint32 context_address)
{
    static const uint32 primitive_counts[4] = { 23, 9, 5, 17 };
    uint32 index;
    uint32 primitive_address;
    uint32 value;
    uint32 hash;
    uint32 parameter;
    uint32 record_address;
    uint32 controller;

    FUNCTION_MARKER(0x800CA104, "option");
    w_u32(0x800AE130, context_address);
    for (index = 0; index < 4; ++index)
    {
        primitive_address = graphics_new_primitive(0x812, primitive_counts[index], 0, 0, 0);
        if (primitive_address)
        {
            graphics_queue_primitive(primitive_address);
            value = r_u32(0x800AE130);
            w_u16(primitive_address + 0x28, value);
        }
        w_u32(actor_address + 0x24 + index * 4, primitive_address);
    }
    hash = string_code(0x800CB55C);
    option_initialize_textured_quad(actor_address, hash, actor_address + 0x34, -44, -12, 44, 0, 1, 0);
    w_u8(actor_address + 0x38, 70);
    w_u8(actor_address + 0x39, 100);
    w_u8(actor_address + 0x3A, 90);
    w_u32(actor_address + 0x2660, 0);
    hash = string_code(0x800CB55C);
    option_initialize_textured_quad(actor_address, hash, actor_address + 0x5C, -44, -12, 44, 0, 1, 0);
    w_u8(actor_address + 0x60, 70);
    w_u8(actor_address + 0x61, 100);
    w_u8(actor_address + 0x62, 90);
    w_u32(actor_address + 0x2664, 0);
    hash = string_code(0x800CB4E0);
    option_initialize_textured_quad(actor_address, hash, actor_address + 0x84, 0, 0, 0, 0, 1, 2);
    w_u32(actor_address + 0x2668, 0);
    hash = string_code(0x800CB4EC);
    option_initialize_textured_quad(actor_address, hash, actor_address + 0xAC, 0, 0, 0, 0, 1, 2);
    w_u32(actor_address + 0x266C, 0);
    hash = string_code(0x800CB4F8);
    option_initialize_textured_quad(actor_address, hash, actor_address + 0xD4, 0, 0, 0, 0, 1, 2);
    w_u32(actor_address + 0x2670, 0);
    hash = string_code(0x800CB500);
    option_initialize_textured_quad(actor_address, hash, actor_address + 0xFC, 0, 0, 0, 0, 1, 2);
    w_u32(actor_address + 0x2674, 0);
    hash = string_code(0x800CB50C);
    option_initialize_textured_quad(actor_address, hash, actor_address + 0x124, 0, 0, 0, 0, 1, 2);
    w_u32(actor_address + 0x2678, 0);
    hash = string_code(0x800CB518);
    option_initialize_textured_quad(actor_address, hash, actor_address + 0x14C, 0, 0, 0, 0, 1, 2);
    w_u32(actor_address + 0x267C, 0);
    hash = string_code(0x800CB528);
    option_initialize_textured_quad(actor_address, hash, actor_address + 0x174, 0, 0, 0, 0, 1, 2);
    w_u32(actor_address + 0x2680, 0);
    hash = string_code(0x800CB458);
    option_initialize_textured_quad(actor_address, hash, actor_address + 0x19C, 0, 0, 0, 0, 1, 0);
    w_u32(actor_address + 0x2684, 0);
    hash = string_code(0x800CB454);
    option_initialize_textured_quad(actor_address, hash, actor_address + 0x1C4, 0, 0, 0, 0, 1, 0);
    w_u32(actor_address + 0x2688, 0);
    hash = string_code(0x800CB47C);
    option_initialize_textured_quad(actor_address, hash, actor_address + 0x1EC, 0, 0, 0, 0, 1, 0);
    w_u32(actor_address + 0x268C, 0);
    hash = string_code(0x800CB470);
    option_initialize_textured_quad(actor_address, hash, actor_address + 0x214, 0, 0, 0, 0, 1, 0);
    w_u32(actor_address + 0x2690, 0);
    hash = string_code(0x800CB458);
    option_initialize_textured_quad(actor_address, hash, actor_address + 0x23C, 0, 0, 0, 0, 1, 0);
    w_u32(actor_address + 0x2694, 0);
    hash = string_code(0x800CB454);
    option_initialize_textured_quad(actor_address, hash, actor_address + 0x264, 0, 0, 0, 0, 1, 0);
    w_u32(actor_address + 0x2698, 0);
    hash = string_code(0x800CB564);
    option_initialize_textured_quad(actor_address, hash, actor_address + 0x28C, 0, 0, 0, 0, 1, 0);
    w_u32(actor_address + 0x269C, 0);
    hash = string_code(0x800CB56C);
    option_initialize_textured_quad(actor_address, hash, actor_address + 0x2B4, 0, 0, 0, 0, 1, 0);
    w_u32(actor_address + 0x26A0, 0);
    hash = string_code(0x800CB574);
    option_initialize_textured_quad(actor_address, hash, actor_address + 0x2DC, 0, 0, 0, 0, 1, 2);
    w_u32(actor_address + 0x26A4, 0);
    hash = string_code(0x800CB574);
    option_initialize_textured_quad(actor_address, hash, actor_address + 0x304, 0, 0, 0, 0, 1, 2);
    w_u32(actor_address + 0x26A8, 0);
    hash = string_code(0x800CB574);
    option_initialize_textured_quad(actor_address, hash, actor_address + 0x32C, 0, 0, 0, 0, 1, 2);
    w_u32(actor_address + 0x26AC, 0);
    hash = string_code(0x800CB574);
    option_initialize_textured_quad(actor_address, hash, actor_address + 0x354, 0, 0, 0, 0, 1, 2);
    w_u8(actor_address + 0x358, 0);
    w_u8(actor_address + 0x359, 0);
    w_u8(actor_address + 0x35A, 0);
    w_u32(actor_address + 0x26B0, 0);
    hash = string_code(0x800CB57C);
    option_initialize_textured_quad(actor_address, hash, actor_address + 0x37C, 0, 0, 0, 0, 0, 0);
    w_u32(actor_address + 0x26B4, 0);
    hash = string_code(0x800CB588);
    option_initialize_textured_quad(actor_address, hash, actor_address + 0x3A4, 0, 0, 0, 0, 0, 0);
    w_u32(actor_address + 0x26B8, 0);
    hash = string_code(0x800CB594);
    option_initialize_textured_quad(actor_address, hash, actor_address + 0x534, -160, -112, 0, 112, 0, 0);
    w_u32(actor_address + 0x273C, 0);
    hash = string_code(0x800CB5A0);
    option_initialize_textured_quad(actor_address, hash, actor_address + 0x55C, 0, -112, 160, 112, 0, 0);
    w_u32(actor_address + 0x2740, 0);
    hash = string_code(0x800CB5AC);
    option_initialize_textured_quad(actor_address, hash, actor_address + 0x584, -141, -101, -53, -60, 1, 0);
    w_u8(actor_address + 0x588, 100);
    w_u8(actor_address + 0x589, 160);
    w_u8(actor_address + 0x58A, 135);
    w_u32(actor_address + 0x2744, 0);
    hash = string_code(0x800CB528);
    option_initialize_textured_quad(actor_address, hash, actor_address + 0x5AC, 90, 86, 146, 98, 1, 0);
    w_u8(actor_address + 0x5B0, 100);
    w_u8(actor_address + 0x5B1, 160);
    w_u8(actor_address + 0x5B2, 135);
    w_u32(actor_address + 0x2748, 0);
    hash = string_code(0x800CB5B8);
    option_initialize_textured_quad(actor_address, hash, actor_address + 0x5D4, -121, 2, 111, 72, 0, 0);
    w_u32(actor_address + 0x274C, 0);
    hash = string_code(0x800CB5C0);
    option_initialize_textured_quad(actor_address, hash, actor_address + 0x5FC, -160, -112, 0, 112, 0, 0);
    w_u32(actor_address + 0x2750, 0);
    hash = string_code(0x800CB5CC);
    option_initialize_textured_quad(actor_address, hash, actor_address + 0x624, 0, -112, 160, 112, 0, 0);
    w_u32(actor_address + 0x2754, 0);
    hash = string_code(0x800CB5D8);
    option_initialize_textured_quad(actor_address, hash, actor_address + 0x64C, -148, -100, 64, -88, 0, 0);
    w_u8(actor_address + 0x650, 100);
    w_u8(actor_address + 0x651, 160);
    w_u8(actor_address + 0x652, 135);
    w_u32(actor_address + 0x2758, 0);
    hash = string_code(0x800CB5E4);
    option_initialize_textured_quad(actor_address, hash, actor_address + 0x674, -148, -70, -60, -57, 1, 0);
    w_u8(actor_address + 0x678, 100);
    w_u8(actor_address + 0x679, 160);
    w_u8(actor_address + 0x67A, 135);
    w_u32(actor_address + 0x275C, 0);
    hash = string_code(0x800CB5F0);
    option_initialize_textured_quad(actor_address, hash, actor_address + 0x69C, -148, 38, -36, 51, 1, 0);
    w_u8(actor_address + 0x6A0, 100);
    w_u8(actor_address + 0x6A1, 160);
    w_u8(actor_address + 0x6A2, 135);
    w_u32(actor_address + 0x2760, 0);
    hash = string_code(0x800CB5FC);
    option_initialize_textured_quad(actor_address, hash, actor_address + 0x6C4, 40, 42, 84, 48, 1, 0);
    w_u8(actor_address + 0x6C8, 70);
    w_u8(actor_address + 0x6C9, 100);
    w_u8(actor_address + 0x6CA, 90);
    w_u32(actor_address + 0x2764, 0);
    hash = string_code(0x800CB608);
    option_initialize_textured_quad(actor_address, hash, actor_address + 0x6EC, -18, 39, 22, 49, 1, 0);
    w_u8(actor_address + 0x6F0, 100);
    w_u8(actor_address + 0x6F1, 160);
    w_u8(actor_address + 0x6F2, 135);
    w_u32(actor_address + 0x2768, 0);
    hash = string_code(0x800CB528);
    option_initialize_textured_quad(actor_address, hash, actor_address + 0x714, 90, 66, 146, 78, 1, 0);
    w_u8(actor_address + 0x718, 100);
    w_u8(actor_address + 0x719, 160);
    w_u8(actor_address + 0x71A, 135);
    w_u32(actor_address + 0x2758, 0);
    hash = string_code(0x800CB614);
    option_initialize_textured_quad(actor_address, hash, actor_address + 0x73C, -24, -44, 32, 13, 0, 0);
    w_u32(actor_address + 0x275C, 0);
    hash = string_code(0x800CB620);
    option_initialize_textured_quad(actor_address, hash, actor_address + 0x764, -51, -63, 49, 66, 1, 0);
    w_u32(actor_address + 0x2760, 0);
    hash = string_code(0x800CB628);
    option_initialize_textured_quad(actor_address, hash, actor_address + 0x78C, -35, -69, -11, -59, 1, 0);
    w_u8(actor_address + 0x790, 100);
    w_u8(actor_address + 0x791, 160);
    w_u8(actor_address + 0x792, 135);
    w_u32(actor_address + 0x2764, 0);
    hash = string_code(0x800CB630);
    option_initialize_textured_quad(actor_address, hash, actor_address + 0x7B4, 14, -69, 38, -59, 1, 0);
    w_u8(actor_address + 0x7B8, 70);
    w_u8(actor_address + 0x7B9, 100);
    w_u8(actor_address + 0x7BA, 90);
    w_u32(actor_address + 0x2768, 0);
    hash = string_code(0x800CB638);
    option_initialize_textured_quad(actor_address, hash, actor_address + 0x7DC, 63, -69, 87, -59, 1, 0);
    w_u8(actor_address + 0x7E0, 70);
    w_u8(actor_address + 0x7E1, 100);
    w_u8(actor_address + 0x7E2, 90);
    w_u32(actor_address + 0x276C, 0);
    hash = string_code(0x800CB640);
    option_initialize_textured_quad(actor_address, hash, actor_address + 0x804, 74, -18, 138, -11, 1, 0);
    w_u8(actor_address + 0x808, 100);
    w_u8(actor_address + 0x809, 160);
    w_u8(actor_address + 0x80A, 135);
    w_u32(actor_address + 0x2770, 0);
    hash = string_code(0x800CB64C);
    option_initialize_textured_quad(actor_address, hash, actor_address + 0x82C, -136, -18, -92, -11, 1, 0);
    w_u8(actor_address + 0x830, 100);
    w_u8(actor_address + 0x831, 160);
    w_u8(actor_address + 0x832, 135);
    w_u32(actor_address + 0x2774, 0);
    hash = string_code(0x800CB658);
    option_initialize_textured_quad(actor_address, hash, actor_address + 0x854, -136, 2, -84, 9, 1, 0);
    w_u8(actor_address + 0x858, 100);
    w_u8(actor_address + 0x859, 160);
    w_u8(actor_address + 0x85A, 135);
    w_u32(actor_address + 0x2778, 0);
    hash = string_code(0x800CB664);
    option_initialize_textured_quad(actor_address, hash, actor_address + 0x87C, 78, -39, 138, -32, 1, 0);
    w_u8(actor_address + 0x880, 100);
    w_u8(actor_address + 0x881, 160);
    w_u8(actor_address + 0x882, 135);
    w_u32(actor_address + 0x277C, 0);
    hash = string_code(0x800CB670);
    option_initialize_textured_quad(actor_address, hash, actor_address + 0x3CC, 0, 0, 0, 0, 1, 0);
    w_u32(actor_address + 0x26BC, 0);
    hash = string_code(0x800CB678);
    option_initialize_textured_quad(actor_address, hash, actor_address + 0x3F4, 0, 0, 0, 0, 1, 0);
    w_u32(actor_address + 0x26C0, 0);
    hash = string_code(0x800CB680);
    option_initialize_textured_quad(actor_address, hash, actor_address + 0x41C, 0, 0, 0, 0, 1, 0);
    w_u32(actor_address + 0x26C4, 0);
    hash = string_code(0x800CB688);
    option_initialize_textured_quad(actor_address, hash, actor_address + 0x444, 0, 0, 0, 0, 1, 0);
    w_u32(actor_address + 0x26C8, 0);
    hash = string_code(0x800CB690);
    option_initialize_textured_quad(actor_address, hash, actor_address + 0x46C, 0, 0, 0, 0, 1, 2);
    w_u32(actor_address + 0x26CC, 0);
    hash = string_code(0x800CB698);
    option_initialize_textured_quad(actor_address, hash, actor_address + 0x494, 0, 0, 0, 0, 1, 2);
    w_u32(actor_address + 0x26D0, 0);
    hash = string_code(0x800CB6A0);
    option_initialize_textured_quad(actor_address, hash, actor_address + 0x4BC, 0, 0, 0, 0, 1, 1);
    w_u32(actor_address + 0x26D4, 0);
    hash = string_code(0x800CB6A8);
    option_initialize_textured_quad(actor_address, hash, actor_address + 0x4E4, 0, 0, 0, 0, 1, 1);
    w_u32(actor_address + 0x26D8, 0);
    hash = string_code(0x800CB6B0);
    option_initialize_textured_quad(actor_address, hash, actor_address + 0x50C, 0, 0, 0, 0, 1, 3);
    w_u32(actor_address + 0x2654, 256);
    w_u32(actor_address + 0x26DC, 0);
    w_u32(actor_address + 0x2650, 768);
    w_u32(actor_address + 0x2658, 768);
    w_u32(actor_address + 0x265C, 275);
    if (gcl_get_option(101))
    {
        parameter = gcl_next_parameter();
        value = gcl_parameter_to_int(parameter);
        w_u32(actor_address + 0x8A4, value);
    }
    else
        w_u32(actor_address + 0x8A4, 0xFFFFFFFF);
    for (index = 0; index < 28; ++index)
    {
        parameter = gcl_next_parameter();
        value = gcl_parameter_to_string(parameter);
        record_address = actor_address + index * 224;
        w_u32(record_address + 0xE8C, value);
        w_u16(record_address + 0xE90, 0);
        option_initialize_font(actor_address, index);
    }
    w_u32(actor_address + 0x20, 0x800B2D60);
    w_u32(actor_address + 0x8A8, 0);
    w_u32(actor_address + 0x2644, 0);
    w_u32(actor_address + 0x2648, 0);
    w_u32(actor_address + 0x264C, 0);
    w_u32(actor_address + 0x2794, 0);
    for (index = 7; index > 0; --index)
        w_u32(actor_address + 0x8AC + (index - 1) * 4, 0);
    if (r_u16(0x800B751C) & 0x4000)
        w_u32(actor_address + 0x8B0, 1);
    if (r_u16(0x800B751C) & 0x2000)
        w_u32(actor_address + 0x8B8, 1);
    if (r_s16(0x800B751C) & 0x8000)
        w_u32(actor_address + 0x8B4, 1);
    if (r_u16(0x800B751C) & 0x1000)
        w_u32(actor_address + 0x264C, 1);
    if (r_u16(0x800B751C) & 1)
        w_u32(actor_address + 0x2648, 1);
    if (r_u16(0x800B751C) & 2)
        w_u32(actor_address + 0x2648, 2);
    for (index = 0; index < 28; ++index)
        option_update_text_record(actor_address, index);
    for (index = 0; index < 28; ++index)
        option_set_font_palette(actor_address, index, 0);
    controller = function_8008ef50(1);
    if (controller == 1)
        w_u32(actor_address + 0x2798, 1);
    else if (!controller || controller == 2)
        w_u32(actor_address + 0x2798, 0);
    value = r_u16(0x800B751C);
    w_u16(0x800B751C, value & 0xDFFF);
    w_u32(actor_address + 0x279C, 0);
    value = r_u16(0x800B751C);
    w_u32(0x800AE1BC, 0);
    w_u32(0x800AE1D4, 0);
    w_u32(actor_address + 0x27A4, (value & 8) != 0);
    return 0;
}

uint32 option_act(uint32 actor_address)
{
    static const uint32 menu_names[7] = { 0x800CB4E0, 0x800CB4EC, 0x800CB4F8, 0x800CB500, 0x800CB50C, 0x800CB518, 0x800CB528 };
    uint32 frame;
    uint32 phase_word;
    sint32 phase;
    uint32 ordering_address;
    uint32 controller;
    uint32 state;
    uint32 index;
    uint32 value;
    uint32 hash;
    uint32 moving_x;
    uint32 opposite_x;
    sint32 shade;
    sint32 step;
    sint32 q50;
    sint32 q56;
    sint32 q74;
    sint32 q44;
    sint32 q28;
    sint32 seven_step;
    sint32 five_step;

    FUNCTION_MARKER(0x800C8BF8, "option");
    frame = r_u32(0x800AE0A0);
    phase_word = r_u32(actor_address + 0x279C);
    phase = (sint32)phase_word;
    ordering_address = r_u32(0x800B4358 + frame * 4);
    controller = function_8008ef50(1);
    w_u32(actor_address + 0x2798, controller);
    if (controller == 2)
        w_u32(actor_address + 0x2798, 0);
    state = r_u32(actor_address + 0x8A8);
    if (!state)
    {
        if (phase < 9)
        {
            w_u32(actor_address + 0x2664, 256);
            w_u32(actor_address + 0x2660, 256);
            moving_x = 196 - phase_word * 30;
            opposite_x = phase_word * 30 - 284;
            w_u16(actor_address + 60, moving_x);
            w_u16(actor_address + 76, moving_x);
            w_u16(actor_address + 62, -12);
            w_u16(actor_address + 70, -12);
            w_u16(actor_address + 102, -12);
            w_u16(actor_address + 110, -12);
            w_u16(actor_address + 68, moving_x + 88);
            w_u16(actor_address + 78, 0);
            w_u16(actor_address + 84, moving_x + 88);
            w_u16(actor_address + 86, 0);
            w_u16(actor_address + 100, opposite_x);
            w_u16(actor_address + 108, phase_word * 30 - 196);
            w_u16(actor_address + 116, opposite_x);
            w_u16(actor_address + 118, 0);
            w_u16(actor_address + 124, phase_word * 30 - 196);
            w_u16(actor_address + 126, 0);
            if (phase == 1)
                function_8003483c(0, 63, 125);
        }
        else if (phase < 13)
        {
            goto advance_intro;
        }
        else if (phase < 29)
        {
            shade = phase < 17 ? 255 * (phase - 12) / 4 : phase < 25 ? 255 : 255 - 255 * (phase - 24) / 4;
            option_set_panel_geometry(actor_address, -44, -12, 88, 12, (uint32)shade, 0);
        }
        else if (phase < 33)
        {
            shade = -12 - 20 * (phase - 28);
            w_u16(actor_address + 62, shade);
            w_u16(actor_address + 70, shade);
            w_u16(actor_address + 60, -44);
            w_u16(actor_address + 68, 44);
            w_u16(actor_address + 76, -44);
            w_u16(actor_address + 78, shade + 12);
            w_u16(actor_address + 84, 44);
            w_u16(actor_address + 86, shade + 12);
            w_u16(actor_address + 100, -44);
            w_u16(actor_address + 102, shade);
            w_u16(actor_address + 108, 44);
            w_u16(actor_address + 110, shade);
            w_u16(actor_address + 116, -44);
            w_u16(actor_address + 118, shade + 12);
            w_u16(actor_address + 124, 44);
            w_u16(actor_address + 126, shade + 12);
        }
        else if (phase < 37)
        {
            /* Background geometry */
            w_u32(actor_address + 0x26B4, 768);
            w_u32(actor_address + 0x26B8, 768);
            w_u16(actor_address + 900, -160);
            w_u16(actor_address + 916, -160);
            w_u16(actor_address + 902, -112);
            w_u16(actor_address + 908, 0);
            w_u16(actor_address + 910, -112);
            w_u16(actor_address + 918, 112);
            w_u16(actor_address + 924, 0);
            w_u16(actor_address + 926, 112);
            w_u16(actor_address + 940, 0);
            w_u16(actor_address + 942, -112);
            w_u16(actor_address + 948, 160);
            w_u16(actor_address + 950, -112);
            w_u16(actor_address + 956, 0);
            w_u16(actor_address + 958, 112);
            w_u16(actor_address + 964, 160);
            w_u16(actor_address + 966, 112);
            goto fade_background;
        }
        else if (phase < 43)
        {
            for (index = 9; index > 0; --index)
                w_u32(actor_address + 0x2660 + (index - 1) * 4, 256);
            if (!r_u32(actor_address + 0x2798))
            {
                w_u32(actor_address + 0x2670, 0);
                w_u32(actor_address + 0x2674, 0);
            }
            step = phase - 36;
            q50 = 50 * step / 6;
            q56 = 56 * step / 6;
            q74 = 74 * step / 6;
            q44 = 44 * step / 6;
            q28 = 28 * step / 6;
            seven_step = 7 * step;
            five_step = 5 * step;
            shade = (phase - 32) * 128 / 10;
            w_u16(actor_address + 0x8E, -60);
            w_u16(actor_address + 0x96, -60);
            w_u16(actor_address + 0x9E, -48);
            w_u16(actor_address + 0xA6, -48);
            w_u16(actor_address + 0xB6, -44);
            w_u16(actor_address + 0xBE, -44);
            w_u16(actor_address + 0xC6, -32);
            w_u16(actor_address + 0xCE, -32);
            w_u16(actor_address + 0xDE, -28);
            w_u16(actor_address + 0xE6, -28);
            w_u8(actor_address + 0x88, 100);
            w_u8(actor_address + 0x89, 160);
            w_u8(actor_address + 0x8A, 135);
            w_u8(actor_address + 0xB0, 100);
            w_u8(actor_address + 0xB1, 160);
            w_u8(actor_address + 0xB2, 135);
            w_u8(actor_address + 0xD8, 100);
            w_u8(actor_address + 0xD9, 160);
            w_u8(actor_address + 0xDA, 135);
            w_u16(actor_address + 0xEE, -16);
            w_u16(actor_address + 0xF6, -16);
            w_u16(actor_address + 0x8C, -q50);
            w_u16(actor_address + 0x94, q50);
            w_u16(actor_address + 0x9C, -q50);
            w_u16(actor_address + 0xA4, q50);
            w_u16(actor_address + 0xBC, seven_step);
            w_u16(actor_address + 0xCC, seven_step);
            w_u16(actor_address + 0xB4, -seven_step);
            w_u16(actor_address + 0xC4, -seven_step);
            w_u16(actor_address + 0xDC, -q56);
            w_u16(actor_address + 0xE4, q56);
            w_u16(actor_address + 0xEC, -q56);
            w_u16(actor_address + 0xF4, q56);
            w_u16(actor_address + 0x104, -q74);
            w_u16(actor_address + 0x114, -q74);
            w_u16(actor_address + 0x116, 0);
            w_u16(actor_address + 0x11E, 0);
            w_u8(actor_address + 0x100, 100);
            w_u8(actor_address + 0x101, 160);
            w_u8(actor_address + 0x102, 135);
            w_u8(actor_address + 0x128, 100);
            w_u8(actor_address + 0x129, 160);
            w_u8(actor_address + 0x12A, 135);
            w_u8(actor_address + 0x150, 100);
            w_u8(actor_address + 0x151, 160);
            w_u8(actor_address + 0x152, 135);
            w_u16(actor_address + 0x106, -12);
            w_u16(actor_address + 0x10E, -12);
            w_u16(actor_address + 0x12E, 14);
            w_u16(actor_address + 0x136, 14);
            w_u16(actor_address + 0x13E, 26);
            w_u16(actor_address + 0x146, 26);
            w_u16(actor_address + 0x156, 30);
            w_u16(actor_address + 0x15E, 30);
            w_u16(actor_address + 0x166, 42);
            w_u16(actor_address + 0x16E, 42);
            w_u16(actor_address + 0x10C, q74);
            w_u16(actor_address + 0x11C, q74);
            w_u16(actor_address + 0x12C, -five_step);
            w_u16(actor_address + 0x134, five_step);
            w_u16(actor_address + 0x13C, -five_step);
            w_u16(actor_address + 0x144, five_step);
            w_u16(actor_address + 0x154, -q44);
            w_u16(actor_address + 0x15C, q44);
            w_u16(actor_address + 0x164, -q44);
            w_u16(actor_address + 0x16C, q44);
            w_u16(actor_address + 0x17C, -q28);
            w_u16(actor_address + 0x17E, 56);
            w_u16(actor_address + 0x186, 56);
            w_u16(actor_address + 0x184, q28);
            w_u16(actor_address + 0x18C, -q28);
            w_u16(actor_address + 0x18E, 68);
            w_u16(actor_address + 0x194, q28);
            w_u16(actor_address + 0x196, 68);
            w_u8(actor_address + 0x178, 100);
            w_u8(actor_address + 0x179, 160);
            w_u8(actor_address + 0x17A, 135);
            w_u8(actor_address + 0x380, shade);
            w_u8(actor_address + 0x381, shade);
            w_u8(actor_address + 0x382, shade);
            w_u8(actor_address + 0x3A8, shade);
            w_u8(actor_address + 0x3A9, shade);
            w_u8(actor_address + 0x3AA, shade);
            goto advance_intro;
        }
        else if (phase == 43)
        {
            for (index = 9; index > 0; --index)
                w_u32(actor_address + 0x2660 + (index - 1) * 4, 256);
            if (!r_u32(actor_address + 0x2798))
            {
                w_u32(actor_address + 0x2670, 0);
                w_u32(actor_address + 0x2674, 0);
            }
            for (index = 0; index < 7; ++index)
            {
                hash = string_code(menu_names[index]);
                set_quad_texture(hash, actor_address + 132 + index * 40);
            }
        }
        else if (phase <= 46)
        {
            for (index = (uint32)(phase - 44) * 2 + 11; index > 0; --index)
                w_u32(actor_address + 0x2660 + (index - 1) * 4, 256);
            controller = r_u32(actor_address + 0x2798);
            for (index = 0; index < (uint32)(phase - 43); ++index)
                w_u32(actor_address + 0x26A4 + index * 4, 256);
            if (!controller)
            {
                w_u32(actor_address + 0x2670, 0);
                w_u32(actor_address + 0x2674, 0);
                w_u32(actor_address + 0x2694, 0);
                w_u32(actor_address + 0x2698, 0);
                w_u32(actor_address + 0x269C, 0);
                w_u32(actor_address + 0x26A0, 0);
                if (phase == 46)
                    w_u32(actor_address + 0x26AC, 0);
            }
            else if (controller == 2)
                w_u32(actor_address + 0x26A0, 0);
            if (phase == 44)
            {
                if (!r_u32(actor_address + 0x8B0))
                {
                    hash = string_code(0x800CB44C);
                    set_quad_texture(hash, actor_address + 412);
                    w_u16(actor_address + 0x1A4, -136);
                    w_u16(actor_address + 0x1B4, -136);
                    w_u16(actor_address + 0x1D4, 140);
                    w_u16(actor_address + 0x1E4, 140);
                    w_u8(actor_address + 0x1C8, 70);
                    w_u8(actor_address + 0x1CA, 90);
                    w_u16(actor_address + 0x2E6, -55);
                    w_u16(actor_address + 0x2EE, -55);
                    w_u16(actor_address + 0x1A6, -60);
                    w_u16(actor_address + 0x1AC, -96);
                    w_u16(actor_address + 0x1AE, -60);
                    w_u16(actor_address + 0x1B6, -48);
                    w_u16(actor_address + 0x1BC, -96);
                    w_u16(actor_address + 0x1BE, -48);
                    w_u8(actor_address + 0x1A0, 100);
                    w_u8(actor_address + 0x1A1, 160);
                    w_u8(actor_address + 0x1A2, 135);
                    w_u16(actor_address + 0x1CC, 92);
                    w_u16(actor_address + 0x1CE, -60);
                    w_u16(actor_address + 0x1D6, -60);
                    w_u16(actor_address + 0x1DC, 92);
                    w_u16(actor_address + 0x1DE, -48);
                    w_u16(actor_address + 0x1E6, -48);
                    w_u8(actor_address + 0x1C9, 100);
                    w_u16(actor_address + 0x2E4, -96);
                    w_u16(actor_address + 0x2EC, -48);
                    w_u16(actor_address + 0x2F4, -96);
                    w_u16(actor_address + 0x2F6, -53);
                    w_u16(actor_address + 0x2FC, -48);
                    w_u16(actor_address + 0x2FE, -53);
                    w_u8(actor_address + 0x2E0, 100);
                    w_u8(actor_address + 0x2E1, 160);
                    w_u8(actor_address + 0x2E2, 135);
                }
                else
                {
                    w_u8(actor_address + 0x1A0, 70);
                    w_u8(actor_address + 0x1A2, 90);
                    w_u16(actor_address + 0x1A4, -136);
                    w_u16(actor_address + 0x1B4, -136);
                    w_u16(actor_address + 0x1AC, -96);
                    w_u16(actor_address + 0x1BC, -96);
                    w_u8(actor_address + 0x1A1, 100);
                    w_u16(actor_address + 0x1A6, -60);
                    w_u16(actor_address + 0x1AE, -60);
                    w_u16(actor_address + 0x1B6, -48);
                    w_u16(actor_address + 0x1BE, -48);
                    w_u16(actor_address + 0x1CC, 92);
                    w_u16(actor_address + 0x1CE, -60);
                    w_u16(actor_address + 0x1D4, 140);
                    w_u16(actor_address + 0x1D6, -60);
                    w_u16(actor_address + 0x1DC, 92);
                    w_u16(actor_address + 0x1DE, -48);
                    w_u16(actor_address + 0x1E4, 140);
                    w_u16(actor_address + 0x1E6, -48);
                    w_u8(actor_address + 0x1C8, 100);
                    w_u8(actor_address + 0x1C9, 160);
                    w_u8(actor_address + 0x1CA, 135);
                    hash = string_code(0x800CB45C);
                    set_quad_texture(hash, actor_address + 452);
                    w_u16(actor_address + 0x2E6, -55);
                    w_u16(actor_address + 0x2EE, -55);
                    w_u16(actor_address + 0x2E4, 48);
                    w_u16(actor_address + 0x2EC, 92);
                    w_u16(actor_address + 0x2F4, 48);
                    w_u16(actor_address + 0x2F6, -53);
                    w_u16(actor_address + 0x2FC, 92);
                    w_u16(actor_address + 0x2FE, -53);
                    w_u8(actor_address + 0x2E0, 100);
                    w_u8(actor_address + 0x2E1, 160);
                    w_u8(actor_address + 0x2E2, 135);
                }
            }
            else if (phase == 45)
            {
                if (!r_u32(actor_address + 0x8B4))
                {
                    hash = string_code(0x800CB464);
                    set_quad_texture(hash, actor_address + 492);
                    w_u16(actor_address + 0x1F4, -152);
                    w_u16(actor_address + 0x204, -152);
                    w_u16(actor_address + 0x224, 156);
                    w_u16(actor_address + 0x234, 156);
                    w_u8(actor_address + 0x218, 70);
                    w_u8(actor_address + 0x21A, 90);
                    w_u16(actor_address + 0x206, -32);
                    w_u16(actor_address + 0x20E, -32);
                    w_u16(actor_address + 0x22E, -32);
                    w_u16(actor_address + 0x236, -32);
                    w_u16(actor_address + 0x30E, -39);
                    w_u16(actor_address + 0x316, -39);
                    w_u16(actor_address + 0x1F6, -44);
                    w_u16(actor_address + 0x1FC, -80);
                    w_u16(actor_address + 0x1FE, -44);
                    w_u16(actor_address + 0x20C, -80);
                    w_u8(actor_address + 0x1F0, 100);
                    w_u8(actor_address + 0x1F1, 160);
                    w_u8(actor_address + 0x1F2, 135);
                    w_u16(actor_address + 0x21C, 76);
                    w_u16(actor_address + 0x21E, -44);
                    w_u16(actor_address + 0x226, -44);
                    w_u16(actor_address + 0x22C, 76);
                    w_u8(actor_address + 0x219, 100);
                    w_u16(actor_address + 0x30C, -80);
                    w_u16(actor_address + 0x314, -42);
                    w_u16(actor_address + 0x31C, -80);
                    w_u16(actor_address + 0x31E, -37);
                    w_u16(actor_address + 0x324, -42);
                    w_u16(actor_address + 0x326, -37);
                    w_u8(actor_address + 0x308, 100);
                    w_u8(actor_address + 0x309, 160);
                    w_u8(actor_address + 0x30A, 135);
                }
                else
                {
                    w_u16(actor_address + 0x1F4, -152);
                    w_u16(actor_address + 0x204, -152);
                    w_u16(actor_address + 0x1FC, -80);
                    w_u16(actor_address + 0x20C, -80);
                    w_u8(actor_address + 0x1F0, 70);
                    w_u8(actor_address + 0x1F2, 90);
                    w_u16(actor_address + 0x1F6, -44);
                    w_u16(actor_address + 0x1FE, -44);
                    w_u16(actor_address + 0x206, -32);
                    w_u16(actor_address + 0x20E, -32);
                    w_u8(actor_address + 0x1F1, 100);
                    w_u16(actor_address + 0x21C, 76);
                    w_u16(actor_address + 0x21E, -44);
                    w_u16(actor_address + 0x224, 156);
                    w_u16(actor_address + 0x226, -44);
                    w_u16(actor_address + 0x22C, 76);
                    w_u16(actor_address + 0x22E, -32);
                    w_u16(actor_address + 0x234, 156);
                    w_u16(actor_address + 0x236, -32);
                    w_u8(actor_address + 0x218, 100);
                    w_u8(actor_address + 0x219, 160);
                    w_u8(actor_address + 0x21A, 135);
                    hash = string_code(0x800CB484);
                    set_quad_texture(hash, actor_address + 532);
                    w_u16(actor_address + 0x30E, -39);
                    w_u16(actor_address + 0x316, -39);
                    w_u16(actor_address + 0x30C, 42);
                    w_u16(actor_address + 0x314, 76);
                    w_u16(actor_address + 0x31C, 42);
                    w_u16(actor_address + 0x31E, -37);
                    w_u16(actor_address + 0x324, 76);
                    w_u16(actor_address + 0x326, -37);
                    w_u8(actor_address + 0x308, 100);
                    w_u8(actor_address + 0x309, 160);
                    w_u8(actor_address + 0x30A, 135);
                }
            }
            else
            {
                if (!r_u32(actor_address + 0x8B8))
                {
                    hash = string_code(0x800CB44C);
                    set_quad_texture(hash, actor_address + 572);
                    w_u16(actor_address + 0x244, -136);
                    w_u16(actor_address + 0x254, -136);
                    w_u16(actor_address + 0x274, 140);
                    w_u16(actor_address + 0x284, 140);
                    w_u8(actor_address + 0x268, 70);
                    w_u8(actor_address + 0x26A, 90);
                    w_u16(actor_address + 0x256, -16);
                    w_u16(actor_address + 0x25E, -16);
                    w_u16(actor_address + 0x27E, -16);
                    w_u16(actor_address + 0x286, -16);
                    w_u16(actor_address + 0x336, -23);
                    w_u16(actor_address + 0x33E, -23);
                    w_u16(actor_address + 0x246, -28);
                    w_u16(actor_address + 0x24C, -96);
                    w_u16(actor_address + 0x24E, -28);
                    w_u16(actor_address + 0x25C, -96);
                    w_u8(actor_address + 0x240, 100);
                    w_u8(actor_address + 0x241, 160);
                    w_u8(actor_address + 0x242, 135);
                    w_u16(actor_address + 0x26C, 92);
                    w_u16(actor_address + 0x26E, -28);
                    w_u16(actor_address + 0x276, -28);
                    w_u16(actor_address + 0x27C, 92);
                    w_u8(actor_address + 0x269, 100);
                    w_u16(actor_address + 0x334, -96);
                    w_u16(actor_address + 0x33C, -55);
                    w_u16(actor_address + 0x344, -96);
                    w_u16(actor_address + 0x346, -21);
                    w_u16(actor_address + 0x34C, -55);
                    w_u16(actor_address + 0x34E, -21);
                    w_u8(actor_address + 0x330, 100);
                    w_u8(actor_address + 0x331, 160);
                    w_u8(actor_address + 0x332, 135);
                }
                else
                {
                    w_u16(actor_address + 0x244, -136);
                    w_u16(actor_address + 0x254, -136);
                    w_u16(actor_address + 0x24C, -96);
                    w_u16(actor_address + 0x25C, -96);
                    w_u8(actor_address + 0x240, 70);
                    w_u8(actor_address + 0x242, 90);
                    w_u16(actor_address + 0x246, -28);
                    w_u16(actor_address + 0x24E, -28);
                    w_u16(actor_address + 0x256, -16);
                    w_u16(actor_address + 0x25E, -16);
                    w_u8(actor_address + 0x241, 100);
                    w_u16(actor_address + 0x26C, 92);
                    w_u16(actor_address + 0x26E, -28);
                    w_u16(actor_address + 0x274, 140);
                    w_u16(actor_address + 0x276, -28);
                    w_u16(actor_address + 0x27C, 92);
                    w_u16(actor_address + 0x27E, -16);
                    w_u16(actor_address + 0x284, 140);
                    w_u16(actor_address + 0x286, -16);
                    w_u8(actor_address + 0x268, 100);
                    w_u8(actor_address + 0x269, 160);
                    w_u8(actor_address + 0x26A, 135);
                    hash = string_code(0x800CB45C);
                    set_quad_texture(hash, actor_address + 612);
                    w_u16(actor_address + 0x336, -23);
                    w_u16(actor_address + 0x33E, -23);
                    w_u16(actor_address + 0x334, 55);
                    w_u16(actor_address + 0x33C, 92);
                    w_u16(actor_address + 0x344, 55);
                    w_u16(actor_address + 0x346, -21);
                    w_u16(actor_address + 0x34C, 92);
                    w_u16(actor_address + 0x34E, -21);
                    w_u8(actor_address + 0x330, 100);
                    w_u8(actor_address + 0x331, 160);
                    w_u8(actor_address + 0x332, 135);
                }
            }
        }
        else if (phase == 47)
        {
            for (index = 21; index > 0; --index)
                w_u32(actor_address + 0x2660 + (index - 1) * 4, 256);
            controller = r_u32(actor_address + 0x2798);
            if (!controller)
            {
                w_u32(actor_address + 0x2670, 0);
                w_u32(actor_address + 0x2674, 0);
                w_u32(actor_address + 0x2694, 0);
                w_u32(actor_address + 0x2698, 0);
                w_u32(actor_address + 0x269C, 0);
                w_u32(actor_address + 0x26A0, 0);
                w_u32(actor_address + 0x26AC, 0);
                w_u32(actor_address + 0x26B0, 0);
            }
            else if (controller == 2)
                w_u32(actor_address + 0x26A0, 0);
            if (!r_u32(actor_address + 0x8BC))
            {
                w_u16(actor_address + 0x294, -144);
                w_u16(actor_address + 0x2A4, -144);
                w_u16(actor_address + 0x2C4, 152);
                w_u16(actor_address + 0x2D4, 152);
                w_u16(actor_address + 0x296, -12);
                w_u16(actor_address + 0x29E, -12);
                w_u16(actor_address + 0x2BE, -12);
                w_u16(actor_address + 0x2C6, -12);
                w_u16(actor_address + 0x35E, -7);
                w_u16(actor_address + 0x366, -7);
                w_u16(actor_address + 0x29C, -88);
                w_u16(actor_address + 0x2A6, 0);
                w_u16(actor_address + 0x2AC, -88);
                w_u16(actor_address + 0x2AE, 0);
                w_u8(actor_address + 0x290, 70);
                w_u8(actor_address + 0x291, 100);
                w_u8(actor_address + 0x292, 90);
                w_u16(actor_address + 0x2BC, 80);
                w_u16(actor_address + 0x2CC, 80);
                w_u16(actor_address + 0x2CE, 0);
                w_u16(actor_address + 0x2D6, 0);
                w_u8(actor_address + 0x2B8, 70);
                w_u8(actor_address + 0x2B9, 100);
                w_u8(actor_address + 0x2BA, 90);
                w_u16(actor_address + 0x35C, -88);
                w_u16(actor_address + 0x364, -74);
                w_u16(actor_address + 0x36C, -88);
                w_u16(actor_address + 0x36E, -5);
                w_u16(actor_address + 0x374, -74);
                w_u16(actor_address + 0x376, -5);
            }
            else
            {
                w_u16(actor_address + 0x294, -144);
                w_u16(actor_address + 0x2A4, -144);
                w_u16(actor_address + 0x29C, -88);
                w_u16(actor_address + 0x2AC, -88);
                w_u16(actor_address + 0x296, -12);
                w_u16(actor_address + 0x29E, -12);
                w_u16(actor_address + 0x2BE, -12);
                w_u16(actor_address + 0x2C6, -12);
                w_u16(actor_address + 0x2C4, 152);
                w_u16(actor_address + 0x2D4, 152);
                w_u16(actor_address + 0x35E, -7);
                w_u16(actor_address + 0x366, -7);
                w_u16(actor_address + 0x2A6, 0);
                w_u16(actor_address + 0x2AE, 0);
                w_u8(actor_address + 0x290, 70);
                w_u8(actor_address + 0x291, 100);
                w_u8(actor_address + 0x292, 90);
                w_u16(actor_address + 0x2BC, 80);
                w_u16(actor_address + 0x2CC, 80);
                w_u16(actor_address + 0x2CE, 0);
                w_u16(actor_address + 0x2D6, 0);
                w_u8(actor_address + 0x2B8, 70);
                w_u8(actor_address + 0x2B9, 100);
                w_u8(actor_address + 0x2BA, 90);
                w_u16(actor_address + 0x35C, 74);
                w_u16(actor_address + 0x364, 80);
                w_u16(actor_address + 0x36C, 74);
                w_u16(actor_address + 0x36E, -5);
                w_u16(actor_address + 0x374, 80);
                w_u16(actor_address + 0x376, -5);
            }
        }
        else if (phase < 52)
        {
            shade = 255 * (phase - 47) / 4;
            option_set_panel_geometry(actor_address, -50, -60, 100, 12, (uint32)shade, 1);
            if (r_u32(actor_address + 0x279C) == 51)
                w_u32(actor_address + 0x8A8, 1);
        }
        goto advance_intro;
    }
    if (state == 6 || state == 8)
    {
        option_update_menu(actor_address);
        option_draw_menu_text(actor_address, ordering_address);
    }
    else if (state >= 1 && state <= 9)
    {
        option_update_menu(actor_address);
        option_draw_menu_text(actor_address, ordering_address);
        state = r_u32(actor_address + 0x8A8);
        if (state == 6 || state == 8)
        {
            for (index = 0; index < 23; ++index)
            {
                value = r_u32(actor_address + 0x2660 + index * 4);
                w_u32(actor_address + 0x26E0 + index * 4, value);
            }
        }
        controller = r_u32(actor_address + 0x2798);
        if (!controller)
        {
            state = r_u32(actor_address + 0x8A8);
            if (state - 3 < 2)
            {
                w_u32(actor_address + 0x8A8, 1);
                hash = string_code(0x800CB4F8);
                set_quad_texture(hash, actor_address + 212);
                hash = string_code(0x800CB500);
                set_quad_texture(hash, actor_address + 252);
                hash = string_code(0x800CB4E0);
                set_quad_texture(hash, actor_address + 132);
                option_set_panel_geometry(actor_address, -50, -60, 100, 12, 255, 1);
            }
        }
        else if (controller == 2)
        {
            if (r_u32(actor_address + 0x8BC) == 1)
                w_u32(actor_address + 0x8BC, 0);
        }
        if (controller <= 2)
        {
            for (index = 21; index > 0; --index)
                w_u32(actor_address + 0x2660 + (index - 1) * 4, 256);
            w_u32(actor_address + 0x26B4, 768);
            w_u32(actor_address + 0x26B8, 768);
            if (!controller)
            {
                w_u32(actor_address + 0x2670, 0);
                w_u32(actor_address + 0x2674, 0);
                w_u32(actor_address + 0x2694, 0);
                w_u32(actor_address + 0x2698, 0);
                w_u32(actor_address + 0x269C, 0);
                w_u32(actor_address + 0x26A0, 0);
                w_u32(actor_address + 0x26AC, 0);
                w_u32(actor_address + 0x26B0, 0);
            }
            else if (controller == 2)
                w_u32(actor_address + 0x26A0, 0);
        }
        state = r_u32(actor_address + 0x8A8);
        if (state == 6 || state == 8)
        {
            for (index = 23; index > 0; --index)
                w_u32(actor_address + 0x2660 + (index - 1) * 4, 0);
        }
    }
    else if (state == 10)
    {
        phase_word = r_u32(actor_address + 0x279C) + 1;
        w_u32(actor_address + 0x279C, phase_word);
        if ((sint32)phase_word >= 17)
        {
            value = r_u16(0x800B751C);
            w_u16(0x800B751C, value | 0x10);
            value = r_u32(actor_address + 0x8A4);
            gcl_exec_procedure(value, 0, NULL);
            request_actor_destruction(actor_address);
        }
    }
    goto draw_packets;

fade_background:
    shade = (phase - 32) * 128 / 10;
    w_u8(actor_address + 896, shade);
    w_u8(actor_address + 897, shade);
    w_u8(actor_address + 898, shade);
    w_u8(actor_address + 936, shade);
    w_u8(actor_address + 937, shade);
    w_u8(actor_address + 938, shade);

advance_intro:
    value = r_u32(actor_address + 0x279C);
    w_u32(actor_address + 0x279C, value + 1);

draw_packets:
    option_update_selection_highlight(actor_address);
    return option_copy_draw_packets(actor_address);
}

uint32 option_update_menu(uint32 actor_address)
{
    uint32 state;
    uint32 input_address;
    uint32 buttons;
    uint32 held_buttons;
    uint32 current_state;
    uint32 selection;
    uint32 value;
    uint32 flags;
    uint32 base_flags;
    uint32 command;
    uint32 result;
    sint32 layout;

    FUNCTION_MARKER(0x800C7E10, "option");
    state = r_u32(actor_address + 0x8A8);
    input_address = r_u32(actor_address + 0x20);
    buttons = r_u16(input_address + 2);
    held_buttons = r_u16(input_address);
    switch (state)
    {
    case 1:
    case 2:
    case 3:
        if (buttons & 0x2000)
        {
            current_state = r_u32(actor_address + 0x8A8);
            selection = r_u32(actor_address + 0x8AC + current_state * 4);
            if (selection)
                return selection;
            goto toggle_setting;
        }
        if (buttons & 0x8000)
        {
            current_state = r_u32(actor_address + 0x8A8);
            selection = r_u32(actor_address + 0x8AC + current_state * 4);
            if (selection != 1)
                return 1;
            goto toggle_setting;
        }
        if (state != 1 && (buttons & 0x1000))
            goto previous_item;
        if (buttons & 0x4000)
            goto next_item;
        if (buttons & 0x40)
            goto commit_settings;
        return 0;
    case 4:
        if (held_buttons & 0x2000)
        {
            current_state = r_u32(actor_address + 0x8A8);
            w_u32(actor_address + 0x2794, 1);
            selection = r_u32(actor_address + 0x8AC + current_state * 4);
            if (selection)
                return selection;
            return (uint32)option_toggle_setting(actor_address);
        }
        if (held_buttons & 0x8000)
        {
            current_state = r_u32(actor_address + 0x8A8);
            w_u32(actor_address + 0x2794, 1);
            selection = r_u32(actor_address + 0x8AC + current_state * 4);
            if (selection != 1)
                return selection;
            return (uint32)option_toggle_setting(actor_address);
        }
        if (buttons & 0x1000)
            goto previous_item;
        if (buttons & 0x4000)
            goto next_item;
        if (buttons & 0x40)
            goto commit_settings;
        return 0;
    case 5:
    case 7:
        if (buttons & 0x1000)
            goto previous_item;
        if (buttons & 0x4000)
            goto next_item;
        if (buttons & 0x20)
        {
            option_change_menu_state(actor_address, 2);
            return function_8003483c(0, 63, 32);
        }
        if (buttons & 0x40)
            goto commit_settings;
        return 0;
    case 6:
        if (buttons & 0x60)
        {
            option_change_menu_state(actor_address, 3);
            return function_8003483c(0, 63, 33);
        }
        return 0;
    case 8:
        return option_update_category_input(actor_address);
    case 9:
        if (buttons & 0x860)
            goto commit_settings;
        if (buttons & 0x1000)
            goto previous_item;
        return 0;
    case 10:
        goto clear_overrides;
    default:
        return (state - 1) << 2;
    }

toggle_setting:
    option_toggle_setting(actor_address);
    return function_8003483c(0, 63, 127);

previous_item:
    option_change_menu_state(actor_address, 0);
    return function_8003483c(0, 63, 31);

next_item:
    option_change_menu_state(actor_address, 1);
    return function_8003483c(0, 63, 31);

commit_settings:
    function_8003483c(0, 63, 33);
    value = r_u32(actor_address + 0x8B4);
    command = value ? 0xFF000005 : 0xFF000006;
    function_80034b24(command, 0);
    value = r_u32(actor_address + 0x8B8);
    flags = r_u16(0x800B751C);
    w_u16(0x800B751C, value == 1 ? flags | 0x2000 : flags & 0xDFFF);
    if (!r_u32(actor_address + 0x2798))
    {
        flags = r_u16(0x800B751C);
        w_u16(0x800B751C, flags | 0x2000);
    }
    value = r_u32(actor_address + 0x8B4);
    flags = r_u16(0x800B751C);
    w_u16(0x800B751C, value == 1 ? flags | 0x8000 : flags & 0x7FFF);
    value = r_u32(actor_address + 0x8B0);
    flags = r_u16(0x800B751C);
    w_u16(0x800B751C, value == 1 ? flags | 0x4000 : flags & 0xBFFF);
    layout = r_s32(actor_address + 0x2648);
    if (layout >= 0 && layout <= 2)
    {
        flags = r_u16(0x800B751C);
        base_flags = flags & 0xEFF8;
        w_u16(0x800B751C, base_flags | (uint32)layout);
        if (r_u32(actor_address + 0x27A4))
            w_u16(0x800B751C, base_flags | (uint32)layout | 8);
    }
    value = r_u32(actor_address + 0x264C);
    flags = r_u16(0x800B751C);
    w_u16(0x800B751C, value == 1 ? flags | 0x1000 : flags & 0xEFFF);
    w_u32(actor_address + 0x279C, 0);
    w_u32(actor_address + 0x8A8, 10);

clear_overrides:
    w_u32(0x800AE1BC, 0);
    w_u32(0x800AE1D4, 0);
    function_8008ee9c(1, 0);
    result = function_8008eee8(1, 0);
    w_u32(actor_address + 0x2794, 0);
    return result;
}

uint32 option_change_menu_state(uint32 actor_address, uint32 direction)
{
    uint32 state;
    uint32 next_state;
    uint32 index;
    uint32 value;
    uint32 result;

    FUNCTION_MARKER(0x800C766C, "option");
    state = r_u32(actor_address + 0x8A8);
    switch (state)
    {
    case 1:
        goto select_second;
    case 2:
        if (!direction)
        {
            result = option_set_panel_geometry(actor_address, -50, -60, 100, 12, 255, 1);
            w_u32(actor_address + 0x8A8, 1);
            return result;
        }
        if (r_u32(actor_address + 0x2798))
        {
            option_set_panel_geometry(actor_address, -56, -28, 112, 12, 255, 1);
            next_state = 3;
            break;
        }
        goto select_fifth;
    case 3:
        if (!direction)
            goto select_second;
        goto select_fourth;
    case 4:
        if (!direction)
        {
            option_set_panel_geometry(actor_address, -56, -28, 112, 12, 255, 1);
            next_state = 3;
        }
        else
        {
            option_set_panel_geometry(actor_address, -30, 14, 60, 12, 255, 1);
            next_state = 5;
        }
        w_u32(actor_address + 0x8A8, next_state);
        w_u8(actor_address + 0x358, 0);
        w_u8(actor_address + 0x359, 0);
        w_u8(actor_address + 0x35A, 0);
        return next_state;
    case 5:
        if (!direction)
        {
            if (!r_u32(actor_address + 0x2798))
                goto select_second;
            goto select_fourth;
        }
        if (direction == 1)
            goto select_seventh;
        option_set_panel_geometry(actor_address, 90, 86, 54, 12, 255, 1);
        w_u32(actor_address + 0x8A8, 6);
        w_u32(actor_address + 0x273C, 768);
        w_u32(actor_address + 0x2740, 768);
        w_u32(actor_address + 0x2744, 256);
        w_u32(actor_address + 0x2748, 256);
        w_u32(actor_address + 0x274C, 512);
        return 512;
    case 6:
        for (index = 5; index > 0; --index)
            w_u32(actor_address + 0x273C + (index - 1) * 4, 0);
        for (index = 0; index < 23; ++index)
        {
            value = r_u32(actor_address + 0x26E0 + index * 4);
            w_u32(actor_address + 0x2660 + index * 4, value);
        }
        goto select_fifth;
    case 7:
        if (!direction)
            goto select_fifth;
        if (direction == 1)
        {
            option_set_panel_geometry(actor_address, -28, 56, 56, 12, 255, 1);
            next_state = 9;
            break;
        }
        option_set_panel_geometry(actor_address, -149, -70, 88, 12, 255, 1);
        w_u32(actor_address + 0x8A8, 8);
        w_u32(actor_address + 0x2750, 768);
        w_u32(actor_address + 0x2754, 768);
        w_u32(actor_address + 0x2644, 0);
        w_u32(actor_address + 0x27A4, 1);
        for (index = 0; index < 6; ++index)
            w_u32(actor_address + 0x2758 + index * 4, 256);
        w_u32(actor_address + 0x2770, 512);
        for (index = 0; index < 8; ++index)
            w_u32(actor_address + 0x2774 + index * 4, 256);
        option_update_layout(actor_address);
        return option_update_toggle_highlight(actor_address);
    case 8:
        for (index = 17; index > 0; --index)
            w_u32(actor_address + 0x2750 + (index - 1) * 4, 0);
        for (index = 0; index < 23; ++index)
        {
            value = r_u32(actor_address + 0x26E0 + index * 4);
            w_u32(actor_address + 0x2660 + index * 4, value);
        }
        goto select_seventh;
    case 9:
        goto select_seventh;
    default:
        return 0;
    }
    w_u32(actor_address + 0x8A8, next_state);
    return next_state;

select_second:
    option_set_panel_geometry(actor_address, -42, -44, 84, 12, 255, 1);
    w_u32(actor_address + 0x8A8, 2);
    return 2;

select_fourth:
    option_set_panel_geometry(actor_address, -74, -12, 148, 12, 255, 1);
    w_u32(actor_address + 0x8A8, 4);
    w_u8(actor_address + 0x358, 100);
    w_u8(actor_address + 0x359, 160);
    w_u8(actor_address + 0x35A, 135);
    return 135;

select_fifth:
    option_set_panel_geometry(actor_address, -30, 14, 60, 12, 255, 1);
    w_u32(actor_address + 0x8A8, 5);
    return 5;

select_seventh:
    option_set_panel_geometry(actor_address, -44, 30, 88, 12, 255, 1);
    w_u32(actor_address + 0x8A8, 7);
    return 7;
}

uint32 option_update_category_input(uint32 actor_address)
{
    uint32 input_address;
    uint32 buttons;
    uint32 selection;
    sint32 category;

    FUNCTION_MARKER(0x800C7B54, "option");
    input_address = r_u32(actor_address + 0x20);
    category = r_s32(actor_address + 0x2644);
    buttons = r_u16(input_address + 2);
    if (!category)
    {
        if (buttons & 0x4000)
        {
            w_u32(actor_address + 0x2644, 1);
            option_set_panel_geometry(actor_address, -148, 38, 112, 13, 255, 1);
            return function_8003483c(0, 63, 31);
        }
        if (buttons & 0xA000)
        {
            selection = r_u32(actor_address + 0x2648);
            if (!selection)
            {
                if (!(buttons & 0x2000))
                    return 0;
                w_u32(actor_address + 0x2648, 1);
            }
            else if (selection == 1)
            {
                if (buttons & 0x2000)
                    w_u32(actor_address + 0x2648, 2);
                else if (buttons & 0x8000)
                    w_u32(actor_address + 0x2648, 0);
                else
                    return 0;
            }
            else if (selection == 2)
            {
                if (!(buttons & 0x8000))
                    return 0;
                w_u32(actor_address + 0x2648, 1);
            }
            else
                return buttons & ((sint32)selection < 2 ? 0x2000 : 0x8000);
            option_update_layout(actor_address);
            return function_8003483c(0, 63, 127);
        }
    }
    else if (category == 1)
    {
        if (buttons & 0x1000)
        {
            w_u32(actor_address + 0x2644, 0);
            option_set_panel_geometry(actor_address, -148, -70, 88, 13, 255, 1);
            return function_8003483c(0, 63, 31);
        }
        if (buttons & 0x4000)
        {
            w_u32(actor_address + 0x2644, 2);
            option_set_panel_geometry(actor_address, 90, 66, 56, 12, 255, 1);
            return function_8003483c(0, 63, 31);
        }
        if (buttons & 0xA000)
        {
            selection = r_u32(actor_address + 0x264C);
            if (!selection)
            {
                if (!(buttons & 0x2000))
                    return 0;
                w_u32(actor_address + 0x264C, 1);
            }
            else
            {
                if (!(buttons & 0x8000))
                    return 0;
                w_u32(actor_address + 0x264C, 0);
            }
            option_update_toggle_highlight(actor_address);
            return function_8003483c(0, 63, 127);
        }
    }
    else if (category == 2)
    {
        if (buttons & 0x1000)
        {
            w_u32(actor_address + 0x2644, 1);
            option_set_panel_geometry(actor_address, -148, 38, 112, 13, 255, 1);
            return function_8003483c(0, 63, 31);
        }
        if (buttons & 0x20)
            goto close_category;
    }
    else
        return buttons & (category < 2 ? 0x4000 : 0x1000);
    if (!(buttons & 0x40))
        return 0;

close_category:
    option_change_menu_state(actor_address, 3);
    return function_8003483c(0, 63, 33);
}

sint32 option_toggle_setting(uint32 actor_address)
{
    uint32 state;
    uint32 setting_address;
    uint32 selection;
    uint32 packet_address;
    uint32 rectangle_address;
    uint32 name_address;
    uint32 texture_hash;
    sint32 left;
    sint32 right;
    sint32 top;
    sint32 bottom;

    FUNCTION_MARKER(0x800C71E8, "option");
    state = r_u32(actor_address + 0x8A8);
    setting_address = actor_address + 0x8AC + state * 4;
    selection = r_u32(setting_address);
    w_u32(setting_address, selection ? 0 : 1);
    state = r_u32(actor_address + 0x8A8);
    if (state >= 1 && state <= 3)
    {
        selection = r_u32(actor_address + 0x8AC + state * 4);
        packet_address = actor_address + 0x19C + (state - 1) * 80;
        rectangle_address = actor_address + 0x2E4 + (state - 1) * 40;
        top = -55 + (sint32)(state - 1) * 16;
        bottom = top + 2;
        if (state == 2)
            name_address = selection ? 0x800CB47C : 0x800CB464;
        else
            name_address = selection ? 0x800CB458 : 0x800CB44C;
        texture_hash = string_code(name_address);
        set_quad_texture(texture_hash, packet_address);
        if (!selection)
        {
            w_u8(packet_address + 5, 160);
            w_u8(packet_address + 4, 100);
            w_u8(packet_address + 6, 135);
        }
        else
        {
            w_u8(packet_address + 4, 70);
            w_u8(packet_address + 5, 100);
            w_u8(packet_address + 6, 90);
        }
        if (state == 2)
            name_address = selection ? 0x800CB484 : 0x800CB470;
        else
            name_address = selection ? 0x800CB45C : 0x800CB454;
        texture_hash = string_code(name_address);
        set_quad_texture(texture_hash, packet_address + 40);
        if (!selection)
        {
            w_u8(packet_address + 44, 70);
            w_u8(packet_address + 46, 90);
            left = state == 2 ? -80 : -96;
            right = state == 1 ? -48 : state == 2 ? -42 : -55;
            w_u16(rectangle_address + 2, top);
            w_u16(rectangle_address + 10, top);
            w_u8(packet_address + 45, 100);
        }
        else
        {
            w_u8(packet_address + 45, 160);
            w_u8(packet_address + 46, 135);
            left = state == 1 ? 48 : state == 2 ? 42 : 55;
            right = state == 2 ? 76 : 92;
            w_u16(rectangle_address + 2, top);
            w_u16(rectangle_address + 10, top);
            w_u8(packet_address + 44, 100);
        }
        w_u16(rectangle_address, left);
        w_u16(rectangle_address + 8, right);
        w_u16(rectangle_address + 16, left);
        w_u16(rectangle_address + 18, bottom);
        w_u16(rectangle_address + 24, right);
        w_u16(rectangle_address + 26, bottom);
        return bottom;
    }
    if (state == 4)
    {
        if (r_u32(actor_address + 0x2798) != 1)
        {
            w_u32(actor_address + 0x8BC, 0);
            return 1;
        }
        selection = r_u32(actor_address + 0x8BC);
        left = selection ? 74 : -88;
        right = selection ? 80 : -74;
        rectangle_address = actor_address + 0x35C;
        w_u16(rectangle_address + 2, -7);
        w_u16(rectangle_address + 10, -7);
        w_u16(rectangle_address, left);
        w_u16(rectangle_address + 8, right);
        w_u16(rectangle_address + 16, left);
        w_u16(rectangle_address + 18, -5);
        w_u16(rectangle_address + 24, right);
        w_u16(rectangle_address + 26, -5);
        return -5;
    }
    return 1;
}

uint32 option_draw_menu_text(uint32 actor_address, uint32 ordering_address)
{
    uint32 index;
    uint32 state;
    uint32 current_state;
    uint32 selection;
    uint32 font_index;
    sint32 category;

    FUNCTION_MARKER(0x800C687C, "option");
    for (index = 0; index < 28; ++index)
        option_set_font_palette(actor_address, index, 0);
    state = r_u32(actor_address + 0x8A8);
    switch (state)
    {
    case 1:
    case 2:
    case 3:
    case 4:
        option_set_font_palette(actor_address, state - 1, 0x6739);
        option_set_font_palette(actor_address, state == 4 ? 27 : 7, 0x6739);
        current_state = r_u32(actor_address + 0x8A8);
        selection = r_u32(actor_address + 0x8AC + current_state * 4);
        if (state == 2)
            font_index = selection ? 11 : 10;
        else if (state == 4)
            font_index = selection ? 26 : 12;
        else
            font_index = selection ? 9 : 8;
        option_set_font_palette(actor_address, font_index, 0x6739);
        break;
    case 5:
        option_set_font_palette(actor_address, 4, 0x6739);
        break;
    case 6:
        for (index = 13; index <= 16; ++index)
            option_set_font_palette(actor_address, index, 0x6739);
        option_set_font_palette(actor_address, 24, 0x6739);
        break;
    case 7:
        option_set_font_palette(actor_address, 5, 0x6739);
        break;
    case 8:
        category = r_s32(actor_address + 0x2644);
        if (!category)
        {
            option_set_font_palette(actor_address, 7, 0x6739);
            option_set_font_palette(actor_address, 17, 0x6739);
            selection = r_u32(actor_address + 0x2648);
            font_index = !selection ? 18 : selection == 1 ? 19 : 20;
            option_set_font_palette(actor_address, font_index, 0x6739);
        }
        else if (category == 1)
        {
            option_set_font_palette(actor_address, 7, 0x6739);
            option_set_font_palette(actor_address, 21, 0x6739);
            selection = r_u32(actor_address + 0x264C);
            option_set_font_palette(actor_address, selection ? 23 : 22, 0x6739);
        }
        else if (category == 2)
            option_set_font_palette(actor_address, 25, 0x6739);
        break;
    case 9:
        option_set_font_palette(actor_address, 6, 0x6739);
        break;
    }
    return option_draw_text_records(actor_address, ordering_address);
}

uint32 option_set_panel_geometry(uint32 actor_address, uint32 x, uint32 y, uint32 width, uint32 height, uint32 shade, uint32 style)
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

    FUNCTION_MARKER(0x800C6B9C, "option");
    packet_address = actor_address + 0x3CC;
    for (index = 0; index < 9; ++index)
    {
        w_u32(actor_address + 0x26BC + index * 4, 512);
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
        w_u16(actor_address + 0x3FC, horizontal[2]);
        w_u16(actor_address + 0x426, vertical[2]);
        w_u16(actor_address + 0x42E, vertical[2]);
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
                w_u16(actor_address + 0x3CC + relative, (vertex & 1) ? right : left);
            if (style || (relative + 2 != 0x5A && relative + 2 != 0x62))
                w_u16(actor_address + 0x3CC + relative + 2, vertex < 2 ? top : bottom);
        }
    }
    return y + height + (style ? 6 : 0);
}

sint32 option_update_layout(uint32 actor_address)
{
    uint32 selection;
    sint32 left;
    sint32 right;

    FUNCTION_MARKER(0x800C6E88, "option");
    selection = r_u32(actor_address + 0x2648);
    if (selection == 1)
    {
        w_u8(actor_address + 0x7B9, 160);
        w_u8(actor_address + 0x7BA, 135);
        w_u8(actor_address + 0x791, 100);
        w_u8(actor_address + 0x7B8, 100);
        w_u8(actor_address + 0x7E1, 100);
        w_u16(actor_address + 0x80C, -120);
        w_u16(actor_address + 0x81C, -120);
        w_u8(actor_address + 0x792, 90);
        w_u8(actor_address + 0x7E2, 90);
        w_u16(actor_address + 0x81E, 8);
        w_u16(actor_address + 0x826, 8);
        w_u16(actor_address + 0x814, -88);
        w_u16(actor_address + 0x824, -88);
        w_u16(actor_address + 0x836, -17);
        w_u16(actor_address + 0x83E, -17);
        w_u16(actor_address + 0x834, -121);
        w_u16(actor_address + 0x844, -121);
        w_u16(actor_address + 0x846, -10);
        w_u16(actor_address + 0x84E, -10);
        w_u16(actor_address + 0x83C, -77);
        w_u16(actor_address + 0x84C, -77);
        w_u16(actor_address + 0x85E, -20);
        w_u16(actor_address + 0x866, -20);
        w_u16(actor_address + 0x85C, 92);
        w_u16(actor_address + 0x86C, 92);
        w_u16(actor_address + 0x86E, -12);
        w_u16(actor_address + 0x876, -12);
        w_u16(actor_address + 0x864, 120);
        w_u16(actor_address + 0x874, 120);
        w_u8(actor_address + 0x790, 70);
        w_u8(actor_address + 0x7E0, 70);
        w_u16(actor_address + 0x80E, 0);
        w_u16(actor_address + 0x816, 0);
    }
    else
    {
        if (!selection)
        {
            w_u8(actor_address + 0x791, 160);
            w_u8(actor_address + 0x792, 135);
            w_u8(actor_address + 0x7B8, 70);
            w_u8(actor_address + 0x7E0, 70);
            w_u8(actor_address + 0x7BA, 90);
            w_u8(actor_address + 0x7E2, 90);
            w_u8(actor_address + 0x790, 100);
            w_u8(actor_address + 0x7B9, 100);
            w_u8(actor_address + 0x7E1, 100);
            w_u16(actor_address + 0x80E, -20);
            w_u16(actor_address + 0x816, -20);
            w_u16(actor_address + 0x80C, 88);
            w_u16(actor_address + 0x81C, 88);
            w_u16(actor_address + 0x81E, -12);
            w_u16(actor_address + 0x826, -12);
            w_u16(actor_address + 0x814, 120);
            w_u16(actor_address + 0x824, 120);
            left = -121;
            right = -77;
        }
        else if (selection == 2)
        {
            w_u8(actor_address + 0x791, 100);
            w_u8(actor_address + 0x7B9, 100);
            w_u8(actor_address + 0x7E0, 100);
            w_u8(actor_address + 0x7E1, 160);
            w_u8(actor_address + 0x790, 70);
            w_u8(actor_address + 0x7B8, 70);
            w_u8(actor_address + 0x7E2, 135);
            w_u8(actor_address + 0x792, 90);
            w_u8(actor_address + 0x7BA, 90);
            w_u16(actor_address + 0x80E, -20);
            w_u16(actor_address + 0x816, -20);
            w_u16(actor_address + 0x80C, -121);
            w_u16(actor_address + 0x81C, -121);
            w_u16(actor_address + 0x81E, -12);
            w_u16(actor_address + 0x826, -12);
            w_u16(actor_address + 0x814, -89);
            w_u16(actor_address + 0x824, -89);
            left = 80;
            right = 124;
        }
        else
            return 2;
        w_u16(actor_address + 0x836, -17);
        w_u16(actor_address + 0x83E, -17);
        w_u16(actor_address + 0x846, -10);
        w_u16(actor_address + 0x84E, -10);
        w_u16(actor_address + 0x83C, right);
        w_u16(actor_address + 0x84C, right);
        w_u16(actor_address + 0x85C, -120);
        w_u16(actor_address + 0x86C, -120);
        w_u16(actor_address + 0x834, left);
        w_u16(actor_address + 0x844, left);
        w_u16(actor_address + 0x86E, 8);
        w_u16(actor_address + 0x876, 8);
        w_u16(actor_address + 0x864, -92);
        w_u16(actor_address + 0x874, -92);
        w_u16(actor_address + 0x85E, 0);
        w_u16(actor_address + 0x866, 0);
    }
    w_u16(actor_address + 0x884, 49);
    w_u16(actor_address + 0x886, -41);
    w_u16(actor_address + 0x88E, -41);
    w_u16(actor_address + 0x88C, 137);
    w_u16(actor_address + 0x894, 49);
    w_u16(actor_address + 0x896, -31);
    w_u16(actor_address + 0x89C, 137);
    w_u16(actor_address + 0x89E, -31);
    return -31;
}

uint32 option_initialize_textured_quad(uint32 unused_actor, uint32 texture_hash, uint32 packet_address, uint32 x0, uint32 y0, uint32 x1, uint32 y1, uint32 semi_transparent, uint32 uv_mode)
{
    uint32 texture_address;
    uint32 u;
    uint32 width;
    uint32 v;
    uint32 height;
    uint32 right;
    uint32 bottom;
    uint32 texture_page;
    uint32 palette;

    FUNCTION_MARKER(0x800C9F7C, "option");
    initialize_quad(unused_actor, packet_address, x0, y0, x1, y1, semi_transparent);
    texture_address = find_texture(texture_hash);
    if (uv_mode > 3)
        return 3;
    u = r_u8(texture_address + 8);
    width = r_u8(texture_address + 10);
    v = r_u8(texture_address + 9);
    height = r_u8(texture_address + 11);
    right = u + width;
    if (uv_mode == 0 || uv_mode == 1)
        ++right;
    w_u8(packet_address + 0xD, v);
    w_u8(packet_address + 0x15, v);
    bottom = v + height;
    if (uv_mode == 0 || uv_mode == 2)
        ++bottom;
    w_u8(packet_address + 0xC, u);
    w_u8(packet_address + 0x14, right);
    w_u8(packet_address + 0x1C, u);
    w_u8(packet_address + 0x1D, bottom);
    w_u8(packet_address + 0x24, right);
    w_u8(packet_address + 0x25, bottom);
    texture_page = r_u16(texture_address + 4);
    w_u16(packet_address + 0x16, texture_page);
    palette = r_u16(texture_address + 6);
    w_u16(packet_address + 0xE, palette);
    return palette;
}

uint32 option_update_toggle_highlight(uint32 actor_address)
{
    uint32 selection;
    uint32 value;

    FUNCTION_MARKER(0x800C70F0, "option");
    selection = r_u32(actor_address + 0x264C);
    if (!selection)
    {
        w_u8(actor_address + 0x6C8, 70);
        w_u8(actor_address + 0x6CA, 90);
        w_u8(actor_address + 0x6F1, 160);
        value = 135;
        w_u8(actor_address + 0x6C9, 100);
        w_u8(actor_address + 0x6F0, 100);
    }
    else if (selection == 1)
    {
        w_u8(actor_address + 0x6C9, 160);
        w_u8(actor_address + 0x6CA, 135);
        w_u8(actor_address + 0x6F0, 70);
        value = 90;
        w_u8(actor_address + 0x6C8, 100);
        w_u8(actor_address + 0x6F1, 100);
    }
    else
        return 1;
    w_u8(actor_address + 0x6F2, value);
    return value;
}

uint32 option_create_actor(uint32 unused_argument, uint32 context_address)
{
    uint32 actor_address;
    uint32 flags;

    FUNCTION_MARKER(0x800CB388, "option");
    flags = r_u32(0x800ADB44);
    w_u32(0x800ADB44, flags | 0x4A6000);
    actor_address = actor_new(1, 0x27A8);
    if (!actor_address)
        return 0;
    actor_set_named(actor_address, 0x800C8BF8, 0x800C9E00, 0x800CB6B8);
    if (option_initialize_actor(actor_address, context_address) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 option_destroy_actor(uint32 actor_address)
{
    uint32 index;
    uint32 primitive_offset;
    uint32 primitive_address;
    uint32 buffer_address;
    uint32 rectangle_reference;
    uint32 result;

    FUNCTION_MARKER(0x800C9E00, "option");
    for (index = 0; index < 4; ++index)
    {
        primitive_offset = index == 0 ? 0x24 : index == 1 ? 0x2C : index == 2 ? 0x30 : 0x28;
        primitive_address = r_u32(actor_address + primitive_offset);
        if (primitive_address)
        {
            graphics_dequeue_primitive(primitive_address);
            graphics_free_primitive(primitive_address);
        }
    }
    for (index = 0; index < 28; ++index)
    {
        buffer_address = read_record_word_28(actor_address + 0x8C8 + index * 44);
        rectangle_reference = r_u32(actor_address + 0x8D0 + index * 44);
        free_heap_block(2, buffer_address);
        release_font_rectangle(rectangle_reference);
    }
    w_u32(0x800AE1BC, 0);
    w_u32(0x800AE1D4, 0);
    function_8008ee9c(1, 0);
    result = function_8008eee8(1, 0);
    w_u32(actor_address + 0x2794, 0);
    return result;
}

uint32 option_copy_draw_packets(uint32 actor_address)
{
    uint32 group;
    uint32 index;
    uint32 chunk;
    uint32 source_offset;
    uint32 primitive_offset;
    uint32 visibility_offset;
    uint32 count;
    uint32 source_address;
    uint32 destination_address;
    uint32 frame;
    uint32 primitive_address;
    uint32 word0;
    uint32 word1;
    uint32 word2;
    uint32 word3;
    uint32 red;
    uint32 green;
    uint32 blue;
    uint32 product;
    uint32 value;

    FUNCTION_MARKER(0x800C63BC, "option");
    for (group = 0; group < 4; ++group)
    {
        switch (group)
        {
        case 0:
            source_offset = 0x34;
            primitive_offset = 0x24;
            visibility_offset = 0x2660;
            count = 23;
            break;
        case 1:
            source_offset = 0x534;
            primitive_offset = 0x2C;
            visibility_offset = 0x273C;
            count = 5;
            break;
        case 2:
            source_offset = 0x5FC;
            primitive_offset = 0x30;
            visibility_offset = 0x2750;
            count = 17;
            break;
        default:
            source_offset = 0x3CC;
            primitive_offset = 0x28;
            visibility_offset = 0x26BC;
            count = 9;
            break;
        }
        frame = r_u32(0x800AE0A0);
        primitive_address = r_u32(actor_address + primitive_offset);
        destination_address = r_u32(primitive_address + frame * 4 + 0x40);
        if (!group)
            w_u32(actor_address + 0x26B0, 0);
        source_address = actor_address + source_offset;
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
            if (r_u32(actor_address + 0x8A8) == 10)
            {
                red = r_u8(destination_address + 4);
                product = red * r_u32(actor_address + 0x279C);
                green = r_u8(destination_address + 5);
                blue = r_u8(destination_address + 6);
                w_u8(destination_address + 4, red - (uint32)((sint32)product / 16));
                product = green * r_u32(actor_address + 0x279C);
                w_u8(destination_address + 5, green - (uint32)((sint32)product / 16));
                product = blue * r_u32(actor_address + 0x279C);
                w_u8(destination_address + 6, blue - (uint32)((sint32)product / 16));
            }
            value = r_u16(actor_address + visibility_offset + index * 4);
            w_u16(destination_address, value);
            source_address += 40;
            destination_address += 40;
        }
    }
    return 0;
}

uint32 option_draw_text_records(uint32 actor_address, uint32 ordering_address)
{
    uint32 group;
    uint32 attempt;
    uint32 limit;
    uint32 index;
    uint32 region_address;
    uint32 packet_base;
    uint32 packet_address;
    uint32 shadow_address;
    uint32 shadow;
    uint32 delta_address;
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
    int any_active;

    FUNCTION_MARKER(0x800C5DD4, "option");
    index = 0;
    result = 0;
    for (group = 0; group < 3; ++group)
    {
        limit = group == 2 ? 4 : 12;
        delta_address = group == 2 ? 0x800C5AD8 : 0x800C5AD0;
        any_active = 0;
        for (attempt = 0; attempt < limit; ++attempt)
        {
            region_address = actor_address + index * 224;
            if (r_s16(region_address + 0xE90) != 1)
                continue;
            packet_base = region_address + 0xDC4;
            packet_address = packet_base + r_u32(0x800AE0A0) * 20;
            w_u32(packet_address + 4, 0x00808080);
            value = r_u32(region_address + 0xE94);
            any_active = 1;
            w_u32(packet_address + 8, value);
            value = r_u32(region_address + 0xE98);
            w_u8(packet_address + 0xC, 0);
            w_u32(packet_address + 0x10, value);
            value = r_u16(region_address + 0xE9E);
            w_u8(packet_address + 0xD, value);
            palette_y = r_u16(region_address + 0xEA2);
            palette_x = r_u16(region_address + 0xEA0);
            w_u8(packet_address + 3, 4);
            tag = r_u32(packet_address);
            w_u8(packet_address + 7, 100);
            value = r_u32(0x800AE0A0);
            shadow_address = packet_base + value * 80 + 40;
            w_u16(packet_address + 0xE, (palette_y << 6) | ((palette_x >> 4) & 63));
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
                delta = r_s8(delta_address + shadow * 2);
                value = r_u16(shadow_address + 8);
                w_u16(shadow_address + 8, value + (uint32)delta);
                delta = r_s8(delta_address + shadow * 2 + 1);
                value = r_u16(shadow_address + 10);
                w_u16(shadow_address + 10, value + (uint32)delta);
                tag = r_u32(shadow_address);
                head = r_u32(ordering_address);
                w_u32(shadow_address, (tag & 0xFF000000) | (head & 0xFFFFFF));
                head = r_u32(ordering_address);
                w_u32(ordering_address, (head & 0xFF000000) | (shadow_address & 0xFFFFFF));
                shadow_address += 20;
            }
            ++index;
        }
        result = 0;
        if (any_active)
        {
            packet_address = actor_address + 0xDAC + group * 8;
            w_u8(packet_address + 3, 1);
            tag = r_u32(packet_address);
            value = 0xE1000410 | (((group * 64 + 768) & 0x3FF) >> 6);
            w_u32(packet_address + 4, value);
            head = r_u32(ordering_address);
            w_u32(packet_address, (tag & 0xFF000000) | (head & 0xFFFFFF));
            head = r_u32(ordering_address);
            result = (head & 0xFF000000) | (packet_address & 0xFFFFFF);
            w_u32(ordering_address, result);
        }
    }
    return result;
}

uint32 option_update_text_record(uint32 actor_address, uint32 index)
{
    uint32 region_address;
    uint32 text_address;
    uint32 font_address;
    uint32 mode;
    uint32 value;
    uint32 coordinate;
    sint32 half_height;

    FUNCTION_MARKER(0x800C5C70, "option");
    region_address = actor_address + index * 224;
    text_address = r_u32(region_address + 0xE8C);
    if (!text_address)
        return index << 1;
    font_address = actor_address + index * 44 + 0x8C8;
    font_draw_text(font_address, text_address);
    font_upload_buffer(font_address);
    font_upload_palette(xport_guest_ref(font_address));
    value = r_u8(font_address + 7);
    w_u16(region_address + 0xE98, value);
    value = r_u16(font_address + 0x1E);
    w_u16(region_address + 0xE9A, value - 1);
    mode = r_u32(0x800C5980 + index * 12);
    if (!mode)
    {
        value = r_u16(0x800C5984 + index * 12);
        w_u16(region_address + 0xE94, value);
        value = r_u16(0x800C5986 + index * 12);
        w_u16(region_address + 0xE96, value);
    }
    else if (mode == 1)
    {
        value = r_u8(font_address + 7);
        coordinate = r_u16(0x800C5984 + index * 12);
        w_u16(region_address + 0xE94, coordinate - (value >> 1));
        half_height = r_s16(font_address + 0x1E) / 2;
        coordinate = r_u16(0x800C5986 + index * 12);
        w_u16(region_address + 0xE96, coordinate - (uint32)half_height);
    }
    w_u32(region_address + 0xE8C, 0);
    w_u16(region_address + 0xE90, 1);
    return region_address;
}

uint32 option_update_selection_highlight(uint32 actor_address)
{
    uint32 value;
    uint32 phase;

    FUNCTION_MARKER(0x800C62E0, "option");
    if (!r_u32(actor_address + 0x2794))
    {
        w_u8(actor_address + 0x290, 70);
        w_u8(actor_address + 0x291, 100);
        w_u8(actor_address + 0x292, 90);
        w_u8(actor_address + 0x2B8, 70);
        w_u8(actor_address + 0x2B9, 100);
        w_u8(actor_address + 0x2BA, 90);
        return 90;
    }
    if (!r_u32(actor_address + 0x8BC))
    {
        w_u32(0x800AE1BC, 1);
        w_u8(actor_address + 0x291, 160);
        w_u8(actor_address + 0x292, 135);
        w_u8(actor_address + 0x2B8, 70);
        value = 90;
        w_u8(actor_address + 0x290, 100);
        w_u8(actor_address + 0x2B9, 100);
    }
    else
    {
        w_u32(0x800AE1D4, 255);
        w_u8(actor_address + 0x290, 70);
        w_u8(actor_address + 0x292, 90);
        w_u8(actor_address + 0x2B9, 160);
        value = 135;
        w_u8(actor_address + 0x291, 100);
        w_u8(actor_address + 0x2B8, 100);
    }
    w_u8(actor_address + 0x2BA, value);
    phase = r_u32(actor_address + 0x2794) + 1;
    w_u32(actor_address + 0x2794, phase);
    value = (sint32)phase < 10;
    if (!value)
        w_u32(actor_address + 0x2794, 0);
    return value;
}

uint32 option_set_font_palette(uint32 actor_address, uint32 font_index, uint32 color)
{
    uint32 font_address;

    FUNCTION_MARKER(0x800C6280, "option");
    font_address = actor_address + font_index * 44u + 0x8C8;
    font_set_palette(xport_guest_ref(font_address), 0, color, 0);
    return font_upload_palette(xport_guest_ref(font_address));
}
