#include "select.h"
#include "psx.h"

uint32 select_act(uint32 actor_address, uint32 incoming_s3)
{
    uint32 buttons;
    uint32 remaining;
    sint32 direction;

    FUNCTION_MARKER(0x800C5A70, "select");
    buttons = r_u16(0x800B2D40);
    if (buttons & 0x5000)
    {
        direction = buttons & 0x1000 ? -1 : 1;
        if (r_s32(actor_address + 0x34) == direction)
        {
            remaining = r_u32(actor_address + 0x30) - 1;
            w_u32(actor_address + 0x30, remaining);
            if ((sint32)remaining < 0)
            {
                select_change_selection(actor_address, direction, 0x800B2D40, incoming_s3);
                w_u32(actor_address + 0x30, 2);
            }
        }
        else
        {
            select_change_selection(actor_address, direction, 0x800B2D40, incoming_s3);
            w_u32(actor_address + 0x30, 10);
            w_u32(actor_address + 0x34, direction);
        }
    }
    else
        w_u32(actor_address + 0x34, 0);
    if (r_u16(0x800B2D42) & 0x20)
    {
        gcl_exec_procedure(r_u32(actor_address + 0x28), 0, NULL);
        request_actor_destruction(actor_address);
    }
    reset_ui_text();
    set_ui_text_position(160, 120, 2);
    return draw_ui_text(r_u32(actor_address + 0x24), NULL, 0);
}

uint32 select_match_message_codes(uint32 message_id, uint32 candidate_count, uint32 codes_address)
{
    uint32 message_storage;
    uint32 message_address;
    uint32 remaining;
    uint32 code;
    uint32 index;
    uint32 result;

    FUNCTION_MARKER(0x800C71B0, "select");
    remaining = find_current_message(message_id & 0xFFFF, xport_host_ref(&message_storage));
    if (remaining)
        message_address = xport_load_le32(&message_storage);
    result = 0xFFFFFFFF;
    while ((sint32)remaining > 0)
    {
        code = r_u16(message_address + 4);
        for (index = 0; (sint32)index < (sint32)candidate_count; ++index)
        {
            if (code == r_u16(codes_address + index * 2))
            {
                result = index;
                w_u32(0x800C7D04, r_u16(message_address + 6));
            }
        }
        --remaining;
        message_address += 20;
    }
    return result;
}

uint32 select_build_dynamic_segment(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address)
{
    uint16 first[4];
    uint16 second[4];
    uint16 *vector;
    uint32 group;
    uint32 word;
    uint32 address;
    uint32 left_address;
    uint32 lane;
    uint32 value;
    uint32 right;
    uint32 mask;
    sint32 first_y;
    sint32 second_y;
    sint32 height;
    sint32 y;

    FUNCTION_MARKER(0x800C72A0, "select");
    if (matrix_address)
    {
        set_transform_matrix(xport_guest_ref(matrix_address));
        transform_short_vectors(xport_guest_ref(first_address), xport_host_ref(first), 1);
        transform_short_vectors(xport_guest_ref(second_address), xport_host_ref(second), 1);
    }
    else
    {
        for (group = 0; group < 2; ++group)
        {
            vector = group ? second : first;
            for (word = 0; word < 2; ++word)
            {
                address = (group ? second_address : first_address) + word * 4;
                left_address = address + 3;
                lane = left_address & 3;
                value = r_masked_u32(left_address & 0xFFFFFFFC, (1 << (lane + 1)) - 1);
                value <<= (3 - lane) * 8;
                lane = address & 3;
                right = r_masked_u32(address & 0xFFFFFFFC, (0xF << lane) & 0xF);
                mask = 0xFFFFFFFF >> (lane * 8);
                value = (value & ~mask) | (right >> (lane * 8));
                vector[word * 2] = (uint16)value;
                vector[word * 2 + 1] = (uint16)(value >> 16);
            }
        }
    }
    first_y = (sint16)first[1];
    second_y = (sint16)second[1];
    height = first_y - second_y;
    y = second_y;
    if (height <= 0)
    {
        y = first_y;
        height = -height;
    }
    w_u16(destination_address, first[0]);
    w_u16(destination_address + 2, first[2]);
    w_u16(destination_address + 8, second[0]);
    w_u16(destination_address + 12, (uint32)y);
    w_u16(destination_address + 4, (uint32)y);
    w_u16(destination_address + 14, (uint32)height);
    w_u16(destination_address + 6, (uint32)height);
    w_u16(destination_address + 10, second[2]);
    return normalize_dynamic_segment(destination_address, destination_address);
}

uint32 select_destroy_actors_for_arrays(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result)
{
    uint32 entry_address;
    uint32 index;
    uint32 resource_address;
    uint32 result;

    FUNCTION_MARKER(0x800C7560, "select");
    if (incoming_result)
    {
        entry_address = 0x800C04EC;
        for (index = 0; index < 16; ++index)
        {
            if (r_u32(entry_address))
            {
                resource_address = r_u32(entry_address + 8);
                if (resource_address & 0x80000000)
                    result = address_in_stride16_array(resource_address, stride16_count, stride16_first);
                else
                    result = cached_address_in_stride48_array(resource_address, stride48_count, stride48_first);
                if (result)
                    request_actor_destruction(r_u32(entry_address));
            }
            entry_address += 16;
        }
    }
    result = r_u32(0x800A1B98);
    if (result)
    {
        entry_address = 0x800C05EC;
        for (index = 0; index < 8; ++index)
        {
            result = r_u32(entry_address);
            if (result)
            {
                resource_address = r_u32(entry_address + 8);
                result = cached_address_in_stride48_array(resource_address, stride48_count, stride48_first);
                if (result)
                    result = request_actor_destruction(r_u32(entry_address));
            }
            entry_address += 16;
        }
    }
    return result;
}

uint32 select_option_vector_or(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address)
{
    uint32 parameter_address;

    FUNCTION_MARKER(0x800C7100, "select");
    if (gcl_get_option(option & 0xFF))
    {
        parameter_address = gcl_next_parameter();
        return gcl_parameter_to_vector(parameter_address, vector_address);
    }
    w_u16(vector_address, default_x);
    w_u16(vector_address + 2, default_y);
    w_u16(vector_address + 4, default_z);
    return 0;
}

uint32 select_option_vector(uint32 option, uint32 vector_address)
{
    FUNCTION_MARKER(0x800C7180, "select");
    return select_option_vector_or(option & 0xFF, 0, 0, 0, vector_address);
}

uint32 select_option_u16_or(uint32 option, uint32 default_value)
{
    uint32 parameter_address;

    FUNCTION_MARKER(0x800C7094, "select");
    parameter_address = gcl_get_option(option & 0xFF);
    if (parameter_address)
        return gcl_parameter_to_int(parameter_address) & 0xFFFF;
    return default_value & 0xFFFF;
}

uint32 select_option_u16(uint32 option)
{
    FUNCTION_MARKER(0x800C70DC, "select");
    return select_option_u16_or(option & 0xFF, 0) & 0xFFFF;
}

uint32 select_option_integer(uint32 option)
{
    FUNCTION_MARKER(0x800C7070, "select");
    return gcl_option_integer_or(option & 0xFF, 0);
}

uint32 select_initialize_editor(uint32 actor_address)
{
    uint32 value;

    FUNCTION_MARKER(0x800C6EF8, "select");
    value = select_option_integer(101);
    w_u32(actor_address + 0x40, value);
    select_initialize_draw_packets(actor_address);
    /* Original file hooks 14BE8, 14BF0 and 14BF8 only return zero */
    return_zero();
    return_zero();
    return_zero();
    select_restore_record_bank(actor_address, r_u32(actor_address + 0x28));
    value = r_u32(0x800ADB44);
    w_u32(actor_address + 0x20, value);
    value = r_u32(0x800AE1D0);
    w_u32(0x800AE1D0, value | 0x20000000);
    return 0;
}

uint32 select_create_editor(uint32 unused_argument, uint32 unused_context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800C6F98, "select");
    actor_address = actor_new(3, 0x8D4);
    if (!actor_address)
        return 0;
    actor_set_named(actor_address, 0x800C654C, 0x800C6E44, 0x800C7AD8);
    if ((sint32)select_initialize_editor(actor_address) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 select_swap_record_backward(uint32 records_address, uint32 index, uint32 incoming_result)
{
    uint32 address;
    sint32 previous_first;
    sint32 previous_second;
    sint32 first;
    sint32 second;

    FUNCTION_MARKER(0x800C63FC, "select");
    if ((sint32)index <= 0)
        return incoming_result;
    address = records_address + index * 2;
    previous_first = r_s8(address - 2);
    previous_second = r_s8(address - 1);
    first = r_s8(address);
    second = r_s8(address + 1);
    w_u8(address - 2, (uint32)first);
    w_u8(address - 1, (uint32)second);
    w_u8(address, (uint32)previous_first);
    w_u8(address + 1, (uint32)previous_second);
    return address;
}

uint32 select_update_editor(uint32 actor_address)
{
    uint32 records_address;
    uint32 record_address;
    uint32 state;
    uint32 pressed;
    uint32 held;
    uint32 value;
    uint32 other;
    uint32 index;
    uint32 selection;
    uint32 old_bank;
    uint32 total;
    uint32 group;
    uint32 row;
    uint32 label;
    uint32 first;
    uint32 second;
    uint32 format_address;
    uint32 object_address;
    uint32 result;

    FUNCTION_MARKER(0x800C654C, "select");
    records_address = actor_address + (r_u32(actor_address + 0x3C) ? 0x4C : 0x70);
    state = r_u32(actor_address + 0x24);
    if (state == 0)
    {
        pressed = r_u16(0x800B2D42);
        if (pressed & 4)
        {
            value = r_u32(actor_address + 0x38);
            if ((sint32)value > 0)
                w_u32(actor_address + 0x38, value - 1);
        }
        if (pressed & 8)
        {
            value = r_u32(actor_address + 0x38);
            if ((sint32)value < 15)
                w_u32(actor_address + 0x38, value + 1);
        }
        index = r_u32(actor_address + 0x38);
        held = r_u16(0x800B2D40);
        record_address = records_address + index * 2;
        if (held & 0x2000)
        {
            value = r_u8(record_address + 1);
            if (value < 127)
                w_u8(record_address + 1, value + 1);
        }
        if (held & 0x8000)
        {
            value = r_u8(record_address + 1);
            if (value)
                w_u8(record_address + 1, value - 1);
        }
        if (r_u32(actor_address + 0x3C))
        {
            if (held & 0x1000)
                w_u8(record_address, 127);
            if (held & 0x4000)
                w_u8(record_address, 0);
        }
        else
        {
            if (held & 0x1000)
            {
                value = r_u8(record_address);
                if (value < 255)
                    w_u8(record_address, value + 1);
            }
            if (held & 0x4000)
            {
                value = r_u8(record_address);
                if (value)
                    w_u8(record_address, value - 1);
            }
        }
        held = r_u16(0x800B2D40);
        if (held & 2)
        {
            w_u32(actor_address + 0x2C, 0);
            w_u32(actor_address + 0x24, 2);
        }
        if (held & 1)
        {
            w_u32(actor_address + 0x2C, 0);
            w_u32(actor_address + 0x24, 3);
        }
        pressed = r_u16(0x800B2D42);
        if (pressed & 0x10)
            w_u32(actor_address + 0x3C, r_u32(actor_address + 0x3C) ^ 1);
        if (pressed & 0x80)
            select_print_record_banks(actor_address);
        if (pressed & 0x20)
        {
            result = create_vibration_actor(actor_address + 0x4C, 1);
            w_u32(actor_address + 0x48, result);
            result = create_vibration_actor(actor_address + 0x70, 2);
            w_u32(actor_address + 0x48, result);
            w_u32(actor_address + 0x24, 1);
            w_u32(actor_address + 0x34, 0);
            w_u32(actor_address + 0x30, 0);
            record_address = actor_address + 0x4C;
            for (index = 0; index < 16; ++index)
            {
                value = r_u8(record_address + 1);
                if (!value && !r_u8(record_address))
                    break;
                other = r_u32(actor_address + 0x30);
                w_u32(actor_address + 0x30, other + value);
                record_address += 2;
            }
            total = 0;
            record_address = actor_address + 0x70;
            for (index = 0; index < 16; ++index)
            {
                value = r_u8(record_address + 1);
                if (!value && !r_u8(record_address))
                    break;
                total += value;
                record_address += 2;
            }
            if ((sint32)r_u32(actor_address + 0x30) < (sint32)total)
                w_u32(actor_address + 0x30, total);
        }
    }
    else if (state == 1)
    {
        if (r_u16(0x800B2D42) & 0x40)
            w_u32(actor_address + 0x30, 0xFFFFFFFF);
        value = r_u32(actor_address + 0x34);
        other = r_u32(actor_address + 0x30) - 1;
        w_u32(actor_address + 0x34, value + 1);
        w_u32(actor_address + 0x30, other);
        if ((sint32)other < 0)
        {
            w_u32(actor_address + 0x24, 0);
            w_u32(actor_address + 0x34, 0);
        }
    }
    else if (state == 2)
    {
        if (!(r_u16(0x800B2D40) & 2))
            w_u32(actor_address + 0x24, 0);
        else
        {
            pressed = r_u16(0x800B2D42);
            if (pressed & 0x9000)
                w_u32(actor_address + 0x2C, r_u32(actor_address + 0x2C) - 1);
            if (pressed & 0x6000)
                w_u32(actor_address + 0x2C, r_u32(actor_address + 0x2C) + 1);
            selection = r_u32(actor_address + 0x2C);
            if ((sint32)selection < 0)
            {
                w_u32(actor_address + 0x2C, 3);
                selection = r_u32(actor_address + 0x2C);
            }
            if ((sint32)selection >= 4)
                w_u32(actor_address + 0x2C, 0);
            if (pressed & 0x20)
            {
                selection = r_u32(actor_address + 0x2C);
                if (selection == 0)
                    select_insert_record(records_address, r_u32(actor_address + 0x38));
                else if (selection == 1)
                    select_remove_record(records_address, r_u32(actor_address + 0x38));
                else if (selection == 2)
                {
                    select_swap_record_forward(records_address, r_u32(actor_address + 0x38));
                    value = r_u32(actor_address + 0x38);
                    if ((sint32)value < 15)
                        w_u32(actor_address + 0x38, value + 1);
                }
                else if (selection == 3)
                {
                    select_swap_record_backward(records_address, r_u32(actor_address + 0x38), 3);
                    value = r_u32(actor_address + 0x38);
                    if ((sint32)value > 0)
                        w_u32(actor_address + 0x38, value - 1);
                }
            }
            set_ui_text_position(230, 160, 0);
            draw_ui_text(0x800C7B5C, NULL, 0);
            for (index = 0; index < 4; ++index)
            {
                value = r_u32(actor_address + 0x2C);
                set_ui_text_position(value == index ? 230 : 238, 172 + index * 8, 0);
                label = r_u32(0x800C5988 + index * 4);
                draw_ui_text(label, NULL, 0);
            }
        }
    }
    else if (state == 3)
    {
        if (!(r_u16(0x800B2D40) & 1))
            w_u32(actor_address + 0x24, 0);
        else
        {
            pressed = r_u16(0x800B2D42);
            if (pressed & 0x1000)
                w_u32(actor_address + 0x2C, r_u32(actor_address + 0x2C) - 1);
            if (pressed & 0x4000)
                w_u32(actor_address + 0x2C, r_u32(actor_address + 0x2C) + 1);
            selection = r_u32(actor_address + 0x2C);
            if ((sint32)selection < 0)
            {
                w_u32(actor_address + 0x2C, 4);
                selection = r_u32(actor_address + 0x2C);
            }
            if ((sint32)selection >= 5)
                w_u32(actor_address + 0x2C, 0);
            if (!r_u32(actor_address + 0x2C))
            {
                old_bank = r_u32(actor_address + 0x28);
                if ((pressed & 0x8000) && (sint32)old_bank > 0)
                    w_u32(actor_address + 0x28, old_bank - 1);
                if (pressed & 0x2000)
                {
                    value = r_u32(actor_address + 0x28);
                    if ((sint32)value < 31)
                        w_u32(actor_address + 0x28, value + 1);
                }
                if (old_bank != r_u32(actor_address + 0x28))
                {
                    select_copy_record_bank(actor_address, old_bank);
                    select_restore_record_bank(actor_address, r_u32(actor_address + 0x28));
                }
            }
            if (pressed & 0x20)
            {
                selection = r_u32(actor_address + 0x2C);
                switch (selection)
                {
                case 1:
                    select_copy_records(actor_address + 0x4C, actor_address + 0x894);
                    break;
                case 2:
                    select_copy_records(actor_address + 0x70, actor_address + 0x8B4);
                    break;
                case 3:
                    select_copy_records(actor_address + 0x894, actor_address + 0x4C);
                    break;
                case 4:
                    select_copy_records(actor_address + 0x8B4, actor_address + 0x70);
                    break;
                }
                w_u32(actor_address + 0x24, 0);
            }
            set_ui_text_position(230, 160, 0);
            draw_ui_text(0x800C7B68, NULL, 0);
            value = r_u32(actor_address + 0x2C);
            set_ui_text_position(value == 0 ? 230 : 238, 172, 0);
            label = r_u32(0x800C5998);
            value = r_u32(actor_address + 0x28);
            {
                uint32 text_arguments[2];
                text_arguments[0] = label;
                text_arguments[1] = value;
                draw_ui_text(0x800C7B74, text_arguments, 2);
            }
            for (index = 1; index < 5; ++index)
            {
                value = r_u32(actor_address + 0x2C);
                set_ui_text_position(value == index ? 230 : 238, 172 + index * 8, 0);
                label = r_u32(0x800C5998 + index * 4);
                draw_ui_text(label, NULL, 0);
            }
        }
    }
    set_ui_text_position(32, 16, 0);
    draw_ui_text(0x800C7B7C, NULL, 0);
    draw_ui_text(0x800C7B9C, NULL, 0);
    draw_ui_text(0x800C7BB8, NULL, 0);
    draw_ui_text(0x800C7BD4, NULL, 0);
    draw_ui_text(0x800C7BF0, NULL, 0);
    set_ui_text_position(168, 24, 0);
    draw_ui_text(0x800C7C08, NULL, 0);
    draw_ui_text(0x800C7C20, NULL, 0);
    draw_ui_text(0x800C7C38, NULL, 0);
    draw_ui_text(0x800C7C50, NULL, 0);
    draw_ui_text(0x800C7C68, NULL, 0);
    set_ui_text_position(32, 64, 0);
    value = r_u32(actor_address + 0x3C);
    {
        uint32 text_arguments[1];
        text_arguments[0] = 2 - value;
        draw_ui_text(0x800C7C80, text_arguments, 1);
    }
    for (group = 0; group < 2; ++group)
    {
        for (row = 0; row < 8; ++row)
        {
            index = group * 8 + row;
            record_address = records_address + index * 2;
            set_ui_text_position(32 + group * 100, 160 + row * 8, 0);
            value = r_u32(actor_address + 0x38);
            format_address = value == index ? 0x800C7C9C : 0x800C7CAC;
            first = r_u8(record_address);
            second = r_u8(record_address + 1);
            {
                uint32 text_arguments[3];
                text_arguments[0] = index;
                text_arguments[1] = first;
                text_arguments[2] = second;
                draw_ui_text(format_address, text_arguments, 3);
            }
        }
    }
    select_draw_record_graphs(actor_address);
    if (r_u16(0x800B2D42) & 0x200)
    {
        object_address = r_u32(actor_address + 0x40);
        if (object_address)
            gcl_exec_procedure(object_address, 0, NULL);
        request_actor_destruction(actor_address);
    }
    result = r_u32(0x800ADB44) | 0x4A2000;
    w_u32(0x800ADB44, result);
    return result;
}

uint32 select_initialize_draw_packets(uint32 actor_address)
{
    uint32 buffer_address;
    uint32 source_address;
    uint32 destination_address;
    uint32 group;
    uint32 index;
    uint32 tag;
    uint32 color;
    uint32 first_position;
    uint32 second_position;

    FUNCTION_MARKER(0x800C5C78, "select");
    buffer_address = allocate_heap2_block(0x460);
    w_u32(actor_address + 0x44, buffer_address);
    if (!buffer_address)
        report_assertion(0x800C7AD8, 93);
    for (group = 0; group < 2; ++group)
    {
        source_address = buffer_address + group * 0x200;
        destination_address = source_address + 0x100;
        for (index = 0; index < 16; ++index)
        {
            w_u8(source_address + 3, 3);
            w_u8(source_address + 7, 96);
            tag = r_u32(source_address);
            color = r_u32(source_address + 4);
            first_position = r_u32(source_address + 8);
            second_position = r_u32(source_address + 12);
            w_u32(destination_address, tag);
            w_u32(destination_address + 4, color);
            w_u32(destination_address + 8, first_position);
            w_u32(destination_address + 12, second_position);
            source_address += 16;
            destination_address += 16;
        }
    }
    w_u8(buffer_address + 0x403, 3);
    w_u8(buffer_address + 0x407, 64);
    w_u16(buffer_address + 0x408, 16);
    w_u16(buffer_address + 0x40A, 155);
    w_u16(buffer_address + 0x40C, 320);
    w_u16(buffer_address + 0x40E, 155);
    w_u8(buffer_address + 0x404, 0);
    w_u8(buffer_address + 0x405, 180);
    w_u8(buffer_address + 0x406, 0);
    tag = r_u32(buffer_address + 0x400);
    color = r_u32(buffer_address + 0x404);
    first_position = r_u32(buffer_address + 0x408);
    second_position = r_u32(buffer_address + 0x40C);
    w_u32(buffer_address + 0x430, tag);
    w_u32(buffer_address + 0x434, color);
    w_u32(buffer_address + 0x438, first_position);
    w_u32(buffer_address + 0x43C, second_position);
    w_u8(buffer_address + 0x413, 3);
    w_u8(buffer_address + 0x417, 64);
    w_u16(buffer_address + 0x418, 16);
    w_u16(buffer_address + 0x41A, 70);
    w_u16(buffer_address + 0x41C, 320);
    w_u16(buffer_address + 0x41E, 70);
    w_u8(buffer_address + 0x414, 180);
    w_u8(buffer_address + 0x415, 0);
    w_u8(buffer_address + 0x416, 0);
    tag = r_u32(buffer_address + 0x410);
    color = r_u32(buffer_address + 0x414);
    first_position = r_u32(buffer_address + 0x418);
    second_position = r_u32(buffer_address + 0x41C);
    w_u32(buffer_address + 0x440, tag);
    w_u32(buffer_address + 0x444, color);
    w_u32(buffer_address + 0x448, first_position);
    w_u32(buffer_address + 0x44C, second_position);
    w_u8(buffer_address + 0x423, 3);
    w_u8(buffer_address + 0x427, 64);
    w_u16(buffer_address + 0x428, 16);
    w_u16(buffer_address + 0x42A, 155);
    w_u16(buffer_address + 0x42C, 16);
    w_u16(buffer_address + 0x42E, 70);
    w_u8(buffer_address + 0x424, 0);
    w_u8(buffer_address + 0x425, 0);
    w_u8(buffer_address + 0x426, 180);
    tag = r_u32(buffer_address + 0x420);
    color = r_u32(buffer_address + 0x424);
    first_position = r_u32(buffer_address + 0x428);
    second_position = r_u32(buffer_address + 0x42C);
    w_u32(buffer_address + 0x450, tag);
    w_u32(buffer_address + 0x454, color);
    w_u32(buffer_address + 0x458, first_position);
    w_u32(buffer_address + 0x45C, second_position);
    return tag;
}

uint32 select_draw_record_graphs(uint32 actor_address)
{
    uint32 frame;
    uint32 buffer_address;
    uint32 packet_address;
    uint32 ordering_address;
    uint32 records_address;
    uint32 group;
    uint32 index;
    uint32 x;
    uint32 width;
    uint32 amplitude;
    uint32 tag;
    uint32 head;
    uint32 selected;

    FUNCTION_MARKER(0x800C5E54, "select");
    for (group = 0; group < 2; ++group)
    {
        frame = r_u32(0x800AE0A0);
        buffer_address = r_u32(actor_address + 0x44);
        packet_address = buffer_address + (frame << 8) + group * 0x200;
        if (group == 0)
            ordering_address = r_u32(0x800B4358 + frame * 4);
        records_address = actor_address + (group ? 0x70 : 0x4C);
        x = 16;
        for (index = 0; index < 16; ++index)
        {
            selected = r_u32(actor_address + 0x38) == index;
            if (selected)
                selected = r_u32(actor_address + 0x3C) == (group ? 0 : 1);
            if (selected)
            {
                w_u8(packet_address + 4, group ? 200 : 0);
                w_u8(packet_address + 5, 80);
                w_u8(packet_address + 6, group ? 0 : 200);
            }
            else
            {
                w_u8(packet_address + 4, group ? 180 : 100);
                w_u8(packet_address + 5, 180);
                w_u8(packet_address + 6, group ? 100 : 180);
            }
            w_u16(packet_address + 8, x);
            width = r_u8(records_address + 1);
            w_u16(packet_address + 12, width);
            amplitude = r_u8(records_address);
            x += width;
            w_u16(packet_address + 14, 1);
            w_u16(packet_address + 10, 155 - amplitude / 3);
            tag = r_u32(packet_address);
            head = r_u32(ordering_address);
            w_u32(packet_address, (tag & 0xFF000000) | (head & 0xFFFFFF));
            head = r_u32(ordering_address);
            w_u32(ordering_address, (head & 0xFF000000) | (packet_address & 0xFFFFFF));
            records_address += 2;
            packet_address += 16;
        }
    }
    frame = r_u32(0x800AE0A0);
    buffer_address = r_u32(actor_address + 0x44);
    packet_address = buffer_address + 0x400 + frame * 48;
    x = r_u32(actor_address + 0x34) + 16;
    w_u16(packet_address + 0x2C, x);
    w_u16(packet_address + 0x28, x);
    for (index = 0; index < 3; ++index)
    {
        tag = r_u32(packet_address);
        head = r_u32(ordering_address);
        w_u32(packet_address, (tag & 0xFF000000) | (head & 0xFFFFFF));
        head = r_u32(ordering_address);
        w_u32(ordering_address, (head & 0xFF000000) | (packet_address & 0xFFFFFF));
        packet_address += 16;
    }
    return 0;
}

uint32 select_print_record_banks(uint32 actor_address)
{
    uint32 group;
    uint32 index;
    uint32 records_address;
    uint32 first;
    uint32 second;

    FUNCTION_MARKER(0x800C60FC, "select");
    diagnostic_print(0x800C7AE4);
    for (group = 0; group < 2; ++group)
    {
        diagnostic_print(group ? 0x800C7B1C : 0x800C7B08);
        records_address = actor_address + (group ? 0x70 : 0x4C);
        for (index = 0; index < 16; ++index)
        {
            first = r_u8(records_address);
            if (!first && !r_u8(records_address + 1))
                break;
            second = r_u8(records_address + 1);
            diagnostic_print(0x800C7B10, first, second);
            records_address += 2;
        }
        diagnostic_print(0x800C7B18);
    }
    diagnostic_print(0x800C7B24);
    for (group = 0; group < 2; ++group)
    {
        diagnostic_print(0x800C7B08);
        records_address = actor_address + (group ? 0x70 : 0x4C);
        for (index = 0; index < 16; ++index)
        {
            if (!r_u8(records_address) && !r_u8(records_address + 1))
            {
                diagnostic_print(0x800C7B4C, 0, 0);
                break;
            }
            second = r_u8(records_address + 1);
            first = r_u8(records_address);
            diagnostic_print(0x800C7B50, first, second);
            records_address += 2;
        }
        if (group == 0)
            diagnostic_print(0x800C7B18);
    }
    return diagnostic_print(0x800C7B58);
}

uint32 select_change_selection(uint32 actor_address, uint32 delta, uint32 incoming_s2, uint32 incoming_s3)
{
    uint32 selected;
    uint32 scanned;
    uint32 label_address;
    uint32 procedure;
    uint32 parameter_address;
    uint32 result;

    FUNCTION_MARKER(0x800C59AC, "select");
    label_address = incoming_s3;
    procedure = incoming_s2;
    selected = r_u32(actor_address + 0x2C) + delta;
    w_u32(actor_address + 0x2C, selected);
    if ((sint32)selected < 0)
        w_u32(actor_address + 0x2C, 0);
    gcl_set_context(r_u32(actor_address + 0x20));
    scanned = 0;
    result = r_u32(actor_address + 0x2C);
    if ((sint32)result >= 0)
    {
        for (;;)
        {
            result = gcl_next_parameter();
            if (!result)
            {
                w_u32(actor_address + 0x2C, scanned);
                break;
            }
            ++scanned;
            parameter_address = gcl_next_parameter();
            label_address = gcl_parameter_to_string(parameter_address);
            parameter_address = gcl_next_parameter();
            result = gcl_parameter_to_int(parameter_address);
            procedure = result;
            if (r_s32(actor_address + 0x2C) < (sint32)scanned)
                break;
        }
    }
    w_u32(actor_address + 0x24, label_address);
    w_u32(actor_address + 0x28, procedure);
    return result;
}

sint32 select_initialize_actor(uint32 actor_address, uint32 incoming_s2, uint32 incoming_s3)
{
    uint32 parameter_address;

    FUNCTION_MARKER(0x800C5B74, "select");
    if (!gcl_get_option(115))
    {
        diagnostic_print(0x800C7A40);
        return -1;
    }
    parameter_address = gcl_next_parameter();
    w_u32(actor_address + 0x20, parameter_address);
    w_u32(actor_address + 0x2C, 0);
    w_u32(actor_address + 0x34, 0);
    select_change_selection(actor_address, 0, incoming_s2, incoming_s3);
    return 0;
}

uint32 select_create_actor(uint32 actor_code, uint32 unused_context, uint32 incoming_s3)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800C5BE4, "select");
    actor_address = actor_new(3, 56);
    if (!actor_address)
        return 0;
    actor_set_named(actor_address, 0x800C5A70, 0, 0x800C7A4C);
    if (select_initialize_actor(actor_address, actor_code, incoming_s3) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 select_remove_record(uint32 records_address, uint32 index)
{
    uint32 address;
    uint32 count;
    sint32 first;
    sint32 second;
    uint32 result;

    FUNCTION_MARKER(0x800C633C, "select");
    address = records_address + index * 2;
    count = 16 - index;
    result = 16;
    while ((sint32)count > 0)
    {
        first = r_s8(address + 2);
        second = r_s8(address + 3);
        w_u8(address, (uint32)first);
        w_u8(address + 1, (uint32)second);
        result = (uint32)first;
        --count;
        address += 2;
    }
    return result;
}

uint32 select_insert_record(uint32 records_address, uint32 index)
{
    uint32 address;
    uint32 count;
    sint32 first;
    sint32 second;
    uint32 result;

    FUNCTION_MARKER(0x800C6378, "select");
    count = 15 - index;
    address = records_address + 30;
    result = 15;
    while ((sint32)count > 0)
    {
        first = r_s8(address - 2);
        second = r_s8(address - 1);
        w_u8(address, (uint32)first);
        w_u8(address + 1, (uint32)second);
        result = (uint32)first;
        --count;
        address -= 2;
    }
    return result;
}

uint32 select_swap_record_forward(uint32 records_address, uint32 index)
{
    uint32 address;
    sint32 next_first;
    sint32 next_second;
    sint32 first;
    sint32 second;

    FUNCTION_MARKER(0x800C63AC, "select");
    if ((sint32)index >= 15)
        return 0;
    address = records_address + index * 2;
    next_first = r_s8(address + 2);
    next_second = r_s8(address + 3);
    first = r_s8(address);
    second = r_s8(address + 1);
    w_u8(address + 2, (uint32)first);
    w_u8(address + 3, (uint32)second);
    w_u8(address, (uint32)next_first);
    w_u8(address + 1, (uint32)next_second);
    return address;
}

uint32 select_copy_record_bank(uint32 actor_address, uint32 bank_index)
{
    uint32 destination_address;
    uint32 source_address;
    uint32 group;
    uint32 index;
    sint32 first;
    sint32 second;

    FUNCTION_MARKER(0x800C6448, "select");
    destination_address = actor_address + (bank_index << 6) + 0x94;
    for (group = 0; group < 2; ++group)
    {
        source_address = actor_address + (group ? 0x70 : 0x4C);
        for (index = 0; index < 16; ++index)
        {
            first = r_s8(source_address);
            second = r_s8(source_address + 1);
            w_u8(destination_address, (uint32)first);
            w_u8(destination_address + 1, (uint32)second);
            source_address += 2;
            destination_address += 2;
        }
    }
    return (uint32)first;
}

uint32 select_restore_record_bank(uint32 actor_address, uint32 bank_index)
{
    uint32 source_address;
    uint32 destination_address;
    uint32 group;
    uint32 index;
    sint32 first;
    sint32 second;

    FUNCTION_MARKER(0x800C64B0, "select");
    source_address = actor_address + (bank_index << 6) + 0x94;
    for (group = 0; group < 2; ++group)
    {
        destination_address = actor_address + (group ? 0x70 : 0x4C);
        for (index = 0; index < 16; ++index)
        {
            first = r_s8(source_address);
            second = r_s8(source_address + 1);
            w_u8(destination_address, (uint32)first);
            w_u8(destination_address + 1, (uint32)second);
            source_address += 2;
            destination_address += 2;
        }
    }
    return (uint32)first;
}

uint32 select_copy_records(uint32 source_address, uint32 destination_address)
{
    uint32 index;
    sint32 first;
    sint32 second;

    FUNCTION_MARKER(0x800C6518, "select");
    for (index = 0; index < 16; ++index)
    {
        first = r_s8(source_address);
        second = r_s8(source_address + 1);
        w_u8(destination_address, (uint32)first);
        w_u8(destination_address + 1, (uint32)second);
        source_address += 2;
        destination_address += 2;
    }
    return (uint32)first;
}



uint32 select_destroy_editor(uint32 actor_address)
{
    uint32 bank;
    uint32 handle;
    uint32 clear_mask;
    uint32 game_flags;
    uint32 input_flags;
    uint32 result;

    FUNCTION_MARKER(0x800C6E44, "select");
    diagnostic_print(0x800C7CD4);
    bank = r_u32(actor_address + 0x28);
    select_copy_record_bank(actor_address, bank);
    handle = (uint32)PCcreat((char *)psx_addr(0x800C7CF4, 13), 0);
    (void)PCwrite((sint32)handle, (char *)psx_addr(actor_address + 0x94, 0x800), 0x800);
    return_zero();
    clear_mask = ~(r_u32(actor_address + 0x20) & 0x004A2000);
    game_flags = r_u32(0x800AE1D0);
    input_flags = r_u32(0x800ADB44);
    w_u32(0x800AE1D0, game_flags & 0xDFFFFFFF);
    result = input_flags & clear_mask;
    w_u32(0x800ADB44, result);
    return result;
}
