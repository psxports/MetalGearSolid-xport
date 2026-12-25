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
    if (duration == 0 || (duration == 0xFFFFFFFF && numerator == 0x80000000))
        abort();
    brightness = (uint32)((sint32)numerator / (sint32)duration);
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
        if (divisor == 0 || (divisor == 0xFFFFFFFF && product == 0x80000000))
            abort();
        brightness = (uint32)((sint32)product / (sint32)divisor);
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
