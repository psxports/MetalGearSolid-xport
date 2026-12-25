#include "abst.h"

uint32 abst_initialize_character_font(uint32 actor_address, uint32 index)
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

    FUNCTION_MARKER(0x800C9FA8, "abst");
    font_address = actor_address + index * 44 + 0x28;
    region_address = actor_address + index * 224;
    x = r_u32(actor_address + 0x8A4);
    y = r_u32(actor_address + 0x8A8);
    rectangle_words[0] = (uint16)x | ((uint32)(uint16)y << 16);
    rectangle_words[1] = 0x00140040;
    value = r_u32(actor_address + 0x8A4);
    w_u16(region_address + 0x27C, value);
    value = r_u32(actor_address + 0x8A8);
    w_u16(region_address + 0x27E, value);
    palette_x = r_u32(actor_address + 0x8AC);
    value = r_u32(actor_address + 0x8A8);
    palette_y = r_u32(actor_address + 0x8B0);
    w_u32(actor_address + 0x8A8, value + 20);
    rectangle_reference = retain_font_rectangle(rectangle_words);
    font_initialize(xport_guest_ref(font_address), rectangle_reference, palette_x, palette_y);
    value = r_u32(actor_address + 0x8AC);
    w_u16(region_address + 0x280, value);
    value = r_u32(actor_address + 0x8B0);
    w_u16(region_address + 0x282, value);
    value = r_u32(actor_address + 0x8B0);
    w_u32(actor_address + 0x8B0, value + 20);
    font_configure(xport_guest_ref(font_address), -1, -1, 0, 6, 2, 0);
    bytes = font_buffer_size(xport_guest_ref(font_address));
    buffer_address = allocate_heap_block(2, bytes);
    font_bind_buffer(xport_guest_ref(font_address), buffer_address);
    color = r_u32(0x800C5ED8 + index * 12);
    font_set_palette(xport_guest_ref(font_address), 0, color, 0);
    result = font_upload_palette(xport_guest_ref(font_address));
    release_font_rectangle(rectangle_reference);
    return result;
}


uint32 abst_initialize_menu_font(uint32 actor_address, uint32 index)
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

    FUNCTION_MARKER(0x800C6DB8, "abst");
    font_address = actor_address + index * 44 + 0x2F4;
    value = r_u32(actor_address + 0x37EC) + 20;
    if ((sint32)value >= 512)
    {
        w_u32(actor_address + 0x37EC, 256);
        w_u32(actor_address + 0x37E8, 704);
        value = r_u32(actor_address + 0x37E8);
        w_u32(actor_address + 0x37F4, 275);
        w_u32(actor_address + 0x37F0, value);
    }
    region_address = actor_address + index * 516;
    x = r_u32(actor_address + 0x37E8);
    y = r_u32(actor_address + 0x37EC);
    rectangle_words[0] = (uint16)x | ((uint32)(uint16)y << 16);
    rectangle_words[1] = 0x00140080;
    value = r_u32(actor_address + 0x37E8);
    w_u16(region_address + 0x97C, value);
    value = r_u32(actor_address + 0x37EC);
    w_u16(region_address + 0x97E, value);
    value = r_u32(actor_address + 0x37E8);
    w_u16(region_address + 0x988, value + 64);
    value = r_u32(actor_address + 0x37EC);
    w_u16(region_address + 0x98A, value);
    palette_x = r_u32(actor_address + 0x37F0);
    value = r_u32(actor_address + 0x37EC);
    palette_y = r_u32(actor_address + 0x37F4);
    w_u32(actor_address + 0x37EC, value + 20);
    rectangle_reference = retain_font_rectangle(rectangle_words);
    font_initialize(xport_guest_ref(font_address), rectangle_reference, palette_x, palette_y);
    value = r_u32(actor_address + 0x37F0);
    w_u16(region_address + 0x980, value);
    value = r_u32(actor_address + 0x37F4);
    w_u16(region_address + 0x982, value);
    value = r_u32(actor_address + 0x37F4);
    w_u32(actor_address + 0x37F4, value + 20);
    font_configure(xport_guest_ref(font_address), -1, -1, 0, 6, 2, 0);
    bytes = font_buffer_size(xport_guest_ref(font_address));
    buffer_address = allocate_heap_block(2, bytes);
    font_bind_buffer(xport_guest_ref(font_address), buffer_address);
    color = r_u32(0x800C59A4 + index * 8);
    font_set_palette(xport_guest_ref(font_address), 0, color, 0);
    return font_upload_palette(xport_guest_ref(font_address));
}

uint32 abst_initialize_demo1_font(uint32 actor_address, uint32 index)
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

    FUNCTION_MARKER(0x800CAFA4, "abst");
    font_address = actor_address + index * 44 + 0x2CC;
    region_address = actor_address + index * 516;
    x = r_u32(actor_address + 0x1D50);
    y = r_u32(actor_address + 0x1D54);
    rectangle_words[0] = (uint16)x | ((uint32)(uint16)y << 16);
    rectangle_words[1] = 0x00140080;
    value = r_u32(actor_address + 0x1D50);
    w_u16(region_address + 0x714, value);
    value = r_u32(actor_address + 0x1D54);
    w_u16(region_address + 0x716, value);
    value = r_u32(actor_address + 0x1D50);
    w_u16(region_address + 0x720, value + 64);
    value = r_u32(actor_address + 0x1D54);
    w_u16(region_address + 0x722, value);
    palette_x = r_u32(actor_address + 0x1D58);
    value = r_u32(actor_address + 0x1D54);
    palette_y = r_u32(actor_address + 0x1D5C);
    w_u32(actor_address + 0x1D54, value + 20);
    rectangle_reference = retain_font_rectangle(rectangle_words);
    font_initialize(xport_guest_ref(font_address), rectangle_reference, palette_x, palette_y);
    value = r_u32(actor_address + 0x1D58);
    w_u16(region_address + 0x718, value);
    value = r_u32(actor_address + 0x1D5C);
    w_u16(region_address + 0x71A, value);
    value = r_u32(actor_address + 0x1D5C);
    w_u32(actor_address + 0x1D5C, value + 20);
    font_configure(xport_guest_ref(font_address), -1, -1, 0, 6, 2, 0);
    bytes = font_buffer_size(xport_guest_ref(font_address));
    buffer_address = allocate_heap_block(2, bytes);
    font_bind_buffer(xport_guest_ref(font_address), buffer_address);
    color = r_u32(0x800C5F3C + index * 8);
    font_set_palette(xport_guest_ref(font_address), 0, color, 0);
    return font_upload_palette(xport_guest_ref(font_address));
}

uint32 abst_initialize_demo2_font(uint32 actor_address, uint32 index)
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

    FUNCTION_MARKER(0x800CDAA4, "abst");
    font_address = actor_address + index * 44 + 0x324;
    value = r_u32(actor_address + 0x381C) + 20;
    if ((sint32)value >= 512)
    {
        w_u32(actor_address + 0x381C, 256);
        w_u32(actor_address + 0x3818, 704);
        value = r_u32(actor_address + 0x3818);
        w_u32(actor_address + 0x3824, 275);
        w_u32(actor_address + 0x3820, value);
    }
    region_address = actor_address + index * 516;
    x = r_u32(actor_address + 0x3818);
    y = r_u32(actor_address + 0x381C);
    rectangle_words[0] = (uint16)x | ((uint32)(uint16)y << 16);
    rectangle_words[1] = 0x00140080;
    value = r_u32(actor_address + 0x3818);
    w_u16(region_address + 0x9AC, value);
    value = r_u32(actor_address + 0x381C);
    w_u16(region_address + 0x9AE, value);
    value = r_u32(actor_address + 0x3818);
    w_u16(region_address + 0x9B8, value + 64);
    value = r_u32(actor_address + 0x381C);
    w_u16(region_address + 0x9BA, value);
    palette_x = r_u32(actor_address + 0x3820);
    value = r_u32(actor_address + 0x381C);
    palette_y = r_u32(actor_address + 0x3824);
    w_u32(actor_address + 0x381C, value + 20);
    rectangle_reference = retain_font_rectangle(rectangle_words);
    font_initialize(xport_guest_ref(font_address), rectangle_reference, palette_x, palette_y);
    value = r_u32(actor_address + 0x3820);
    w_u16(region_address + 0x9B0, value);
    value = r_u32(actor_address + 0x3824);
    w_u16(region_address + 0x9B2, value);
    value = r_u32(actor_address + 0x3824);
    w_u32(actor_address + 0x3824, value + 20);
    font_configure(xport_guest_ref(font_address), -1, -1, 0, 6, 2, 0);
    bytes = font_buffer_size(xport_guest_ref(font_address));
    buffer_address = allocate_heap_block(2, bytes);
    font_bind_buffer(xport_guest_ref(font_address), buffer_address);
    color = r_u32(0x800C6434 + index * 8);
    font_set_palette(xport_guest_ref(font_address), 0, color, 0);
    return font_upload_palette(xport_guest_ref(font_address));
}

#include "psx.h"

uint32 abst_update_demo2_actor(uint32 actor_address)
{
    uint32 frame;
    uint32 input_address;
    uint32 output_address;
    uint32 ordering_address;
    uint32 buttons;
    uint32 state;
    uint32 phase;
    uint32 value;
    uint32 choice;
    uint32 page;
    uint32 index;
    uint32 limit;
    uint32 packet_address;
    uint32 color;
    uint32 red;
    uint32 green;
    uint32 blue;
    uint32 count;
    uint32 expand_text;
    uint32 selection;
    uint32 first;
    uint32 base;
    uint32 x;
    uint32 y;
    uint32 width;
    uint32 height;
    uint32 procedure;
    uint32 shadows;

    FUNCTION_MARKER(0x800CEE24, "abst");
    frame = r_u32(0x800AE0A0);
    input_address = r_u32(actor_address + 0x28);
    output_address = r_u32(actor_address + 0x3864 + (frame << 2));
    buttons = r_u16(input_address + 2);
    w_u32(actor_address + 0x3858, output_address);
    ordering_address = r_u32(0x800B4358 + (frame << 2));
    state = r_u32(actor_address + 0x3830);
    w_u32(actor_address + 0x385C, ordering_address);
    if (state == 0)
    {
        phase = r_u32(actor_address + 0x3828);
        if ((sint32)phase < 10)
        {
            value = (sint32)phase < 5 ? 90 : 90 - ((phase - 4) << 3);
            set_ui_text_position(90, value, 16);
            set_ui_text_color(192, 192, 192);
            draw_ui_text(0x800D1EC0, NULL, 0);
            draw_filled_panel(actor_address + 0x3858, 92, 85, 130, 15);
            goto increment_timer;
        }
        set_ui_text_position(90, 50, 16);
        set_ui_text_color(86, 137, 116);
        draw_ui_text(0x800D1EC0, NULL, 0);
        set_ui_text_position(100, 105, 16);
        if (phase == 10 || (sint32)phase < 14)
        {
            set_ui_text_color(192, 192, 192);
            draw_ui_text(0x800D1ED4, NULL, 0);
            set_ui_text_position(200, 105, 16);
            set_ui_text_color(46, 72, 61);
            draw_ui_text(0x800D1ED8, NULL, 0);
            if (phase == 10)
            {
                draw_filled_panel(actor_address + 0x3858, 92, 85, 130, 15);
            }
            else
            {
                value = r_u32(actor_address + 0x3828) - 10;
                draw_filled_panel(actor_address + 0x3858, 92, value * 5 + 85, 130 - value * 30, 15);
            }
            goto increment_timer;
        }
        if (r_u32(actor_address + 0x3834))
        {
            set_ui_text_color(46, 72, 61);
        }
        else
        {
            set_ui_text_color(192, 192, 192);
        }
        draw_ui_text(0x800D1ED4, NULL, 0);
        set_ui_text_position(200, 105, 16);
        if (r_u32(actor_address + 0x3834) == 1)
        {
            set_ui_text_color(192, 192, 192);
        }
        else
        {
            set_ui_text_color(46, 72, 61);
        }
        draw_ui_text(0x800D1ED8, NULL, 0);
        choice = r_u32(actor_address + 0x3834);
        draw_filled_panel(actor_address + 0x3858, choice ? 188 : 92, 100, 40, 15);
        if (buttons & 0x820)
        {
            if (!r_u32(actor_address + 0x3834))
            {
                function_8003483c(0, 63, 32);
                w_u32(actor_address + 0x3830, 1);
                for (index = 0; index < 8; ++index)
                {
                    w_u32(actor_address + 0x2F8 - index * 4, 256);
                }
                w_u32(actor_address + 0x2EC, 0);
                w_u32(actor_address + 0x3828, 0);
                for (index = 0; index < 4; ++index)
                {
                    packet_address = actor_address + 0x88 + index * 40;
                    w_u8(packet_address, 86);
                    w_u8(packet_address + 1, 137);
                    w_u8(packet_address + 2, 116);
                }
                set_font_array_324_palette(actor_address, 0, 0);
                for (index = 0; index < 9; ++index)
                {
                    w_u32(actor_address + 0x31C - index * 4, 512);
                }
                abst_initialize_demo2_frame_geometry(actor_address, 30, 86, 16, 14, 255, 1);
                for (index = 0; index < 9; ++index)
                {
                    packet_address = actor_address + 0x178 + index * 40;
                    w_u8(packet_address, 0);
                    w_u8(packet_address + 1, 0);
                    w_u8(packet_address + 2, 0);
                }
            }
            else
            {
                goto cancel_prompt;
            }
        }
        else if (buttons & 0x40)
        {
            goto cancel_prompt;
        }
        else if (buttons & 0xF000)
        {
            function_8003483c(0, 63, 31);
            choice = r_u32(actor_address + 0x3834);
            w_u32(actor_address + 0x3834, choice ? 0 : 1);
        }
        w_u32(actor_address + 0x786C, 1);
        goto increment_timer;
    }
    if (state == 1)
    {
        phase = r_u32(actor_address + 0x3828);
        if ((sint32)phase >= 145)
        {
            w_u32(actor_address + 0x3830, 2);
            w_u32(actor_address + 0x786C, 1);
            w_u32(actor_address + 0x7874, 2);
            goto draw_counter;
        }
        expand_text = (sint32)phase >= 81;
        if ((sint32)phase >= 137)
        {
            value = phase - 136;
            color = (uint32)((sint32)(value * 255) / 8);
            for (index = 0; index < 9; ++index)
            {
                packet_address = actor_address + 0x178 + index * 40;
                w_u8(packet_address, color);
                w_u8(packet_address + 1, color);
                w_u8(packet_address + 2, color);
            }
        }
        if ((sint32)phase < 65)
        {
            red = (uint32)((sint32)(phase * 86) / 64);
            green = (uint32)((sint32)(phase * 137) / 64);
            blue = (uint32)((sint32)(phase * 116) / 64);
            count = 2;
        }
        else
        {
            red = 86;
            green = 137;
            blue = 116;
            count = 8;
        }
        for (index = 0; index < count; ++index)
        {
            packet_address = actor_address + 0x38 + index * 40;
            w_u8(packet_address, red);
            w_u8(packet_address + 1, green);
            w_u8(packet_address + 2, blue);
        }
        color = 0;
        if (expand_text)
        {
            phase = r_u32(actor_address + 0x3828) - 80;
            value = (uint32)((sint32)(phase * 25) / 64);
            color = (value << 10) | (value << 5) | value;
        }
        for (index = 1; index < 8; ++index)
        {
            set_font_array_324_palette(actor_address, index, color);
        }
        if (expand_text)
        {
            phase = r_u32(actor_address + 0x3828) + 1;
            w_u32(actor_address + 0x3828, phase);
            w_u32(actor_address + 0x786C, (sint32)phase >= 89);
            goto submit_packets;
        }
        goto increment_timer;
    }
    if (state == 2)
    {
        selection = r_u32(actor_address + 0x7874);
        if (selection == 1 || selection == 2)
        {
            if (buttons & 0x2000)
            {
                w_u32(actor_address + 0x7874, 3);
                abst_initialize_demo2_frame_geometry(actor_address, 66, 87, 78, 12, 255, 1);
                function_8003483c(0, 63, 31);
                goto draw_counter;
            }
            if (buttons & 0x8000)
            {
                w_u32(actor_address + 0x7874, 0);
                abst_initialize_demo2_frame_geometry(actor_address, -137, 87, 78, 12, 255, 1);
                function_8003483c(0, 63, 31);
                goto draw_counter;
            }
            if (buttons & (selection == 1 ? 0x24 : 0x28))
            {
                if (selection == 1)
                {
                    goto begin_previous_page;
                }
                w_u32(actor_address + 0x3830, 4);
                w_u32(actor_address + 0x7874, 3);
                function_8003483c(0, 63, 176);
                x = 66;
                y = 87;
                width = 78;
                height = 12;
                goto begin_next_page;
            }
            if (buttons & 0x100)
            {
                goto toggle_text;
            }
            if (buttons & 0x40)
            {
                goto restore_exit_selection;
            }
            goto draw_counter;
        }
        if (selection != 0 && selection != 3)
        {
            goto draw_counter;
        }
        if (buttons & (selection == 0 ? 0x2000 : 0x8000))
        {
            page = r_u32(actor_address + 0x7878);
            if (page == 1)
            {
                w_u32(actor_address + 0x7874, 2);
                x = 30;
            }
            else
            {
                w_u32(actor_address + 0x7874, 1);
                x = (uint32)-46;
            }
            abst_initialize_demo2_frame_geometry(actor_address, x, 86, 16, 14, 255, 1);
            function_8003483c(0, 63, 31);
            goto draw_counter;
        }
        if (buttons & 4)
        {
            if (r_u32(actor_address + 0x7878) != 1)
            {
                goto begin_previous_page;
            }
            goto draw_counter;
        }
        if (buttons & 8)
        {
            if (r_u32(actor_address + 0x7878) != 2)
            {
                w_u32(actor_address + 0x3830, 4);
                w_u32(actor_address + 0x7874, 1);
                function_8003483c(0, 63, 176);
                x = (uint32)-46;
                y = 86;
                width = 16;
                height = 14;
                goto begin_next_page;
            }
            goto draw_counter;
        }
        if (buttons & 0x100)
        {
            goto toggle_text;
        }
        if (buttons & 0x20)
        {
            function_8003483c(0, 63, 32);
            w_u32(actor_address + 0x3830, 3);
            w_u32(actor_address + 0x3828, 0);
            goto draw_counter;
        }
        if (buttons & 0x40)
        {
            if (selection == 0)
            {
                goto restore_exit_selection;
            }
            function_8003483c(0, 63, 33);
            w_u32(actor_address + 0x3830, 3);
            w_u32(actor_address + 0x3828, 0);
        }
        goto draw_counter;
    }
    if (state == 3)
    {
        phase = r_u32(actor_address + 0x3828);
        if ((sint32)phase >= 97)
        {
            selection = r_u32(actor_address + 0x7874);
            procedure = r_u32(actor_address + (selection == 3 ? 0x20 : 0x24));
            gcl_exec_procedure(procedure, 0, 0);
            request_actor_destruction(actor_address);
            goto submit_packets;
        }
        if ((sint32)phase < 9)
        {
            color = 255 - (uint32)((sint32)(phase * 255) / 8);
            for (index = 0; index < 9; ++index)
            {
                packet_address = actor_address + 0x178 + index * 40;
                w_u8(packet_address, color);
                w_u8(packet_address + 1, color);
                w_u8(packet_address + 2, color);
            }
            abst_draw_demo2_page_counter(actor_address);
        }
        phase = r_u32(actor_address + 0x3828);
        red = 86 - (uint32)((sint32)(phase * 86) / 96);
        green = 137 - (uint32)((sint32)(phase * 137) / 96);
        blue = 116 - (uint32)((sint32)(phase * 116) / 96);
        for (index = 0; index < 8; ++index)
        {
            packet_address = actor_address + 0x38 + index * 40;
            w_u8(packet_address, red);
            w_u8(packet_address + 1, green);
            w_u8(packet_address + 2, blue);
        }
        phase = r_u32(actor_address + 0x3828);
        page = r_u32(actor_address + 0x7878);
        base = (page - 1) * 7;
        first = base + 1;
        value = 25 - (uint32)((sint32)(phase * 25) / 96);
        color = (value << 10) | (value << 5) | value;
        limit = base + 8;
        for (index = first; (sint32)index < (sint32)limit; ++index)
        {
            set_font_array_324_palette(actor_address, index, color);
        }
        if (r_u32(actor_address + 0x7870) == 1)
        {
            limit = base + 8;
            for (index = first; (sint32)index < (sint32)limit; ++index)
            {
                set_font_array_324_palette(actor_address, index, 0);
            }
        }
        goto increment_timer;
    }
    if (state == 4 || state == 5)
    {
        phase = r_u32(actor_address + 0x3828);
        if ((sint32)phase < 9)
        {
            value = phase * 40;
            w_u32(actor_address + 0x787C, state == 4 ? 0 - value : value);
        }
        else if (phase == 9)
        {
            page = r_u32(actor_address + 0x7878);
            base = (page - 1) * 7;
            limit = base + 8;
            for (index = base + 1; (sint32)index < (sint32)limit; ++index)
            {
                set_font_array_324_palette(actor_address, index, 0);
            }
            index = state == 4 ? base + 8 : base - 6;
            limit = state == 4 ? base + 15 : base + 1;
            while ((sint32)index < (sint32)limit)
            {
                set_font_array_324_palette(actor_address, index, 0x6739);
                ++index;
            }
        }
        else if ((sint32)phase < 18)
        {
            value = (17 - phase) * 40;
            w_u32(actor_address + 0x787C, state == 4 ? value : 0 - value);
        }
        else
        {
            page = r_u32(actor_address + 0x7878);
            w_u32(actor_address + 0x3830, 2);
            w_u32(actor_address + 0x7870, 0);
            w_u32(actor_address + 0x7878, state == 4 ? page + 1 : page - 1);
        }
        value = r_u32(actor_address + 0x3828) + 1;
        w_u32(actor_address + 0x3828, value);
        goto draw_counter;
    }
    goto submit_packets;

toggle_text:
    page = r_u32(actor_address + 0x7878);
    value = r_u32(actor_address + 0x7870);
    base = (page - 1) * 7;
    first = base + 1;
    limit = base + 8;
    w_u32(actor_address + 0x7870, value ? 0 : 1);
    color = value ? 0x6739 : 0;
    for (index = first; (sint32)index < (sint32)limit; ++index)
    {
        set_font_array_324_palette(actor_address, index, color);
    }
    goto draw_counter;

begin_previous_page:
    w_u32(actor_address + 0x3830, 5);
    w_u32(actor_address + 0x7874, 2);
    function_8003483c(0, 63, 176);
    w_u32(actor_address + 0x3828, 0);
    abst_initialize_demo2_frame_geometry(actor_address, 30, 86, 16, 14, 255, 1);
    w_u32(actor_address + 0x2EC, 0);
    w_u32(actor_address + 0x2F0, 256);
    goto draw_counter;

begin_next_page:
    w_u32(actor_address + 0x3828, 0);
    abst_initialize_demo2_frame_geometry(actor_address, x, y, width, height, 255, 1);
    w_u32(actor_address + 0x2EC, 256);
    w_u32(actor_address + 0x2F0, 0);
    goto draw_counter;

restore_exit_selection:
    function_8003483c(0, 63, 33);
    w_u32(actor_address + 0x3830, 3);
    w_u32(actor_address + 0x7874, 3);
    w_u32(actor_address + 0x3828, 0);
    abst_initialize_demo2_frame_geometry(actor_address, 66, 87, 78, 12, 255, 1);
    goto draw_counter;

cancel_prompt:
    function_8003483c(0, 63, 33);
    procedure = r_u32(actor_address + 0x20);
    gcl_exec_procedure(procedure, 0, 0);
    request_actor_destruction(actor_address);
    w_u32(actor_address + 0x786C, 1);

increment_timer:
    value = r_u32(actor_address + 0x3828) + 1;
    w_u32(actor_address + 0x3828, value);
    goto submit_packets;

draw_counter:
    abst_draw_demo2_page_counter(actor_address);

submit_packets:
    frame = r_u32(0x800AE0A0);
    shadows = r_u32(actor_address + 0x786C);
    ordering_address = r_u32(0x800B4358 + (frame << 2));
    abst_draw_demo2_menu(actor_address, ordering_address, shadows);
    return abst_copy_demo2_menu_packets(actor_address);
}


uint32 abst_update_actor(uint32 actor_address)
{
    uint32 frame;
    uint32 input_address;
    uint32 output_address;
    uint32 ordering_address;
    uint32 buttons;
    uint32 state;
    uint32 phase;
    uint32 value;
    uint32 choice;
    uint32 page;
    uint32 index;
    uint32 limit;
    uint32 packet_address;
    uint32 color;
    uint32 red;
    uint32 green;
    uint32 blue;
    uint32 count;
    uint32 expand_text;
    uint32 selection;
    uint32 first;
    uint32 base;
    uint32 x;
    uint32 y;
    uint32 width;
    uint32 height;
    uint32 procedure;
    uint32 shadows;

    FUNCTION_MARKER(0x800C8138, "abst");
    frame = r_u32(0x800AE0A0);
    input_address = r_u32(actor_address + 0x24);
    output_address = r_u32(actor_address + 0x3834 + (frame << 2));
    buttons = r_u16(input_address + 2);
    w_u32(actor_address + 0x3828, output_address);
    ordering_address = r_u32(0x800B4358 + (frame << 2));
    state = r_u32(actor_address + 0x3800);
    w_u32(actor_address + 0x382C, ordering_address);
    if (state == 0)
    {
        phase = r_u32(actor_address + 0x37F8);
        if ((sint32)phase < 10)
        {
            value = (sint32)phase < 5 ? 90 : 90 - ((phase - 4) << 3);
            set_ui_text_position(90, value, 16);
            set_ui_text_color(192, 192, 192);
            draw_ui_text(0x800D19EC, NULL, 0);
            draw_filled_panel(actor_address + 0x3828, 92, 85, 130, 15);
            goto increment_timer;
        }
        set_ui_text_position(90, 50, 16);
        set_ui_text_color(86, 137, 116);
        draw_ui_text(0x800D19EC, NULL, 0);
        set_ui_text_position(100, 105, 16);
        if (phase == 10 || (sint32)phase < 14)
        {
            set_ui_text_color(192, 192, 192);
            draw_ui_text(0x800D1A00, NULL, 0);
            set_ui_text_position(200, 105, 16);
            set_ui_text_color(46, 72, 61);
            draw_ui_text(0x800D1A04, NULL, 0);
            if (phase == 10)
            {
                draw_filled_panel(actor_address + 0x3828, 92, 85, 130, 15);
            }
            else
            {
                value = r_u32(actor_address + 0x37F8) - 10;
                draw_filled_panel(actor_address + 0x3828, 92, value * 5 + 85, 130 - value * 30, 15);
            }
            goto increment_timer;
        }
        if (r_u32(actor_address + 0x3804))
        {
            set_ui_text_color(46, 72, 61);
        }
        else
        {
            set_ui_text_color(192, 192, 192);
        }
        draw_ui_text(0x800D1A00, NULL, 0);
        set_ui_text_position(200, 105, 16);
        if (r_u32(actor_address + 0x3804) == 1)
        {
            set_ui_text_color(192, 192, 192);
        }
        else
        {
            set_ui_text_color(46, 72, 61);
        }
        draw_ui_text(0x800D1A04, NULL, 0);
        choice = r_u32(actor_address + 0x3804);
        draw_filled_panel(actor_address + 0x3828, choice ? 188 : 92, 100, 40, 15);
        if (buttons & 0x820)
        {
            if (!r_u32(actor_address + 0x3804))
            {
                function_8003483c(0, 63, 32);
                w_u32(actor_address + 0x3800, 1);
                for (index = 0; index < 7; ++index)
                {
                    w_u32(actor_address + 0x2C8 - index * 4, 256);
                }
                w_u32(actor_address + 0x2C0, 0);
                w_u32(actor_address + 0x37F8, 0);
                for (index = 0; index < 4; ++index)
                {
                    packet_address = actor_address + 0x84 + index * 40;
                    w_u8(packet_address, 86);
                    w_u8(packet_address + 1, 137);
                    w_u8(packet_address + 2, 116);
                }
                abst_set_font_palette(actor_address, 0, 0);
                for (index = 0; index < 9; ++index)
                {
                    w_u32(actor_address + 0x2EC - index * 4, 512);
                }
                abst_initialize_frame_geometry(actor_address, 30, 86, 16, 14, 255, 1);
                for (index = 0; index < 9; ++index)
                {
                    packet_address = actor_address + 0x14C + index * 40;
                    w_u8(packet_address, 0);
                    w_u8(packet_address + 1, 0);
                    w_u8(packet_address + 2, 0);
                }
            }
            else
            {
                goto cancel_prompt;
            }
        }
        else if (buttons & 0x40)
        {
            goto cancel_prompt;
        }
        else if (buttons & 0xF000)
        {
            function_8003483c(0, 63, 31);
            choice = r_u32(actor_address + 0x3804);
            w_u32(actor_address + 0x3804, choice ? 0 : 1);
        }
        w_u32(actor_address + 0x783C, 1);
        goto increment_timer;
    }
    if (state == 1)
    {
        phase = r_u32(actor_address + 0x37F8);
        if ((sint32)phase >= 145)
        {
            w_u32(actor_address + 0x3800, 2);
            w_u32(actor_address + 0x783C, 1);
            w_u32(actor_address + 0x7844, 1);
            goto draw_counter;
        }
        expand_text = (sint32)phase >= 81;
        if ((sint32)phase >= 137)
        {
            value = phase - 136;
            color = (uint32)((sint32)(value * 255) / 8);
            for (index = 0; index < 9; ++index)
            {
                packet_address = actor_address + 0x14C + index * 40;
                w_u8(packet_address, color);
                w_u8(packet_address + 1, color);
                w_u8(packet_address + 2, color);
            }
        }
        if ((sint32)phase < 65)
        {
            red = (uint32)((sint32)(phase * 86) / 64);
            green = (uint32)((sint32)(phase * 137) / 64);
            blue = (uint32)((sint32)(phase * 116) / 64);
            count = 2;
        }
        else
        {
            red = 86;
            green = 137;
            blue = 116;
            count = 7;
        }
        for (index = 0; index < count; ++index)
        {
            packet_address = actor_address + 0x34 + index * 40;
            w_u8(packet_address, red);
            w_u8(packet_address + 1, green);
            w_u8(packet_address + 2, blue);
        }
        color = 0;
        if (expand_text)
        {
            phase = r_u32(actor_address + 0x37F8) - 80;
            value = (uint32)((sint32)(phase * 25) / 64);
            color = (value << 10) | (value << 5) | value;
        }
        for (index = 1; index < 8; ++index)
        {
            abst_set_font_palette(actor_address, index, color);
        }
        if (expand_text)
        {
            phase = r_u32(actor_address + 0x37F8) + 1;
            w_u32(actor_address + 0x37F8, phase);
            w_u32(actor_address + 0x783C, (sint32)phase >= 89);
            goto submit_packets;
        }
        goto increment_timer;
    }
    if (state == 2)
    {
        selection = r_u32(actor_address + 0x7844);
        if (selection == 0 || selection == 1)
        {
            if (buttons & 0x2000)
            {
                w_u32(actor_address + 0x7844, 2);
                abst_initialize_frame_geometry(actor_address, 90, 87, 54, 12, 255, 1);
                function_8003483c(0, 63, 31);
                goto draw_counter;
            }
            if (buttons & (selection ? 0x28 : 0x24))
            {
                if (selection)
                {
                    w_u32(actor_address + 0x3800, 4);
                    w_u32(actor_address + 0x7844, 2);
                    function_8003483c(0, 63, 176);
                    x = 90;
                    y = 87;
                    width = 54;
                    height = 12;
                    goto begin_next_page;
                }
                goto begin_previous_page;
            }
            if (buttons & 0x100)
            {
                goto toggle_text;
            }
            if (buttons & 0x40)
            {
                goto leave_menu;
            }
            goto draw_counter;
        }
        if (selection != 2)
        {
            goto draw_counter;
        }
        if (buttons & 0x8000)
        {
            page = r_u32(actor_address + 0x7848);
            if (page == 1)
            {
                w_u32(actor_address + 0x7844, 1);
                x = 30;
            }
            else
            {
                w_u32(actor_address + 0x7844, 0);
                x = (uint32)-46;
            }
            abst_initialize_frame_geometry(actor_address, x, 86, 16, 14, 255, 1);
            function_8003483c(0, 63, 31);
            goto draw_counter;
        }
        if (buttons & 4)
        {
            if (r_u32(actor_address + 0x7848) != 1)
            {
                goto begin_previous_page;
            }
            goto draw_counter;
        }
        if (buttons & 8)
        {
            if (r_u32(actor_address + 0x7848) != 2)
            {
                w_u32(actor_address + 0x3800, 4);
                w_u32(actor_address + 0x7844, 0);
                function_8003483c(0, 63, 176);
                x = (uint32)-46;
                y = 86;
                width = 16;
                height = 14;
                goto begin_next_page;
            }
            goto draw_counter;
        }
        if (buttons & 0x100)
        {
            goto toggle_text;
        }
        if (buttons & 0x60)
        {
            goto leave_menu;
        }
        goto draw_counter;
    }
    if (state == 3)
    {
        phase = r_u32(actor_address + 0x37F8);
        if ((sint32)phase >= 97)
        {
            procedure = r_u32(actor_address + 0x20);
            gcl_exec_procedure(procedure, 0, 0);
            request_actor_destruction(actor_address);
            goto submit_packets;
        }
        if ((sint32)phase < 9)
        {
            color = 255 - (uint32)((sint32)(phase * 255) / 8);
            for (index = 0; index < 9; ++index)
            {
                packet_address = actor_address + 0x14C + index * 40;
                w_u8(packet_address, color);
                w_u8(packet_address + 1, color);
                w_u8(packet_address + 2, color);
            }
            abst_draw_page_counter(actor_address);
        }
        phase = r_u32(actor_address + 0x37F8);
        red = 86 - (uint32)((sint32)(phase * 86) / 96);
        green = 137 - (uint32)((sint32)(phase * 137) / 96);
        blue = 116 - (uint32)((sint32)(phase * 116) / 96);
        for (index = 0; index < 7; ++index)
        {
            packet_address = actor_address + 0x34 + index * 40;
            w_u8(packet_address, red);
            w_u8(packet_address + 1, green);
            w_u8(packet_address + 2, blue);
        }
        phase = r_u32(actor_address + 0x37F8);
        page = r_u32(actor_address + 0x7848);
        base = (page - 1) * 7;
        first = base + 1;
        value = 25 - (uint32)((sint32)(phase * 25) / 96);
        color = (value << 10) | (value << 5) | value;
        limit = base + 8;
        for (index = first; (sint32)index < (sint32)limit; ++index)
        {
            abst_set_font_palette(actor_address, index, color);
        }
        if (r_u32(actor_address + 0x7840) == 1)
        {
            limit = base + 8;
            for (index = first; (sint32)index < (sint32)limit; ++index)
            {
                abst_set_font_palette(actor_address, index, 0);
            }
        }
        goto increment_timer;
    }
    if (state == 4 || state == 5)
    {
        phase = r_u32(actor_address + 0x37F8);
        if ((sint32)phase < 9)
        {
            value = phase * 40;
            w_u32(actor_address + 0x784C, state == 4 ? 0 - value : value);
        }
        else if (phase == 9)
        {
            page = r_u32(actor_address + 0x7848);
            base = (page - 1) * 7;
            limit = base + 8;
            for (index = base + 1; (sint32)index < (sint32)limit; ++index)
            {
                abst_set_font_palette(actor_address, index, 0);
            }
            index = state == 4 ? base + 8 : base - 6;
            limit = state == 4 ? base + 15 : base + 1;
            while ((sint32)index < (sint32)limit)
            {
                abst_set_font_palette(actor_address, index, 0x6739);
                ++index;
            }
        }
        else if ((sint32)phase < 18)
        {
            value = (17 - phase) * 40;
            w_u32(actor_address + 0x784C, state == 4 ? value : 0 - value);
        }
        else
        {
            page = r_u32(actor_address + 0x7848);
            w_u32(actor_address + 0x3800, 2);
            w_u32(actor_address + 0x7840, 0);
            w_u32(actor_address + 0x7848, state == 4 ? page + 1 : page - 1);
        }
        value = r_u32(actor_address + 0x37F8) + 1;
        w_u32(actor_address + 0x37F8, value);
        goto draw_counter;
    }
    goto submit_packets;

toggle_text:
    page = r_u32(actor_address + 0x7848);
    value = r_u32(actor_address + 0x7840);
    base = (page - 1) * 7;
    first = base + 1;
    limit = base + 8;
    w_u32(actor_address + 0x7840, value ? 0 : 1);
    color = value ? 0x6739 : 0;
    for (index = first; (sint32)index < (sint32)limit; ++index)
    {
        abst_set_font_palette(actor_address, index, color);
    }
    goto draw_counter;

begin_previous_page:
    w_u32(actor_address + 0x3800, 5);
    w_u32(actor_address + 0x7844, 1);
    function_8003483c(0, 63, 176);
    w_u32(actor_address + 0x37F8, 0);
    abst_initialize_frame_geometry(actor_address, 30, 86, 16, 14, 255, 1);
    w_u32(actor_address + 0x2C0, 0);
    w_u32(actor_address + 0x2C4, 256);
    goto draw_counter;

begin_next_page:
    w_u32(actor_address + 0x37F8, 0);
    abst_initialize_frame_geometry(actor_address, x, y, width, height, 255, 1);
    w_u32(actor_address + 0x2C0, 256);
    w_u32(actor_address + 0x2C4, 0);
    goto draw_counter;

leave_menu:
    function_8003483c(0, 63, 33);
    w_u32(actor_address + 0x3800, 3);
    w_u32(actor_address + 0x37F8, 0);
    goto draw_counter;

cancel_prompt:
    function_8003483c(0, 63, 33);
    procedure = r_u32(actor_address + 0x20);
    gcl_exec_procedure(procedure, 0, 0);
    request_actor_destruction(actor_address);
    w_u32(actor_address + 0x783C, 1);

increment_timer:
    value = r_u32(actor_address + 0x37F8) + 1;
    w_u32(actor_address + 0x37F8, value);
    goto submit_packets;

draw_counter:
    abst_draw_page_counter(actor_address);

submit_packets:
    frame = r_u32(0x800AE0A0);
    shadows = r_u32(actor_address + 0x783C);
    ordering_address = r_u32(0x800B4358 + (frame << 2));
    abst_draw_menu(actor_address, ordering_address, shadows);
    return abst_copy_menu_packets(actor_address);
}


uint32 abst_update_demo1_actor(uint32 actor_address)
{
    uint32 frame;
    uint32 input_address;
    uint32 output_address;
    uint32 ordering_address;
    uint32 buttons;
    uint32 state;
    uint32 phase;
    uint32 value;
    uint32 choice;
    uint32 page;
    uint32 index;
    uint32 limit;
    uint32 packet_address;
    uint32 color;
    uint32 red;
    uint32 green;
    uint32 blue;
    uint32 count;
    uint32 expand_text;
    uint32 procedure;
    uint32 shadows;

    FUNCTION_MARKER(0x800CC090, "abst");
    frame = r_u32(0x800AE0A0);
    input_address = r_u32(actor_address + 0x28);
    output_address = r_u32(actor_address + 0x1D9C + (frame << 2));
    buttons = r_u16(input_address + 2);
    w_u32(actor_address + 0x1D90, output_address);
    ordering_address = r_u32(0x800B4358 + (frame << 2));
    state = r_u32(actor_address + 0x1D68);
    w_u32(actor_address + 0x1D94, ordering_address);
    if (state == 0)
    {
        phase = r_u32(actor_address + 0x1D60);
        if ((sint32)phase < 10)
        {
            value = (sint32)phase < 5 ? 90 : 90 - ((phase - 4) << 3);
            set_ui_text_position(90, value, 16);
            set_ui_text_color(192, 192, 192);
            draw_ui_text(0x800D1DCC, NULL, 0);
            draw_filled_panel(actor_address + 0x1D90, 92, 85, 130, 15);
            goto increment_timer;
        }
        set_ui_text_position(90, 50, 16);
        set_ui_text_color(86, 137, 116);
        draw_ui_text(0x800D1DCC, NULL, 0);
        set_ui_text_position(100, 105, 16);
        if (phase == 10 || (sint32)phase < 14)
        {
            set_ui_text_color(192, 192, 192);
            draw_ui_text(0x800D1DE0, NULL, 0);
            set_ui_text_position(200, 105, 16);
            set_ui_text_color(46, 72, 61);
            draw_ui_text(0x800D1DE4, NULL, 0);
            if (phase == 10)
            {
                draw_filled_panel(actor_address + 0x1D90, 92, 85, 130, 15);
            }
            else
            {
                value = r_u32(actor_address + 0x1D60) - 10;
                draw_filled_panel(actor_address + 0x1D90, 92, value * 5 + 85, 130 - value * 30, 15);
            }
            goto increment_timer;
        }
        if (r_u32(actor_address + 0x1D6C))
        {
            set_ui_text_color(46, 72, 61);
        }
        else
        {
            set_ui_text_color(192, 192, 192);
        }
        draw_ui_text(0x800D1DE0, NULL, 0);
        set_ui_text_position(200, 105, 16);
        if (r_u32(actor_address + 0x1D6C) == 1)
        {
            set_ui_text_color(192, 192, 192);
        }
        else
        {
            set_ui_text_color(46, 72, 61);
        }
        draw_ui_text(0x800D1DE4, NULL, 0);
        choice = r_u32(actor_address + 0x1D6C);
        draw_filled_panel(actor_address + 0x1D90, choice ? 188 : 92, 100, 40, 15);
        if (buttons & 0x820)
        {
            if (!r_u32(actor_address + 0x1D6C))
            {
                function_8003483c(0, 63, 32);
                w_u32(actor_address + 0x1D68, 1);
                for (index = 0; index < 6; ++index)
                {
                    w_u32(actor_address + 0x2A0 - index * 4, 256);
                }
                w_u32(actor_address + 0x1D60, 0);
                for (index = 0; index < 4; ++index)
                {
                    packet_address = actor_address + 0x88 + index * 40;
                    w_u8(packet_address, 86);
                    w_u8(packet_address + 1, 137);
                    w_u8(packet_address + 2, 116);
                }
                abst_set_secondary_font_palette(actor_address, 0, 0);
                for (index = 0; index < 9; ++index)
                {
                    w_u32(actor_address + 0x2C4 - index * 4, 512);
                }
                for (index = 0; index < 9; ++index)
                {
                    packet_address = actor_address + 0x128 + index * 40;
                    w_u8(packet_address, 0);
                    w_u8(packet_address + 1, 0);
                    w_u8(packet_address + 2, 0);
                }
            }
            else
            {
                goto cancel_prompt;
            }
        }
        else if (buttons & 0x40)
        {
            goto cancel_prompt;
        }
        else if (buttons & 0xF000)
        {
            function_8003483c(0, 63, 31);
            choice = r_u32(actor_address + 0x1D6C);
            w_u32(actor_address + 0x1D6C, choice ? 0 : 1);
        }
        w_u32(actor_address + 0x5DA4, 1);
        goto increment_timer;
    }
    if (state == 1)
    {
        phase = r_u32(actor_address + 0x1D60);
        if ((sint32)phase >= 145)
        {
            w_u32(actor_address + 0x1D68, 2);
            w_u32(actor_address + 0x5DA4, 1);
            w_u32(actor_address + 0x5DAC, 0);
            goto submit_packets;
        }
        expand_text = (sint32)phase >= 81;
        if ((sint32)phase < 9)
        {
            color = (uint32)((sint32)(phase * 255) / 8);
            for (index = 0; index < 9; ++index)
            {
                packet_address = actor_address + 0x128 + index * 40;
                w_u8(packet_address, color);
                w_u8(packet_address + 1, color);
                w_u8(packet_address + 2, color);
            }
            phase = r_u32(actor_address + 0x1D60);
            red = (uint32)((sint32)(phase * 86) / 64);
            green = (uint32)((sint32)(phase * 137) / 64);
            blue = (uint32)((sint32)(phase * 116) / 64);
            count = 2;
        }
        else if ((sint32)phase < 65)
        {
            red = (uint32)((sint32)(phase * 86) / 64);
            green = (uint32)((sint32)(phase * 137) / 64);
            blue = (uint32)((sint32)(phase * 116) / 64);
            count = 2;
        }
        else
        {
            red = 86;
            green = 137;
            blue = 116;
            count = 6;
        }
        for (index = 0; index < count; ++index)
        {
            packet_address = actor_address + 0x38 + index * 40;
            w_u8(packet_address, red);
            w_u8(packet_address + 1, green);
            w_u8(packet_address + 2, blue);
        }
        color = 0;
        if (expand_text)
        {
            phase = r_u32(actor_address + 0x1D60) - 80;
            value = (uint32)((sint32)(phase * 25) / 64);
            color = (value << 10) | (value << 5) | value;
        }
        limit = r_u32(actor_address + 0x2C8) + 1;
        index = 1;
        while ((sint32)index < (sint32)limit)
        {
            abst_set_secondary_font_palette(actor_address, index, color);
            limit = r_u32(actor_address + 0x2C8) + 1;
            ++index;
        }
        if (expand_text)
        {
            phase = r_u32(actor_address + 0x1D60) + 1;
            w_u32(actor_address + 0x1D60, phase);
            w_u32(actor_address + 0x5DA4, (sint32)phase >= 89);
            goto submit_packets;
        }
        goto increment_timer;
    }
    if (state == 2)
    {
        page = r_u32(actor_address + 0x5DAC);
        if (page > 1)
        {
            goto submit_packets;
        }
        if (buttons & 0x100)
        {
            value = r_u32(actor_address + 0x5DA8);
            index = 1;
            limit = r_u32(actor_address + 0x2C8) + 1;
            w_u32(actor_address + 0x5DA8, value ? 0 : 1);
            color = value ? 0x6739 : 0;
            while ((sint32)index < (sint32)limit)
            {
                abst_set_secondary_font_palette(actor_address, index, color);
                limit = r_u32(actor_address + 0x2C8) + 1;
                ++index;
            }
            goto submit_packets;
        }
        if (!page && (buttons & 0x8000))
        {
            function_8003483c(0, 63, 31);
            w_u32(actor_address + 0x5DAC, 1);
            abst_initialize_demo1_frame_geometry(actor_address, -119, 87, 78, 12, 255, 1);
            goto submit_packets;
        }
        if (page && (buttons & 0x2000))
        {
            function_8003483c(0, 63, 31);
            w_u32(actor_address + 0x5DAC, 0);
            abst_initialize_demo1_frame_geometry(actor_address, 41, 87, 78, 12, 255, 1);
            goto submit_packets;
        }
        if (buttons & 0x20)
        {
            function_8003483c(0, 63, 32);
            w_u32(actor_address + 0x1D68, 3);
            w_u32(actor_address + 0x1D60, 0);
            goto submit_packets;
        }
        if (buttons & 0x40)
        {
            function_8003483c(0, 63, 33);
            w_u32(actor_address + 0x1D68, 3);
            if (page)
            {
                w_u32(actor_address + 0x5DAC, 0);
                w_u32(actor_address + 0x1D60, 0);
                abst_initialize_demo1_frame_geometry(actor_address, 41, 87, 78, 12, 255, 1);
            }
            else
            {
                w_u32(actor_address + 0x1D60, 0);
            }
        }
        goto submit_packets;
    }
    if (state == 3)
    {
        phase = r_u32(actor_address + 0x1D60);
        if ((sint32)phase >= 97)
        {
            page = r_u32(actor_address + 0x5DAC);
            procedure = r_u32(actor_address + (page ? 0x24 : 0x20));
            gcl_exec_procedure(procedure, 0, 0);
            request_actor_destruction(actor_address);
            goto submit_packets;
        }
        if ((sint32)phase < 9)
        {
            color = 255 - (uint32)((sint32)(phase * 255) / 8);
            for (index = 0; index < 9; ++index)
            {
                packet_address = actor_address + 0x128 + index * 40;
                w_u8(packet_address, color);
                w_u8(packet_address + 1, color);
                w_u8(packet_address + 2, color);
            }
        }
        phase = r_u32(actor_address + 0x1D60);
        red = 86 - (uint32)((sint32)(phase * 86) / 96);
        green = 137 - (uint32)((sint32)(phase * 137) / 96);
        blue = 116 - (uint32)((sint32)(phase * 116) / 96);
        for (index = 0; index < 6; ++index)
        {
            packet_address = actor_address + 0x38 + index * 40;
            w_u8(packet_address, red);
            w_u8(packet_address + 1, green);
            w_u8(packet_address + 2, blue);
        }
        phase = r_u32(actor_address + 0x1D60);
        value = 25 - (uint32)((sint32)(phase * 25) / 96);
        color = (value << 10) | (value << 5) | value;
        limit = r_u32(actor_address + 0x2C8) + 1;
        index = 1;
        while ((sint32)index < (sint32)limit)
        {
            abst_set_secondary_font_palette(actor_address, index, color);
            limit = r_u32(actor_address + 0x2C8) + 1;
            ++index;
        }
        if (r_u32(actor_address + 0x5DA8) == 1)
        {
            index = 1;
            limit = r_u32(actor_address + 0x2C8) + 1;
            while ((sint32)index < (sint32)limit)
            {
                abst_set_secondary_font_palette(actor_address, index, 0);
                limit = r_u32(actor_address + 0x2C8) + 1;
                ++index;
            }
        }
        goto increment_timer;
    }
    goto submit_packets;

cancel_prompt:
    function_8003483c(0, 63, 33);
    procedure = r_u32(actor_address + 0x20);
    gcl_exec_procedure(procedure, 0, 0);
    request_actor_destruction(actor_address);
    w_u32(actor_address + 0x5DA4, 1);

increment_timer:
    value = r_u32(actor_address + 0x1D60) + 1;
    w_u32(actor_address + 0x1D60, value);

submit_packets:
    frame = r_u32(0x800AE0A0);
    shadows = r_u32(actor_address + 0x5DA4);
    ordering_address = r_u32(0x800B4358 + (frame << 2));
    abst_draw_demo1_menu(actor_address, ordering_address, shadows);
    return abst_copy_demo1_menu_packets(actor_address);
}


sint32 abst_load_actor(uint32 actor_address, uint32 script_address)
{
    static const uint32 border_names[5] = {0x800D1A70, 0x800D1A7C, 0x800D1A88, 0x800D1A94, 0x800D1AA0};
    static const sint32 border_coordinates[5][4] = {{-160, -112, 0, -82}, {0, -112, 160, -82}, {-160, 82, 0, 112}, {0, 82, 80, 112}, {80, 82, 160, 112}};
    static const uint32 cursor_names[9] = {0x800D1AAC, 0x800D1AB4, 0x800D1ABC, 0x800D1AC4, 0x800D1ACC, 0x800D1AD4, 0x800D1ADC, 0x800D1AE4, 0x800D1AEC};
    static const sint32 cursor_coordinates[9][4] = {{-33, 81, -25, 89}, {25, 81, 33, 89}, {-33, 97, -25, 105}, {25, 97, 33, 105}, {-25, 81, 25, 89}, {-25, 97, 25, 105}, {-33, 89, -25, 97}, {25, 89, 33, 97}, {-25, 89, 25, 97}};
    static const uint32 cursor_modes[9] = {0, 0, 0, 0, 2, 2, 1, 1, 3};
    uint32 primitive_address;
    uint32 parameter_address;
    uint32 texture_hash;
    uint32 packet_address;
    uint32 record_address;
    uint32 index;
    uint32 limit;
    uint32 value;

    FUNCTION_MARKER(0x800C9660, "abst");
    w_u32(0x800AE130, script_address);
    w_u32(actor_address + 0x37E8, 576);
    w_u32(actor_address + 0x37F0, 576);
    w_u32(actor_address + 0x37EC, 256);
    w_u32(actor_address + 0x37F4, 275);
    primitive_address = graphics_new_primitive(0x812, 7, 0, 0, 0);
    if (primitive_address)
    {
        graphics_queue_primitive(primitive_address);
        w_u16(primitive_address + 0x28, r_u32(0x800AE130));
    }
    w_u32(actor_address + 0x28, primitive_address);
    primitive_address = graphics_new_primitive(0x812, 9, 0, 0, 0);
    if (primitive_address)
    {
        graphics_queue_primitive(primitive_address);
        w_u16(primitive_address + 0x28, r_u32(0x800AE130));
    }
    w_u32(actor_address + 0x2C, primitive_address);
    parameter_address = gcl_get_option(0x6C);
    if (parameter_address)
    {
        texture_hash = gcl_parameter_to_int(parameter_address);
        abst_load_menu_texture(texture_hash);
        texture_hash = gcl_parameter_to_int(parameter_address);
        abst_initialize_texture_quad(texture_hash, actor_address + 0x30, -160, -82, 0, 82, 0, 0);
    }
    else
    {
        diagnostic_print(0x800D1A58);
    }
    w_u32(actor_address + 0x2B0, 0);
    parameter_address = gcl_get_option(0x72);
    if (parameter_address)
    {
        texture_hash = gcl_parameter_to_int(parameter_address);
        abst_load_menu_texture(texture_hash);
        texture_hash = gcl_parameter_to_int(parameter_address);
        abst_initialize_texture_quad(texture_hash, actor_address + 0x58, 0, -82, 160, 82, 0, 0);
    }
    else
    {
        diagnostic_print(0x800D1A58);
    }
    w_u32(actor_address + 0x2B4, 0);
    packet_address = actor_address + 0x80;
    for (index = 0; index < 5; ++index)
    {
        texture_hash = string_code(border_names[index]);
        abst_initialize_texture_quad(texture_hash, packet_address, border_coordinates[index][0], border_coordinates[index][1], border_coordinates[index][2], border_coordinates[index][3], index >= 2, 0);
        if (index >= 2)
        {
            w_u8(packet_address + 4, 86);
            w_u8(packet_address + 5, 137);
            w_u8(packet_address + 6, 116);
        }
        packet_address += 40;
        w_u32(actor_address + 0x2B8 + index * 4, 0);
    }
    packet_address = actor_address + 0x148;
    for (index = 0; index < 9; ++index)
    {
        texture_hash = string_code(cursor_names[index]);
        abst_initialize_texture_quad(texture_hash, packet_address, cursor_coordinates[index][0], cursor_coordinates[index][1], cursor_coordinates[index][2], cursor_coordinates[index][3], 0, cursor_modes[index]);
        w_u32(actor_address + 0x2CC + index * 4, 0);
        packet_address += 40;
    }
    if (gcl_get_option(0x65))
    {
        parameter_address = gcl_next_parameter();
        value = gcl_parameter_to_int(parameter_address);
        w_u32(actor_address + 0x20, value);
    }
    else
    {
        w_u32(actor_address + 0x20, 0xFFFFFFFF);
    }
    if (gcl_get_option(0x64))
    {
        parameter_address = gcl_next_parameter();
        value = gcl_parameter_to_int(parameter_address);
        w_u32(actor_address + 0x7850, value);
    }
    else
    {
        w_u32(actor_address + 0x7850, 0);
    }
    if (gcl_get_option(0x69))
    {
        parameter_address = gcl_next_parameter();
        value = gcl_parameter_to_int(parameter_address);
        w_u32(actor_address + 0x2F0, value);
    }
    else
    {
        w_u32(actor_address + 0x2F0, 24);
    }
    limit = r_u32(actor_address + 0x2F0) + 1;
    index = 0;
    record_address = actor_address;
    if ((sint32)limit > 0)
    {
        do
        {
            parameter_address = gcl_next_parameter();
            value = gcl_parameter_to_string(parameter_address);
            w_u32(record_address + 0x968, value);
            w_u16(record_address + 0x96C, 0);
            abst_initialize_menu_font(actor_address, index);
            limit = r_u32(actor_address + 0x2F0) + 1;
            ++index;
            record_address += 516;
        }
        while ((sint32)index < (sint32)limit);
    }
    limit = r_u32(actor_address + 0x2F0) + 1;
    index = 0;
    if ((sint32)limit > 0)
    {
        do
        {
            abst_update_text_region(actor_address, index);
            limit = r_u32(actor_address + 0x2F0) + 1;
            ++index;
        }
        while ((sint32)index < (sint32)limit);
    }
    w_u32(actor_address + 0x24, 0x800B2D60);
    w_u32(actor_address + 0x37F8, 0);
    w_u32(actor_address + 0x3800, 0);
    w_u32(actor_address + 0x3804, 0);
    abst_set_font_palette(actor_address, 0, 0x6739);
    for (index = 1; index < 24; ++index)
    {
        abst_set_font_palette(actor_address, index, 0);
    }
    w_u32(actor_address + 0x3834, actor_address + 0x383C);
    w_u32(actor_address + 0x3838, actor_address + 0x583C);
    function_8004a8ac();
    value = r_u32(actor_address + 0x7850);
    w_u32(actor_address + 0x7840, 0);
    w_u32(actor_address + 0x7848, 1);
    w_u32(actor_address + 0x784C, 0);
    if (value == 1)
    {
        w_u32(actor_address + 0x3800, 1);
        for (index = 0; index < 7; ++index)
        {
            w_u32(actor_address + 0x2C8 - index * 4, 256);
        }
        w_u32(actor_address + 0x2C0, 0);
        w_u32(actor_address + 0x37F8, 0);
        for (index = 0; index < 4; ++index)
        {
            packet_address = actor_address + 0x84 + index * 40;
            w_u8(packet_address, 86);
            w_u8(packet_address + 1, 137);
            w_u8(packet_address + 2, 116);
        }
        abst_set_font_palette(actor_address, 0, 0);
        for (index = 0; index < 9; ++index)
        {
            w_u32(actor_address + 0x2EC - index * 4, 512);
        }
        abst_initialize_frame_geometry(actor_address, 30, 86, 16, 14, 255, 1);
        for (index = 0; index < 9; ++index)
        {
            packet_address = actor_address + 0x14C + index * 40;
            w_u8(packet_address, 0);
            w_u8(packet_address + 1, 0);
            w_u8(packet_address + 2, 0);
        }
    }
    return 0;
}


sint32 abst_load_demo2_actor(uint32 actor_address, uint32 script_address)
{
    static const uint32 border_names[6] = {0x800D1F44, 0x800D1F50, 0x800D1F5C, 0x800D1F68, 0x800D1F74, 0x800D1F80};
    static const sint32 border_coordinates[6][4] = {{-160, -112, 0, -82}, {0, -112, 160, -82}, {-160, 82, 0, 112}, {0, 82, 60, 112}, {60, 82, 160, 112}, {-160, 82, 0, 112}};
    static const uint32 cursor_names[9] = {0x800D1F8C, 0x800D1F94, 0x800D1F9C, 0x800D1FA4, 0x800D1FAC, 0x800D1FB4, 0x800D1FBC, 0x800D1FC4, 0x800D1FCC};
    static const sint32 cursor_coordinates[9][4] = {{-33, 81, -25, 89}, {25, 81, 33, 89}, {-33, 97, -25, 105}, {25, 97, 33, 105}, {-25, 81, 25, 89}, {-25, 97, 25, 105}, {-33, 89, -25, 97}, {25, 89, 33, 97}, {-25, 89, 25, 97}};
    static const uint32 cursor_modes[9] = {0, 0, 0, 0, 2, 2, 1, 1, 3};
    uint32 primitive_address;
    uint32 parameter_address;
    uint32 texture_hash;
    uint32 packet_address;
    uint32 record_address;
    uint32 index;
    uint32 limit;
    uint32 value;

    FUNCTION_MARKER(0x800D0560, "abst");
    w_u32(0x800AE130, script_address);
    w_u32(actor_address + 0x3818, 576);
    w_u32(actor_address + 0x3820, 576);
    w_u32(actor_address + 0x381C, 256);
    w_u32(actor_address + 0x3824, 275);
    primitive_address = graphics_new_primitive(0x812, 8, 0, 0, 0);
    if (primitive_address)
    {
        graphics_queue_primitive(primitive_address);
        w_u16(primitive_address + 0x28, r_u32(0x800AE130));
    }
    w_u32(actor_address + 0x2C, primitive_address);
    primitive_address = graphics_new_primitive(0x812, 9, 0, 0, 0);
    if (primitive_address)
    {
        graphics_queue_primitive(primitive_address);
        w_u16(primitive_address + 0x28, r_u32(0x800AE130));
    }
    w_u32(actor_address + 0x30, primitive_address);
    parameter_address = gcl_get_option(0x6C);
    if (parameter_address)
    {
        texture_hash = gcl_parameter_to_int(parameter_address);
        abst_load_demo2_texture(texture_hash);
        texture_hash = gcl_parameter_to_int(parameter_address);
        abst_initialize_demo2_texture_quad(texture_hash, actor_address + 0x34, -160, -82, 0, 82, 0, 0);
    }
    else
    {
        diagnostic_print(0x800D1F2C);
    }
    w_u32(actor_address + 0x2DC, 0);
    parameter_address = gcl_get_option(0x72);
    if (parameter_address)
    {
        texture_hash = gcl_parameter_to_int(parameter_address);
        abst_load_demo2_texture(texture_hash);
        texture_hash = gcl_parameter_to_int(parameter_address);
        abst_initialize_demo2_texture_quad(texture_hash, actor_address + 0x5C, 0, -82, 160, 82, 0, 0);
    }
    else
    {
        diagnostic_print(0x800D1F2C);
    }
    w_u32(actor_address + 0x2E0, 0);
    packet_address = actor_address + 0x84;
    for (index = 0; index < 6; ++index)
    {
        texture_hash = string_code(border_names[index]);
        abst_initialize_demo2_texture_quad(texture_hash, packet_address, border_coordinates[index][0], border_coordinates[index][1], border_coordinates[index][2], border_coordinates[index][3], index >= 2, 0);
        if (index >= 2)
        {
            w_u8(packet_address + 4, 86);
            w_u8(packet_address + 5, 137);
            w_u8(packet_address + 6, 116);
        }
        packet_address += 40;
        w_u32(actor_address + 0x2E4 + index * 4, 0);
    }
    packet_address = actor_address + 0x174;
    for (index = 0; index < 9; ++index)
    {
        texture_hash = string_code(cursor_names[index]);
        abst_initialize_demo2_texture_quad(texture_hash, packet_address, cursor_coordinates[index][0], cursor_coordinates[index][1], cursor_coordinates[index][2], cursor_coordinates[index][3], 0, cursor_modes[index]);
        w_u32(actor_address + 0x2FC + index * 4, 0);
        packet_address += 40;
    }
    if (gcl_get_option(0x65))
    {
        parameter_address = gcl_next_parameter();
        value = gcl_parameter_to_int(parameter_address);
        w_u32(actor_address + 0x20, value);
    }
    else
    {
        w_u32(actor_address + 0x20, 0xFFFFFFFF);
    }
    if (gcl_get_option(0x64))
    {
        parameter_address = gcl_next_parameter();
        value = gcl_parameter_to_int(parameter_address);
        w_u32(actor_address + 0x24, value);
    }
    else
    {
        w_u32(actor_address + 0x24, 0xFFFFFFFF);
    }
    if (gcl_get_option(0x69))
    {
        parameter_address = gcl_next_parameter();
        value = gcl_parameter_to_int(parameter_address);
        w_u32(actor_address + 0x320, value);
    }
    else
    {
        w_u32(actor_address + 0x320, 24);
    }
    limit = r_u32(actor_address + 0x320) + 1;
    index = 0;
    record_address = actor_address;
    if ((sint32)limit > 0)
    {
        do
        {
            parameter_address = gcl_next_parameter();
            value = gcl_parameter_to_string(parameter_address);
            w_u32(record_address + 0x998, value);
            w_u16(record_address + 0x99C, 0);
            abst_initialize_demo2_font(actor_address, index);
            limit = r_u32(actor_address + 0x320) + 1;
            ++index;
            record_address += 516;
        }
        while ((sint32)index < (sint32)limit);
    }
    limit = r_u32(actor_address + 0x320) + 1;
    index = 0;
    if ((sint32)limit > 0)
    {
        do
        {
            abst_update_demo2_text_region(actor_address, index);
            limit = r_u32(actor_address + 0x320) + 1;
            ++index;
        }
        while ((sint32)index < (sint32)limit);
    }
    w_u32(actor_address + 0x28, 0x800B2D60);
    w_u32(actor_address + 0x3828, 0);
    w_u32(actor_address + 0x3830, 0);
    w_u32(actor_address + 0x3834, 0);
    set_font_array_324_palette(actor_address, 0, 0x6739);
    for (index = 1; index < 24; ++index)
    {
        set_font_array_324_palette(actor_address, index, 0);
    }
    w_u32(actor_address + 0x3864, actor_address + 0x386C);
    w_u32(actor_address + 0x3868, actor_address + 0x586C);
    function_8004a8ac();
    w_u32(actor_address + 0x7870, 0);
    w_u32(actor_address + 0x7878, 1);
    w_u32(actor_address + 0x787C, 0);
    w_u32(actor_address + 0x3830, 1);
    for (index = 0; index < 8; ++index)
    {
        w_u32(actor_address + 0x2F8 - index * 4, 256);
    }
    w_u32(actor_address + 0x2EC, 0);
    w_u32(actor_address + 0x3828, 0);
    for (index = 0; index < 4; ++index)
    {
        packet_address = actor_address + 0x88 + index * 40;
        w_u8(packet_address, 86);
        w_u8(packet_address + 1, 137);
        w_u8(packet_address + 2, 116);
    }
    set_font_array_324_palette(actor_address, 0, 0);
    for (index = 0; index < 9; ++index)
    {
        w_u32(actor_address + 0x31C - index * 4, 512);
    }
    abst_initialize_demo2_frame_geometry(actor_address, 30, 86, 16, 14, 255, 1);
    for (index = 0; index < 9; ++index)
    {
        packet_address = actor_address + 0x178 + index * 40;
        w_u8(packet_address, 0);
        w_u8(packet_address + 1, 0);
        w_u8(packet_address + 2, 0);
    }
    return 0;
}


sint32 abst_load_demo1_actor(uint32 actor_address, uint32 script_address)
{
    static const uint32 border_names[4] = {0x800D1E34, 0x800D1E40, 0x800D1E4C, 0x800D1E58};
    static const sint32 border_coordinates[4][4] = {{-160, -112, 0, -82}, {0, -112, 160, -82}, {-160, 82, 0, 112}, {0, 82, 160, 112}};
    static const uint32 cursor_names[9] = {0x800D1E64, 0x800D1E6C, 0x800D1E74, 0x800D1E7C, 0x800D1E84, 0x800D1E8C, 0x800D1E94, 0x800D1E9C, 0x800D1EA4};
    static const sint32 cursor_coordinates[9][4] = {{-33, 81, -25, 89}, {25, 81, 33, 89}, {-33, 97, -25, 105}, {25, 97, 33, 105}, {-25, 81, 25, 89}, {-25, 97, 25, 105}, {-33, 89, -25, 97}, {25, 89, 33, 97}, {-25, 89, 25, 97}};
    static const uint32 cursor_modes[9] = {0, 0, 0, 0, 2, 2, 1, 1, 3};
    uint32 primitive_address;
    uint32 parameter_address;
    uint32 texture_hash;
    uint32 packet_address;
    uint32 record_address;
    uint32 index;
    uint32 limit;
    uint32 value;

    FUNCTION_MARKER(0x800CD168, "abst");
    w_u32(0x800AE130, script_address);
    w_u32(actor_address + 0x1D50, 704);
    w_u32(actor_address + 0x1D58, 704);
    w_u32(actor_address + 0x1D54, 256);
    w_u32(actor_address + 0x1D5C, 275);
    primitive_address = graphics_new_primitive(0x812, 6, 0, 0, 0);
    if (primitive_address)
    {
        graphics_queue_primitive(primitive_address);
        w_u16(primitive_address + 0x28, r_u32(0x800AE130));
    }
    w_u32(actor_address + 0x2C, primitive_address);
    primitive_address = graphics_new_primitive(0x812, 9, 0, 0, 0);
    if (primitive_address)
    {
        graphics_queue_primitive(primitive_address);
        w_u16(primitive_address + 0x28, r_u32(0x800AE130));
    }
    w_u32(actor_address + 0x30, primitive_address);
    parameter_address = gcl_get_option(0x6C);
    if (parameter_address)
    {
        texture_hash = gcl_parameter_to_int(parameter_address);
        abst_load_demo1_texture(texture_hash);
        texture_hash = gcl_parameter_to_int(parameter_address);
        abst_initialize_demo1_texture_quad(texture_hash, actor_address + 0x34, -160, -82, 0, 82, 0, 0);
    }
    else
    {
        diagnostic_print(0x800D1E1C);
    }
    w_u32(actor_address + 0x28C, 0);
    parameter_address = gcl_get_option(0x72);
    if (parameter_address)
    {
        texture_hash = gcl_parameter_to_int(parameter_address);
        abst_load_demo1_texture(texture_hash);
        texture_hash = gcl_parameter_to_int(parameter_address);
        abst_initialize_demo1_texture_quad(texture_hash, actor_address + 0x5C, 0, -82, 160, 82, 0, 0);
    }
    else
    {
        diagnostic_print(0x800D1E1C);
    }
    w_u32(actor_address + 0x290, 0);
    packet_address = actor_address + 0x84;
    for (index = 0; index < 4; ++index)
    {
        texture_hash = string_code(border_names[index]);
        abst_initialize_demo1_texture_quad(texture_hash, packet_address, border_coordinates[index][0], border_coordinates[index][1], border_coordinates[index][2], border_coordinates[index][3], index >= 2, 0);
        packet_address += 40;
        w_u32(actor_address + 0x294 + index * 4, 0);
    }
    packet_address = actor_address + 0x124;
    for (index = 0; index < 9; ++index)
    {
        texture_hash = string_code(cursor_names[index]);
        abst_initialize_demo1_texture_quad(texture_hash, packet_address, cursor_coordinates[index][0], cursor_coordinates[index][1], cursor_coordinates[index][2], cursor_coordinates[index][3], 0, cursor_modes[index]);
        w_u8(packet_address + 4, 255);
        w_u8(packet_address + 5, 255);
        w_u8(packet_address + 6, 255);
        w_u32(actor_address + 0x2A4 + index * 4, 0);
        packet_address += 40;
    }
    if (gcl_get_option(0x65))
    {
        parameter_address = gcl_next_parameter();
        value = gcl_parameter_to_int(parameter_address);
        w_u32(actor_address + 0x20, value);
    }
    else
    {
        w_u32(actor_address + 0x20, 0xFFFFFFFF);
    }
    if (gcl_get_option(0x64))
    {
        parameter_address = gcl_next_parameter();
        value = gcl_parameter_to_int(parameter_address);
        w_u32(actor_address + 0x24, value);
    }
    else
    {
        w_u32(actor_address + 0x24, 0xFFFFFFFF);
    }
    if (gcl_get_option(0x69))
    {
        parameter_address = gcl_next_parameter();
        value = gcl_parameter_to_int(parameter_address);
        w_u32(actor_address + 0x2C8, value);
    }
    else
    {
        w_u32(actor_address + 0x2C8, 12);
    }
    limit = r_u32(actor_address + 0x2C8) + 1;
    index = 0;
    record_address = actor_address;
    if ((sint32)limit > 0)
    {
        do
        {
            parameter_address = gcl_next_parameter();
            value = gcl_parameter_to_string(parameter_address);
            w_u32(record_address + 0x700, value);
            w_u16(record_address + 0x704, 0);
            abst_initialize_demo1_font(actor_address, index);
            limit = r_u32(actor_address + 0x2C8) + 1;
            ++index;
            record_address += 516;
        }
        while ((sint32)index < (sint32)limit);
    }
    limit = r_u32(actor_address + 0x2C8) + 1;
    index = 0;
    if ((sint32)limit > 0)
    {
        do
        {
            abst_update_demo1_text_region(actor_address, index);
            limit = r_u32(actor_address + 0x2C8) + 1;
            ++index;
        }
        while ((sint32)index < (sint32)limit);
    }
    w_u32(actor_address + 0x28, 0x800B2D60);
    w_u32(actor_address + 0x1D60, 0);
    w_u32(actor_address + 0x1D68, 0);
    w_u32(actor_address + 0x1D6C, 0);
    abst_set_secondary_font_palette(actor_address, 0, 0x6739);
    index = 1;
    limit = r_u32(actor_address + 0x2C8) + 1;
    while ((sint32)index < (sint32)limit)
    {
        abst_set_secondary_font_palette(actor_address, index, 0);
        limit = r_u32(actor_address + 0x2C8) + 1;
        ++index;
    }
    w_u32(actor_address + 0x1D9C, actor_address + 0x1DA4);
    w_u32(actor_address + 0x1DA0, actor_address + 0x3DA4);
    function_8004a8ac();
    w_u32(actor_address + 0x5DA8, 0);
    w_u32(actor_address + 0x1D68, 1);
    for (index = 0; index < 6; ++index)
    {
        w_u32(actor_address + 0x2A0 - index * 4, 256);
    }
    w_u32(actor_address + 0x1D60, 0);
    for (index = 0; index < 4; ++index)
    {
        packet_address = actor_address + 0x88 + index * 40;
        w_u8(packet_address, 86);
        w_u8(packet_address + 1, 137);
        w_u8(packet_address + 2, 116);
    }
    abst_set_secondary_font_palette(actor_address, 0, 0);
    for (index = 0; index < 9; ++index)
    {
        w_u32(actor_address + 0x2C4 - index * 4, 512);
    }
    abst_initialize_demo1_frame_geometry(actor_address, 41, 87, 78, 12, 255, 1);
    for (index = 0; index < 9; ++index)
    {
        packet_address = actor_address + 0x128 + index * 40;
        w_u8(packet_address, 0);
        w_u8(packet_address + 1, 0);
        w_u8(packet_address + 2, 0);
    }
    return 0;
}


uint32 abst_draw_demo2_menu(uint32 actor_address, uint32 ordering_address, uint32 shadows)
{
    uint32 pass;
    uint32 block;
    uint32 index;
    uint32 record_index;
    uint32 record_address;
    uint32 packet_offset;
    uint32 packet_address;
    uint32 mode_offset;
    uint32 mode_stride;
    uint32 mode_address;
    uint32 mode_command;
    uint32 texture_page;
    uint32 coordinate_offset;
    uint32 dimensions_offset;
    uint32 texture_y_offset;
    uint32 frame;
    uint32 opcode;
    uint32 value;
    uint32 palette_y;
    uint32 palette_x;
    uint32 horizontal_offset;
    uint32 coordinate;
    uint32 packet_tag;
    uint32 head_tag;
    uint32 source_address;
    uint32 shadow_address;
    uint32 shadow_index;
    uint32 first;
    uint32 second;
    uint32 third;
    uint32 fourth;
    sint32 offset;

    FUNCTION_MARKER(0x800CDD44, "abst");
    for (pass = 0; pass < 4; ++pass)
    {
        coordinate_offset = (pass & 1) ? 0x9A4 : 0x9A0;
        dimensions_offset = (pass & 1) ? 0x9B4 : 0x9A8;
        texture_y_offset = (pass & 1) ? 0x9BA : 0x9AE;
        texture_page = (pass & 1) ? 640 : 576;
        if (pass == 0)
        {
            packet_offset = 0;
            mode_offset = 0x758;
        }
        else if (pass == 1)
        {
            packet_offset = 200;
            mode_offset = 0x760;
        }
        else if (pass == 2)
        {
            packet_offset = 400;
            mode_offset = 0x798;
        }
        else
        {
            packet_offset = 440;
            mode_offset = 0x7A0;
        }
        mode_stride = pass < 2 ? 32 : 16;
        mode_command = pass < 2 ? 0xE1000430 : 0xE1000450;
        record_index = 0;
        for (block = 0; block < 2; ++block)
        {
            record_address = actor_address + record_index * 516;
            for (index = 0; index < 12; ++index)
            {
                if (r_s16(record_address + 0x99C) == 1)
                {
                    frame = r_u32(0x800AE0A0);
                    packet_address = record_address + 0x7B8 + frame * 20 + packet_offset;
                    w_u8(packet_address + 7, 0x64);
                    opcode = r_u8(packet_address + 7);
                    w_u8(packet_address + 3, 4);
                    w_u8(packet_address + 4, 128);
                    w_u8(packet_address + 5, 128);
                    w_u8(packet_address + 6, 128);
                    w_u8(packet_address + 7, opcode | 2);
                    value = r_u32(record_address + coordinate_offset);
                    w_u32(packet_address + 8, value);
                    value = r_u32(record_address + dimensions_offset);
                    w_u8(packet_address + 0x0C, 0);
                    w_u32(packet_address + 0x10, value);
                    value = r_u16(record_address + texture_y_offset);
                    ++record_index;
                    w_u8(packet_address + 0x0D, value);
                    palette_y = r_u16(record_address + 0x9B2);
                    palette_x = r_u16(record_address + 0x9B0);
                    record_address += 516;
                    w_u16(packet_address + 0x0E, (palette_y << 6) | ((palette_x >> 4) & 0x3F));
                    horizontal_offset = r_u32(actor_address + 0x787C);
                    coordinate = r_u16(packet_address + 8);
                    packet_tag = r_u32(packet_address);
                    w_u16(packet_address + 8, coordinate + horizontal_offset);
                    head_tag = r_u32(ordering_address);
                    w_u32(packet_address, (packet_tag & 0xFF000000) | (head_tag & 0x00FFFFFF));
                    head_tag = r_u32(ordering_address);
                    w_u32(ordering_address, (head_tag & 0xFF000000) | (packet_address & 0x00FFFFFF));
                }
            }
            mode_address = actor_address + mode_offset;
            w_u8(mode_address + 3, 1);
            packet_tag = r_u32(mode_address);
            w_u32(mode_address + 4, ((texture_page & 0x3FF) >> 6) | mode_command);
            head_tag = r_u32(ordering_address);
            w_u32(mode_address, (packet_tag & 0xFF000000) | (head_tag & 0x00FFFFFF));
            head_tag = r_u32(ordering_address);
            w_u32(ordering_address, (head_tag & 0xFF000000) | (mode_address & 0x00FFFFFF));
            texture_page += 128;
            mode_offset += mode_stride;
        }
    }
    if (shadows == 1)
    {
        for (pass = 0; pass < 2; ++pass)
        {
            record_index = 0;
            texture_page = pass ? 640 : 576;
            mode_offset = pass ? 0x770 : 0x768;
            packet_offset = pass ? 200 : 0;
            for (block = 0; block < 2; ++block)
            {
                record_address = actor_address + record_index * 516;
                for (index = 0; index < 12; ++index)
                {
                    if (r_s16(record_address + 0x99C) == 1)
                    {
                        frame = r_u32(0x800AE0A0);
                        shadow_address = record_address + 0x7B8 + frame * 80 + packet_offset + 40;
                        source_address = record_address + 0x7B8 + frame * 20 + packet_offset;
                        for (shadow_index = 0; shadow_index < 8; shadow_index += 2)
                        {
                            first = r_u32(source_address);
                            second = r_u32(source_address + 4);
                            third = r_u32(source_address + 8);
                            fourth = r_u32(source_address + 0x0C);
                            w_u32(shadow_address, first);
                            w_u32(shadow_address + 4, second);
                            w_u32(shadow_address + 8, third);
                            w_u32(shadow_address + 0x0C, fourth);
                            value = r_u32(source_address + 0x10);
                            w_u32(shadow_address + 0x10, value);
                            w_u8(shadow_address + 7, 0x64);
                            opcode = r_u8(shadow_address + 7);
                            w_u8(shadow_address + 3, 4);
                            w_u8(shadow_address + 4, 128);
                            w_u8(shadow_address + 5, 128);
                            w_u8(shadow_address + 6, 128);
                            w_u8(shadow_address + 7, opcode | 2);
                            offset = r_s8(0x800C64A8 + shadow_index);
                            coordinate = r_u16(shadow_address + 8);
                            w_u16(shadow_address + 8, coordinate + (uint32)offset);
                            offset = r_s8(0x800C64A9 + shadow_index);
                            coordinate = r_u16(shadow_address + 0x0A);
                            w_u16(shadow_address + 0x0A, coordinate + (uint32)offset);
                            packet_tag = r_u32(shadow_address);
                            head_tag = r_u32(ordering_address);
                            w_u32(shadow_address, (packet_tag & 0xFF000000) | (head_tag & 0x00FFFFFF));
                            head_tag = r_u32(ordering_address);
                            w_u32(ordering_address, (head_tag & 0xFF000000) | (shadow_address & 0x00FFFFFF));
                            shadow_address += 20;
                        }
                        record_address += 516;
                        ++record_index;
                    }
                }
                mode_address = actor_address + mode_offset;
                w_u8(mode_address + 3, 1);
                packet_tag = r_u32(mode_address);
                w_u32(mode_address + 4, ((texture_page & 0x3FF) >> 6) | 0xE1000450);
                head_tag = r_u32(ordering_address);
                w_u32(mode_address, (packet_tag & 0xFF000000) | (head_tag & 0x00FFFFFF));
                head_tag = r_u32(ordering_address);
                w_u32(ordering_address, (head_tag & 0xFF000000) | (mode_address & 0x00FFFFFF));
                texture_page += 128;
                mode_offset += 32;
            }
        }
    }
    return 0;
}


uint32 abst_draw_demo1_menu(uint32 actor_address, uint32 ordering_address, uint32 shadows)
{
    uint32 pass;
    uint32 index;
    uint32 limit;
    uint32 record_address;
    uint32 packet_offset;
    uint32 packet_address;
    uint32 coordinate_offset;
    uint32 dimensions_offset;
    uint32 texture_y_offset;
    uint32 mode_address;
    uint32 mode_offset;
    uint32 mode_command;
    uint32 frame;
    uint32 opcode;
    uint32 value;
    uint32 palette_y;
    uint32 palette_x;
    uint32 packet_tag;
    uint32 head_tag;
    uint32 source_address;
    uint32 shadow_address;
    uint32 shadow_index;
    uint32 first;
    uint32 second;
    uint32 third;
    uint32 fourth;
    uint32 coordinate;
    sint32 offset;
    uint32 result;

    FUNCTION_MARKER(0x800CB208, "abst");
    for (pass = 0; pass < 4; ++pass)
    {
        coordinate_offset = (pass & 1) ? 0x70C : 0x708;
        dimensions_offset = (pass & 1) ? 0x71C : 0x710;
        texture_y_offset = (pass & 1) ? 0x722 : 0x716;
        if (pass == 0)
        {
            packet_offset = 0;
            mode_offset = 0x4F0;
            mode_command = 0xE100043B;
        }
        else if (pass == 1)
        {
            packet_offset = 200;
            mode_offset = 0x4F8;
            mode_command = 0xE100043C;
        }
        else if (pass == 2)
        {
            packet_offset = 400;
            mode_offset = 0x510;
            mode_command = 0xE100045B;
        }
        else
        {
            packet_offset = 440;
            mode_offset = 0x518;
            mode_command = 0xE100045C;
        }
        limit = r_u32(actor_address + 0x2C8) + 3;
        index = 0;
        record_address = actor_address;
        if ((sint32)limit > 0)
        {
            do
            {
                if (r_s16(record_address + 0x704) == 1)
                {
                    frame = r_u32(0x800AE0A0);
                    packet_address = record_address + 0x520 + frame * 20 + packet_offset;
                    w_u8(packet_address + 3, 4);
                    packet_tag = r_u32(packet_address);
                    w_u8(packet_address + 7, 0x64);
                    opcode = r_u8(packet_address + 7);
                    w_u8(packet_address + 4, 128);
                    w_u8(packet_address + 5, 128);
                    w_u8(packet_address + 6, 128);
                    w_u8(packet_address + 7, opcode | 2);
                    value = r_u32(record_address + coordinate_offset);
                    w_u32(packet_address + 8, value);
                    value = r_u32(record_address + dimensions_offset);
                    w_u8(packet_address + 0x0C, 0);
                    w_u32(packet_address + 0x10, value);
                    value = r_u16(record_address + texture_y_offset);
                    w_u8(packet_address + 0x0D, value);
                    palette_y = r_u16(record_address + 0x71A);
                    palette_x = r_u16(record_address + 0x718);
                    w_u16(packet_address + 0x0E, (palette_y << 6) | ((palette_x >> 4) & 0x3F));
                    head_tag = r_u32(ordering_address);
                    record_address += 516;
                    w_u32(packet_address, (packet_tag & 0xFF000000) | (head_tag & 0x00FFFFFF));
                    head_tag = r_u32(ordering_address);
                    w_u32(ordering_address, (head_tag & 0xFF000000) | (packet_address & 0x00FFFFFF));
                }
                limit = r_u32(actor_address + 0x2C8) + 3;
                ++index;
            }
            while ((sint32)index < (sint32)limit);
        }
        mode_address = actor_address + mode_offset;
        w_u32(mode_address + 4, mode_command);
        w_u8(mode_address + 3, 1);
        packet_tag = r_u32(mode_address);
        head_tag = r_u32(ordering_address);
        w_u32(mode_address, (packet_tag & 0xFF000000) | (head_tag & 0x00FFFFFF));
        head_tag = r_u32(ordering_address);
        w_u32(ordering_address, (head_tag & 0xFF000000) | (mode_address & 0x00FFFFFF));
    }
    result = 1;
    if (shadows == 1)
    {
        for (pass = 0; pass < 2; ++pass)
        {
            packet_offset = pass ? 200 : 0;
            mode_offset = pass ? 0x508 : 0x500;
            mode_command = pass ? 0xE100045C : 0xE100045B;
            limit = r_u32(actor_address + 0x2C8) + 3;
            index = 0;
            record_address = actor_address;
            if ((sint32)limit > 0)
            {
                do
                {
                    if (r_s16(record_address + 0x704) == 1)
                    {
                        frame = r_u32(0x800AE0A0);
                        shadow_address = record_address + 0x520 + frame * 80 + packet_offset + 40;
                        source_address = record_address + 0x520 + frame * 20 + packet_offset;
                        for (shadow_index = 0; shadow_index < 8; shadow_index += 2)
                        {
                            first = r_u32(source_address);
                            second = r_u32(source_address + 4);
                            third = r_u32(source_address + 8);
                            fourth = r_u32(source_address + 0x0C);
                            w_u32(shadow_address, first);
                            w_u32(shadow_address + 4, second);
                            w_u32(shadow_address + 8, third);
                            w_u32(shadow_address + 0x0C, fourth);
                            value = r_u32(source_address + 0x10);
                            w_u32(shadow_address + 0x10, value);
                            w_u8(shadow_address + 7, 0x64);
                            opcode = r_u8(shadow_address + 7);
                            w_u8(shadow_address + 3, 4);
                            w_u8(shadow_address + 4, 128);
                            w_u8(shadow_address + 5, 128);
                            w_u8(shadow_address + 6, 128);
                            w_u8(shadow_address + 7, opcode | 2);
                            offset = r_s8(0x800C5F78 + shadow_index);
                            coordinate = r_u16(shadow_address + 8);
                            w_u16(shadow_address + 8, coordinate + (uint32)offset);
                            offset = r_s8(0x800C5F79 + shadow_index);
                            coordinate = r_u16(shadow_address + 0x0A);
                            w_u16(shadow_address + 0x0A, coordinate + (uint32)offset);
                            packet_tag = r_u32(shadow_address);
                            head_tag = r_u32(ordering_address);
                            w_u32(shadow_address, (packet_tag & 0xFF000000) | (head_tag & 0x00FFFFFF));
                            head_tag = r_u32(ordering_address);
                            w_u32(ordering_address, (head_tag & 0xFF000000) | (shadow_address & 0x00FFFFFF));
                            shadow_address += 20;
                        }
                        record_address += 516;
                    }
                    limit = r_u32(actor_address + 0x2C8) + 3;
                    ++index;
                }
                while ((sint32)index < (sint32)limit);
            }
            mode_address = actor_address + mode_offset;
            w_u32(mode_address + 4, mode_command);
            w_u8(mode_address + 3, 1);
            packet_tag = r_u32(mode_address);
            head_tag = r_u32(ordering_address);
            w_u32(mode_address, (packet_tag & 0xFF000000) | (head_tag & 0x00FFFFFF));
            head_tag = r_u32(ordering_address);
            result = (head_tag & 0xFF000000) | (mode_address & 0x00FFFFFF);
            w_u32(ordering_address, result);
        }
    }
    return result;
}


uint32 abst_copy_demo2_menu_packets(uint32 actor_address)
{
    uint32 bank;
    uint32 index;
    uint32 count;
    uint32 source_address;
    uint32 destination_address;
    uint32 table_address;
    uint32 coordinate_address;
    uint32 frame;
    uint32 block;
    uint32 first;
    uint32 second;
    uint32 third;
    uint32 fourth;

    FUNCTION_MARKER(0x800CE798, "abst");
    for (bank = 0; bank < 2; ++bank)
    {
        source_address = actor_address + (bank ? 0x174 : 0x34);
        coordinate_address = actor_address + (bank ? 0x2FC : 0x2DC);
        count = bank ? 9 : 8;
        frame = r_u32(0x800AE0A0);
        table_address = r_u32(actor_address + (bank ? 0x30 : 0x2C));
        destination_address = r_u32(table_address + (frame << 2) + 0x40);
        for (index = 0; index < count; ++index)
        {
            for (block = 0; block < 32; block += 16)
            {
                first = r_u32(source_address + block);
                second = r_u32(source_address + block + 4);
                third = r_u32(source_address + block + 8);
                fourth = r_u32(source_address + block + 12);
                w_u32(destination_address + block, first);
                w_u32(destination_address + block + 4, second);
                w_u32(destination_address + block + 8, third);
                w_u32(destination_address + block + 12, fourth);
            }
            first = r_u32(source_address + 32);
            second = r_u32(source_address + 36);
            w_u32(destination_address + 32, first);
            w_u32(destination_address + 36, second);
            source_address += 40;
            first = r_u16(coordinate_address);
            coordinate_address += 4;
            w_u16(destination_address, first);
            destination_address += 40;
        }
    }
    return 0;
}


uint32 abst_draw_menu(uint32 actor_address, uint32 ordering_address, uint32 shadows)
{
    uint32 pass;
    uint32 block;
    uint32 index;
    uint32 record_index;
    uint32 record_address;
    uint32 packet_offset;
    uint32 packet_address;
    uint32 mode_offset;
    uint32 mode_stride;
    uint32 mode_address;
    uint32 mode_command;
    uint32 texture_page;
    uint32 coordinate_offset;
    uint32 dimensions_offset;
    uint32 texture_y_offset;
    uint32 frame;
    uint32 opcode;
    uint32 value;
    uint32 palette_y;
    uint32 palette_x;
    uint32 horizontal_offset;
    uint32 coordinate;
    uint32 packet_tag;
    uint32 head_tag;
    uint32 source_address;
    uint32 shadow_address;
    uint32 shadow_index;
    uint32 first;
    uint32 second;
    uint32 third;
    uint32 fourth;
    sint32 offset;

    FUNCTION_MARKER(0x800C7058, "abst");
    for (pass = 0; pass < 4; ++pass)
    {
        coordinate_offset = (pass & 1) ? 0x974 : 0x970;
        dimensions_offset = (pass & 1) ? 0x984 : 0x978;
        texture_y_offset = (pass & 1) ? 0x98A : 0x97E;
        texture_page = (pass & 1) ? 640 : 576;
        if (pass == 0)
        {
            packet_offset = 0;
            mode_offset = 0x728;
        }
        else if (pass == 1)
        {
            packet_offset = 200;
            mode_offset = 0x730;
        }
        else if (pass == 2)
        {
            packet_offset = 400;
            mode_offset = 0x768;
        }
        else
        {
            packet_offset = 440;
            mode_offset = 0x770;
        }
        mode_stride = pass < 2 ? 32 : 16;
        mode_command = pass < 2 ? 0xE1000430 : 0xE1000450;
        record_index = 0;
        for (block = 0; block < 2; ++block)
        {
            record_address = actor_address + record_index * 516;
            for (index = 0; index < 12; ++index)
            {
                if (r_s16(record_address + 0x96C) == 1)
                {
                    frame = r_u32(0x800AE0A0);
                    packet_address = record_address + 0x788 + frame * 20 + packet_offset;
                    w_u8(packet_address + 7, 0x64);
                    opcode = r_u8(packet_address + 7);
                    w_u8(packet_address + 3, 4);
                    w_u8(packet_address + 4, 128);
                    w_u8(packet_address + 5, 128);
                    w_u8(packet_address + 6, 128);
                    w_u8(packet_address + 7, opcode | 2);
                    value = r_u32(record_address + coordinate_offset);
                    w_u32(packet_address + 8, value);
                    value = r_u32(record_address + dimensions_offset);
                    w_u8(packet_address + 0x0C, 0);
                    w_u32(packet_address + 0x10, value);
                    value = r_u16(record_address + texture_y_offset);
                    ++record_index;
                    w_u8(packet_address + 0x0D, value);
                    palette_y = r_u16(record_address + 0x982);
                    palette_x = r_u16(record_address + 0x980);
                    record_address += 516;
                    w_u16(packet_address + 0x0E, (palette_y << 6) | ((palette_x >> 4) & 0x3F));
                    horizontal_offset = r_u32(actor_address + 0x784C);
                    coordinate = r_u16(packet_address + 8);
                    packet_tag = r_u32(packet_address);
                    w_u16(packet_address + 8, coordinate + horizontal_offset);
                    head_tag = r_u32(ordering_address);
                    w_u32(packet_address, (packet_tag & 0xFF000000) | (head_tag & 0x00FFFFFF));
                    head_tag = r_u32(ordering_address);
                    w_u32(ordering_address, (head_tag & 0xFF000000) | (packet_address & 0x00FFFFFF));
                }
            }
            mode_address = actor_address + mode_offset;
            w_u8(mode_address + 3, 1);
            packet_tag = r_u32(mode_address);
            w_u32(mode_address + 4, ((texture_page & 0x3FF) >> 6) | mode_command);
            head_tag = r_u32(ordering_address);
            w_u32(mode_address, (packet_tag & 0xFF000000) | (head_tag & 0x00FFFFFF));
            head_tag = r_u32(ordering_address);
            w_u32(ordering_address, (head_tag & 0xFF000000) | (mode_address & 0x00FFFFFF));
            texture_page += 128;
            mode_offset += mode_stride;
        }
    }
    if (shadows == 1)
    {
        for (pass = 0; pass < 2; ++pass)
        {
            record_index = 0;
            texture_page = pass ? 640 : 576;
            mode_offset = pass ? 0x740 : 0x738;
            packet_offset = pass ? 200 : 0;
            for (block = 0; block < 2; ++block)
            {
                record_address = actor_address + record_index * 516;
                for (index = 0; index < 12; ++index)
                {
                    if (r_s16(record_address + 0x96C) == 1)
                    {
                        frame = r_u32(0x800AE0A0);
                        shadow_address = record_address + 0x788 + frame * 80 + packet_offset + 40;
                        source_address = record_address + 0x788 + frame * 20 + packet_offset;
                        for (shadow_index = 0; shadow_index < 8; shadow_index += 2)
                        {
                            first = r_u32(source_address);
                            second = r_u32(source_address + 4);
                            third = r_u32(source_address + 8);
                            fourth = r_u32(source_address + 0x0C);
                            w_u32(shadow_address, first);
                            w_u32(shadow_address + 4, second);
                            w_u32(shadow_address + 8, third);
                            w_u32(shadow_address + 0x0C, fourth);
                            value = r_u32(source_address + 0x10);
                            w_u32(shadow_address + 0x10, value);
                            w_u8(shadow_address + 7, 0x64);
                            opcode = r_u8(shadow_address + 7);
                            w_u8(shadow_address + 3, 4);
                            w_u8(shadow_address + 4, 128);
                            w_u8(shadow_address + 5, 128);
                            w_u8(shadow_address + 6, 128);
                            w_u8(shadow_address + 7, opcode | 2);
                            offset = r_s8(0x800C5A18 + shadow_index);
                            coordinate = r_u16(shadow_address + 8);
                            w_u16(shadow_address + 8, coordinate + (uint32)offset);
                            offset = r_s8(0x800C5A19 + shadow_index);
                            coordinate = r_u16(shadow_address + 0x0A);
                            w_u16(shadow_address + 0x0A, coordinate + (uint32)offset);
                            packet_tag = r_u32(shadow_address);
                            head_tag = r_u32(ordering_address);
                            w_u32(shadow_address, (packet_tag & 0xFF000000) | (head_tag & 0x00FFFFFF));
                            head_tag = r_u32(ordering_address);
                            w_u32(ordering_address, (head_tag & 0xFF000000) | (shadow_address & 0x00FFFFFF));
                            shadow_address += 20;
                        }
                        record_address += 516;
                        ++record_index;
                    }
                }
                mode_address = actor_address + mode_offset;
                w_u8(mode_address + 3, 1);
                packet_tag = r_u32(mode_address);
                w_u32(mode_address + 4, ((texture_page & 0x3FF) >> 6) | 0xE1000450);
                head_tag = r_u32(ordering_address);
                w_u32(mode_address, (packet_tag & 0xFF000000) | (head_tag & 0x00FFFFFF));
                head_tag = r_u32(ordering_address);
                w_u32(ordering_address, (head_tag & 0xFF000000) | (mode_address & 0x00FFFFFF));
                texture_page += 128;
                mode_offset += 32;
            }
        }
    }
    return 0;
}


uint32 abst_draw_demo2_page_counter(uint32 actor_address)
{
    uint32 red;
    uint32 green;
    uint32 blue;
    uint32 phase;

    FUNCTION_MARKER(0x800CECB4, "abst");
    red = 86;
    if (r_u32(actor_address + 0x3830) == 3)
    {
        phase = r_u32(actor_address + 0x3828);
        red = 86 - (uint32)((sint32)(phase * 86) / 8);
        green = 137 - (uint32)((sint32)(phase * 137) / 8);
        blue = 116 - (uint32)((sint32)(phase * 116) / 8);
    }
    else
    {
        green = 137;
        blue = 116;
    }
    set_ui_text_position(145, 202, 16);
    set_ui_text_color(red, green, blue);
    {
        uint32 text_arguments[1];
        text_arguments[0] = r_u32(actor_address + 0x7878);
        draw_ui_text(0x800D1EB8, text_arguments, 1);
    }
    set_ui_text_position(156, 202, 16);
    set_ui_text_color(red, green, blue);
    draw_ui_text(0x800D1EBC, NULL, 0);
    set_ui_text_position(167, 202, 16);
    set_ui_text_color(red, green, blue);
    {
        uint32 text_arguments[1];
        text_arguments[0] = 2;
        return draw_ui_text(0x800D1EB8, text_arguments, 1);
    }
}


uint32 abst_load_menu_texture(uint32 texture_hash)
{
    uint32 index;
    uint32 record_address;
    uint32 sector;
    uint32 bytes;
    uint32 allocation;
    uint32 matched;

    FUNCTION_MARKER(0x800C935C, "abst");
    sector = 0;
    bytes = 0;
    matched = 0;
    record_address = 0x800C5A20;
    for (index = 0; index < 100; ++index)
    {
        if (r_u32(record_address) == texture_hash)
        {
            matched = 1;
            sector = r_u32(record_address + 4);
            bytes = r_u32(record_address + 8);
        }
        record_address += 12;
    }
    if (!matched)
    {
        return diagnostic_print(0x800D1A40);
    }
    allocation = allocate_heap2_block(bytes);
    load_briefing_archive_extent(sector, bytes, allocation);
    load_texture(allocation, texture_hash);
    diagnostic_print(0x800D1A24);
    return free_heap2_block(allocation);
}

uint32 abst_load_demo1_texture(uint32 texture_hash)
{
    uint32 index;
    uint32 record_address;
    uint32 sector;
    uint32 bytes;
    uint32 allocation;
    uint32 matched;

    FUNCTION_MARKER(0x800CCE64, "abst");
    sector = 0;
    bytes = 0;
    matched = 0;
    record_address = 0x800C5F80;
    for (index = 0; index < 100; ++index)
    {
        if (r_u32(record_address) == texture_hash)
        {
            matched = 1;
            sector = r_u32(record_address + 4);
            bytes = r_u32(record_address + 8);
        }
        record_address += 12;
    }
    if (!matched)
    {
        return diagnostic_print(0x800D1E04);
    }
    allocation = allocate_heap2_block(bytes);
    load_briefing_archive_extent(sector, bytes, allocation);
    load_texture(allocation, texture_hash);
    diagnostic_print(0x800D1DE8);
    return free_heap2_block(allocation);
}

uint32 abst_load_demo2_texture(uint32 texture_hash)
{
    uint32 index;
    uint32 record_address;
    uint32 sector;
    uint32 bytes;
    uint32 allocation;
    uint32 matched;

    FUNCTION_MARKER(0x800D025C, "abst");
    sector = 0;
    bytes = 0;
    matched = 0;
    record_address = 0x800C64B0;
    for (index = 0; index < 100; ++index)
    {
        if (r_u32(record_address) == texture_hash)
        {
            matched = 1;
            sector = r_u32(record_address + 4);
            bytes = r_u32(record_address + 8);
        }
        record_address += 12;
    }
    if (!matched)
    {
        return diagnostic_print(0x800D1F14);
    }
    allocation = allocate_heap2_block(bytes);
    load_briefing_archive_extent(sector, bytes, allocation);
    load_texture(allocation, texture_hash);
    diagnostic_print(0x800D1EF8);
    return free_heap2_block(allocation);
}


uint32 abst_draw_logo(uint32 actor_address, uint32 ordering_address)
{
    sint32 count;
    sint32 phase;
    uint32 animated;
    uint32 frame;
    uint32 source_address;
    uint32 vector_address;
    uint32 line_address;
    uint32 quad_address;
    uint32 mode_address;
    uint32 dx;
    uint32 dy;
    uint32 x0;
    uint32 y0;
    uint32 x1;
    uint32 y1;
    uint32 first_color;
    uint32 second_color;
    uint32 midpoint_x;
    uint32 midpoint_y;
    uint32 vector_x;
    uint32 vector_y;
    uint32 shift;
    uint32 outer_x;
    uint32 inner_x;
    uint32 upper_y;
    uint32 lower_y;
    uint32 packet_tag;
    uint32 head_tag;
    uint32 timer;
    uint32 brightness;
    sint32 result;

    FUNCTION_MARKER(0x800D1090, "abst");
    count = r_s16(0x800C6960);
    frame = r_u32(0x800AE0A0);
    source_address = 0x800C6962;
    vector_address = actor_address + 0x14A8;
    phase = r_s16(actor_address + 0x20);
    line_address = actor_address + frame * 2160 + 0x388;
    quad_address = actor_address + frame * 432 + 0x28;
    if (phase > 0)
    {
        if (phase < count + 16)
        {
            w_u16(actor_address + 0x20, phase + 2);
        }
        else
        {
            w_u16(actor_address + 0x20, 0);
        }
    }
    animated = phase != 0;
    if (!animated)
    {
        phase = 16;
    }
    while (count > 0)
    {
        dx = 0;
        dy = 0;
        if (animated)
        {
            if (phase < 8)
            {
                vector_x = (uint32)r_s16(vector_address);
                vector_y = (uint32)r_s16(vector_address + 2);
                dx = (uint32)((sint32)vector_x >> ((uint32)phase & 31));
                dy = (uint32)((sint32)vector_y >> ((uint32)phase & 31));
                if ((count / 4) * 4 == count - 2)
                {
                    dx = 0 - dx;
                    dy = 0 - dy;
                }
            }
            --phase;
            if (phase < 0)
            {
                break;
            }
        }
        x1 = (uint32)r_s16(source_address + 4);
        y1 = (uint32)r_s16(source_address + 6);
        x1 += dx << 1;
        x0 = (uint32)r_s16(source_address);
        y0 = (uint32)r_s16(source_address + 2);
        second_color = x1 - 160;
        w_u16(line_address + 0x10, x1);
        x0 += dx;
        first_color = x0 - 160;
        y0 += dy;
        y1 += dy << 1;
        w_u16(line_address + 8, x0);
        w_u16(line_address + 0x0A, y0);
        w_u16(line_address + 0x12, y1);
        if ((sint32)first_color < 0)
        {
            first_color = 0 - first_color;
        }
        if ((sint32)second_color < 0)
        {
            second_color = 0 - second_color;
        }
        first_color = 255 - first_color;
        second_color = 255 - second_color;
        if ((sint32)first_color >= 256)
        {
            first_color = 255;
        }
        if ((sint32)second_color >= 256)
        {
            second_color = 255;
        }
        w_u32(line_address + 4, sub_800D102C(first_color, phase));
        w_u32(line_address + 0x0C, sub_800D102C(second_color, phase));
        w_u8(line_address + 3, 4);
        w_u8(line_address + 7, 0x50);
        head_tag = r_u32(ordering_address);
        packet_tag = r_u32(line_address);
        w_u32(line_address, (packet_tag & 0xFF000000) | (head_tag & 0x00FFFFFF));
        head_tag = r_u32(ordering_address);
        w_u32(ordering_address, (head_tag & 0xFF000000) | (line_address & 0x00FFFFFF));
        line_address += 20;
        if ((uint32)(phase - 8) < 6)
        {
            midpoint_x = (uint32)((sint32)(x0 + x1) / 2);
            midpoint_y = (uint32)((sint32)(y0 + y1) / 2);
            vector_y = (uint32)r_s16(vector_address + 2);
            vector_x = (uint32)r_s16(vector_address);
            w_u16(quad_address + 0x18, midpoint_x);
            w_u16(quad_address + 0x1A, midpoint_y);
            w_u32(quad_address + 4, 0);
            w_u32(quad_address + 0x0C, 0);
            w_u32(quad_address + 0x1C, 0);
            w_u32(quad_address + 0x14, 0x00804000);
            w_u8(quad_address + 3, 8);
            shift = (uint32)(phase - 6) & 31;
            dy = (uint32)((sint32)vector_y >> shift);
            dx = (uint32)((sint32)vector_x >> shift);
            w_u8(quad_address + 7, 0x3A);
            outer_x = x1 + dy;
            upper_y = y1 - dx;
            inner_x = x0 - dy;
            lower_y = y0 + dx;
            w_u16(quad_address + 0x10, x0 + dy);
            w_u16(quad_address + 0x0A, upper_y);
            w_u16(quad_address + 0x12, y0 - dx);
            w_u16(quad_address + 0x20, inner_x);
            w_u16(quad_address + 0x22, lower_y);
            w_u16(quad_address + 8, outer_x);
            packet_tag = r_u32(quad_address);
            head_tag = r_u32(ordering_address);
            w_u32(quad_address, (packet_tag & 0xFF000000) | (head_tag & 0x00FFFFFF));
            head_tag = r_u32(ordering_address);
            w_u32(ordering_address, (head_tag & 0xFF000000) | (quad_address & 0x00FFFFFF));
            quad_address += 36;
            w_u16(quad_address + 0x10, x1 - dy);
            w_u16(quad_address + 0x0A, upper_y);
            w_u16(quad_address + 0x12, y1 + dx);
            w_u16(quad_address + 0x18, midpoint_x);
            w_u16(quad_address + 8, outer_x);
            w_u16(quad_address + 0x1A, midpoint_y);
            w_u16(quad_address + 0x20, inner_x);
            w_u16(quad_address + 0x22, lower_y);
            w_u32(quad_address + 4, 0);
            w_u32(quad_address + 0x0C, 0);
            w_u32(quad_address + 0x1C, 0);
            w_u32(quad_address + 0x14, 0x00804000);
            w_u8(quad_address + 3, 8);
            w_u8(quad_address + 7, 0x3A);
            packet_tag = r_u32(quad_address);
            head_tag = r_u32(ordering_address);
            w_u32(quad_address, (packet_tag & 0xFF000000) | (head_tag & 0x00FFFFFF));
            head_tag = r_u32(ordering_address);
            w_u32(ordering_address, (head_tag & 0xFF000000) | (quad_address & 0x00FFFFFF));
            quad_address += 36;
        }
        vector_address += 4;
        --count;
        source_address += 8;
    }
    frame = r_u32(0x800AE0A0);
    mode_address = actor_address + frame * 8 + 0x1468;
    w_u32(mode_address + 4, 0xE1000620);
    w_u8(mode_address + 3, 1);
    packet_tag = r_u32(mode_address);
    head_tag = r_u32(ordering_address);
    w_u32(mode_address, (packet_tag & 0xFF000000) | (head_tag & 0x00FFFFFF));
    head_tag = r_u32(ordering_address);
    w_u32(ordering_address, (head_tag & 0xFF000000) | (mode_address & 0x00FFFFFF));
    result = r_s16(actor_address + 0x20);
    if (result)
    {
        return (uint32)result;
    }
    timer = r_u16(actor_address + 0x24);
    if (r_u32(actor_address + 0x1658))
    {
        brightness = 160;
    }
    else
    {
        brightness = (uint32)((sint32)(timer << 16) >> 14);
    }
    if (r_s16(actor_address + 0x24) == 40)
    {
        w_u32(actor_address + 0x1658, 1);
    }
    frame = r_u32(0x800AE0A0);
    return draw_textured_sprite(actor_address + frame * 432 + 0x28, 106, 126, 0x3F37, (brightness << 8) | (brightness << 16), ordering_address);
}


uint32 abst_draw_character_menu(uint32 actor_address, uint32 ordering_address)
{
    uint32 record_address;
    uint32 packet_offset;
    uint32 packet_address;
    uint32 shadow_address;
    uint32 mode_address;
    uint32 frame;
    uint32 index;
    uint32 shadow_index;
    uint32 any_visible;
    uint32 value;
    uint32 first;
    uint32 second;
    uint32 third;
    uint32 fourth;
    uint32 palette_x;
    uint32 palette_y;
    uint32 packet_tag;
    uint32 head_tag;
    uint32 coordinate;
    sint32 offset;
    uint32 result;

    FUNCTION_MARKER(0x800CA24C, "abst");
    record_address = actor_address;
    packet_offset = 0x1A4;
    any_visible = 0;
    for (index = 0; index < 8; ++index)
    {
        if (r_s16(record_address + 0x270) == 1)
        {
            frame = r_u32(0x800AE0A0);
            packet_address = actor_address + packet_offset + frame * 20u;
            w_u32(packet_address + 4, 0x00808080);
            value = r_u32(record_address + 0x274);
            any_visible = 1;
            w_u32(packet_address + 8, value);
            value = r_u32(record_address + 0x278);
            w_u8(packet_address + 0x0C, 0);
            w_u32(packet_address + 0x10, value);
            w_u8(packet_address + 0x0D, r_u16(record_address + 0x27E));
            palette_y = r_u16(record_address + 0x282);
            palette_x = r_u16(record_address + 0x280);
            w_u8(packet_address + 3, 4);
            packet_tag = r_u32(packet_address);
            w_u8(packet_address + 7, 0x64);
            frame = r_u32(0x800AE0A0);
            shadow_address = actor_address + packet_offset + frame * 80u + 40;
            w_u16(packet_address + 0x0E, (palette_y << 6) | ((palette_x >> 4) & 0x3F));
            head_tag = r_u32(ordering_address);
            w_u32(packet_address, (packet_tag & 0xFF000000) | (head_tag & 0x00FFFFFF));
            head_tag = r_u32(ordering_address);
            w_u32(ordering_address, (head_tag & 0xFF000000) | (packet_address & 0x00FFFFFF));
            for (shadow_index = 0; shadow_index < 8; shadow_index += 2)
            {
                first = r_u32(packet_address);
                second = r_u32(packet_address + 4);
                third = r_u32(packet_address + 8);
                fourth = r_u32(packet_address + 0x0C);
                w_u32(shadow_address, first);
                w_u32(shadow_address + 4, second);
                w_u32(shadow_address + 8, third);
                w_u32(shadow_address + 0x0C, fourth);
                value = r_u32(packet_address + 0x10);
                w_u32(shadow_address + 0x10, value);
                w_u32(shadow_address + 4, 0x64000000);
                offset = r_s8(0x800C5F30 + shadow_index);
                coordinate = r_u16(shadow_address + 8);
                w_u16(shadow_address + 8, coordinate + (uint32)offset);
                offset = r_s8(0x800C5F31 + shadow_index);
                coordinate = r_u16(shadow_address + 0x0A);
                w_u16(shadow_address + 0x0A, coordinate + (uint32)offset);
                packet_tag = r_u32(shadow_address);
                head_tag = r_u32(ordering_address);
                w_u32(shadow_address, (packet_tag & 0xFF000000) | (head_tag & 0x00FFFFFF));
                head_tag = r_u32(ordering_address);
                w_u32(ordering_address, (head_tag & 0xFF000000) | (shadow_address & 0x00FFFFFF));
                shadow_address += 20;
            }
            packet_offset += 224;
            record_address += 224;
        }
    }
    if (!any_visible)
    {
        return 0;
    }
    w_u32(actor_address + 0x1A0, 0xE100041D);
    w_u8(actor_address + 0x19F, 1);
    mode_address = actor_address + 0x19C;
    packet_tag = r_u32(mode_address);
    head_tag = r_u32(ordering_address);
    w_u32(mode_address, (packet_tag & 0xFF000000) | (head_tag & 0x00FFFFFF));
    head_tag = r_u32(ordering_address);
    result = mode_address & 0x00FFFFFF;
    w_u32(ordering_address, (head_tag & 0xFF000000) | result);
    return result;
}

uint32 abst_update_character_actor(uint32 actor_address)
{
    uint32 value;
    uint32 frame;
    uint32 ordering_address;
    uint32 procedure;
    sint32 fade;

    FUNCTION_MARKER(0x800CACB4, "abst");
    if (r_u32(actor_address + 0x8C4))
    {
        value = r_u32(actor_address + 0x8BC) + 1u;
        w_u32(actor_address + 0x8BC, value);
    }
    abst_update_character_menu_palette(actor_address);
    frame = r_u32(0x800AE0A0);
    ordering_address = r_u32(0x800B4358 + (frame << 2));
    abst_draw_character_menu(actor_address, ordering_address);
    abst_handle_character_menu(actor_address);
    if (!r_u32(actor_address + 0x8D8))
    {
        if (r_s32(actor_address + 0x8B8) >= 160)
        {
            w_u32(actor_address + 0x8D8, 1);
        }
    }
    value = r_u32(actor_address + 0x8B8);
    fade = r_s32(actor_address + 0x8BC);
    ++value;
    w_u32(actor_address + 0x8B8, value);
    if (fade >= 72)
    {
        procedure = r_u32(actor_address + 0x24);
        gcl_exec_procedure(procedure, 0, 0);
        return request_actor_destruction(actor_address);
    }
    return value;
}

uint32 abst_create_demo_loader(void)
{
    uint32 request_id;
    uint32 script_address;
    uint32 actor_address;

    FUNCTION_MARKER(0x800C6D48, "abst");
    request_id = gcl_next_integer();
    script_address = gcl_next_parameter();
    queue_demo_request(request_id, script_address, 2);
    actor_address = actor_new(1, 32);
    if (actor_address)
    {
        actor_set_named(actor_address, 0x800C6D10, 0, 0x800D19DC);
    }
    return actor_address;
}

uint32 abst_update_logo_actor(uint32 actor_address)
{
    uint32 frame;
    uint32 ordering_address;
    uint32 value;
    uint32 completion_address;
    sint32 phase;
    sint32 status;

    FUNCTION_MARKER(0x800D167C, "abst");
    w_u32(0x8009FBB0, 3);
    frame = r_u32(0x800AE0A0);
    phase = r_s16(actor_address + 0x22);
    ordering_address = r_u32(0x800B4358 + (frame << 2));
    if (phase < 256)
    {
        abst_draw_logo(actor_address, ordering_address);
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
        abst_draw_logo(actor_address, ordering_address);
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
    abst_draw_logo(actor_address, ordering_address);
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

void abst_initialize_logo_vectors(uint32 actor_address)
{
    uint32 previous_address;
    uint32 current_address;
    uint32 output_address;
    uint32 first;
    uint32 second;
    sint32 count;
    sint32 value;

    FUNCTION_MARKER(0x800D1824, "abst");
    previous_address = 0x800C6962;
    count = r_s16(0x800C6960);
    w_u16(0x1F800004, 0);
    output_address = actor_address + 0x14A8;
    current_address = 0x800C6968;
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

sint32 abst_load_character_actor(uint32 actor_address, uint32 script_address)
{
    uint32 parameter;
    uint32 value;
    uint32 index;
    uint32 record_address;
    uint32 logo_address;

    FUNCTION_MARKER(0x800CAD88, "abst");
    w_u32(actor_address + 0x20, 0x800B2D60);
    w_u32(actor_address + 0x8A8, 256);
    w_u32(0x800AE130, script_address);
    w_u32(actor_address + 0x8A4, 832);
    w_u32(actor_address + 0x8AC, 832);
    w_u32(actor_address + 0x8B0, 275);
    if (gcl_get_option(0x61))
    {
        parameter = gcl_next_parameter();
        value = gcl_parameter_to_int(parameter);
        w_u32(actor_address + 0x8D4, value);
        diagnostic_print(0x800D1DA0, value);
        if (r_u32(actor_address + 0x8D4) - 1u >= 2)
        {
            diagnostic_print(0x800D1DB0);
        }
    }
    else
    {
        w_u32(actor_address + 0x8D4, 0xFFFFFFFF);
    }
    if (gcl_get_option(0x65))
    {
        parameter = gcl_next_parameter();
        value = gcl_parameter_to_int(parameter);
        w_u32(actor_address + 0x24, value);
    }
    else
    {
        w_u32(actor_address + 0x24, 0xFFFFFFFF);
    }
    record_address = actor_address;
    for (index = 0; index < 8; ++index)
    {
        parameter = gcl_next_parameter();
        value = gcl_parameter_to_string(parameter);
        w_u32(record_address + 0x26C, value);
        w_u16(record_address + 0x270, 0);
        abst_initialize_character_font(actor_address, index);
        record_address += 0xE0;
    }
    for (index = 0; index < 8; ++index)
    {
        abst_update_character_text_region(actor_address, index);
    }
    w_u32(actor_address + 0x8CC, 0);
    logo_address = abst_create_logo_actor(actor_address + 0x8CC);
    w_u32(actor_address + 0x8B4, logo_address);
    w_u32(actor_address + 0x8B8, 0);
    w_u32(actor_address + 0x8C4, 0);
    w_u32(actor_address + 0x8BC, 0);
    w_u32(actor_address + 0x8C8, 0);
    w_u32(actor_address + 0x8D8, 0);
    return 0;
}

uint32 abst_update_character_text_region(uint32 actor_address, uint32 index)
{
    uint32 region_address;
    uint32 text_address;
    uint32 font_address;
    uint32 table_address;
    uint32 mode;
    uint32 width;
    uint32 coordinate;
    sint32 height;

    FUNCTION_MARKER(0x800CA0E8, "abst");
    region_address = actor_address + index * 224u;
    text_address = r_u32(region_address + 0x26C);
    if (!text_address)
    {
        return index << 1;
    }
    font_address = actor_address + index * 44u + 0x28;
    table_address = 0x800C5ED0 + index * 12u;
    font_draw_text(font_address, text_address);
    font_upload_buffer(font_address);
    font_upload_palette(xport_guest_ref(font_address));
    w_u16(region_address + 0x278, r_u8(font_address + 7));
    w_u16(region_address + 0x27A, r_u16(font_address + 0x1E) - 1u);
    mode = r_u32(table_address);
    if (mode == 0)
    {
        w_u16(region_address + 0x274, r_u16(table_address + 4));
        w_u16(region_address + 0x276, r_u16(table_address + 6));
    }
    else if (mode == 1)
    {
        width = r_u8(font_address + 7);
        coordinate = r_u16(table_address + 4);
        w_u16(region_address + 0x274, coordinate - (width >> 1));
        height = r_s16(font_address + 0x1E);
        coordinate = r_u16(table_address + 6);
        w_u16(region_address + 0x276, coordinate - (uint32)(height / 2));
    }
    w_u32(region_address + 0x26C, 0);
    w_u16(region_address + 0x270, 1);
    return region_address;
}

uint32 abst_create_logo_actor(uint32 completion_address)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D1918, "abst");
    actor_address = actor_new(1, 5728);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D167C, 0x800D1810, 0x800D1FE0);
    w_u16(actor_address + 0x20, 1);
    w_u16(actor_address + 0x22, 0);
    w_u16(actor_address + 0x24, 0);
    w_u32(actor_address + 0x1658, 0);
    w_u32(actor_address + 0x165C, completion_address);
    w_u32(0x8009FBB0, 3);
    function_80034b24(0xFF0000FE, 0);
    function_80034b24(0x01FFFF0B, 0);
    function_8003483c(0, 63, 15);
    abst_initialize_logo_vectors(actor_address);
    return actor_address;
}

uint32 abst_update_character_menu_palette(uint32 actor_address)
{
    uint32 index;
    uint32 phase;
    uint32 color;
    uint32 product;
    uint32 state;
    uint32 disc;
    uint32 selected;
    uint32 result;

    FUNCTION_MARKER(0x800CA4D0, "abst");
    for (index = 0; index < 8; ++index)
    {
        set_font_array_28_palette(actor_address, index, 0);
    }
    if (r_u32(actor_address + 0x8C4))
    {
        phase = r_u32(actor_address + 0x8BC);
        if ((sint32)phase >= 65)
        {
            return phase << 1;
        }
        product = phase * 25u;
        color = 25u - (uint32)((sint32)product / 64);
        return set_font_array_28_palette(actor_address, 6, (color << 10) | (color << 5) | color);
    }
    result = r_u32(actor_address + 0x8D8);
    if (!result)
    {
        return result;
    }
    state = r_u32(actor_address + 0x8C8);
    if (state > 10)
    {
        return 0;
    }
    switch (state)
    {
        case 0:
        case 1:
        case 2:
            disc = r_u32(actor_address + 0x8D4);
            if (disc == 1)
            {
                selected = 0;
            }
            else if (disc == 2)
            {
                selected = 2;
            }
            else
            {
                return 2;
            }
            break;
        case 3:
        case 4:
            disc = r_u32(actor_address + 0x8D4);
            if (disc == 1)
            {
                set_font_array_28_palette(actor_address, 1, 0x6739);
            }
            else if (disc == 2)
            {
                set_font_array_28_palette(actor_address, 3, 0x6739);
            }
            selected = 4;
            break;
        case 5:
        case 6:
        case 7:
        case 8:
            selected = 5;
            break;
        case 9:
            selected = 6;
            break;
        default:
            selected = 7;
            break;
    }
    return set_font_array_28_palette(actor_address, selected, 0x6739);
}





uint32 abst_initialize_texture_quad(uint32 texture_hash, uint32 packet_address, uint32 x0, uint32 y0, uint32 x1, uint32 y1, uint32 semi_transparent, uint32 mode)
{
    uint32 texture_address;
    uint32 u;
    uint32 v;
    uint32 width;
    uint32 height;
    uint32 right;
    uint32 bottom;
    uint32 result;

    FUNCTION_MARKER(0x800C94D8, "abst");
    initialize_black_textured_quad(packet_address, x0, y0, x1, y1, semi_transparent);
    texture_address = find_texture(texture_hash);
    if (mode > 3)
    {
        return 3;
    }
    u = r_u8(texture_address + 8);
    width = r_u8(texture_address + 0x0A);
    v = r_u8(texture_address + 9);
    height = r_u8(texture_address + 0x0B);
    right = u + width + (mode < 2 ? 1u : 0u);
    w_u8(packet_address + 0x0D, v);
    w_u8(packet_address + 0x15, v);
    bottom = v + height + ((mode == 0 || mode == 2) ? 1u : 0u);
    w_u8(packet_address + 0x0C, u);
    w_u8(packet_address + 0x14, right);
    w_u8(packet_address + 0x1C, u);
    w_u8(packet_address + 0x1D, bottom);
    w_u8(packet_address + 0x24, right);
    w_u8(packet_address + 0x25, bottom);
    w_u16(packet_address + 0x16, r_u16(texture_address + 4));
    result = r_u16(texture_address + 6);
    w_u16(packet_address + 0x0E, result);
    return result;
}

uint32 abst_draw_page_counter(uint32 actor_address)
{
    uint32 red;
    uint32 green;
    uint32 blue;
    uint32 phase;

    FUNCTION_MARKER(0x800C7FC8, "abst");
    red = 86;
    if (r_u32(actor_address + 0x3800) == 3)
    {
        phase = r_u32(actor_address + 0x37F8);
        red = 86u - (uint32)((sint32)(phase * 86u) / 8);
        green = 137u - (uint32)((sint32)(phase * 137u) / 8);
        blue = 116u - (uint32)((sint32)(phase * 116u) / 8);
    }
    else
    {
        green = 137;
        blue = 116;
    }
    set_ui_text_position(145, 202, 16);
    set_ui_text_color(red, green, blue);
    {
        uint32 text_arguments[1];
        text_arguments[0] = r_u32(actor_address + 0x7848);
        draw_ui_text(0x800D19E4, text_arguments, 1);
    }
    set_ui_text_position(156, 202, 16);
    set_ui_text_color(red, green, blue);
    draw_ui_text(0x800D19E8, NULL, 0);
    set_ui_text_position(167, 202, 16);
    set_ui_text_color(red, green, blue);
    {
        uint32 text_arguments[1];
        text_arguments[0] = 2;
        return draw_ui_text(0x800D19E4, text_arguments, 1);
    }
}

uint32 abst_update_text_region(uint32 actor_address, uint32 index)
{
    uint32 result;
    uint32 region_address;
    uint32 font_address;
    uint32 text_address;
    uint32 coordinate_address;
    uint32 coordinate;

    FUNCTION_MARKER(0x800C6F4C, "abst");
    result = index * 516u;
    region_address = actor_address + result;
    text_address = r_u32(region_address + 0x968);
    if (!text_address)
    {
        return result;
    }
    font_address = actor_address + index * 44u + 0x2F4;
    font_draw_text(font_address, text_address);
    font_upload_buffer(font_address);
    font_upload_palette(xport_guest_ref(font_address));
    w_u16(region_address + 0x978, 256);
    w_u16(region_address + 0x97A, r_u16(font_address + 0x1E) - 1u);
    coordinate_address = 0x800C59A0 + index * 8u;
    w_u16(region_address + 0x970, r_u16(coordinate_address));
    coordinate = r_u16(coordinate_address + 2);
    w_u16(region_address + 0x984, 128);
    w_u16(region_address + 0x972, coordinate);
    w_u16(region_address + 0x986, r_u16(font_address + 0x1E) - 1u);
    w_u16(region_address + 0x974, r_u16(coordinate_address) + 256u);
    coordinate = r_u16(coordinate_address + 2);
    w_u32(region_address + 0x968, 0);
    w_u16(region_address + 0x96C, 1);
    w_u16(region_address + 0x976, coordinate);
    return 1;
}

uint32 abst_copy_menu_packets(uint32 actor_address)
{
    uint32 bank;
    uint32 index;
    uint32 count;
    uint32 source_address;
    uint32 destination_address;
    uint32 table_address;
    uint32 coordinate_address;
    uint32 frame;
    uint32 block;
    uint32 first;
    uint32 second;
    uint32 third;
    uint32 fourth;

    FUNCTION_MARKER(0x800C7AAC, "abst");
    for (bank = 0; bank < 2; ++bank)
    {
        source_address = actor_address + (bank ? 0x148 : 0x30);
        coordinate_address = actor_address + (bank ? 0x2CC : 0x2B0);
        count = bank ? 9 : 7;
        frame = r_u32(0x800AE0A0);
        table_address = r_u32(actor_address + (bank ? 0x2C : 0x28));
        destination_address = r_u32(table_address + (frame << 2) + 0x40);
        for (index = 0; index < count; ++index)
        {
            for (block = 0; block < 32; block += 16)
            {
                first = r_u32(source_address + block);
                second = r_u32(source_address + block + 4);
                third = r_u32(source_address + block + 8);
                fourth = r_u32(source_address + block + 12);
                w_u32(destination_address + block, first);
                w_u32(destination_address + block + 4, second);
                w_u32(destination_address + block + 8, third);
                w_u32(destination_address + block + 12, fourth);
            }
            first = r_u32(source_address + 32);
            second = r_u32(source_address + 36);
            w_u32(destination_address + 32, first);
            w_u32(destination_address + 36, second);
            source_address += 40;
            first = r_u16(coordinate_address);
            coordinate_address += 4;
            w_u16(destination_address, first);
            destination_address += 40;
        }
    }
    return 0;
}

uint32 abst_set_font_palette(uint32 actor_address, uint32 font_index, uint32 color)
{
    uint32 font_address;

    FUNCTION_MARKER(0x800C7A4C, "abst");
    font_address = actor_address + font_index * 44u + 0x2F4;
    font_set_palette(xport_guest_ref(font_address), 0, color, 0);
    return font_upload_palette(xport_guest_ref(font_address));
}

uint32 abst_set_secondary_font_palette(uint32 actor_address, uint32 font_index, uint32 color)
{
    uint32 font_address;

    FUNCTION_MARKER(0x800CBB14, "abst");
    font_address = actor_address + font_index * 44u + 0x2CC;
    font_set_palette(xport_guest_ref(font_address), 0, color, 0);
    return font_upload_palette(xport_guest_ref(font_address));
}

uint32 abst_create_actor(uint32 script_address)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800C9F08, "abst");
    w_u32(0x800ADB44, r_u32(0x800ADB44) | 0x004A6000);
    actor_address = actor_new(1, 30804);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800C8138, 0x800C92BC, 0x800D1AF4);
    if (abst_load_actor(actor_address, script_address) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 abst_create_character_actor(uint32 script_address)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800CAF04, "abst");
    w_u32(0x800ADB44, r_u32(0x800ADB44) | 0x004A6000);
    actor_address = actor_new(1, 2268);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800CACB4, 0x800CAD80, 0x800D1DC4);
    if (abst_load_character_actor(actor_address, script_address) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 abst_create_demo1_actor(uint32 script_address)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800CDA04, "abst");
    w_u32(0x800ADB44, r_u32(0x800ADB44) | 0x004A6000);
    actor_address = actor_new(1, 23984);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800CC090, 0x800CCDC4, 0x800D1EAC);
    if (abst_load_demo1_actor(actor_address, script_address) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 abst_create_demo2_actor(uint32 script_address)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D0E58, "abst");
    w_u32(0x800ADB44, r_u32(0x800ADB44) | 0x004A6000);
    actor_address = actor_new(1, 30852);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800CEE24, 0x800D01BC, 0x800D1FD4);
    if (abst_load_demo2_actor(actor_address, script_address) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 abst_destroy_actor_resources(uint32 actor_address)
{
    uint32 primitive_address;
    uint32 font_address;
    uint32 buffer_address;
    uint32 rectangle_reference;
    uint32 index;

    FUNCTION_MARKER(0x800C92BC, "abst");
    primitive_address = r_u32(actor_address + 0x28);
    if (primitive_address)
    {
        graphics_dequeue_primitive(primitive_address);
        graphics_free_primitive(primitive_address);
    }
    primitive_address = r_u32(actor_address + 0x2C);
    if (primitive_address)
    {
        graphics_dequeue_primitive(primitive_address);
        graphics_free_primitive(primitive_address);
    }
    font_address = actor_address + 0x2F4;
    for (index = 0; index < 24; ++index)
    {
        buffer_address = read_record_word_28(font_address);
        rectangle_reference = r_u32(font_address + 8);
        free_heap_block(2, buffer_address);
        release_font_rectangle(rectangle_reference);
        font_address += 44;
    }
    return 0;
}

uint32 abst_destroy_demo1_resources(uint32 actor_address)
{
    uint32 primitive_address;
    uint32 font_address;
    uint32 buffer_address;
    uint32 rectangle_reference;
    uint32 index;

    FUNCTION_MARKER(0x800CCDC4, "abst");
    primitive_address = r_u32(actor_address + 0x2C);
    if (primitive_address)
    {
        graphics_dequeue_primitive(primitive_address);
        graphics_free_primitive(primitive_address);
    }
    primitive_address = r_u32(actor_address + 0x30);
    if (primitive_address)
    {
        graphics_dequeue_primitive(primitive_address);
        graphics_free_primitive(primitive_address);
    }
    font_address = actor_address + 0x2CC;
    for (index = 0; index < 12; ++index)
    {
        buffer_address = read_record_word_28(font_address);
        rectangle_reference = r_u32(font_address + 8);
        free_heap_block(2, buffer_address);
        release_font_rectangle(rectangle_reference);
        font_address += 44;
    }
    return 0;
}

uint32 abst_destroy_demo2_resources(uint32 actor_address)
{
    uint32 primitive_address;
    uint32 font_address;
    uint32 buffer_address;
    uint32 rectangle_reference;
    uint32 index;

    FUNCTION_MARKER(0x800D01BC, "abst");
    primitive_address = r_u32(actor_address + 0x2C);
    if (primitive_address)
    {
        graphics_dequeue_primitive(primitive_address);
        graphics_free_primitive(primitive_address);
    }
    primitive_address = r_u32(actor_address + 0x30);
    if (primitive_address)
    {
        graphics_dequeue_primitive(primitive_address);
        graphics_free_primitive(primitive_address);
    }
    font_address = actor_address + 0x324;
    for (index = 0; index < 24; ++index)
    {
        buffer_address = read_record_word_28(font_address);
        rectangle_reference = r_u32(font_address + 8);
        free_heap_block(2, buffer_address);
        release_font_rectangle(rectangle_reference);
        font_address += 44;
    }
    return 0;
}


uint32 abst_initialize_demo1_texture_quad(uint32 texture_hash, uint32 packet_address, uint32 x0, uint32 y0, uint32 x1, uint32 y1, uint32 semi_transparent, uint32 mode)
{
    uint32 texture_address;
    uint32 u;
    uint32 v;
    uint32 width;
    uint32 height;
    uint32 right;
    uint32 bottom;
    uint32 result;

    FUNCTION_MARKER(0x800CCFE0, "abst");
    initialize_black_textured_quad(packet_address, x0, y0, x1, y1, semi_transparent);
    texture_address = find_texture(texture_hash);
    if (mode > 3)
    {
        return 3;
    }
    u = r_u8(texture_address + 8);
    width = r_u8(texture_address + 0x0A);
    v = r_u8(texture_address + 9);
    height = r_u8(texture_address + 0x0B);
    right = u + width + (mode < 2 ? 1u : 0u);
    w_u8(packet_address + 0x0D, v);
    w_u8(packet_address + 0x15, v);
    bottom = v + height + ((mode == 0 || mode == 2) ? 1u : 0u);
    w_u8(packet_address + 0x0C, u);
    w_u8(packet_address + 0x14, right);
    w_u8(packet_address + 0x1C, u);
    w_u8(packet_address + 0x1D, bottom);
    w_u8(packet_address + 0x24, right);
    w_u8(packet_address + 0x25, bottom);
    w_u16(packet_address + 0x16, r_u16(texture_address + 4));
    result = r_u16(texture_address + 6);
    w_u16(packet_address + 0x0E, result);
    return result;
}

uint32 abst_initialize_demo2_texture_quad(uint32 texture_hash, uint32 packet_address, uint32 x0, uint32 y0, uint32 x1, uint32 y1, uint32 semi_transparent, uint32 mode)
{
    uint32 texture_address;
    uint32 u;
    uint32 v;
    uint32 width;
    uint32 height;
    uint32 right;
    uint32 bottom;
    uint32 result;

    FUNCTION_MARKER(0x800D03D8, "abst");
    initialize_black_textured_quad(packet_address, x0, y0, x1, y1, semi_transparent);
    texture_address = find_texture(texture_hash);
    if (mode > 3)
    {
        return 3;
    }
    u = r_u8(texture_address + 8);
    width = r_u8(texture_address + 0x0A);
    v = r_u8(texture_address + 9);
    height = r_u8(texture_address + 0x0B);
    right = u + width + (mode < 2 ? 1u : 0u);
    w_u8(packet_address + 0x0D, v);
    w_u8(packet_address + 0x15, v);
    bottom = v + height + ((mode == 0 || mode == 2) ? 1u : 0u);
    w_u8(packet_address + 0x0C, u);
    w_u8(packet_address + 0x14, right);
    w_u8(packet_address + 0x1C, u);
    w_u8(packet_address + 0x1D, bottom);
    w_u8(packet_address + 0x24, right);
    w_u8(packet_address + 0x25, bottom);
    w_u16(packet_address + 0x16, r_u16(texture_address + 4));
    result = r_u16(texture_address + 6);
    w_u16(packet_address + 0x0E, result);
    return result;
}

uint32 abst_update_demo1_text_region(uint32 actor_address, uint32 index)
{
    uint32 result;
    uint32 region_address;
    uint32 font_address;
    uint32 text_address;
    uint32 coordinate_address;
    uint32 coordinate;

    FUNCTION_MARKER(0x800CB100, "abst");
    result = index * 516u;
    region_address = actor_address + result;
    text_address = r_u32(region_address + 0x700);
    if (!text_address)
    {
        return result;
    }
    font_address = actor_address + index * 44u + 0x2CC;
    font_draw_text(font_address, text_address);
    font_upload_buffer(font_address);
    font_upload_palette(xport_guest_ref(font_address));
    w_u16(region_address + 0x710, 256);
    w_u16(region_address + 0x712, r_u16(font_address + 0x1E) - 1u);
    coordinate_address = 0x800C5F38 + index * 8u;
    w_u16(region_address + 0x708, r_u16(coordinate_address));
    coordinate = r_u16(coordinate_address + 2);
    w_u16(region_address + 0x71C, 256);
    w_u16(region_address + 0x70A, coordinate);
    w_u16(region_address + 0x71E, r_u16(font_address + 0x1E) - 1u);
    w_u16(region_address + 0x70C, r_u16(coordinate_address) + 256u);
    coordinate = r_u16(coordinate_address + 2);
    w_u32(region_address + 0x700, 0);
    w_u16(region_address + 0x704, 1);
    w_u16(region_address + 0x70E, coordinate);
    return 1;
}

uint32 abst_update_demo2_text_region(uint32 actor_address, uint32 index)
{
    uint32 result;
    uint32 region_address;
    uint32 font_address;
    uint32 text_address;
    uint32 coordinate_address;
    uint32 coordinate;

    FUNCTION_MARKER(0x800CDC38, "abst");
    result = index * 516u;
    region_address = actor_address + result;
    text_address = r_u32(region_address + 0x998);
    if (!text_address)
    {
        return result;
    }
    font_address = actor_address + index * 44u + 0x324;
    font_draw_text(font_address, text_address);
    font_upload_buffer(font_address);
    font_upload_palette(xport_guest_ref(font_address));
    w_u16(region_address + 0x9A8, 256);
    w_u16(region_address + 0x9AA, r_u16(font_address + 0x1E) - 1u);
    coordinate_address = 0x800C6430 + index * 8u;
    w_u16(region_address + 0x9A0, r_u16(coordinate_address));
    coordinate = r_u16(coordinate_address + 2);
    w_u16(region_address + 0x9B4, 128);
    w_u16(region_address + 0x9A2, coordinate);
    w_u16(region_address + 0x9B6, r_u16(font_address + 0x1E) - 1u);
    w_u16(region_address + 0x9A4, r_u16(coordinate_address) + 256u);
    coordinate = r_u16(coordinate_address + 2);
    w_u32(region_address + 0x998, 0);
    w_u16(region_address + 0x99C, 1);
    w_u16(region_address + 0x9A6, coordinate);
    return 1;
}


uint32 abst_copy_demo1_menu_packets(uint32 actor_address)
{
    uint32 bank;
    uint32 index;
    uint32 count;
    uint32 source_address;
    uint32 destination_address;
    uint32 table_address;
    uint32 coordinate_address;
    uint32 frame;
    uint32 block;
    uint32 first;
    uint32 second;
    uint32 third;
    uint32 fourth;

    FUNCTION_MARKER(0x800CBB74, "abst");
    for (bank = 0; bank < 2; ++bank)
    {
        source_address = actor_address + (bank ? 0x124 : 0x34);
        coordinate_address = actor_address + (bank ? 0x2A4 : 0x28C);
        count = bank ? 9 : 6;
        frame = r_u32(0x800AE0A0);
        table_address = r_u32(actor_address + (bank ? 0x30 : 0x2C));
        destination_address = r_u32(table_address + (frame << 2) + 0x40);
        for (index = 0; index < count; ++index)
        {
            for (block = 0; block < 32; block += 16)
            {
                first = r_u32(source_address + block);
                second = r_u32(source_address + block + 4);
                third = r_u32(source_address + block + 8);
                fourth = r_u32(source_address + block + 12);
                w_u32(destination_address + block, first);
                w_u32(destination_address + block + 4, second);
                w_u32(destination_address + block + 8, third);
                w_u32(destination_address + block + 12, fourth);
            }
            first = r_u32(source_address + 32);
            second = r_u32(source_address + 36);
            w_u32(destination_address + 32, first);
            w_u32(destination_address + 36, second);
            source_address += 40;
            first = r_u16(coordinate_address);
            coordinate_address += 4;
            w_u16(destination_address, first);
            destination_address += 40;
        }
    }
    return 0;
}

uint32 abst_initialize_frame_geometry(uint32 actor_address, uint32 x, uint32 y, uint32 width, uint32 height, uint32 color, uint32 style)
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

    FUNCTION_MARKER(0x800C7BD8, "abst");
    packet_address = actor_address + 0x148;
    flag_address = actor_address + 0x2CC;
    for (index = 0; index < 9; ++index)
    {
        w_u32(flag_address, 512);
        w_u8(packet_address + 4, color);
        w_u8(packet_address + 5, color);
        w_u8(packet_address + 6, color);
        packet_address += 40;
        flag_address += 4;
    }
    packet_address = actor_address + 0x148;
    if (style == 0)
    {
        x_left = x - 8u;
        x_inner = x;
        x_right = x + width;
        x_outer = x_right + 8u;
        y_top = y - 8u;
        y_inner = y;
        y_bottom = y + height;
        y_outer = y_bottom + 8u;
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
        x_left = x - 6u;
        x_inner = x + 2u;
        x_right = x + width - 2u;
        x_outer = x + width + 6u;
        y_top = y - 6u;
        y_inner = y + 2u;
        y_bottom = y + height - 2u;
        y_outer = y + height + 6u;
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


uint32 abst_initialize_demo1_frame_geometry(uint32 actor_address, uint32 x, uint32 y, uint32 width, uint32 height, uint32 color, uint32 style)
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

    FUNCTION_MARKER(0x800CBCA0, "abst");
    packet_address = actor_address + 0x124;
    flag_address = actor_address + 0x2A4;
    for (index = 0; index < 9; ++index)
    {
        w_u32(flag_address, 512);
        w_u8(packet_address + 4, color);
        w_u8(packet_address + 5, color);
        w_u8(packet_address + 6, color);
        packet_address += 40;
        flag_address += 4;
    }
    packet_address = actor_address + 0x124;
    if (style == 0)
    {
        x_left = x - 8u;
        x_inner = x;
        x_right = x + width;
        x_outer = x_right + 8u;
        y_top = y - 8u;
        y_inner = y;
        y_bottom = y + height;
        y_outer = y_bottom + 8u;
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
        x_left = x - 6u;
        x_inner = x + 2u;
        x_right = x + width - 2u;
        x_outer = x + width + 6u;
        y_top = y - 6u;
        y_inner = y + 2u;
        y_bottom = y + height - 2u;
        y_outer = y + height + 6u;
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

uint32 abst_initialize_demo2_frame_geometry(uint32 actor_address, uint32 x, uint32 y, uint32 width, uint32 height, uint32 color, uint32 style)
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

    FUNCTION_MARKER(0x800CE8C4, "abst");
    packet_address = actor_address + 0x174;
    flag_address = actor_address + 0x2FC;
    for (index = 0; index < 9; ++index)
    {
        w_u32(flag_address, 512);
        w_u8(packet_address + 4, color);
        w_u8(packet_address + 5, color);
        w_u8(packet_address + 6, color);
        packet_address += 40;
        flag_address += 4;
    }
    packet_address = actor_address + 0x174;
    if (style == 0)
    {
        x_left = x - 8u;
        x_inner = x;
        x_right = x + width;
        x_outer = x_right + 8u;
        y_top = y - 8u;
        y_inner = y;
        y_bottom = y + height;
        y_outer = y_bottom + 8u;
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
        x_left = x - 6u;
        x_inner = x + 2u;
        x_right = x + width - 2u;
        x_outer = x + width + 6u;
        y_top = y - 6u;
        y_inner = y + 2u;
        y_bottom = y + height - 2u;
        y_outer = y + height + 6u;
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

/* Native file selection retains the character menu's requested disc */
uint32 abst_handle_character_menu(uint32 actor_address)
{
    uint32 state;
    uint32 pressed;
    uint32 requested_disc;
    uint32 diagnostic_disc;
    uint32 counter;
    sint32 detected_disc;

    state = r_u32(actor_address + 0x8C8);
    pressed = r_u16(r_u32(actor_address + 0x20) + 2);
    switch (state)
    {
    case 0:
    case 1:
    case 2:
    case 3:
        w_u32(actor_address + 0x8C8, 4);
        w_u32(actor_address + 0x8C0, 0);
        return 0;
    case 4:
        if (!r_u32(actor_address + 0x8D8) || !(pressed & 0x800))
            return 0;
        w_u32(actor_address + 0x8C8, 5);
        diagnostic_print(0x800D1BD8);
        function_8003483c(0, 63, 32);
        w_u32(actor_address + 0x8C0, 0);
        return 0;
    case 5:
    case 6:
    case 7:
    case 8:
        w_u32(actor_address + 0x8C8, 8);
        requested_disc = r_u32(actor_address + 0x8D4);
        detected_disc = load_native_disc_resources(requested_disc == 1 || requested_disc == 2 ? requested_disc : 0);
        diagnostic_disc = r_u32(actor_address + 0x8D4);
        diagnostic_print(0x800D1CE0, detected_disc, diagnostic_disc);
        requested_disc = r_u32(actor_address + 0x8D4);
        if (requested_disc == 1)
        {
            if (detected_disc == 0)
            {
                diagnostic_print(0x800D1CFC);
                w_u32(actor_address + 0x8C8, 9);
                w_u32(0x800AF370, 0);
                return 0;
            }
            diagnostic_print(0x800D1D10);
        }
        else if (requested_disc == 2)
        {
            if (detected_disc == 1)
            {
                diagnostic_print(0x800D1D28);
                w_u32(actor_address + 0x8C8, 9);
                w_u32(0x800AF370, 1);
                return 0;
            }
            diagnostic_print(0x800D1D3C);
        }
        else
            return detected_disc < 0 ? 0xFFFFFFFF : 0;
        w_u32(actor_address + 0x8C8, 10);
        w_u32(actor_address + 0x8D0, 0);
        return 0xFFFFFFFF;
    case 9:
        w_u32(actor_address + 0x8C4, 1);
        w_u32(actor_address + 0x8CC, 1);
        diagnostic_print(0x800D1D54);
        return 1;
    case 10:
        counter = r_u32(actor_address + 0x8D0);
        w_u32(actor_address + 0x8D0, counter + 1);
        diagnostic_print(0x800D1D60);
        if (r_s32(actor_address + 0x8D0) >= 30)
            w_u32(actor_address + 0x8C8, 0);
        return 0;
    default:
        return 0;
    }
}
