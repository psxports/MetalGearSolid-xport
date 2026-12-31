#include "s03d.h"
#include "../batch.h"
#include <stdlib.h>
#include <string.h>

uint32 sub_800DA9C0(uint32 option)
{
    FUNCTION_MARKER(0x800DA9C0, "s03d");
    return gcl_option_integer_or(option & 0xFF, 0);
}

uint32 sub_800DA9E4(uint32 option, uint32 default_value)
{
    uint32 parameter_address;

    FUNCTION_MARKER(0x800DA9E4, "s03d");
    parameter_address = gcl_get_option(option & 0xFF);
    if (parameter_address)
        return gcl_parameter_to_int(parameter_address) & 0xFFFF;
    return default_value & 0xFFFF;
}

uint32 sub_800DAA2C(uint32 option)
{
    FUNCTION_MARKER(0x800DAA2C, "s03d");
    return sub_800DA9E4(option & 0xFF, 0) & 0xFFFF;
}

uint32 sub_800DAA50(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address)
{
    uint32 parameter_address;

    FUNCTION_MARKER(0x800DAA50, "s03d");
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

uint32 sub_800DAAD0(uint32 option, uint32 vector_address)
{
    FUNCTION_MARKER(0x800DAAD0, "s03d");
    return sub_800DAA50(option & 0xFF, 0, 0, 0, vector_address);
}

uint32 sub_800D4E20(void)
{
    FUNCTION_MARKER(0x800D4E20, "s03d");
    return r_u32(0x800DF9D0);
}

uint32 sub_800DAB00(uint32 message_id, uint32 candidate_count, uint32 codes_address)
{
    uint32 message_storage;
    uint32 message_address;
    uint32 remaining;
    uint32 code;
    uint32 index;
    uint32 result;

    FUNCTION_MARKER(0x800DAB00, "s03d");
    remaining = find_current_message(message_id & 0xFFFF, xport_host_ref(&message_storage));
    result = 0xFFFFFFFF;
    if ((sint32)remaining <= 0)
        return result;
    memcpy(&message_address, &message_storage, sizeof(message_address));
    while ((sint32)remaining > 0)
    {
        code = r_u16(message_address + 4);
        for (index = 0; (sint32)index < (sint32)candidate_count; ++index)
        {
            if (code == r_u16(codes_address + index * 2))
            {
                result = index;
                w_u32(0x800DFD30, r_u16(message_address + 6));
            }
        }
        --remaining;
        message_address += 20;
    }
    return result;
}

uint32 sub_800DABF0(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address)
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

    FUNCTION_MARKER(0x800DABF0, "s03d");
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

uint32 sub_800DAEB0(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result)
{
    uint32 entry_address;
    uint32 index;
    uint32 resource_address;
    uint32 result;

    FUNCTION_MARKER(0x800DAEB0, "s03d");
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

sint32 sub_800DBF70(uint32 actor_address, uint32 flags, uint32 duration)
{
    uint32 packets_address;
    uint32 draw_mode;
    uint32 first_word;
    uint32 second_word;
    uint32 third_word;
    uint32 fourth_word;
    uint32 brightness;

    FUNCTION_MARKER(0x800DBF70, "s03d");
    packets_address = allocate_heap2_block(48);
    w_u32(actor_address + 0x24, packets_address);
    if (packets_address == 0)
        return -1;
    draw_mode = (flags & 2) ? 0xE1000220 : 0xE1000240;
    w_u8(packets_address + 3, 1);
    w_u32(packets_address + 4, draw_mode);
    w_u8(packets_address + 11, 1);
    w_u32(packets_address + 12, draw_mode);
    w_u8(packets_address + 19, 3);
    w_u8(packets_address + 23, 0x62);
    w_u16(packets_address + 28, 320);
    w_u16(packets_address + 24, 0);
    w_u16(packets_address + 26, 0);
    w_u16(packets_address + 30, 224);
    first_word = r_u32(packets_address + 16);
    second_word = r_u32(packets_address + 20);
    third_word = r_u32(packets_address + 24);
    fourth_word = r_u32(packets_address + 28);
    w_u32(packets_address + 32, first_word);
    w_u32(packets_address + 36, second_word);
    w_u32(packets_address + 40, third_word);
    w_u32(packets_address + 44, fourth_word);
    brightness = (flags & 1) ? 255 : 0;
    w_u8(packets_address + 20, brightness);
    w_u8(packets_address + 21, brightness);
    w_u8(packets_address + 22, brightness);
    w_u8(packets_address + 36, brightness);
    w_u8(packets_address + 37, brightness);
    w_u8(packets_address + 38, brightness);
    w_u32(actor_address + 0x30, brightness);
    w_u32(actor_address + 0x34, flags);
    w_u32(actor_address + 0x28, duration);
    w_u32(actor_address + 0x2C, 1);
    return 0;
}

uint32 sub_800DBCE4(uint32 actor_address)
{
    uint32 message;
    uint32 flags;
    uint32 frame;
    uint32 packets_address;
    uint32 packet_address;
    uint32 ordering_address;
    uint32 packet_tag;
    uint32 ordering_tag;
    uint32 linked_tag;
    uint32 progress;
    uint32 duration;
    uint32 numerator;
    uint32 brightness;
    uint32 carry;
    uint32 elapsed;
    uint32 updated_progress;
    uint32 remaining_carry;

    FUNCTION_MARKER(0x800DBCE4, "s03d");
    if (r_u32(0x800AE0A8) == 0)
    {
        message = sub_800DAB00(r_u16(actor_address + 0x20), 2, 0x800C6328);
        if (message == 0)
            return request_actor_destruction(actor_address);
        if (message == 1)
        {
            flags = r_u32(actor_address + 0x34);
            w_u32(actor_address + 0x2C, 0);
            w_u32(actor_address + 0x34, flags | 1);
        }
    }
    frame = r_u32(0x800AE0A0);
    packets_address = r_u32(actor_address + 0x24);
    packet_address = packets_address + (frame << 4) + 16;
    ordering_address = r_u32(0x800B4358 + (frame << 2));
    packet_tag = r_u32(packet_address);
    ordering_tag = r_u32(ordering_address);
    w_u32(packet_address, (packet_tag & 0xFF000000) | (ordering_tag & 0xFFFFFF));
    ordering_tag = r_u32(ordering_address);
    packets_address = r_u32(actor_address + 0x24);
    linked_tag = (ordering_tag & 0xFF000000) | ((packets_address + (frame << 4) + 16) & 0xFFFFFF);
    w_u32(ordering_address, linked_tag);
    packets_address = r_u32(actor_address + 0x24);
    packet_address = packets_address + (frame << 3);
    packet_tag = r_u32(packet_address);
    w_u32(packet_address, (packet_tag & 0xFF000000) | (linked_tag & 0xFFFFFF));
    ordering_tag = r_u32(ordering_address);
    packets_address = r_u32(actor_address + 0x24);
    w_u32(ordering_address, (ordering_tag & 0xFF000000) | ((packets_address + (frame << 3)) & 0xFFFFFF));
    progress = r_u32(actor_address + 0x2C);
    duration = r_u32(actor_address + 0x28);
    if ((sint32)duration < (sint32)progress)
        w_u32(actor_address + 0x2C, duration);
    progress = r_u32(actor_address + 0x2C);
    duration = r_u32(actor_address + 0x28);
    flags = r_u32(actor_address + 0x34);
    numerator = (progress << 8) - progress;
    if (duration == 0)
    {
        brightness = (sint32)numerator < 0 ? 1 : 0xFFFFFFFF;
        trap(0x1C00);
    }
    else if (duration == 0xFFFFFFFF && numerator == 0x80000000)
    {
        brightness = 0x80000000;
        trap(0x1800);
    }
    else
    {
        brightness = (uint32)((sint32)numerator / (sint32)duration);
    }
    if (flags & 1)
        brightness = 255 - brightness;
    if (r_u32(0x800AE0A8) == 0)
    {
        if (r_s32(0x800ADB44) < 0)
        {
            carry = r_u32(actor_address + 0x38);
            elapsed = r_u32(0x800AE0A4);
            carry += elapsed;
            w_u32(actor_address + 0x38, carry);
            updated_progress = r_u32(actor_address + 0x2C);
            remaining_carry = r_u32(actor_address + 0x38);
            updated_progress += (uint32)((sint32)carry >> 1);
            w_u32(actor_address + 0x2C, updated_progress);
            w_u32(actor_address + 0x38, remaining_carry & 1);
        }
        else
        {
            w_u32(actor_address + 0x2C, progress + 1);
        }
    }
    frame = r_u32(0x800AE0A0);
    packets_address = r_u32(actor_address + 0x24);
    w_u32(actor_address + 0x30, brightness);
    w_u8(packets_address + (frame << 4) + 20, brightness);
    frame = r_u32(0x800AE0A0);
    packets_address = r_u32(actor_address + 0x24);
    w_u8(packets_address + (frame << 4) + 21, brightness);
    frame = r_u32(0x800AE0A0);
    packets_address = r_u32(actor_address + 0x24);
    w_u8(packets_address + (frame << 4) + 22, brightness);
    flags = r_u32(actor_address + 0x34) & 1;
    if (flags)
    {
        progress = r_u32(actor_address + 0x2C);
        duration = r_u32(actor_address + 0x28);
        if ((sint32)progress >= (sint32)duration)
            return request_actor_destruction(actor_address);
        return 1;
    }
    return 0;
}

uint32 sub_800DC09C(uint32 flags, uint32 duration)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800DC09C, "s03d");
    actor_address = actor_new(3, 60);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800DBCE4, 0x800DBF40, 0x800DF750);
    if (sub_800DBF70(actor_address, flags, duration) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, 0x62FE);
    return actor_address;
}

uint32 sub_800DC13C(uint32 message_id)
{
    uint32 actor_address;
    uint32 flags;
    uint32 duration;

    FUNCTION_MARKER(0x800DC13C, "s03d");
    actor_address = actor_new(3, 60);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800DBCE4, 0x800DBF40, 0x800DF750);
    flags = sub_800DA9C0(109);
    duration = sub_800DA9C0(115);
    if (sub_800DBF70(actor_address, flags, duration) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, message_id);
    return actor_address;
}

sint32 sub_800DCDF8(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 packets_address;
    uint32 source_address;
    uint32 destination_address;
    uint32 first_word, second_word, third_word, fourth_word;
    uint32 color;

    FUNCTION_MARKER(0x800DCDF8, "s03d");
    packets_address = allocate_heap2_block(224);
    w_u32(actor_address + 0x30, packets_address);
    if (packets_address == 0)
        report_assertion(0x800DF768, 195);

    w_u8(packets_address + 3, 1);
    w_u32(packets_address + 4, 0xE1000240);
    first_word = r_u32(packets_address);
    second_word = r_u32(packets_address + 4);
    w_u32(packets_address + 8, first_word);
    w_u32(packets_address + 12, second_word);
    w_u8(packets_address + 0x17, 0x3A);
    color = r_u32(packets_address + 0x14);
    w_u8(packets_address + 0x13, 8);
    w_u16(packets_address + 0x20, 320);
    w_u16(packets_address + 0x30, 320);
    w_u16(packets_address + 0x18, 0);
    w_u16(packets_address + 0x1A, 0);
    w_u16(packets_address + 0x22, 0);
    w_u16(packets_address + 0x28, 0);
    w_u16(packets_address + 0x2A, 24);
    w_u16(packets_address + 0x32, 24);
    color &= 0xFF000000;
    w_u32(packets_address + 0x14, color);
    w_u32(packets_address + 0x1C, color);
    w_u32(packets_address + 0x24, color);
    w_u32(packets_address + 0x2C, color);

    source_address = packets_address + 0x10;
    destination_address = packets_address + 0x34;
    do
    {
        first_word = r_u32(source_address);
        second_word = r_u32(source_address + 4);
        third_word = r_u32(source_address + 8);
        fourth_word = r_u32(source_address + 12);
        w_u32(destination_address, first_word);
        w_u32(destination_address + 4, second_word);
        w_u32(destination_address + 8, third_word);
        w_u32(destination_address + 12, fourth_word);
        source_address += 16;
        destination_address += 16;
    } while (source_address != packets_address + 0x30);
    w_u32(destination_address, r_u32(source_address));
    w_u16(packets_address + 0x3E, 224);
    w_u16(packets_address + 0x46, 224);
    w_u16(packets_address + 0x4E, 184);
    w_u16(packets_address + 0x56, 184);

    source_address = packets_address + 0x10;
    destination_address = packets_address + 0x58;
    do
    {
        first_word = r_u32(source_address);
        second_word = r_u32(source_address + 4);
        third_word = r_u32(source_address + 8);
        fourth_word = r_u32(source_address + 12);
        w_u32(destination_address, first_word);
        w_u32(destination_address + 4, second_word);
        w_u32(destination_address + 8, third_word);
        w_u32(destination_address + 12, fourth_word);
        source_address += 16;
        destination_address += 16;
    } while (source_address != packets_address + 0x30);
    w_u32(destination_address, r_u32(source_address));

    source_address = packets_address + 0x34;
    destination_address = packets_address + 0x7C;
    do
    {
        first_word = r_u32(source_address);
        second_word = r_u32(source_address + 4);
        third_word = r_u32(source_address + 8);
        fourth_word = r_u32(source_address + 12);
        w_u32(destination_address, first_word);
        w_u32(destination_address + 4, second_word);
        w_u32(destination_address + 8, third_word);
        w_u32(destination_address + 12, fourth_word);
        source_address += 16;
        destination_address += 16;
    } while (source_address != packets_address + 0x54);
    w_u32(destination_address, r_u32(source_address));

    w_u8(packets_address + 0xA3, 3);
    w_u8(packets_address + 0xA7, 0x60);
    w_u16(packets_address + 0xA8, 0);
    w_u16(packets_address + 0xAA, 0);
    w_u16(packets_address + 0xAC, 320);
    w_u16(packets_address + 0xAE, 24);
    w_u8(packets_address + 0xA4, 0);
    w_u8(packets_address + 0xA5, 0);
    w_u8(packets_address + 0xA6, 0);
    first_word = r_u32(packets_address + 0xA0);
    second_word = r_u32(packets_address + 0xA4);
    third_word = r_u32(packets_address + 0xA8);
    fourth_word = r_u32(packets_address + 0xAC);
    w_u32(packets_address + 0xB0, first_word);
    w_u32(packets_address + 0xB4, second_word);
    w_u32(packets_address + 0xB8, third_word);
    w_u32(packets_address + 0xBC, fourth_word);
    w_u16(packets_address + 0xBA, 184);
    w_u16(packets_address + 0xBE, 40);
    first_word = r_u32(packets_address + 0xA0);
    second_word = r_u32(packets_address + 0xA4);
    third_word = r_u32(packets_address + 0xA8);
    fourth_word = r_u32(packets_address + 0xAC);
    w_u32(packets_address + 0xC0, first_word);
    w_u32(packets_address + 0xC4, second_word);
    w_u32(packets_address + 0xC8, third_word);
    w_u32(packets_address + 0xCC, fourth_word);
    first_word = r_u32(packets_address + 0xB0);
    second_word = r_u32(packets_address + 0xB4);
    third_word = r_u32(packets_address + 0xB8);
    fourth_word = r_u32(packets_address + 0xBC);
    w_u32(packets_address + 0xD0, first_word);
    w_u32(packets_address + 0xD4, second_word);
    w_u32(packets_address + 0xD8, third_word);
    w_u32(packets_address + 0xDC, fourth_word);

    w_u32(actor_address + 0x34, 60);
    w_u32(actor_address + 0x44, 60);
    w_u32(actor_address + 0x38, 0);
    w_u32(actor_address + 0x3C, 0);
    w_u32(actor_address + 0x40, 384);
    w_u32(actor_address + 0x48, 0);
    w_u32(actor_address + 0x4C, 0xFFFFFF80);
    w_u32(actor_address + 0x50, 384);
    if (context != 0)
    {
        first_word = r_u32(actor_address + 0x34);
        second_word = r_u32(actor_address + 0x44);
        w_u32(actor_address + 0x38, first_word);
        w_u32(actor_address + 0x48, second_word);
    }
    w_u32(actor_address + 0x28, argument);
    return 0;
}

uint32 sub_800DD0C4(uint32 time_value, uint32 enable_value)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800DD0C4, "s03d");
    actor_address = actor_new(3, 84);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800DCA28, 0x800DCDC8, 0x800DF768);
    if (sub_800DCDF8(actor_address, time_value, enable_value) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, 0x7A05);
    return actor_address;
}

uint32 sub_800DD170(uint32 message_id)
{
    uint32 actor_address;
    uint32 time_value;
    uint32 enable_value;

    FUNCTION_MARKER(0x800DD170, "s03d");
    actor_address = actor_new(3, 84);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800DCA28, 0x800DCDC8, 0x800DF768);
    time_value = sub_800DA9C0(116);
    enable_value = sub_800DA9C0(101);
    if (sub_800DCDF8(actor_address, time_value, enable_value) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, message_id);
    return actor_address;
}

uint32 sub_800DCA28(uint32 actor_address)
{
    uint32 message, state, ordering_address, frame, packets_address;
    uint32 field_address, threshold, progress, product, divisor, brightness;
    uint32 colors[2];
    uint32 index, packet_address, packet_tag, head, linked, color, frame_offset;
    uint32 result, remaining;

    FUNCTION_MARKER(0x800DCA28, "s03d");
    if (r_u32(0x800AE0A8) == 0)
    {
        message = sub_800DAB00(r_u16(actor_address + 0x20), 2, 0x800C6334);
        if (message == 0 || message == 1)
        {
            w_u32(actor_address + 0x24, message + 1);
            w_u32(actor_address + 0x28, 0);
        }
    }
    state = r_u32(actor_address + 0x24);
    if (state == 2)
        return request_actor_destruction(actor_address);

    frame = r_u32(0x800AE0A0);
    ordering_address = r_u32(0x800B4358 + (frame << 2));
    for (index = 0; index < 2; ++index)
    {
        state = r_u32(actor_address + 0x24);
        field_address = actor_address + 0x34 + (index << 4);
        if (state == 0)
        {
            threshold = r_u32(field_address);
            progress = r_u32(field_address + 4);
            if ((sint32)progress < (sint32)threshold)
                w_u32(field_address + 4, progress + 1);
        }
        else if (state == 1)
        {
            progress = r_u32(field_address + 4);
            w_u32(field_address + 4, progress - 1);
        }
        else
        {
            w_u32(field_address + 4, 0);
            w_u32(field_address + 8, 0);
        }
        product = r_u32(field_address + 12);
        progress = r_u32(field_address + 4);
        product *= progress;
        divisor = r_u32(field_address);
        if (divisor == 0)
        {
            brightness = (sint32)product < 0 ? 1 : 0xFFFFFFFF;
            trap(0x1C00);
        }
        else if (divisor == 0xFFFFFFFF && product == 0x80000000)
        {
            brightness = 0x80000000;
            trap(0x1800);
        }
        else
        {
            brightness = (uint32)((sint32)product / (sint32)divisor);
        }
        brightness += r_u32(field_address + 8);
        if ((sint32)brightness >= 256)
            brightness = 255;
        else if ((sint32)brightness < 0)
            brightness = 0;
        colors[index] = brightness | (brightness << 8) | (brightness << 16);
    }

    if (colors[0] == 0xFFFFFF && colors[1] == 0xFFFFFF)
    {
        frame = r_u32(0x800AE0A0);
        packets_address = r_u32(actor_address + 0x30);
        packet_address = packets_address + (frame << 5) + 0xA0;
        packet_tag = r_u32(packet_address);
        head = r_u32(ordering_address);
        w_u32(packet_address, (packet_tag & 0xFF000000) | (head & 0xFFFFFF));
        head = r_u32(ordering_address);
        linked = (head & 0xFF000000) | (packet_address & 0xFFFFFF);
        w_u32(ordering_address, linked);
        packet_tag = r_u32(packet_address + 0x10);
        w_u32(packet_address + 0x10, (packet_tag & 0xFF000000) | (linked & 0xFFFFFF));
        packet_address += 0x10;
    }
    else
    {
        frame = r_u32(0x800AE0A0);
        packets_address = r_u32(actor_address + 0x30);
        packet_address = packets_address + frame * 72 + 0x10;
        color = r_u32(packet_address + 4);
        packet_tag = r_u32(packet_address);
        color = colors[0] | (color & 0xFF000000);
        w_u32(packet_address + 4, color);
        w_u32(packet_address + 12, color);
        w_u32(packet_address + 40, color);
        w_u32(packet_address + 48, color);
        w_u32(packet_address + 20, colors[1]);
        w_u32(packet_address + 28, colors[1]);
        w_u32(packet_address + 56, colors[1]);
        w_u32(packet_address + 64, colors[1]);
        head = r_u32(ordering_address);
        w_u32(packet_address, (packet_tag & 0xFF000000) | (head & 0xFFFFFF));
        head = r_u32(ordering_address);
        linked = (head & 0xFF000000) | (packet_address & 0xFFFFFF);
        w_u32(ordering_address, linked);
        packet_tag = r_u32(packet_address + 0x24);
        w_u32(packet_address + 0x24, (packet_tag & 0xFF000000) | (linked & 0xFFFFFF));
        packet_address += 0x24;
    }
    head = r_u32(ordering_address);
    w_u32(ordering_address, (head & 0xFF000000) | (packet_address & 0xFFFFFF));
    frame_offset = r_u32(0x800AE0A0) << 3;
    packets_address = r_u32(actor_address + 0x30);
    head = r_u32(ordering_address);
    packet_address = packets_address + frame_offset;
    packet_tag = r_u32(packet_address);
    w_u32(packet_address, (packet_tag & 0xFF000000) | (head & 0xFFFFFF));
    head = r_u32(ordering_address);
    packets_address = r_u32(actor_address + 0x30);
    w_u32(ordering_address, (head & 0xFF000000) | ((packets_address + frame_offset) & 0xFFFFFF));

    state = r_u32(actor_address + 0x24);
    result = 1;
    if (state == 0)
    {
        remaining = r_u32(actor_address + 0x28);
        if ((sint32)remaining < 30000)
            w_u32(actor_address + 0x28, remaining - 1);
        result = r_u32(actor_address + 0x28);
        if ((sint32)result < 0)
        {
            result = r_u32(actor_address + 0x2C) != 0 ? 2 : 1;
            w_u32(actor_address + 0x24, result);
        }
    }
    else if (state == 1)
    {
        result = colors[0];
        if (result == 0)
        {
            result = 2;
            if (colors[1] == 0)
                w_u32(actor_address + 0x24, result);
        }
    }
    return result;
}

uint32 sub_800D8804(uint32 unused_parameter, uint32 vector_address)
{
    uint32 count;
    uint32 parameter_address;

    FUNCTION_MARKER(0x800D8804, "s03d");
    count = 0;
    while ((parameter_address = gcl_next_parameter()) != 0)
    {
        gcl_parameter_to_vector(parameter_address, vector_address);
        vector_address += 8;
        ++count;
    }
    return count;
}

void sub_800C9080(uint32 actor_address)
{
    uint32 previous_address;
    uint32 current_address;
    uint32 output_address;
    uint32 first;
    uint32 second;
    sint32 count;
    sint32 value;

    FUNCTION_MARKER(0x800C9080, "s03d");
    previous_address = 0x800C5A9E;
    count = r_s16(0x800C5A9C);
    w_u16(0x1F800004, 0);
    output_address = actor_address + 0x1DBC;
    current_address = 0x800C5AA4;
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

uint32 sub_800D6DC8(uint32 value, uint32 incoming_result)
{
    FUNCTION_MARKER(0x800D6DC8, "s03d");
    w_u32(0x800DFB6C, value);
    return incoming_result;
}

uint32 sub_800CBD0C(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800CBD0C, "s03d");
    actor_address = actor_new(4, 0xE84);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800CADDC, 0x800CB870, 0x800DECFC);
    if ((sint32)sub_800CBA2C(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800CC00C(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800CC00C, "s03d");
    actor_address = actor_new(5, 0x2C);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800CBDA0, 0x800CBE3C, 0x800DED0C);
    if ((sint32)sub_800CBF04(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800DD3AC(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800DD3AC, "s03d");
    actor_address = actor_new(5, 0x3C);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800DD21C, 0x800DD274, 0x800DF774);
    if ((sint32)sub_800DD29C(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800DD9DC(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800DD9DC, "s03d");
    actor_address = actor_new(7, 0x40);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800DD440, 0x800DD748, 0x800DF78C);
    if ((sint32)sub_800DD778(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800DE438(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800DE438, "s03d");
    actor_address = actor_new(5, 0x34);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800DE23C, 0x800DE2B4, 0x800DF79C);
    if ((sint32)sub_800DE368(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800DE1B8(uint32 actor_address)
{
    uint32 parameter, value;

    FUNCTION_MARKER(0x800DE1B8, "s03d");
    parameter = gcl_get_option(0x63);
    if (parameter == 0)
        return 0xFFFFFFFF;
    parameter = gcl_next_parameter();
    gcl_parameter_to_vector(parameter, actor_address + 0x20);
    parameter = gcl_next_parameter();
    gcl_parameter_to_vector(parameter, actor_address + 0x28);
    value = gcl_option_integer_or(0x61, 0x140);
    w_u32(actor_address + 0x30, value);
    value = sub_800DA9C0(0x6D);
    w_u32(actor_address + 0x34, value);
    return 0;
}

uint32 sub_800DE368(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 value, child;

    FUNCTION_MARKER(0x800DE368, "s03d");
    (void)context;
    w_u32(actor_address + 0x20, argument);
    w_u32(actor_address + 0x28, 1);
    value = sub_800DA9C0(0x74);
    w_u32(actor_address + 0x2C, value);
    value = sub_800DA9C0(0x65);
    w_u32(actor_address + 0x30, value);
    child = actor_new(2, 0x40);
    w_u32(actor_address + 0x24, child);
    if (child == 0)
        return 0xFFFFFFFF;
    actor_set_named(child, 0x800DE0B4, 0x800DE1A8, 0x800DF79C);
    sub_800DE1B8(child);
    w_u32(child + 0x38, actor_address + 0x2C);
    w_u32(child + 0x3C, actor_address + 0x28);
    w_u32(actor_address + 0x28, 0);
    return 0;
}

uint32 sub_800DE2B4(uint32 actor_address)
{
    uint32 owned, child, flags, state, holder, object_address, value, result;

    FUNCTION_MARKER(0x800DE2B4, "s03d");
    owned = r_u32(actor_address + 0x28);
    if (owned == 0)
    {
        child = r_u32(actor_address + 0x24);
        sub_80015350(child);
    }
    flags = r_u32(0x800ADB44);
    flags &= 0xFFFFFFBF;
    state = r_u32(0x800AE1D0);
    w_u32(0x800ADB44, flags);
    holder = r_u32(0x800AE1A0);
    w_u32(0x800AE1D0, state & 0xFBFFFFFF);
    result = state & 0x4000;
    if (holder != 0)
    {
        object_address = r_u32(holder);
        if (result != 0)
        {
            result = r_u32(object_address + 0x28);
            result |= 0x80;
            w_u32(object_address + 0x28, result);
        }
        else
        {
            value = r_u32(object_address + 0x28);
            w_u32(object_address + 0x28, value & 0xFFFFFF7F);
            result = object_address;
        }
    }
    return result;
}

uint32 sub_800DE23C(uint32 actor_address)
{
    uint32 message_id, selection, result, procedure;

    FUNCTION_MARKER(0x800DE23C, "s03d");
    message_id = r_u16(actor_address + 0x20);
    selection = sub_800DAB00(message_id, 1, 0x800C635C);
    if (selection == 0)
        w_u32(actor_address + 0x2C, 0xFFFFFFFF);
    result = r_u32(actor_address + 0x2C);
    --result;
    w_u32(actor_address + 0x2C, result);
    if ((sint32)result < 0)
    {
        procedure = r_u32(actor_address + 0x30);
        if (procedure != 0)
            gcl_exec_procedure_ref(procedure, xport_guest_ref(0));
        return request_actor_destruction(actor_address);
    }
    return result;
}

uint32 sub_800DA8E8(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800DA8E8, "s03d");
    actor_address = actor_new(0x5, 0x78);
    if (!actor_address)
        return 0;
    actor_set_named(actor_address, 0x800DA400, 0x800DA824, 0x800DF730);
    if ((sint32)sub_800DA6E8(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800DC724(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800DC724, "s03d");
    actor_address = actor_new(0x5, 0x4C);
    if (!actor_address)
        return 0;
    actor_set_named(actor_address, 0x800DC1E8, 0x800DC66C, 0x800DF75C);
    if ((sint32)sub_800DC6A4(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800DC6A4(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 value;

    FUNCTION_MARKER(0x800DC6A4, "s03d");
    w_u32(actor_address + 0x24, argument);
    w_u32(0x800AE130, context);
    w_u32(actor_address + 0x20, context);
    sub_800DAAD0(0x70, actor_address + 0x28);
    value = sub_800DA9C0(0x65);
    w_u32(actor_address + 0x38, value);
    sub_800DAA50(0x73, 0xA0, 0x70, 0, actor_address + 0x30);
    value = r_u16(actor_address + 0x32);
    w_u16(actor_address + 0x32, value);
    value = sub_800DA9C0(0x77);
    w_u32(actor_address + 0x40, value);
    return 0;
}

uint32 sub_800DC7B8(uint32 incoming_result)
{
    uint32 counter, first, second;

    FUNCTION_MARKER(0x800DC7B8, "s03d");
    counter = r_u32(0x800DFD40);
    if ((sint32)counter < 0)
        return incoming_result;
    if (counter < 16)
    {
        w_u32(0x800DFD40, counter - 1);
        first = r_u16(0x800B9F6A);
        second = r_u16(0x800B9F68);
        w_u16(0x800B9F6A, first & 0xFFF);
        w_u16(0x800B9F68, second & 0xFFF);
        sub_80028104(0x800B9F68, 0x800DFD38, counter, 3);
    }
    counter = r_u32(0x800DFD40);
    w_u16(0x800B9F80, 1);
    --counter;
    w_u32(0x800DFD40, counter);
    if ((sint32)counter < 0)
        w_u32(0x800DFD44, 1);
    return 1;
}

uint32 sub_800CA7EC(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CA7EC, "s03d");
    return sub_800CB064(actor_address);
}

uint32 sub_800D5794(uint32 actor_address, uint32 color)
{
    uint32 primitive_address;

    FUNCTION_MARKER(0x800D5794, "s03d");
    primitive_address = sub_8001C50C(0, 8, 0, actor_address + 0x24, 0);
    if (primitive_address)
    {
        sub_800189C0(primitive_address);
        w_u16(primitive_address + 0x28, r_u32(0x800AE130));
    }
    w_u32(actor_address + 0x20, primitive_address);
    if (!primitive_address)
    {
        return 0xFFFFFFFF;
    }
    sub_800D4480(r_u32(primitive_address + 0x40), color);
    sub_800D4480(r_u32(primitive_address + 0x44), color);
    return 0;
}

uint32 sub_800D5834(uint32 first_address, uint32 second_address, uint32 color)
{
    uint32 actor_address, status;

    FUNCTION_MARKER(0x800D5834, "s03d");
    actor_address = actor_new(5, 0xA8);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D5720, 0x800D5754, 0x800DF524);
    status = sub_800D5794(actor_address, color);
    if ((sint32)status < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    sub_800D436C(first_address, second_address, actor_address + 0x24);
    w_u32(actor_address + 0xA4, 8);
    return actor_address;
}

uint32 sub_800D6B30(uint32 actor_address)
{
    uint32 output_address = actor_address + 0x30;
    uint32 alignment = output_address & 3;
    uint32 right = alignment << 3;
    uint32 left = (0 - right) & 31;
    uint32 left_mask = (1U << (((alignment + 3) & 3) + 1)) - 1;
    uint32 right_mask = (15U << alignment) & 15;
    uint32 first, second, primitive_address, texture_address, code;

    FUNCTION_MARKER(0x800D6B30, "s03d");
    /* retain both physical reads of each aligned parameter word */
    r_masked_u32(0x800DF5AC, 15);
    first = r_masked_u32(0x800DF5AC, 15);
    r_masked_u32(0x800DF5B0, 15);
    second = r_masked_u32(0x800DF5B0, 15);
    w_masked_u32((output_address + 3) & 0xFFFFFFFC, first >> left, left_mask);
    w_masked_u32(output_address & 0xFFFFFFFC, first << right, right_mask);
    w_masked_u32((output_address + 7) & 0xFFFFFFFC, second >> left, left_mask);
    w_masked_u32((output_address + 4) & 0xFFFFFFFC, second << right, right_mask);
    primitive_address = sub_8001C50C(0x412, 1, 0, 0x800C62CC, output_address);
    if (primitive_address)
    {
        sub_800189C0(primitive_address);
        w_u16(primitive_address + 0x28, r_u32(0x800AE130));
    }
    w_u32(actor_address + 0x28, primitive_address);
    if (!primitive_address)
    {
        return 0xFFFFFFFF;
    }
    w_u16(primitive_address + 0x2E, 1000);
    code = string_code(0x800DF5B4);
    texture_address = sub_8001E310(code);
    w_u32(actor_address + 0x3C, texture_address);
    if (!texture_address)
    {
        return 0xFFFFFFFF;
    }
    sub_800D3134(r_u32(primitive_address + 0x40), texture_address);
    sub_800D3134(r_u32(primitive_address + 0x44), texture_address);
    return 0;
}

uint32 sub_800D6F44(void)
{
    uint32 remaining;

    FUNCTION_MARKER(0x800D6F44, "s03d");
    remaining = r_u32(0x800DFB74);
    if (remaining != 0 && !(remaining & 0x80000000))
    {
        sub_8005F5F0(0x800C62E4, 1);
        sub_8005F5F0(0x800C62E8, 2);
        remaining = r_u32(0x800DFB74) - 1;
        w_u32(0x800DFB74, remaining);
    }
    else
    {
        w_u32(0x800DFB74, 0);
    }
    return remaining;
}

static uint32 sub_800D6A60(uint32 actor_address)
{
    uint32 remaining, destination_address, source_address, offset;
    uint32 first, second, third, fourth;

    FUNCTION_MARKER(0x800D6A60, "s03d");
    remaining = r_u32(actor_address + 0x38) - 1;
    w_u32(actor_address + 0x38, remaining);
    if (remaining == 0)
    {
        request_actor_destruction(actor_address);
    }
    destination_address = r_u32(actor_address + 0x28);
    source_address = r_u32(actor_address + 0x2C);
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
    return sub_800D31E0(actor_address);
}

uint32 sub_800D6C44(uint32 packets_address, uint32 position_address, uint32 unused_texture_name_address, uint32 y_offset)
{
    uint32 actor_address, output_address, first, second, low, status, y;
    uint32 source_alignment = position_address & 3;
    uint32 source_right = source_alignment << 3;
    uint32 source_left = (0 - source_right) & 31;
    uint32 source_left_mask = (1U << (((source_alignment + 3) & 3) + 1)) - 1;
    uint32 source_right_mask = (15U << source_alignment) & 15;
    uint32 output_alignment, output_right, output_left, output_left_mask, output_right_mask;

    FUNCTION_MARKER(0x800D6C44, "s03d");
    (void)unused_texture_name_address;
    actor_address = actor_new(5, 0x40);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D6A60, 0x800D6AF0, 0x800DF5BC);
    first = r_masked_u32((position_address + 3) & 0xFFFFFFFC, source_left_mask);
    low = r_masked_u32(position_address & 0xFFFFFFFC, source_right_mask);
    first = source_alignment ? (first << source_left) | (low >> source_right) : low;
    second = r_masked_u32((position_address + 7) & 0xFFFFFFFC, source_left_mask);
    low = r_masked_u32((position_address + 4) & 0xFFFFFFFC, source_right_mask);
    second = source_alignment ? (second << source_left) | (low >> source_right) : low;
    output_address = actor_address + 0x20;
    output_alignment = output_address & 3;
    output_right = output_alignment << 3;
    output_left = (0 - output_right) & 31;
    output_left_mask = (1U << (((output_alignment + 3) & 3) + 1)) - 1;
    output_right_mask = (15U << output_alignment) & 15;
    w_masked_u32((output_address + 3) & 0xFFFFFFFC, first >> output_left, output_left_mask);
    w_masked_u32(output_address & 0xFFFFFFFC, first << output_right, output_right_mask);
    w_masked_u32((output_address + 7) & 0xFFFFFFFC, second >> output_left, output_left_mask);
    w_masked_u32((output_address + 4) & 0xFFFFFFFC, second << output_right, output_right_mask);
    y = r_u16(actor_address + 0x22);
    w_u32(actor_address + 0x38, 6);
    w_u32(actor_address + 0x2C, packets_address);
    w_u16(actor_address + 0x22, y + y_offset);
    status = sub_800D6B30(actor_address);
    if ((sint32)status < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D7450(uint32 *output)
{
    sint32 selection;

    FUNCTION_MARKER(0x800D7450, "s03d");
    selection = sub_800D7168(2);
    if (selection == 0)
    {
        preserve_result(1);
        *output = 129;
        return 129;
    }
    if (selection == 1)
    {
        *output = 0;
    }
    return 1;
}

sint32 sub_800D7168(sint32 divisor)
{
    sint32 dividend;

    FUNCTION_MARKER(0x800D7168, "s03d");
    dividend = r_s32(0x800DFB9C);
    if (divisor == 0)
    {
        trap(0x1C00);
        return dividend;
    }
    if (divisor == -1 && dividend == (-2147483647 - 1))
    {
        trap(0x1800);
        return 0;
    }
    return dividend % divisor;
}

uint32 sub_800D71A8(uint32 *output)
{
    sint32 selection;

    FUNCTION_MARKER(0x800D71A8, "s03d");
    selection = sub_800D7168(2);
    if (selection == 0 || selection == 1)
    {
        preserve_result(1);
        *output = 128;
        return 128;
    }
    return 1;
}

uint32 sub_800D7200(uint32 *output)
{
    sint32 selection;

    FUNCTION_MARKER(0x800D7200, "s03d");
    selection = sub_800D7168(2);
    if (selection == 0 || selection == 1)
    {
        preserve_result(1);
        *output = 135;
        return 135;
    }
    return 1;
}

uint32 sub_800D7258(uint32 *output)
{
    sint32 selection;

    FUNCTION_MARKER(0x800D7258, "s03d");
    selection = sub_800D7168(2);
    if (selection == 0 || selection == 1)
    {
        preserve_result(1);
        *output = 139;
        return 139;
    }
    return 1;
}

uint32 sub_800D72B0(uint32 *output)
{
    sint32 selection;

    FUNCTION_MARKER(0x800D72B0, "s03d");
    selection = sub_800D7168(2);
    if (selection == 0 || selection == 1)
    {
        preserve_result(1);
        *output = 138;
        return 138;
    }
    return 1;
}

static uint32 sub_800D7308(uint32 *output)
{
    sint32 selection;

    FUNCTION_MARKER(0x800D7308, "s03d");
    selection = sub_800D7168(2);
    if (selection == 0 || selection == 1)
    {
        preserve_result(1);
        *output = 134;
        return 134;
    }
    return 1;
}

uint32 sub_800D73F8(uint32 *output)
{
    sint32 selection;

    FUNCTION_MARKER(0x800D73F8, "s03d");
    selection = sub_800D7168(2);
    if (selection == 0 || selection == 1)
    {
        preserve_result(1);
        *output = 133;
        return 133;
    }
    return 1;
}

uint32 sub_800D7360(uint32 *output)
{
    sint32 selection;

    FUNCTION_MARKER(0x800D7360, "s03d");
    selection = sub_800D7168(3);
    if (selection == 0)
    {
        preserve_result(1);
        *output = 130;
        return 130;
    }
    if (selection == 1 || selection == 2)
    {
        preserve_result(selection);
        *output = 129;
        return 129;
    }
    if (selection < 0)
    {
        return 1;
    }
    return 2;
}

uint32 sub_800C9988(uint32 actor_address)
{
    FUNCTION_MARKER(0x800C9988, "s03d");
    uint32 message_address;
    if (!find_current_message(r_u32(actor_address + 0x14C), xport_host_ref(&message_address))) {
        return 0;
    }
    uint32 code = r_u16(message_address + 4);
    if (code == 0xD5CC) {
        w_u32(actor_address + 0x150, 0);
        return 0xDD2;
    }
    if (code == 0xDD2) {
        w_u32(actor_address + 0x150, 1);
    }
    return 1;
}

uint32 sub_800C9ABC(uint32 actor_address)
{
    FUNCTION_MARKER(0x800C9ABC, "s03d");
    if (!r_s16(actor_address + 0x154)) {
        return 0;
    }
    if (r_u32(0x800ADB44) & 8) {
        sint32 state = r_s16(actor_address + 0x156);
        if (state) {
            return state;
        }
        uint32 objects_address = r_u32(actor_address + 0x20);
        w_u32(actor_address + 0x24, 0x35D);
        w_u32(objects_address + 0x28, 0x35D);
        uint32 result = sub_8001AF5C(actor_address + 0x144, actor_address + 0x104);
        set_character_object_context(actor_address + 0x20, actor_address + 0x104, result);
        w_u16(actor_address + 0x156, 1);
        return 1;
    }
    if (!r_s16(actor_address + 0x156)) {
        return 0x257;
    }
    uint32 objects_address = r_u32(actor_address + 0x20);
    w_u32(actor_address + 0x24, 0x257);
    w_u32(objects_address + 0x28, 0x257);
    uint32 result = sub_800D5620(r_u32(actor_address + 0x20), 0x257);
    w_u16(actor_address + 0x156, 0);
    return result;
}

uint32 sub_800C9B80(uint32 actor_address)
{
    FUNCTION_MARKER(0x800C9B80, "s03d");
    sub_800C9988(actor_address);
    sub_800D55D4(actor_address);
    sub_800C9ABC(actor_address);
    if (sub_80027864(actor_address, r_u32(actor_address + 0x14C), 0x3223)) {
        return request_actor_destruction(actor_address);
    }
    return 0;
}

uint32 sub_800C9BD8(uint32 actor_address)
{
    FUNCTION_MARKER(0x800C9BD8, "s03d");
    preserve_result(0);
    w_u32(r_u32(actor_address + 0x20) + 0x28, 0x57);
    return release_character_object(actor_address + 0x20, 0x57);
}

uint32 sub_800C9C20(uint32 actor_address, XportMemoryRef position_ref, XportMemoryRef rotation_ref, sint32 mode, uint32 context)
{
    FUNCTION_MARKER(0x800C9C20, "s03d");
    uint8 position[8];
    VECTOR scale;
    uint32 resource_hash = mode;
    if (!xport_guest_copy(xport_host_ref(position), position_ref, sizeof(position))) {
        abort();
    }
    if (mode == 0) {
        resource_hash = string_code(0x800DEB60);
        uint16 y;
        memcpy(&y, position + 2, sizeof(y));
        y += 200;
        memcpy(position + 2, &y, sizeof(y));
        scale.vx = 0x2000;
        scale.vy = 0x4000;
        scale.vz = 0x2000;
    } else {
        if (mode == 1) {
            resource_hash = string_code(0x800DEB68);
        } else if (mode == 2) {
            resource_hash = string_code(0x800DEB70);
        }
        scale.vx = 0x1000;
        scale.vy = 0x1000;
        scale.vz = 0x1000;
    }
    sint32 active = r_s16(actor_address + 0x154);
    w_u32(0x800AE130, context);
    sub_800369B8(actor_address + 0x20, resource_hash, active ? 0x35D : 0x57, context);
    sub_80036DD0(actor_address + 0x20);
    if (!xport_guest_copy(xport_guest_ref(actor_address + 0x144), xport_host_ref(position), sizeof(position))) {
        abort();
    }
    sub_8001C6F0(xport_host_ref(position), rotation_ref);
    sub_8001C824(r_u32(actor_address + 0x20));
    MATRIX *matrix = (MATRIX *)xport_guest_ptr(r_u32(actor_address + 0x20), sizeof(MATRIX));
    if (!matrix) {
        abort();
    }
    ScaleMatrix(matrix, &scale);
    sub_80033518(r_u32(actor_address + 0x20));
    w_u32(actor_address + 0x150, 1);
    w_u16(actor_address + 0x156, 1);
    return 0;
}

sint32 sub_800CA82C(void)
{
    FUNCTION_MARKER(0x800CA82C, "s03d");
    if (!sub_800D3FF8()) {
        return -1;
    }
    uint32 mode = r_u32(0x800AE154);
    if (mode == 8) {
        return 0;
    }
    if (mode == 16) {
        return 1;
    }
    return -1;
}

uint32 sub_800CA8AC(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CA8AC, "s03d");
    if (!r_u32(0x800AE174)) {
        return 0;
    }
    if (r_u32(0x800AE1D0) & 2) {
        sint32 mode = sub_800CB174();
        if (mode < 0) {
            return mode;
        }
        uint32 selector = r_u16(r_u32(0x800AE174) + 0x66) & 3;
        uint32 mode_offset = mode * 4;
        uint32 sound_code = r_u32(actor_address + selector * 8 + mode_offset + 0x74);
        return sub_8003472C(0x800AE190, sound_code);
    }
    sint32 mode = sub_800CA82C();
    if (mode < 0) {
        return mode;
    }
    uint32 mode_offset = mode * 4;
    sint32 index = sub_800CA7EC(actor_address);
    if (index < 0) {
        uint32 selector = r_u16(r_u32(0x800AE174) + 0x66) & 3;
        uint32 sound_code = r_u32(actor_address + selector * 8 + mode_offset + 0x54);
        return sub_8003472C(0x800AE190, sound_code);
    }
    uint32 index_offset = index;
    uint32 sound_code = r_u32(actor_address + index_offset * 8 + mode_offset + 0x34);
    sub_8003472C(0x800AE190, sound_code);
    if (!r_u32(actor_address + index_offset * 4 + 0x94)) {
        return 0;
    }
    sint32 priority = r_s32(0x800AE1A4);
    if (priority > 100) {
        return 1;
    }
    if (priority == 100 && r_s32(0x800AE1B0) > 4) {
        return 1;
    }
    uint32 first = r_u32(0x800AE190);
    uint32 second = r_u32(0x800AE194);
    w_u32(0x800AE178, first);
    w_u32(0x800AE17C, second);
    w_u32(0x800AE1A4, 100);
    w_u32(0x800AE1B0, 4);
    return first;
}

uint32 sub_800CAA68(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CAA68, "s03d");
    uint32 cursor = actor_address + 0x20;
    w_u32(actor_address + 0x30, 0);
    if (gcl_get_option('t')) {
        uint32 parameter;
        while ((parameter = gcl_next_parameter()) != 0) {
            uint32 value = sub_800219DC(parameter);
            w_u32(cursor, value);
            cursor += 4;
            w_u32(actor_address + 0x30, r_u32(actor_address + 0x30) + 1);
        }
    }
    sint32 processed = 0;
    if (gcl_get_option('s')) {
        cursor = actor_address;
        while (processed < r_s32(actor_address + 0x30)) {
            if (!gcl_next_parameter()) {
                break;
            }
            ++processed;
            uint32 parameter = gcl_next_parameter();
            w_u32(cursor + 0x34, sub_800219DC(parameter));
            parameter = gcl_next_parameter();
            w_u32(cursor + 0x38, sub_800219DC(parameter));
            cursor += 8;
        }
        if (processed != r_s32(actor_address + 0x30)) {
            preserve_result(0);
            return 0xFFFFFFFF;
        }
    }
    processed = 0;
    w_u32(actor_address + 0x54, 0xA9);
    w_u32(actor_address + 0x58, 0xA8);
    if (gcl_get_option('f')) {
        cursor = actor_address;
        while (processed < 4 && gcl_next_parameter()) {
            ++processed;
            uint32 parameter = gcl_next_parameter();
            w_u32(cursor + 0x54, sub_800219DC(parameter));
            parameter = gcl_next_parameter();
            w_u32(cursor + 0x58, sub_800219DC(parameter));
            cursor += 8;
        }
    }
    processed = 0;
    if (gcl_get_option('n')) {
        cursor = actor_address;
        while (processed < r_s32(actor_address + 0x30)) {
            if (!gcl_next_parameter()) {
                break;
            }
            ++processed;
            uint32 parameter = gcl_next_parameter();
            w_u32(cursor + 0x94, sub_800219DC(parameter));
            cursor += 4;
        }
    }
    if (processed != r_s32(actor_address + 0x30)) {
        preserve_result(0);
        return 0xFFFFFFFF;
    }
    processed = 0;
    w_u32(actor_address + 0x74, 5);
    w_u32(actor_address + 0x78, 6);
    if (gcl_get_option('i')) {
        cursor = actor_address;
        while (processed < 4 && gcl_next_parameter()) {
            ++processed;
            uint32 parameter = gcl_next_parameter();
            w_u32(cursor + 0x74, sub_800219DC(parameter));
            parameter = gcl_next_parameter();
            uint32 value = sub_800219DC(parameter);
            (void)r_u32(cursor + 0x74);
            w_u32(cursor + 0x78, value);
            cursor += 8;
            preserve_result(0);
        }
    }
    return 0;
}

uint32 sub_800CACE0(void)
{
    FUNCTION_MARKER(0x800CACE0, "s03d");
    uint32 actor_address = actor_new(4, 0xA4);
    if (!actor_address) {
        return 0;
    }
    actor_set_named(actor_address, 0x800CA8AC, 0x800CAA60, 0x800DEBDC);
    if ((sint32)sub_800CAA68(actor_address) < 0) {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800DDF10(void)
{
    FUNCTION_MARKER(0x800DDF10, "s03d");
    uint32 result;
    w_u16(0x800C634E, 226);
    w_u16(0x800C6356, 196);
    for (uint32 strip = 0; strip < 15; ++strip) {
        DrawSync(0);
        PSX_RECT *source = xport_guest_ptr(0x800C6354, sizeof(PSX_RECT));
        if (!source) {
            abort();
        }
        size_t bytes = 1024;
        if (source->w >= 0 && source->h >= 0) {
            size_t transfer_bytes = (size_t)source->w * source->h * 2;
            if (bytes < transfer_bytes) {
                bytes = transfer_bytes;
            }
        }
        uint32 *pixels = xport_guest_ptr(0x800B5F98, bytes);
        if (!pixels) {
            abort();
        }
        StoreImage(source, pixels);
        DrawSync(0);
        for (uint32 index = 0; index < 512; ++index) {
            uint32 pixel = r_u16(0x800B5F98 + index * 2);
            w_u16(0x800B5F98 + index * 2, sub_800CA114(pixel));
        }
        PSX_RECT *destination = xport_guest_ptr(0x800C634C, sizeof(PSX_RECT));
        if (!destination) {
            abort();
        }
        bytes = 1024;
        if (destination->w >= 0 && destination->h >= 0) {
            size_t transfer_bytes = (size_t)destination->w * destination->h * 2;
            if (bytes < transfer_bytes) {
                bytes = transfer_bytes;
            }
        }
        pixels = xport_guest_ptr(0x800B5F98, bytes);
        if (!pixels) {
            abort();
        }
        LoadImagePSX(destination, pixels);
        result = r_u16(0x800C6356) + 2;
        uint32 destination_y = r_u16(0x800C634E) + 2;
        w_u16(0x800C6356, result);
        w_u16(0x800C634E, destination_y);
    }
    return result;
}

uint32 sub_800DE010(void)
{
    FUNCTION_MARKER(0x800DE010, "s03d");
    sub_8007BB34(0x800DDF10, 0x800DDE98);
    return 0;
}

static uint32 sub_800DE040(void)
{
    FUNCTION_MARKER(0x800DE040, "s03d");
    uint32 actor_address = actor_new(7, 0x24);
    if (!actor_address) {
        return 0;
    }
    actor_set_named(actor_address, 0x800DE008, 0x800DDC78, 0x800DF794);
    if ((sint32)sub_800DE010() < 0) {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800C97FC(uint32 actor_address)
{
    FUNCTION_MARKER(0x800C97FC, "s03d");
    uint32 parameter = gcl_get_option('m');
    w_u32(actor_address + 0x20, sub_800219DC(parameter));
    parameter = gcl_get_option('n');
    uint32 count = sub_800219DC(parameter);
    w_u32(actor_address + 0x24, count);
    uint32 cursor = allocate_heap2_block(count << 3);
    if (!cursor) {
        report_assertion(0x800DEB4C, 0x4D);
    }
    w_u32(actor_address + 0x28, cursor);
    if (!gcl_get_option('s')) {
        report_assertion(0x800DEB4C, 0x50);
    }
    uint32 processed = 0;
    for (;;) {
        parameter = gcl_next_parameter();
        if (!parameter || processed == count) {
            break;
        }
        w_u32(cursor, sub_800219DC(parameter));
        parameter = gcl_next_parameter();
        if (!parameter) {
            report_assertion(0x800DEB4C, 0x57);
        }
        w_u32(cursor + 4, sub_800219DC(parameter));
        ++processed;
        cursor += 8;
    }
    return 0;
}

uint32 sub_800C9740(uint32 actor_address)
{
    FUNCTION_MARKER(0x800C9740, "s03d");
    uint32 result = r_u32(0x800AE1D0) & 4;
    if (!result) {
        return result;
    }
    uint32 motion = r_u32(0x800AE1C0);
    result = r_u32(actor_address + 0x20);
    if (motion != result) {
        return result;
    }
    result = r_u32(actor_address + 0x24);
    uint32 cursor = r_u32(actor_address + 0x28);
    if ((sint32)result <= 0) {
        return result;
    }
    uint32 processed = 0;
    do {
        uint32 mode = r_u32(cursor);
        uint32 current_mode = r_u32(0x800AE154);
        ++processed;
        if (mode == current_mode) {
            uint32 position = r_u32(0x800AE174);
            uint32 sound = r_u32(cursor + 4);
            return sub_80034898(position, sound, 1);
        }
        result = (sint32)processed < r_s32(actor_address + 0x24);
        cursor += 8;
    } while (result);
    return result;
}

uint32 sub_800C9914(void)
{
    FUNCTION_MARKER(0x800C9914, "s03d");
    uint32 actor_address = actor_new(6, 0x2C);
    if (!actor_address) {
        return 0;
    }
    actor_set_named(actor_address, 0x800C9740, 0x800C97D8, 0x800DEB4C);
    if ((sint32)sub_800C97FC(actor_address) < 0) {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800DDAD8(void)
{
    FUNCTION_MARKER(0x800DDAD8, "s03d");
    uint32 result;
    w_u16(0x800C633E, 226);
    w_u16(0x800C6346, 196);
    for (uint32 strip = 0; strip < 15; ++strip) {
        DrawSync(0);
        PSX_RECT *source = xport_guest_ptr(0x800C6344, sizeof(PSX_RECT));
        if (!source) {
            abort();
        }
        size_t bytes = 1024;
        if (source->w >= 0 && source->h >= 0) {
            size_t transfer_bytes = (size_t)source->w * source->h * 2;
            if (bytes < transfer_bytes) {
                bytes = transfer_bytes;
            }
        }
        uint32 *pixels = xport_guest_ptr(0x800B5F98, bytes);
        if (!pixels) {
            abort();
        }
        StoreImage(source, pixels);
        DrawSync(0);
        for (uint32 index = 0; index < 512; ++index) {
            uint32 pixel = r_u16(0x800B5F98 + index * 2);
            w_u16(0x800B5F98 + index * 2, sub_800C9CEC(pixel));
        }
        PSX_RECT *destination = xport_guest_ptr(0x800C633C, sizeof(PSX_RECT));
        if (!destination) {
            abort();
        }
        bytes = 1024;
        if (destination->w >= 0 && destination->h >= 0) {
            size_t transfer_bytes = (size_t)destination->w * destination->h * 2;
            if (bytes < transfer_bytes) {
                bytes = transfer_bytes;
            }
        }
        pixels = xport_guest_ptr(0x800B5F98, bytes);
        if (!pixels) {
            abort();
        }
        LoadImagePSX(destination, pixels);
        result = r_u16(0x800C6346) + 2;
        uint32 destination_y = r_u16(0x800C633E) + 2;
        w_u16(0x800C6346, result);
        w_u16(0x800C633E, destination_y);
    }
    return result;
}

static uint32 sub_800DDCB8(uint32 actor_address, uint32 red, uint32 green, uint32 blue)
{
    FUNCTION_MARKER(0x800DDCB8, "s03d");
    sub_8007BB34(0x800DDAD8, 0x800DDA70);
    uint32 packets = allocate_heap2_block(0x30);
    w_u32(actor_address + 0x20, packets);
    if (!packets) {
        report_assertion(0x800DF794, 0xA1);
    }
    w_u8(packets + 3, 1);
    w_u8(packets + 0xB, 1);
    w_u8(packets + 0x13, 3);
    w_u8(packets + 0x17, 0x62);
    w_u16(packets + 0x18, 0xFF80);
    w_u16(packets + 0x1A, 0xFFF1);
    w_u16(packets + 0x1C, 256);
    w_u32(packets + 4, 0xE1000220);
    w_u32(packets + 0xC, 0xE1000220);
    w_u16(packets + 0x1E, 30);
    uint32 first = r_u32(packets + 0x10);
    uint32 second = r_u32(packets + 0x14);
    uint32 third = r_u32(packets + 0x18);
    uint32 fourth = r_u32(packets + 0x1C);
    w_u32(packets + 0x20, first);
    w_u32(packets + 0x24, second);
    w_u32(packets + 0x28, third);
    w_u32(packets + 0x2C, fourth);
    w_u8(packets + 0x14, red);
    w_u8(packets + 0x15, green);
    w_u8(packets + 0x16, blue);
    w_u8(packets + 0x24, red);
    w_u8(packets + 0x25, green);
    w_u8(packets + 0x26, blue);
    return 0;
}

uint32 sub_800DDDC0(uint32 red, uint32 green, uint32 blue)
{
    FUNCTION_MARKER(0x800DDDC0, "s03d");
    uint32 actor_address = actor_new(7, 0x24);
    if (!actor_address) {
        return 0;
    }
    actor_set_named(actor_address, 0x800DDBD0, 0x800DDC78, 0x800DF794);
    uint32 red_component = (red & 0x7FFF) - (red & 0x8000);
    uint32 green_component = (green & 0x7FFF) - (green & 0x8000);
    uint32 blue_component = (blue & 0x7FFF) - (blue & 0x8000);
    if ((sint32)sub_800DDCB8(actor_address, red_component, green_component, blue_component) < 0) {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800DDE70(void)
{
    FUNCTION_MARKER(0x800DDE70, "s03d");
    return sub_800DDDC0(0x40, 0x20, 0);
}

uint32 sub_800CDE1C(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CDE1C, "s03d");
    uint32 state = r_u32(actor_address + 0xC18);
    if (state == 3) {
        return sub_800CE4C0(actor_address);
    }
    if (state == 4) {
        return sub_800CE4D4(actor_address);
    }
    return 4;
}

uint32 sub_800CD260(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CD260, "s03d");
    sub_800CDB04(actor_address);
    sub_800CDEBC(actor_address);
    return sub_800CD0C8(actor_address);
}

static uint32 sub_800CDEBC(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CDEBC, "s03d");
    uint32 state = r_u32(actor_address + 0xC10);
    w_u16(actor_address + 0xC0A, 0xFFFFFFFF);
    w_u32(actor_address + 0xBFC, 0);
    if (state == 0) {
        sub_800CDE6C(actor_address);
    }
    uint32 count = r_u32(actor_address + 0xC20);
    uint32 stream_active = r_u32(actor_address + 0xDF8);
    uint32 result = count + 1;
    w_u32(actor_address + 0xC20, result);
    if (stream_active == 0) {
        return result;
    }
    result = sub_80039F48();
    if (result != 0xFFFFFFFF) {
        return result;
    }
    uint32 index = r_u32(actor_address + 0xE38);
    uint32 entry = r_u32(actor_address + (index << 2) + 0xE1C);
    result = index + 1;
    if (entry == 0) {
        return result;
    }
    w_u32(actor_address + 0xE38, result);
    uint32 stream = r_u32(actor_address + (result << 2) + 0xE18);
    return sub_8003A10C(stream, 0x40000000);
}

uint32 sub_800CDE6C(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CDE6C, "s03d");
    uint32 state = r_u32(actor_address + 0xC14);
    if (state == 0) {
        return sub_800CDC50(actor_address);
    }
    if (state == 1) {
        return sub_800CDE1C(actor_address);
    }
    return 1;
}

uint32 sub_800CDC50(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CDC50, "s03d");
    uint32 state = r_u32(actor_address + 0xC18);
    uint32 result;
    if (state == 0) {
        result = sub_800CDB34(actor_address);
        if (result == 0) {
            return result;
        }
        if (return_zero() != 0) {
            sub_800CDCEC(actor_address);
            result = r_u32(actor_address + 0xA90) - 1;
            w_u32(actor_address + 0xB94, result);
            return result;
        }
    } else if (state == 1 || state == 2) {
        result = state == 1 ? sub_800CDB88(actor_address) : sub_800CDA0C(actor_address);
        if (result == 0) {
            return result;
        }
        sub_800CDD24(actor_address);
        result = sub_800CDDC8(actor_address, 350);
        if (result == 0) {
            w_u32(actor_address + 0xC18, 0);
            w_u32(actor_address + 0xC1C, 0);
            return result;
        }
    } else {
        return (sint32)state < 2 ? 1 : 2;
    }
    result = sub_800CD84C(actor_address);
    if (result != 0) {
        uint32 flags = r_u32(actor_address + 0xBFC);
        uint32 action = r_u32(actor_address + 0xC04);
        sint32 heading = r_s16(actor_address + 0xC0A);
        w_u32(actor_address + 0xBFC, flags | action);
        if (state == 2) {
            result = heading;
            if (heading >= 0) {
                w_u16(actor_address + 0x6E, heading);
                result = 0xFFFFFFFF;
                w_u16(actor_address + 0xC0A, result);
            }
        } else {
            if (heading >= 0) {
                w_u16(actor_address + 0x6E, heading);
            }
            result = 2;
            w_u32(actor_address + 0xC18, result);
        }
    } else {
        uint32 action = r_u32(actor_address + 0xC04);
        result = 15;
        if (action == 15) {
            if (state != 1) {
                w_u32(actor_address + 0xC18, 1);
            }
        } else if (state != 0) {
            w_u32(actor_address + 0xC18, 0);
        }
    }
    w_u32(actor_address + 0xC1C, 0);
    return result;
}

uint32 sub_800CDB34(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CDB34, "s03d");
    sint32 remaining = r_s16(actor_address + 0xC08);
    if (remaining > 0) {
        uint32 flags = r_u32(actor_address + 0xBFC);
        uint32 count = r_u16(actor_address + 0xC08);
        uint32 action = r_u32(actor_address + 0xC04);
        w_u32(actor_address + 0xBFC, flags | action);
        w_u16(actor_address + 0xC08, count - 1);
    }
    return sub_800CDDC8(actor_address, 350) != 0;
}

uint32 sub_800CDB88(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CDB88, "s03d");
    uint32 result = sub_800CD55C(actor_address);
    if (result != 0) {
        return 1;
    }
    uint32 count = r_u32(actor_address + 0xC1C);
    w_u32(actor_address + 0xC1C, count + 1);
    return 0;
}

uint32 sub_800CD55C(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CD55C, "s03d");
    uint32 position[2];
    uint32 target_position[2];
    for (uint32 vector = 0; vector < 2; ++vector) {
        uint32 source_address = actor_address + (vector == 0 ? 0x20 : 0xBA0);
        uint32 *snapshot = vector == 0 ? position : target_position;
        for (uint32 word = 0; word < 2; ++word) {
            uint32 address = source_address + word * 4;
            uint32 left_address = address + 3;
            uint32 lane = left_address & 3;
            uint32 value = r_masked_u32(left_address & 0xFFFFFFFC, (1 << (lane + 1)) - 1);
            value <<= (3 - lane) * 8;
            lane = address & 3;
            uint32 right = r_masked_u32(address & 0xFFFFFFFC, (0xF << lane) & 0xF);
            uint32 mask = 0xFFFFFFFF >> (lane * 8);
            snapshot[word] = (value & ~mask) | (right >> (lane * 8));
        }
        snapshot[0] &= 0xFFFF;
    }
    sint32 difference_x = (sint16)target_position[0] - (sint16)position[0];
    sint32 difference_z = (sint16)target_position[1] - (sint16)position[1];
    uint16 difference[3];
    difference[0] = difference_x;
    difference[2] = difference_z;
    uint32 direction = vector_direction(xport_local_ref(difference));
    if (difference_x > -250 && difference_x < 250 && difference_z > -250 && difference_z < 250) {
        uint32 distance = sub_80017494(xport_local_ref(position), xport_local_ref(target_position));
        uint16 predicted[3];
        sub_80017310(xport_local_ref(position), xport_guest_ref(actor_address + 0x64), xport_local_ref(predicted));
        uint32 predicted_distance = sub_80017494(xport_local_ref(predicted), xport_local_ref(position));
        if ((sint32)distance < (sint32)predicted_distance) {
            for (uint32 vector = 0; vector < 2; ++vector) {
                uint32 source_address = vector == 0 ? actor_address + 0xBA0 : 0x800ADAF4;
                uint32 destination_address = actor_address + (vector == 0 ? 0x20 : 0x64);
                uint32 values[2];
                for (uint32 word = 0; word < 2; ++word) {
                    uint32 address = source_address + word * 4;
                    uint32 left_address = address + 3;
                    uint32 lane = left_address & 3;
                    uint32 value = r_masked_u32(left_address & 0xFFFFFFFC, (1 << (lane + 1)) - 1);
                    value <<= (3 - lane) * 8;
                    lane = address & 3;
                    uint32 right = r_masked_u32(address & 0xFFFFFFFC, (0xF << lane) & 0xF);
                    uint32 mask = 0xFFFFFFFF >> (lane * 8);
                    values[word] = (value & ~mask) | (right >> (lane * 8));
                }
                for (uint32 word = 0; word < 2; ++word) {
                    uint32 address = destination_address + word * 4;
                    uint32 left_address = address + 3;
                    uint32 lane = left_address & 3;
                    w_masked_u32(left_address & 0xFFFFFFFC, values[word] >> ((3 - lane) * 8), (1 << (lane + 1)) - 1);
                    lane = address & 3;
                    w_masked_u32(address & 0xFFFFFFFC, values[word] << (lane * 8), (0xF << lane) & 0xF);
                }
            }
            return 1;
        }
    }
    sint32 heading = r_s16(actor_address + 0x2A);
    uint32 angle = sub_80017684(direction, heading);
    if (angle < 65) {
        w_u16(actor_address + 0xC0A, direction);
    } else {
        w_u16(actor_address + 0x6E, direction);
    }
    uint32 count = r_u32(actor_address + 0xC1C);
    w_u32(actor_address + 0xC1C, count + 1);
    return 0;
}

uint32 sub_800CD7E0(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CD7E0, "s03d");
    uint32 identifier = r_u16(actor_address + 0x50);
    uint32 result = find_current_message(identifier, xport_guest_ref(actor_address + 0x7C));
    sint32 remaining = (sint8)result;
    uint32 message_address = r_u32(actor_address + 0x7C);
    w_u8(actor_address + 0x76, result);
    if (remaining <= 0) {
        return 0;
    }
    sint32 expected = r_s16(actor_address + 0xC0E);
    while (remaining > 0) {
        uint32 code = r_u16(message_address + 4);
        --remaining;
        if (code == (uint32)expected) {
            return 1;
        }
        message_address += 20;
    }
    return 0;
}

uint32 sub_800CD84C(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CD84C, "s03d");
    for (;;) {
        uint32 instruction = r_u16(actor_address + 0xBA6);
        uint32 command = instruction & 31;
        uint32 channel = (instruction & 0x300) >> 8;
        uint32 parameter = (instruction & 0xFC00) >> 10;
        uint32 duration = r_u16(actor_address + 0xC30 + ((instruction & 0xE0) >> 4));
        w_u16(actor_address + 0xC08, duration);
        if (duration == 32001) {
            w_u16(actor_address + 0xC0E, parameter);
        } else if (duration == 32000) {
            w_u16(actor_address + 0xC0E, parameter);
            w_u32(actor_address + 0xE44, 0);
            w_u32(actor_address + 0xE40, 0);
        }
        if (command >= 16 && command < 26) {
            preserve_result(30);
            sub_800CD71C(actor_address, command);
        } else if (command == 30) {
            uint32 incoming_result = preserve_result(command << 2);
            sub_800CE0A0(actor_address, parameter, incoming_result);
        } else {
            uint32 action = r_u32(0x800C6048 + (command << 2));
            w_u32(actor_address + 0xC04, action);
            if (action == 29) {
                sint32 enabled = r_s16(actor_address + 0xDFC);
                w_u16(actor_address + 0xDFC, enabled == 0 ? 1 : 0);
                w_u16(actor_address + 0xC08, 0);
                sub_800CDD24(actor_address);
                return 0;
            }
            if (action == 0 && r_s16(actor_address + 0xC08) == 31000) {
                uint32 heading = r_u16(actor_address + 0x2A);
                w_u16(actor_address + 0xC08, 0);
                w_u16(actor_address + 0xC0A, heading);
                sub_800CDD24(actor_address);
                return 0;
            }
            if (r_u32(actor_address + 0xC04) == 15) {
                uint32 heading = r_u16(actor_address + 0x2A);
                w_u16(actor_address + 0xC08, 0);
                w_u16(actor_address + 0xC0A, heading);
                return 0;
            }
            uint32 heading = r_u16(actor_address + 0xC40 + (channel << 1));
            w_u16(actor_address + 0xC0A, heading);
            return 1;
        }
        uint32 heading = r_u16(actor_address + 0x2A);
        w_u16(actor_address + 0xC08, 0);
        w_u16(actor_address + 0xC0A, heading);
        sub_800CDD24(actor_address);
        if (sub_800CDDC8(actor_address, 350) == 0) {
            return 0;
        }
    }
}

uint32 sub_800CDA0C(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CDA0C, "s03d");
    sint32 state = r_s16(actor_address + 0xC08);
    if (state == 32001) {
        if (sub_800CD7E0(actor_address) != 0) {
            w_u16(actor_address + 0xC0E, 0);
            w_u16(actor_address + 0xC08, 0);
            return 1;
        }
    } else if (state == 31000) {
        if (r_u32(actor_address + 0xBE4) != 0) {
            w_u16(actor_address + 0xC08, 0);
            return 1;
        }
    } else if (state == 32000) {
        sint32 stream_index = r_s16(actor_address + 0xC0E);
        if (stream_index == 0) {
            if (sub_80039F48() == 0xFFFFFFFF) {
                w_u16(actor_address + 0xC08, 0);
                return 1;
            }
        } else {
            sint32 threshold = r_u8(actor_address + stream_index + 0xE47);
            uint32 elapsed = sub_8003A92C();
            if ((sint32)elapsed >= threshold || sub_80039F48() == 0xFFFFFFFF) {
                w_u16(actor_address + 0xC08, 0);
                return 1;
            }
        }
    } else {
        if (state <= 0) {
            return 1;
        }
        uint32 flags = r_u32(actor_address + 0xBFC);
        uint32 remaining = r_u16(actor_address + 0xC08);
        uint32 action = r_u32(actor_address + 0xC04);
        w_u32(actor_address + 0xBFC, flags | action);
        w_u16(actor_address + 0xC08, remaining - 1);
        return 0;
    }
    uint32 flags = r_u32(actor_address + 0xBFC);
    uint32 action = r_u32(actor_address + 0xC04);
    w_u32(actor_address + 0xBFC, flags | action);
    return 0;
}

uint32 sub_800CD71C(uint32 actor_address, uint32 voice_command)
{
    FUNCTION_MARKER(0x800CD71C, "s03d");
    uint32 voice_index = voice_command - 16;
    uint32 record_base = actor_address + (voice_index << 2);
    r_u32(record_base + 0xE18);
    preserve_result(record_base);
    if (sub_80039F48() != 0xFFFFFFFF) {
        return sub_80039FD4();
    }
    uint32 index = r_u32(actor_address + 0xE38) + 1;
    w_u32(actor_address + 0xE38, index);
    uint32 stream = r_u32(actor_address + (index << 2) + 0xE18);
    return sub_8003A10C(stream, 0);
}

uint32 sub_800CE40C(uint32 argument, uint32 context)
{
    FUNCTION_MARKER(0x800CE40C, "s03d");
    uint32 actor_address = actor_new(4, 0x9B8);
    if (actor_address == 0) {
        return 0;
    }
    actor_set_named(actor_address, 0x800CE060, 0x800CE344, 0x800DEE20);
    if ((sint32)sub_800CE3A4(actor_address, argument, context) < 0) {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D913C(uint32 unused_argument, uint32 script_address)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D913C, "s03d");
    actor_address = actor_new(4, 3484);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800D89A4, 0x800D8964, 0x800DF70C);
    if ((sint32)sub_800D8E00(actor_address, script_address) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800DA864(uint32 unused_argument, uint32 script_address)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800DA864, "s03d");
    actor_address = actor_new(5, 120);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800DA400, 0x800DA824, 0x800DF730);
    if ((sint32)sub_800DA598(actor_address, script_address) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

static uint32 sub_800CEF48(uint32 object_address)
{
    uint32 result;

    FUNCTION_MARKER(0x800CEF48, "s03d");
    result = sub_800CEEF4(object_address);
    result = sub_800CF538(object_address, result);
    return sub_800CEE50(object_address, result);
}

uint32 sub_800CD1F0(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CD1F0, "s03d");
    w_u32(actor_address + 0xBD0, 0x800CCE4C);
    w_u32(actor_address + 0xBD8, 0);
    w_u16(actor_address + 0x70, 0);
    w_u16(actor_address + 0x6C, 0);
    return 0x800CCE4C;
}

static uint32 sub_800D2FF4(uint32 actor_address)
{
    FUNCTION_MARKER(0x800D2FF4, "s03d");
    return r_s16(actor_address + 0x20) >= 4501;
}

uint32 sub_800D3C14(uint32 actor_address)
{
    uint32 x, y, z;

    FUNCTION_MARKER(0x800D3C14, "s03d");
    x = r_u16(actor_address + 0xB20);
    y = r_u16(actor_address + 0xB24);
    z = r_u16(actor_address + 0xB22);
    w_u16(actor_address + 0x62, 0);
    w_u16(actor_address + 0x5C, x);
    w_u16(actor_address + 0x5E, y);
    w_u16(actor_address + 0x60, z);
    return x;
}

void sub_800D4048(uint32 actor_address)
{
    FUNCTION_MARKER(0x800D4048, "s03d");
    w_u8(actor_address + 0xB32, 0);
}

uint32 sub_800D5A14(uint32 actor_address)
{
    FUNCTION_MARKER(0x800D5A14, "s03d");
    w_u16(actor_address + 0xACA, 2);
    w_u16(actor_address + 0xACC, 9);
    w_u16(actor_address + 0xAC8, 0);
    w_u32(actor_address + 0xAD0, 0);
    w_u32(actor_address + 0xADC, 1);
    return 1;
}

static uint32 sub_800D5A38(uint32 actor_address)
{
    FUNCTION_MARKER(0x800D5A38, "s03d");
    w_u16(actor_address + 0xAC8, 0);
    w_u16(actor_address + 0xACA, 0);
    w_u16(actor_address + 0xACC, 0);
    w_u32(actor_address + 0xAD0, 0);
    w_u32(actor_address + 0xADC, 1);
    return 1;
}

uint32 sub_800CAF10(uint32 unused_argument, uint32 output_address)
{
    uint32 count, parameter_address, value;

    FUNCTION_MARKER(0x800CAF10, "s03d");
    count = 0;
    for (;;)
    {
        parameter_address = gcl_next_parameter();
        if (!parameter_address)
        {
            return count;
        }
        value = gcl_parameter_to_int(parameter_address);
        w_u8(output_address, value);
        output_address += 1;
        count += 1;
    }
}

uint32 sub_800CAF6C(uint32 unused_argument, uint32 output_address)
{
    uint32 count, parameter_address, value;

    FUNCTION_MARKER(0x800CAF6C, "s03d");
    count = 0;
    for (;;)
    {
        parameter_address = gcl_next_parameter();
        if (!parameter_address)
        {
            return count;
        }
        value = gcl_parameter_to_int(parameter_address);
        w_u16(output_address, value);
        output_address += 2;
        count += 1;
    }
}

uint32 sub_800CFC58(uint32 unused_argument, uint32 output_address)
{
    uint32 count, parameter_address, value;

    FUNCTION_MARKER(0x800CFC58, "s03d");
    count = 0;
    for (;;)
    {
        parameter_address = gcl_next_parameter();
        if (!parameter_address)
        {
            return count;
        }
        value = gcl_parameter_to_int(parameter_address);
        w_u8(output_address, value);
        output_address += 1;
        count += 1;
    }
}

uint32 sub_800D7014(uint32 unused_argument, uint32 output_address)
{
    uint32 count, parameter_address, value;

    FUNCTION_MARKER(0x800D7014, "s03d");
    count = 0;
    for (;;)
    {
        parameter_address = gcl_next_parameter();
        if (!parameter_address)
        {
            return count;
        }
        value = gcl_parameter_to_int(parameter_address);
        w_u16(output_address, value);
        output_address += 2;
        count += 1;
    }
}

uint32 sub_800CAFC8(uint32 unused_argument, uint32 output_address)
{
    uint32 count, parameter_address, value;

    FUNCTION_MARKER(0x800CAFC8, "s03d");
    count = 0;
    for (;;)
    {
        parameter_address = gcl_next_parameter();
        if (!parameter_address)
        {
            return count;
        }
        value = gcl_parameter_to_int(parameter_address);
        w_u32(output_address, value);
        output_address += 4;
        count += 1;
    }
}

uint32 sub_800D82AC(uint32 unused_argument, uint32 output_address)
{
    uint32 count, parameter_address, value;

    FUNCTION_MARKER(0x800D82AC, "s03d");
    count = 0;
    for (;;)
    {
        parameter_address = gcl_next_parameter();
        if (!parameter_address)
        {
            return count;
        }
        value = gcl_parameter_to_int(parameter_address);
        w_u32(output_address, value);
        output_address += 4;
        count += 1;
    }
}

uint32 sub_800D00A4(uint32 first_argument, uint32 second_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D00A4, "s03d");
    actor_address = actor_new(4, 0xBA4);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800CF73C, 0x800CFB3C, 0x800DEF34);
    sub_800CFCB4(actor_address, first_argument, second_argument);
    return actor_address;
}

uint32 sub_800D8690(uint32 first_argument, uint32 second_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D8690, "s03d");
    actor_address = actor_new(4, 0x24);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D8210, 0x800D8280, 0x800DF6FC);
    sub_800D83FC(actor_address, first_argument, second_argument);
    return actor_address;
}

uint32 sub_800CC1A8(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue)
{
    uint32 blend_enabled, code, u, v, width, height, right, bottom;
    uint32 page, clut, result;

    FUNCTION_MARKER(0x800CC1A8, "s03d");
    w_u8(packet_address + 3, 9);
    w_u8(packet_address + 7, 0x2C);
    blend_enabled = (sint32)blend_mode < 4;
    w_u8(packet_address + 4, red);
    w_u8(packet_address + 5, green);
    w_u8(packet_address + 6, blue);
    if (blend_enabled)
    {
        code = r_u8(packet_address + 7);
        w_u8(packet_address + 7, code | 2);
    }
    u = r_u8(texture_address + 8);
    width = r_u8(texture_address + 10);
    v = r_u8(texture_address + 9);
    height = r_u8(texture_address + 11);
    right = u + width;
    w_u8(packet_address + 0x0D, v);
    w_u8(packet_address + 0x15, v);
    bottom = v + height;
    w_u8(packet_address + 0x0C, u);
    w_u8(packet_address + 0x14, right);
    w_u8(packet_address + 0x1C, u);
    w_u8(packet_address + 0x1D, bottom);
    w_u8(packet_address + 0x24, right);
    w_u8(packet_address + 0x25, bottom);
    page = r_u16(texture_address + 4);
    w_u16(packet_address + 0x16, page);
    if (blend_enabled)
    {
        page = r_u16(packet_address + 0x16);
        clut = r_u16(texture_address + 6);
        page &= 0xFF9F;
        w_u16(packet_address + 0x0E, clut);
        result = page | (blend_mode << 5);
        w_u16(packet_address + 0x16, result);
    }
    else
    {
        result = r_u16(texture_address + 6);
        w_u16(packet_address + 0x0E, result);
    }
    return result;
}

uint32 sub_800D48CC(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue)
{
    uint32 blend_enabled, code, u, v, width, height, right, bottom;
    uint32 page, clut, result;

    FUNCTION_MARKER(0x800D48CC, "s03d");
    w_u8(packet_address + 3, 9);
    w_u8(packet_address + 7, 0x2C);
    blend_enabled = (sint32)blend_mode < 4;
    w_u8(packet_address + 4, red);
    w_u8(packet_address + 5, green);
    w_u8(packet_address + 6, blue);
    if (blend_enabled)
    {
        code = r_u8(packet_address + 7);
        w_u8(packet_address + 7, code | 2);
    }
    u = r_u8(texture_address + 8);
    width = r_u8(texture_address + 10);
    v = r_u8(texture_address + 9);
    height = r_u8(texture_address + 11);
    right = u + width;
    w_u8(packet_address + 0x0D, v);
    w_u8(packet_address + 0x15, v);
    bottom = v + height;
    w_u8(packet_address + 0x0C, u);
    w_u8(packet_address + 0x14, right);
    w_u8(packet_address + 0x1C, u);
    w_u8(packet_address + 0x1D, bottom);
    w_u8(packet_address + 0x24, right);
    w_u8(packet_address + 0x25, bottom);
    page = r_u16(texture_address + 4);
    w_u16(packet_address + 0x16, page);
    if (blend_enabled)
    {
        page = r_u16(packet_address + 0x16);
        clut = r_u16(texture_address + 6);
        page &= 0xFF9F;
        w_u16(packet_address + 0x0E, clut);
        result = page | (blend_mode << 5);
        w_u16(packet_address + 0x16, result);
    }
    else
    {
        result = r_u16(texture_address + 6);
        w_u16(packet_address + 0x0E, result);
    }
    return result;
}

uint32 sub_800CBDA0(uint32 actor_address)
{
    uint32 destination, source, first, second, third, fourth, state, flags;

    FUNCTION_MARKER(0x800CBDA0, "s03d");
    destination = r_u32(actor_address + 0x20);
    source = r_u32(actor_address + 0x24);
    first = r_u32(source);
    second = r_u32(source + 4);
    third = r_u32(source + 8);
    fourth = r_u32(source + 12);
    w_u32(destination, first);
    w_u32(destination + 4, second);
    w_u32(destination + 8, third);
    w_u32(destination + 12, fourth);
    first = r_u32(source + 16);
    second = r_u32(source + 20);
    third = r_u32(source + 24);
    fourth = r_u32(source + 28);
    w_u32(destination + 16, first);
    w_u32(destination + 20, second);
    w_u32(destination + 24, third);
    w_u32(destination + 28, fourth);
    state = r_u32(actor_address + 0x28);
    destination = r_u32(actor_address + 0x20);
    flags = r_u32(destination + 0x24);
    if (state)
    {
        w_u32(destination + 0x24, flags & 0xFFFFFEFF);
        return destination;
    }
    flags |= 0x100;
    w_u32(destination + 0x24, flags);
    return flags;
}

uint32 sub_800CCDA0(uint32 flags)
{
    uint32 index;

    FUNCTION_MARKER(0x800CCDA0, "s03d");
    for (index = 0; index < 13; ++index)
    {
        if (flags & (1U << index))
        {
            return index + 2;
        }
    }
    return 0xFFFFFFFF;
}

static uint32 sub_800D4FA0_s03d(uint32 container_address, uint32 point_address, uint32 identifier)
{
    uint32 header_address, records_address, record_address, count, index, code;
    sint32 signed_count, coordinate, boundary;

    FUNCTION_MARKER(0x800D4FA0, "s03d");
    header_address = r_u32(container_address + 4);
    signed_count = r_s16(header_address);
    records_address = r_u32(header_address + 0x10);
    if (signed_count <= 0)
    {
        return 0;
    }
    count = signed_count;
    for (index = 0; index < count; ++index)
    {
        record_address = records_address + (index << 5);
        code = r_u16(record_address + 0x1E);
        if (code != identifier)
        {
            continue;
        }
        coordinate = r_s16(point_address);
        boundary = r_s16(record_address);
        if (coordinate < boundary)
        {
            continue;
        }
        boundary = r_s16(record_address + 8);
        if (coordinate > boundary)
        {
            continue;
        }
        coordinate = r_s16(point_address + 4);
        boundary = r_s16(record_address + 2);
        if (coordinate < boundary)
        {
            continue;
        }
        boundary = r_s16(record_address + 10);
        if (coordinate > boundary)
        {
            continue;
        }
        coordinate = r_s16(point_address + 2);
        boundary = r_s16(record_address + 4);
        if (coordinate < boundary)
        {
            continue;
        }
        boundary = r_s16(record_address + 12);
        if (coordinate > boundary)
        {
            continue;
        }
        return 1;
    }
    return 0;
}

uint32 sub_800D5084(uint32 container_address, uint32 point_address)
{
    uint32 header_address, records_address, record_address, count, index, code;
    sint32 signed_count, coordinate, boundary;

    FUNCTION_MARKER(0x800D5084, "s03d");
    header_address = r_u32(container_address + 4);
    signed_count = r_s16(header_address);
    records_address = r_u32(header_address + 0x10);
    if (signed_count <= 0)
    {
        return 0;
    }
    count = signed_count;
    for (index = 0; index < count; ++index)
    {
        record_address = records_address + (index << 5);
        code = r_u16(record_address + 0x1E);
        if (code != 0xDC55 && code != 0x7833)
        {
            continue;
        }
        coordinate = r_s16(point_address);
        boundary = r_s16(record_address);
        if (coordinate < boundary)
        {
            continue;
        }
        boundary = r_s16(record_address + 8);
        if (coordinate > boundary)
        {
            continue;
        }
        coordinate = r_s16(point_address + 4);
        boundary = r_s16(record_address + 2);
        if (coordinate < boundary)
        {
            continue;
        }
        boundary = r_s16(record_address + 10);
        if (coordinate > boundary)
        {
            continue;
        }
        coordinate = r_s16(point_address + 2);
        boundary = r_s16(record_address + 4);
        if (coordinate < boundary)
        {
            continue;
        }
        boundary = r_s16(record_address + 12);
        if (coordinate > boundary)
        {
            continue;
        }
        return 1;
    }
    return 0;
}

uint32 sub_800CCA04(uint32 actor_address)
{
    uint32 active;

    FUNCTION_MARKER(0x800CCA04, "s03d");
    active = r_u32(actor_address + 0xBFC) & 0x1FFF;
    if (!active)
    {
        return 0;
    }
    w_u32(actor_address + 0xBD0, 0x800CCE4C);
    w_u32(actor_address + 0xBD8, 0);
    w_u16(actor_address + 0x70, 0);
    w_u16(actor_address + 0x6C, 0);
    return 1;
}

static uint32 sub_800CC5F0(uint32 actor_address, uint32 identifier)
{
    uint32 object_address, item_address, index;
    sint32 count;

    FUNCTION_MARKER(0x800CC5F0, "s03d");
    object_address = r_u32(actor_address + 0x20);
    count = r_s16(object_address + 0x16);
    item_address = object_address + 0x18;
    index = 0;
    while ((sint32)index < count)
    {
        if (r_u16(item_address) == identifier)
        {
            return 1;
        }
        index += 1;
        item_address += 2;
    }
    return 0;
}

uint32 sub_800CAE6C(uint32 actor_address)
{
    uint32 control_address, object_address, table_address, selector;
    uint32 record_address, source_address, destination_address, index;
    sint32 selector_offset, count;

    FUNCTION_MARKER(0x800CAE6C, "s03d");
    control_address = r_u32(actor_address + 0x4C);
    selector_offset = r_s16(actor_address + 0xA86);
    object_address = r_u32(control_address + 8);
    object_address = r_u32(object_address);
    selector = r_u8(actor_address + (uint32)selector_offset + 0xA8C);
    table_address = r_u32(object_address + 0x18);
    record_address = table_address + selector * 8;
    count = r_s16(record_address);
    w_u32(actor_address + 0xA90, (uint32)count);
    if (count <= 0)
    {
        return 0xFFFFFFFF;
    }
    source_address = r_u32(record_address + 4);
    destination_address = actor_address;
    index = 0;
    do
    {
        w_u16(destination_address + 0xA94, r_u16(source_address));
        w_u16(destination_address + 0xA96, r_u16(source_address + 4));
        w_u16(destination_address + 0xA98, r_u16(source_address + 2));
        w_u16(destination_address + 0xA9A, r_u16(source_address + 6));
        source_address += 8;
        destination_address += 8;
        index += 1;
        count = r_s32(actor_address + 0xA90);
    } while ((sint32)index < count);
    return 0;
}

uint32 sub_800C6748(uint32 actor_address)
{
    uint32 buffer_index, object_address, packet_address, index, color;
    sint32 count, selected;

    FUNCTION_MARKER(0x800C6748, "s03d");
    buffer_index = 0;
    do
    {
        object_address = r_u32(actor_address + 0x20);
        count = r_s16(actor_address + 0x30);
        packet_address = r_u32(object_address + buffer_index * 4 + 0x40);
        index = 0;
        if (count > 0)
        {
            do
            {
                selected = r_s16(actor_address + 0x32);
                color = (sint32)index == selected ? 0xFF : 0x80;
                w_u8(packet_address + 4, color);
                w_u8(packet_address + 5, color);
                w_u8(packet_address + 6, color);
                count = r_s16(actor_address + 0x30);
                index += 1;
                packet_address += 0x28;
            } while ((sint32)index < count);
        }
        buffer_index += 1;
    } while (buffer_index < 2);
    return 0;
}

static uint32 sub_800C697C(void)
{
    uint32 address, left_address, lane, left_word, right_word, mask;
    uint32 first_word, second_word;
    uint32 first_source, second_source;

    FUNCTION_MARKER(0x800C697C, "s03d");
    first_source = r_u32(0x800DF7C0);
    second_source = r_u32(0x800DF7C0);
    address = first_source + 0x84;
    left_address = address + 3;
    lane = left_address & 3;
    left_word = r_masked_u32(left_address & 0xFFFFFFFC, (1U << (lane + 1)) - 1);
    left_word <<= (3 - lane) * 8;
    lane = address & 3;
    right_word = r_masked_u32(address & 0xFFFFFFFC, (0xFU << lane) & 0xF);
    mask = 0xFFFFFFFF >> (lane * 8);
    first_word = (left_word & ~mask) | (right_word >> (lane * 8));
    address = first_source + 0x88;
    left_address = address + 3;
    lane = left_address & 3;
    left_word = r_masked_u32(left_address & 0xFFFFFFFC, (1U << (lane + 1)) - 1);
    left_word <<= (3 - lane) * 8;
    lane = address & 3;
    right_word = r_masked_u32(address & 0xFFFFFFFC, (0xFU << lane) & 0xF);
    mask = 0xFFFFFFFF >> (lane * 8);
    second_word = (left_word & ~mask) | (right_word >> (lane * 8));
    address = 0x800B9F58;
    left_address = address + 3;
    lane = left_address & 3;
    w_masked_u32(left_address & 0xFFFFFFFC, first_word >> ((3 - lane) * 8), (1U << (lane + 1)) - 1);
    lane = address & 3;
    w_masked_u32(address & 0xFFFFFFFC, first_word << (lane * 8), (0xFU << lane) & 0xF);
    address = 0x800B9F5C;
    left_address = address + 3;
    lane = left_address & 3;
    w_masked_u32(left_address & 0xFFFFFFFC, second_word >> ((3 - lane) * 8), (1U << (lane + 1)) - 1);
    lane = address & 3;
    w_masked_u32(address & 0xFFFFFFFC, second_word << (lane * 8), (0xFU << lane) & 0xF);
    address = second_source + 0x8C;
    left_address = address + 3;
    lane = left_address & 3;
    left_word = r_masked_u32(left_address & 0xFFFFFFFC, (1U << (lane + 1)) - 1);
    left_word <<= (3 - lane) * 8;
    lane = address & 3;
    right_word = r_masked_u32(address & 0xFFFFFFFC, (0xFU << lane) & 0xF);
    mask = 0xFFFFFFFF >> (lane * 8);
    first_word = (left_word & ~mask) | (right_word >> (lane * 8));
    address = second_source + 0x90;
    left_address = address + 3;
    lane = left_address & 3;
    left_word = r_masked_u32(left_address & 0xFFFFFFFC, (1U << (lane + 1)) - 1);
    left_word <<= (3 - lane) * 8;
    lane = address & 3;
    right_word = r_masked_u32(address & 0xFFFFFFFC, (0xFU << lane) & 0xF);
    mask = 0xFFFFFFFF >> (lane * 8);
    second_word = (left_word & ~mask) | (right_word >> (lane * 8));
    address = 0x800B9F68;
    left_address = address + 3;
    lane = left_address & 3;
    w_masked_u32(left_address & 0xFFFFFFFC, first_word >> ((3 - lane) * 8), (1U << (lane + 1)) - 1);
    lane = address & 3;
    w_masked_u32(address & 0xFFFFFFFC, first_word << (lane * 8), (0xFU << lane) & 0xF);
    address = 0x800B9F6C;
    left_address = address + 3;
    lane = left_address & 3;
    w_masked_u32(left_address & 0xFFFFFFFC, second_word >> ((3 - lane) * 8), (1U << (lane + 1)) - 1);
    lane = address & 3;
    w_masked_u32(address & 0xFFFFFFFC, second_word << (lane * 8), (0xFU << lane) & 0xF);
    w_u16(0x800B9F80, 1);
    return 1;
}

uint32 sub_800D6DE8(void)
{
    uint32 saved_value, first_word, second_word;
    uint32 address, left_address, lane, left_word, right_word, mask;

    FUNCTION_MARKER(0x800D6DE8, "s03d");
    first_word = r_u32(0x800DFB7C);
    w_u32(0x800DFBB4, first_word);
    saved_value = r_u32(0x800DFB80);
    address = 0x800DFB88;
    left_address = address + 3;
    lane = left_address & 3;
    left_word = r_masked_u32(left_address & 0xFFFFFFFC, (1U << (lane + 1)) - 1);
    left_word <<= (3 - lane) * 8;
    lane = address & 3;
    right_word = r_masked_u32(address & 0xFFFFFFFC, (0xFU << lane) & 0xF);
    mask = 0xFFFFFFFF >> (lane * 8);
    first_word = (left_word & ~mask) | (right_word >> (lane * 8));
    address = 0x800DFB88 + 4;
    left_address = address + 3;
    lane = left_address & 3;
    left_word = r_masked_u32(left_address & 0xFFFFFFFC, (1U << (lane + 1)) - 1);
    left_word <<= (3 - lane) * 8;
    lane = address & 3;
    right_word = r_masked_u32(address & 0xFFFFFFFC, (0xFU << lane) & 0xF);
    mask = 0xFFFFFFFF >> (lane * 8);
    second_word = (left_word & ~mask) | (right_word >> (lane * 8));
    address = 0x800DFBBC;
    left_address = address + 3;
    lane = left_address & 3;
    w_masked_u32(left_address & 0xFFFFFFFC, first_word >> ((3 - lane) * 8), (1U << (lane + 1)) - 1);
    lane = address & 3;
    w_masked_u32(address & 0xFFFFFFFC, first_word << (lane * 8), (0xFU << lane) & 0xF);
    address = 0x800DFBBC + 4;
    left_address = address + 3;
    lane = left_address & 3;
    w_masked_u32(left_address & 0xFFFFFFFC, second_word >> ((3 - lane) * 8), (1U << (lane + 1)) - 1);
    lane = address & 3;
    w_masked_u32(address & 0xFFFFFFFC, second_word << (lane * 8), (0xFU << lane) & 0xF);
    w_u32(0x800DFBB8, saved_value);
    return saved_value;
}

uint32 sub_800DD21C(uint32 actor_address)
{
    uint32 message_id, state, result;

    FUNCTION_MARKER(0x800DD21C, "s03d");
    message_id = r_u16(actor_address + 0x24);
    state = r_u32(actor_address + 0x20);
    w_u32(0x800AE130, state);
    result = sub_800DAB00(message_id, 2, 0x800C6338);
    if (result == 1)
    {
        return request_actor_destruction(actor_address);
    }
    return result;
}

uint32 sub_800C8510(uint32 first_argument, uint32 second_argument)
{
    uint32 actor_address, saved_context, columns, rows;

    FUNCTION_MARKER(0x800C8510, "s03d");
    saved_context = r_u32(0x800AE120);
    if (gcl_get_option(0x44))
    {
        columns = gcl_next_integer();
        rows = gcl_next_integer();
    }
    else
    {
        columns = 1;
        rows = 1;
    }
    w_u32(0x800AE120, saved_context);
    actor_address = actor_new(5, ((columns * rows) << 5) + 0x40);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800C8150, 0x800C81A0, 0x800DEB08);
    if (!sub_800C82D0_s03d(actor_address, second_argument, first_argument, columns, rows))
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800C7E2C(uint32 actor_address, uint32 identifier)
{
    uint32 record_address, next_address, tag, length;

    FUNCTION_MARKER(0x800C7E2C, "s03d");
    record_address = r_u32(actor_address + 0x34);
    tag = r_u8(record_address);
    while (tag == 0x50)
    {
        if (r_u8(record_address + 1) == identifier)
        {
            return record_address + 3;
        }
        length = r_u8(record_address + 2);
        next_address = record_address + length + 2;
        tag = r_u8(next_address);
        record_address = next_address;
    }
    if (r_u8(record_address))
    {
        report_assertion(0x800DEB08, 0x59);
    }
    return 0;
}

uint32 sub_800C7EB0(uint32 actor_address, uint32 identifier)
{
    uint32 record_address;

    FUNCTION_MARKER(0x800C7EB0, "s03d");
    record_address = sub_800C7E2C(actor_address, identifier);
    w_u32(actor_address + 0x38, record_address);
    w_u32(actor_address + 0x3C, record_address);
    w_u32(actor_address + 0x30, 0);
    w_u16(actor_address + 0x2A, 0xFFFF);
    return 0xFFFFFFFF;
}

static uint32 sub_800C8150(uint32 actor_address)
{
    uint32 result;

    FUNCTION_MARKER(0x800C8150, "s03d");
    sub_800C7EEC(actor_address);
    result = r_u32(actor_address + 0x30);
    if ((sint32)result < 0)
    {
        return result;
    }
    if (!result)
    {
        return sub_800C7FBC(actor_address);
    }
    result -= 1;
    w_u32(actor_address + 0x30, result);
    return result;
}

uint32 sub_800D7BDC(void)
{
    uint32 state, low_byte, saved_value, first_word, second_word;
    uint32 address, left_address, lane, left_word, right_word, mask;

    FUNCTION_MARKER(0x800D7BDC, "s03d");
    state = r_u32(0x800AE170);
    low_byte = state & 0xFF;
    if (low_byte != ((state >> 8) & 0xFF) || low_byte == 0xFF)
    {
        return 0xFF;
    }
    saved_value = r_u32(0x800AE18C);
    address = 0x800AE190;
    left_address = address + 3;
    lane = left_address & 3;
    left_word = r_masked_u32(left_address & 0xFFFFFFFC, (1U << (lane + 1)) - 1);
    left_word <<= (3 - lane) * 8;
    lane = address & 3;
    right_word = r_masked_u32(address & 0xFFFFFFFC, (0xFU << lane) & 0xF);
    mask = 0xFFFFFFFF >> (lane * 8);
    first_word = (left_word & ~mask) | (right_word >> (lane * 8));
    address = 0x800AE194;
    left_address = address + 3;
    lane = left_address & 3;
    left_word = r_masked_u32(left_address & 0xFFFFFFFC, (1U << (lane + 1)) - 1);
    left_word <<= (3 - lane) * 8;
    lane = address & 3;
    right_word = r_masked_u32(address & 0xFFFFFFFC, (0xFU << lane) & 0xF);
    mask = 0xFFFFFFFF >> (lane * 8);
    second_word = (left_word & ~mask) | (right_word >> (lane * 8));
    address = 0x800DFB88;
    left_address = address + 3;
    lane = left_address & 3;
    w_masked_u32(left_address & 0xFFFFFFFC, first_word >> ((3 - lane) * 8), (1U << (lane + 1)) - 1);
    lane = address & 3;
    w_masked_u32(address & 0xFFFFFFFC, first_word << (lane * 8), (0xFU << lane) & 0xF);
    address = 0x800DFB88 + 4;
    left_address = address + 3;
    lane = left_address & 3;
    w_masked_u32(left_address & 0xFFFFFFFC, second_word >> ((3 - lane) * 8), (1U << (lane + 1)) - 1);
    lane = address & 3;
    w_masked_u32(address & 0xFFFFFFFC, second_word << (lane * 8), (0xFU << lane) & 0xF);
    w_u32(0x800DFB7C, state);
    w_u32(0x800DFB80, saved_value);
    return saved_value;
}

uint32 sub_800D6EC4(uint32 group, uint32 identifier)
{
    uint32 count, index, record_address;

    FUNCTION_MARKER(0x800D6EC4, "s03d");
    if (r_u16(0x800DFBF8) != group)
    {
        return 0;
    }
    count = r_u16(0x800DFBFA);
    record_address = 0x800DFBF8;
    for (index = 0; index < count; ++index)
    {
        if (r_u16(record_address + 4) == identifier)
        {
            return r_u16(record_address + 6);
        }
        record_address += 4;
    }
    return 0xFFFFFFFF;
}

uint32 sub_800CBF04(uint32 actor_address, uint32 controller, uint32 output_address)
{
    uint32 primitive_address, state, code, texture_address, packets_address;

    FUNCTION_MARKER(0x800CBF04, "s03d");
    w_u32(actor_address + 0x24, controller);
    primitive_address = sub_8001C50C(0x412, 1, 0, 0x800C5FE8, 0x800C5FE0);
    if (primitive_address)
    {
        sub_800189C0(primitive_address);
        state = r_u32(0x800AE130);
        w_u16(primitive_address + 0x28, state);
    }
    w_u32(actor_address + 0x20, primitive_address);
    if (!primitive_address)
    {
        return 0xFFFFFFFF;
    }
    if (output_address)
    {
        w_u32(output_address, actor_address + 0x28);
    }
    primitive_address = r_u32(actor_address + 0x20);
    w_u32(actor_address + 0x28, 1);
    w_u16(primitive_address + 0x28, 0);
    primitive_address = r_u32(actor_address + 0x20);
    w_u16(primitive_address + 0x2E, 200);
    code = string_code(0x800DED04);
    texture_address = sub_8001E310(code);
    if (!texture_address)
    {
        return 0xFFFFFFFF;
    }
    primitive_address = r_u32(actor_address + 0x20);
    packets_address = r_u32(primitive_address + 0x40);
    sub_800D6430(packets_address, texture_address, 250);
    primitive_address = r_u32(actor_address + 0x20);
    packets_address = r_u32(primitive_address + 0x44);
    sub_800D6430(packets_address, texture_address, 200);
    return 0;
}

uint32 sub_800D51B0(uint32 actor_address, uint32 first_argument, uint32 second_argument)
{
    uint32 result, count, next, value;

    FUNCTION_MARKER(0x800D51B0, "s03d");
    w_u32(actor_address + 0x20, 0);
    result = sub_800D4FA0_s03d(first_argument, second_argument, 0xCA85);
    if (result)
    {
        w_u32(actor_address + 0x24, 60);
        return 0;
    }
    count = r_u32(actor_address + 0x24);
    if ((sint32)count <= 0)
    {
        return sub_800D4FA0_s03d(first_argument, second_argument, 0xDC55);
    }
    next = r_u32(actor_address + 0x24);
    value = 360 - (count << 1);
    w_u32(actor_address + 0x20, value);
    w_u32(actor_address + 0x24, next - 1);
    return 1;
}

uint32 sub_800C7EEC(uint32 actor_address)
{
    uint32 message_words[2];
    uint32 result, count, message_address, opcode;

    FUNCTION_MARKER(0x800C7EEC, "s03d");
    result = find_current_message(r_u16(actor_address + 0x28), xport_host_ref(message_words));
    count = result;
    if ((sint32)count <= 0)
    {
        return result;
    }
    do
    {
        message_address = message_words[0];
        opcode = r_u16(message_address + 4);
        if (opcode == 0xBCD2)
        {
            sub_800C7EB0(actor_address, r_u16(message_address + 6));
        }
        else if (opcode == 0x0E4E)
        {
            sub_800C7BD4(actor_address, r_u16(message_address + 6));
            w_u32(actor_address + 0x3C, 0);
        }
        else if (opcode == 0xC927)
        {
            sub_800C7BD4(actor_address, 0);
            w_u32(actor_address + 0x3C, 0);
        }
        result = message_words[0] + 0x14;
        count -= 1;
        message_words[0] = result;
    } while ((sint32)count > 0);
    return result;
}

uint32 sub_800D53A0(uint32 actor_address)
{
    uint32 selector, pose_address, root_address, state_address, state, resource_address;
    sint32 identifier, index;

    FUNCTION_MARKER(0x800D53A0, "s03d");
    selector = sub_800D5278(actor_address);
    if (!selector)
    {
        return 0;
    }
    if (r_s16(0x800DFB5A) >= 0x30)
    {
        return 1;
    }
    if (selector == 1)
    {
        pose_address = r_u32(r_u32(0x800AE1A0)) + 0x498;
    }
    else
    {
        pose_address = r_u32(r_u32(0x800AE1A0)) + 0x5AC;
    }
    sub_800D5308();
    root_address = r_u32(0x800B7E50);
    index = r_s16(0x800DFB58);
    state_address = r_u32(root_address + 0x2C);
    identifier = r_s16(root_address + 0x78);
    state = r_u32(state_address);
    resource_address = r_u32(actor_address + 0x20);
    index -= 1;
    w_u32(0x800AE130, state);
    return sub_800D4C24_s03d(pose_address, selector, identifier, index, resource_address);
}

uint32 sub_800D5278(uint32 actor_address)
{
    uint32 root_address, link_address, resource_address, result, mode;

    FUNCTION_MARKER(0x800D5278, "s03d");
    root_address = r_u32(0x800B7E50);
    link_address = r_u32(root_address + 0x2C);
    resource_address = r_u32(link_address + 8);
    result = sub_800D3FF8();
    if (!result)
    {
        return 0;
    }
    result = sub_800D51B0(actor_address, resource_address, 0x800AE190);
    if (!result)
    {
        return 0;
    }
    mode = r_u32(0x800AE154);
    if (mode == 2)
    {
        return 1;
    }
    return mode == 10 ? 2 : 0;
}

uint32 sub_800D085C(sint32 first_angle, sint32 second_angle)
{
    uint32 difference;

    FUNCTION_MARKER(0x800D085C, "s03d");
    if (second_angle < 0 || first_angle < 0)
    {
        return 0;
    }
    difference = sub_80017664(first_angle, second_angle);
    if (difference + 0x380 >= 0x701)
    {
        return 0;
    }
    return (sint32)difference < 0 ? 2 : 1;
}

static uint32 sub_800D4C24_s03d(uint32 pose_address, uint32 selector, sint32 identifier, sint32 index, uint32 resource_address)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D4C24, "s03d");
    actor_address = actor_new(4, 0x54);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D483C, 0x800D4BAC, 0x800DF518);
    w_u32(actor_address + 0x4C, index);
    if ((sint32)sub_800D49CC(actor_address, pose_address, selector, identifier) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x48, resource_address);
    return actor_address;
}

static uint32 sub_800D483C(uint32 actor_address)
{
    uint32 count, next, scaled, value, primitive_address;
    sint32 quotient;

    FUNCTION_MARKER(0x800D483C, "s03d");
    count = r_u32(actor_address + 0x48);
    next = count + 1;
    w_u32(actor_address + 0x48, next);
    if ((sint32)next >= 391)
    {
        request_actor_destruction(actor_address);
    }
    count = r_u32(actor_address + 0x48);
    scaled = count * 48;
    quotient = (sint32)scaled / 690;
    value = 48 - quotient;
    primitive_address = r_u32(actor_address + 0x20);
    (void)r_u32(actor_address + 0x24);
    return sub_800D35A0(primitive_address, value, value, value);
}

static uint32 sub_800D0A50(uint32 actor_address)
{
    uint32 control_address;

    FUNCTION_MARKER(0x800D0A50, "s03d");
    control_address = actor_address + 0x900;
    sub_8002F614(control_address, 7, 5, 0, 3, 0x800C6130);
    sub_8002ED58(control_address, actor_address + 0x20);
    return sub_8002F0C8(control_address);
}

uint32 sub_800CA354(uint32 actor_address)
{
    uint32 object_address, mesh_address, flags;

    FUNCTION_MARKER(0x800CA354, "s03d");
    object_address = r_u32(actor_address + 0x20);
    mesh_address = r_u32(object_address);
    flags = r_u32(mesh_address + 0x28);
    if (flags & 0x80)
    {
        object_address = r_u32(actor_address + 0x24);
        flags = r_u32(object_address + 0x24) | 0x100;
        w_u32(object_address + 0x24, flags);
        return flags;
    }
    object_address = r_u32(actor_address + 0x24);
    flags = r_u32(object_address + 0x24) & 0xFFFFFEFF;
    w_u32(object_address + 0x24, flags);
    sub_800CA06C(actor_address);
    return sub_800CA29C_s03d(actor_address);
}

uint32 sub_800D41A8(uint32 actor_address)
{
    FUNCTION_MARKER(0x800D41A8, "s03d");
    if (r_s16(actor_address + 0x8E0) < 45)
    {
        sub_800D3C14(actor_address);
        sub_800D4120(actor_address);
        sub_800D4048(actor_address);
        sub_800D405C(actor_address);
        sub_800D6870(actor_address);
        sub_800D3BB0_s03d(actor_address);
    }
    return sub_800D3008_s03d(actor_address);
}

uint32 sub_800DA0F8(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument)
{
    uint32 allocation, mode, packets_address, value;

    FUNCTION_MARKER(0x800DA0F8, "s03d");
    allocation = allocate_heap2_block(0x140);
    if (!allocation)
    {
        return 0xFFFFFFFF;
    }
    w_u32(actor_address + 0x24, allocation);
    w_u32(actor_address + 0x34, allocation + 0xA0);
    w_u32(actor_address + 0x54, third_argument);
    mode = third_argument;
    if (mode == 1 || mode == 2)
    {
        mode = 0;
    }
    packets_address = r_u32(actor_address + 0x24);
    sub_800D99A4(packets_address, actor_address, 1, 0, mode, 1);
    packets_address = r_u32(actor_address + 0x34);
    sub_800D99A4(packets_address, actor_address, 1, 1, mode, 1);
    value = sub_800176AC(0x1000);
    w_u32(actor_address + 0x5C, value);
    w_u32(actor_address + 0x60, 4);
    w_u32(actor_address + 0x58, first_argument);
    if (!second_argument)
    {
        w_u32(actor_address + 0x68, 0x18);
        w_u32(actor_address + 0x64, 0);
        w_u32(actor_address + 0x6C, 0x28);
    }
    else
    {
        w_u32(actor_address + 0x64, 0);
        w_u32(actor_address + 0x68, 0);
        w_u32(actor_address + 0x6C, 0);
    }
    return 0;
}

static uint32 sub_800DA214(uint32 first_argument, uint32 second_argument, uint32 third_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800DA214, "s03d");
    actor_address = actor_new(7, 0x80);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D9F5C, 0x800DA0C8, 0x800DF720);
    if ((sint32)sub_800DA0F8(actor_address, first_argument, second_argument, third_argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, 0xFFFFFFFF);
    return actor_address;
}

uint32 sub_800DA2C4(uint32 saved_argument)
{
    uint32 actor_address, option_address, first_argument, second_argument, third_argument;

    FUNCTION_MARKER(0x800DA2C4, "s03d");
    first_argument = 0;
    second_argument = 0;
    third_argument = 0;
    actor_address = actor_new(7, 0x80);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D9F5C, 0x800DA0C8, 0x800DF720);
    option_address = gcl_get_option(100);
    if (option_address)
    {
        first_argument = sub_800219DC(option_address);
        second_argument = sub_800219DC(option_address);
        third_argument = sub_800219DC(option_address);
    }
    if ((sint32)sub_800DA0F8(actor_address, first_argument, second_argument, third_argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, saved_argument);
    return actor_address;
}

uint32 sub_800D5178(uint32 container_address, uint32 point_address)
{
    FUNCTION_MARKER(0x800D5178, "s03d");
    if (r_s16(0x800DFB5A) <= 0)
    {
        return 0;
    }
    return sub_800D5084(container_address, point_address);
}

uint32 sub_800CA41C(uint32 actor_address, uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue)
{
    uint32 primitive_address, state, code, texture_address, slot_address, packet_address;
    uint32 index, u, width, v, height, right, bottom, attribute, vertex_address;
    uint32 address, left_address, lane, left_word, right_word, mask, first_word, second_word;

    FUNCTION_MARKER(0x800CA41C, "s03d");
    primitive_address = sub_8001C50C(0x12, 1, 0, actor_address + 0x28, 0);
    if (primitive_address)
    {
        sub_800189C0(primitive_address);
        state = r_u32(0x800AE130);
        w_u16(primitive_address + 0x28, state);
    }
    w_u32(actor_address + 0x24, primitive_address);
    if (!primitive_address)
    {
        return 0xFFFFFFFF;
    }
    w_u16(primitive_address + 0x28, 0);
    code = string_code(0x800DEB80);
    texture_address = sub_8001E310(code);
    if (!texture_address)
    {
        return 0xFFFFFFFF;
    }
    slot_address = primitive_address;
    for (index = 0; index < 2; ++index)
    {
        packet_address = r_u32(slot_address + 0x40);
        w_u8(packet_address + 3, 9);
        w_u8(packet_address + 7, 0x2E);
        w_u8(packet_address + 4, red);
        w_u8(packet_address + 5, green);
        w_u8(packet_address + 6, blue);
        u = r_u8(texture_address + 8);
        width = r_u8(texture_address + 10);
        v = r_u8(texture_address + 9);
        height = r_u8(texture_address + 11);
        right = u + width;
        w_u8(packet_address + 0xD, v);
        w_u8(packet_address + 0x15, v);
        bottom = v + height;
        w_u8(packet_address + 0xC, u);
        w_u8(packet_address + 0x14, right);
        w_u8(packet_address + 0x1C, u);
        w_u8(packet_address + 0x1D, bottom);
        w_u8(packet_address + 0x24, right);
        w_u8(packet_address + 0x25, bottom);
        attribute = r_u16(texture_address + 4);
        w_u16(packet_address + 0x16, attribute);
        attribute = r_u16(texture_address + 6);
        w_u16(packet_address + 0xE, attribute);
        slot_address += 4;
    }
    vertex_address = actor_address + 0x28;
    for (index = 0; index < 4; ++index)
    {
        address = 0x800ADAF4;
        left_address = address + 3;
        lane = left_address & 3;
        left_word = r_masked_u32(left_address & 0xFFFFFFFC, (1 << (lane + 1)) - 1);
        left_word <<= (3 - lane) * 8;
        lane = address & 3;
        right_word = r_masked_u32(address & 0xFFFFFFFC, (0xF << lane) & 0xF);
        mask = 0xFFFFFFFF >> (lane * 8);
        first_word = (left_word & ~mask) | (right_word >> (lane * 8));
        address = 0x800ADAF4 + 4;
        left_address = address + 3;
        lane = left_address & 3;
        left_word = r_masked_u32(left_address & 0xFFFFFFFC, (1 << (lane + 1)) - 1);
        left_word <<= (3 - lane) * 8;
        lane = address & 3;
        right_word = r_masked_u32(address & 0xFFFFFFFC, (0xF << lane) & 0xF);
        mask = 0xFFFFFFFF >> (lane * 8);
        second_word = (left_word & ~mask) | (right_word >> (lane * 8));
        address = vertex_address;
        left_address = address + 3;
        lane = left_address & 3;
        w_masked_u32(left_address & 0xFFFFFFFC, first_word >> ((3 - lane) * 8), (1 << (lane + 1)) - 1);
        lane = address & 3;
        w_masked_u32(address & 0xFFFFFFFC, first_word << (lane * 8), (0xF << lane) & 0xF);
        address = vertex_address + 4;
        left_address = address + 3;
        lane = left_address & 3;
        w_masked_u32(left_address & 0xFFFFFFFC, second_word >> ((3 - lane) * 8), (1 << (lane + 1)) - 1);
        lane = address & 3;
        w_masked_u32(address & 0xFFFFFFFC, second_word << (lane * 8), (0xF << lane) & 0xF);
        w_u16(vertex_address, index & 1 ? 0x190 : 0xFE70);
        w_u16(vertex_address + 4, index & 2 ? 0x190 : 0xFE70);
        vertex_address += 8;
    }
    primitive_address = r_u32(actor_address + 0x24);
    w_u32(primitive_address + 0x14, 0);
    primitive_address = r_u32(actor_address + 0x24);
    w_u32(primitive_address + 0x18, 0xFFFF86E8);
    primitive_address = r_u32(actor_address + 0x24);
    w_u32(primitive_address + 0x1C, 0);
    w_u32(actor_address + 0x20, reference_address);
    address = actor_address + 0x48;
    left_address = address + 3;
    lane = left_address & 3;
    w_masked_u32(left_address & 0xFFFFFFFC, packed_first >> ((3 - lane) * 8), (1 << (lane + 1)) - 1);
    lane = address & 3;
    w_masked_u32(address & 0xFFFFFFFC, packed_first << (lane * 8), (0xF << lane) & 0xF);
    address = actor_address + 0x4C;
    left_address = address + 3;
    lane = left_address & 3;
    w_masked_u32(left_address & 0xFFFFFFFC, packed_second >> ((3 - lane) * 8), (1 << (lane + 1)) - 1);
    lane = address & 3;
    w_masked_u32(address & 0xFFFFFFFC, packed_second << (lane * 8), (0xF << lane) & 0xF);
    w_u32(actor_address + 0x50, first_value_address);
    w_u32(actor_address + 0x54, second_value_address);
    return 0;
}

static uint32 sub_800CA660(uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue, uint32 unused_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800CA660, "s03d");
    (void)unused_argument;
    actor_address = actor_new(5, 0x58);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800CA354, 0x800CA3DC, 0x800DEB88);
    if ((sint32)sub_800CA41C(actor_address, reference_address, packed_first, packed_second, first_value_address, second_value_address, red, green, blue) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D9F5C(uint32 actor_address)
{
    uint32 message_id, value, buffer_index, packet_address, ordering_table;
    uint32 first_mode, second_mode, index, packet_tag, head_tag;
    sint32 mode;

    FUNCTION_MARKER(0x800D9F5C, "s03d");
    message_id = r_u32(actor_address + 0x20);
    if (message_id != 0xFFFFFFFF && sub_80027864(actor_address, message_id, 0x3223))
    {
        return request_actor_destruction(actor_address);
    }
    value = r_u32(actor_address + 0x5C) + 1;
    w_u32(actor_address + 0x5C, value);
    sub_800D9804();
    value = r_u32(actor_address + 0x60);
    if ((sint32)value > 0)
    {
        value -= 1;
        w_u32(actor_address + 0x60, value);
        return value;
    }
    second_mode = 1;
    buffer_index = r_u32(0x800AE0A0);
    mode = r_s32(actor_address + 0x54);
    packet_address = r_u32(actor_address + (buffer_index << 4) + 0x24);
    ordering_table = r_u32(0x800B4358 + (buffer_index << 2));
    first_mode = 0;
    if (mode == 1)
    {
        second_mode = 2;
    }
    else if (mode > 1)
    {
        if (mode == 2)
        {
            second_mode = 3;
        }
        else if (mode == 3)
        {
            first_mode = 3;
        }
    }
    buffer_index = r_u32(0x800AE0A0);
    sub_800D99A4(packet_address, actor_address, 0, buffer_index, first_mode, second_mode);
    for (index = 0; index < 4; ++index)
    {
        packet_tag = r_u32(packet_address);
        head_tag = r_u32(ordering_table);
        w_u32(packet_address, (packet_tag & 0xFF000000) | (head_tag & 0xFFFFFF));
        head_tag = r_u32(ordering_table);
        w_u32(ordering_table, (head_tag & 0xFF000000) | (packet_address & 0xFFFFFF));
        packet_address += 0x28;
    }
    return 0;
}

uint32 sub_800D9804(void)
{
    uint32 buffer_index, first_packet, second_packet, third_packet, ordering_table;
    uint32 secondary_table, packet_tag, head_tag, code, result;

    FUNCTION_MARKER(0x800D9804, "s03d");
    buffer_index = r_u32(0x800AE0A0);
    first_packet = 0x800DFCD8 + (buffer_index << 4);
    ordering_table = r_u32(0x800B416C + (buffer_index << 2));
    sub_800DE9F0(first_packet);
    w_u16(first_packet + 8, 0xFF60);
    w_u16(first_packet + 0xA, 0xFF90);
    w_u16(first_packet + 0xC, 0x140);
    packet_tag = r_u32(first_packet);
    code = r_u8(first_packet + 7);
    w_u16(first_packet + 0xE, 0xE0);
    w_u8(first_packet + 4, 0);
    w_u8(first_packet + 5, 0);
    w_u8(first_packet + 6, 0);
    w_u8(first_packet + 7, code | 2);
    head_tag = r_u32(ordering_table + 0x3FC);
    w_u32(first_packet, (packet_tag & 0xFF000000) | (head_tag & 0xFFFFFF));
    buffer_index = r_u32(0x800AE0A0);
    head_tag = r_u32(ordering_table + 0x3FC);
    second_packet = 0x800DFCF8 + (((buffer_index << 1) + buffer_index) << 2);
    w_u32(ordering_table + 0x3FC, (head_tag & 0xFF000000) | (first_packet & 0xFFFFFF));
    sub_800931A4(second_packet, 1);
    packet_tag = r_u32(second_packet);
    head_tag = r_u32(ordering_table + 0x3FC);
    buffer_index = r_u32(0x800AE0A0);
    third_packet = 0x800DFD18 + (((buffer_index << 1) + buffer_index) << 2);
    w_u32(second_packet, (packet_tag & 0xFF000000) | (head_tag & 0xFFFFFF));
    head_tag = r_u32(ordering_table + 0x3FC);
    w_u32(ordering_table + 0x3FC, (head_tag & 0xFF000000) | (second_packet & 0xFFFFFF));
    secondary_table = r_u32(0x800B4358 + (buffer_index << 2));
    sub_800931A4(third_packet, 1);
    packet_tag = r_u32(third_packet);
    head_tag = r_u32(secondary_table);
    w_u32(third_packet, (packet_tag & 0xFF000000) | (head_tag & 0xFFFFFF));
    head_tag = r_u32(secondary_table);
    result = (head_tag & 0xFF000000) | (third_packet & 0xFFFFFF);
    w_u32(secondary_table, result);
    return result;
}

void sub_800DB238(uint32 packet_address, sint32 packet_count)
{
    FUNCTION_MARKER(0x800DB238, "s03d");
    if (packet_count > 0)
    {
        do
        {
            sub_800DE9B0(packet_address);
            w_u8(packet_address + 4, 0x80);
            w_u8(packet_address + 5, 0x80);
            w_u8(packet_address + 6, 0x80);
            packet_count -= 1;
            packet_address += 0x28;
        } while (packet_count > 0);
    }
}

uint32 sub_800DBA50(uint32 actor_address, uint32 owner_value, uint32 source_value, uint32 side_length, uint32 mode)
{
    uint32 square, scaled, block_address, packet_address;
    sint32 packet_count;

    FUNCTION_MARKER(0x800DBA50, "s03d");
    w_u32(actor_address + 0x50, side_length);
    w_u32(actor_address + 0x54, side_length);
    square = side_length * side_length;
    w_u32(actor_address + 0x24, owner_value);
    w_u32(actor_address + 0x4C, source_value);
    w_u32(actor_address + 0x58, 0x10);
    w_u32(actor_address + 0x5C, 0x10);
    scaled = square * 5;
    block_address = allocate_heap2_block((scaled << 4) + 0x40);
    w_u32(actor_address + 0x48, block_address);
    w_u32(block_address + 0x38, block_address + 0x40);
    block_address = r_u32(actor_address + 0x48);
    packet_address = r_u32(block_address + 0x38);
    w_u32(block_address + 0x3C, packet_address + (scaled << 3));
    block_address = r_u32(actor_address + 0x48);
    w_u32(actor_address + 0x64, mode);
    packet_address = r_u32(block_address + 0x38);
    packet_count = (sint32)square;
    sub_800DB238(packet_address, packet_count);
    block_address = r_u32(actor_address + 0x48);
    packet_address = r_u32(block_address + 0x3C);
    sub_800DB238(packet_address, packet_count);
    return 0;
}

uint32 sub_800DBB1C(uint32 owner_value, uint32 source_value, uint32 side_length, uint32 mode)
{
    uint32 actor_address, result;

    FUNCTION_MARKER(0x800DBB1C, "s03d");
    actor_address = actor_new(3, 0x6C);
    if (actor_address == 0)
    {
        return actor_address;
    }
    actor_set_named(actor_address, 0x800DB624, 0x800DBA20, 0x800DF73C);
    result = sub_800DBA50(actor_address, owner_value, source_value, side_length, mode);
    if ((sint32)result < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x60, 1);
    result = string_code(0x800DF748);
    w_u32(actor_address + 0x20, result);
    return actor_address;
}
