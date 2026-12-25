#include "title.h"
#include "batch.h"
#include "psx.h"

uint32 title_initialize_font_record(uint32 actor_address, uint32 index)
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

    FUNCTION_MARKER(0x800C5E3C, "title");
    font_address = actor_address + index * 44 + 0xB20;
    value = r_u32(actor_address + 0x2470) + 20;
    if ((sint32)value >= 512)
    {
        w_u32(actor_address + 0x2470, 256);
        w_u32(actor_address + 0x246C, 896);
        value = r_u32(actor_address + 0x246C);
        w_u32(actor_address + 0x2478, 275);
        w_u32(actor_address + 0x2474, value);
    }
    region_address = actor_address + index * 224;
    x = r_u32(actor_address + 0x246C);
    y = r_u32(actor_address + 0x2470);
    rectangle_words[0] = (uint16)x | ((uint32)(uint16)y << 16);
    rectangle_words[1] = 0x00140040;
    value = r_u32(actor_address + 0x246C);
    w_u16(region_address + 0x1044, value);
    value = r_u32(actor_address + 0x2470);
    w_u16(region_address + 0x1046, value);
    palette_x = r_u32(actor_address + 0x2474);
    value = r_u32(actor_address + 0x2470);
    palette_y = r_u32(actor_address + 0x2478);
    w_u32(actor_address + 0x2470, value + 20);
    rectangle_reference = retain_font_rectangle(rectangle_words);
    font_initialize(xport_guest_ref(font_address), rectangle_reference, palette_x, palette_y);
    value = r_u32(actor_address + 0x2474);
    w_u16(region_address + 0x1048, value);
    value = r_u32(actor_address + 0x2478);
    w_u16(region_address + 0x104A, value);
    value = r_u32(actor_address + 0x2478);
    w_u32(actor_address + 0x2478, value + 20);
    font_configure(xport_guest_ref(font_address), -1, -1, 0, 6, 2, 0);
    bytes = font_buffer_size(xport_guest_ref(font_address));
    buffer_address = allocate_heap_block(2, bytes);
    font_bind_buffer(xport_guest_ref(font_address), buffer_address);
    color = r_u32(0x800C5988 + index * 12);
    font_set_palette(xport_guest_ref(font_address), 0, color, 0);
    return font_upload_palette(xport_guest_ref(font_address));
}

/* Native geometry region of the selection controller */
static void title_position_selection_rows(uint32 actor_address, const uint32 *indices, uint32 count, uint32 top, uint32 movement)
{
    static const uint32 half_widths[6] = {38, 40, 26, 32, 30, 44};
    uint32 row;
    uint32 packet_address;
    uint32 width;
    uint32 y;

    for (row = 0; row < count; ++row)
    {
        packet_address = actor_address + 0x908 + indices[row] * 52;
        width = half_widths[indices[row]];
        y = top + row * 15 + movement;
        w_u16(packet_address + 0x0A, y);
        w_u16(packet_address + 0x16, y);
        w_u16(packet_address + 8, 0 - width);
        if (row + 1 == count)
            w_u16(packet_address + 0x14, width);
        w_u16(packet_address + 0x20, 0 - width);
        w_u16(packet_address + 0x22, y + 8);
        if (row + 1 < count)
        {
            w_u16(packet_address + 0x2E, y + 8);
            w_u16(packet_address + 0x14, width);
            w_u16(packet_address + 0x2C, width);
        }
        else
        {
            w_u16(packet_address + 0x2C, width);
            w_u16(packet_address + 0x2E, y + 8);
        }
    }
}

void title_update_menu_selection(uint32 actor_address)
{
    uint32 phase;
    uint32 selection;
    uint32 direction;
    uint32 indices[4];
    uint32 packets[4];
    uint32 row;
    uint32 index;
    uint32 first_tail;
    uint32 second_head;
    uint32 third_tail;
    uint32 fourth_head;

    FUNCTION_MARKER(0x800CE950, "title");
    phase = r_u32(actor_address + 0x0AE8);
    if (phase == 0 || phase == 6)
        return;
    selection = r_u32(actor_address + 0x0A4C);
    if (selection < 6)
    {
        phase = r_u32(actor_address + 0x0AE8);
        if (phase == 5)
        {
            indices[0] = (selection + 5) % 6;
            indices[1] = selection;
            indices[2] = (selection + 1) % 6;
            for (row = 0; row < 3; ++row)
                packets[row] = actor_address + 0x908 + indices[row] * 52;
            title_position_selection_rows(actor_address, indices, 3, 55, 0);
            title_set_quad_pair_colors(packets[0], 0, 0, 0, 128, 192, 128);
            title_set_quad_pair_colors(packets[1], 128, 192, 128, 128, 192, 128);
            title_set_quad_pair_colors(packets[2], 128, 192, 128, 0, 0, 0);
            SetSemiTrans(psx_addr(packets[0], 8), 1);
            SetSemiTrans(psx_addr(packets[1], 8), 0);
            SetSemiTrans(psx_addr(packets[2], 8), 1);
            for (index = 0; index < 6; ++index)
                w_u32(actor_address + 0xE0 + index * 4, index == indices[0] || index == indices[1] || index == indices[2] ? 256 : 0);
        }
        else
        {
            direction = r_u32(actor_address + 0x0AEC);
            for (row = 0; row < 4; ++row)
            {
                indices[row] = (selection + (direction ? 4 : 5) + row) % 6;
                packets[row] = actor_address + 0x908 + indices[row] * 52;
            }
            title_position_selection_rows(actor_address, indices, 4, direction ? 55 : 40, direction ? 0 - phase * 3 : phase * 3);
            for (row = 0; row < 4; ++row)
                SetSemiTrans(psx_addr(packets[row], 8), 1);
            phase = r_u32(actor_address + 0x0AE8);
            for (index = 0; index < 6; ++index)
                w_u32(actor_address + 0xE0 + index * 4, index == indices[0] || index == indices[1] || index == indices[2] || index == indices[3] ? 256 : 0);
            if (!direction)
            {
                if ((sint32)phase < 3)
                {
                    first_tail = 0;
                    w_u32(actor_address + 0xE0 + indices[0] * 4, 0);
                }
                else
                    first_tail = (uint32)((sint32)((phase - 2) << 7) / 3);
                phase = r_u32(actor_address + 0x0AE8);
                second_head = (sint32)phase < 4 ? (uint32)((sint32)(phase << 7) / 3) : 128;
                phase = r_u32(actor_address + 0x0AE8);
                if ((sint32)phase < 3)
                    third_tail = 128;
                else
                {
                    third_tail = 128 - (uint32)((sint32)((phase - 2) << 7) / 3);
                    phase = r_u32(actor_address + 0x0AE8);
                }
                if ((sint32)phase < 4)
                    fourth_head = 128 - (uint32)((sint32)(phase << 7) / 3);
                else
                {
                    fourth_head = 0;
                    w_u32(actor_address + 0xE0 + indices[3] * 4, 0);
                }
            }
            else
            {
                if ((sint32)phase < 4)
                {
                    if (selection == 0)
                        w_u32(actor_address + 0xF0, 0);
                    first_tail = 128 - (uint32)((sint32)(phase << 7) / 3);
                }
                else
                {
                    first_tail = 0;
                    if (selection != 0)
                        w_u32(actor_address + 0xE0 + indices[0] * 4, 0);
                }
                phase = r_u32(actor_address + 0x0AE8);
                second_head = (sint32)phase < 3 ? 128 : 128 - (uint32)((sint32)((phase - 2) << 7) / 3);
                phase = r_u32(actor_address + 0x0AE8);
                if ((sint32)phase < 4)
                    third_tail = (uint32)((sint32)(phase << 7) / 3);
                else
                {
                    third_tail = 128;
                    phase = r_u32(actor_address + 0x0AE8);
                }
                if ((sint32)phase < 3)
                {
                    fourth_head = 0;
                    w_u32(actor_address + 0xE0 + indices[3] * 4, 0);
                }
                else
                    fourth_head = (uint32)((sint32)((phase - 2) << 7) / 3);
            }
            title_set_quad_pair_green_tint(packets[0], 0, first_tail);
            title_set_quad_pair_green_tint(packets[1], second_head, 128);
            title_set_quad_pair_green_tint(packets[2], 128, third_tail);
            title_set_quad_pair_green_tint(packets[3], fourth_head, 0);
        }
    }
    phase = r_u32(actor_address + 0x0AE8);
    w_u32(actor_address + 0x0AE8, phase + 1);
}

/* Native geometry region of the input controller */
static void title_prepare_main_menu_trio(uint32 actor_address, uint32 selection)
{
    static const uint32 half_widths[6] = {38, 40, 26, 32, 30, 44};
    uint32 indices[3];
    uint32 packets[3];
    uint32 row;
    uint32 packet_address;
    uint32 width;
    uint32 top;
    uint32 index;

    if (selection >= 6)
        return;
    indices[0] = (selection + 5) % 6;
    indices[1] = selection;
    indices[2] = (selection + 1) % 6;
    for (row = 0; row < 3; ++row)
        packets[row] = actor_address + 0x908 + indices[row] * 52u;
    title_set_quad_pair_colors(packets[0], 0, 0, 0, 128, 192, 128);
    title_set_quad_pair_colors(packets[1], 128, 192, 128, 128, 192, 128);
    title_set_quad_pair_colors(packets[2], 128, 192, 128, 0, 0, 0);
    for (row = 0; row < 3; ++row)
    {
        packet_address = packets[row];
        width = half_widths[indices[row]];
        top = 55 + row * 15u;
        w_u16(packet_address + 0x0A, top);
        w_u16(packet_address + 0x16, top);
        w_u16(packet_address + 8, 0u - width);
        if (row == 2)
            w_u16(packet_address + 0x14, width);
        w_u16(packet_address + 0x20, 0u - width);
        w_u16(packet_address + 0x22, top + 8);
        if (row < 2)
        {
            w_u16(packet_address + 0x2E, top + 8);
            w_u16(packet_address + 0x14, width);
            w_u16(packet_address + 0x2C, width);
        }
        else
        {
            w_u16(packet_address + 0x2C, width);
            w_u16(packet_address + 0x2E, top + 8);
        }
    }
    SetSemiTrans(psx_addr(packets[0], 8), 1);
    SetSemiTrans(psx_addr(packets[1], 8), 0);
    SetSemiTrans(psx_addr(packets[2], 8), 1);
    w_u32(actor_address + 0x0A6C, 2);
    w_u32(actor_address + 0x180, 0);
    for (index = 0; index < 6; ++index)
        w_u32(actor_address + 0xE0 + index * 4u, index == indices[0] || index == indices[1] || index == indices[2] ? 256 : 0);
}

/* Native texture region of the menu initializer */
static void title_initialize_menu_textures(uint32 actor_address, uint32 primitive_address)
{
    uint32 texture_hash;
    uint32 texture_address;

    w_u32(actor_address + 0x2C, primitive_address);
    texture_hash = string_code(0x800D6390);
    title_initialize_black_texture_quad(texture_hash, actor_address + 0x188, -160, -112, 0, 112, 0);
    w_u32(actor_address + 0x30, 0);
    texture_hash = string_code(0x800D6384);
    title_initialize_black_texture_quad(texture_hash, actor_address + 0x1B0, 0, -112, 160, 112, 0);
    w_u32(actor_address + 0x34, 0);
    texture_hash = string_code(0x800D6390);
    title_initialize_black_texture_quad(texture_hash, actor_address + 0x1D8, 160, -112, 320, 112, 0);
    w_u32(actor_address + 0x38, 0);
    texture_hash = string_code(0x800D6390);
    texture_address = find_texture(texture_hash);
    w_u8(actor_address + 0x203, 9);
    w_u8(actor_address + 0x207, 44);
    title_randomize_quad_texture_region(actor_address + 0x200, texture_address, 6, 320, 500);
    w_u16(actor_address + 0x20A, -112);
    w_u16(actor_address + 0x212, -112);
    w_u8(actor_address + 0x204, 0);
    w_u8(actor_address + 0x205, 0);
    w_u8(actor_address + 0x206, 0);
    w_u16(actor_address + 0x208, -160);
    w_u16(actor_address + 0x210, 160);
    w_u16(actor_address + 0x218, -160);
    w_u16(actor_address + 0x21A, 388);
    w_u16(actor_address + 0x220, 160);
    w_u16(actor_address + 0x222, 388);
    SetSemiTrans(psx_addr(actor_address + 0x200, 8), 1);
    title_set_texture_blend_mode(actor_address + 0x200, 2);
    w_u32(actor_address + 0x3C, 0);
    texture_hash = string_code(0x800D6390);
    title_initialize_black_texture_quad(texture_hash, actor_address + 0x228, -160, -112, 160, 112, 1);
    w_u32(actor_address + 0x40, 0);
    texture_hash = string_code(0x800D6384);
    title_initialize_black_texture_quad(texture_hash, actor_address + 0x250, -160, -112, 160, 112, 1);
    w_u32(actor_address + 0x44, 0);
    texture_hash = string_code(0x800D6390);
    title_initialize_black_texture_quad(texture_hash, actor_address + 0x278, -160, -112, 160, 112, 1);
    w_u32(actor_address + 0x48, 0);
    texture_hash = string_code(0x800D68F4);
    title_initialize_black_texture_quad(texture_hash, actor_address + 0x2A0, -112, -102, 118, -57, 1);
    w_u32(actor_address + 0x4C, 0);
    texture_hash = string_code(0x800D6900);
    title_initialize_black_texture_quad(texture_hash, actor_address + 0x2C8, -88, 96, 88, 103, 0);
    w_u32(actor_address + 0x50, 0);
    texture_hash = string_code(0x800D6908);
    title_initialize_black_texture_quad(texture_hash, actor_address + 0x2F0, -58, -76, 58, 105, 1);
    w_u32(actor_address + 0x54, 0);
    texture_hash = string_code(0x800D6120);
    title_initialize_black_texture_quad(texture_hash, actor_address + 0x318, -30, 3, 20, 15, 1);
    w_u32(actor_address + 0x58, 0);
    texture_hash = string_code(0x800D6918);
    title_initialize_black_texture_quad(texture_hash, actor_address + 0x340, -78, -99, 78, 115, 1);
    w_u32(actor_address + 0x5C, 0);
    texture_hash = string_code(0x800D6928);
    title_initialize_black_texture_quad(texture_hash, actor_address + 0x368, -80, 70, 80, 78, 0);
    w_u32(actor_address + 0x60, 0);
    texture_hash = string_code(0x800D6934);
    title_initialize_black_texture_quad(texture_hash, actor_address + 0x390, -38, 70, -40, 78, 0);
    w_u32(actor_address + 0x64, 0);
    texture_hash = string_code(0x800D6940);
    title_initialize_black_texture_quad(texture_hash, actor_address + 0x3B8, -38, 70, -40, 78, 0);
    w_u32(actor_address + 0x68, 0);
    texture_hash = string_code(0x800D694C);
    title_initialize_black_texture_quad(texture_hash, actor_address + 0x3E0, -26, 70, -32, 78, 0);
    w_u32(actor_address + 0x6C, 0);
    texture_hash = string_code(0x800D6958);
    title_initialize_black_texture_quad(texture_hash, actor_address + 0x408, -86, -85, 86, -73, 1);
    w_u8(actor_address + 0x40C, 100);
    w_u8(actor_address + 0x40D, 160);
    w_u8(actor_address + 0x40E, 135);
    w_u32(actor_address + 0x70, 0);
    texture_hash = string_code(0x800D6964);
    title_initialize_black_texture_quad(texture_hash, actor_address + 0x430, -38, 70, -40, 78, 0);
    w_u32(actor_address + 0x74, 0);
    texture_hash = string_code(0x800D6970);
    title_initialize_black_texture_quad(texture_hash, actor_address + 0x458, -160, -112, 0, 112, 0);
    w_u32(actor_address + 0x78, 0);
    texture_hash = string_code(0x800D697C);
    title_initialize_black_texture_quad(texture_hash, actor_address + 0x480, 0, -112, 160, 112, 0);
    w_u32(actor_address + 0x7C, 0);
    texture_hash = string_code(0x800D6988);
    title_initialize_black_texture_quad(texture_hash, actor_address + 0x4A8, -160, -112, 0, 112, 0);
    w_u32(actor_address + 0x80, 0);
    texture_hash = string_code(0x800D6994);
    title_initialize_black_texture_quad(texture_hash, actor_address + 0x4D0, 0, -112, 160, 112, 0);
    w_u32(actor_address + 0x84, 0);
    texture_hash = string_code(0x800D69A0);
    title_initialize_textured_quad(actor_address, texture_hash, actor_address + 0x7A0, 0, 0, 0, 0, 1, 0);
    w_u32(actor_address + 0x13C, 0);
    texture_hash = string_code(0x800D69A8);
    title_initialize_textured_quad(actor_address, texture_hash, actor_address + 0x7C8, 0, 0, 0, 0, 1, 0);
    w_u32(actor_address + 0x140, 0);
    texture_hash = string_code(0x800D69B0);
    title_initialize_textured_quad(actor_address, texture_hash, actor_address + 0x7F0, 0, 0, 0, 0, 1, 0);
    w_u32(actor_address + 0x144, 0);
    texture_hash = string_code(0x800D69B8);
    title_initialize_textured_quad(actor_address, texture_hash, actor_address + 0x818, 0, 0, 0, 0, 1, 0);
    w_u32(actor_address + 0x148, 0);
    texture_hash = string_code(0x800D69C0);
    title_initialize_textured_quad(actor_address, texture_hash, actor_address + 0x840, 0, 0, 0, 0, 1, 2);
    w_u32(actor_address + 0x14C, 0);
    texture_hash = string_code(0x800D69C8);
    title_initialize_textured_quad(actor_address, texture_hash, actor_address + 0x868, 0, 0, 0, 0, 1, 2);
    w_u32(actor_address + 0x150, 0);
    texture_hash = string_code(0x800D69D0);
    title_initialize_textured_quad(actor_address, texture_hash, actor_address + 0x890, 0, 0, 0, 0, 1, 1);
    w_u32(actor_address + 0x154, 0);
    texture_hash = string_code(0x800D69D8);
    title_initialize_textured_quad(actor_address, texture_hash, actor_address + 0x8B8, 0, 0, 0, 0, 1, 1);
    w_u32(actor_address + 0x158, 0);
    texture_hash = string_code(0x800D69E0);
    title_initialize_textured_quad(actor_address, texture_hash, actor_address + 0x8E0, 0, 0, 0, 0, 1, 3);
    w_u32(actor_address + 0x15C, 0);
    texture_hash = string_code(0x800D69E8);
    title_initialize_textured_quad(actor_address, texture_hash, actor_address + 0x4F8, -160, -112, 0, 112, 0, 0);
    w_u8(actor_address + 0x4FC, 128);
    w_u8(actor_address + 0x4FD, 128);
    w_u8(actor_address + 0x4FE, 128);
    w_u32(actor_address + 0xF8, 0);
    texture_hash = string_code(0x800D69F4);
    title_initialize_textured_quad(actor_address, texture_hash, actor_address + 0x520, 0, -112, 160, 112, 0, 0);
    w_u8(actor_address + 0x524, 128);
    w_u8(actor_address + 0x525, 128);
    w_u8(actor_address + 0x526, 128);
    w_u32(actor_address + 0xFC, 0);
    texture_hash = string_code(0x800D6A00);
    title_initialize_textured_quad(actor_address, texture_hash, actor_address + 0x548, -50, -94, 50, -81, 1, 0);
    w_u8(actor_address + 0x54C, 70);
    w_u8(actor_address + 0x54D, 100);
    w_u8(actor_address + 0x54E, 90);
    w_u32(actor_address + 0x100, 0);
    texture_hash = string_code(0x800D6A00);
    title_initialize_textured_quad(actor_address, texture_hash, actor_address + 0x570, -50, -94, 50, -81, 1, 0);
    w_u8(actor_address + 0x574, 70);
    w_u8(actor_address + 0x575, 100);
    w_u8(actor_address + 0x576, 90);
    w_u32(actor_address + 0x104, 0);
    texture_hash = string_code(0x800D623C);
    title_initialize_textured_quad(actor_address, texture_hash, actor_address + 0x598, -80, -53, 80, -45, 1, 2);
    w_u8(actor_address + 0x59C, 100);
    w_u8(actor_address + 0x59D, 160);
    w_u8(actor_address + 0x59E, 135);
    w_u32(actor_address + 0x108, 0);
    texture_hash = string_code(0x800D6244);
    title_initialize_textured_quad(actor_address, texture_hash, actor_address + 0x5C0, -28, 46, 28, 58, 1, 2);
    w_u8(actor_address + 0x5C4, 100);
    w_u8(actor_address + 0x5C5, 160);
    w_u8(actor_address + 0x5C6, 135);
    w_u32(actor_address + 0x10C, 0);
    texture_hash = string_code(0x800D624C);
    title_initialize_textured_quad(actor_address, texture_hash, actor_address + 0x5E8, -24, -33, 24, -25, 1, 2);
    w_u8(actor_address + 0x5EC, 100);
    w_u8(actor_address + 0x5ED, 160);
    w_u8(actor_address + 0x5EE, 135);
    w_u32(actor_address + 0x110, 0);
    texture_hash = string_code(0x800D6258);
    title_initialize_textured_quad(actor_address, texture_hash, actor_address + 0x610, -52, -13, 52, -5, 1, 2);
    w_u8(actor_address + 0x614, 100);
    w_u8(actor_address + 0x615, 160);
    w_u8(actor_address + 0x616, 135);
    w_u32(actor_address + 0x114, 0);
    texture_hash = string_code(0x800D6A0C);
    title_initialize_textured_quad(actor_address, texture_hash, actor_address + 0x638, -42, 11, 42, 23, 1, 2);
    w_u8(actor_address + 0x63C, 100);
    w_u8(actor_address + 0x63D, 160);
    w_u8(actor_address + 0x63E, 135);
    w_u32(actor_address + 0x118, 0);
    texture_hash = string_code(0x800D6274);
    title_initialize_textured_quad(actor_address, texture_hash, actor_address + 0x660, -109, 11, -69, 23, 1, 0);
    w_u8(actor_address + 0x664, 100);
    w_u8(actor_address + 0x665, 160);
    w_u8(actor_address + 0x666, 135);
    w_u32(actor_address + 0x11C, 0);
    texture_hash = string_code(0x800D627C);
    title_initialize_textured_quad(actor_address, texture_hash, actor_address + 0x688, 56, 11, 104, 23, 1, 0);
    w_u8(actor_address + 0x68C, 70);
    w_u8(actor_address + 0x68D, 100);
    w_u8(actor_address + 0x68E, 90);
    w_u32(actor_address + 0x120, 0);
    texture_hash = string_code(0x800D6A18);
    title_initialize_textured_quad(actor_address, texture_hash, actor_address + 0x6B0, -69, 16, -42, 18, 1, 2);
    w_u8(actor_address + 0x6B4, 100);
    w_u8(actor_address + 0x6B5, 160);
    w_u8(actor_address + 0x6B6, 135);
    w_u32(actor_address + 0x124, 0);
    texture_hash = string_code(0x800D6A20);
    title_initialize_textured_quad(actor_address, texture_hash, actor_address + 0x6D8, -56, -94, 56, -82, 1, 0);
    w_u8(actor_address + 0x6DC, 100);
    w_u8(actor_address + 0x6DD, 160);
    w_u8(actor_address + 0x6DE, 135);
    w_u32(actor_address + 0x128, 0);
    texture_hash = string_code(0x800D6A2C);
    title_initialize_textured_quad(actor_address, texture_hash, actor_address + 0x700, -28, -42, 28, -36, 1, 0);
    w_u8(actor_address + 0x704, 100);
    w_u8(actor_address + 0x705, 160);
    w_u8(actor_address + 0x706, 135);
    w_u32(actor_address + 0x12C, 0);
    texture_hash = string_code(0x800D6A34);
    title_initialize_textured_quad(actor_address, texture_hash, actor_address + 0x728, -28, 1, 28, 7, 1, 0);
    w_u8(actor_address + 0x72C, 100);
    w_u8(actor_address + 0x72D, 160);
    w_u8(actor_address + 0x72E, 135);
    w_u32(actor_address + 0x130, 0);
    texture_hash = string_code(0x800D6A3C);
    title_initialize_textured_quad(actor_address, texture_hash, actor_address + 0x750, -28, 4, 28, 10, 1, 0);
    w_u8(actor_address + 0x754, 100);
    w_u8(actor_address + 0x755, 160);
    w_u8(actor_address + 0x756, 135);
    w_u32(actor_address + 0x134, 0);
    texture_hash = string_code(0x800D6A48);
    title_initialize_textured_quad(actor_address, texture_hash, actor_address + 0x778, -28, 4, 28, 10, 1, 0);
}

/* Native texture region of the menu initializer */
static void title_initialize_menu_selection_textures(uint32 actor_address, uint32 primitive_address)
{
    uint32 texture_hash;

    w_u32(actor_address + 0x24, primitive_address);
    texture_hash = string_code(0x800D6934);
    title_initialize_black_gouraud_texture_quad(texture_hash, actor_address + 0x908, -38, 70, 38, 78, 1);
    w_u32(actor_address + 0xE0, 0);
    texture_hash = string_code(0x800D6940);
    title_initialize_black_gouraud_texture_quad(texture_hash, actor_address + 0x93C, -40, 70, 40, 78, 1);
    w_u32(actor_address + 0xE4, 0);
    texture_hash = string_code(0x800D694C);
    title_initialize_black_gouraud_texture_quad(texture_hash, actor_address + 0x970, -26, 70, 26, 78, 1);
    w_u32(actor_address + 0xE8, 0);
    texture_hash = string_code(0x800D6A54);
    title_initialize_black_gouraud_texture_quad(texture_hash, actor_address + 0x9A4, -32, 70, 32, 78, 1);
    w_u32(actor_address + 0xEC, 0);
    texture_hash = string_code(0x800D6A5C);
    title_initialize_black_gouraud_texture_quad(texture_hash, actor_address + 0x9D8, -30, 70, 30, 78, 1);
    w_u32(actor_address + 0xF0, 0);
    texture_hash = string_code(0x800D6A68);
    title_initialize_black_gouraud_texture_quad(texture_hash, actor_address + 0xA0C, -44, 70, 44, 78, 1);
}

/* Native entry state region of the menu initializer */
static void title_initialize_menu_entry(uint32 actor_address, uint32 selection)
{
    uint32 index;

    w_u32(actor_address + 0x0A48, 7);
    w_u32(actor_address + 0x0AE0, 1);
    title_clear_menu_slots(actor_address);
    w_u32(actor_address + 0x30, 1792);
    w_u32(actor_address + 0x34, 1792);
    w_u32(actor_address + 0x38, 1792);
    w_u32(actor_address + 0x3C, 1536);
    w_u32(actor_address + 0x40, 1280);
    w_u32(actor_address + 0x44, 1280);
    w_u32(actor_address + 0x48, 1280);
    w_u32(actor_address + 0x54, 768);
    w_u32(actor_address + 0x58, 512);
    w_u32(actor_address + 0x5C, 1024);
    w_u32(actor_address + 0x4C, 256);
    w_u32(actor_address + 0x50, 256);
    w_u32(actor_address + 0x60, 256);
    for (index = 0; index < 6; ++index)
    {
        w_u8(actor_address + 0x2A4 + index * 40, 128);
        w_u8(actor_address + 0x2A5 + index * 40, 128);
        w_u8(actor_address + 0x2A6 + index * 40, 128);
    }
    if (!r_u32(actor_address + 0x0A50))
        w_u32(actor_address + 0x0A50, 1);
    if (!r_u32(actor_address + 0x0A54))
    {
        w_u32(actor_address + 0x0A54, 1);
        w_u32(actor_address + 0x16C, 0);
    }
    if (!r_u32(actor_address + 0x0A58))
    {
        w_u32(actor_address + 0x0A58, 1);
        w_u32(actor_address + 0x16C, 0);
    }
    if (!function_8008b188())
        function_80034b24(0x01000001, 0);
    w_u32(actor_address + 0x0A4C, selection);
    title_prepare_main_menu_trio(actor_address, selection);
}

sint32 title_initialize_menu_actor(uint32 actor_address, uint32 script_address)
{
    static const uint32 option_codes[12] = {0x65, 0x62, 0x66, 0x6F, 0x6A, 0x61, 0x72, 0x63, 0x64, 0x78, 0x70, 0x6D};
    static const uint32 option_offsets[12] = {0x0AA4, 0x0AA8, 0x0AAC, 0x0AB0, 0x0AB8, 0x0AB4, 0x0ABC, 0x0AC0, 0x0ACC, 0x0ADC, 0x0AC4, 0x0AC8};
    static const uint32 optional_codes[3] = {0x67, 0x68, 0x76};
    static const uint32 optional_offsets[3] = {0x24A4, 0x0AFC, 0x0AE4};
    static const uint32 zero_offsets[] = {
        0x160, 0x164, 0x168, 0x16C, 0x170, 0x174, 0x178, 0x17C, 0x180, 0x184,
        0x0A50, 0x0A54, 0x0A58, 0x0A5C, 0x0A60, 0x0A64, 0x0A68, 0x0A6C, 0x0A70,
        0x0A4C, 0x0A8C, 0x0A90, 0x0A94, 0x0A44
    };
    uint32 primitive_address;
    uint32 value;
    uint32 parameter;
    uint32 index;
    uint32 start;

    FUNCTION_MARKER(0x800D3478, "title");
    w_u32(0x800AE130, script_address);
    w_u32(actor_address + 0x246C, 832);
    w_u32(actor_address + 0x2474, 832);
    w_u32(actor_address + 0x2470, 256);
    w_u32(actor_address + 0x2478, 275);
    primitive_address = graphics_new_primitive(0x812, 22, 0, 0, 0);
    if (primitive_address)
    {
        graphics_queue_primitive(primitive_address);
        value = r_u32(0x800AE130);
        w_u16(primitive_address + 0x28, value);
    }
    w_u32(actor_address + 0x20, primitive_address);
    primitive_address = graphics_new_primitive(0x812, 17, 0, 0, 0);
    if (primitive_address)
    {
        graphics_queue_primitive(primitive_address);
        value = r_u32(0x800AE130);
        w_u16(primitive_address + 0x28, value);
    }
    w_u32(actor_address + 0x28, primitive_address);
    primitive_address = graphics_new_primitive(0x812, 9, 0, 0, 0);
    if (primitive_address)
    {
        graphics_queue_primitive(primitive_address);
        value = r_u32(0x800AE130);
        w_u16(primitive_address + 0x28, value);
    }
    title_initialize_menu_textures(actor_address, primitive_address);
    w_u8(actor_address + 0x77C, 100);
    w_u8(actor_address + 0x77D, 160);
    w_u8(actor_address + 0x77E, 135);
    w_u32(actor_address + 0x138, 0);
    primitive_address = graphics_new_primitive(0x814, 6, 0, 0, 0);
    if (primitive_address)
    {
        graphics_queue_primitive(primitive_address);
        value = r_u32(0x800AE130);
        w_u16(primitive_address + 0x28, value);
    }
    title_initialize_menu_selection_textures(actor_address, primitive_address);
    w_u32(actor_address + 0xF4, 0);
    for (index = 0; index < 12; ++index)
    {
        if (gcl_get_option(option_codes[index]))
        {
            parameter = gcl_next_parameter();
            value = gcl_parameter_to_int(parameter);
        }
        else
            value = option_codes[index] == 0x78 ? 1 : (uint32)-1;
        w_u32(actor_address + option_offsets[index], value);
    }
    for (index = 0; index < 3; ++index)
    {
        if (gcl_get_option(optional_codes[index]))
        {
            parameter = gcl_next_parameter();
            value = gcl_parameter_to_int(parameter);
            w_u32(actor_address + optional_offsets[index], value);
        }
    }
    for (index = 0; index < 24; ++index)
    {
        parameter = gcl_next_parameter();
        value = gcl_parameter_to_string(parameter);
        w_u32(actor_address + 0x1034 + index * 224, value);
        w_u16(actor_address + 0x1038 + index * 224, 0);
        title_initialize_font_record(actor_address, index);
    }
    for (index = 0; index < 24; ++index)
    {
        title_update_font_record(actor_address, index);
        title_set_font_palette(actor_address, index, 0);
    }
    w_u32(actor_address + 0x0A40, 0x800B2D60);
    for (index = 0; index < sizeof(zero_offsets) / sizeof(zero_offsets[0]); ++index)
        w_u32(actor_address + zero_offsets[index], 0);
    w_u8(actor_address + 0x0A7C, 128);
    w_u8(actor_address + 0x0A7D, 128);
    w_u8(actor_address + 0x0A7E, 128);
    w_u32(actor_address + 0x0AD4, 0);
    w_u32(actor_address + 0x0AD8, 0);
    w_u32(actor_address + 0x0AE8, 0);
    w_u32(actor_address + 0x0AEC, 0);
    w_u32(actor_address + 0x0AF4, 0);
    w_u32(actor_address + 0x0AF8, 0);
    w_u32(actor_address + 0x24A8, 0);
    w_u32(actor_address + 0x0B0C, 0);
    w_u32(actor_address + 0x0B08, 0);
    w_u32(actor_address + 0x0B04, 0);
    w_u32(actor_address + 0x0B00, 0);
    start = r_u32(actor_address + 0x0ADC);
    w_u32(actor_address + 0x24A0, 0);
    switch (start)
    {
    case 0:
        value = r_u32(actor_address + 0x0AE4);
        w_u32(actor_address + 0x0A48, 0);
        w_u32(actor_address + 0x0AE0, 1);
        function_8003a10c(value, 0x40000000);
        break;
    case 1:
    case 2:
        w_u32(actor_address + 0x0A48, start == 1 ? 4 : 6);
        w_u32(actor_address + 0x0AE0, 1);
        break;
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        title_initialize_menu_entry(actor_address, start - 3);
        break;
    }
    (void)r_u32(actor_address + 0x0ADC);
    (void)r_u32(actor_address + 0x24A4);
    w_u32(actor_address + 0x24AC, 0);
    w_u32(actor_address + 0x24B0, 0);
    w_u32(actor_address + 0x24BC, 0);
    return 0;
}

/* Native return path from difficulty selection */
static uint32 title_restore_main_menu_after_difficulty(uint32 actor_address)
{
    uint32 index;

    title_clear_menu_slots(actor_address);
    title_clear_nine_slots(actor_address);
    title_clear_seventeen_slots(actor_address);
    w_u32(actor_address + 0x30, 1792);
    w_u32(actor_address + 0x34, 1792);
    w_u32(actor_address + 0x38, 1792);
    w_u32(actor_address + 0x3C, 1536);
    w_u32(actor_address + 0x40, 1280);
    w_u32(actor_address + 0x44, 1280);
    w_u32(actor_address + 0x48, 1280);
    w_u32(actor_address + 0x54, 768);
    w_u32(actor_address + 0x58, 512);
    w_u32(actor_address + 0x5C, 1024);
    w_u32(actor_address + 0x4C, 256);
    w_u32(actor_address + 0x50, 256);
    w_u32(actor_address + 0x60, 256);
    for (index = 0; index < 6; ++index)
    {
        w_u8(actor_address + 0x2A4 + index * 40u, 128);
        w_u8(actor_address + 0x2A5 + index * 40u, 128);
        w_u8(actor_address + 0x2A6 + index * 40u, 128);
    }
    if (!r_u32(actor_address + 0x0A50))
        w_u32(actor_address + 0x0A50, 1);
    if (!r_u32(actor_address + 0x0A54))
    {
        w_u32(actor_address + 0x0A54, 1);
        w_u32(actor_address + 0x16C, 0);
    }
    if (!r_u32(actor_address + 0x0A58))
    {
        w_u32(actor_address + 0x0A58, 1);
        w_u32(actor_address + 0x16C, 0);
    }
    if (!function_8008b188())
        function_80034b24(0x01000001, 0);
    w_u32(actor_address + 0x0A4C, 0);
    title_prepare_main_menu_trio(actor_address, 0);
    return 2;
}

/* Native return path from the card warning */
static uint32 title_restore_main_menu_after_card_prompt(uint32 actor_address)
{
    uint32 index;

    title_clear_menu_slots(actor_address);
    title_clear_nine_slots(actor_address);
    w_u32(actor_address + 0x30, 1792);
    w_u32(actor_address + 0x34, 1792);
    w_u32(actor_address + 0x38, 1792);
    w_u32(actor_address + 0x3C, 1536);
    w_u32(actor_address + 0x40, 1280);
    w_u32(actor_address + 0x44, 1280);
    w_u32(actor_address + 0x48, 1280);
    w_u32(actor_address + 0x54, 768);
    w_u32(actor_address + 0x58, 512);
    w_u32(actor_address + 0x4C, 256);
    w_u32(actor_address + 0x50, 256);
    w_u32(actor_address + 0x5C, 1024);
    w_u32(actor_address + 0x60, 256);
    for (index = 0; index < 6; ++index)
    {
        w_u8(actor_address + 0x2A4 + index * 40u, 128);
        w_u8(actor_address + 0x2A5 + index * 40u, 128);
        w_u8(actor_address + 0x2A6 + index * 40u, 128);
    }
    if (!r_u32(actor_address + 0x0A50))
        w_u32(actor_address + 0x0A50, 1);
    if (!r_u32(actor_address + 0x0A54))
    {
        w_u32(actor_address + 0x0A54, 1);
        w_u32(actor_address + 0x16C, 0);
    }
    if (!r_u32(actor_address + 0x0A58))
    {
        w_u32(actor_address + 0x0A58, 1);
        w_u32(actor_address + 0x16C, 0);
    }
    if (!function_8008b188())
        function_80034b24(0x01000001, 0);
    w_u32(actor_address + 0x0A4C, 0);
    title_prepare_main_menu_trio(actor_address, 0);
    return 2;
}

/* Native card-warning region of the input controller */
static uint32 title_process_card_prompt(uint32 actor_address, uint32 buttons)
{
    uint32 selection;
    uint32 result;
    uint32 packet_address = actor_address + 0x430;

    w_u32(actor_address + 0x74, 256);
    w_u16(packet_address + 0x0A, 0u - 90u);
    w_u16(packet_address + 0x12, 0u - 90u);
    w_u16(packet_address + 0x1A, 0u - 76u);
    w_u16(packet_address + 0x22, 0u - 76u);
    w_u8(packet_address + 4, 128);
    w_u8(packet_address + 5, 128);
    w_u8(packet_address + 6, 128);
    w_u16(packet_address + 8, 0u - 34u);
    w_u16(packet_address + 0x10, 34);
    w_u16(packet_address + 0x18, 0u - 34u);
    w_u16(packet_address + 0x20, 34);
    if (buttons & 0x8000)
    {
        selection = r_u32(actor_address + 0x24B4);
        if (selection != 1)
            return 1;
        result = function_8003483c(0, 63, 31);
        w_u32(actor_address + 0x24B4, 0);
        return result;
    }
    if (buttons & 0x2000)
    {
        selection = r_u32(actor_address + 0x24B4);
        if (selection)
            return selection;
        function_8003483c(0, 63, 31);
        w_u32(actor_address + 0x24B4, 1);
        return 1;
    }
    if (buttons & 0x20)
    {
        selection = r_u32(actor_address + 0x24B4);
        if (selection != 1)
        {
            function_8003483c(0, 63, 32);
            w_u32(actor_address + 0x0A48, 8);
            title_clear_menu_slots(actor_address);
            return (uint32)title_clear_nine_slots(actor_address);
        }
    }
    else if (!(buttons & 0x40))
        return 0;
    function_8003483c(0, 63, 33);
    w_u32(actor_address + 0x0A48, 7);
    w_u32(actor_address + 0x0AE0, 1);
    return title_restore_main_menu_after_card_prompt(actor_address);
}

/* Native difficulty-selection region of the input controller */
static uint32 title_process_difficulty_selection(uint32 actor_address, uint32 buttons)
{
    uint32 selection;
    uint32 flags;
    uint32 index;

    if (buttons & 0x1000)
    {
        selection = r_u32(actor_address + 0x24B8);
        if (!selection)
            return 0xFFFFFFFF;
        w_u32(actor_address + 0x24B8, selection - 1);
        return function_8003483c(0, 63, 31);
    }
    if (buttons & 0x4000)
    {
        selection = r_u32(actor_address + 0x24B8);
        if (selection == 3)
            return 2;
        if (selection == 2 && !r_u32(actor_address + 0x0B1C))
            return 3;
        w_u32(actor_address + 0x24B8, selection + 1);
        return function_8003483c(0, 63, 31);
    }
    if (buttons & 0x20)
    {
        selection = r_u32(actor_address + 0x24B8);
        w_u16(0x800B751A, selection);
        /* Original diagnostic callee has no effects */
        selection = r_u32(actor_address + 0x24B8);
        flags = r_u16(0x800B751C);
        if (selection - 2u < 2)
            flags |= 0x0800;
        else
            flags &= 0xF7FF;
        w_u16(0x800B751C, flags);
        function_8003483c(0, 63, 32);
        w_u32(actor_address + 0x0A48, 20);
        title_clear_menu_slots(actor_address);
        title_clear_nine_slots(actor_address);
        title_clear_seventeen_slots(actor_address);
        for (index = 0; index < 24; ++index)
            title_set_font_palette(actor_address, index, 0);
        return 0;
    }
    if (buttons & 0x40)
    {
        for (index = 0; index < 24; ++index)
            title_set_font_palette(actor_address, index, 0);
        function_8003483c(0, 63, 33);
        w_u32(actor_address + 0x0A48, 7);
        w_u32(actor_address + 0x0AE0, 1);
        return title_restore_main_menu_after_difficulty(actor_address);
    }
    return 0;
}

/* Native region of the input controller, without a separate original entry */
static void title_fade_extra_menu_to_main(uint32 actor_address)
{
    uint32 counter;
    uint32 index;
    uint32 packet_address;
    uint32 red;
    uint32 green;
    uint32 blue;
    uint32 value;

    counter = r_u32(actor_address + 0x249C);
    if ((sint32)counter >= 17)
    {
        w_u32(actor_address + 0x0A48, 7);
        w_u32(actor_address + 0x0A4C, 4);
        for (index = 0; index < 17; ++index)
            w_u32(actor_address + 0x138 - index * 4u, 0);
        for (index = 0; index < 22; ++index)
        {
            value = r_u32(actor_address + 0x88 + index * 4u);
            w_u32(actor_address + 0x30 + index * 4u, value);
        }
        for (index = 0; index < 9; ++index)
            w_u32(actor_address + 0x15C - index * 4u, 0);
        w_u32(actor_address + 0x0A6C, 2);
        w_u32(actor_address + 0x180, 0);
        w_u32(actor_address + 0xE0, 0);
        w_u32(actor_address + 0xE4, 0);
        w_u32(actor_address + 0xE8, 0);
        w_u32(actor_address + 0xEC, 256);
        w_u32(actor_address + 0xF0, 256);
        w_u32(actor_address + 0xF4, 256);
        function_80034b24(0x01000001, 0);
        return;
    }
    red = 100u - (uint32)((sint32)(counter * 100u) / 16);
    green = 160u - counter * 10u;
    blue = 135u - (uint32)((sint32)(counter * 135u) / 16);
    for (index = 0; index < 17; ++index)
    {
        packet_address = actor_address + 0x4F8 + index * 40u;
        w_u8(packet_address + 4, red);
        w_u8(packet_address + 5, green);
        w_u8(packet_address + 6, blue);
    }
    counter = r_u32(actor_address + 0x249C);
    value = 128u - counter * 8u;
    w_u8(actor_address + 0x4FC, value);
    w_u8(actor_address + 0x4FD, value);
    w_u8(actor_address + 0x4FE, value);
    w_u8(actor_address + 0x524, value);
    w_u8(actor_address + 0x525, value);
    w_u8(actor_address + 0x526, value);
    counter = r_u32(actor_address + 0x249C);
    red = 70u - (uint32)((sint32)(counter * 70u) / 16);
    green = 100u - (uint32)((sint32)(counter * 100u) / 16);
    blue = 90u - (uint32)((sint32)(counter * 90u) / 16);
    w_u8(actor_address + 0x54C, red);
    w_u8(actor_address + 0x54D, green);
    w_u8(actor_address + 0x54E, blue);
    w_u8(actor_address + 0x574, red);
    w_u8(actor_address + 0x575, green);
    w_u8(actor_address + 0x576, blue);
    if (r_u32(actor_address + 0x24A0))
        packet_address = actor_address + 0x664;
    else
        packet_address = actor_address + 0x68C;
    w_u8(packet_address, red);
    w_u8(packet_address + 1, green);
    w_u8(packet_address + 2, blue);
    counter = r_u32(actor_address + 0x249C);
    w_u32(actor_address + 0x249C, counter + 1);
}

/* Native region of the input controller, without a separate original entry */
static uint32 title_process_main_menu_selection(uint32 actor_address, uint32 selection, uint32 buttons, uint32 held)
{
    uint32 repeat;
    uint32 counter;
    uint32 direction;
    uint32 index;
    uint32 value;
    uint32 command;
    uint32 initial;
    uint32 move_allowed;

    if (selection >= 6)
        return title_update_rgb_from_direction(actor_address);
    repeat = r_u32(actor_address + 0x0AE8);
    initial = repeat == 0;
    move_allowed = initial;
    if (repeat == 6)
    {
        counter = r_u32(actor_address + 0x0AF0);
        if ((sint32)counter < 6)
        {
            counter = r_u32(actor_address + 0x0AF0);
            w_u32(actor_address + 0x0AE8, repeat);
            w_u32(actor_address + 0x0AF0, counter + 1);
        }
        else
            move_allowed = 1;
    }
    if (move_allowed)
    {
        direction = held & 0x1000 ? 0 : held & 0x4000 ? 1 : 2;
        if (direction < 2)
        {
            function_8003483c(0, 63, 31);
            if (direction == 0)
            {
                switch (selection)
                {
                case 0:
                    w_u32(actor_address + 0x0A4C, 5);
                    w_u32(actor_address + 0x0AE8, 1);
                    if (initial)
                        w_u32(actor_address + 0x0AF0, 1);
                    w_u32(actor_address + 0x0AEC, 0);
                    break;
                case 1:
                    w_u32(actor_address + 0x0AE8, 1);
                    if (initial)
                        w_u32(actor_address + 0x0AF0, 1);
                    w_u32(actor_address + 0x0A4C, 0);
                    w_u32(actor_address + 0x0AEC, 0);
                    break;
                case 2:
                    w_u32(actor_address + 0x0A4C, 1);
                    w_u32(actor_address + 0x0AE8, 1);
                    if (initial)
                        w_u32(actor_address + 0x0AF0, 1);
                    w_u32(actor_address + 0x0AEC, 0);
                    break;
                case 3:
                    w_u32(actor_address + 0x0A4C, 2);
                    w_u32(actor_address + 0x0AE8, 1);
                    w_u32(actor_address + 0x0AEC, 0);
                    if (initial)
                        w_u32(actor_address + 0x0AF0, 1);
                    break;
                case 4:
                    w_u32(actor_address + 0x0A4C, 3);
                    w_u32(actor_address + 0x0AE8, 1);
                    if (initial)
                        w_u32(actor_address + 0x0AF0, 1);
                    w_u32(actor_address + 0x0AEC, 0);
                    break;
                default:
                    w_u32(actor_address + 0x0A4C, 4);
                    w_u32(actor_address + 0x0AE8, 1);
                    if (initial)
                        w_u32(actor_address + 0x0AF0, 1);
                    w_u32(actor_address + 0x0AEC, 0);
                    break;
                }
            }
            else
            {
                if (selection < 5)
                    w_u32(actor_address + 0x0A4C, selection + 1);
                w_u32(actor_address + 0x0AE8, 1);
                w_u32(actor_address + 0x0AEC, 1);
                if (initial)
                    w_u32(actor_address + 0x0AF0, 1);
                if (selection == 5)
                    w_u32(actor_address + 0x0A4C, 0);
            }
            w_u32(actor_address + 0x0A6C, 2);
            w_u32(actor_address + 0x180, 0);
        }
        else
        {
            w_u32(actor_address + 0x0AE8, 0);
            if (!initial || selection < 3)
                w_u32(actor_address + 0x0AF0, 0);
        }
    }
    if (buttons & 0x0820)
    {
        function_8003483c(0, 63, 102);
        w_u32(actor_address + 0x0A48, selection == 0 ? 21 : selection + 9);
        if (selection == 0)
        {
            w_u32(actor_address + 0xF8, 768);
            w_u32(actor_address + 0xFC, 768);
            w_u8(actor_address + 0x4FC, 128);
            w_u8(actor_address + 0x4FD, 128);
            w_u8(actor_address + 0x4FE, 128);
            w_u8(actor_address + 0x524, 128);
            w_u8(actor_address + 0x525, 128);
            w_u8(actor_address + 0x526, 128);
            w_u32(actor_address + 0x24B8, 1);
            w_u32(actor_address + 0x24BC, 0);
        }
        else if (selection == 4)
        {
            w_u32(actor_address + 0x0B10, 0);
            w_u32(actor_address + 0x249C, 0);
        }
        for (index = 0; index < 22; ++index)
        {
            value = r_u32(actor_address + 0x30 + index * 4u);
            w_u32(actor_address + 0x30 + index * 4u, 0);
            w_u32(actor_address + 0x88 + index * 4u, value);
        }
        if (selection == 0)
        {
            w_u32(actor_address + 0x70, 256);
            w_u8(actor_address + 0x40C, 100);
            w_u8(actor_address + 0x40D, 160);
            w_u8(actor_address + 0x40E, 135);
        }
        for (index = 0; index < 6; ++index)
            w_u32(actor_address + 0xF4 - index * 4u, 0);
        if (function_8008b188() == 1)
        {
            command = selection == 4 ? 0x01FFFF0B : 0x01FFFFFF;
            function_80034b24(command, 0);
        }
    }
    else if (buttons & 0x40)
    {
        w_u32(actor_address + 0x0AE0, 1);
        w_u32(actor_address + 0x0A48, 6);
        w_u32(actor_address + 0x0A5C, 0);
        w_u32(actor_address + 0x0A44, 0);
        w_u32(actor_address + 0x0AE8, 0);
    }
    return title_update_rgb_from_direction(actor_address);
}

/* Native entry animation for the two-item extra menu */
static void title_animate_basic_extra_menu_entry(uint32 actor_address)
{
    uint32 phase;
    uint32 packet_address = actor_address + 0x4F8;
    uint32 distance;
    uint32 left;
    uint32 right;
    uint32 second_left;
    uint32 second_right;
    uint32 top;
    uint32 alpha;
    uint32 first_extent;
    uint32 second_extent;
    uint32 texture_hash;

    phase = r_u32(actor_address + 0x249C);
    if ((sint32)phase < 9)
    {
        distance = phase * 30u;
        left = 190u - distance;
        right = left + 100u;
        second_left = distance - 290u;
        second_right = distance - 190u;
        w_u32(actor_address + 0x100, 256);
        w_u32(actor_address + 0x104, 256);
        w_u16(packet_address + 0x58, left);
        w_u16(packet_address + 0x68, left);
        w_u16(packet_address + 0x60, right);
        w_u16(packet_address + 0x70, right);
        w_u16(packet_address + 0x5A, 0u - 13u);
        w_u16(packet_address + 0x62, 0u - 13u);
        w_u16(packet_address + 0x6A, 0);
        w_u16(packet_address + 0x72, 0);
        w_u8(packet_address + 0x54, 70);
        w_u8(packet_address + 0x55, 100);
        w_u8(packet_address + 0x56, 90);
        w_u16(packet_address + 0x80, second_left);
        w_u16(packet_address + 0x82, 0u - 13u);
        w_u16(packet_address + 0x88, second_right);
        w_u16(packet_address + 0x8A, 0u - 13u);
        w_u16(packet_address + 0x90, second_left);
        w_u16(packet_address + 0x92, 0);
        w_u16(packet_address + 0x98, second_right);
        w_u16(packet_address + 0x9A, 0);
        w_u8(packet_address + 0x7C, 70);
        w_u8(packet_address + 0x7D, 100);
        w_u8(packet_address + 0x7E, 90);
        if (phase == 1)
            function_8003483c(0, 63, 125);
    }
    else if (phase >= 13 && phase < 29)
    {
        if (phase < 17)
            alpha = 255u * (phase - 12u) / 4u;
        else if (phase < 25)
            alpha = 255;
        else
            alpha = 255u - 255u * (phase - 24u) / 4u;
        title_initialize_secondary_frame_geometry(actor_address, 0u - 50u, 0u - 13u, 100, 13, alpha, 0);
    }
    else if (phase >= 29 && phase < 33)
    {
        top = 0u - 13u - 20u * (phase - 28u);
        w_u16(packet_address + 0x5A, top);
        w_u16(packet_address + 0x62, top);
        w_u16(packet_address + 0x58, 0u - 50u);
        w_u16(packet_address + 0x60, 50);
        w_u16(packet_address + 0x68, 0u - 50u);
        w_u16(packet_address + 0x6A, top + 13);
        w_u16(packet_address + 0x70, 50);
        w_u16(packet_address + 0x72, top + 13);
        w_u16(packet_address + 0x80, 0u - 50u);
        w_u16(packet_address + 0x82, top);
        w_u16(packet_address + 0x88, 50);
        w_u16(packet_address + 0x8A, top);
        w_u16(packet_address + 0x90, 0u - 50u);
        w_u16(packet_address + 0x92, top + 13);
        w_u16(packet_address + 0x98, 50);
        w_u16(packet_address + 0x9A, top + 13);
    }
    else if (phase >= 33 && phase < 43)
    {
        if (phase < 37)
        {
            w_u32(actor_address + 0xF8, 768);
            w_u32(actor_address + 0xFC, 768);
            w_u16(packet_address + 8, 0u - 160u);
            w_u16(packet_address + 0x18, 0u - 160u);
            w_u16(packet_address + 0x0A, 0u - 112u);
            w_u16(packet_address + 0x10, 0);
            w_u16(packet_address + 0x12, 0u - 112u);
            w_u16(packet_address + 0x1A, 112);
            w_u16(packet_address + 0x20, 0);
            w_u16(packet_address + 0x22, 112);
            w_u16(packet_address + 0x30, 0);
            w_u16(packet_address + 0x32, 0u - 112u);
            w_u16(packet_address + 0x38, 160);
            w_u16(packet_address + 0x3A, 0u - 112u);
            w_u16(packet_address + 0x40, 0);
            w_u16(packet_address + 0x42, 112);
            w_u16(packet_address + 0x48, 160);
            w_u16(packet_address + 0x4A, 112);
        }
        else
        {
            first_extent = 80u * (phase - 36u) / 6u;
            second_extent = 28u * (phase - 36u) / 6u;
            w_u32(actor_address + 0x108, 256);
            w_u32(actor_address + 0x10C, 256);
            w_u16(packet_address + 0xAA, 0u - 22u);
            w_u16(packet_address + 0xB2, 0u - 22u);
            w_u16(packet_address + 0xBA, 0u - 14u);
            w_u16(packet_address + 0xC2, 0u - 14u);
            w_u16(packet_address + 0xD2, 46);
            w_u16(packet_address + 0xDA, 46);
            w_u8(packet_address + 0xA4, 100);
            w_u8(packet_address + 0xA5, 160);
            w_u16(packet_address + 0xE2, 58);
            w_u16(packet_address + 0xEA, 58);
            w_u8(packet_address + 0xCC, 100);
            w_u8(packet_address + 0xCD, 160);
            w_u8(packet_address + 0xA6, 135);
            w_u8(packet_address + 0xCE, 135);
            w_u16(packet_address + 0xA8, 0u - first_extent);
            w_u16(packet_address + 0xB0, first_extent);
            w_u16(packet_address + 0xB8, 0u - first_extent);
            w_u16(packet_address + 0xC0, first_extent);
            w_u16(packet_address + 0xD0, 0u - second_extent);
            w_u16(packet_address + 0xE0, 0u - second_extent);
            w_u16(packet_address + 0xD8, second_extent);
            w_u16(packet_address + 0xE8, second_extent);
        }
        alpha = ((phase - 32u) << 7) / 10u;
        w_u8(packet_address + 4, alpha);
        w_u8(packet_address + 5, alpha);
        w_u8(packet_address + 6, alpha);
        w_u8(packet_address + 0x2C, alpha);
        w_u8(packet_address + 0x2D, alpha);
        w_u8(packet_address + 0x2E, alpha);
    }
    else if (phase == 43)
    {
        texture_hash = string_code(0x800D623C);
        set_quad_texture(texture_hash, packet_address + 0xA0);
        texture_hash = string_code(0x800D6244);
        set_quad_texture(texture_hash, packet_address + 0xC8);
    }
    else if (phase > 44 && phase < 49)
    {
        title_initialize_secondary_frame_geometry(actor_address, 0u - 80u, 0u - 22u, 160, 8, 255, 1);
        if (phase == 48)
            w_u32(actor_address + 0x0B10, 1);
    }
    phase = r_u32(actor_address + 0x249C);
    w_u32(actor_address + 0x249C, phase + 1);
}

/* Native entry animation for the album extra menu */
static void title_animate_album_extra_menu_entry(uint32 actor_address)
{
    uint32 phase;
    uint32 packet_address = actor_address + 0x4F8;
    uint32 distance;
    uint32 left;
    uint32 right;
    uint32 second_left;
    uint32 second_right;
    uint32 top;
    uint32 alpha;
    uint32 first_extent;
    uint32 second_extent;
    uint32 third_extent;
    uint32 texture_hash;

    phase = r_u32(actor_address + 0x249C);
    if ((sint32)phase < 9)
    {
        distance = phase * 30u;
        left = 190u - distance;
        right = left + 100u;
        second_left = distance - 290u;
        second_right = distance - 190u;
        w_u32(actor_address + 0x100, 256);
        w_u32(actor_address + 0x104, 256);
        w_u16(packet_address + 0x58, left);
        w_u16(packet_address + 0x68, left);
        w_u16(packet_address + 0x5A, 0u - 13u);
        w_u16(packet_address + 0x62, 0u - 13u);
        w_u16(packet_address + 0x82, 0u - 13u);
        w_u16(packet_address + 0x8A, 0u - 13u);
        w_u8(packet_address + 0x54, 70);
        w_u8(packet_address + 0x55, 100);
        w_u8(packet_address + 0x56, 90);
        w_u16(packet_address + 0x60, right);
        w_u16(packet_address + 0x6A, 0);
        w_u16(packet_address + 0x70, right);
        w_u16(packet_address + 0x72, 0);
        w_u8(packet_address + 0x7C, 70);
        w_u8(packet_address + 0x7D, 100);
        w_u8(packet_address + 0x7E, 90);
        w_u16(packet_address + 0x80, second_left);
        w_u16(packet_address + 0x88, second_right);
        w_u16(packet_address + 0x90, second_left);
        w_u16(packet_address + 0x92, 0);
        w_u16(packet_address + 0x98, second_right);
        w_u16(packet_address + 0x9A, 0);
        if (phase == 1)
            function_8003483c(0, 63, 125);
    }
    else if (phase >= 13 && phase < 29)
    {
        if (phase < 17)
            alpha = 255u * (phase - 12u) / 4u;
        else if (phase < 25)
            alpha = 255;
        else
            alpha = 255u - 255u * (phase - 24u) / 4u;
        title_initialize_secondary_frame_geometry(actor_address, 0u - 50u, 0u - 13u, 100, 13, alpha, 0);
    }
    else if (phase >= 29 && phase < 33)
    {
        top = 0u - 13u - 20u * (phase - 28u);
        w_u16(packet_address + 0x5A, top);
        w_u16(packet_address + 0x62, top);
        w_u16(packet_address + 0x58, 0u - 50u);
        w_u16(packet_address + 0x60, 50);
        w_u16(packet_address + 0x68, 0u - 50u);
        w_u16(packet_address + 0x6A, top + 13);
        w_u16(packet_address + 0x70, 50);
        w_u16(packet_address + 0x72, top + 13);
        w_u16(packet_address + 0x80, 0u - 50u);
        w_u16(packet_address + 0x82, top);
        w_u16(packet_address + 0x88, 50);
        w_u16(packet_address + 0x8A, top);
        w_u16(packet_address + 0x90, 0u - 50u);
        w_u16(packet_address + 0x92, top + 13);
        w_u16(packet_address + 0x98, 50);
        w_u16(packet_address + 0x9A, top + 13);
    }
    else if (phase >= 33 && phase < 43)
    {
        if (phase < 37)
        {
            w_u32(actor_address + 0xF8, 768);
            w_u32(actor_address + 0xFC, 768);
            w_u16(packet_address + 8, 0u - 160u);
            w_u16(packet_address + 0x18, 0u - 160u);
            w_u16(packet_address + 0x0A, 0u - 112u);
            w_u16(packet_address + 0x10, 0);
            w_u16(packet_address + 0x12, 0u - 112u);
            w_u16(packet_address + 0x1A, 112);
            w_u16(packet_address + 0x20, 0);
            w_u16(packet_address + 0x22, 112);
            w_u16(packet_address + 0x30, 0);
            w_u16(packet_address + 0x32, 0u - 112u);
            w_u16(packet_address + 0x38, 160);
            w_u16(packet_address + 0x3A, 0u - 112u);
            w_u16(packet_address + 0x40, 0);
            w_u16(packet_address + 0x42, 112);
            w_u16(packet_address + 0x48, 160);
            w_u16(packet_address + 0x4A, 112);
        }
        else
        {
            first_extent = 80u * (phase - 36u) / 6u;
            second_extent = 28u * (phase - 36u) / 6u;
            third_extent = 4u * (phase - 36u);
            w_u32(actor_address + 0x108, 256);
            w_u32(actor_address + 0x10C, 256);
            w_u32(actor_address + 0x110, 256);
            w_u16(packet_address + 0xAA, 0u - 38u);
            w_u16(packet_address + 0xB2, 0u - 38u);
            w_u16(packet_address + 0xBA, 0u - 30u);
            w_u16(packet_address + 0xC2, 0u - 30u);
            w_u16(packet_address + 0xD2, 46);
            w_u16(packet_address + 0xDA, 46);
            w_u16(packet_address + 0xE2, 58);
            w_u16(packet_address + 0xEA, 58);
            w_u16(packet_address + 0xFA, 0u - 3u);
            w_u16(packet_address + 0x102, 0u - 3u);
            w_u8(packet_address + 0xA4, 100);
            w_u8(packet_address + 0xA5, 160);
            w_u8(packet_address + 0xA6, 135);
            w_u8(packet_address + 0xCC, 100);
            w_u8(packet_address + 0xCD, 160);
            w_u8(packet_address + 0xCE, 135);
            w_u16(packet_address + 0x10A, 5);
            w_u16(packet_address + 0x112, 5);
            w_u16(packet_address + 0xA8, 0u - first_extent);
            w_u16(packet_address + 0xB0, first_extent);
            w_u16(packet_address + 0xB8, 0u - first_extent);
            w_u16(packet_address + 0xC0, first_extent);
            w_u16(packet_address + 0xD0, 0u - second_extent);
            w_u16(packet_address + 0xE0, 0u - second_extent);
            w_u16(packet_address + 0xD8, second_extent);
            w_u16(packet_address + 0xE8, second_extent);
            w_u16(packet_address + 0xF8, 0u - third_extent);
            w_u16(packet_address + 0x108, 0u - third_extent);
            w_u16(packet_address + 0x100, third_extent);
            w_u16(packet_address + 0x110, third_extent);
            w_u8(packet_address + 0xF4, 100);
            w_u8(packet_address + 0xF5, 160);
            w_u8(packet_address + 0xF6, 135);
        }
        alpha = ((phase - 32u) << 7) / 10u;
        w_u8(packet_address + 4, alpha);
        w_u8(packet_address + 5, alpha);
        w_u8(packet_address + 6, alpha);
        w_u8(packet_address + 0x2C, alpha);
        w_u8(packet_address + 0x2D, alpha);
        w_u8(packet_address + 0x2E, alpha);
    }
    else if (phase == 43)
    {
        texture_hash = string_code(0x800D623C);
        set_quad_texture(texture_hash, packet_address + 0xA0);
        texture_hash = string_code(0x800D6244);
        set_quad_texture(texture_hash, packet_address + 0xC8);
        texture_hash = string_code(0x800D624C);
        set_quad_texture(texture_hash, packet_address + 0xF0);
    }
    else if (phase > 44 && phase < 49)
    {
        title_initialize_secondary_frame_geometry(actor_address, 0u - 80u, 0u - 38u, 160, 8, 255, 1);
        if (phase == 48)
            w_u32(actor_address + 0x0B10, 1);
    }
    phase = r_u32(actor_address + 0x249C);
    w_u32(actor_address + 0x249C, phase + 1);
}

/* Native entry animation for the demo extra menu */
static void title_animate_demo_extra_menu_entry(uint32 actor_address)
{
    uint32 phase;
    uint32 packet_address = actor_address + 0x4F8;
    uint32 distance;
    uint32 left;
    uint32 right;
    uint32 second_left;
    uint32 second_right;
    uint32 top;
    uint32 alpha;
    uint32 first_extent;
    uint32 second_extent;
    uint32 third_extent;
    uint32 texture_hash;

    phase = r_u32(actor_address + 0x249C);
    if ((sint32)phase < 9)
    {
        distance = phase * 30u;
        left = 190u - distance;
        right = left + 100u;
        second_left = distance - 290u;
        second_right = distance - 190u;
        w_u32(actor_address + 0x100, 256);
        w_u32(actor_address + 0x104, 256);
        w_u16(packet_address + 0x58, left);
        w_u16(packet_address + 0x68, left);
        w_u16(packet_address + 0x5A, 0u - 13u);
        w_u16(packet_address + 0x62, 0u - 13u);
        w_u16(packet_address + 0x82, 0u - 13u);
        w_u16(packet_address + 0x8A, 0u - 13u);
        w_u8(packet_address + 0x54, 70);
        w_u8(packet_address + 0x55, 100);
        w_u8(packet_address + 0x56, 90);
        w_u16(packet_address + 0x60, right);
        w_u16(packet_address + 0x6A, 0);
        w_u16(packet_address + 0x70, right);
        w_u16(packet_address + 0x72, 0);
        w_u8(packet_address + 0x7C, 70);
        w_u8(packet_address + 0x7D, 100);
        w_u8(packet_address + 0x7E, 90);
        w_u16(packet_address + 0x80, second_left);
        w_u16(packet_address + 0x88, second_right);
        w_u16(packet_address + 0x90, second_left);
        w_u16(packet_address + 0x92, 0);
        w_u16(packet_address + 0x98, second_right);
        w_u16(packet_address + 0x9A, 0);
        if (phase == 1)
            function_8003483c(0, 63, 125);
    }
    else if (phase >= 13 && phase < 29)
    {
        if (phase < 17)
            alpha = 255u * (phase - 12u) / 4u;
        else if (phase < 25)
            alpha = 255;
        else
            alpha = 255u - 255u * (phase - 24u) / 4u;
        title_initialize_secondary_frame_geometry(actor_address, 0u - 50u, 0u - 13u, 100, 13, alpha, 0);
    }
    else if (phase >= 29 && phase < 33)
    {
        top = 0u - 13u - 20u * (phase - 28u);
        w_u16(packet_address + 0x5A, top);
        w_u16(packet_address + 0x62, top);
        w_u16(packet_address + 0x58, 0u - 50u);
        w_u16(packet_address + 0x60, 50);
        w_u16(packet_address + 0x68, 0u - 50u);
        w_u16(packet_address + 0x6A, top + 13);
        w_u16(packet_address + 0x70, 50);
        w_u16(packet_address + 0x72, top + 13);
        w_u16(packet_address + 0x80, 0u - 50u);
        w_u16(packet_address + 0x82, top);
        w_u16(packet_address + 0x88, 50);
        w_u16(packet_address + 0x8A, top);
        w_u16(packet_address + 0x90, 0u - 50u);
        w_u16(packet_address + 0x92, top + 13);
        w_u16(packet_address + 0x98, 50);
        w_u16(packet_address + 0x9A, top + 13);
    }
    else if (phase >= 33 && phase < 43)
    {
        if (phase < 37)
        {
            w_u32(actor_address + 0xF8, 768);
            w_u32(actor_address + 0xFC, 768);
            w_u16(packet_address + 8, 0u - 160u);
            w_u16(packet_address + 0x18, 0u - 160u);
            w_u16(packet_address + 0x0A, 0u - 112u);
            w_u16(packet_address + 0x10, 0);
            w_u16(packet_address + 0x12, 0u - 112u);
            w_u16(packet_address + 0x1A, 112);
            w_u16(packet_address + 0x20, 0);
            w_u16(packet_address + 0x22, 112);
            w_u16(packet_address + 0x30, 0);
            w_u16(packet_address + 0x32, 0u - 112u);
            w_u16(packet_address + 0x38, 160);
            w_u16(packet_address + 0x3A, 0u - 112u);
            w_u16(packet_address + 0x40, 0);
            w_u16(packet_address + 0x42, 112);
            w_u16(packet_address + 0x48, 160);
            w_u16(packet_address + 0x4A, 112);
        }
        else
        {
            first_extent = 80u * (phase - 36u) / 6u;
            second_extent = 28u * (phase - 36u) / 6u;
            third_extent = 52u * (phase - 36u) / 6u;
            w_u32(actor_address + 0x108, 256);
            w_u32(actor_address + 0x10C, 256);
            w_u32(actor_address + 0x114, 256);
            w_u16(packet_address + 0xAA, 0u - 44u);
            w_u16(packet_address + 0xB2, 0u - 44u);
            w_u16(packet_address + 0xBA, 0u - 36u);
            w_u16(packet_address + 0xC2, 0u - 36u);
            w_u16(packet_address + 0xD2, 46);
            w_u16(packet_address + 0xDA, 46);
            w_u16(packet_address + 0xE2, 58);
            w_u16(packet_address + 0xEA, 58);
            w_u8(packet_address + 0xA4, 100);
            w_u8(packet_address + 0xA5, 160);
            w_u8(packet_address + 0xA6, 135);
            w_u8(packet_address + 0xCC, 100);
            w_u8(packet_address + 0xCD, 160);
            w_u8(packet_address + 0xCE, 135);
            w_u16(packet_address + 0x122, 0);
            w_u16(packet_address + 0x12A, 0);
            w_u16(packet_address + 0x132, 8);
            w_u16(packet_address + 0x13A, 8);
            w_u16(packet_address + 0xA8, 0u - first_extent);
            w_u16(packet_address + 0xB0, first_extent);
            w_u16(packet_address + 0xB8, 0u - first_extent);
            w_u16(packet_address + 0xC0, first_extent);
            w_u16(packet_address + 0xD0, 0u - second_extent);
            w_u16(packet_address + 0xD8, second_extent);
            w_u16(packet_address + 0xE0, 0u - second_extent);
            w_u16(packet_address + 0xE8, second_extent);
            w_u16(packet_address + 0x120, 0u - third_extent);
            w_u16(packet_address + 0x128, third_extent);
            w_u16(packet_address + 0x130, 0u - third_extent);
            w_u16(packet_address + 0x138, third_extent);
            w_u8(packet_address + 0x11C, 100);
            w_u8(packet_address + 0x11D, 160);
            w_u8(packet_address + 0x11E, 135);
        }
        alpha = ((phase - 32u) << 7) / 10u;
        w_u8(packet_address + 4, alpha);
        w_u8(packet_address + 5, alpha);
        w_u8(packet_address + 6, alpha);
        w_u8(packet_address + 0x2C, alpha);
        w_u8(packet_address + 0x2D, alpha);
        w_u8(packet_address + 0x2E, alpha);
    }
    else if (phase == 43)
    {
        texture_hash = string_code(0x800D623C);
        set_quad_texture(texture_hash, packet_address + 0xA0);
        texture_hash = string_code(0x800D6244);
        set_quad_texture(texture_hash, packet_address + 0xC8);
        texture_hash = string_code(0x800D6258);
        set_quad_texture(texture_hash, packet_address + 0x118);
    }
    else if (phase > 44 && phase < 49)
    {
        title_initialize_secondary_frame_geometry(actor_address, 0u - 80u, 0u - 44u, 160, 8, 255, 1);
        if (phase == 48)
            w_u32(actor_address + 0x0B10, 1);
    }
    phase = r_u32(actor_address + 0x249C);
    w_u32(actor_address + 0x249C, phase + 1);
}

/* Native entry animation for the full extra menu */
static void title_animate_full_extra_menu_entry(uint32 actor_address)
{
    uint32 phase;
    uint32 packet_address = actor_address + 0x4F8;
    uint32 distance;
    uint32 left;
    uint32 right;
    uint32 second_left;
    uint32 second_right;
    uint32 top;
    uint32 alpha;
    uint32 first_extent;
    uint32 second_extent;
    uint32 third_extent;
    uint32 texture_hash;

    phase = r_u32(actor_address + 0x249C);
    if ((sint32)phase < 9)
    {
        distance = phase * 30u;
        left = 190u - distance;
        right = left + 100u;
        second_left = distance - 290u;
        second_right = distance - 190u;
        w_u32(actor_address + 0x100, 256);
        w_u32(actor_address + 0x104, 256);
        w_u16(packet_address + 0x58, left);
        w_u16(packet_address + 0x68, left);
        w_u16(packet_address + 0x60, right);
        w_u16(packet_address + 0x70, right);
        w_u16(packet_address + 0x5A, 0u - 13u);
        w_u16(packet_address + 0x62, 0u - 13u);
        w_u16(packet_address + 0x82, 0u - 13u);
        w_u16(packet_address + 0x8A, 0u - 13u);
        w_u16(packet_address + 0x6A, 0);
        w_u16(packet_address + 0x72, 0);
        w_u8(packet_address + 0x54, 70);
        w_u8(packet_address + 0x55, 100);
        w_u8(packet_address + 0x56, 90);
        w_u16(packet_address + 0x80, second_left);
        w_u16(packet_address + 0x88, second_right);
        w_u16(packet_address + 0x90, second_left);
        w_u16(packet_address + 0x92, 0);
        w_u16(packet_address + 0x98, second_right);
        w_u16(packet_address + 0x9A, 0);
        w_u8(packet_address + 0x7C, 70);
        w_u8(packet_address + 0x7D, 100);
        w_u8(packet_address + 0x7E, 90);
        if (phase == 1)
            function_8003483c(0, 63, 125);
    }
    else if (phase >= 13 && phase < 29)
    {
        if (phase < 17)
            alpha = 255u * (phase - 12u) / 4u;
        else if (phase < 25)
            alpha = 255;
        else
            alpha = 255u - 255u * (phase - 24u) / 4u;
        title_initialize_secondary_frame_geometry(actor_address, 0u - 50u, 0u - 13u, 100, 13, alpha, 0);
    }
    else if (phase >= 29 && phase < 33)
    {
        top = 0u - 13u - 20u * (phase - 28u);
        w_u16(packet_address + 0x5A, top);
        w_u16(packet_address + 0x62, top);
        w_u16(packet_address + 0x58, 0u - 50u);
        w_u16(packet_address + 0x60, 50);
        w_u16(packet_address + 0x68, 0u - 50u);
        w_u16(packet_address + 0x6A, top + 13);
        w_u16(packet_address + 0x70, 50);
        w_u16(packet_address + 0x72, top + 13);
        w_u16(packet_address + 0x80, 0u - 50u);
        w_u16(packet_address + 0x82, top);
        w_u16(packet_address + 0x88, 50);
        w_u16(packet_address + 0x8A, top);
        w_u16(packet_address + 0x90, 0u - 50u);
        w_u16(packet_address + 0x92, top + 13);
        w_u16(packet_address + 0x98, 50);
        w_u16(packet_address + 0x9A, top + 13);
    }
    else if (phase >= 33 && phase < 43)
    {
        if (phase < 37)
        {
            w_u32(actor_address + 0xF8, 768);
            w_u32(actor_address + 0xFC, 768);
            w_u16(packet_address + 8, 0u - 160u);
            w_u16(packet_address + 0x18, 0u - 160u);
            w_u16(packet_address + 0x0A, 0u - 112u);
            w_u16(packet_address + 0x10, 0);
            w_u16(packet_address + 0x12, 0u - 112u);
            w_u16(packet_address + 0x1A, 112);
            w_u16(packet_address + 0x20, 0);
            w_u16(packet_address + 0x22, 112);
            w_u16(packet_address + 0x30, 0);
            w_u16(packet_address + 0x32, 0u - 112u);
            w_u16(packet_address + 0x38, 160);
            w_u16(packet_address + 0x3A, 0u - 112u);
            w_u16(packet_address + 0x40, 0);
            w_u16(packet_address + 0x42, 112);
            w_u16(packet_address + 0x48, 160);
            w_u16(packet_address + 0x4A, 112);
        }
        else
        {
            first_extent = 80u * (phase - 36u) / 6u;
            second_extent = 28u * (phase - 36u) / 6u;
            third_extent = 52u * (phase - 36u) / 6u;
            distance = 4u * (phase - 36u);
            w_u32(actor_address + 0x108, 256);
            w_u32(actor_address + 0x10C, 256);
            w_u32(actor_address + 0x110, 256);
            w_u32(actor_address + 0x114, 256);
            w_u16(packet_address + 0xAA, 0u - 53u);
            w_u16(packet_address + 0xB2, 0u - 53u);
            w_u16(packet_address + 0xBA, 0u - 45u);
            w_u16(packet_address + 0xC2, 0u - 45u);
            w_u16(packet_address + 0xD2, 46);
            w_u16(packet_address + 0xDA, 46);
            w_u16(packet_address + 0xE2, 58);
            w_u16(packet_address + 0xEA, 58);
            w_u8(packet_address + 0xA4, 100);
            w_u8(packet_address + 0xA5, 160);
            w_u8(packet_address + 0xA6, 135);
            w_u8(packet_address + 0xCC, 100);
            w_u8(packet_address + 0xCD, 160);
            w_u8(packet_address + 0xCE, 135);
            w_u16(packet_address + 0xFA, 0u - 21u);
            w_u16(packet_address + 0x102, 0u - 21u);
            w_u16(packet_address + 0x10A, 0u - 13u);
            w_u16(packet_address + 0xA8, 0u - first_extent);
            w_u16(packet_address + 0xB8, 0u - first_extent);
            w_u16(packet_address + 0xB0, first_extent);
            w_u16(packet_address + 0xC0, first_extent);
            w_u16(packet_address + 0xD0, 0u - second_extent);
            w_u16(packet_address + 0xD8, second_extent);
            w_u16(packet_address + 0xE0, 0u - second_extent);
            w_u16(packet_address + 0xE8, second_extent);
            w_u16(packet_address + 0xF8, 0u - distance);
            w_u16(packet_address + 0x100, distance);
            w_u16(packet_address + 0x108, 0u - distance);
            w_u16(packet_address + 0x110, distance);
            w_u16(packet_address + 0x112, 0u - 13u);
            w_u8(packet_address + 0xF4, 100);
            w_u8(packet_address + 0xF5, 160);
            w_u8(packet_address + 0xF6, 135);
            w_u16(packet_address + 0x128, third_extent);
            w_u16(packet_address + 0x138, third_extent);
            w_u8(packet_address + 0x11C, 100);
            w_u8(packet_address + 0x11D, 160);
            w_u8(packet_address + 0x11E, 135);
            w_u16(packet_address + 0x122, 11);
            w_u16(packet_address + 0x12A, 11);
            w_u16(packet_address + 0x120, 0u - third_extent);
            w_u16(packet_address + 0x130, 0u - third_extent);
            w_u16(packet_address + 0x132, 19);
            w_u16(packet_address + 0x13A, 19);
        }
        alpha = ((phase - 32u) << 7) / 10u;
        w_u8(packet_address + 4, alpha);
        w_u8(packet_address + 5, alpha);
        w_u8(packet_address + 6, alpha);
        w_u8(packet_address + 0x2C, alpha);
        w_u8(packet_address + 0x2D, alpha);
        w_u8(packet_address + 0x2E, alpha);
    }
    else if (phase == 43)
    {
        texture_hash = string_code(0x800D623C);
        set_quad_texture(texture_hash, packet_address + 0xA0);
        texture_hash = string_code(0x800D6244);
        set_quad_texture(texture_hash, packet_address + 0xC8);
        texture_hash = string_code(0x800D624C);
        set_quad_texture(texture_hash, packet_address + 0xF0);
        texture_hash = string_code(0x800D6258);
        set_quad_texture(texture_hash, packet_address + 0x118);
    }
    else if (phase > 44 && phase < 49)
    {
        title_initialize_secondary_frame_geometry(actor_address, 0u - 80u, 0u - 53u, 160, 8, 255, 1);
        if (phase == 48)
            w_u32(actor_address + 0x0B10, 1);
    }
    phase = r_u32(actor_address + 0x249C);
    w_u32(actor_address + 0x249C, phase + 1);
}

/* Native option-toggle region of the extra menu */
static void title_toggle_extra_menu_option(uint32 actor_address, uint32 buttons, uint32 top)
{
    uint32 packet_address = actor_address + 0x4F8;
    uint32 texture_hash;
    uint32 left;
    uint32 right;

    if (buttons & 0x2000)
    {
        if (r_u32(actor_address + 0x24A0))
            return;
        function_8003483c(0, 63, 127);
        w_u32(actor_address + 0x24A0, 1);
        texture_hash = string_code(0x800D6260);
        set_quad_texture(texture_hash, packet_address + 0x168);
        w_u8(packet_address + 0x16C, 70);
        w_u8(packet_address + 0x16D, 100);
        w_u8(packet_address + 0x16E, 90);
        texture_hash = string_code(0x800D6268);
        set_quad_texture(texture_hash, packet_address + 0x190);
        w_u8(packet_address + 0x195, 160);
        w_u8(packet_address + 0x196, 135);
        left = 42;
        right = 56;
        w_u16(packet_address + 0x1C2, top);
        w_u16(packet_address + 0x1CA, top);
        w_u8(packet_address + 0x194, 100);
    }
    else if (buttons & 0x8000)
    {
        if (r_u32(actor_address + 0x24A0) != 1)
            return;
        function_8003483c(0, 63, 127);
        w_u32(actor_address + 0x24A0, 0);
        texture_hash = string_code(0x800D6274);
        set_quad_texture(texture_hash, packet_address + 0x168);
        w_u8(packet_address + 0x16D, 160);
        w_u8(packet_address + 0x16C, 100);
        w_u8(packet_address + 0x16E, 135);
        texture_hash = string_code(0x800D627C);
        set_quad_texture(texture_hash, packet_address + 0x190);
        w_u8(packet_address + 0x194, 70);
        w_u8(packet_address + 0x196, 90);
        left = 0u - 69u;
        right = 0u - 42u;
        w_u16(packet_address + 0x1C2, top);
        w_u16(packet_address + 0x1CA, top);
        w_u8(packet_address + 0x195, 100);
    }
    else
        return;
    w_u16(packet_address + 0x1C0, left);
    w_u16(packet_address + 0x1C8, right);
    w_u16(packet_address + 0x1D0, left);
    w_u16(packet_address + 0x1D2, top + 2);
    w_u16(packet_address + 0x1D8, right);
    w_u16(packet_address + 0x1DA, top + 2);
}

/* Native return from the extra-menu selection panel */
static uint32 title_close_extra_menu_panel(uint32 actor_address, uint32 category, uint32 cancel)
{
    uint32 index;

    for (index = 0; index < 10; ++index)
    {
        if (category == 2 && index == 4)
            continue;
        w_u32(actor_address + 0x100 + index * 4u, 256);
    }
    if (cancel)
        w_u32(actor_address + 0x0B10, 3);
    for (index = 0; index < 5; ++index)
        w_u32(actor_address + 0x128 + index * 4u, 0);
    if (!cancel)
        w_u32(actor_address + 0x0B10, 3);
    title_initialize_secondary_frame_geometry(actor_address, 0u - 52u, category == 2 ? 0u - 25u : 0u - 13u, 104, 8, 255, 1);
    return function_8003483c(0, 63, 33);
}

/* Native extra-menu region of the input controller */
static uint32 title_process_extra_menu_input(uint32 actor_address, uint32 buttons, uint32 *procedure_arguments)
{
    uint32 category;
    uint32 phase;
    uint32 next_phase = 0;
    uint32 x = 0;
    uint32 y = 0;
    uint32 width = 0;
    uint32 height = 0;
    uint32 value;
    uint32 procedure;
    uint32 flags;

    category = r_u32(actor_address + 0x0B14);
    if (category >= 4)
        return (sint32)category < 2 ? 1 : 3;
    phase = r_u32(actor_address + 0x0B10);
    if (phase == 0)
    {
        if (category == 0)
            title_animate_basic_extra_menu_entry(actor_address);
        else if (category == 1)
            title_animate_album_extra_menu_entry(actor_address);
        else if (category == 2)
            title_animate_demo_extra_menu_entry(actor_address);
        else
            title_animate_full_extra_menu_entry(actor_address);
    }
    else if (phase == 7)
        title_fade_extra_menu_to_main(actor_address);
    else if (category == 0)
    {
        if (phase == 1 && (buttons & 0x4000))
        {
            next_phase = 6;
            x = 0u - 28u;
            y = 46;
            width = 56;
            height = 12;
        }
        else if (phase == 6 && (buttons & 0x1000))
        {
            next_phase = 1;
            x = 0u - 80u;
            y = 0u - 22u;
            width = 160;
            height = 8;
        }
    }
    else if (category == 1)
    {
        if ((phase == 1 && (buttons & 0x4000)) || (phase == 6 && (buttons & 0x1000)))
        {
            next_phase = 2;
            x = 0u - 24u;
            y = 0u - 3u;
            width = 48;
            height = 8;
        }
        else if (phase == 2)
        {
            if (buttons & 0x4000)
            {
                next_phase = 6;
                x = 0u - 28u;
                y = 46;
                width = 56;
                height = 12;
            }
            else if (buttons & 0x1000)
            {
                next_phase = 1;
                x = 0u - 80u;
                y = 0u - 38u;
                width = 160;
                height = 8;
            }
        }
    }
    else
    {
        if (phase == 1 && (buttons & 0x4000))
        {
            next_phase = category == 2 ? 3 : 2;
            x = category == 2 ? 0u - 52u : 0u - 24u;
            y = category == 2 ? 0 : 0u - 21u;
            width = category == 2 ? 104 : 48;
            height = 8;
        }
        else if (phase == 6 && (buttons & 0x1000))
        {
            next_phase = 3;
            x = 0u - 52u;
            y = category == 2 ? 0 : 11;
            width = 104;
            height = 8;
        }
        else if (category == 3 && phase == 2)
        {
            if (buttons & 0x4000)
            {
                next_phase = 3;
                x = 0u - 52u;
                y = 11;
                width = 104;
                height = 8;
            }
            else if (buttons & 0x1000)
            {
                next_phase = 1;
                x = 0u - 80u;
                y = 0u - 53u;
                width = 160;
                height = 8;
            }
        }
        else if (phase == 3 || phase == 5)
        {
            if (buttons & 0x4000)
            {
                next_phase = 6;
                x = 0u - 28u;
                y = 46;
                width = 56;
                height = 12;
            }
            else if (buttons & 0x1000)
            {
                next_phase = phase == 5 ? 3 : category == 2 ? 1 : 2;
                if (phase == 5)
                {
                    x = 0u - 52u;
                    y = category == 2 ? 0 : 11;
                    width = 104;
                }
                else
                {
                    x = category == 2 ? 0u - 80u : 0u - 24u;
                    y = category == 2 ? 0u - 44u : 0u - 21u;
                    width = category == 2 ? 160 : 48;
                }
                height = 8;
            }
            else if (phase == 5)
                title_toggle_extra_menu_option(actor_address, buttons, category == 2 ? 5 : 16);
        }
    }
    if (next_phase)
    {
        w_u32(actor_address + 0x0B10, next_phase);
        title_initialize_secondary_frame_geometry(actor_address, x, y, width, height, 255, 1);
        function_8003483c(0, 63, 31);
    }
    if (buttons & 0x40)
    {
        value = r_u32(actor_address + 0x0B10);
        if (category >= 2 && value == 4)
            return title_close_extra_menu_panel(actor_address, category, 1);
        if (value == 0 || value == 7)
            return category >= 2 ? 7 : value;
        w_u32(actor_address + 0x0B10, 7);
        w_u32(actor_address + 0x249C, 0);
        function_8003483c(0, 63, 33);
        return (uint32)title_clear_nine_slots(actor_address);
    }
    if (!(buttons & 0x20))
        return 6;
    value = r_u32(actor_address + 0x0B10);
    if (value == 6)
    {
        w_u32(actor_address + 0x0B10, 7);
        w_u32(actor_address + 0x249C, 0);
        function_8003483c(0, 63, 33);
        return (uint32)title_clear_nine_slots(actor_address);
    }
    if (category >= 2 && value == 4)
    {
        if (r_u32(actor_address + 0x0B18) == 4)
            return title_close_extra_menu_panel(actor_address, category, 0);
        return function_8003483c(0, 63, 102);
    }
    if (value != 1 && !(category >= 1 && value == 2) && !(category >= 2 && value == 3))
        return category >= 2 ? 4 : 1;
    function_8003483c(0, 63, 102);
    phase = function_8008b188();
    if (phase)
        return phase;
    if (value == 3)
    {
        flags = r_u16(0x800B751C);
        procedure_arguments[0] = r_u32(actor_address + 0x0B1C);
        w_u16(0x800B751C, flags & 0xF7FF);
        procedure = r_u32(actor_address + 0x0AC8);
    }
    else if (value == 2)
        procedure = r_u32(actor_address + 0x0AB8);
    else
        procedure = r_u32(actor_address + 0x0AC4);
    gcl_exec_procedure(procedure, 2, procedure_arguments);
    return request_actor_destruction(actor_address);
}

uint32 title_process_menu_input(uint32 actor_address)
{
    uint32 procedure_arguments[2];
    uint32 input_address;
    uint32 buttons;
    uint32 activity;
    uint32 held;
    uint32 value;
    uint32 state;
    uint32 selection;
    uint32 procedure;
    uint32 flag;

    FUNCTION_MARKER(0x800C7B58, "title");
    input_address = r_u32(actor_address + 0x0A40);
    procedure_arguments[0] = r_u32(actor_address + 0x24A4);
    buttons = r_u16(input_address + 2);
    activity = r_u16(input_address + 0x12);
    held = r_u16(input_address);
    procedure_arguments[1] = r_u32(actor_address + 0x0AFC);
    if (!buttons && !activity)
    {
        value = r_u32(actor_address + 0x0AD4);
        w_u32(actor_address + 0x0AD4, value + 1);
    }
    else
        w_u32(actor_address + 0x0AD4, 0);
    if (r_s32(actor_address + 0x0AD4) >= 1000)
    {
        w_u32(actor_address + 0x0A48, 15);
        w_u32(actor_address + 0x0AD4, 0);
        w_u32(actor_address + 0x0AD8, 0);
        function_80034b24(0x01FFFF0C, 0);
    }
    value = r_u32(actor_address + 0x0AE0);
    if (value)
        return value;
    state = r_u32(actor_address + 0x0A48);
    if (state >= 22)
        return state << 2;
    switch (state)
    {
    case 0:
    case 1:
        if (!buttons)
            return state + 2;
        w_u32(actor_address + 0x0A48, state + 2);
        function_8003a020();
        value = function_8008b188();
        if (value == 1)
            return function_80034b24(0x01FFFFFF, 0);
        return value;
    case 2:
    case 3:
    case 17:
        return 0x800CBF70;
    case 4:
        if (!(buttons & 0x0800))
            return 1;
        w_u32(actor_address + 0x0AE0, 1);
        w_u32(actor_address + 0x0A48, 6);
        w_u8(actor_address + 0x0A7C, 128);
        w_u8(actor_address + 0x0A7D, 128);
        w_u8(actor_address + 0x0A7E, 128);
        return 128;
    case 5:
        if (buttons & 0x0800)
        {
            w_u32(actor_address + 0x0AE0, 1);
            w_u32(actor_address + 0x0A48, 6);
            w_u8(actor_address + 0x0A7C, 128);
            w_u8(actor_address + 0x0A7D, 128);
            w_u8(actor_address + 0x0A7E, 128);
        }
        return title_update_rgb_from_direction(actor_address);
    case 6:
        if (buttons & 0x0800)
        {
            selection = r_u32(actor_address + 0x0A4C);
            w_u32(actor_address + 0x0AE0, 1);
            w_u32(actor_address + 0x0A48, 7);
            title_prepare_main_menu_trio(actor_address, selection);
        }
        return title_update_rgb_from_direction(actor_address);
    case 7:
        selection = r_u32(actor_address + 0x0A4C);
        return title_process_main_menu_selection(actor_address, selection, buttons, held);
    case 8:
        if (r_u32(0x800AF370))
        {
            w_u32(actor_address + 0x0AE0, 1);
            w_u32(actor_address + 0x24C0, 0);
            w_u32(actor_address + 0x2480, 0);
            w_u32(actor_address + 0x2484, 0);
            w_u32(actor_address + 0x2488, 0);
            w_u32(actor_address + 0x248C, 0);
            w_u32(actor_address + 0x2490, 0);
            w_u32(actor_address + 0x0A48, 9);
            return 9;
        }
        value = function_8008b188();
        if (value)
            return value;
        procedure = r_u32(actor_address + 0x0AA4);
        break;
    case 9:
    case 16:
        w_u32(actor_address + 0x0A44, 0);
        w_u32(actor_address + 0x0AD4, 0);
        return 0x800C96E8;
    case 10:
    case 11:
    case 12:
    case 14:
        value = function_8008b188();
        if (value)
            return value;
        if (state == 10)
            procedure = r_u32(actor_address + 0x0AB4);
        else if (state == 11)
            procedure = r_u32(actor_address + 0x0AB0);
        else if (state == 12)
            procedure = r_u32(actor_address + 0x0AA8);
        else
            procedure = r_u32(actor_address + 0x0ACC);
        break;
    case 13:
        return title_process_extra_menu_input(actor_address, buttons, procedure_arguments);
    case 15:
        title_fade_menu_packets(actor_address);
        if (!(buttons & 0x0800))
            return 0;
        flag = r_u32(actor_address + 0x0A50);
        w_u32(actor_address + 0x0A48, 6);
        w_u32(actor_address + 0x0AE0, 1);
        w_u8(actor_address + 0x0A7C, 128);
        w_u8(actor_address + 0x0A7D, 128);
        w_u8(actor_address + 0x0A7E, 128);
        w_u32(actor_address + 0x0AD8, 0);
        if (!flag)
            w_u32(actor_address + 0x0A50, 1);
        if (!r_u32(actor_address + 0x0A54))
        {
            w_u32(actor_address + 0x0A54, 1);
            w_u32(actor_address + 0x16C, 0);
        }
        if (!r_u32(actor_address + 0x0A58))
        {
            w_u32(actor_address + 0x0A58, 1);
            w_u32(actor_address + 0x16C, 0);
        }
        w_u32(actor_address + 0x0A6C, 2);
        w_u32(actor_address + 0x180, 0);
        value = function_8008b188();
        if (value == 1)
            return function_80034b24(0x01FFFFFF, 0);
        return value;
    case 18:
    case 19:
        return title_process_card_prompt(actor_address, buttons);
    case 20:
        value = r_u32(actor_address + 0x24BC);
        if (!value)
        {
            w_u32(actor_address + 0x24BC, 1);
            return 1;
        }
        title_scan_card_capacity(actor_address);
        value = r_u32(actor_address + 0x24BC) + 1;
        w_u32(actor_address + 0x24BC, value);
        if ((sint32)value < 30)
            return 1;
        w_u32(actor_address + 0x0A48, 8);
        return 8;
    case 21:
        return title_process_difficulty_selection(actor_address, buttons);
    default:
        return state << 2;
    }
    gcl_exec_procedure(procedure, 2, procedure_arguments);
    return request_actor_destruction(actor_address);
}

uint32 title_create_menu_actor(uint32 script_address)
{
    uint32 flags;
    uint32 actor_address;

    FUNCTION_MARKER(0x800D5580, "title");
    flags = r_u32(0x800ADB44);
    w_u32(0x800ADB44, flags | 0x004A6000);
    actor_address = actor_new(1, 0x24CC);
    if (!actor_address)
        return 0;
    actor_set_named(actor_address, 0x800D26E8, 0x800D2F7C, 0x800D6ABC);
    if (title_initialize_menu_actor(actor_address, script_address) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 title_update_menu_actor(uint32 actor_address)
{
    uint32 ordering_address;
    uint32 frame;
    uint32 state;
    uint32 selection;
    uint32 first;
    uint32 second;
    uint32 value;
    uint32 index;

    FUNCTION_MARKER(0x800D26E8, "title");
    frame = r_u32(0x800AE0A0);
    ordering_address = r_u32(0x800B4358 + (frame << 2));
    title_process_menu_input(actor_address);
    if (!r_u32(actor_address + 0x24A8))
        title_scan_card_unlocks(actor_address);
    state = r_u32(actor_address + 0x0A48);
    switch (state)
    {
    case 0:
        if (r_u32(actor_address + 0x0AE0))
        {
            function_80039fd4();
            title_clear_menu_slots(actor_address);
            title_clear_seventeen_slots(actor_address);
            w_u32(actor_address + 0x0AE0, 0);
            w_u32(actor_address + 0x78, 256);
            w_u32(actor_address + 0x7C, 256);
        }
        title_fade_packet_pair_to_state(actor_address, 18, 1);
        value = r_u32(actor_address + 0x160);
        w_u32(actor_address + 0x160, value + 1);
        break;
    case 1:
        if (r_u32(actor_address + 0x0AE0))
        {
            title_clear_menu_slots(actor_address);
            w_u32(actor_address + 0x0AE0, 0);
            w_u32(actor_address + 0x80, 256);
            w_u32(actor_address + 0x84, 256);
        }
        title_fade_packet_pair_to_state(actor_address, 20, 15);
        value = r_u32(actor_address + 0x160);
        w_u32(actor_address + 0x0AD4, 0);
        w_u32(actor_address + 0x160, value + 1);
        break;
    case 2:
    case 3:
        title_fade_packet_pair_to_menu(actor_address, state == 2 ? 18 : 20);
        value = r_u32(actor_address + 0x160);
        w_u32(actor_address + 0x0AD4, 0);
        w_u32(actor_address + 0x160, value + 1);
        break;
    case 4:
        if (r_u32(actor_address + 0x0AE0))
        {
            title_clear_menu_slots(actor_address);
            w_u32(actor_address + 0x30, 1792);
            w_u32(actor_address + 0x34, 1792);
            w_u32(actor_address + 0x38, 1792);
            w_u32(actor_address + 0x3C, 1536);
            w_u32(actor_address + 0x40, 1280);
            w_u32(actor_address + 0x44, 1280);
            w_u32(actor_address + 0x48, 1280);
            w_u32(actor_address + 0x0AE0, 0);
            w_u32(actor_address + 0x4C, 256);
            function_80034b24(0x01000001, 0);
        }
        title_scroll_grayscale_background(actor_address, 0);
        title_animate_grayscale_vertical_texture(actor_address, 3);
        title_animate_background_segments(actor_address, 4);
        title_flash_primary_packet(actor_address, 7);
        first = r_u32(actor_address + 0x160);
        second = r_u32(actor_address + 0x164);
        w_u32(actor_address + 0x160, first + 1);
        first = r_u32(actor_address + 0x168);
        w_u32(actor_address + 0x164, second + 1);
        second = r_u32(actor_address + 0x16C);
        w_u32(actor_address + 0x168, first + 1);
        first = r_u32(actor_address + 0x174);
        w_u32(actor_address + 0x16C, second + 1);
        second = r_u32(actor_address + 0x178);
        w_u32(actor_address + 0x174, first + 1);
        first = r_u32(actor_address + 0x17C);
        w_u32(actor_address + 0x178, second + 1);
        second = r_u32(actor_address + 0x180);
        w_u32(actor_address + 0x17C, first + 1);
        first = r_u32(actor_address + 0x184);
        w_u32(actor_address + 0x180, second + 1);
        value = r_u32(actor_address + 0x160);
        w_u32(actor_address + 0x184, first + 1);
        if ((sint32)value >= 192)
        {
            w_u32(actor_address + 0x0A48, 5);
            w_u32(actor_address + 0x0AE0, 1);
        }
        break;
    case 5:
    case 6:
    case 7:
        if (r_u32(actor_address + 0x0AE0))
        {
            title_clear_menu_slots(actor_address);
            w_u32(actor_address + 0x30, 1792);
            w_u32(actor_address + 0x34, 1792);
            w_u32(actor_address + 0x38, 1792);
            w_u32(actor_address + 0x3C, 1536);
            w_u32(actor_address + 0x40, 1280);
            w_u32(actor_address + 0x44, 1280);
            w_u32(actor_address + 0x48, 1280);
            if (state == 7)
            {
                w_u32(actor_address + 0x4C, 256);
                w_u32(actor_address + 0x50, 256);
            }
            w_u32(actor_address + 0x54, 768);
            w_u32(actor_address + 0x58, 512);
            if (state == 6)
                w_u32(actor_address + 0x5C, 1024);
            w_u32(actor_address + 0x0AE0, 0);
            if (state != 7)
            {
                w_u32(actor_address + 0x4C, 256);
                w_u32(actor_address + 0x50, 256);
                if (state == 5)
                    w_u32(actor_address + 0x5C, 1024);
                w_u32(actor_address + 0x60, 256);
            }
            else
            {
                w_u32(actor_address + 0x5C, 1024);
                if (!function_8008b188())
                    function_80034b24(0x01000001, 0);
                selection = r_u32(actor_address + 0x0A4C);
                if (selection < 6)
                {
                    /* Original six-entry switch selects the visible trio */
                    w_u32(actor_address + 0xE0, selection == 0 || selection == 1 || selection == 5 ? 256 : 0);
                    w_u32(actor_address + 0xE4, selection <= 2 ? 256 : 0);
                    w_u32(actor_address + 0xE8, selection >= 1 && selection <= 3 ? 256 : 0);
                    w_u32(actor_address + 0xEC, selection >= 2 && selection <= 4 ? 256 : 0);
                    w_u32(actor_address + 0xF0, selection >= 3 ? 256 : 0);
                    w_u32(actor_address + 0xF4, selection == 0 || selection >= 4 ? 256 : 0);
                }
            }
            if (state == 6)
            {
                for (index = 0; index < 6; ++index)
                {
                    w_u8(actor_address + 0x2A4 + index * 40u, 128);
                    w_u8(actor_address + 0x2A5 + index * 40u, 128);
                    w_u8(actor_address + 0x2A6 + index * 40u, 128);
                }
                if (!r_u32(actor_address + 0x0A50))
                    w_u32(actor_address + 0x0A50, 1);
                if (!r_u32(actor_address + 0x0A54))
                {
                    w_u32(actor_address + 0x0A54, 1);
                    w_u32(actor_address + 0x16C, 0);
                }
                if (!r_u32(actor_address + 0x0A58))
                {
                    w_u32(actor_address + 0x0A58, 1);
                    w_u32(actor_address + 0x16C, 0);
                }
                w_u32(actor_address + 0x0A6C, 2);
                w_u32(actor_address + 0x180, 0);
                w_u32(actor_address + 0x0AD4, 0);
                function_80034b24(0x01000001, 0);
            }
        }
        title_update_color_cycle(actor_address);
        title_prepare_complementary_color(actor_address);
        title_scroll_background_segments(actor_address, 0);
        title_animate_vertical_texture(actor_address, 3);
        title_animate_colored_background(actor_address, 4);
        if (state == 5)
        {
            title_flash_primary_packet(actor_address, 7);
            title_fade_secondary_packet(actor_address, 8);
            title_fade_secondary_packet_pair(actor_address, 9);
            title_fade_red_packet(actor_address, 12);
            title_fade_delayed_packet(actor_address, 11);
            first = r_u32(actor_address + 0x160);
            second = r_u32(actor_address + 0x168);
            w_u32(actor_address + 0x160, first + 1);
            first = r_u32(actor_address + 0x164);
            w_u32(actor_address + 0x168, second + 1);
            second = r_u32(actor_address + 0x170);
            w_u32(actor_address + 0x164, first + 1);
            first = r_u32(actor_address + 0x16C);
            w_u32(actor_address + 0x170, second + 1);
            second = r_u32(actor_address + 0x178);
            w_u32(actor_address + 0x16C, first + 1);
            first = r_u32(actor_address + 0x174);
            w_u32(actor_address + 0x178, second + 1);
            second = r_u32(actor_address + 0x180);
            w_u32(actor_address + 0x174, first + 1);
            first = r_u32(actor_address + 0x17C);
            w_u32(actor_address + 0x180, second + 1);
            value = r_u32(actor_address + 0x160);
            w_u32(actor_address + 0x17C, first + 1);
            first = r_u32(actor_address + 0x184);
            w_u32(actor_address + 0x184, first + 1);
            if ((sint32)value >= 408)
            {
                w_u32(actor_address + 0x0A48, 6);
                w_u32(actor_address + 0x0A6C, 2);
                w_u32(actor_address + 0x180, 0);
                w_u32(actor_address + 0x0AE0, 1);
            }
        }
        else
        {
            if (state == 6)
                title_pulse_red_packet(actor_address, 12);
            else
            {
                selection = r_u32(actor_address + 0x0A4C);
                if (selection < 6)
                    title_pulse_red_gouraud_quad(actor_address, selection);
            }
            title_update_eye_animation(actor_address, 10);
            if (state == 7)
                title_update_menu_selection(actor_address);
            first = r_u32(actor_address + 0x160);
            second = r_u32(actor_address + 0x164);
            w_u32(actor_address + 0x160, first + 1);
            first = r_u32(actor_address + 0x168);
            w_u32(actor_address + 0x164, second + 1);
            second = r_u32(actor_address + 0x16C);
            w_u32(actor_address + 0x168, first + 1);
            first = r_u32(actor_address + 0x170);
            w_u32(actor_address + 0x16C, second + 1);
            second = r_u32(actor_address + 0x180);
            w_u32(actor_address + 0x170, first + 1);
            w_u32(actor_address + 0x180, second + 1);
        }
        break;
    case 9:
    case 16:
        if (r_u32(actor_address + 0x0AE0))
        {
            title_clear_menu_slots(actor_address);
            if (state == 16)
            {
                title_clear_seventeen_slots(actor_address);
                title_clear_nine_slots(actor_address);
            }
            w_u32(actor_address + 0x0AE0, 0);
            w_u32(actor_address + 0x2498, 0);
            value = title_create_logo_actor(actor_address + 0x2498);
            w_u32(actor_address + 0x247C, value);
        }
        if (state == 9)
            title_update_disc_transition(actor_address);
        else
            title_update_option_procedure(actor_address);
        break;
    case 13:
        w_u32(actor_address + 0x0AD4, 0);
        title_draw_option_palettes(actor_address, ordering_address);
        break;
    case 18:
    case 19:
        w_u32(actor_address + 0x0AD4, 0);
        title_draw_card_confirmation(actor_address, ordering_address);
        break;
    case 21:
        w_u32(actor_address + 0x0AD4, 0);
        title_draw_difficulty_choices(actor_address, ordering_address);
        break;
    default:
        break;
    }
    return title_copy_menu_packets(actor_address);
}

uint32 title_scan_card_capacity(uint32 actor_address)
{
    unsigned char snapshot[424];
    sint32 checks[2];
    uint32 errors[2] = {0, 0};
    uint32 full[2] = {0, 0};
    uint32 prefix_address;
    uint32 slot;
    uint32 directory_address;
    uint32 offset;
    uint32 value;
    uint32 index;
    uint32 entry;
    uint32 byte;
    uint32 match;
    uint32 game_found;

    FUNCTION_MARKER(0x800C769C, "title");
    checks[0] = (sint32)card_poll_state(0);
    checks[1] = (sint32)card_poll_state(1);
    prefix_address = r_u32(0x800ADA0C);
    /* Original diagnostic callee has no effects */
    for (slot = 0; slot < 2; ++slot)
    {
        if (((uint32)checks[slot] & 3) == 3)
        {
            errors[slot] = 1;
            continue;
        }
        if (checks[slot] < 0)
            continue;
        directory_address = card_get_directory(slot);
        for (offset = 0; offset < 424; offset += 4)
        {
            value = r_u32(directory_address + offset);
            snapshot[offset] = (unsigned char)value;
            snapshot[offset + 1] = (unsigned char)(value >> 8);
            snapshot[offset + 2] = (unsigned char)(value >> 16);
            snapshot[offset + 3] = (unsigned char)(value >> 24);
        }
        if (snapshot[3])
            continue;
        game_found = 0;
        /* Valid card directories contain at most fifteen entries */
        for (index = 0; index < snapshot[2]; ++index)
        {
            entry = index * 28u;
            match = 1;
            for (byte = 0; byte < 12; ++byte)
            {
                value = r_u8(prefix_address + byte);
                if (snapshot[entry + byte + 4] != value)
                {
                    match = 0;
                    break;
                }
            }
            if (match && snapshot[entry + 16] == 'G')
                game_found = 1;
        }
        if (!game_found)
            full[slot] = 1;
    }
    w_u32(actor_address + 0x24AC, 0);
    w_u32(actor_address + 0x24B0, 0);
    if (full[0] == 1)
    {
        if (full[1] == 1)
        {
            w_u32(actor_address + 0x24AC, 1);
            w_u32(actor_address + 0x0A48, 18);
            w_u32(actor_address + 0x24C4, 3);
            w_u32(actor_address + 0x24C8, 3);
            w_u32(actor_address + 0x24B4, 1);
        }
        if (errors[1] == 1)
        {
            w_u32(actor_address + 0x24AC, 1);
            w_u32(actor_address + 0x0A48, 18);
            w_u32(actor_address + 0x24C4, 3);
            w_u32(actor_address + 0x24B4, 1);
            w_u32(actor_address + 0x24C8, 2);
        }
    }
    if (full[1] == 1 && errors[0] == 1)
    {
        w_u32(actor_address + 0x24AC, 1);
        w_u32(actor_address + 0x0A48, 18);
        w_u32(actor_address + 0x24C4, 2);
        w_u32(actor_address + 0x24B4, 1);
        w_u32(actor_address + 0x24C8, 3);
    }
    if (errors[0] == 1 && errors[1] == 1)
    {
        w_u32(actor_address + 0x24B0, 1);
        w_u32(actor_address + 0x0A48, 19);
        w_u32(actor_address + 0x24B4, 1);
        w_u32(actor_address + 0x24C4, 2);
        w_u32(actor_address + 0x24C8, 2);
    }
    value = r_u32(actor_address + 0x24B0);
    if (value)
        return value;
    value = r_u32(actor_address + 0x24AC);
    if (!value)
        w_u32(actor_address + 0x0A48, 8);
    return 8;
}

uint32 title_scan_card_unlocks(uint32 actor_address)
{
    unsigned char snapshot[424];
    uint32 prefix_address;
    sint32 checks[2];
    uint32 slot;
    uint32 directory_address;
    uint32 offset;
    uint32 value;
    uint32 index;
    uint32 entry;
    uint32 byte;
    uint32 match;
    uint32 type;
    uint32 rank;
    uint32 game_found = 0;
    uint32 photo_found = 0;
    uint32 vr_found = 0;
    uint32 category;

    FUNCTION_MARKER(0x800D0D24, "title");
    prefix_address = r_u32(0x800ADA0C);
    checks[0] = (sint32)card_poll_state(0);
    checks[1] = (sint32)card_poll_state(1);
    /* Original diagnostic callee has no effects */
    for (slot = 0; slot < 2; ++slot)
    {
        if (checks[slot] < 0)
            continue;
        directory_address = card_get_directory(slot);
        for (offset = 0; offset < 424; offset += 4)
        {
            value = r_u32(directory_address + offset);
            snapshot[offset] = (unsigned char)value;
            snapshot[offset + 1] = (unsigned char)(value >> 8);
            snapshot[offset + 2] = (unsigned char)(value >> 16);
            snapshot[offset + 3] = (unsigned char)(value >> 24);
        }
        /* Valid card directories contain at most fifteen entries */
        for (index = 0; index < snapshot[2]; ++index)
        {
            entry = index * 28u;
            match = 1;
            for (byte = 0; byte < 12; ++byte)
            {
                value = r_u8(prefix_address + byte);
                if (snapshot[entry + byte + 4] != value)
                {
                    match = 0;
                    break;
                }
            }
            if (!match)
                continue;
            type = snapshot[entry + 16];
            if (type == 'G')
            {
                game_found = 1;
                rank = (snapshot[entry + 21] - 64u) & 7;
                if (rank == 1)
                    w_u32(actor_address + 0x0B00, 1);
                else if (rank == 2)
                    w_u32(actor_address + 0x0B04, 1);
                else if (rank >= 3 && rank <= 6)
                {
                    w_u32(actor_address + 0x0B00, 1);
                    w_u32(actor_address + 0x0B04, 1);
                    if (rank == 4 || rank == 6)
                        w_u32(actor_address + 0x0B08, 1);
                    if (rank == 5 || rank == 6)
                        w_u32(actor_address + 0x0B0C, 1);
                }
            }
            else if (type == 'C')
                photo_found = 1;
            else if (type == 'V')
                vr_found = 1;
        }
    }
    if (game_found)
    {
        value = r_u32(actor_address + 0x0ADC);
        w_u32(actor_address + 0x0AF4, 1);
        if (value <= 2)
            w_u32(actor_address + 0x0A4C, 1);
    }
    if (photo_found)
        w_u32(actor_address + 0x0AF8, 1);
    if (vr_found)
        w_u32(actor_address + 0x0AFC, 1);
    if (r_u32(actor_address + 0x0B00))
    {
        if (!r_u32(actor_address + 0x0B04))
            category = 1;
        else if (r_u32(actor_address + 0x0B08))
            category = r_u32(actor_address + 0x0B0C) ? 6 : 4;
        else
            category = r_u32(actor_address + 0x0B0C) ? 5 : 3;
    }
    else
        category = r_u32(actor_address + 0x0B04) ? 2 : 0;
    w_u32(actor_address + 0x0B1C, category);
    if (r_u32(actor_address + 0x0AF8))
        value = r_u32(actor_address + 0x0B1C) ? 3 : 1;
    else
        value = r_u32(actor_address + 0x0B1C) ? 2 : 0;
    w_u32(actor_address + 0x0B14, value);
    r_u32(actor_address + 0x0AF4);
    r_u32(actor_address + 0x0AF8);
    r_u32(actor_address + 0x0AFC);
    r_u32(actor_address + 0x0B14);
    r_u32(actor_address + 0x0B1C);
    w_u32(actor_address + 0x24A4, 1);
    w_u32(actor_address + 0x24A8, 1);
    return 1;
}

uint32 title_update_font_record(uint32 actor_address, uint32 index)
{
    uint32 region_address;
    uint32 font_address;
    uint32 text_address;
    uint32 layout_address;
    uint32 mode;
    uint32 value;
    uint32 origin;
    sint32 height;

    FUNCTION_MARKER(0x800C5FB0, "title");
    region_address = actor_address + index * 224u;
    text_address = r_u32(region_address + 0x1034);
    if (!text_address)
        return index << 1;
    font_address = actor_address + 0x0B20 + index * 44u;
    font_draw_text(font_address, text_address);
    font_upload_buffer(font_address);
    font_upload_palette(xport_guest_ref(font_address));
    value = r_u8(font_address + 7);
    w_u16(region_address + 0x1040, value);
    value = r_u16(font_address + 0x1E);
    w_u16(region_address + 0x1042, value - 1);
    layout_address = 0x800C5980 + index * 12u;
    mode = r_u32(layout_address);
    if (mode == 0)
    {
        value = r_u16(layout_address + 4);
        w_u16(region_address + 0x103C, value);
        value = r_u16(layout_address + 6);
        w_u16(region_address + 0x103E, value);
    }
    else if (mode == 1)
    {
        value = r_u8(font_address + 7);
        origin = r_u16(layout_address + 4);
        w_u16(region_address + 0x103C, origin - (value >> 1));
        height = r_s16(font_address + 0x1E);
        origin = r_u16(layout_address + 6);
        w_u16(region_address + 0x103E, origin - (uint32)(height / 2));
    }
    w_u32(region_address + 0x1034, 0);
    w_u16(region_address + 0x1038, 1);
    return region_address;
}

uint32 title_draw_difficulty_choices(uint32 actor_address, uint32 ordering_address)
{
    static const uint32 text_addresses[3] = {0x800D67D0, 0x800D67D8, 0x800D67E0};
    static const uint32 text_x[3] = {144, 136, 144};
    static const uint32 frame_x[4] = {0u - 20u, 0u - 28u, 0u - 20u, 0u - 32u};
    static const uint32 frame_y[4] = {0u - 44u, 0u - 14u, 16, 46};
    static const uint32 frame_width[4] = {42, 58, 42, 70};
    uint32 selection;
    uint32 index;

    FUNCTION_MARKER(0x800D1F0C, "title");
    selection = r_u32(actor_address + 0x24B8);
    if (selection < 4)
    {
        for (index = 0; index < 3; ++index)
        {
            set_ui_text_position(text_x[index], 70 + index * 30u, 16);
            if (selection == index)
                set_ui_text_color(192, 192, 192);
            else
                set_ui_text_color(100, 160, 135);
            draw_ui_text(text_addresses[index], NULL, 0);
        }
        set_ui_text_position(132, 160, 16);
        if (selection == 3)
            set_ui_text_color(192, 192, 192);
        else if (r_u32(actor_address + 0x0B1C))
            set_ui_text_color(100, 160, 135);
        else
            set_ui_text_color(64, 64, 64);
        draw_ui_text(0x800D67E8, NULL, 0);
        title_initialize_secondary_frame_geometry(actor_address, frame_x[selection], frame_y[selection], frame_width[selection], 9, 255, 1);
        title_set_font_palette(actor_address, 4, selection < 2 ? 0 : 0x6739);
    }
    return title_draw_font_sprites(actor_address, ordering_address);
}

uint32 title_animate_grayscale_vertical_texture(uint32 actor_address, uint32 packet_index)
{
    uint32 packet_address;
    uint32 state;
    uint32 phase;
    uint32 color;
    uint32 y0;
    uint32 y1;
    uint32 y2;
    uint32 y3;
    uint32 next_state;
    uint32 texture;

    FUNCTION_MARKER(0x800CC9A8, "title");
    packet_address = actor_address + 0x188 + packet_index * 40u;
    state = r_u32(actor_address + 0x0A54);
    if (state >= 7)
        return state << 2;
    if (state == 0)
    {
        if (r_s32(actor_address + 0x168) >= 32)
        {
            w_u32(actor_address + 0x0A54, 1);
            w_u32(actor_address + 0x168, 0);
        }
        return 1;
    }
    next_state = state == 6 ? 1 : state + 1;
    if (state == 1 || state == 4)
    {
        phase = r_u32(actor_address + 0x168);
        y0 = r_u16(packet_address + 0x0A);
        y1 = r_u16(packet_address + 0x12);
        y3 = r_u16(packet_address + 0x22);
        color = phase << 1;
        y2 = r_u16(packet_address + 0x1A);
        w_u8(packet_address + 4, color);
        w_u8(packet_address + 5, color);
        w_u8(packet_address + 6, color);
        w_u16(packet_address + 0x0A, y0 - 1);
        w_u16(packet_address + 0x12, y1 - 1);
        w_u16(packet_address + 0x22, y3 - 1);
        w_u16(packet_address + 0x1A, y2 - 1);
    }
    else if (state == 2 || state == 5)
    {
        y0 = r_u16(packet_address + 0x0A);
        y1 = r_u16(packet_address + 0x12);
        w_u8(packet_address + 4, 128);
        w_u8(packet_address + 5, 128);
        w_u8(packet_address + 6, 128);
        y2 = r_u16(packet_address + 0x1A);
        y3 = r_u16(packet_address + 0x22);
        w_u16(packet_address + 0x0A, y0 - 1);
        w_u16(packet_address + 0x12, y1 - 1);
        w_u16(packet_address + 0x1A, y2 - 1);
        w_u16(packet_address + 0x22, y3 - 1);
    }
    else
    {
        phase = r_u32(actor_address + 0x168);
        y0 = r_u16(packet_address + 0x0A);
        y1 = r_u16(packet_address + 0x12);
        color = 128u - (phase << 1);
        y2 = r_u16(packet_address + 0x1A);
        y3 = r_u16(packet_address + 0x22);
        w_u8(packet_address + 4, color);
        w_u8(packet_address + 5, color);
        w_u8(packet_address + 6, color);
        w_u16(packet_address + 0x0A, y0 - 1);
        w_u16(packet_address + 0x12, y1 - 1);
        w_u16(packet_address + 0x1A, y2 - 1);
        w_u16(packet_address + 0x22, y3 - 1);
    }
    phase = r_u32(actor_address + 0x168);
    if ((sint32)phase < (state == 2 || state == 5 ? 148 : 64))
        return next_state;
    w_u32(actor_address + 0x0A54, next_state);
    w_u32(actor_address + 0x168, 0);
    if (state == 1 || state == 4)
    {
        w_u8(packet_address + 4, 128);
        w_u8(packet_address + 5, 128);
        w_u8(packet_address + 6, 128);
        return 128;
    }
    if (state == 2 || state == 5)
        return next_state;
    texture = find_texture(string_code(state == 3 ? 0x800D6390 : 0x800D6384));
    title_randomize_quad_texture_region(packet_address, texture, 6, 320, 500);
    w_u16(packet_address + 0x0A, 0xFF90);
    w_u16(packet_address + 0x12, 0xFF90);
    w_u16(packet_address + 8, 0xFF60);
    w_u16(packet_address + 0x10, 0xA0);
    w_u16(packet_address + 0x18, 0xFF60);
    w_u16(packet_address + 0x1A, 0x184);
    w_u16(packet_address + 0x20, 0xA0);
    w_u16(packet_address + 0x22, 0x184);
    return title_set_texture_blend_mode(packet_address, 2);
}

uint32 title_update_disc_transition(uint32 actor_address)
{
    uint32 values[2];
    uint32 frame;
    uint32 ordering_address;
    uint32 phase;
    uint32 exit_counter;
    uint32 procedure;

    FUNCTION_MARKER(0x800D1ABC, "title");
    values[0] = r_u32(actor_address + 0x24A4);
    values[1] = r_u32(actor_address + 0x0AFC);
    if (r_u32(actor_address + 0x2490))
    {
        exit_counter = r_u32(actor_address + 0x2488);
        w_u32(actor_address + 0x2488, exit_counter + 1);
    }
    title_update_selection_palettes(actor_address);
    frame = r_u32(0x800AE0A0);
    ordering_address = r_u32(0x800B4358 + (frame << 2));
    title_draw_font_sprites(actor_address, ordering_address);
    title_update_disc_menu(actor_address);
    if (!r_u32(actor_address + 0x24C0))
    {
        phase = r_u32(actor_address + 0x2484);
        if ((sint32)phase >= 160)
            w_u32(actor_address + 0x24C0, 1);
    }
    phase = r_u32(actor_address + 0x2484);
    exit_counter = r_u32(actor_address + 0x2488);
    ++phase;
    w_u32(actor_address + 0x2484, phase);
    if ((sint32)exit_counter < 72)
        return phase;
    procedure = r_u32(actor_address + 0x0AA4);
    gcl_exec_procedure(procedure, 2, values);
    return request_actor_destruction(actor_address);
}

uint32 title_draw_card_confirmation(uint32 actor_address, uint32 ordering_address)
{
    uint32 index;
    uint32 state;
    uint32 slot_state;
    uint32 selection;
    uint32 x;

    FUNCTION_MARKER(0x800D23D0, "title");
    for (index = 0; index < 24; ++index)
        title_set_font_palette(actor_address, index, 0);
    state = r_u32(actor_address + 0x0A48);
    if (state - 18u < 2)
    {
        title_set_font_palette(actor_address, 21, 0x6739);
        set_ui_text_position(54, 60, 16);
        set_ui_text_color(100, 160, 135);
        draw_ui_text(0x800D67F0, NULL, 0);
        slot_state = r_u32(actor_address + 0x24C4);
        set_ui_text_position(223, 60, 16);
        set_ui_text_color(181, 85, 42);
        draw_ui_text(slot_state == 3 ? 0x800D6808 : 0x800D6810, NULL, 0);
        set_ui_text_position(54, 75, 16);
        set_ui_text_color(100, 160, 135);
        draw_ui_text(0x800D6818, NULL, 0);
        slot_state = r_u32(actor_address + 0x24C8);
        set_ui_text_position(223, 75, 16);
        set_ui_text_color(181, 85, 42);
        draw_ui_text(slot_state == 3 ? 0x800D6808 : 0x800D6810, NULL, 0);
        set_ui_text_position(70, 100, 16);
        set_ui_text_color(100, 160, 135);
        draw_ui_text(0x800D6830, NULL, 0);
        set_ui_text_position(85, 115, 16);
        set_ui_text_color(100, 160, 135);
        draw_ui_text(0x800D684C, NULL, 0);
        selection = r_u32(actor_address + 0x24B4);
        set_ui_text_position(100, 150, 16);
        if (selection)
            set_ui_text_color(46, 72, 61);
        else
            set_ui_text_color(192, 192, 192);
        draw_ui_text(0x800D6864, NULL, 0);
        set_ui_text_position(200, 150, 16);
        if (selection)
            set_ui_text_color(192, 192, 192);
        else
            set_ui_text_color(46, 72, 61);
        draw_ui_text(0x800D6868, NULL, 0);
        x = selection ? 28u : 0u - 68u;
        title_initialize_secondary_frame_geometry(actor_address, x, 33, 40, 15, 255, 1);
    }
    return title_draw_font_sprites(actor_address, ordering_address);
}

uint32 title_draw_option_palettes(uint32 actor_address, uint32 ordering_address)
{
    uint32 index;
    uint32 state;
    uint32 category;
    uint32 selection;
    uint32 color;

    FUNCTION_MARKER(0x800D1D64, "title");
    for (index = 0; index < 24; ++index)
        title_set_font_palette(actor_address, index, 0);
    state = r_u32(actor_address + 0x0B10);
    if (state >= 1 && state <= 3)
        title_set_font_palette(actor_address, state + 5, 0x6739);
    else if (state == 5)
    {
        title_set_font_palette(actor_address, 9, 0x6739);
        title_set_font_palette(actor_address, 10, 0x6739);
        selection = r_u32(actor_address + 0x24A0) ? 12 : 11;
        title_set_font_palette(actor_address, selection, 0x6739);
    }
    else if (state == 6)
        title_set_font_palette(actor_address, 13, 0x6739);
    else if (state == 4)
    {
        category = r_u32(actor_address + 0x0B1C);
        if (category - 3u < 4)
        {
            selection = r_u32(actor_address + 0x0B18);
            if (selection < 5)
            {
                color = selection < 2 ? 0x654A : selection < 4 ? 0x2959 : 0x6739;
                title_set_font_palette(actor_address, selection + 14, color);
            }
        }
    }
    return title_draw_font_sprites(actor_address, ordering_address);
}

uint32 title_draw_font_sprites(uint32 actor_address, uint32 ordering_address)
{
    uint32 record_index = 0;
    uint32 page;
    uint32 attempt;
    uint32 emitted;
    uint32 record_address;
    uint32 base_address;
    uint32 sprite_address;
    uint32 shadow_address;
    uint32 frame;
    uint32 value;
    uint32 palette_y;
    uint32 palette_x;
    uint32 packet_tag;
    uint32 head_tag;
    uint32 words[4];
    uint32 offset;
    uint32 mode_address;
    sint32 delta;

    FUNCTION_MARKER(0x800C6114, "title");
    for (page = 0; page < 2; ++page)
    {
        emitted = 0;
        record_address = actor_address + record_index * 224u;
        base_address = actor_address + 0x0F6C + record_index * 224u;
        for (attempt = 0; attempt < 12; ++attempt)
        {
            if (r_s16(record_address + 0x1038) != 1)
                continue;
            frame = r_u32(0x800AE0A0);
            sprite_address = base_address + frame * 20u;
            w_u32(sprite_address + 4, 0x00808080);
            value = r_u32(record_address + 0x103C);
            emitted = 1;
            w_u32(sprite_address + 8, value);
            value = r_u32(record_address + 0x1040);
            w_u8(sprite_address + 0x0C, 0);
            w_u32(sprite_address + 0x10, value);
            value = r_u16(record_address + 0x1046);
            w_u8(sprite_address + 0x0D, value);
            palette_y = r_u16(record_address + 0x104A);
            palette_x = r_u16(record_address + 0x1048);
            w_u8(sprite_address + 3, 4);
            packet_tag = r_u32(sprite_address);
            w_u8(sprite_address + 7, 0x64);
            frame = r_u32(0x800AE0A0);
            w_u16(sprite_address + 0x0E, (palette_y << 6) | ((palette_x >> 4) & 0x3F));
            head_tag = r_u32(ordering_address);
            shadow_address = base_address + 40 + frame * 80u;
            w_u32(sprite_address, (packet_tag & 0xFF000000) | (head_tag & 0x00FFFFFF));
            head_tag = r_u32(ordering_address);
            w_u32(ordering_address, (head_tag & 0xFF000000) | (sprite_address & 0x00FFFFFF));
            for (offset = 0; offset < 8; offset += 2)
            {
                words[0] = r_u32(sprite_address);
                words[1] = r_u32(sprite_address + 4);
                words[2] = r_u32(sprite_address + 8);
                words[3] = r_u32(sprite_address + 0x0C);
                w_u32(shadow_address, words[0]);
                w_u32(shadow_address + 4, words[1]);
                w_u32(shadow_address + 8, words[2]);
                w_u32(shadow_address + 0x0C, words[3]);
                value = r_u32(sprite_address + 0x10);
                w_u32(shadow_address + 0x10, value);
                w_u32(shadow_address + 4, 0x64000000);
                delta = r_s8(0x800C5AC8 + offset);
                value = r_u16(shadow_address + 8);
                w_u16(shadow_address + 8, value + (uint32)delta);
                delta = r_s8(0x800C5AC9 + offset);
                value = r_u16(shadow_address + 0x0A);
                w_u16(shadow_address + 0x0A, value + (uint32)delta);
                packet_tag = r_u32(shadow_address);
                head_tag = r_u32(ordering_address);
                w_u32(shadow_address, (packet_tag & 0xFF000000) | (head_tag & 0x00FFFFFF));
                head_tag = r_u32(ordering_address);
                w_u32(ordering_address, (head_tag & 0xFF000000) | (shadow_address & 0x00FFFFFF));
                shadow_address += 20;
            }
            base_address += 224;
            record_address += 224;
            ++record_index;
        }
        if (emitted)
        {
            mode_address = actor_address + 0x0F54 + (page << 3);
            w_u8(mode_address + 3, 1);
            value = (((page << 6) + 0x340) & 0x3FF) >> 6;
            packet_tag = r_u32(mode_address);
            w_u32(mode_address + 4, value | 0xE1000410);
            head_tag = r_u32(ordering_address);
            w_u32(mode_address, (packet_tag & 0xFF000000) | (head_tag & 0x00FFFFFF));
            head_tag = r_u32(ordering_address);
            w_u32(ordering_address, (head_tag & 0xFF000000) | (mode_address & 0x00FFFFFF));
        }
    }
    return 0;
}

uint32 title_update_logo_actor(uint32 actor_address)
{
    uint32 frame;
    uint32 ordering_address;
    uint32 value;
    uint32 completion_address;
    sint32 phase;
    sint32 status;

    FUNCTION_MARKER(0x800D5DA4, "title");
    w_u32(0x8009FBB0, 3);
    frame = r_u32(0x800AE0A0);
    phase = r_s16(actor_address + 0x22);
    ordering_address = r_u32(0x800B4358 + (frame << 2));
    if (phase < 256)
    {
        title_draw_logo(actor_address, ordering_address);
        phase = r_s16(actor_address + 0x22);
        link_fullscreen_shade(actor_address, ordering_address, (uint32)phase);
        value = (r_u16(actor_address + 0x22) + 3u) & 0xFFFF;
        w_u16(actor_address + 0x22, value);
        phase = value <= 0x7FFF ? (sint32)value : (sint32)value - 0x10000;
        if (phase < 256)
        {
            return 1;
        }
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
        title_draw_logo(actor_address, ordering_address);
        if (!r_u32(actor_address + 0x1658))
        {
            value = r_u16(actor_address + 0x24) + 1u;
            w_u16(actor_address + 0x24, value);
        }
        completion_address = r_u32(actor_address + 0x165C);
        if (r_u32(completion_address) == 1)
        {
            w_u16(actor_address + 0x22, 257);
            w_u16(actor_address + 0x24, 32);
            return 32;
        }
        return 257;
    }
    value = (uint32)(phase - 256);
    if (value >= 256)
    {
        value = 255;
    }
    link_fullscreen_shade(actor_address, ordering_address, value);
    title_draw_logo(actor_address, ordering_address);
    value = (r_u16(actor_address + 0x22) + 4u) & 0xFFFF;
    w_u16(actor_address + 0x22, value);
    phase = value <= 0x7FFF ? (sint32)value : (sint32)value - 0x10000;
    if (phase < 543)
    {
        return 542;
    }
    w_u16(actor_address + 0x22, 542);
    status = stream_playback_status();
    if (status == -1)
    {
        return request_actor_destruction(actor_address);
    }
    return (uint32)status;
}

uint32 title_draw_logo(uint32 actor_address, uint32 ordering_address)
{
    uint32 vector_address = actor_address + 0x14A8;
    uint32 previous_address = 0x800C5ADA;
    uint32 current_address = 0x800C5AE0;
    sint32 count;
    uint32 frame;
    uint32 phase;
    uint32 animated;
    uint32 line_address;
    uint32 glow_address;
    uint32 dx;
    uint32 dy;
    uint32 x0;
    uint32 y0;
    uint32 x1;
    uint32 y1;
    uint32 distance;
    uint32 first_color;
    uint32 second_color;
    uint32 value;
    uint32 packet_tag;
    uint32 head_tag;
    uint32 mid_x;
    uint32 mid_y;
    uint32 normal_x;
    uint32 normal_y;
    uint32 shift;
    uint32 corner_x;
    uint32 outer_x;
    uint32 lower_y;
    uint32 upper_y;
    uint32 mode_address;
    uint32 alpha;

    FUNCTION_MARKER(0x800D57B8, "title");
    count = r_s16(0x800C5AD8);
    frame = r_u32(0x800AE0A0);
    phase = (uint32)r_s16(actor_address + 0x20);
    line_address = actor_address + 0x388 + frame * 2160u;
    glow_address = actor_address + 0x28 + frame * 432u;
    if ((sint32)phase > 0)
        w_u16(actor_address + 0x20, (sint32)phase < count + 16 ? phase + 2 : 0);
    animated = phase != 0;
    if (!animated)
        phase = 16;
    while (count > 0)
    {
        dx = 0;
        dy = 0;
        if (animated)
        {
            if ((sint32)phase < 8)
            {
                dx = (uint32)r_s16(vector_address);
                dy = (uint32)r_s16(vector_address + 2);
                dx = (uint32)((sint32)dx >> (phase & 31));
                dy = (uint32)((sint32)dy >> (phase & 31));
                if ((count & 3) == 2)
                {
                    dx = 0u - dx;
                    dy = 0u - dy;
                }
            }
            --phase;
            if ((sint32)phase < 0)
                break;
        }
        x1 = (uint32)r_s16(current_address - 2);
        y1 = (uint32)r_s16(current_address);
        x1 += dx << 1;
        x0 = (uint32)r_s16(previous_address);
        y0 = (uint32)r_s16(current_address - 4);
        w_u16(line_address + 0x10, x1);
        x0 += dx;
        y0 += dy;
        y1 += dy << 1;
        w_u16(line_address + 8, x0);
        w_u16(line_address + 0x0A, y0);
        w_u16(line_address + 0x12, y1);
        distance = x0 - 160;
        if ((sint32)distance < 0)
            distance = 0u - distance;
        first_color = 255u - distance;
        distance = x1 - 160;
        if ((sint32)distance < 0)
            distance = 0u - distance;
        second_color = 255u - distance;
        if ((sint32)first_color >= 256)
            first_color = 255;
        if ((sint32)second_color >= 256)
            second_color = 255;
        value = sub_800D102C(first_color, phase);
        w_u32(line_address + 4, value);
        value = sub_800D102C(second_color, phase);
        w_u32(line_address + 0x0C, value);
        w_u8(line_address + 3, 4);
        w_u8(line_address + 7, 0x50);
        head_tag = r_u32(ordering_address);
        packet_tag = r_u32(line_address);
        w_u32(line_address, (packet_tag & 0xFF000000) | (head_tag & 0x00FFFFFF));
        head_tag = r_u32(ordering_address);
        w_u32(ordering_address, (head_tag & 0xFF000000) | (line_address & 0x00FFFFFF));
        line_address += 20;
        if (phase - 8u < 6)
        {
            mid_x = (uint32)((sint32)(x0 + x1) / 2);
            mid_y = (uint32)((sint32)(y0 + y1) / 2);
            normal_y = (uint32)r_s16(vector_address + 2);
            normal_x = (uint32)r_s16(vector_address);
            w_u16(glow_address + 0x18, mid_x);
            w_u16(glow_address + 0x1A, mid_y);
            w_u32(glow_address + 4, 0);
            w_u32(glow_address + 0x0C, 0);
            w_u32(glow_address + 0x1C, 0);
            w_u32(glow_address + 0x14, 0x00804000);
            w_u8(glow_address + 3, 8);
            shift = (phase - 6) & 31;
            normal_y = 0u - (uint32)((sint32)normal_y >> shift);
            normal_x = (uint32)((sint32)normal_x >> shift);
            w_u8(glow_address + 7, 0x3A);
            corner_x = (x1 - normal_y) & 0xFFFF;
            upper_y = y1 - normal_x;
            lower_y = y0 - normal_x;
            outer_x = x0 + normal_y;
            y0 += normal_x;
            w_u16(glow_address + 0x10, x0 - normal_y);
            w_u16(glow_address + 0x0A, upper_y);
            w_u16(glow_address + 0x12, lower_y);
            w_u16(glow_address + 0x20, outer_x);
            w_u16(glow_address + 0x22, y0);
            w_u16(glow_address + 8, corner_x);
            packet_tag = r_u32(glow_address);
            head_tag = r_u32(ordering_address);
            w_u32(glow_address, (packet_tag & 0xFF000000) | (head_tag & 0x00FFFFFF));
            head_tag = r_u32(ordering_address);
            w_u32(ordering_address, (head_tag & 0xFF000000) | (glow_address & 0x00FFFFFF));
            glow_address += 36;
            w_u16(glow_address + 0x10, x1 + normal_y);
            w_u16(glow_address + 0x0A, upper_y);
            w_u16(glow_address + 0x12, y1 + normal_x);
            w_u16(glow_address + 0x18, mid_x);
            w_u16(glow_address + 8, corner_x);
            w_u16(glow_address + 0x1A, mid_y);
            w_u16(glow_address + 0x20, outer_x);
            w_u16(glow_address + 0x22, y0);
            w_u32(glow_address + 4, 0);
            w_u32(glow_address + 0x0C, 0);
            w_u32(glow_address + 0x1C, 0);
            w_u32(glow_address + 0x14, 0x00804000);
            w_u8(glow_address + 3, 8);
            w_u8(glow_address + 7, 0x3A);
            packet_tag = r_u32(glow_address);
            head_tag = r_u32(ordering_address);
            w_u32(glow_address, (packet_tag & 0xFF000000) | (head_tag & 0x00FFFFFF));
            head_tag = r_u32(ordering_address);
            w_u32(ordering_address, (head_tag & 0xFF000000) | (glow_address & 0x00FFFFFF));
            glow_address += 36;
        }
        current_address += 8;
        vector_address += 4;
        --count;
        previous_address += 8;
    }
    frame = r_u32(0x800AE0A0);
    mode_address = actor_address + 0x1468 + (frame << 3);
    w_u32(mode_address + 4, 0xE1000620);
    w_u8(mode_address + 3, 1);
    packet_tag = r_u32(mode_address);
    head_tag = r_u32(ordering_address);
    w_u32(mode_address, (packet_tag & 0xFF000000) | (head_tag & 0x00FFFFFF));
    head_tag = r_u32(ordering_address);
    w_u32(ordering_address, (head_tag & 0xFF000000) | (mode_address & 0x00FFFFFF));
    phase = (uint32)r_s16(actor_address + 0x20);
    if (phase)
        return phase;
    value = r_u16(actor_address + 0x24);
    alpha = r_u32(actor_address + 0x1658) ? 160u : (uint32)((sint32)(value << 16) >> 14);
    if (r_s16(actor_address + 0x24) == 40)
        w_u32(actor_address + 0x1658, 1);
    value = (alpha << 8) | (alpha << 16);
    frame = r_u32(0x800AE0A0);
    return draw_textured_sprite(actor_address + 0x28 + frame * 432u, 106, 126, 0x3F37, value, ordering_address);
}



uint32 title_initialize_black_texture_quad(uint32 texture_hash, uint32 packet_address, uint32 x0, uint32 y0, uint32 x1, uint32 y1, uint32 semi_transparent)
{
    uint32 texture;
    uint32 u;
    uint32 width;
    uint32 v;
    uint32 height;
    uint32 right;
    uint32 bottom;
    uint32 page;
    uint32 palette;

    FUNCTION_MARKER(0x800D3254, "title");
    texture = find_texture(texture_hash);
    w_u8(packet_address + 3, 9);
    w_u8(packet_address + 7, 0x2C);
    u = r_u8(texture + 8);
    width = r_u8(texture + 0x0A);
    v = r_u8(texture + 9);
    height = r_u8(texture + 0x0B);
    right = u + width + 1;
    w_u8(packet_address + 0x0D, v);
    w_u8(packet_address + 0x15, v);
    bottom = v + height + 1;
    w_u8(packet_address + 0x0C, u);
    w_u8(packet_address + 0x14, right);
    w_u8(packet_address + 0x1C, u);
    w_u8(packet_address + 0x1D, bottom);
    w_u8(packet_address + 0x24, right);
    w_u8(packet_address + 0x25, bottom);
    page = r_u16(texture + 4);
    w_u16(packet_address + 0x16, page);
    palette = r_u16(texture + 6);
    w_u8(packet_address + 4, 0);
    w_u8(packet_address + 5, 0);
    w_u8(packet_address + 6, 0);
    w_u16(packet_address + 8, x0);
    w_u16(packet_address + 0x0A, y0);
    w_u16(packet_address + 0x10, x1);
    w_u16(packet_address + 0x12, y0);
    w_u16(packet_address + 0x18, x0);
    w_u16(packet_address + 0x1A, y1);
    w_u16(packet_address + 0x20, x1);
    w_u16(packet_address + 0x22, y1);
    w_u16(packet_address + 0x0E, palette);
    SetSemiTrans(psx_addr(packet_address, 8), semi_transparent);
    return semi_transparent ? 0x2E : 0x2C;
}

uint32 title_initialize_black_gouraud_texture_quad(uint32 texture_hash, uint32 packet_address, uint32 x0, uint32 y0, uint32 x1, uint32 y1, uint32 semi_transparent)
{
    uint32 texture;
    uint32 u;
    uint32 width;
    uint32 v;
    uint32 height;
    uint32 right;
    uint32 bottom;
    uint32 page;
    uint32 palette;
    uint32 vertex;
    uint32 color_address;

    FUNCTION_MARKER(0x800D3354, "title");
    texture = find_texture(texture_hash);
    w_u8(packet_address + 3, 12);
    w_u8(packet_address + 7, 0x3C);
    u = r_u8(texture + 8);
    width = r_u8(texture + 0x0A);
    v = r_u8(texture + 9);
    height = r_u8(texture + 0x0B);
    right = u + width + 1;
    w_u8(packet_address + 0x0D, v);
    w_u8(packet_address + 0x19, v);
    bottom = v + height + 1;
    w_u8(packet_address + 0x0C, u);
    w_u8(packet_address + 0x18, right);
    w_u8(packet_address + 0x24, u);
    w_u8(packet_address + 0x25, bottom);
    w_u8(packet_address + 0x30, right);
    w_u8(packet_address + 0x31, bottom);
    page = r_u16(texture + 4);
    w_u16(packet_address + 0x1A, page);
    palette = r_u16(texture + 6);
    color_address = packet_address + 4;
    for (vertex = 0; vertex < 4; ++vertex)
    {
        w_u8(color_address, 0);
        w_u8(color_address + 1, 0);
        w_u8(color_address + 2, 0);
        color_address += 12;
    }
    w_u16(packet_address + 8, x0);
    w_u16(packet_address + 0x0A, y0);
    w_u16(packet_address + 0x14, x1);
    w_u16(packet_address + 0x0E, palette);
    w_u16(packet_address + 0x16, y0);
    w_u16(packet_address + 0x20, x0);
    w_u16(packet_address + 0x22, y1);
    w_u16(packet_address + 0x2C, x1);
    w_u16(packet_address + 0x2E, y1);
    SetSemiTrans(psx_addr(packet_address, 8), semi_transparent);
    return semi_transparent ? 0x3E : 0x3C;
}

uint32 title_update_selection_palettes(uint32 actor_address)
{
    uint32 index;
    uint32 value;
    uint32 selection;

    FUNCTION_MARKER(0x800D13DC, "title");
    for (index = 0; index < 24; ++index)
        title_set_font_palette(actor_address, index, 0);
    value = r_u32(actor_address + 0x2490);
    if (value)
    {
        r_u32(actor_address + 0x2488);
        return value;
    }
    value = r_u32(actor_address + 0x24C0);
    if (!value)
        return 0;
    selection = r_u32(actor_address + 0x2480);
    if (selection >= 11)
        return selection << 2;
    if (selection <= 2)
        return title_set_font_palette(actor_address, 0, 0x6739);
    if (selection <= 4)
    {
        title_set_font_palette(actor_address, 1, 0x6739);
        return title_set_font_palette(actor_address, 2, 0x6739);
    }
    if (selection <= 8)
        return title_set_font_palette(actor_address, 3, 0x6739);
    if (selection == 10)
        return title_set_font_palette(actor_address, 5, 0x6739);
    return 0x800D14B0;
}

uint32 title_destroy_menu_resources(uint32 actor_address)
{
    static const uint32 primitive_offsets[4] = {0x20, 0x28, 0x2C, 0x24};
    uint32 index;
    uint32 primitive_address;
    uint32 record_address;
    uint32 buffer_address;
    uint32 rectangle_reference;

    FUNCTION_MARKER(0x800D2F7C, "title");
    for (index = 0; index < 4; ++index)
    {
        primitive_address = r_u32(actor_address + primitive_offsets[index]);
        if (primitive_address)
        {
            graphics_dequeue_primitive(primitive_address);
            graphics_free_primitive(primitive_address);
        }
    }
    record_address = actor_address + 0x0B20;
    for (index = 0; index < 24; ++index)
    {
        buffer_address = read_record_word_28(record_address);
        rectangle_reference = r_u32(record_address + 8);
        free_heap_block(2, buffer_address);
        release_font_rectangle(rectangle_reference);
        record_address += 44;
    }
    return 0;
}

uint32 title_initialize_textured_quad(uint32 unused_actor, uint32 texture_hash, uint32 packet_address, uint32 x0, uint32 y0, uint32 x1, uint32 y1, uint32 semi_transparent, uint32 edge_mode)
{
    uint32 texture;
    uint32 u;
    uint32 width;
    uint32 v;
    uint32 height;
    uint32 right;
    uint32 bottom;
    uint32 value;

    FUNCTION_MARKER(0x800D30CC, "title");
    initialize_quad(unused_actor, packet_address, x0, y0, x1, y1, semi_transparent);
    texture = find_texture(texture_hash);
    if (edge_mode > 3)
        return 3;
    u = r_u8(texture + 8);
    width = r_u8(texture + 0x0A);
    v = r_u8(texture + 9);
    height = r_u8(texture + 0x0B);
    right = u + width + (edge_mode < 2 ? 1u : 0u);
    w_u8(packet_address + 0x0D, v);
    w_u8(packet_address + 0x15, v);
    bottom = v + height + (edge_mode == 0 || edge_mode == 2 ? 1u : 0u);
    w_u8(packet_address + 0x0C, u);
    w_u8(packet_address + 0x14, right);
    w_u8(packet_address + 0x1C, u);
    w_u8(packet_address + 0x1D, bottom);
    w_u8(packet_address + 0x24, right);
    w_u8(packet_address + 0x25, bottom);
    value = r_u16(texture + 4);
    w_u16(packet_address + 0x16, value);
    value = r_u16(texture + 6);
    w_u16(packet_address + 0x0E, value);
    return value;
}

uint32 title_pulse_red_packet(uint32 actor_address, uint32 packet_index)
{
    uint32 packet_address;
    uint32 state;
    uint32 phase;
    uint32 red;
    uint32 color;
    uint32 next_state;

    FUNCTION_MARKER(0x800CE6C8, "title");
    packet_address = actor_address + 0x188 + packet_index * 40u;
    state = r_u32(actor_address + 0x0A6C);
    if (state == 2)
    {
        w_u8(packet_address + 4, 255);
        w_u8(packet_address + 5, 64);
        w_u8(packet_address + 6, 64);
        phase = r_u32(actor_address + 0x180);
        if ((sint32)phase < 32)
            return 1;
        w_u32(actor_address + 0x0A6C, 3);
        w_u32(actor_address + 0x180, 0);
        return 0;
    }
    if (state != 3 && state != 4)
        return (sint32)state < 4 ? 255 : 4;
    phase = r_u32(actor_address + 0x180);
    if (state == 3)
    {
        red = ~(phase << 3);
        color = 64u - (phase << 1);
        next_state = 4;
    }
    else
    {
        red = (phase << 3) + 63;
        color = (phase << 1) + 16;
        next_state = 2;
    }
    w_u8(packet_address + 4, red);
    w_u8(packet_address + 5, color);
    w_u8(packet_address + 6, color);
    phase = r_u32(actor_address + 0x180);
    if ((sint32)phase >= 24)
    {
        w_u32(actor_address + 0x0A6C, next_state);
        w_u32(actor_address + 0x180, 0);
    }
    return next_state;
}

uint32 title_pulse_red_gouraud_quad(uint32 actor_address, uint32 packet_index)
{
    uint32 packet_address;
    uint32 state;
    uint32 phase;
    uint32 red;
    uint32 color;
    uint32 next_state;
    uint32 vertex;

    FUNCTION_MARKER(0x800CE7D0, "title");
    packet_address = actor_address + 0x908 + packet_index * 52u;
    state = r_u32(actor_address + 0x0A6C);
    if (state != 2 && state != 3 && state != 4)
        return (sint32)state < 4 ? 2 : 4;
    if (state == 2)
    {
        red = 255;
        color = 64;
        next_state = 3;
    }
    else
    {
        phase = r_u32(actor_address + 0x180);
        if (state == 3)
        {
            red = 255u - (phase << 3);
            color = 64u - (phase << 1);
            next_state = 4;
        }
        else
        {
            red = (phase << 3) + 63;
            color = (phase << 1) + 16;
            next_state = 2;
        }
    }
    for (vertex = 0; vertex < 4; ++vertex)
    {
        w_u8(packet_address + 4, red);
        w_u8(packet_address + 5, color);
        w_u8(packet_address + 6, color);
        packet_address += 12;
    }
    phase = r_u32(actor_address + 0x180);
    if ((sint32)phase >= (state == 2 ? 32 : 24))
    {
        w_u32(actor_address + 0x0A6C, next_state);
        w_u32(actor_address + 0x180, 0);
    }
    if (state == 2)
        return (sint32)phase < 32;
    return next_state;
}

uint32 title_animate_colored_background(uint32 actor_address, uint32 packet_index)
{
    uint32 state;
    uint32 phase;
    uint32 packet_address;
    uint32 red;
    uint32 green;
    uint32 blue;
    uint32 factor;
    uint32 scale;
    uint32 horizontal;
    uint32 vertical;
    uint32 left_product;
    uint32 right_product;
    uint32 left_edge;
    uint32 right_edge;
    uint32 top;
    uint32 bottom;
    uint32 inner_left;
    uint32 inner_right;
    uint32 width;

    FUNCTION_MARKER(0x800CE114, "title");
    packet_address = actor_address + 0x188 + packet_index * 40u;
    red = r_u8(actor_address + 0x0A80);
    green = r_u8(actor_address + 0x0A81);
    state = r_u32(actor_address + 0x0A58);
    blue = r_u8(actor_address + 0x0A82);
    if (state != 1 && state != 2 && state != 3)
        return (sint32)state < 3 ? 1 : 128;
    if (state == 1)
    {
        phase = r_u32(actor_address + 0x16C);
        red = (uint32)((sint32)(red * phase) / 64);
        green = (uint32)((sint32)(green * phase) / 64);
        blue = (uint32)((sint32)(blue * phase) / 64);
    }
    else if (state == 3)
    {
        phase = r_u32(actor_address + 0x16C);
        factor = 128u - phase;
        red = (uint32)((sint32)(red * factor) / 128);
        green = (uint32)((sint32)(green * factor) / 128);
        blue = (uint32)((sint32)(blue * factor) / 128);
    }
    w_u8(packet_address + 4, red);
    w_u8(packet_address + 5, green);
    w_u8(packet_address + 6, blue);
    w_u8(packet_address + 0x2C, red);
    w_u8(packet_address + 0x2D, green);
    w_u8(packet_address + 0x2E, blue);
    w_u8(packet_address + 0x54, red);
    w_u8(packet_address + 0x55, green);
    w_u8(packet_address + 0x56, blue);
    phase = r_u32(actor_address + 0x16C);
    scale = phase + (state == 1 ? 200u : state == 2 ? 264u : 328u);
    horizontal = scale * 160u;
    vertical = scale * 112u;
    left_product = r_u32(actor_address + 0x0A74) * scale;
    right_product = r_u32(actor_address + 0x0A78) * scale;
    left_edge = (uint32)((sint32)(0u - horizontal) / 200);
    top = (uint32)((sint32)(0u - vertical) / 200);
    right_edge = (uint32)((sint32)horizontal / 200);
    bottom = (uint32)((sint32)vertical / 200);
    inner_left = (uint32)((sint32)left_product / 200);
    inner_right = (uint32)((sint32)right_product / 200);
    w_u16(packet_address + 8, left_edge);
    w_u16(packet_address + 0x18, left_edge);
    w_u16(packet_address + 0x0A, top);
    w_u16(packet_address + 0x12, top);
    w_u16(packet_address + 0x32, top);
    w_u16(packet_address + 0x3A, top);
    w_u16(packet_address + 0x5A, top);
    w_u16(packet_address + 0x62, top);
    w_u16(packet_address + 0x60, right_edge);
    w_u16(packet_address + 0x1A, bottom);
    w_u16(packet_address + 0x22, bottom);
    w_u16(packet_address + 0x42, bottom);
    w_u16(packet_address + 0x4A, bottom);
    w_u16(packet_address + 0x10, inner_left);
    w_u16(packet_address + 0x20, inner_left);
    w_u16(packet_address + 0x30, inner_left);
    w_u16(packet_address + 0x40, inner_left);
    w_u16(packet_address + 0x38, inner_right);
    w_u16(packet_address + 0x48, inner_right);
    w_u16(packet_address + 0x58, inner_right);
    w_u16(packet_address + 0x68, inner_right);
    w_u16(packet_address + 0x6A, bottom);
    w_u16(packet_address + 0x70, right_edge);
    w_u16(packet_address + 0x72, bottom);
    phase = r_u32(actor_address + 0x16C);
    if (state == 1)
    {
        if ((sint32)phase < 64)
            return 1;
        w_u32(actor_address + 0x0A58, 2);
        w_u32(actor_address + 0x16C, 0);
        return 0;
    }
    if (state == 2)
    {
        if ((sint32)phase >= 64)
        {
            w_u32(actor_address + 0x0A58, 3);
            w_u32(actor_address + 0x16C, 0);
        }
        return 3;
    }
    if ((sint32)phase < 128)
        return 1;
    width = r_u32(actor_address + 0x164);
    w_u32(actor_address + 0x0A58, 1);
    w_u32(actor_address + 0x16C, 0);
    left_edge = 0u - width;
    w_u32(actor_address + 0x0A74, left_edge);
    w_u32(actor_address + 0x0A78, left_edge + 160);
    return title_prepare_background_segments(actor_address, packet_index);
}

uint32 title_animate_vertical_texture(uint32 actor_address, uint32 packet_index)
{
    uint32 packet_address;
    uint32 state;
    uint32 red;
    uint32 green;
    uint32 blue;
    uint32 phase;
    uint32 factor;
    uint32 red_value;
    uint32 green_value;
    uint32 blue_value;
    uint32 y0;
    uint32 y1;
    uint32 y2;
    uint32 y3;
    uint32 next_state;
    uint32 texture_name;
    uint32 texture;

    FUNCTION_MARKER(0x800CDCD0, "title");
    packet_address = actor_address + 0x188 + packet_index * 40u;
    state = r_u32(actor_address + 0x0A54);
    red = r_u8(actor_address + 0x0A80);
    green = r_u8(actor_address + 0x0A81);
    blue = r_u8(actor_address + 0x0A82);
    if (state - 1u >= 6)
        return (state - 1u) << 2;
    next_state = state == 6 ? 1 : state + 1;
    if (state == 2 || state == 5)
    {
        y0 = r_u16(packet_address + 0x0A);
        y1 = r_u16(packet_address + 0x12);
        y2 = r_u16(packet_address + 0x1A);
        y3 = r_u16(packet_address + 0x22);
        w_u8(packet_address + 4, red);
        w_u8(packet_address + 5, green);
        w_u8(packet_address + 6, blue);
    }
    else
    {
        phase = r_u32(actor_address + 0x168);
        factor = phase << 1;
        red_value = (uint32)((sint32)(factor * red) / 128);
        green_value = (uint32)((sint32)(factor * green) / 128);
        blue_value = (uint32)((sint32)(factor * blue) / 128);
        if (state == 3 || state == 6)
        {
            red_value = red - red_value;
            green_value = green - green_value;
            blue_value = blue - blue_value;
        }
        w_u8(packet_address + 5, green_value);
        y0 = r_u16(packet_address + 0x0A);
        y1 = r_u16(packet_address + 0x12);
        w_u8(packet_address + 6, blue_value);
        y2 = r_u16(packet_address + 0x1A);
        w_u8(packet_address + 4, red_value);
        y3 = r_u16(packet_address + 0x22);
    }
    w_u16(packet_address + 0x0A, y0 - 1);
    w_u16(packet_address + 0x12, y1 - 1);
    w_u16(packet_address + 0x1A, y2 - 1);
    w_u16(packet_address + 0x22, y3 - 1);
    phase = r_u32(actor_address + 0x168);
    if (phase != (state == 2 || state == 5 ? 148u : 64u))
        return next_state;
    w_u32(actor_address + 0x0A54, next_state);
    w_u32(actor_address + 0x168, 0);
    if (state == 1 || state == 4)
    {
        w_u8(packet_address + 4, red);
        w_u8(packet_address + 5, green);
        w_u8(packet_address + 6, blue);
        return next_state;
    }
    if (state == 2 || state == 5)
        return next_state;
    texture_name = state == 3 ? 0x800D6390 : 0x800D6384;
    texture = find_texture(string_code(texture_name));
    title_randomize_quad_texture_region(packet_address, texture, 6, 320, 500);
    w_u16(packet_address + 0x0A, 0xFF90);
    w_u16(packet_address + 0x12, 0xFF90);
    w_u16(packet_address + 8, 0xFF60);
    w_u16(packet_address + 0x10, 0xA0);
    w_u16(packet_address + 0x18, 0xFF60);
    w_u16(packet_address + 0x1A, 0x184);
    w_u16(packet_address + 0x20, 0xA0);
    w_u16(packet_address + 0x22, 0x184);
    w_u8(packet_address + 4, 0);
    w_u8(packet_address + 5, 0);
    w_u8(packet_address + 6, 0);
    return title_set_texture_blend_mode(packet_address, 2);
}

uint32 title_scroll_grayscale_background(uint32 actor_address, uint32 packet_index)
{
    uint32 packet_address;
    uint32 state;
    uint32 next_state;
    uint32 index;
    uint32 x0;
    uint32 x1;
    uint32 x2;
    uint32 x3;
    uint32 outer_name;
    uint32 center_name;
    uint32 texture;
    uint32 u;
    uint32 width;
    uint32 v;
    uint32 height;
    uint32 right;
    uint32 bottom;
    uint32 page;
    uint32 palette;
    uint32 color;

    FUNCTION_MARKER(0x800CC574, "title");
    packet_address = actor_address + 0x188 + packet_index * 40u;
    state = r_u32(actor_address + 0x0A50);
    if ((sint32)state < 0)
        return 1;
    if (state > 2)
        return 2;
    if (state == 0)
    {
        color = r_u32(actor_address + 0x164) << 1;
        w_u8(packet_address + 4, color);
        w_u8(packet_address + 5, color);
        w_u8(packet_address + 6, color);
        w_u8(packet_address + 0x2C, color);
        w_u8(packet_address + 0x2D, color);
        w_u8(packet_address + 0x2E, color);
        w_u8(packet_address + 0x54, color);
        w_u8(packet_address + 0x55, color);
        w_u8(packet_address + 0x56, color);
    }
    for (index = 0; index < 3; ++index)
    {
        x0 = r_u16(packet_address + 8);
        x1 = r_u16(packet_address + 0x10);
        x2 = r_u16(packet_address + 0x18);
        x3 = r_u16(packet_address + 0x20);
        w_u16(packet_address + 8, x0 - 1);
        w_u16(packet_address + 0x10, x1 - 1);
        w_u16(packet_address + 0x18, x2 - 1);
        w_u16(packet_address + 0x20, x3 - 1);
        packet_address += 40;
    }
    if (state == 0)
    {
        if (r_s32(actor_address + 0x164) >= 64)
            w_u32(actor_address + 0x0A50, 1);
        return 1;
    }
    next_state = state == 1 ? 2 : 1;
    if (r_s32(actor_address + 0x164) < 160)
        return next_state;
    outer_name = state == 1 ? 0x800D6384 : 0x800D6390;
    center_name = state == 1 ? 0x800D6390 : 0x800D6384;
    w_u32(actor_address + 0x0A50, next_state);
    w_u32(actor_address + 0x164, 0);
    packet_address = actor_address + 0x188;
    for (index = 0; index < 3; ++index)
    {
        texture = find_texture(string_code(index == 1 ? center_name : outer_name));
        u = r_u8(texture + 8);
        width = r_u8(texture + 0x0A);
        v = r_u8(texture + 9);
        height = r_u8(texture + 0x0B);
        right = u + width + 1;
        w_u8(packet_address + 0x0D, v);
        w_u8(packet_address + 0x15, v);
        bottom = v + height + 1;
        w_u8(packet_address + 0x0C, u);
        w_u8(packet_address + 0x14, right);
        w_u8(packet_address + 0x1C, u);
        w_u8(packet_address + 0x1D, bottom);
        w_u8(packet_address + 0x24, right);
        w_u8(packet_address + 0x25, bottom);
        page = r_u16(texture + 4);
        w_u16(packet_address + 0x16, page);
        palette = r_u16(texture + 6);
        x0 = index * 160u - 160u;
        x1 = index * 160u;
        w_u16(packet_address + 8, x0);
        w_u16(packet_address + 0x0A, 0xFF90);
        w_u16(packet_address + 0x10, x1);
        w_u16(packet_address + 0x12, 0xFF90);
        w_u16(packet_address + 0x18, x0);
        w_u16(packet_address + 0x1A, 0x70);
        w_u16(packet_address + 0x20, x1);
        w_u16(packet_address + 0x22, 0x70);
        w_u8(packet_address + 4, 128);
        w_u8(packet_address + 5, 128);
        w_u8(packet_address + 6, 128);
        w_u16(packet_address + 0x0E, palette);
        packet_address += 40;
    }
    return 320;
}

uint32 title_scroll_background_segments(uint32 actor_address, uint32 packet_index)
{
    uint32 packet_address;
    uint32 red;
    uint32 green;
    uint32 blue;
    uint32 state;
    uint32 next_state;
    uint32 index;
    uint32 x0;
    uint32 x1;
    uint32 x2;
    uint32 x3;
    uint32 outer_name;
    uint32 center_name;
    uint32 texture;
    uint32 u;
    uint32 width;
    uint32 v;
    uint32 height;
    uint32 right;
    uint32 bottom;
    uint32 page;
    uint32 palette;

    FUNCTION_MARKER(0x800CD920, "title");
    packet_address = actor_address + 0x188 + packet_index * 40u;
    red = r_u8(actor_address + 0x0A7C);
    green = r_u8(actor_address + 0x0A7D);
    state = r_u32(actor_address + 0x0A50);
    blue = r_u8(actor_address + 0x0A7E);
    if (state != 1 && state != 2)
        return 2;
    for (index = 0; index < 3; ++index)
    {
        x0 = r_u16(packet_address + 8);
        x1 = r_u16(packet_address + 0x10);
        x2 = r_u16(packet_address + 0x18);
        x3 = r_u16(packet_address + 0x20);
        w_u8(packet_address + 4, red);
        w_u8(packet_address + 5, green);
        w_u8(packet_address + 6, blue);
        w_u16(packet_address + 8, x0 - 1);
        w_u16(packet_address + 0x10, x1 - 1);
        w_u16(packet_address + 0x18, x2 - 1);
        w_u16(packet_address + 0x20, x3 - 1);
        packet_address += 40;
    }
    next_state = state == 1 ? 2 : 1;
    if (r_u32(actor_address + 0x164) != 160)
        return next_state;
    outer_name = state == 1 ? 0x800D6384 : 0x800D6390;
    center_name = state == 1 ? 0x800D6390 : 0x800D6384;
    w_u32(actor_address + 0x0A50, next_state);
    w_u32(actor_address + 0x164, 0);
    packet_address = actor_address + 0x188;
    for (index = 0; index < 3; ++index)
    {
        texture = find_texture(string_code(index == 1 ? center_name : outer_name));
        u = r_u8(texture + 8);
        width = r_u8(texture + 0x0A);
        v = r_u8(texture + 9);
        height = r_u8(texture + 0x0B);
        right = u + width + 1;
        w_u8(packet_address + 0x0D, v);
        w_u8(packet_address + 0x15, v);
        bottom = v + height + 1;
        w_u8(packet_address + 0x0C, u);
        w_u8(packet_address + 0x14, right);
        w_u8(packet_address + 0x1C, u);
        w_u8(packet_address + 0x1D, bottom);
        w_u8(packet_address + 0x24, right);
        w_u8(packet_address + 0x25, bottom);
        page = r_u16(texture + 4);
        w_u16(packet_address + 0x16, page);
        palette = r_u16(texture + 6);
        x0 = index * 160u - 160u;
        x1 = index * 160u;
        w_u16(packet_address + 8, x0);
        w_u16(packet_address + 0x0A, 0xFF90);
        w_u16(packet_address + 0x10, x1);
        w_u16(packet_address + 0x12, 0xFF90);
        w_u16(packet_address + 0x18, x0);
        w_u16(packet_address + 0x1A, 0x70);
        w_u16(packet_address + 0x20, x1);
        w_u16(packet_address + 0x22, 0x70);
        w_u8(packet_address + 4, red);
        w_u8(packet_address + 5, green);
        w_u8(packet_address + 6, blue);
        w_u16(packet_address + 0x0E, palette);
        packet_address += 40;
    }
    return 320;
}

uint32 title_fade_red_packet(uint32 actor_address, uint32 packet_index)
{
    uint32 packet_address;
    uint32 state;
    uint32 phase;
    uint32 red;
    uint32 color;

    FUNCTION_MARKER(0x800CD7D0, "title");
    packet_address = actor_address + 0x188 + packet_index * 40u;
    state = r_u32(actor_address + 0x0A6C);
    if (state == 1)
    {
        phase = r_u32(actor_address + 0x180);
        red = phase << 3;
        if ((sint32)red >= 256)
            red = 255;
        color = phase << 1;
        w_u8(packet_address + 4, red);
        w_u8(packet_address + 5, color);
        w_u8(packet_address + 6, color);
        phase = r_u32(actor_address + 0x180);
        if ((sint32)phase < 31)
            return 2;
        w_u32(actor_address + 0x0A6C, 2);
        w_u32(actor_address + 0x180, 0);
        w_u8(packet_address + 4, 255);
        w_u8(packet_address + 5, 64);
        w_u8(packet_address + 6, 64);
        return 64;
    }
    if (state == 0)
    {
        phase = r_u32(actor_address + 0x180);
        if ((sint32)phase < 376)
            return 1;
        w_u32(actor_address + 0x0A6C, 1);
        w_u32(actor_address + 0x180, 0);
        return 0;
    }
    return (sint32)state < 2;
}

uint32 title_fade_delayed_packet(uint32 actor_address, uint32 packet_index)
{
    uint32 packet_address;
    uint32 state;
    uint32 phase;

    FUNCTION_MARKER(0x800CD884, "title");
    packet_address = actor_address + 0x188 + packet_index * 40u;
    state = r_u32(actor_address + 0x0A70);
    if (state == 1)
    {
        phase = r_u32(actor_address + 0x184);
        w_u8(packet_address + 4, phase);
        w_u8(packet_address + 5, phase);
        w_u8(packet_address + 6, phase);
        phase = r_u32(actor_address + 0x184);
        if ((sint32)phase < 128)
            return 2;
        w_u32(actor_address + 0x0A70, 2);
        w_u32(actor_address + 0x184, 0);
        w_u8(packet_address + 4, 128);
        w_u8(packet_address + 5, 128);
        w_u8(packet_address + 6, 128);
        return 128;
    }
    if (state == 0)
    {
        phase = r_u32(actor_address + 0x184);
        if ((sint32)phase < 160)
            return 1;
        w_u32(actor_address + 0x0A70, 1);
        w_u32(actor_address + 0x184, 0);
        return 0;
    }
    return (sint32)state < 2;
}

uint32 title_fade_secondary_packet_pair(uint32 actor_address, uint32 packet_index)
{
    uint32 packet_address;
    uint32 state;
    uint32 phase;

    FUNCTION_MARKER(0x800CD71C, "title");
    packet_address = actor_address + 0x188 + packet_index * 40u;
    state = r_u32(actor_address + 0x0A68);
    if (state == 1)
    {
        phase = r_u32(actor_address + 0x17C);
        w_u8(packet_address + 4, phase);
        w_u8(packet_address + 5, phase);
        w_u8(packet_address + 6, phase);
        w_u8(packet_address + 0x2C, phase);
        w_u8(packet_address + 0x2D, phase);
        w_u8(packet_address + 0x2E, phase);
        phase = r_u32(actor_address + 0x17C);
        if ((sint32)phase < 128)
            return 2;
        w_u32(actor_address + 0x0A68, 2);
        w_u32(actor_address + 0x17C, 0);
        w_u8(packet_address + 4, 128);
        w_u8(packet_address + 5, 128);
        w_u8(packet_address + 6, 128);
        w_u8(packet_address + 0x2C, 128);
        w_u8(packet_address + 0x2D, 128);
        w_u8(packet_address + 0x2E, 128);
        return 128;
    }
    if (state == 0)
    {
        phase = r_u32(actor_address + 0x17C);
        if ((sint32)phase < 256)
            return 1;
        w_u32(actor_address + 0x0A68, 1);
        w_u32(actor_address + 0x17C, 0);
        return 0;
    }
    return (sint32)state < 2;
}

uint32 title_fade_secondary_packet(uint32 actor_address, uint32 packet_index)
{
    uint32 packet_address;
    uint32 state;
    uint32 phase;

    FUNCTION_MARKER(0x800CD680, "title");
    packet_address = actor_address + 0x188 + packet_index * 40u;
    state = r_u32(actor_address + 0x0A64);
    if (state == 1)
    {
        phase = r_u32(actor_address + 0x178);
        w_u8(packet_address + 4, phase);
        w_u8(packet_address + 5, phase);
        w_u8(packet_address + 6, phase);
        phase = r_u32(actor_address + 0x178);
        if ((sint32)phase < 128)
            return 2;
        w_u32(actor_address + 0x0A64, 2);
        w_u32(actor_address + 0x178, 0);
        w_u8(packet_address + 4, 128);
        w_u8(packet_address + 5, 128);
        w_u8(packet_address + 6, 128);
        return 128;
    }
    if (state == 0)
    {
        phase = r_u32(actor_address + 0x178);
        if ((sint32)phase < 256)
            return 1;
        w_u32(actor_address + 0x0A64, 1);
        w_u32(actor_address + 0x178, 0);
        return 0;
    }
    return (sint32)state < 2;
}

uint32 title_flash_primary_packet(uint32 actor_address, uint32 packet_index)
{
    uint32 packet_address;
    uint32 state;
    uint32 phase;
    uint32 color;
    uint32 threshold;

    FUNCTION_MARKER(0x800CD554, "title");
    packet_address = actor_address + 0x188 + packet_index * 40u;
    state = r_u32(actor_address + 0x0A60);
    if (state >= 5)
        return state << 2;
    if (state == 4)
        return 0x800CD678;
    if (state == 0)
    {
        phase = r_u32(actor_address + 0x174);
        if ((sint32)phase >= 128)
        {
            w_u32(actor_address + 0x0A60, 1);
            w_u32(actor_address + 0x174, 0);
        }
        return 1;
    }
    phase = r_u32(actor_address + 0x174);
    if (state == 1)
    {
        color = phase;
        threshold = 128;
    }
    else if (state == 2)
    {
        color = (phase << 2) + 128;
        threshold = 31;
    }
    else
    {
        color = 255u - (uint32)((sint32)(phase << 2) / 3);
        threshold = 96;
    }
    w_u8(packet_address + 4, color);
    w_u8(packet_address + 5, color);
    w_u8(packet_address + 6, color);
    phase = r_u32(actor_address + 0x174);
    if ((sint32)phase < (sint32)threshold)
        return state + 1;
    w_u32(actor_address + 0x0A60, state + 1);
    w_u32(actor_address + 0x174, 0);
    if (state != 3)
        return state + 1;
    w_u8(packet_address + 4, 128);
    w_u8(packet_address + 5, 128);
    w_u8(packet_address + 6, 128);
    return 128;
}

uint32 title_animate_background_segments(uint32 actor_address, uint32 packet_index)
{
    uint32 state;
    uint32 phase;
    uint32 packet_address;
    uint32 color;
    uint32 scale;
    uint32 horizontal;
    uint32 vertical;
    uint32 left_product;
    uint32 right_product;
    uint32 left_edge;
    uint32 right_edge;
    uint32 top;
    uint32 bottom;
    uint32 inner_left;
    uint32 inner_right;
    uint32 width;

    FUNCTION_MARKER(0x800CCFFC, "title");
    packet_address = actor_address + 0x188 + packet_index * 40u;
    state = r_u32(actor_address + 0x0A58);
    if (state == 0)
    {
        phase = r_u32(actor_address + 0x16C);
        if ((sint32)phase < 128)
            return 1;
        width = r_u32(actor_address + 0x164);
        w_u32(actor_address + 0x16C, 0);
        w_u32(actor_address + 0x0A58, 1);
        left_edge = 0u - width;
        w_u32(actor_address + 0x0A74, left_edge);
        w_u32(actor_address + 0x0A78, left_edge + 160);
        return title_prepare_background_segments(actor_address, packet_index);
    }
    if ((sint32)state < 0)
        return 1;
    if (state > 3)
        return 3;
    if (state == 1)
    {
        phase = r_u32(actor_address + 0x16C);
        color = phase << 1;
    }
    else if (state == 2)
        color = 128;
    else
    {
        phase = r_u32(actor_address + 0x16C);
        color = 128u - phase;
    }
    w_u8(packet_address + 4, color);
    w_u8(packet_address + 5, color);
    w_u8(packet_address + 6, color);
    w_u8(packet_address + 0x2C, color);
    w_u8(packet_address + 0x2D, color);
    w_u8(packet_address + 0x2E, color);
    w_u8(packet_address + 0x54, color);
    w_u8(packet_address + 0x55, color);
    w_u8(packet_address + 0x56, color);
    phase = r_u32(actor_address + 0x16C);
    scale = phase + (state == 1 ? 200u : state == 2 ? 264u : 328u);
    horizontal = scale * 160u;
    vertical = scale * 112u;
    left_product = r_u32(actor_address + 0x0A74) * scale;
    right_product = r_u32(actor_address + 0x0A78) * scale;
    left_edge = (uint32)((sint32)(0u - horizontal) / 200);
    top = (uint32)((sint32)(0u - vertical) / 200);
    right_edge = (uint32)((sint32)horizontal / 200);
    bottom = (uint32)((sint32)vertical / 200);
    inner_left = (uint32)((sint32)left_product / 200);
    inner_right = (uint32)((sint32)right_product / 200);
    w_u16(packet_address + 8, left_edge);
    w_u16(packet_address + 0x18, left_edge);
    w_u16(packet_address + 0x0A, top);
    w_u16(packet_address + 0x12, top);
    w_u16(packet_address + 0x32, top);
    w_u16(packet_address + 0x3A, top);
    w_u16(packet_address + 0x5A, top);
    w_u16(packet_address + 0x62, top);
    w_u16(packet_address + 0x60, right_edge);
    w_u16(packet_address + 0x1A, bottom);
    w_u16(packet_address + 0x22, bottom);
    w_u16(packet_address + 0x42, bottom);
    w_u16(packet_address + 0x4A, bottom);
    w_u16(packet_address + 0x10, inner_left);
    w_u16(packet_address + 0x20, inner_left);
    w_u16(packet_address + 0x30, inner_left);
    w_u16(packet_address + 0x40, inner_left);
    w_u16(packet_address + 0x38, inner_right);
    w_u16(packet_address + 0x48, inner_right);
    w_u16(packet_address + 0x58, inner_right);
    w_u16(packet_address + 0x68, inner_right);
    w_u16(packet_address + 0x6A, bottom);
    w_u16(packet_address + 0x70, right_edge);
    w_u16(packet_address + 0x72, bottom);
    phase = r_u32(actor_address + 0x16C);
    if (state != 3)
    {
        if ((sint32)phase >= 64)
        {
            w_u32(actor_address + 0x0A58, state + 1);
            w_u32(actor_address + 0x16C, 0);
        }
        return state + 1;
    }
    if ((sint32)phase < 128)
        return 1;
    width = r_u32(actor_address + 0x164);
    w_u32(actor_address + 0x0A58, 1);
    w_u32(actor_address + 0x16C, 0);
    left_edge = 0u - width;
    w_u32(actor_address + 0x0A74, left_edge);
    w_u32(actor_address + 0x0A78, left_edge + 160);
    return title_prepare_background_segments(actor_address, packet_index);
}

uint32 title_prepare_background_segments(uint32 actor_address, uint32 packet_index)
{
    uint32 packet_address;
    uint32 packet_offset;
    uint32 state;
    uint32 outer_name;
    uint32 center_name;
    uint32 texture;
    uint32 value;
    uint32 u;
    uint32 width;
    uint32 v;
    uint32 height;
    uint32 right;
    uint32 bottom;

    FUNCTION_MARKER(0x800CCDA4, "title");
    packet_offset = packet_index * 40u;
    packet_address = actor_address + 0x188 + packet_offset;
    state = r_u32(actor_address + 0x0A50);
    if ((sint32)state < 0)
        return packet_offset;
    if (state < 2)
    {
        outer_name = 0x800D6390;
        center_name = 0x800D6384;
    }
    else if (state == 2)
    {
        outer_name = 0x800D6384;
        center_name = 0x800D6390;
    }
    else
        return 2;
    texture = find_texture(string_code(outer_name));
    value = r_u32(actor_address + 0x164);
    title_set_quad_texture_right_offset(packet_address, texture, value);
    w_u16(packet_address + 8, 0xFF60);
    w_u16(packet_address + 0x0A, 0xFF90);
    value = r_u32(actor_address + 0x0A74);
    w_u16(packet_address + 0x12, 0xFF90);
    w_u16(packet_address + 0x18, 0xFF60);
    w_u16(packet_address + 0x1A, 0x70);
    w_u16(packet_address + 0x10, value);
    value = r_u32(actor_address + 0x0A74);
    w_u16(packet_address + 0x22, 0x70);
    w_u8(packet_address + 4, 0);
    w_u8(packet_address + 5, 0);
    w_u8(packet_address + 6, 0);
    w_u16(packet_address + 0x20, value);
    texture = find_texture(string_code(center_name));
    packet_address += 40;
    u = r_u8(texture + 8);
    width = r_u8(texture + 0x0A);
    v = r_u8(texture + 9);
    height = r_u8(texture + 0x0B);
    right = u + width + 1;
    w_u8(packet_address + 0x0D, v);
    w_u8(packet_address + 0x15, v);
    bottom = v + height + 1;
    w_u8(packet_address + 0x0C, u);
    w_u8(packet_address + 0x14, right);
    w_u8(packet_address + 0x1C, u);
    w_u8(packet_address + 0x1D, bottom);
    w_u8(packet_address + 0x24, right);
    w_u8(packet_address + 0x25, bottom);
    value = r_u16(texture + 4);
    w_u16(packet_address + 0x16, value);
    value = r_u16(texture + 6);
    w_u16(packet_address + 0x0E, value);
    value = r_u32(actor_address + 0x0A74);
    w_u16(packet_address + 0x0A, 0xFF90);
    w_u16(packet_address + 8, value);
    value = r_u32(actor_address + 0x0A78);
    w_u16(packet_address + 0x12, 0xFF90);
    w_u16(packet_address + 0x10, value);
    value = r_u32(actor_address + 0x0A74);
    w_u16(packet_address + 0x1A, 0x70);
    w_u16(packet_address + 0x18, value);
    value = r_u32(actor_address + 0x0A78);
    w_u16(packet_address + 0x22, 0x70);
    w_u8(packet_address + 4, 0);
    w_u8(packet_address + 5, 0);
    w_u8(packet_address + 6, 0);
    w_u16(packet_address + 0x20, value);
    packet_address += 40;
    texture = find_texture(string_code(outer_name));
    value = r_u32(actor_address + 0x164);
    title_set_quad_texture_left_width(packet_address, texture, value);
    value = r_u32(actor_address + 0x0A78);
    w_u16(packet_address + 0x0A, 0xFF90);
    w_u16(packet_address + 0x10, 0xA0);
    w_u16(packet_address + 0x12, 0xFF90);
    w_u16(packet_address + 8, value);
    value = r_u32(actor_address + 0x0A78);
    w_u16(packet_address + 0x1A, 0x70);
    w_u16(packet_address + 0x20, 0xA0);
    w_u16(packet_address + 0x22, 0x70);
    w_u8(packet_address + 4, 0);
    w_u8(packet_address + 5, 0);
    w_u8(packet_address + 6, 0);
    w_u16(packet_address + 0x18, value);
    return 160;
}

uint32 title_set_quad_texture_left_width(uint32 packet_address, uint32 texture_address, uint32 width)
{
    uint32 u;
    uint32 v;
    uint32 height;
    uint32 right;
    uint32 bottom;
    uint32 value;

    FUNCTION_MARKER(0x800CCCF8, "title");
    u = r_u8(texture_address + 8);
    v = r_u8(texture_address + 9);
    height = r_u8(texture_address + 0x0B);
    right = u + width;
    w_u8(packet_address + 0x0D, v);
    w_u8(packet_address + 0x15, v);
    bottom = v + height + 1;
    w_u8(packet_address + 0x0C, u);
    w_u8(packet_address + 0x14, right);
    w_u8(packet_address + 0x1C, u);
    w_u8(packet_address + 0x1D, bottom);
    w_u8(packet_address + 0x24, right);
    w_u8(packet_address + 0x25, bottom);
    value = r_u16(texture_address + 4);
    w_u16(packet_address + 0x16, value);
    value = r_u16(texture_address + 6);
    w_u16(packet_address + 0x0E, value);
    return value;
}

uint32 title_set_quad_texture_right_offset(uint32 packet_address, uint32 texture_address, uint32 offset)
{
    uint32 u;
    uint32 width;
    uint32 v;
    uint32 height;
    uint32 left;
    uint32 right;
    uint32 bottom;
    uint32 value;

    FUNCTION_MARKER(0x800CCD48, "title");
    u = r_u8(texture_address + 8);
    width = r_u8(texture_address + 0x0A);
    v = r_u8(texture_address + 9);
    height = r_u8(texture_address + 0x0B);
    left = u + offset;
    right = u + width + 1;
    w_u8(packet_address + 0x0D, v);
    w_u8(packet_address + 0x15, v);
    bottom = v + height + 1;
    w_u8(packet_address + 0x0C, left);
    w_u8(packet_address + 0x14, right);
    w_u8(packet_address + 0x1C, left);
    w_u8(packet_address + 0x1D, bottom);
    w_u8(packet_address + 0x24, right);
    w_u8(packet_address + 0x25, bottom);
    value = r_u16(texture_address + 4);
    w_u16(packet_address + 0x16, value);
    value = r_u16(texture_address + 6);
    w_u16(packet_address + 0x0E, value);
    return value;
}

void title_initialize_logo_vectors(uint32 actor_address)
{
    uint32 previous_address;
    uint32 current_address;
    uint32 output_address;
    uint32 first;
    uint32 second;
    sint32 count;
    sint32 value;

    FUNCTION_MARKER(0x800D5F4C, "title");
    previous_address = 0x800C5ADA;
    count = r_s16(0x800C5AD8);
    w_u16(0x1F800004, 0);
    output_address = actor_address + 0x14A8;
    current_address = 0x800C5AE0;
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

uint32 title_create_logo_actor(uint32 argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D6040, "title");
    actor_address = actor_new(1, 0x1660);
    if (!actor_address)
        return 0;
    actor_set_named(actor_address, 0x800D5DA4, 0x800D5F38, 0x800D6AC4);
    w_u16(actor_address + 0x20, 1);
    w_u16(actor_address + 0x22, 0);
    w_u16(actor_address + 0x24, 0);
    w_u32(actor_address + 0x1658, 0);
    w_u32(actor_address + 0x165C, argument);
    w_u32(0x8009FBB0, 3);
    function_80034b24(0xFF0000FE, 0);
    function_80034b24(0x01FFFF0B, 0);
    function_8003483c(0, 63, 15);
    title_initialize_logo_vectors(actor_address);
    return actor_address;
}

uint32 title_update_color_cycle(uint32 actor_address)
{
    uint32 counter;
    uint32 state;
    uint32 phase;
    uint32 current;
    uint32 target;
    uint32 old_red;
    uint32 old_green;
    uint32 old_blue;
    uint32 product;
    uint32 red_step;
    uint32 green_step;
    uint32 blue_step;
    uint32 result;
    uint32 next_state;

    FUNCTION_MARKER(0x800CBF9C, "title");
    counter = r_u32(actor_address + 0x0A44);
    if ((sint32)counter < 3)
        w_u32(actor_address + 0x0A5C, 0);
    state = r_u32(actor_address + 0x0A5C);
    if (state >= 6)
        return state << 2;
    if (state == 0)
    {
        counter = r_u32(actor_address + 0x0A44);
        if ((sint32)counter < 3)
            return 1;
        current = r_u32(actor_address + 0x0A7C);
        if ((current & 0x00FFFFFF) == 0x00808080)
            goto select_random_color;
        w_u32(actor_address + 0x0A5C, 1);
        goto select_gray;
    }
    if (state == 2)
    {
        phase = r_u32(actor_address + 0x170);
        if ((sint32)phase < 128)
            return 1;
        goto select_random_color;
    }
    if (state == 4)
    {
        phase = r_u32(actor_address + 0x170);
        if ((sint32)phase < 128)
            return 5;
        w_u32(actor_address + 0x0A5C, 5);
        goto select_gray;
    }
    target = r_u8(actor_address + 0x0A88);
    old_red = r_u8(actor_address + 0x0A84);
    phase = r_u32(actor_address + 0x170);
    product = (target - old_red) * phase;
    red_step = (uint32)((sint32)product / 128);
    target = r_u8(actor_address + 0x0A89);
    old_green = r_u8(actor_address + 0x0A85);
    phase = r_u32(actor_address + 0x170);
    product = (target - old_green) * phase;
    green_step = (uint32)((sint32)product / 128);
    w_u8(actor_address + 0x0A7C, old_red + red_step);
    target = r_u8(actor_address + 0x0A8A);
    old_blue = r_u8(actor_address + 0x0A86);
    phase = r_u32(actor_address + 0x170);
    product = (target - old_blue) * phase;
    blue_step = (uint32)((sint32)product / 128);
    w_u8(actor_address + 0x0A7D, old_green + green_step);
    phase = r_u32(actor_address + 0x170);
    result = old_blue + blue_step;
    w_u8(actor_address + 0x0A7E, result);
    if ((sint32)phase < 128)
        return result;
    next_state = state == 3 ? 4 : 2;
    w_u32(actor_address + 0x0A5C, next_state);
    w_u32(actor_address + 0x170, 0);
    /* Original aligned LWL/LWR and SWL/SWR pairs */
    result = r_u32(actor_address + 0x0A88);
    result = r_u32(actor_address + 0x0A88);
    w_u32(actor_address + 0x0A7C, result);
    w_u32(actor_address + 0x0A7C, result);
    return result;

select_random_color:
    w_u32(actor_address + 0x0A5C, 3);
    w_u32(actor_address + 0x170, 0);
    current = r_u32(actor_address + 0x0A7C);
    current = r_u32(actor_address + 0x0A7C);
    w_u32(actor_address + 0x0A84, current);
    w_u32(actor_address + 0x0A84, current);
    result = title_random_below(8) << 2;
    target = r_u32(0x800C5AA0 + result);
    target = r_u32(0x800C5AA0 + result);
    w_u32(actor_address + 0x0A88, target);
    w_u32(actor_address + 0x0A88, target);
    return result;

select_gray:
    w_u32(actor_address + 0x170, 0);
    current = r_u32(actor_address + 0x0A7C);
    current = r_u32(actor_address + 0x0A7C);
    w_u32(actor_address + 0x0A84, current);
    w_u32(actor_address + 0x0A84, current);
    result = r_u32(0x800C5AC4);
    result = r_u32(0x800C5AC4);
    w_u32(actor_address + 0x0A88, result);
    w_u32(actor_address + 0x0A88, result);
    return result;
}

uint32 title_fade_packet_pair_to_menu(uint32 actor_address, uint32 packet_index)
{
    uint32 phase;
    uint32 packet_address;
    uint32 color;

    FUNCTION_MARKER(0x800CC4EC, "title");
    packet_address = actor_address + 0x188 + packet_index * 40;
    phase = r_u32(actor_address + 0x160);
    if ((sint32)phase < 33)
        color = phase << 2;
    else if ((sint32)phase < 137)
    {
        w_u32(actor_address + 0x160, 136);
        return 136;
    }
    else if ((sint32)phase < 169)
        color = 128 - ((phase - 136) << 2);
    else
    {
        w_u32(actor_address + 0x0A48, 6);
        w_u32(actor_address + 0x160, 0);
        w_u32(actor_address + 0x0AE0, 1);
        return 1;
    }
    w_u8(packet_address + 4, color);
    w_u8(packet_address + 5, color);
    w_u8(packet_address + 6, color);
    w_u8(packet_address + 44, color);
    w_u8(packet_address + 45, color);
    w_u8(packet_address + 46, color);
    return color;
}

uint32 title_prepare_complementary_color(uint32 actor_address)
{
    uint32 red;
    uint32 green;
    uint32 blue;
    uint32 length;
    uint32 inverse_length;
    uint32 inverse[3];
    uint32 output[3];
    uint32 index;
    uint32 product;
    sint32 quotient;
    uint32 result;

    FUNCTION_MARKER(0x800CC24C, "title");
    red = r_u8(actor_address + 0x0A7C);
    green = r_u8(actor_address + 0x0A7D);
    blue = r_u8(actor_address + 0x0A7E);
    length = SquareRoot0((sint32)(red * red + green * green + blue * blue));
    inverse[0] = 255 - red;
    inverse[1] = 255 - green;
    inverse[2] = 255 - blue;
    inverse_length = SquareRoot0((sint32)(inverse[0] * inverse[0] + inverse[1] * inverse[1] + inverse[2] * inverse[2]));
    result = inverse_length;
    if (inverse_length)
    {
        for (index = 0; index < 3; ++index)
        {
            product = inverse[index] * length;
            if (inverse_length == 0xFFFFFFFF && product == 0x80000000)
                xport_mips_break(6);
            quotient = (sint32)((sint64)(sint32)product / (sint32)inverse_length);
            result = quotient < 256;
            output[index] = result ? (uint32)quotient : 255;
        }
    }
    else
    {
        output[0] = 255;
        output[1] = 255;
        output[2] = 255;
    }
    w_u8(actor_address + 0x0A80, output[0]);
    w_u8(actor_address + 0x0A81, output[1]);
    w_u8(actor_address + 0x0A82, output[2]);
    return result;
}

uint32 title_fade_packet_pair_to_state(uint32 actor_address, uint32 packet_index, uint32 next_state)
{
    uint32 values[2];
    uint32 phase;
    uint32 packet_address;
    uint32 color;
    uint32 procedure;

    FUNCTION_MARKER(0x800CC418, "title");
    values[0] = r_u32(actor_address + 0x24A4);
    values[1] = r_u32(actor_address + 0x0AFC);
    phase = r_u32(actor_address + 0x160);
    packet_address = actor_address + 0x188 + packet_index * 40;
    if ((sint32)phase < 33)
        color = phase << 2;
    else if ((sint32)phase < 137)
        color = 128;
    else if ((sint32)phase < 169)
        color = 128 - ((phase - 136) << 2);
    else
    {
        w_u32(actor_address + 0x0AE0, 1);
        w_u32(actor_address + 0x160, 0);
        w_u32(actor_address + 0x0A48, next_state);
        if (next_state == 15)
        {
            procedure = r_u32(actor_address + 0x0AAC);
            gcl_exec_procedure(procedure, 2, values);
            return request_actor_destruction(actor_address);
        }
        return 15;
    }
    w_u8(packet_address + 4, color);
    w_u8(packet_address + 5, color);
    w_u8(packet_address + 6, color);
    w_u8(packet_address + 44, color);
    w_u8(packet_address + 45, color);
    w_u8(packet_address + 46, color);
    return color;
}

uint32 title_fade_menu_packets(uint32 actor_address)
{
    static const uint32 source_offsets[4] = {0x188, 0x908, 0x4F8, 0x7A0};
    static const uint32 counts[4] = {22, 6, 17, 9};
    uint32 phase;
    uint32 factor;
    uint32 bank;
    uint32 index;
    uint32 vertex;
    uint32 vertices;
    uint32 stride;
    uint32 packet_address;
    uint32 color_address;
    uint32 red;
    uint32 green;
    uint32 blue;
    uint32 next_red;
    uint32 stream;

    FUNCTION_MARKER(0x800C7288, "title");
    phase = r_u32(actor_address + 0x0AD8);
    if ((sint32)phase >= 97)
    {
        w_u32(actor_address + 0x160, 0);
        w_u32(actor_address + 0x0A48, 0);
        w_u32(actor_address + 0x0AE0, 1);
        stream = r_u32(actor_address + 0x0AE4);
        return function_8003a10c(stream, 0x40000000);
    }
    factor = 128 - (uint32)((sint32)(phase << 2) / 3);
    for (bank = 0; bank < 4; ++bank)
    {
        vertices = bank == 1 ? 4 : 1;
        stride = bank == 1 ? 52 : 40;
        packet_address = actor_address + source_offsets[bank];
        for (index = 0; index < counts[bank]; ++index)
        {
            color_address = packet_address + 4;
            red = r_u8(color_address);
            for (vertex = 0; vertex < vertices; ++vertex)
            {
                red = (uint32)((sint32)(red * factor) / 128);
                green = r_u8(color_address + 1);
                green = (uint32)((sint32)(green * factor) / 128);
                blue = r_u8(color_address + 2);
                blue = (uint32)((sint32)(blue * factor) / 128);
                if (vertex + 1 < vertices)
                    next_red = r_u8(color_address + 12);
                w_u8(color_address, red);
                w_u8(color_address + 1, green);
                w_u8(color_address + 2, blue);
                if (vertex + 1 < vertices)
                    red = next_red;
                color_address += 12;
            }
            packet_address += stride;
        }
    }
    phase = r_u32(actor_address + 0x0AD8) + 1;
    w_u32(actor_address + 0x0AD8, phase);
    return phase;
}

uint32 title_update_rgb_from_direction(uint32 actor_address)
{
    uint32 input_address;
    uint32 direction;
    uint32 red;
    uint32 green;
    uint32 blue;
    uint32 counter;
    uint32 result;

    FUNCTION_MARKER(0x800C70C8, "title");
    input_address = r_u32(actor_address + 0x0A40);
    direction = r_u16(input_address + 8);
    switch (direction >> 9)
    {
    case 0:
        red = r_u8(actor_address + 0x0A7C);
        blue = r_u8(actor_address + 0x0A7E);
        w_u32(actor_address + 0x0A44, 0);
        red -= 10;
        green = r_u8(actor_address + 0x0A7D);
        blue += 5;
        green += 5;
        break;
    case 1:
        green = r_u8(actor_address + 0x0A7D);
        red = r_u8(actor_address + 0x0A7C);
        blue = r_u8(actor_address + 0x0A7E);
        w_u32(actor_address + 0x0A44, 0);
        red -= 5;
        blue += 10;
        break;
    case 2:
        red = r_u8(actor_address + 0x0A7C);
        green = r_u8(actor_address + 0x0A7D);
        blue = r_u8(actor_address + 0x0A7E);
        w_u32(actor_address + 0x0A44, 0);
        green -= 5;
        blue += 5;
        break;
    case 3:
        blue = r_u8(actor_address + 0x0A7E);
        red = r_u8(actor_address + 0x0A7C);
        green = r_u8(actor_address + 0x0A7D);
        w_u32(actor_address + 0x0A44, 0);
        red += 5;
        green -= 10;
        break;
    case 4:
        red = r_u8(actor_address + 0x0A7C);
        blue = r_u8(actor_address + 0x0A7E);
        w_u32(actor_address + 0x0A44, 0);
        red += 10;
        green = r_u8(actor_address + 0x0A7D);
        blue -= 5;
        green -= 5;
        break;
    case 5:
        green = r_u8(actor_address + 0x0A7D);
        red = r_u8(actor_address + 0x0A7C);
        blue = r_u8(actor_address + 0x0A7E);
        w_u32(actor_address + 0x0A44, 0);
        red += 5;
        blue -= 10;
        break;
    case 6:
        red = r_u8(actor_address + 0x0A7C);
        green = r_u8(actor_address + 0x0A7D);
        blue = r_u8(actor_address + 0x0A7E);
        w_u32(actor_address + 0x0A44, 0);
        green += 5;
        blue -= 5;
        break;
    case 7:
        blue = r_u8(actor_address + 0x0A7E);
        red = r_u8(actor_address + 0x0A7C);
        green = r_u8(actor_address + 0x0A7D);
        w_u32(actor_address + 0x0A44, 0);
        red -= 5;
        green += 10;
        break;
    default:
        red = r_u8(actor_address + 0x0A7C);
        green = r_u8(actor_address + 0x0A7D);
        if (direction == 0xFFFF)
        {
            counter = r_u32(actor_address + 0x0A44);
            blue = r_u8(actor_address + 0x0A7E);
            w_u32(actor_address + 0x0A44, counter + 1);
        }
        else
        {
            blue = r_u8(actor_address + 0x0A7E);
        }
        break;
    }
    if (red < 255)
        w_u8(actor_address + 0x0A7C, red);
    if (green < 255)
        w_u8(actor_address + 0x0A7D, green);
    result = blue < 255;
    if (result)
        w_u8(actor_address + 0x0A7E, blue);
    return result;
}

uint32 title_update_eye_animation(uint32 actor_address, uint32 packet_index)
{
    uint32 packet_address;
    uint32 state;
    uint32 result;
    uint32 texture_name;
    uint32 texture_hash;

    FUNCTION_MARKER(0x800C6FA4, "title");
    packet_address = actor_address + 0x188 + packet_index * 40;
    state = r_u32(actor_address + 0x0A8C);
    if (state >= 7)
        return state << 2;
    if (state == 0)
    {
        result = title_random_is_one(150);
        w_u32(actor_address + 0x0A8C, result);
        return result;
    }
    if (state == 6)
    {
        w_u32(actor_address + 0x0A8C, 0);
        return 0x800C70AC;
    }
    if (state == 1 || state == 3 || state == 5)
    {
        texture_name = state == 1 ? 0x800D6104 : state == 3 ? 0x800D6114 : 0x800D6120;
        texture_hash = string_code(texture_name);
        set_quad_texture(texture_hash, packet_address);
    }
    result = r_u32(actor_address + 0x0A8C) + 1;
    w_u32(actor_address + 0x0A8C, result);
    return result;
}

uint32 title_copy_menu_packets(uint32 actor_address)
{
    static const uint32 source_offsets[4] = {0x188, 0x4F8, 0x7A0, 0x908};
    static const uint32 primitive_offsets[4] = {0x20, 0x28, 0x2C, 0x24};
    static const uint32 flag_offsets[4] = {0x30, 0xF8, 0x13C, 0xE0};
    static const uint32 counts[4] = {22, 17, 9, 6};
    uint32 bank;
    uint32 frame;
    uint32 primitive_address;
    uint32 source_address;
    uint32 destination_address;
    uint32 chunk_source;
    uint32 chunk_destination;
    uint32 chunks;
    uint32 chunk;
    uint32 index;
    uint32 stride;
    uint32 word0;
    uint32 word1;
    uint32 word2;
    uint32 word3;
    uint32 flag;

    FUNCTION_MARKER(0x800C6D38, "title");
    for (bank = 0; bank < 4; ++bank)
    {
        source_address = actor_address + source_offsets[bank];
        frame = r_u32(0x800AE0A0);
        primitive_address = r_u32(actor_address + primitive_offsets[bank]);
        destination_address = r_u32(primitive_address + 0x40 + (frame << 2));
        chunks = bank == 3 ? 3 : 2;
        stride = bank == 3 ? 52 : 40;
        for (index = 0; index < counts[bank]; ++index)
        {
            chunk_source = source_address;
            chunk_destination = destination_address;
            for (chunk = 0; chunk < chunks; ++chunk)
            {
                word0 = r_u32(chunk_source);
                word1 = r_u32(chunk_source + 4);
                word2 = r_u32(chunk_source + 8);
                word3 = r_u32(chunk_source + 12);
                w_u32(chunk_destination, word0);
                w_u32(chunk_destination + 4, word1);
                w_u32(chunk_destination + 8, word2);
                w_u32(chunk_destination + 12, word3);
                chunk_source += 16;
                chunk_destination += 16;
            }
            word0 = r_u32(chunk_source);
            if (bank == 3)
            {
                w_u32(chunk_destination, word0);
            }
            else
            {
                word1 = r_u32(chunk_source + 4);
                w_u32(chunk_destination, word0);
                w_u32(chunk_destination + 4, word1);
            }
            source_address += stride;
            flag = r_u16(actor_address + flag_offsets[bank] + index * 4);
            w_u16(destination_address, flag);
            destination_address += stride;
        }
    }
    return 0;
}

uint32 title_random_is_one(uint32 range)
{
    FUNCTION_MARKER(0x800C6F80, "title");
    return title_random_below(range) == 1;
}

uint32 title_set_texture_blend_mode(uint32 packet_address, uint32 blend_mode)
{
    uint32 texture_page;
    uint32 result;

    FUNCTION_MARKER(0x800C6B44, "title");
    texture_page = r_u16(packet_address + 0x16);
    result = (texture_page & 0x180) | ((blend_mode & 3) << 5) | (texture_page & 0x10) | (texture_page & 0x0F);
    w_u16(packet_address + 0x16, result | (texture_page & 0x800));
    return result;
}

uint32 title_randomize_quad_texture_region(uint32 packet_address, uint32 texture_address, sint32 segments, uint32 width, uint32 height)
{
    uint32 slice_width;
    uint32 slice_height;
    uint32 texture_width;
    uint32 texture_height;
    uint32 u;
    uint32 v;
    uint32 u_offset;
    uint32 v_offset;
    uint32 right;
    uint32 bottom;
    uint32 texture_page;
    uint32 palette;

    FUNCTION_MARKER(0x800C6B88, "title");
    if (segments == 0)
        xport_mips_break(7);
    if (segments == -1 && width == 0x80000000)
        xport_mips_break(6);
    slice_width = (uint32)((sint64)(sint32)width / segments);
    if (segments == 0)
        xport_mips_break(7);
    if (segments == -1 && height == 0x80000000)
        xport_mips_break(6);
    slice_height = (uint32)((sint64)(sint32)height / segments);
    texture_width = r_u8(texture_address + 0x0A);
    texture_height = r_u8(texture_address + 0x0B);
    u = r_u8(texture_address + 8);
    v = r_u8(texture_address + 9);
    texture_width += 1;
    texture_height += 1;
    u_offset = title_random_below(texture_width - slice_width);
    v_offset = title_random_below(texture_height - slice_height);
    u += u_offset;
    v += v_offset;
    right = u + slice_width;
    w_u8(packet_address + 0x0D, v);
    w_u8(packet_address + 0x15, v);
    bottom = v + slice_height;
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

uint32 title_initialize_frame_geometry(uint32 actor_address, uint32 x, uint32 y, uint32 width, uint32 height, uint32 color, uint32 style)
{
    uint32 packet_address;
    uint32 flag_address;
    uint32 index;
    uint32 x_left;
    uint32 x_inner;
    uint32 x_right;
    uint32 x_outer;
    uint32 y_top;
    uint32 y_inner;
    uint32 y_bottom;
    uint32 y_outer;

    FUNCTION_MARKER(0x800C656C, "title");
    packet_address = actor_address + 0x7A0;
    flag_address = actor_address + 0x13C;
    for (index = 0; index < 9; ++index)
    {
        w_u32(flag_address, 512);
        w_u8(packet_address + 4, color);
        w_u8(packet_address + 5, color);
        w_u8(packet_address + 6, color);
        packet_address += 40;
        flag_address += 4;
    }
    packet_address = actor_address + 0x7A0;
    if (style == 0)
    {
        x_left = x - 8;
        x_inner = x;
        x_right = x + width;
        x_outer = x_right + 8;
        y_top = y - 8;
        y_inner = y;
        y_bottom = y + height;
        y_outer = y_bottom + 8;
        w_u16(packet_address + 0x30, x_right);
        w_u16(packet_address + 0x5A, y_bottom);
        w_u16(packet_address + 0x62, y_bottom);
        w_u16(packet_address + 0x8, x_left);
        w_u16(packet_address + 0xA, y_top);
        w_u16(packet_address + 0x10, x_inner);
        w_u16(packet_address + 0x12, y_top);
        w_u16(packet_address + 0x18, x_left);
        w_u16(packet_address + 0x1A, y_inner);
        w_u16(packet_address + 0x20, x_inner);
        w_u16(packet_address + 0x22, y_inner);
        w_u16(packet_address + 0x32, y_top);
        w_u16(packet_address + 0x38, x_outer);
        w_u16(packet_address + 0x3A, y_top);
        w_u16(packet_address + 0x40, x_right);
        w_u16(packet_address + 0x42, y_inner);
        w_u16(packet_address + 0x48, x_outer);
        w_u16(packet_address + 0x4A, y_inner);
        w_u16(packet_address + 0x58, x_left);
        w_u16(packet_address + 0x60, x_inner);
        w_u16(packet_address + 0x68, x_left);
        w_u16(packet_address + 0x6A, y_outer);
        w_u16(packet_address + 0x70, x_inner);
        w_u16(packet_address + 0x72, y_outer);
        w_u16(packet_address + 0x80, x_right);
        w_u16(packet_address + 0x82, y_bottom);
        w_u16(packet_address + 0x88, x_outer);
        w_u16(packet_address + 0x8A, y_bottom);
        w_u16(packet_address + 0x90, x_right);
        w_u16(packet_address + 0x92, y_outer);
        w_u16(packet_address + 0x98, x_outer);
        w_u16(packet_address + 0x9A, y_outer);
        w_u16(packet_address + 0xA8, x_inner);
        w_u16(packet_address + 0xAA, y_top);
        w_u16(packet_address + 0xB0, x_right);
        w_u16(packet_address + 0xB2, y_top);
        w_u16(packet_address + 0xB8, x_inner);
        w_u16(packet_address + 0xBA, y_inner);
        w_u16(packet_address + 0xC0, x_right);
        w_u16(packet_address + 0xC2, y_inner);
        w_u16(packet_address + 0xD0, x_inner);
        w_u16(packet_address + 0xD2, y_bottom);
        w_u16(packet_address + 0xD8, x_right);
        w_u16(packet_address + 0xDA, y_bottom);
        w_u16(packet_address + 0xE0, x_inner);
        w_u16(packet_address + 0xE2, y_outer);
        w_u16(packet_address + 0xE8, x_right);
        w_u16(packet_address + 0xEA, y_outer);
        w_u16(packet_address + 0xF8, x_left);
        w_u16(packet_address + 0xFA, y_inner);
        w_u16(packet_address + 0x100, x_inner);
        w_u16(packet_address + 0x102, y_inner);
        w_u16(packet_address + 0x108, x_left);
        w_u16(packet_address + 0x10A, y_bottom);
        w_u16(packet_address + 0x110, x_inner);
        w_u16(packet_address + 0x112, y_bottom);
        w_u16(packet_address + 0x120, x_right);
        w_u16(packet_address + 0x122, y_inner);
        w_u16(packet_address + 0x128, x_outer);
        w_u16(packet_address + 0x12A, y_inner);
        w_u16(packet_address + 0x130, x_right);
        w_u16(packet_address + 0x132, y_bottom);
        w_u16(packet_address + 0x138, x_outer);
        w_u16(packet_address + 0x13A, y_bottom);
        w_u16(packet_address + 0x148, x_inner);
        w_u16(packet_address + 0x14A, y_inner);
        w_u16(packet_address + 0x150, x_right);
        w_u16(packet_address + 0x152, y_inner);
        w_u16(packet_address + 0x158, x_inner);
        w_u16(packet_address + 0x15A, y_bottom);
        w_u16(packet_address + 0x160, x_right);
        w_u16(packet_address + 0x162, y_bottom);
        return y_bottom;
    }
    if (style == 1)
    {
        x_left = x - 6;
        x_inner = x + 2;
        x_right = x + width - 2;
        x_outer = x + width + 6;
        y_top = y - 6;
        y_inner = y + 2;
        y_bottom = y + height - 2;
        y_outer = y + height + 6;
        w_u16(packet_address + 0x8, x_left);
        w_u16(packet_address + 0xA, y_top);
        w_u16(packet_address + 0x10, x_inner);
        w_u16(packet_address + 0x12, y_top);
        w_u16(packet_address + 0x18, x_left);
        w_u16(packet_address + 0x1A, y_inner);
        w_u16(packet_address + 0x20, x_inner);
        w_u16(packet_address + 0x22, y_inner);
        w_u16(packet_address + 0x30, x_right);
        w_u16(packet_address + 0x32, y_top);
        w_u16(packet_address + 0x38, x_outer);
        w_u16(packet_address + 0x3A, y_top);
        w_u16(packet_address + 0x40, x_right);
        w_u16(packet_address + 0x42, y_inner);
        w_u16(packet_address + 0x48, x_outer);
        w_u16(packet_address + 0x4A, y_inner);
        w_u16(packet_address + 0x58, x_left);
        w_u16(packet_address + 0x5A, y_bottom);
        w_u16(packet_address + 0x60, x_inner);
        w_u16(packet_address + 0x62, y_bottom);
        w_u16(packet_address + 0x68, x_left);
        w_u16(packet_address + 0x6A, y_outer);
        w_u16(packet_address + 0x70, x_inner);
        w_u16(packet_address + 0x72, y_outer);
        w_u16(packet_address + 0x80, x_right);
        w_u16(packet_address + 0x82, y_bottom);
        w_u16(packet_address + 0x88, x_outer);
        w_u16(packet_address + 0x8A, y_bottom);
        w_u16(packet_address + 0x90, x_right);
        w_u16(packet_address + 0x92, y_outer);
        w_u16(packet_address + 0x98, x_outer);
        w_u16(packet_address + 0x9A, y_outer);
        w_u16(packet_address + 0xA8, x_inner);
        w_u16(packet_address + 0xAA, y_top);
        w_u16(packet_address + 0xB0, x_right);
        w_u16(packet_address + 0xB2, y_top);
        w_u16(packet_address + 0xB8, x_inner);
        w_u16(packet_address + 0xBA, y_inner);
        w_u16(packet_address + 0xC0, x_right);
        w_u16(packet_address + 0xC2, y_inner);
        w_u16(packet_address + 0xD0, x_inner);
        w_u16(packet_address + 0xD2, y_bottom);
        w_u16(packet_address + 0xD8, x_right);
        w_u16(packet_address + 0xDA, y_bottom);
        w_u16(packet_address + 0xE0, x_inner);
        w_u16(packet_address + 0xE2, y_outer);
        w_u16(packet_address + 0xE8, x_right);
        w_u16(packet_address + 0xEA, y_outer);
        w_u16(packet_address + 0xF8, x_left);
        w_u16(packet_address + 0xFA, y_inner);
        w_u16(packet_address + 0x100, x_inner);
        w_u16(packet_address + 0x102, y_inner);
        w_u16(packet_address + 0x108, x_left);
        w_u16(packet_address + 0x10A, y_bottom);
        w_u16(packet_address + 0x110, x_inner);
        w_u16(packet_address + 0x112, y_bottom);
        w_u16(packet_address + 0x120, x_right);
        w_u16(packet_address + 0x122, y_inner);
        w_u16(packet_address + 0x128, x_outer);
        w_u16(packet_address + 0x12A, y_inner);
        w_u16(packet_address + 0x130, x_right);
        w_u16(packet_address + 0x132, y_bottom);
        w_u16(packet_address + 0x138, x_outer);
        w_u16(packet_address + 0x13A, y_bottom);
        w_u16(packet_address + 0x148, x_inner);
        w_u16(packet_address + 0x14A, y_inner);
        w_u16(packet_address + 0x150, x_right);
        w_u16(packet_address + 0x152, y_inner);
        w_u16(packet_address + 0x158, x_inner);
        w_u16(packet_address + 0x15A, y_bottom);
        w_u16(packet_address + 0x160, x_right);
        w_u16(packet_address + 0x162, y_bottom);
        return y_outer;
    }
    return 1;
}

uint32 title_initialize_secondary_frame_geometry(uint32 actor_address, uint32 x, uint32 y, uint32 width, uint32 height, uint32 color, uint32 style)
{
    uint32 packet_address;
    uint32 flag_address;
    uint32 index;
    uint32 x_left;
    uint32 x_inner;
    uint32 x_right;
    uint32 x_outer;
    uint32 y_top;
    uint32 y_inner;
    uint32 y_bottom;
    uint32 y_outer;

    FUNCTION_MARKER(0x800C6858, "title");
    packet_address = actor_address + 0x7A0;
    flag_address = actor_address + 0x13C;
    for (index = 0; index < 9; ++index)
    {
        w_u32(flag_address, 256);
        w_u8(packet_address + 4, color);
        w_u8(packet_address + 5, color);
        w_u8(packet_address + 6, color);
        packet_address += 40;
        flag_address += 4;
    }
    packet_address = actor_address + 0x7A0;
    if (style == 0)
    {
        x_left = x - 8;
        x_inner = x;
        x_right = x + width;
        x_outer = x_right + 8;
        y_top = y - 8;
        y_inner = y;
        y_bottom = y + height;
        y_outer = y_bottom + 8;
        w_u16(packet_address + 0x30, x_right);
        w_u16(packet_address + 0x5A, y_bottom);
        w_u16(packet_address + 0x62, y_bottom);
        w_u16(packet_address + 0x8, x_left);
        w_u16(packet_address + 0xA, y_top);
        w_u16(packet_address + 0x10, x_inner);
        w_u16(packet_address + 0x12, y_top);
        w_u16(packet_address + 0x18, x_left);
        w_u16(packet_address + 0x1A, y_inner);
        w_u16(packet_address + 0x20, x_inner);
        w_u16(packet_address + 0x22, y_inner);
        w_u16(packet_address + 0x32, y_top);
        w_u16(packet_address + 0x38, x_outer);
        w_u16(packet_address + 0x3A, y_top);
        w_u16(packet_address + 0x40, x_right);
        w_u16(packet_address + 0x42, y_inner);
        w_u16(packet_address + 0x48, x_outer);
        w_u16(packet_address + 0x4A, y_inner);
        w_u16(packet_address + 0x58, x_left);
        w_u16(packet_address + 0x60, x_inner);
        w_u16(packet_address + 0x68, x_left);
        w_u16(packet_address + 0x6A, y_outer);
        w_u16(packet_address + 0x70, x_inner);
        w_u16(packet_address + 0x72, y_outer);
        w_u16(packet_address + 0x80, x_right);
        w_u16(packet_address + 0x82, y_bottom);
        w_u16(packet_address + 0x88, x_outer);
        w_u16(packet_address + 0x8A, y_bottom);
        w_u16(packet_address + 0x90, x_right);
        w_u16(packet_address + 0x92, y_outer);
        w_u16(packet_address + 0x98, x_outer);
        w_u16(packet_address + 0x9A, y_outer);
        w_u16(packet_address + 0xA8, x_inner);
        w_u16(packet_address + 0xAA, y_top);
        w_u16(packet_address + 0xB0, x_right);
        w_u16(packet_address + 0xB2, y_top);
        w_u16(packet_address + 0xB8, x_inner);
        w_u16(packet_address + 0xBA, y_inner);
        w_u16(packet_address + 0xC0, x_right);
        w_u16(packet_address + 0xC2, y_inner);
        w_u16(packet_address + 0xD0, x_inner);
        w_u16(packet_address + 0xD2, y_bottom);
        w_u16(packet_address + 0xD8, x_right);
        w_u16(packet_address + 0xDA, y_bottom);
        w_u16(packet_address + 0xE0, x_inner);
        w_u16(packet_address + 0xE2, y_outer);
        w_u16(packet_address + 0xE8, x_right);
        w_u16(packet_address + 0xEA, y_outer);
        w_u16(packet_address + 0xF8, x_left);
        w_u16(packet_address + 0xFA, y_inner);
        w_u16(packet_address + 0x100, x_inner);
        w_u16(packet_address + 0x102, y_inner);
        w_u16(packet_address + 0x108, x_left);
        w_u16(packet_address + 0x10A, y_bottom);
        w_u16(packet_address + 0x110, x_inner);
        w_u16(packet_address + 0x112, y_bottom);
        w_u16(packet_address + 0x120, x_right);
        w_u16(packet_address + 0x122, y_inner);
        w_u16(packet_address + 0x128, x_outer);
        w_u16(packet_address + 0x12A, y_inner);
        w_u16(packet_address + 0x130, x_right);
        w_u16(packet_address + 0x132, y_bottom);
        w_u16(packet_address + 0x138, x_outer);
        w_u16(packet_address + 0x13A, y_bottom);
        w_u16(packet_address + 0x148, x_inner);
        w_u16(packet_address + 0x14A, y_inner);
        w_u16(packet_address + 0x150, x_right);
        w_u16(packet_address + 0x152, y_inner);
        w_u16(packet_address + 0x158, x_inner);
        w_u16(packet_address + 0x15A, y_bottom);
        w_u16(packet_address + 0x160, x_right);
        w_u16(packet_address + 0x162, y_bottom);
        return y_bottom;
    }
    if (style == 1)
    {
        x_left = x - 6;
        x_inner = x + 2;
        x_right = x + width - 2;
        x_outer = x + width + 6;
        y_top = y - 6;
        y_inner = y + 2;
        y_bottom = y + height - 2;
        y_outer = y + height + 6;
        w_u16(packet_address + 0x8, x_left);
        w_u16(packet_address + 0xA, y_top);
        w_u16(packet_address + 0x10, x_inner);
        w_u16(packet_address + 0x12, y_top);
        w_u16(packet_address + 0x18, x_left);
        w_u16(packet_address + 0x1A, y_inner);
        w_u16(packet_address + 0x20, x_inner);
        w_u16(packet_address + 0x22, y_inner);
        w_u16(packet_address + 0x30, x_right);
        w_u16(packet_address + 0x32, y_top);
        w_u16(packet_address + 0x38, x_outer);
        w_u16(packet_address + 0x3A, y_top);
        w_u16(packet_address + 0x40, x_right);
        w_u16(packet_address + 0x42, y_inner);
        w_u16(packet_address + 0x48, x_outer);
        w_u16(packet_address + 0x4A, y_inner);
        w_u16(packet_address + 0x58, x_left);
        w_u16(packet_address + 0x5A, y_bottom);
        w_u16(packet_address + 0x60, x_inner);
        w_u16(packet_address + 0x62, y_bottom);
        w_u16(packet_address + 0x68, x_left);
        w_u16(packet_address + 0x6A, y_outer);
        w_u16(packet_address + 0x70, x_inner);
        w_u16(packet_address + 0x72, y_outer);
        w_u16(packet_address + 0x80, x_right);
        w_u16(packet_address + 0x82, y_bottom);
        w_u16(packet_address + 0x88, x_outer);
        w_u16(packet_address + 0x8A, y_bottom);
        w_u16(packet_address + 0x90, x_right);
        w_u16(packet_address + 0x92, y_outer);
        w_u16(packet_address + 0x98, x_outer);
        w_u16(packet_address + 0x9A, y_outer);
        w_u16(packet_address + 0xA8, x_inner);
        w_u16(packet_address + 0xAA, y_top);
        w_u16(packet_address + 0xB0, x_right);
        w_u16(packet_address + 0xB2, y_top);
        w_u16(packet_address + 0xB8, x_inner);
        w_u16(packet_address + 0xBA, y_inner);
        w_u16(packet_address + 0xC0, x_right);
        w_u16(packet_address + 0xC2, y_inner);
        w_u16(packet_address + 0xD0, x_inner);
        w_u16(packet_address + 0xD2, y_bottom);
        w_u16(packet_address + 0xD8, x_right);
        w_u16(packet_address + 0xDA, y_bottom);
        w_u16(packet_address + 0xE0, x_inner);
        w_u16(packet_address + 0xE2, y_outer);
        w_u16(packet_address + 0xE8, x_right);
        w_u16(packet_address + 0xEA, y_outer);
        w_u16(packet_address + 0xF8, x_left);
        w_u16(packet_address + 0xFA, y_inner);
        w_u16(packet_address + 0x100, x_inner);
        w_u16(packet_address + 0x102, y_inner);
        w_u16(packet_address + 0x108, x_left);
        w_u16(packet_address + 0x10A, y_bottom);
        w_u16(packet_address + 0x110, x_inner);
        w_u16(packet_address + 0x112, y_bottom);
        w_u16(packet_address + 0x120, x_right);
        w_u16(packet_address + 0x122, y_inner);
        w_u16(packet_address + 0x128, x_outer);
        w_u16(packet_address + 0x12A, y_inner);
        w_u16(packet_address + 0x130, x_right);
        w_u16(packet_address + 0x132, y_bottom);
        w_u16(packet_address + 0x138, x_outer);
        w_u16(packet_address + 0x13A, y_bottom);
        w_u16(packet_address + 0x148, x_inner);
        w_u16(packet_address + 0x14A, y_inner);
        w_u16(packet_address + 0x150, x_right);
        w_u16(packet_address + 0x152, y_inner);
        w_u16(packet_address + 0x158, x_inner);
        w_u16(packet_address + 0x15A, y_bottom);
        w_u16(packet_address + 0x160, x_right);
        w_u16(packet_address + 0x162, y_bottom);
        return y_outer;
    }
    return 1;
}

uint32 title_random_below(uint32 range)
{
    uint32 remaining;
    uint32 span;
    uint32 offset;
    uint32 result;

    FUNCTION_MARKER(0x800C645C, "title");
    remaining = range;
    span = 1;
    while ((sint32)remaining >= 2)
    {
        remaining = (uint32)((sint32)remaining / 2);
        span <<= 1;
    }
    span <<= 1;
    offset = span - range;
    do
    {
        result = sub_800176AC(span) - offset;
    }
    while ((sint32)result < 0);
    return result;
}

uint32 title_set_quad_pair_green_tint(uint32 packet_address, uint32 first_color, uint32 second_color)
{
    uint32 first_green;
    uint32 second_green;

    FUNCTION_MARKER(0x800C6508, "title");
    first_green = (uint32)((sint32)(first_color * 192) / 128);
    second_green = (uint32)((sint32)(second_color * 192) / 128);
    w_u8(packet_address + 4, first_color);
    w_u8(packet_address + 5, first_green);
    w_u8(packet_address + 6, first_color);
    w_u8(packet_address + 0x10, first_color);
    w_u8(packet_address + 0x11, first_green);
    w_u8(packet_address + 0x12, first_color);
    w_u8(packet_address + 0x1C, second_color);
    w_u8(packet_address + 0x1D, second_green);
    w_u8(packet_address + 0x1E, second_color);
    w_u8(packet_address + 0x28, second_color);
    w_u8(packet_address + 0x29, second_green);
    w_u8(packet_address + 0x2A, second_color);
    return second_green;
}

sint32 title_clear_menu_slots(uint32 actor_address)
{
    uint32 slot_address;
    sint32 index;

    FUNCTION_MARKER(0x800C7624, "title");
    slot_address = actor_address + 0x84;
    index = 21;
    do
    {
        w_u32(slot_address, 0);
        --index;
        slot_address -= 4;
    }
    while (index >= 0);
    slot_address = actor_address + 0xF4;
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

sint32 title_clear_seventeen_slots(uint32 actor_address)
{
    uint32 slot_address;
    sint32 index;

    FUNCTION_MARKER(0x800C765C, "title");
    slot_address = actor_address + 0x138;
    index = 16;
    do
    {
        w_u32(slot_address, 0);
        --index;
        slot_address -= 4;
    }
    while (index >= 0);
    return index;
}

sint32 title_clear_nine_slots(uint32 actor_address)
{
    uint32 slot_address;
    sint32 index;

    FUNCTION_MARKER(0x800C767C, "title");
    slot_address = actor_address + 0x15C;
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

uint32 title_set_font_palette(uint32 actor_address, uint32 font_index, uint32 color)
{
    uint32 font_address;

    FUNCTION_MARKER(0x800C63FC, "title");
    font_address = actor_address + font_index * 44u + 0xB20;
    font_set_palette(xport_guest_ref(font_address), 0, color, 0);
    return font_upload_palette(xport_guest_ref(font_address));
}

uint32 title_set_quad_pair_colors(uint32 packet_address, uint32 first_red, uint32 first_green, uint32 first_blue, uint32 second_red, uint32 second_green, uint32 second_blue)
{
    FUNCTION_MARKER(0x800C64C8, "title");
    w_u8(packet_address + 4, first_red);
    w_u8(packet_address + 5, first_green);
    w_u8(packet_address + 6, first_blue);
    w_u8(packet_address + 0x10, first_red);
    w_u8(packet_address + 0x11, first_green);
    w_u8(packet_address + 0x12, first_blue);
    w_u8(packet_address + 0x1C, second_red);
    w_u8(packet_address + 0x1D, second_green);
    w_u8(packet_address + 0x1E, second_blue);
    w_u8(packet_address + 0x28, second_red);
    w_u8(packet_address + 0x29, second_green);
    w_u8(packet_address + 0x2A, second_blue);
    return second_red;
}

/* Native ready-medium replacement retains the title disc-one transition */
uint32 title_update_disc_menu(uint32 actor_address)
{
    uint32 state;
    uint32 pressed;
    uint32 counter;

    state = r_u32(actor_address + 0x2480);
    pressed = r_u16(r_u32(actor_address + 0x0A40) + 2);
    switch (state)
    {
    case 0:
    case 1:
    case 2:
    case 3:
        w_u32(actor_address + 0x2480, 4);
        w_u32(actor_address + 0x2494, 0);
        return 0;
    case 4:
        if (!r_u32(actor_address + 0x24C0) || !(pressed & 0x800))
            return 0;
        w_u32(actor_address + 0x2480, 5);
        diagnostic_print(0x800D6618);
        function_8003483c(0, 63, 32);
        w_u32(actor_address + 0x2494, 0);
        return 0;
    case 5:
    case 6:
    case 7:
    case 8:
        if (load_native_disc_resources(1) != 0)
        {
            diagnostic_print(0x800D6734);
            w_u32(actor_address + 0x2480, 10);
            w_u32(actor_address + 0x248C, 0);
            return 0xFFFFFFFF;
        }
        diagnostic_print(0x800D6720);
        w_u32(actor_address + 0x2480, 9);
        w_u32(0x800AF370, 0);
        return 0;
    case 9:
        w_u32(actor_address + 0x2490, 1);
        w_u32(actor_address + 0x2498, 1);
        diagnostic_print(0x800D674C);
        return 1;
    case 10:
        counter = r_u32(actor_address + 0x248C);
        w_u32(actor_address + 0x248C, counter + 1);
        diagnostic_print(0x800D6758);
        if (r_s32(actor_address + 0x248C) >= 30)
            w_u32(actor_address + 0x2480, 0);
        return 0;
    default:
        return 0;
    }
}
