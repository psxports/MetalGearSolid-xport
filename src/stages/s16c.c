#include "s16c.h"
#include "../batch.h"
#include <stdlib.h>
#include <string.h>

uint32 sub_800DD57C(uint32 option)
{
    FUNCTION_MARKER(0x800DD57C, "s16c");
    return gcl_option_integer_or(option & 0xFF, 0);
}

uint32 sub_800DD5A0(uint32 option, uint32 default_value)
{
    uint32 parameter_address;

    FUNCTION_MARKER(0x800DD5A0, "s16c");
    parameter_address = gcl_get_option(option & 0xFF);
    if (parameter_address)
        return gcl_parameter_to_int(parameter_address) & 0xFFFF;
    return default_value & 0xFFFF;
}

uint32 sub_800DD5E8(uint32 option)
{
    FUNCTION_MARKER(0x800DD5E8, "s16c");
    return sub_800DD5A0(option & 0xFF, 0) & 0xFFFF;
}

uint32 sub_800DD60C(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address)
{
    uint32 parameter_address;

    FUNCTION_MARKER(0x800DD60C, "s16c");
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

uint32 sub_800DD68C(uint32 option, uint32 vector_address)
{
    FUNCTION_MARKER(0x800DD68C, "s16c");
    return sub_800DD60C(option & 0xFF, 0, 0, 0, vector_address);
}

uint32 sub_800D39B0(void)
{
    FUNCTION_MARKER(0x800D39B0, "s16c");
    return r_u32(0x800E1A18);
}

uint32 sub_800DD6BC(uint32 message_id, uint32 candidate_count, uint32 codes_address)
{
    uint32 message_storage;
    uint32 message_address;
    uint32 remaining;
    uint32 code;
    uint32 index;
    uint32 result;

    FUNCTION_MARKER(0x800DD6BC, "s16c");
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
                w_u32(0x800E1DB0, r_u16(message_address + 6));
            }
        }
        --remaining;
        message_address += 20;
    }
    return result;
}

uint32 sub_800DD76C(void)
{
    FUNCTION_MARKER(0x800DD76C, "s16c");
    return r_u32(0x800E1DB0);
}

uint32 sub_800DD7AC(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address)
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

    FUNCTION_MARKER(0x800DD7AC, "s16c");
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

uint32 sub_800DDA6C(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result)
{
    uint32 entry_address;
    uint32 index;
    uint32 resource_address;
    uint32 result;

    FUNCTION_MARKER(0x800DDA6C, "s16c");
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

sint32 sub_800DEB2C(uint32 actor_address, uint32 flags, uint32 duration)
{
    uint32 packets_address;
    uint32 draw_mode;
    uint32 first_word;
    uint32 second_word;
    uint32 third_word;
    uint32 fourth_word;
    uint32 brightness;

    FUNCTION_MARKER(0x800DEB2C, "s16c");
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

uint32 sub_800DE8A0(uint32 actor_address)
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

    FUNCTION_MARKER(0x800DE8A0, "s16c");
    if (r_u32(0x800AE0A8) == 0)
    {
        message = sub_800DD6BC(r_u16(actor_address + 0x20), 2, 0x800C5E80);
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

uint32 sub_800DEC58(uint32 flags, uint32 duration)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800DEC58, "s16c");
    actor_address = actor_new(3, 60);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800DE8A0, 0x800DEAFC, 0x800E16F0);
    if (sub_800DEB2C(actor_address, flags, duration) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, 0x62FE);
    return actor_address;
}

uint32 sub_800DECF8(uint32 message_id)
{
    uint32 actor_address;
    uint32 flags;
    uint32 duration;

    FUNCTION_MARKER(0x800DECF8, "s16c");
    actor_address = actor_new(3, 60);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800DE8A0, 0x800DEAFC, 0x800E16F0);
    flags = sub_800DD57C(109);
    duration = sub_800DD57C(115);
    if (sub_800DEB2C(actor_address, flags, duration) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, message_id);
    return actor_address;
}

sint32 sub_800DF174(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 packets_address;
    uint32 source_address;
    uint32 destination_address;
    uint32 first_word, second_word, third_word, fourth_word;
    uint32 color;

    FUNCTION_MARKER(0x800DF174, "s16c");
    packets_address = allocate_heap2_block(224);
    w_u32(actor_address + 0x30, packets_address);
    if (packets_address == 0)
        report_assertion(0x800E16FC, 195);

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

uint32 sub_800DF440(uint32 time_value, uint32 enable_value)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800DF440, "s16c");
    actor_address = actor_new(3, 84);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800DEDA4, 0x800DF144, 0x800E16FC);
    if (sub_800DF174(actor_address, time_value, enable_value) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, 0x7A05);
    return actor_address;
}

uint32 sub_800DF4EC(uint32 message_id)
{
    uint32 actor_address;
    uint32 time_value;
    uint32 enable_value;

    FUNCTION_MARKER(0x800DF4EC, "s16c");
    actor_address = actor_new(3, 84);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800DEDA4, 0x800DF144, 0x800E16FC);
    time_value = sub_800DD57C(116);
    enable_value = sub_800DD57C(101);
    if (sub_800DF174(actor_address, time_value, enable_value) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, message_id);
    return actor_address;
}

uint32 sub_800DEDA4(uint32 actor_address)
{
    uint32 message, state, ordering_address, frame, packets_address;
    uint32 field_address, threshold, progress, product, divisor, brightness;
    uint32 colors[2];
    uint32 index, packet_address, packet_tag, head, linked, color, frame_offset;
    uint32 result, remaining;

    FUNCTION_MARKER(0x800DEDA4, "s16c");
    if (r_u32(0x800AE0A8) == 0)
    {
        message = sub_800DD6BC(r_u16(actor_address + 0x20), 2, 0x800C5E84);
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

uint32 sub_800D487C(uint32 unused_parameter, uint32 vector_address)
{
    uint32 count;
    uint32 parameter_address;

    FUNCTION_MARKER(0x800D487C, "s16c");
    count = 0;
    while ((parameter_address = gcl_next_parameter()) != 0)
    {
        gcl_parameter_to_vector(parameter_address, vector_address);
        vector_address += 8;
        ++count;
    }
    return count;
}

uint32 sub_800DB814(uint32 unused_parameter, uint32 vector_address)
{
    uint32 count;
    uint32 parameter_address;

    FUNCTION_MARKER(0x800DB814, "s16c");
    count = 0;
    while ((parameter_address = gcl_next_parameter()) != 0)
    {
        gcl_parameter_to_vector(parameter_address, vector_address);
        vector_address += 8;
        ++count;
    }
    return count;
}

sint32 sub_800DB86C(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 parameter_address, value, packets_address, mode;
    uint32 first_word, second_word, third_word, fourth_word;

    FUNCTION_MARKER(0x800DB86C, "s16c");
    w_u32(actor_address + 0x6C, 0);
    w_u32(actor_address + 0x58, argument);
    w_u32(actor_address + 0x54, context);
    w_u32(0x800AE130, context);
    parameter_address = gcl_get_option(116);
    if (parameter_address != 0)
    {
        value = gcl_parameter_to_int(parameter_address);
        w_u32(actor_address + 0x60, value);
        if ((sint32)value < 2)
            w_u32(actor_address + 0x60, 1);
    }
    else
        w_u32(actor_address + 0x60, 64);
    parameter_address = gcl_get_option(99);
    if (parameter_address != 0)
        sub_800DB814(parameter_address, actor_address + 0x44);
    else
    {
        w_u16(actor_address + 0x44, 0);
        w_u16(actor_address + 0x46, 0);
        w_u16(actor_address + 0x48, 0);
        w_u16(actor_address + 0x4C, 255);
        w_u16(actor_address + 0x4E, 0);
        w_u16(actor_address + 0x50, 0);
    }
    parameter_address = gcl_get_option(115);
    mode = parameter_address != 0 ? (uint32)((sint32)gcl_parameter_to_int(parameter_address) % 3) : 1;
    w_u32(actor_address + 0x64, mode);
    if (r_u32(actor_address + 0x64) == 2)
    {
        first_word = r_u16(actor_address + 0x44);
        second_word = r_u16(actor_address + 0x46);
        w_u16(actor_address + 0x44, 255 - first_word);
        first_word = r_u16(actor_address + 0x48);
        w_u16(actor_address + 0x46, 255 - second_word);
        second_word = r_u16(actor_address + 0x4C);
        w_u16(actor_address + 0x48, 255 - first_word);
        first_word = r_u16(actor_address + 0x4E);
        w_u16(actor_address + 0x4C, 255 - second_word);
        second_word = r_u16(actor_address + 0x50);
        w_u16(actor_address + 0x4E, 255 - first_word);
        w_u16(actor_address + 0x50, 255 - second_word);
    }
    packets_address = allocate_heap2_block(48);
    w_u32(actor_address + 0x20, packets_address);
    if (packets_address == 0)
        return -1;

    w_u8(packets_address + 3, 1);
    mode = r_u32(actor_address + 0x64);
    w_u8(packets_address + 11, 1);
    w_u32(packets_address + 4, ((mode << 5) & 0x9FF) | 0xE1000200);
    mode = r_u32(actor_address + 0x64);
    w_u8(packets_address + 0x13, 3);
    w_u8(packets_address + 0x17, 0x62);
    w_u16(packets_address + 0x18, 0xFF60);
    w_u16(packets_address + 0x1A, 0xFF90);
    w_u16(packets_address + 0x1C, 320);
    w_u16(packets_address + 0x1E, 224);
    w_u32(packets_address + 12, ((mode << 5) & 0x9FF) | 0xE1000200);
    first_word = r_u32(packets_address + 0x10);
    second_word = r_u32(packets_address + 0x14);
    third_word = r_u32(packets_address + 0x18);
    fourth_word = r_u32(packets_address + 0x1C);
    w_u32(packets_address + 0x20, first_word);
    w_u32(packets_address + 0x24, second_word);
    w_u32(packets_address + 0x28, third_word);
    w_u32(packets_address + 0x2C, fourth_word);
    w_u8(packets_address + 0x14, 0);
    w_u8(packets_address + 0x15, 0);
    w_u8(packets_address + 0x16, 0);
    w_u8(packets_address + 0x24, 0);
    w_u8(packets_address + 0x25, 0);
    w_u8(packets_address + 0x26, 0);

    /* aligned actor ABI makes each original packed pair two complete accesses */
    (void)r_u32(0x800ADAF4);
    first_word = r_u32(0x800ADAF4);
    (void)r_u32(0x800ADAF8);
    second_word = r_u32(0x800ADAF8);
    w_u32(actor_address + 0x30, first_word);
    w_u32(actor_address + 0x30, first_word);
    w_u32(actor_address + 0x34, second_word);
    w_u32(actor_address + 0x34, second_word);
    value = r_u32(actor_address + 0x60);
    w_u16(actor_address + 0x38, 0);
    w_u16(actor_address + 0x3A, 0);
    w_u16(actor_address + 0x3C, 0);
    w_u32(actor_address + 0x28, 1);
    w_u32(actor_address + 0x40, 0);
    w_u32(actor_address + 0x5C, 0);
    w_u32(actor_address + 0x24, value);
    return 0;
}

uint32 sub_800DBD10(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800DBD10, "s16c");
    actor_address = actor_new(3, 0x70);
    if (!actor_address)
        return 0;
    actor_set_named(actor_address, 0x800DB4E8, 0x800DB7DC, 0x800E16A4);
    if (sub_800DB86C(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800DB310(uint32 actor_address)
{
    uint32 result, elapsed, duration, index, progress, divisor, product;
    uint32 frame, packets_address;
    sint32 target, start;
    uint16 colors[3];

    FUNCTION_MARKER(0x800DB310, "s16c");
    result = r_u32(0x800AE0A8);
    if (result != 0)
        return result;
    elapsed = r_u32(actor_address + 0x2C);
    duration = r_u32(actor_address + 0x28);
    ++elapsed;
    w_u32(actor_address + 0x2C, elapsed);
    if ((sint32)duration < (sint32)elapsed)
    {
        colors[0] = r_u16(actor_address + 0x38);
        colors[1] = r_u16(actor_address + 0x3A);
        colors[2] = r_u16(actor_address + 0x3C);
    }
    else
    {
        for (index = 0; index < 3; ++index)
        {
            target = r_s16(actor_address + 0x38 + index * 2);
            start = r_s16(actor_address + 0x30 + index * 2);
            progress = index == 0 ? elapsed : r_u32(actor_address + 0x2C);
            product = (uint32)(target - start) * progress;
            divisor = index == 0 ? duration : r_u32(actor_address + 0x28);
            if (divisor == 0 || (divisor == 0xFFFFFFFF && product == 0x80000000))
                abort();
            colors[index] = (uint16)((uint32)start + (uint32)((sint32)product / (sint32)divisor));
        }
    }
    for (index = 0; index < 3; ++index)
    {
        frame = r_u32(0x800AE0A0);
        packets_address = r_u32(actor_address + 0x20);
        result = (frame << 4) + packets_address;
        w_u8(result + 0x14 + index, colors[index]);
    }
    return result;
}

uint32 sub_800D0E7C(uint32 value, uint32 incoming_result)
{
    FUNCTION_MARKER(0x800D0E7C, "s16c");
    w_u32(0x800E19AC, value);
    return incoming_result;
}

uint32 sub_800D9480(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D9480, "s16c");
    actor_address = actor_new(4, 0xE84);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800D8550, 0x800D8FE4, 0x800E1600);
    if ((sint32)sub_800D91A0(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D8434(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D8434, "s16c");
    actor_address = actor_new(5, 0x2C);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800D81C8, 0x800D8264, 0x800E14E0);
    if ((sint32)sub_800D832C(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800DF728(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800DF728, "s16c");
    actor_address = actor_new(5, 0x3C);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800DF598, 0x800DF5F0, 0x800E1708);
    if ((sint32)sub_800DF618(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D7394(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D7394, "s16c");
    actor_address = actor_new(4, 0xBC);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800D6F28, 0x800D7160, 0x800E1444);
    if ((sint32)sub_800D7208(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D7C60(uint32 actor_address)
{
    FUNCTION_MARKER(0x800D7C60, "s16c");
    return sub_800CB064(actor_address);
}

uint32 sub_800C685C(uint32 actor_address, uint32 incoming_result)
{
    FUNCTION_MARKER(0x800C685C, "s16c");
    return sub_800C6B5C(actor_address, incoming_result);
}

uint32 sub_800C5EAC(uint32 actor_address)
{
    uint32 count_word, message_address, code, pointer, offset, result;
    sint32 remaining;
    sint16 position[3];

    FUNCTION_MARKER(0x800C5EAC, "s16c");
    count_word = find_current_message(r_u16(actor_address + 0x50),
                                      xport_guest_ref(actor_address + 0x7C));
    remaining = (sint8)count_word;
    message_address = r_u32(actor_address + 0x7C);
    w_u8(actor_address + 0x76, count_word);
    while (remaining > 0) {
        code = r_u16(message_address + 4);
        switch (code) {
        case 0x566D:
            w_u8(actor_address + 0xB80, 1);
            break;
        case 0xEF15:
            w_u8(actor_address + 0xB80, 0);
            break;
        case 0xF1BD:
            pointer = r_u32(actor_address + 0x9DC);
            w_u32(pointer + 8, 0);
            w_u32(actor_address + 0xB98, 0);
            sub_8002777C(actor_address + 0x20, 0, pointer);
            pointer = r_u32(actor_address + 0x900);
            w_u16(actor_address + 0x9E4, 0);
            w_u16(pointer, 1);
            w_u16(actor_address + 0xC2C, 1);
            w_u32(actor_address + 0xB70, 0x10000000);
            break;
        case 0x1DC4:
            offset = r_s8(actor_address + 0xB78);
            offset <<= 4;
            if (r_u32(0x800E18EC + offset) == 2)
                w_u16(actor_address + 0x9E4, 1);
            sub_8002777C(actor_address + 0x20, 13, 2);
            w_u16(actor_address + 0xC2C, 0);
            w_u32(actor_address + 0xB70, 0);
            break;
        case 0x430F:
            w_u8(actor_address + 0xB7E, r_u16(message_address + 6));
            position[0] = r_s16(message_address + 8);
            position[1] = r_s16(message_address + 0xA);
            position[2] = r_s16(message_address + 0xC);
            if (position[1] < 30000) {
                pointer = r_u32(actor_address + 0x4C);
                pointer = r_u32(pointer + 8);
                result = sub_8005E6E8(pointer, xport_host_ref(position), 0xFFFFFFFF);
                w_u8(actor_address + 0xB7C, result);
            } else {
                w_u8(actor_address + 0xB7C, 0xFF);
            }
            return 1;
        }
        --remaining;
        message_address += 20;
    }
    return 0;
}

uint32 sub_800D4324(uint32 actor_address, uint32 color)
{
    uint32 primitive_address;

    FUNCTION_MARKER(0x800D4324, "s16c");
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

uint32 sub_800D43C4(uint32 first_address, uint32 second_address, uint32 color)
{
    uint32 actor_address, status;

    FUNCTION_MARKER(0x800D43C4, "s16c");
    actor_address = actor_new(5, 0xA8);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D42B0, 0x800D42E4, 0x800E1228);
    status = sub_800D4324(actor_address, color);
    if ((sint32)status < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    sub_800D436C(first_address, second_address, actor_address + 0x24);
    w_u32(actor_address + 0xA4, 8);
    return actor_address;
}

uint32 sub_800D30CC(uint32 actor_address)
{
    uint32 remaining, destination_address, source_address, offset;
    uint32 first, second, third, fourth;

    FUNCTION_MARKER(0x800D30CC, "s16c");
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

uint32 sub_800D319C(uint32 actor_address)
{
    uint32 output_address = actor_address + 0x30;
    uint32 alignment = output_address & 3;
    uint32 right = alignment << 3;
    uint32 left = (0 - right) & 31;
    uint32 left_mask = (1U << (((alignment + 3) & 3) + 1)) - 1;
    uint32 right_mask = (15U << alignment) & 15;
    uint32 first, second, primitive_address, texture_address, code;

    FUNCTION_MARKER(0x800D319C, "s16c");
    /* retain both physical reads of each aligned parameter word */
    r_masked_u32(0x800E1200, 15);
    first = r_masked_u32(0x800E1200, 15);
    r_masked_u32(0x800E1204, 15);
    second = r_masked_u32(0x800E1204, 15);
    w_masked_u32((output_address + 3) & 0xFFFFFFFC, first >> left, left_mask);
    w_masked_u32(output_address & 0xFFFFFFFC, first << right, right_mask);
    w_masked_u32((output_address + 7) & 0xFFFFFFFC, second >> left, left_mask);
    w_masked_u32((output_address + 4) & 0xFFFFFFFC, second << right, right_mask);
    primitive_address = sub_8001C50C(0x412, 1, 0, 0x800C5D00, output_address);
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
    code = string_code(0x800E1208);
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

uint32 sub_800D32B0(uint32 packets_address, uint32 position_address, uint32 unused_texture_name_address, uint32 y_offset)
{
    uint32 actor_address, output_address, first, second, low, status, y;
    uint32 source_alignment = position_address & 3;
    uint32 source_right = source_alignment << 3;
    uint32 source_left = (0 - source_right) & 31;
    uint32 source_left_mask = (1U << (((source_alignment + 3) & 3) + 1)) - 1;
    uint32 source_right_mask = (15U << source_alignment) & 15;
    uint32 output_alignment, output_right, output_left, output_left_mask, output_right_mask;

    FUNCTION_MARKER(0x800D32B0, "s16c");
    (void)unused_texture_name_address;
    actor_address = actor_new(5, 0x40);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D30CC, 0x800D315C, 0x800E1210);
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
    status = sub_800D319C(actor_address);
    if ((sint32)status < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D1004(uint32 vector_address, uint32 flags)
{
    uint32 x, y, z, previous_flags, timer;

    FUNCTION_MARKER(0x800D1004, "s16c");
    x = r_u16(vector_address);
    w_u16(0x800E17C0, x);
    previous_flags = r_u32(0x800E17B8);
    y = r_u16(vector_address + 2);
    w_u16(0x800E17C2, y);
    z = r_u16(vector_address + 4);
    timer = r_u32(0x800E1728);
    w_u32(0x800E17B8, previous_flags | 1 | flags);
    w_u16(0x800E17C4, z);
    if (!timer)
    {
        w_u32(0x800E1728, 32);
    }
    return 32;
}

uint32 sub_800D10CC(void)
{
    uint32 remaining;

    FUNCTION_MARKER(0x800D10CC, "s16c");
    if (r_u32(0x800E1728) == 32)
    {
        play_ui_sound(0, 63, 83);
    }
    remaining = r_u32(0x800E1728) - 1;
    w_u32(0x800E1728, remaining);
    if (remaining & 0x80000000)
    {
        w_u32(0x800E1728, 0);
    }
    return remaining;
}

uint32 sub_800D1060(void)
{
    uint32 remaining;

    FUNCTION_MARKER(0x800D1060, "s16c");
    remaining = r_u32(0x800E19F0);
    if (remaining != 0 && !(remaining & 0x80000000))
    {
        sub_8005F5F0(0x800C5CD8, 1);
        sub_8005F5F0(0x800C5CDC, 2);
        remaining = r_u32(0x800E19F0) - 1;
        w_u32(0x800E19F0, remaining);
    }
    else
    {
        w_u32(0x800E19F0, 0);
    }
    return remaining;
}

uint32 sub_800D112C(void)
{
    uint32 count, index, entry_address;

    FUNCTION_MARKER(0x800D112C, "s16c");
    count = r_u32(0x800E1828);
    if (!count || (count & 0x80000000))
    {
        return count;
    }
    index = 0;
    entry_address = 0x800E1968;
    do
    {
        w_u32(entry_address, 255);
        count = r_u32(0x800E1828);
        ++index;
        entry_address += 4;
    } while ((index ^ 0x80000000) < (count ^ 0x80000000));
    return 0;
}

uint32 sub_800D0E24(uint32 value)
{
    uint32 count, index, entry_address, entry;

    FUNCTION_MARKER(0x800D0E24, "s16c");
    count = r_u32(0x800E1828);
    if (!count || (count & 0x80000000))
    {
        return 0;
    }
    index = 0;
    entry_address = 0x800E1968;
    do
    {
        entry = r_u32(entry_address);
        ++index;
        if (entry == value)
        {
            return 1;
        }
        entry_address += 4;
    } while (index < count);
    return 0;
}

uint32 sub_800D0E9C(void)
{
    uint32 scalar, flags, first, second;

    FUNCTION_MARKER(0x800D0E9C, "s16c");
    scalar = r_u32(0x800E1818);
    w_u32(0x800E1864, scalar);
    flags = r_u32(0x800E19A4);
    /* retain both physical reads and writes of each aligned vector word */
    r_masked_u32(0x800E19B8, 15);
    first = r_masked_u32(0x800E19B8, 15);
    r_masked_u32(0x800E19BC, 15);
    second = r_masked_u32(0x800E19BC, 15);
    w_masked_u32(0x800E186C, first, 15);
    w_masked_u32(0x800E186C, first, 15);
    w_masked_u32(0x800E1870, second, 15);
    w_masked_u32(0x800E1870, second, 15);
    w_u32(0x800E1868, flags);
    w_u32(0x800E1860, 1);
    return 1;
}

uint32 sub_800D0F00(void)
{
    uint32 owner_address, object_address, scalar, flags, first, second;

    FUNCTION_MARKER(0x800D0F00, "s16c");
    owner_address = r_u32(0x800B7E50);
    object_address = r_u32(r_u32(owner_address + 0x2C) + 8);
    scalar = sub_8005E6E8(object_address, xport_guest_ref(0x800AE178), 0xFFFFFFFF);
    w_u32(0x800E1864, scalar);
    flags = r_u32(0x800AE18C);
    /* retain both physical reads and writes of each aligned vector word */
    r_masked_u32(0x800AE178, 15);
    first = r_masked_u32(0x800AE178, 15);
    r_masked_u32(0x800AE17C, 15);
    second = r_masked_u32(0x800AE17C, 15);
    w_masked_u32(0x800E186C, first, 15);
    w_masked_u32(0x800E186C, first, 15);
    w_masked_u32(0x800E1870, second, 15);
    w_masked_u32(0x800E1870, second, 15);
    w_u32(0x800E1868, flags);
    return flags;
}

uint32 sub_800CB440(uint32 actor_address, uint32 mode)
{
    uint32 mask_address, flags, packets_address, effect_address;

    FUNCTION_MARKER(0x800CB440, "s16c");
    mask_address = r_u32(actor_address + 0x4C);
    flags = r_u32(0x800AE18C);
    if (!(r_u32(mask_address) & flags))
    {
        return 0;
    }
    packets_address = r_u32(actor_address + 0x9C) + 0x270;
    if (!mode)
    {
        sub_800D1004(actor_address + 0x20, 16);
    }
    if (r_u32(actor_address + 0xB6C))
    {
        sub_8001543C(r_u32(actor_address + 0xB60));
    }
    effect_address = sub_800CC480(packets_address, mode);
    w_u32(actor_address + 0xB60, effect_address);
    w_u32(actor_address + 0xB6C, 30);
    return 30;
}

uint32 sub_800CE0B0(uint32 actor_address)
{
    sint32 count;
    uint32 packets_address, flags, next_count;

    FUNCTION_MARKER(0x800CE0B0, "s16c");
    count = r_s32(actor_address + 0xB28);
    if (!count)
    {
        sub_800CB440(actor_address, 0);
        packets_address = r_u32(actor_address + 0x9C) + 0x270;
        sub_800D32B0(packets_address, actor_address + 0x20, 0x800E0F6C, 0);
        w_u32(0x800E19F0, 10);
    }
    if (count >= 20)
    {
        return 1;
    }
    flags = r_u32(actor_address + 0xB38);
    next_count = r_u32(actor_address + 0xB28) + 1;
    w_u32(actor_address + 0xB38, flags | 0x20);
    w_u32(actor_address + 0xB28, next_count);
    return 0;
}

uint32 sub_800CE148(uint32 actor_address)
{
    uint32 count;

    FUNCTION_MARKER(0x800CE148, "s16c");
    if (!r_u32(actor_address + 0xB28))
    {
        sub_800CB440(actor_address, 0);
        sub_800CE4EC(actor_address);
        w_u32(0x800E19F0, 10);
    }
    count = r_u32(actor_address + 0xB28);
    if (count >= 21)
    {
        return 1;
    }
    w_u32(actor_address + 0xB28, count + 1);
    return 0;
}

uint32 sub_800CE334(uint32 actor_address)
{
    uint32 result, count;

    FUNCTION_MARKER(0x800CE334, "s16c");
    if (!(r_u32(actor_address + 0xB28) & 31))
    {
        w_u32(actor_address + 0xC04, 0xFFFFFFFF);
        w_u32(actor_address + 0xBF0, 0xFFFFFFFF);
        sub_800CDAE4(actor_address);
    }
    result = sub_800CDAE4(actor_address);
    w_u16(actor_address + 0xB48, result);
    if (result & 0x8000)
    {
        return 1;
    }
    count = r_u32(actor_address + 0xB28);
    w_u32(actor_address + 0xB28, count + 1);
    return 0;
}

uint32 sub_800CE3A8(uint32 actor_address)
{
    uint32 result, count;

    FUNCTION_MARKER(0x800CE3A8, "s16c");
    if (sub_800CE1BC(actor_address))
    {
        return 1;
    }
    if (!(r_u32(actor_address + 0xB28) & 31))
    {
        w_u32(actor_address + 0xC04, 0xFFFFFFFF);
        w_u32(actor_address + 0xBF0, 0xFFFFFFFF);
        sub_800CDAE4(actor_address);
    }
    result = sub_800CDAE4(actor_address);
    w_u16(actor_address + 0xB48, result);
    if (result & 0x8000)
    {
        return 1;
    }
    count = r_u32(actor_address + 0xB28);
    w_u32(actor_address + 0xB28, count + 1);
    return 0;
}

uint32 sub_800CE4EC(uint32 actor_address)
{
    uint32 direction;

    FUNCTION_MARKER(0x800CE4EC, "s16c");
    direction = sub_800CE6C8(xport_guest_ref(actor_address + 0x20), xport_guest_ref(actor_address + 0xBE0));
    w_u16(actor_address + 0xB48, direction);
    return direction;
}

uint32 sub_800CE818(uint32 actor_address)
{
    uint32 count;
    uint32 flags;
    uint32 mask;

    FUNCTION_MARKER(0x800CE818, "s16c");
    count = r_u32(actor_address + 0xB44);
    if (count)
    {
        flags = r_u32(actor_address + 0xB38);
        mask = r_u32(actor_address + 0xB40);
        count = r_u32(actor_address + 0xB44);
        w_u32(actor_address + 0xB38, flags | mask);
        w_u32(actor_address + 0xB44, count - 1);
    }
    return sub_800CE63C(actor_address, 350) != 0;
}

static uint32 sub_800CE57C(uint32 actor_address)
{
    uint32 owner_address;
    uint32 object_address;
    sint32 previous_index;
    sint32 selected_index;

    FUNCTION_MARKER(0x800CE57C, "s16c");
    owner_address = r_u32(actor_address + 0x4C);
    previous_index = r_s8(actor_address + 0xBA0);
    object_address = r_u32(owner_address + 8);
    selected_index = sub_800D38C8(object_address, previous_index, actor_address + 0x20);
    if (selected_index < 0)
    {
        w_u8(actor_address + 0xBA0, 0xFF);
        return 0;
    }
    w_u8(actor_address + 0xBA0, selected_index);
    return 1;
}

uint32 sub_800CE708(uint32 actor_address)
{
    uint32 flags;
    uint32 count;

    FUNCTION_MARKER(0x800CE708, "s16c");
    if (!(r_u32(0x800E19C4) & 0x2000))
    {
        return 1;
    }
    flags = r_u32(actor_address + 0xB38);
    count = r_u32(actor_address + 0xB28);
    w_u32(actor_address + 0xB38, flags | 4);
    w_u32(actor_address + 0xB28, count + 1);
    return 0;
}

uint32 sub_800CE5D4(uint32 actor_address)
{
    sint32 current_index;
    sint32 previous_index;

    FUNCTION_MARKER(0x800CE5D4, "s16c");
    current_index = r_u8(actor_address + 0xB7E);
    previous_index = r_s8(actor_address + 0xB7D);
    if (current_index == previous_index)
    {
        return 0;
    }
    preserve_result(0);
    current_index = r_u8(actor_address + 0xB7E);
    w_u8(actor_address + 0xB7D, current_index);
    sub_800CDD00(actor_address);
    return 1;
}

uint32 sub_800CE630(uint32 actor_address)
{
    uint32 count;
    uint32 global_flags;
    uint32 heading;
    uint32 flags;

    FUNCTION_MARKER(0x800CE630, "s16c");
    count = r_u32(actor_address + 0xB28);
    if (count == 0)
    {
        global_flags = r_u32(0x800E19C4);
        if (global_flags & 0x2000)
        {
            w_u16(actor_address + 0xB24, 13);
            return 0;
        }
        heading = r_u32(actor_address + 0xC28);
        w_u32(0x800E19C4, global_flags | 0x2000);
        w_u16(actor_address + 0xB48, heading);
    }
    count = r_u32(actor_address + 0xB28);
    if (count == 63 && !(r_u8(actor_address + 0xBA1) & 0x10) && !r_u32(0x800E1838))
    {
        w_u16(actor_address + 0xB4A, 140);
    }
    if (r_u32(actor_address + 0x8FC))
    {
        return 1;
    }
    count = r_u32(actor_address + 0xB28);
    if (count >= 301)
    {
        return 1;
    }
    flags = r_u32(actor_address + 0xB38);
    count = r_u32(actor_address + 0xB28);
    w_u32(actor_address + 0xB38, flags | 0x400000);
    w_u32(actor_address + 0xB28, count + 1);
    return 0;
}

uint32 sub_800CEAB0(uint32 actor_address)
{
    uint16 difference[3];
    uint32 direction;
    uint32 flags;
    uint32 count;

    FUNCTION_MARKER(0x800CEAB0, "s16c");
    subtract_short_vectors(xport_guest_ref(0x800AE178), xport_guest_ref(actor_address + 0x20), xport_host_ref(difference));
    direction = vector_direction(xport_host_ref(difference));
    w_u16(actor_address + 0xB48, direction);
    flags = r_u32(actor_address + 0xB38);
    count = r_u32(actor_address + 0xB28);
    w_u32(actor_address + 0xB38, flags | 0x02000000);
    if (count == 0)
    {
        sub_800CB440(actor_address, 4);
    }
    count = r_u32(actor_address + 0xB28);
    if (count >= 31)
    {
        return 1;
    }
    if (r_u8(actor_address + 0xBA1) & 1)
    {
        count = 1;
    }
    else
    {
        count += 1;
    }
    w_u32(actor_address + 0xB28, count);
    return 0;
}

uint32 sub_800CEB4C(uint32 actor_address)
{
    uint32 count;
    uint32 speed;
    uint32 heading;

    FUNCTION_MARKER(0x800CEB4C, "s16c");
    count = r_u32(actor_address + 0xB28);
    if (count)
    {
        w_u16(actor_address + 0xB48, 0xFFFF);
    }
    else
    {
        speed = r_u32(0x800E1838) ? 150 : 136;
        w_u16(actor_address + 0xB4A, speed);
        sub_800CB440(actor_address, 5);
        heading = r_u32(actor_address + 0xC28);
        w_u16(actor_address + 0xB48, heading);
    }
    count = r_u32(actor_address + 0xB28);
    if (count >= 16)
    {
        return 1;
    }
    w_u32(actor_address + 0xB28, count + 1);
    return 0;
}

uint32 sub_800CEC1C(uint32 actor_address)
{
    uint32 count;
    uint32 heading;

    FUNCTION_MARKER(0x800CEC1C, "s16c");
    count = r_u32(actor_address + 0xB28);
    if (count == 0)
    {
        heading = r_u32(actor_address + 0xC28);
        w_u16(actor_address + 0xB48, heading);
    }
    count = r_u32(actor_address + 0xB28);
    if (count == 30)
    {
        w_u16(actor_address + 0xB4A, 136);
        sub_800CB440(actor_address, 5);
    }
    count = r_u32(actor_address + 0xB28);
    if (count >= 30 && sub_800CDB7C(actor_address))
    {
        return 1;
    }
    count = r_u32(actor_address + 0xB28);
    w_u32(actor_address + 0xB28, count + 1);
    return 0;
}

uint32 sub_800CED40(uint32 actor_address)
{
    uint32 count;
    uint32 speed;

    FUNCTION_MARKER(0x800CED40, "s16c");
    count = r_u32(actor_address + 0xB28);
    if (count == 20)
    {
        sub_800CB440(actor_address, 5);
        speed = r_u32(0x800E1838) ? 132 : 244;
        w_u16(actor_address + 0xB4A, speed);
    }
    if (sub_800CDB7C(actor_address))
    {
        return 1;
    }
    count = r_u32(actor_address + 0xB28);
    w_u32(actor_address + 0xB28, count + 1);
    return 0;
}

uint32 sub_800CEDB8(uint32 actor_address)
{
    uint32 count;

    FUNCTION_MARKER(0x800CEDB8, "s16c");
    count = r_u32(actor_address + 0xB28);
    if (count == 20)
    {
        sub_800CB440(actor_address, 5);
        w_u16(actor_address + 0xB4A, 244);
    }
    if (sub_800CDB7C(actor_address))
    {
        return 1;
    }
    count = r_u32(actor_address + 0xB28);
    w_u32(actor_address + 0xB28, count + 1);
    return 0;
}

uint32 sub_800CE8C0(uint32 actor_address)
{
    uint32 flags;
    uint32 count;
    uint32 heading;
    sint32 state;

    FUNCTION_MARKER(0x800CE8C0, "s16c");
    if (r_u32(actor_address + 0xB70) & 0x80)
    {
        flags = r_u32(actor_address + 0xB38);
        w_u32(actor_address + 0xB38, flags | 0x00800000);
    }
    count = r_u32(actor_address + 0xB28);
    if (count == 0)
    {
        if (!r_u32(0x800E1838))
        {
            state = r_s8(actor_address + 0xB9C);
            if (state < 2)
            {
                w_u16(actor_address + 0xB4A, 136);
            }
            state = r_s8(actor_address + 0xB9C);
            if (state < 4)
            {
                sub_800CB440(actor_address, 4);
            }
            if (!(r_u32(actor_address + 0xB70) & 0x80))
            {
                heading = r_u32(actor_address + 0xC28);
                w_u16(actor_address + 0xB48, heading);
            }
        }
        else
        {
            if (r_s8(actor_address + 0xB9C) != 0)
            {
                return 1;
            }
            w_u16(actor_address + 0xB4A, 149);
            sub_800CB440(actor_address, 4);
            heading = r_u32(actor_address + 0xC28);
            w_u16(actor_address + 0xB48, heading);
        }
    }
    else
    {
        w_u16(actor_address + 0xB48, 0xFFFF);
    }
    state = r_s8(actor_address + 0xB9C);
    if (state == 3)
    {
        return 1;
    }
    if (state == 0)
    {
        count = r_u32(actor_address + 0xB28);
        if (count >= 16)
        {
            if (r_u32(0x800E1838))
            {
                return 1;
            }
            if (r_u32(actor_address + 0xB70) & 0x80)
            {
                return 1;
            }
            w_u16(actor_address + 0xB4A, 241);
            return 1;
        }
    }
    else if (state > 0 && state < 3)
    {
        if (r_u32(actor_address + 0xB28) >= 48)
        {
            return 1;
        }
    }
    count = r_u32(actor_address + 0xB28);
    w_u32(actor_address + 0xB28, count + 1);
    return 0;
}

uint32 sub_800D1424(uint32 *output)
{
    uint32 value;

    FUNCTION_MARKER(0x800D1424, "s16c");
    value = 128;
    if (r_u32(0x800E19C4) & 1)
    {
        value = 130;
    }
    *output = value;
    return value;
}

uint32 sub_800D607C(uint32 actor_address)
{
    uint32 primitive_address;
    uint32 texture_address;
    uint32 packet_address;
    uint32 value;

    FUNCTION_MARKER(0x800D607C, "s16c");
    w_u16(actor_address + 0x184, 50);
    w_u16(actor_address + 0x186, 300);
    w_u16(actor_address + 0x188, 350);
    primitive_address = sub_8001C50C(0x412, 1, 0, actor_address + 0x184, 0x800C5D18);
    if (primitive_address != 0)
    {
        sub_800189C0(primitive_address);
        value = r_u32(0x800AE130);
        w_u16(primitive_address + 0x28, value);
    }
    w_u32(actor_address + 0x194, primitive_address);
    if (primitive_address == 0)
    {
        return 0xFFFFFFFF;
    }
    w_u16(primitive_address + 0x2E, 500);
    value = string_code(0x800E1278);
    texture_address = sub_8001E310(value);
    w_u32(actor_address + 0x198, texture_address);
    if (texture_address == 0)
    {
        return 0xFFFFFFFF;
    }
    packet_address = r_u32(primitive_address + 0x40);
    sub_800C75B8(packet_address, texture_address, 128);
    packet_address = r_u32(primitive_address + 0x44);
    sub_800C75B8(packet_address, texture_address, 100);
    return 0;
}

uint32 sub_800D5F80(uint32 actor_address)
{
    uint32 value;

    FUNCTION_MARKER(0x800D5F80, "s16c");
    value = string_code(0x800E1270);
    value = initialize_character_object(actor_address + 0xC0, value, 0x36D, 0);
    set_character_object_context(actor_address + 0xC0, actor_address + 0xF4, value);
    sub_8001AF5C(actor_address + 0x20, actor_address + 0xF4);
    w_u16(actor_address + 0xE6, -25);
    w_u16(actor_address + 0xE4, 0);
    w_u16(actor_address + 0xE8, -450);
    return 0;
}

uint32 sub_800D6168(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 control_address;
    uint32 position_parameter;
    uint32 direction_parameter;
    uint32 first_word;
    uint32 second_word;
    uint32 object_address;
    uint32 target_address;
    uint32 value;

    FUNCTION_MARKER(0x800D6168, "s16c");
    control_address = actor_address + 0x20;
    value = sub_80026EC0(control_address, argument, context);
    if ((sint32)value < 0)
    {
        return 0xFFFFFFFF;
    }
    position_parameter = gcl_get_option(112);
    direction_parameter = gcl_get_option(100);
    value = sub_800276FC(control_address, position_parameter, direction_parameter);
    value = sub_8002777C(control_address, 73, value);
    sub_8002776C(control_address, 0xFFFFFFFF, 0xFFFFFFFE, 0xFFFFFFFF, value);
    /* retain both accesses of each aligned original packed pair */
    (void)r_u32(0x800ADAF4);
    first_word = r_u32(0x800ADAF4);
    (void)r_u32(0x800ADAF8);
    second_word = r_u32(0x800ADAF8);
    w_u32(actor_address + 0x64, first_word);
    w_u32(actor_address + 0x64, first_word);
    w_u32(actor_address + 0x68, second_word);
    w_u32(actor_address + 0x68, second_word);
    value = gcl_get_option(110);
    if (value != 0)
    {
        sub_800219DC(value);
    }
    value = string_code(0x800E1284);
    initialize_character_object(actor_address + 0x9C, value, 0x32D, 0);
    object_address = r_u32(actor_address + 0x9C);
    value = actor_address + 0x134;
    w_u32(object_address + 0x38, value);
    value = set_character_object_context(actor_address + 0x9C, actor_address + 0x144, value);
    preserve_result(value);
    sub_8001AF5C(control_address, actor_address + 0x144);
    w_u16(actor_address + 0x1BA, 175);
    w_u16(actor_address + 0x1B8, 0);
    w_u16(actor_address + 0x1BC, 600);
    sub_800D5F80(actor_address);
    sub_800D607C(actor_address);
    target_address = sub_8002EBF4();
    w_u32(actor_address + 0x1CC, target_address);
    if (target_address == 0)
    {
        return 0xFFFFFFFF;
    }
    sub_8002F564(target_address, 20, 2, 0x800C5D20);
    w_u16(actor_address + 0x284, 1);
    w_u16(actor_address + 0x286, 0);
    w_u16(actor_address + 0x288, 1);
    w_u16(actor_address + 0x28A, 1);
    return 0;
}

uint32 sub_800D6378(uint32 argument, uint32 context)
{
    uint32 actor_address;
    uint32 value;

    FUNCTION_MARKER(0x800D6378, "s16c");
    actor_address = actor_new(4, 0x290);
    if (actor_address == 0)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D5AD4, 0x800D6308, 0x800E1290);
    value = sub_800D6168(actor_address, argument, context);
    if ((sint32)value < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    sub_800D5D14(actor_address);
    return actor_address;
}

uint32 sub_800D5D14(uint32 actor_address)
{
    uint32 value;
    uint32 first_word;
    uint32 second_word;
    uint32 primitive_address;
    uint32 matrix_result;

    FUNCTION_MARKER(0x800D5D14, "s16c");
    value = gcl_get_option(109);
    if (value != 0)
    {
        value = sub_800219DC(value);
        w_u16(actor_address + 0x27C, value);
    }
    else
    {
        w_u16(actor_address + 0x27C, 0);
    }
    w_u16(actor_address + 0x27C, 0);
    value = gcl_get_option(108);
    if (value != 0)
    {
        value = sub_800219DC(value);
        w_u16(actor_address + 0x27E, value);
    }
    else
    {
        w_u16(actor_address + 0x27E, 0);
    }
    value = gcl_get_option(119);
    if (value != 0)
    {
        value = sub_800219DC(value);
        w_u16(actor_address + 0x280, value);
        if ((value & 0xFFFF) > 512)
        {
            w_u16(actor_address + 0x280, 512);
        }
    }
    else
    {
        w_u16(actor_address + 0x280, 0);
    }
    w_u32(actor_address + 0x1C8, 0);
    value = gcl_get_option(104);
    if (value != 0)
    {
        w_u32(actor_address + 0x1C8, 1);
    }
    value = gcl_get_option(120);
    if (value != 0)
    {
        value = sub_800219DC(value);
        w_u16(actor_address + 0x282, value);
        if ((value & 0xFFFF) > 1024)
        {
            w_u16(actor_address + 0x282, 1024);
        }
    }
    else
    {
        w_u16(actor_address + 0x282, 0);
    }
    value = r_u16(actor_address + 0x20);
    first_word = r_u16(actor_address + 0x24);
    w_u16(actor_address + 0x20, value);
    value = r_u16(actor_address + 0x22);
    w_u16(actor_address + 0x24, first_word + 450);
    w_u16(actor_address + 0x22, value + 25);
    /* retain every access in the aligned original packed pairs */
    (void)r_u32(actor_address + 0x28);
    first_word = r_u32(actor_address + 0x28);
    (void)r_u32(actor_address + 0x2C);
    second_word = r_u32(actor_address + 0x2C);
    w_u32(actor_address + 0xEC, first_word);
    w_u32(actor_address + 0xEC, first_word);
    w_u32(actor_address + 0xF0, second_word);
    w_u32(actor_address + 0xF0, second_word);
    (void)r_u32(actor_address + 0xEC);
    first_word = r_u32(actor_address + 0xEC);
    (void)r_u32(actor_address + 0xF0);
    second_word = r_u32(actor_address + 0xF0);
    w_u32(actor_address + 0x1C0, first_word);
    w_u32(actor_address + 0x1C0, first_word);
    w_u32(actor_address + 0x1C4, second_word);
    w_u32(actor_address + 0x1C4, second_word);
    if (r_s16(actor_address + 0x1C0) > 512)
    {
        w_u16(actor_address + 0x1C0, 512);
    }
    w_u16(actor_address + 0xEC, 0);
    primitive_address = r_u32(actor_address + 0x194);
    (void)r_u32(actor_address + 0x198);
    sub_800D35A0(primitive_address, 0, 255, 0);
    matrix_result = sub_8001C6F0(xport_guest_ref(actor_address + 0x20), xport_guest_ref(actor_address + 0xEC));
    sub_8001C788(actor_address + 0xE4, matrix_result);
    sub_80036B50(actor_address + 0xC0);
    value = gcl_get_option(114);
    if (value != 0)
    {
        value = sub_800D487C(value, actor_address + 0x1A0);
        w_u16(actor_address + 0x19C, value);
        w_u16(actor_address + 0x19E, 0);
    }
    else
    {
        w_u16(actor_address + 0x19C, 0);
    }
    value = r_u16(actor_address + 0x27C);
    if (value == 2)
    {
        (void)r_u32(actor_address + 0x1A0);
        first_word = r_u32(actor_address + 0x1A0);
        (void)r_u32(actor_address + 0x1A4);
        second_word = r_u32(actor_address + 0x1A4);
        w_u32(actor_address + 0x1A8, first_word);
        w_u32(actor_address + 0x1A8, first_word);
        w_u32(actor_address + 0x1AC, second_word);
        w_u32(actor_address + 0x1AC, second_word);
    }
    value = gcl_get_option(101);
    if (value != 0)
    {
        value = gcl_next_parameter();
        value = sub_800219DC(value);
        w_u32(actor_address + 0x28C, value);
    }
    else
    {
        w_u32(actor_address + 0x28C, 0xFFFFFFFF);
    }
    sub_800C729C(actor_address);
    value = r_u16(actor_address + 0x27C);
    w_u32(actor_address + 0x1E0, 0);
    w_u32(actor_address + 0x1E8, value == 2 ? 3 : 1);
    w_u32(actor_address + 0x1EC, 0);
    w_u32(actor_address + 0x1F0, 0);
    return 0;
}

static uint32 sub_800CEE1C(uint32 actor_address)
{
    uint32 flags;
    uint32 count;

    FUNCTION_MARKER(0x800CEE1C, "s16c");
    flags = r_u32(actor_address + 0xB38);
    count = r_u32(actor_address + 0xB28);
    w_u32(actor_address + 0xB38, flags | 4);
    if (count == 20)
    {
        sub_800CB440(actor_address, 5);
        if (!r_u32(0x800E1838))
        {
            w_u16(actor_address + 0xB4A, 242);
        }
    }
    count = r_u32(actor_address + 0xB28);
    if (count >= 121)
    {
        return 1;
    }
    w_u32(actor_address + 0xB28, count + 1);
    return 0;
}

uint32 sub_800D7574(uint32 actor_address)
{
    FUNCTION_MARKER(0x800D7574, "s16c");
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

uint32 sub_800D76A8(uint32 actor_address)
{
    FUNCTION_MARKER(0x800D76A8, "s16c");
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

uint32 sub_800D776C(uint32 actor_address)
{
    FUNCTION_MARKER(0x800D776C, "s16c");
    sub_800D7574(actor_address);
    sub_800D55D4(actor_address);
    sub_800D76A8(actor_address);
    if (sub_80027864(actor_address, r_u32(actor_address + 0x14C), 0x3223)) {
        return request_actor_destruction(actor_address);
    }
    return 0;
}

uint32 sub_800D77C4(uint32 actor_address)
{
    FUNCTION_MARKER(0x800D77C4, "s16c");
    preserve_result(0);
    w_u32(r_u32(actor_address + 0x20) + 0x28, 0x57);
    return release_character_object(actor_address + 0x20, 0x57);
}

uint32 sub_800D780C(uint32 actor_address, XportMemoryRef position_ref, XportMemoryRef rotation_ref, sint32 mode, uint32 context)
{
    FUNCTION_MARKER(0x800D780C, "s16c");
    uint8 position[8];
    VECTOR scale;
    uint32 resource_hash = mode;
    if (!xport_guest_copy(xport_host_ref(position), position_ref, sizeof(position))) {
        abort();
    }
    if (mode == 0) {
        resource_hash = string_code(0x800E1464);
        uint16 y;
        memcpy(&y, position + 2, sizeof(y));
        y += 200;
        memcpy(position + 2, &y, sizeof(y));
        scale.vx = 0x2000;
        scale.vy = 0x4000;
        scale.vz = 0x2000;
    } else {
        if (mode == 1) {
            resource_hash = string_code(0x800E146C);
        } else if (mode == 2) {
            resource_hash = string_code(0x800E1474);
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

sint32 sub_800D7CA0(void)
{
    FUNCTION_MARKER(0x800D7CA0, "s16c");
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

uint32 sub_800D7D20(uint32 actor_address)
{
    FUNCTION_MARKER(0x800D7D20, "s16c");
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
    sint32 mode = sub_800D7CA0();
    if (mode < 0) {
        return mode;
    }
    uint32 mode_offset = mode * 4;
    sint32 index = sub_800D7C60(actor_address);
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

uint32 sub_800D7EDC(uint32 actor_address)
{
    FUNCTION_MARKER(0x800D7EDC, "s16c");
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

uint32 sub_800D8154(void)
{
    FUNCTION_MARKER(0x800D8154, "s16c");
    uint32 actor_address = actor_new(4, 0xA4);
    if (!actor_address) {
        return 0;
    }
    actor_set_named(actor_address, 0x800D7D20, 0x800D7ED4, 0x800E14CC);
    if ((sint32)sub_800D7EDC(actor_address) < 0) {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800DFC5C(void)
{
    FUNCTION_MARKER(0x800DFC5C, "s16c");
    uint32 result;
    w_u16(0x800C5E9E, 226);
    w_u16(0x800C5EA6, 196);
    for (uint32 strip = 0; strip < 15; ++strip) {
        DrawSync(0);
        PSX_RECT *source = xport_guest_ptr(0x800C5EA4, sizeof(PSX_RECT));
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
        PSX_RECT *destination = xport_guest_ptr(0x800C5E9C, sizeof(PSX_RECT));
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
        result = r_u16(0x800C5EA6) + 2;
        uint32 destination_y = r_u16(0x800C5E9E) + 2;
        w_u16(0x800C5EA6, result);
        w_u16(0x800C5E9E, destination_y);
    }
    return result;
}

uint32 sub_800DFD5C(void)
{
    FUNCTION_MARKER(0x800DFD5C, "s16c");
    sub_8007BB34(0x800DFC5C, 0x800DFBE4);
    return 0;
}

uint32 sub_800DFD8C(void)
{
    FUNCTION_MARKER(0x800DFD8C, "s16c");
    uint32 actor_address = actor_new(7, 0x24);
    if (!actor_address) {
        return 0;
    }
    actor_set_named(actor_address, 0x800DFD54, 0x800DF9C4, 0x800E1714);
    if ((sint32)sub_800DFD5C() < 0) {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800DF824(void)
{
    FUNCTION_MARKER(0x800DF824, "s16c");
    uint32 result;
    w_u16(0x800C5E8E, 226);
    w_u16(0x800C5E96, 196);
    for (uint32 strip = 0; strip < 15; ++strip) {
        DrawSync(0);
        PSX_RECT *source = xport_guest_ptr(0x800C5E94, sizeof(PSX_RECT));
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
        PSX_RECT *destination = xport_guest_ptr(0x800C5E8C, sizeof(PSX_RECT));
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
        result = r_u16(0x800C5E96) + 2;
        uint32 destination_y = r_u16(0x800C5E8E) + 2;
        w_u16(0x800C5E96, result);
        w_u16(0x800C5E8E, destination_y);
    }
    return result;
}

uint32 sub_800DFA04(uint32 actor_address, uint32 red, uint32 green, uint32 blue)
{
    FUNCTION_MARKER(0x800DFA04, "s16c");
    sub_8007BB34(0x800DF824, 0x800DF7BC);
    uint32 packets = allocate_heap2_block(0x30);
    w_u32(actor_address + 0x20, packets);
    if (!packets) {
        report_assertion(0x800E1714, 0xA1);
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

uint32 sub_800DFB0C(uint32 red, uint32 green, uint32 blue)
{
    FUNCTION_MARKER(0x800DFB0C, "s16c");
    uint32 actor_address = actor_new(7, 0x24);
    if (!actor_address) {
        return 0;
    }
    actor_set_named(actor_address, 0x800DF91C, 0x800DF9C4, 0x800E1714);
    uint32 red_component = (red & 0x7FFF) - (red & 0x8000);
    uint32 green_component = (green & 0x7FFF) - (green & 0x8000);
    uint32 blue_component = (blue & 0x7FFF) - (blue & 0x8000);
    if ((sint32)sub_800DFA04(actor_address, red_component, green_component, blue_component) < 0) {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800DFBBC(void)
{
    FUNCTION_MARKER(0x800DFBBC, "s16c");
    return sub_800DFB0C(0x40, 0x20, 0);
}

uint32 sub_800DB134(uint32 actor_address)
{
    FUNCTION_MARKER(0x800DB134, "s16c");
    uint32 state = r_u32(actor_address + 0xC18);
    if (state == 3) {
        return sub_800CE4C0(actor_address);
    }
    if (state == 4) {
        return sub_800CE4D4(actor_address);
    }
    return 4;
}

uint32 sub_800DA6D4(uint32 actor_address)
{
    FUNCTION_MARKER(0x800DA6D4, "s16c");
    sub_800CDB04(actor_address);
    sub_800DB1D4(actor_address);
    return sub_800DA53C(actor_address);
}

uint32 sub_800DB1D4(uint32 actor_address)
{
    FUNCTION_MARKER(0x800DB1D4, "s16c");
    uint32 state = r_u32(actor_address + 0xC10);
    w_u16(actor_address + 0xC0A, 0xFFFFFFFF);
    w_u32(actor_address + 0xBFC, 0);
    if (state == 0) {
        sub_800DB184(actor_address);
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

uint32 sub_800DB184(uint32 actor_address)
{
    FUNCTION_MARKER(0x800DB184, "s16c");
    uint32 state = r_u32(actor_address + 0xC14);
    if (state == 0) {
        return sub_800DAF68(actor_address);
    }
    if (state == 1) {
        return sub_800DB134(actor_address);
    }
    return 1;
}

uint32 sub_800DAF68(uint32 actor_address)
{
    FUNCTION_MARKER(0x800DAF68, "s16c");
    uint32 state = r_u32(actor_address + 0xC18);
    uint32 result;
    if (state == 0) {
        result = sub_800DAE4C(actor_address);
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
        result = state == 1 ? sub_800DAEA0(actor_address) : sub_800DAD24(actor_address);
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
    result = sub_800DAB64(actor_address);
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

uint32 sub_800DAE4C(uint32 actor_address)
{
    FUNCTION_MARKER(0x800DAE4C, "s16c");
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

uint32 sub_800DAEA0(uint32 actor_address)
{
    FUNCTION_MARKER(0x800DAEA0, "s16c");
    uint32 result = sub_800DA874(actor_address);
    if (result != 0) {
        return 1;
    }
    uint32 count = r_u32(actor_address + 0xC1C);
    w_u32(actor_address + 0xC1C, count + 1);
    return 0;
}

uint32 sub_800DA874(uint32 actor_address)
{
    FUNCTION_MARKER(0x800DA874, "s16c");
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

uint32 sub_800DAAF8(uint32 actor_address)
{
    FUNCTION_MARKER(0x800DAAF8, "s16c");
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

uint32 sub_800DAB64(uint32 actor_address)
{
    FUNCTION_MARKER(0x800DAB64, "s16c");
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
            sub_800DAA34(actor_address, command);
        } else if (command == 30) {
            uint32 incoming_result = preserve_result(command << 2);
            sub_800CE0A0(actor_address, parameter, incoming_result);
        } else {
            uint32 action = r_u32(0x800C5DF4 + (command << 2));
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

uint32 sub_800DAD24(uint32 actor_address)
{
    FUNCTION_MARKER(0x800DAD24, "s16c");
    sint32 state = r_s16(actor_address + 0xC08);
    if (state == 32001) {
        if (sub_800DAAF8(actor_address) != 0) {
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

uint32 sub_800DAA34(uint32 actor_address, uint32 voice_command)
{
    FUNCTION_MARKER(0x800DAA34, "s16c");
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

static uint32 sub_800CECB0(uint32 actor_address)
{
    uint32 count;
    uint32 speed;
    uint32 heading;

    FUNCTION_MARKER(0x800CECB0, "s16c");
    count = r_u32(actor_address + 0xB28);
    if (count)
    {
        w_u16(actor_address + 0xB48, 0xFFFF);
    }
    else
    {
        speed = 136;
        w_u16(actor_address + 0xB4A, speed);
        sub_800CB440(actor_address, 4);
        heading = r_u32(actor_address + 0xC28);
        w_u16(actor_address + 0xB48, heading);
    }
    count = r_u32(actor_address + 0xB28);
    if (count >= 16)
    {
        if (!r_u32(0x800E1838))
        {
            w_u16(actor_address + 0xB4A, 243);
        }
        return 1;
    }
    w_u32(actor_address + 0xB28, count + 1);
    return 0;
}

static uint32 sub_800D14D4(uint32 *output)
{
    sint32 selection;

    FUNCTION_MARKER(0x800D14D4, "s16c");
    selection = sub_800D13E4_s16c(2);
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

static sint32 sub_800D13E4_s16c(sint32 divisor)
{
    sint32 dividend;

    FUNCTION_MARKER(0x800D13E4, "s16c");
    dividend = r_s32(0x800E182C);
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

uint32 sub_800D1478(uint32 *output)
{
    sint32 selection;

    FUNCTION_MARKER(0x800D1478, "s16c");
    selection = sub_800D13E4_s16c(3);
    if (selection == 0)
    {
        *output = 130;
        return 130;
    }
    if (selection < 0)
    {
        return 1;
    }
    if (selection < 3)
    {
        *output = 129;
    }
    return 129;
}

static uint32 sub_800C60CC(uint32 actor_address)
{
    FUNCTION_MARKER(0x800C60CC, "s16c");
    sub_800C5EAC(actor_address);
    return sub_800C63C4(actor_address);
}

void sub_800D0E0C(uint32 index, uint32 value)
{
    FUNCTION_MARKER(0x800D0E0C, "s16c");
    w_u32(0x800E1968 + (index << 2), value);
}

uint32 sub_800DA664(uint32 actor_address)
{
    FUNCTION_MARKER(0x800DA664, "s16c");
    w_u32(actor_address + 0xBD0, 0x800DA2C0);
    w_u32(actor_address + 0xBD8, 0);
    w_u16(actor_address + 0x70, 0);
    w_u16(actor_address + 0x6C, 0);
    return 0x800DA2C0;
}

uint32 sub_800C6920(uint32 unused_argument, uint32 output_address)
{
    uint32 count, parameter_address, value;

    FUNCTION_MARKER(0x800C6920, "s16c");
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

uint32 sub_800C697C(uint32 unused_argument, uint32 output_address)
{
    uint32 count, parameter_address, value;

    FUNCTION_MARKER(0x800C697C, "s16c");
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

uint32 sub_800D8684(uint32 unused_argument, uint32 output_address)
{
    uint32 count, parameter_address, value;

    FUNCTION_MARKER(0x800D8684, "s16c");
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

static uint32 sub_800D86E0(uint32 unused_argument, uint32 output_address)
{
    uint32 count, parameter_address, value;

    FUNCTION_MARKER(0x800D86E0, "s16c");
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

uint32 sub_800C69D8(uint32 unused_argument, uint32 output_address)
{
    uint32 count, parameter_address, value;

    FUNCTION_MARKER(0x800C69D8, "s16c");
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

uint32 sub_800D873C(uint32 unused_argument, uint32 output_address)
{
    uint32 count, parameter_address, value;

    FUNCTION_MARKER(0x800D873C, "s16c");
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

uint32 sub_800C687C(uint32 actor_address)
{
    uint32 control_address, pointer_address, resource_address, table_address;
    uint32 selector, entry_address, points_address, output_address, copied, value;
    sint32 count;

    FUNCTION_MARKER(0x800C687C, "s16c");
    control_address = r_u32(actor_address + 0x4C);
    pointer_address = r_u32(control_address + 8);
    resource_address = r_u32(pointer_address);
    selector = r_s8(actor_address + 0xB7D);
    table_address = r_u32(resource_address + 0x18);
    entry_address = table_address + (selector << 3);
    count = r_s16(entry_address);
    w_u32(actor_address + 0x9E8, count);
    if (count <= 0)
    {
        return 0xFFFFFFFF;
    }
    points_address = r_u32(entry_address + 4);
    copied = 0;
    output_address = actor_address;
    do
    {
        value = r_u16(points_address);
        w_u16(output_address + 0x9EC, value);
        value = r_u16(points_address + 4);
        w_u16(output_address + 0x9EE, value);
        value = r_u16(points_address + 2);
        w_u16(output_address + 0x9F0, value);
        value = r_u16(points_address + 6);
        w_u16(output_address + 0x9F2, value);
        points_address += 8;
        copied += 1;
        count = r_s32(actor_address + 0x9E8);
        output_address += 8;
    } while ((sint32)copied < count);
    return 0;
}

uint32 sub_800C7040(uint32 first_argument, uint32 second_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800C7040, "s16c");
    actor_address = actor_new(4, 0xC4C);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800C62E0, 0x800C685C, 0x800E04AC);
    sub_800C6B80_s16c(actor_address, first_argument, second_argument);
    return actor_address;
}

uint32 sub_800CCAB0(uint32 actor_address, uint32 record_address)
{
    uint32 count, index;
    sint32 identifier;

    FUNCTION_MARKER(0x800CCAB0, "s16c");
    count = r_u8(actor_address + 0xC34);
    if (!count)
    {
        return 0;
    }
    identifier = r_s16(record_address + 0x16);
    for (index = 0; index < count; ++index)
    {
        if (identifier == r_u8(actor_address + index + 0xC35))
        {
            return 1;
        }
    }
    return 0;
}

uint32 sub_800D2078(uint32 actor_address, uint32 record_address)
{
    uint32 count, index;
    sint32 identifier;

    FUNCTION_MARKER(0x800D2078, "s16c");
    count = r_u8(actor_address + 0xC34);
    if (!count)
    {
        return 0;
    }
    identifier = r_s16(record_address + 0x16);
    for (index = 0; index < count; ++index)
    {
        if (identifier == r_u8(actor_address + index + 0xC35))
        {
            return 1;
        }
    }
    return 0;
}

uint32 sub_800D2EA0(uint32 first_argument, uint32 second_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D2EA0, "s16c");
    actor_address = actor_new(4, 0x28);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D270C, 0x800D27A4, 0x800E11F4);
    sub_800D29D0(actor_address, first_argument, second_argument);
    return actor_address;
}

uint32 sub_800D74F0(uint32 argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D74F0, "s16c");
    actor_address = actor_new(4, 0x28);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D7490, 0x800D74D8, 0x800E1450);
    if ((sint32)sub_800D9C34(actor_address, argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800DCB20(uint32 argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800DCB20, "s16c");
    actor_address = actor_new(5, 0x39C);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800DC828, 0x800DC928, 0x800E16C4);
    if ((sint32)sub_800DC968(actor_address, argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800DD06C(uint32 first_argument, uint32 second_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800DD06C, "s16c");
    actor_address = actor_new(3, 0x88);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800DCDC0, 0x800DCF70, 0x800E16D0);
    if ((sint32)sub_800DCFA4(actor_address, first_argument, second_argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, second_argument);
    w_u32(actor_address + 0x24, first_argument);
    return actor_address;
}

static uint32 sub_800D345C(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue)
{
    uint32 blend_enabled, code, u, v, width, height, right, bottom;
    uint32 page, clut, result;

    FUNCTION_MARKER(0x800D345C, "s16c");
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

uint32 sub_800D961C(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue)
{
    uint32 blend_enabled, code, u, v, width, height, right, bottom;
    uint32 page, clut, result;

    FUNCTION_MARKER(0x800D961C, "s16c");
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

uint32 sub_800CB87C(uint32 actor_address, uint32 selector)
{
    uint32 entry_address, slot_address, index, callback;

    FUNCTION_MARKER(0x800CB87C, "s16c");
    entry_address = 0x800C5AE0 + (selector << 2);
    slot_address = actor_address + 0xB00;
    for (index = 0; index < 8; ++index)
    {
        if (!r_u32(slot_address))
        {
            callback = r_u32(entry_address);
            w_u32(slot_address, callback);
            return 1;
        }
        slot_address += 4;
    }
    return 0;
}

uint32 sub_800CB8C8(uint32 actor_address, uint32 callback)
{
    uint32 index, slot_address;

    FUNCTION_MARKER(0x800CB8C8, "s16c");
    slot_address = actor_address + 0xB00;
    for (index = 0; index < 8; ++index)
    {
        if (r_u32(slot_address) == callback)
        {
            w_u32(slot_address, 0);
            return 1;
        }
        slot_address += 4;
    }
    return 0;
}

uint32 sub_800CDA14(uint32 actor_address)
{
    uint32 counter, rotation, next;

    FUNCTION_MARKER(0x800CDA14, "s16c");
    counter = r_u32(actor_address + 0xB30);
    if (!counter || counter == 24)
    {
        rotation = r_u16(actor_address + 0x6E);
        w_u16(actor_address + 0x6E, (rotation + 0x800) & 0xFFF);
    }
    if ((sint32)counter >= 31)
    {
        w_u32(actor_address + 0xB30, 0);
        return 1;
    }
    next = r_u32(actor_address + 0xB30);
    w_u32(actor_address + 0xB30, next + 1);
    return 0;
}

uint32 sub_800CDAA4(uint32 actor_address)
{
    uint32 counter;

    FUNCTION_MARKER(0x800CDAA4, "s16c");
    counter = r_u32(actor_address + 0xB28);
    if (!counter)
    {
        w_u16(actor_address + 0xB4A, 0xF5);
    }
    else if ((sint32)counter > 32)
    {
        return 1;
    }
    counter = r_u32(actor_address + 0xB28);
    w_u32(actor_address + 0xB28, counter + 1);
    return 0;
}

uint32 sub_800CEFD8(uint32 actor_address)
{
    uint32 flags, counter, mode, action_flags, value;

    FUNCTION_MARKER(0x800CEFD8, "s16c");
    flags = r_u32(actor_address + 0xB38) | 0x10000;
    mode = r_s8(actor_address + 0xB79);
    w_u32(actor_address + 0xB38, flags);
    if (mode == 'G')
    {
        return 1;
    }
    counter = r_u32(actor_address + 0xB28);
    if (counter == 30)
    {
        action_flags = r_u32(actor_address + 0xB70);
        w_u32(actor_address + 0xB38, flags | 0x100000);
        if (action_flags & 1)
        {
            w_u16(actor_address + 0xB4A, 0x83);
        }
    }
    else
    {
        if (r_u32(actor_address + 0x8FC))
        {
            return 1;
        }
        if (counter >= 151)
        {
            return 1;
        }
    }
    counter = r_u32(actor_address + 0xB28);
    value = r_u32(actor_address + 0xC28);
    w_u16(actor_address + 0xB48, value);
    w_u32(actor_address + 0xB28, counter + 1);
    return 0;
}

uint32 sub_800CF06C(uint32 actor_address)
{
    uint32 flags, counter, value;

    FUNCTION_MARKER(0x800CF06C, "s16c");
    flags = r_u32(actor_address + 0xB38);
    counter = r_u32(actor_address + 0xB28);
    flags |= 0x10000;
    w_u32(actor_address + 0xB38, flags);
    if (!counter)
    {
        w_u32(actor_address + 0xB38, flags | 0x200000);
    }
    else
    {
        if (r_s16(actor_address + 0xB6))
        {
            return 1;
        }
        if (counter >= 31)
        {
            return 1;
        }
    }
    counter = r_u32(actor_address + 0xB28);
    value = r_u32(actor_address + 0xC28);
    w_u16(actor_address + 0xB48, value);
    w_u32(actor_address + 0xB28, counter + 1);
    return 0;
}

static uint32 sub_800CF0DC(uint32 actor_address)
{
    uint32 flags, counter, value;

    FUNCTION_MARKER(0x800CF0DC, "s16c");
    flags = r_u32(actor_address + 0xB38);
    counter = r_u32(actor_address + 0xB28);
    flags |= 0x10000;
    w_u32(actor_address + 0xB38, flags);
    if ((sint32)counter < 10)
    {
        if (!(counter & 1))
        {
            w_u32(actor_address + 0xB38, flags | 0x40000);
        }
    }
    else if ((sint32)counter >= 20)
    {
        return 1;
    }
    counter = r_u32(actor_address + 0xB28);
    value = r_u32(actor_address + 0xC28);
    w_u16(actor_address + 0xB48, value);
    w_u32(actor_address + 0xB28, counter + 1);
    return 0;
}

uint32 sub_800D81C8(uint32 actor_address)
{
    uint32 destination, source, first, second, third, fourth, state, flags;

    FUNCTION_MARKER(0x800D81C8, "s16c");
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

static uint32 sub_800DA214(uint32 flags)
{
    uint32 index;

    FUNCTION_MARKER(0x800DA214, "s16c");
    for (index = 0; index < 13; ++index)
    {
        if (flags & (1U << index))
        {
            return index + 2;
        }
    }
    return 0xFFFFFFFF;
}

uint32 sub_800D3B30(uint32 container_address, uint32 point_address, uint32 identifier)
{
    uint32 header_address, records_address, record_address, count, index, code;
    sint32 signed_count, coordinate, boundary;

    FUNCTION_MARKER(0x800D3B30, "s16c");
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

static uint32 sub_800D3C14(uint32 container_address, uint32 point_address)
{
    uint32 header_address, records_address, record_address, count, index, code;
    sint32 signed_count, coordinate, boundary;

    FUNCTION_MARKER(0x800D3C14, "s16c");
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

uint32 sub_800CB988(uint32 actor_address)
{
    uint32 result, object_address, flags;

    FUNCTION_MARKER(0x800CB988, "s16c");
    result = r_u8(actor_address + 0xBA3) & 4;
    if (!result)
    {
        return result;
    }
    object_address = r_u32(actor_address + 0x900);
    result = r_u16(object_address + 6) & 6;
    if (result)
    {
        result = r_u8(actor_address + 0xBA1) | 4;
        w_u8(actor_address + 0xBA1, result);
        return result;
    }
    flags = r_u16(actor_address + 0x952);
    result = flags & 0xFF7F;
    if (!(flags & 0x80))
    {
        return result;
    }
    w_u16(actor_address + 0x952, result);
    result = r_u32(0x800AE1D0) & 0x1010;
    if (result == 0x1000)
    {
        return result;
    }
    result = r_u8(actor_address + 0xBA1) | 0x0C;
    w_u8(actor_address + 0xBA1, result);
    return result;
}

uint32 sub_800CBE90(uint32 actor_address)
{
    uint32 value, step, flags, retain;
    sint32 mode;

    FUNCTION_MARKER(0x800CBE90, "s16c");
    mode = r_s16(actor_address + 0xB92);
    if (mode == 1)
    {
        value = r_u32(actor_address + 0xB98);
        w_u16(actor_address + 0xB94, 1);
        w_u32(actor_address + 0xB98, value - 1);
    }
    else if (mode == 2)
    {
        value = r_u32(actor_address + 0xB98);
        w_u16(actor_address + 0xB94, 2);
        w_u32(actor_address + 0xB98, value + 1);
    }
    else if (!mode)
    {
        retain = 0;
        if (r_s16(actor_address + 0xB94) == 2)
        {
            flags = r_u32(0x800AE1D0);
            if (!(flags & 0x02000000) && (flags & 0x40000002))
            {
                if (r_s16(actor_address + 0xB90))
                {
                    retain = 1;
                }
            }
        }
        value = r_u32(actor_address + 0xB98);
        if (retain)
        {
            w_u32(actor_address + 0xB98, value);
        }
        else
        {
            step = r_u32(0x800E19E8);
            w_u16(actor_address + 0xB94, 0);
            w_u32(actor_address + 0xB98, value - step);
        }
    }
    value = r_u32(actor_address + 0xB98);
    if ((sint32)value < 0)
    {
        w_u32(actor_address + 0xB98, 0);
        return 1;
    }
    if (value >= 256)
    {
        w_u32(actor_address + 0xB98, 0xFF);
    }
    return 0xFF;
}

uint32 sub_800D26C0(void)
{
    uint32 counter;

    FUNCTION_MARKER(0x800D26C0, "s16c");
    if (!r_s16(0x800E19A2))
    {
        return 0xFF;
    }
    if (r_u32(0x800AE1A4) != 0xFF)
    {
        return 0xFF;
    }
    counter = r_u16(0x800E19A0);
    w_u16(0x800E19A2, 0);
    counter += 1;
    w_u16(0x800E19A0, counter);
    return counter;
}

uint32 sub_800D2908(void)
{
    uint32 flags, result, global_flags;

    FUNCTION_MARKER(0x800D2908, "s16c");
    flags = r_u32(0x800E19C4);
    result = flags | 0x1000;
    if (flags & 0x1000)
    {
        return result;
    }
    w_u32(0x800E19C4, result);
    global_flags = r_u32(0x800ADB44);
    w_u32(0x800E17B4, 0);
    result = global_flags | 0x10000000;
    w_u32(0x800ADB44, result);
    return result;
}

uint32 sub_800D9E78(uint32 actor_address)
{
    uint32 active;

    FUNCTION_MARKER(0x800D9E78, "s16c");
    active = r_u32(actor_address + 0xBFC) & 0x1FFF;
    if (!active)
    {
        return 0;
    }
    w_u32(actor_address + 0xBD0, 0x800DA2C0);
    w_u32(actor_address + 0xBD8, 0);
    w_u16(actor_address + 0x70, 0);
    w_u16(actor_address + 0x6C, 0);
    return 1;
}

static uint32 sub_800D85E0_s16c(uint32 actor_address)
{
    uint32 control_address, object_address, table_address, selector;
    uint32 record_address, source_address, destination_address, index;
    sint32 selector_offset, count;

    FUNCTION_MARKER(0x800D85E0, "s16c");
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

uint32 sub_800D9A64(uint32 actor_address, uint32 identifier)
{
    uint32 object_address, item_address, index;
    sint32 count;

    FUNCTION_MARKER(0x800D9A64, "s16c");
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

uint32 sub_800CA724(uint32 actor_address, uint32 frame)
{
    uint32 result, child_address;
    sint32 action;

    FUNCTION_MARKER(0x800CA724, "s16c");
    w_u16(actor_address + 0xB90, 3000);
    if (!frame)
    {
        w_u16(actor_address + 0x8E2, 0x0000000E);
        action = r_s16(0x800C5A54);
        sub_80036ED8(actor_address + 0x9C, action, 0, 4, 0x3FE);
    }
    result = r_u32(actor_address + 0xB38) & 0x00002000;
    if (result)
    {
        return result;
    }
    w_u16(actor_address + 0x8E2, 0);
    action = r_s16(0x800C5A38);
    result = sub_80036ED8(actor_address + 0x9C, action, 0, 4, 0);
    child_address = r_u32(actor_address + 0xB68);
    w_u32(actor_address + 0x8F0, 0);
    w_u32(actor_address + 0x8F8, 0);
    w_u16(actor_address + 0x8E2, 0);
    w_u16(actor_address + 0x70, 0);
    w_u16(actor_address + 0x6C, 0);
    if (child_address)
    {
        result = sub_8001543C(child_address);
        w_u32(actor_address + 0xB68, 0);
    }
    return result;
}

uint32 sub_800CA8A0(uint32 actor_address, uint32 frame)
{
    uint32 result, child_address;
    sint32 action;

    FUNCTION_MARKER(0x800CA8A0, "s16c");
    w_u16(actor_address + 0xB90, 0);
    if (!frame)
    {
        w_u16(actor_address + 0x8E2, 0x00000016);
        action = r_s16(0x800C5A64);
        sub_80036ED8(actor_address + 0x9C, action, 0, 4, 0x3FE);
    }
    if (frame == 0x0000003C)
    {
        sub_8003472C(actor_address + 0x20, 0x92);
    }
    result = (uint32)r_s16(actor_address + 0xB8);
    if (!result)
    {
        result = r_u32(actor_address + 0xB38) & 0x00000080;
        if (result)
        {
            return result;
        }
    }
    w_u32(actor_address + 0xB44, 0);
    w_u16(actor_address + 0x8E2, 0);
    action = r_s16(0x800C5A38);
    result = sub_80036ED8(actor_address + 0x9C, action, 0, 4, 0);
    child_address = r_u32(actor_address + 0xB68);
    w_u32(actor_address + 0x8F0, 0);
    w_u32(actor_address + 0x8F8, 0);
    w_u16(actor_address + 0x8E2, 0);
    w_u16(actor_address + 0x70, 0);
    w_u16(actor_address + 0x6C, 0);
    if (child_address)
    {
        result = sub_8001543C(child_address);
        w_u32(actor_address + 0xB68, 0);
    }
    return result;
}

uint32 sub_800CA674(uint32 actor_address, uint32 frame)
{
    uint32 result, child_address;
    sint32 action;

    FUNCTION_MARKER(0x800CA674, "s16c");
    w_u16(actor_address + 0xB90, 3000);
    if (!frame)
    {
        w_u16(actor_address + 0x8E2, 0x0000000B);
        action = r_s16(0x800C5A4E);
        sub_80036ED8(actor_address + 0x9C, action, 0, 4, 0x3FE);
    }
    result = r_u32(actor_address + 0xB38) & 0x00000004;
    if (result)
    {
        return result;
    }
    w_u16(actor_address + 0x8E2, 0);
    action = r_s16(0x800C5A38);
    result = sub_80036ED8(actor_address + 0x9C, action, 0, 4, 0);
    child_address = r_u32(actor_address + 0xB68);
    w_u32(actor_address + 0x8F0, 0);
    w_u32(actor_address + 0x8F8, 0);
    w_u16(actor_address + 0x8E2, 0);
    w_u16(actor_address + 0x70, 0);
    w_u16(actor_address + 0x6C, 0);
    if (child_address)
    {
        result = sub_8001543C(child_address);
        w_u32(actor_address + 0xB68, 0);
    }
    return result;
}

static uint32 sub_800CAA3C(uint32 actor_address, uint32 frame)
{
    uint32 result, child_address;
    sint32 action;

    FUNCTION_MARKER(0x800CAA3C, "s16c");
    w_u16(actor_address + 0xB90, 0);
    if (!frame)
    {
        w_u16(actor_address + 0x8E2, 0x00000013);
        action = r_s16(0x800C5A5E);
        sub_80036ED8(actor_address + 0x9C, action, 0, 4, 0x3FE);
    }
    if (frame == 0x0000005A)
    {
        sub_8003472C(actor_address + 0x20, 0x92);
    }
    result = (uint32)r_s16(actor_address + 0xB8);
    if (!result)
    {
        result = r_u32(actor_address + 0xB38) & 0x00000800;
        if (result)
        {
            return result;
        }
    }
    w_u32(actor_address + 0xB44, 0);
    w_u16(actor_address + 0x8E2, 0);
    action = r_s16(0x800C5A38);
    result = sub_80036ED8(actor_address + 0x9C, action, 0, 4, 0);
    child_address = r_u32(actor_address + 0xB68);
    w_u32(actor_address + 0x8F0, 0);
    w_u32(actor_address + 0x8F8, 0);
    w_u16(actor_address + 0x8E2, 0);
    w_u16(actor_address + 0x70, 0);
    w_u16(actor_address + 0x6C, 0);
    if (child_address)
    {
        result = sub_8001543C(child_address);
        w_u32(actor_address + 0xB68, 0);
    }
    return result;
}

uint32 sub_800DF598(uint32 actor_address)
{
    uint32 message_id, state, result;

    FUNCTION_MARKER(0x800DF598, "s16c");
    message_id = r_u16(actor_address + 0x24);
    state = r_u32(actor_address + 0x20);
    w_u32(0x800AE130, state);
    result = sub_800DD6BC(message_id, 2, 0x800C5E88);
    if (result == 1)
    {
        return request_actor_destruction(actor_address);
    }
    return result;
}

static uint32 sub_800D3D40(uint32 actor_address, uint32 first_argument, uint32 second_argument)
{
    uint32 result, count, next, value;

    FUNCTION_MARKER(0x800D3D40, "s16c");
    w_u32(actor_address + 0x20, 0);
    result = sub_800D3B30(first_argument, second_argument, 0xCA85);
    if (result)
    {
        w_u32(actor_address + 0x24, 60);
        return 0;
    }
    count = r_u32(actor_address + 0x24);
    if ((sint32)count <= 0)
    {
        return sub_800D3B30(first_argument, second_argument, 0xDC55);
    }
    next = r_u32(actor_address + 0x24);
    value = 360 - (count << 1);
    w_u32(actor_address + 0x20, value);
    w_u32(actor_address + 0x24, next - 1);
    return 1;
}

uint32 sub_800D832C(uint32 actor_address, uint32 controller, uint32 output_address)
{
    uint32 primitive_address, state, code, texture_address, packets_address;

    FUNCTION_MARKER(0x800D832C, "s16c");
    w_u32(actor_address + 0x24, controller);
    primitive_address = sub_8001C50C(0x412, 1, 0, 0x800C5DBC, 0x800C5DB4);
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
    code = string_code(0x800E14D8);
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

uint32 sub_800D3F30(uint32 actor_address)
{
    uint32 selector, pose_address, root_address, state_address, state, resource_address;
    sint32 identifier, index;

    FUNCTION_MARKER(0x800D3F30, "s16c");
    selector = sub_800D3E08_s16c(actor_address);
    if (!selector)
    {
        return 0;
    }
    if (r_s16(0x800E1BA2) >= 0x30)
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
    sub_800D3E98();
    root_address = r_u32(0x800B7E50);
    index = r_s16(0x800E1BA0);
    state_address = r_u32(root_address + 0x2C);
    identifier = r_s16(root_address + 0x78);
    state = r_u32(state_address);
    resource_address = r_u32(actor_address + 0x20);
    index -= 1;
    w_u32(0x800AE130, state);
    return sub_800D37B4_s16c(pose_address, selector, identifier, index, resource_address);
}

static uint32 sub_800D3E08_s16c(uint32 actor_address)
{
    uint32 root_address, link_address, resource_address, result, mode;

    FUNCTION_MARKER(0x800D3E08, "s16c");
    root_address = r_u32(0x800B7E50);
    link_address = r_u32(root_address + 0x2C);
    resource_address = r_u32(link_address + 8);
    result = sub_800D3FF8();
    if (!result)
    {
        return 0;
    }
    result = sub_800D3D40(actor_address, resource_address, 0x800AE190);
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

static uint32 sub_800C7840(sint32 first_angle, sint32 second_angle)
{
    uint32 difference;

    FUNCTION_MARKER(0x800C7840, "s16c");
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

static uint32 sub_800D37B4_s16c(uint32 pose_address, uint32 selector, sint32 identifier, sint32 index, uint32 resource_address)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D37B4, "s16c");
    actor_address = actor_new(4, 0x54);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D33CC, 0x800D373C, 0x800E121C);
    w_u32(actor_address + 0x4C, index);
    if ((sint32)sub_800D355C(actor_address, pose_address, selector, identifier) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x48, resource_address);
    return actor_address;
}

uint32 sub_800D33CC(uint32 actor_address)
{
    uint32 count, next, scaled, value, primitive_address;
    sint32 quotient;

    FUNCTION_MARKER(0x800D33CC, "s16c");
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

uint32 sub_800CC1B0(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CC1B0, "s16c");
    if (r_s16(actor_address + 0x8E0) < 49)
    {
        sub_800CBCD0(actor_address);
        sub_800CBF90(actor_address);
        sub_800CBE38(actor_address);
        sub_800CBE90(actor_address);
        sub_800D0D0C(actor_address);
        sub_800CB900_s16c(actor_address);
    }
    return sub_800CA33C(actor_address);
}

static uint32 sub_800D3D08_s16c(uint32 container_address, uint32 point_address)
{
    FUNCTION_MARKER(0x800D3D08, "s16c");
    if (r_s16(0x800E1BA2) <= 0)
    {
        return 0;
    }
    return sub_800D3C14(container_address, point_address);
}

uint32 sub_800D4670(uint32 actor_address, uint32 parent_address, sint32 joint_index)
{
    uint32 object_address;

    FUNCTION_MARKER(0x800D4670, "s16c");
    object_address = actor_address + 0x28;
    /* the original diagnostic call has no effects and its result is discarded */
    preserve_result(0x800E1234);
    sub_800369B8(object_address, 0x3B88, 0x36D, 0);
    attach_character_object_joint(object_address, parent_address, joint_index);
    return 0;
}

uint32 sub_800C70C4(uint32 actor_address)
{
    uint32 record_address, flags, callback_address, object_address;

    FUNCTION_MARKER(0x800C70C4, "s16c");
    record_address = r_u32(actor_address + 0x900);
    flags = r_u16(record_address + 6);
    if (!(flags & 2))
    {
        return 0;
    }
    object_address = actor_address + 0x9C;
    if (r_s16(record_address + 0x3E) == 0x24)
    {
        callback_address = 0x800C8C3C;
    }
    else
    {
        callback_address = 0x800C9034;
    }
    w_u32(actor_address + 0x8EC, callback_address);
    w_u32(actor_address + 0x8F4, 0);
    w_u16(actor_address + 0x70, 0);
    w_u16(actor_address + 0x6C, 0);
    sub_800371C4(object_address, 0);
    w_u16(record_address + 6, 0);
    return 1;
}

uint32 sub_800D46E4(uint32 reference_value, uint32 parent_address, sint32 joint_index, uint32 mode, uint32 unused_argument, uint32 source_address, uint32 configuration)
{
    uint32 actor_address;
    uint32 address, left_address, lane, left_word, right_word, mask;
    uint32 first_word, second_word;

    FUNCTION_MARKER(0x800D46E4, "s16c");
    (void)unused_argument;
    actor_address = actor_new(5, 0x124);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D447C, 0x800D4650, 0x800E1248);
    if ((sint32)sub_800D4670(actor_address, parent_address, joint_index) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, reference_value);
    w_u32(actor_address + 0x24, parent_address);
    w_u32(actor_address + 0x10C, joint_index);
    w_u32(actor_address + 0x110, mode);
    w_u32(actor_address + 0x11C, 0x78);
    w_u32(actor_address + 0x120, configuration);
    address = source_address;
    left_address = address + 3;
    lane = left_address & 3;
    left_word = r_masked_u32(left_address & 0xFFFFFFFC, (1 << (lane + 1)) - 1);
    left_word <<= (3 - lane) * 8;
    lane = address & 3;
    right_word = r_masked_u32(address & 0xFFFFFFFC, (0xF << lane) & 0xF);
    mask = 0xFFFFFFFF >> (lane * 8);
    first_word = (left_word & ~mask) | (right_word >> (lane * 8));
    address = source_address + 4;
    left_address = address + 3;
    lane = left_address & 3;
    left_word = r_masked_u32(left_address & 0xFFFFFFFC, (1 << (lane + 1)) - 1);
    left_word <<= (3 - lane) * 8;
    lane = address & 3;
    right_word = r_masked_u32(address & 0xFFFFFFFC, (0xF << lane) & 0xF);
    mask = 0xFFFFFFFF >> (lane * 8);
    second_word = (left_word & ~mask) | (right_word >> (lane * 8));
    address = actor_address + 0x114;
    left_address = address + 3;
    lane = left_address & 3;
    w_masked_u32(left_address & 0xFFFFFFFC, first_word >> ((3 - lane) * 8), (1 << (lane + 1)) - 1);
    lane = address & 3;
    w_masked_u32(address & 0xFFFFFFFC, first_word << (lane * 8), (0xF << lane) & 0xF);
    address = actor_address + 0x118;
    left_address = address + 3;
    lane = left_address & 3;
    w_masked_u32(left_address & 0xFFFFFFFC, second_word >> ((3 - lane) * 8), (1 << (lane + 1)) - 1);
    lane = address & 3;
    w_masked_u32(address & 0xFFFFFFFC, second_word << (lane * 8), (0xF << lane) & 0xF);
    return actor_address;
}

uint32 sub_800D1A9C(uint32 target_value, uint32 record_address)
{
    uint32 value, minimum, comparison;

    FUNCTION_MARKER(0x800D1A9C, "s16c");
    value = r_u32(record_address + 0x14);
    if ((sint32)(value - target_value) < 5)
    {
        w_u32(record_address + 0x14, target_value);
    }
    else
    {
        w_u32(record_address + 0x14, value - 4);
    }
    value = r_u32(record_address + 0x14);
    minimum = r_u32(0x800E19AC);
    comparison = (sint32)value < (sint32)minimum;
    if (comparison)
    {
        w_u32(record_address + 0x14, minimum);
    }
    return sub_800D0E7C(0, comparison);
}

static uint32 sub_800D0AE4(uint32 actor_address)
{
    sint32 state;

    FUNCTION_MARKER(0x800D0AE4, "s16c");
    state = r_s16(actor_address + 0xB22);
    if (state == 8)
    {
        sub_800D040C_dfc12435(actor_address);
    }
    else if (state < 9)
    {
        if (state == 7)
        {
            sub_800D00F4(actor_address);
        }
    }
    else if (state == 9)
    {
        sub_800D020C(actor_address);
    }
    else if (state == 10)
    {
        sub_800D0530(actor_address);
    }
    if (r_u32(0x800E1838) == 1)
    {
        return 1;
    }
    return sub_800CD6BC(actor_address);
}

uint32 sub_800DD218(uint32 actor_address)
{
    uint32 allocation_address, mode;

    FUNCTION_MARKER(0x800DD218, "s16c");
    allocation_address = allocate_heap2_block(0x490);
    w_u32(actor_address + 0x28, allocation_address);
    if (!allocation_address)
    {
        w_u32(actor_address + 0x40, 0);
        return 0;
    }
    w_u8(allocation_address + 3, 1);
    mode = r_u32(actor_address + 0x58);
    w_u8(allocation_address + 0xB, 1);
    w_u32(allocation_address + 4, ((mode << 5) & 0x9FF) | 0xE1000200);
    mode = r_u32(actor_address + 0x58);
    w_u32(allocation_address + 0xC, ((mode << 5) & 0x9FF) | 0xE1000200);
    sub_800DCBA4(actor_address, allocation_address + 0x10);
    return sub_800DCBA4(actor_address, allocation_address + 0x250);
}

uint32 sub_800DD10C(uint32 source_address, uint32 value, uint32 mode)
{
    uint32 actor_address, context_value;
    uint32 address, left_address, lane, left_word, right_word, mask;
    uint32 first_word, second_word;

    FUNCTION_MARKER(0x800DD10C, "s16c");
    actor_address = actor_new(3, 0x88);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800DCDC0, 0x800DCF70, 0x800E16D0);
    w_u32(actor_address + 0x48, 0x1000);
    w_u32(actor_address + 0x50, 0x19A);
    address = 0x800ADAF4;
    left_address = address + 3;
    lane = left_address & 3;
    left_word = r_masked_u32(left_address & 0xFFFFFFFC, (1 << (lane + 1)) - 1);
    left_word <<= (3 - lane) * 8;
    lane = address & 3;
    right_word = r_masked_u32(address & 0xFFFFFFFC, (0xF << lane) & 0xF);
    mask = 0xFFFFFFFF >> (lane * 8);
    first_word = (left_word & ~mask) | (right_word >> (lane * 8));
    address = 0x800ADAF8;
    left_address = address + 3;
    lane = left_address & 3;
    left_word = r_masked_u32(left_address & 0xFFFFFFFC, (1 << (lane + 1)) - 1);
    left_word <<= (3 - lane) * 8;
    lane = address & 3;
    right_word = r_masked_u32(address & 0xFFFFFFFC, (0xF << lane) & 0xF);
    mask = 0xFFFFFFFF >> (lane * 8);
    second_word = (left_word & ~mask) | (right_word >> (lane * 8));
    address = actor_address + 0x2C;
    left_address = address + 3;
    lane = left_address & 3;
    w_masked_u32(left_address & 0xFFFFFFFC, first_word >> ((3 - lane) * 8), (1 << (lane + 1)) - 1);
    lane = address & 3;
    w_masked_u32(address & 0xFFFFFFFC, first_word << (lane * 8), (0xF << lane) & 0xF);
    address = actor_address + 0x30;
    left_address = address + 3;
    lane = left_address & 3;
    w_masked_u32(left_address & 0xFFFFFFFC, second_word >> ((3 - lane) * 8), (1 << (lane + 1)) - 1);
    lane = address & 3;
    w_masked_u32(address & 0xFFFFFFFC, second_word << (lane * 8), (0xF << lane) & 0xF);
    address = source_address;
    left_address = address + 3;
    lane = left_address & 3;
    left_word = r_masked_u32(left_address & 0xFFFFFFFC, (1 << (lane + 1)) - 1);
    left_word <<= (3 - lane) * 8;
    lane = address & 3;
    right_word = r_masked_u32(address & 0xFFFFFFFC, (0xF << lane) & 0xF);
    mask = 0xFFFFFFFF >> (lane * 8);
    first_word = (left_word & ~mask) | (right_word >> (lane * 8));
    address = source_address + 4;
    left_address = address + 3;
    lane = left_address & 3;
    left_word = r_masked_u32(left_address & 0xFFFFFFFC, (1 << (lane + 1)) - 1);
    left_word <<= (3 - lane) * 8;
    lane = address & 3;
    right_word = r_masked_u32(address & 0xFFFFFFFC, (0xF << lane) & 0xF);
    mask = 0xFFFFFFFF >> (lane * 8);
    second_word = (left_word & ~mask) | (right_word >> (lane * 8));
    address = actor_address + 0x34;
    left_address = address + 3;
    lane = left_address & 3;
    w_masked_u32(left_address & 0xFFFFFFFC, first_word >> ((3 - lane) * 8), (1 << (lane + 1)) - 1);
    lane = address & 3;
    w_masked_u32(address & 0xFFFFFFFC, first_word << (lane * 8), (0xF << lane) & 0xF);
    address = actor_address + 0x38;
    left_address = address + 3;
    lane = left_address & 3;
    w_masked_u32(left_address & 0xFFFFFFFC, second_word >> ((3 - lane) * 8), (1 << (lane + 1)) - 1);
    lane = address & 3;
    w_masked_u32(address & 0xFFFFFFFC, second_word << (lane * 8), (0xF << lane) & 0xF);
    context_value = r_u32(0x800AE130);
    w_u32(actor_address + 0x64, 0xC85);
    w_u32(actor_address + 0x50, 0);
    w_u32(actor_address + 0x58, mode);
    w_u32(actor_address + 0x5C, value);
    w_u32(actor_address + 0x40, 0);
    w_u32(actor_address + 0x44, 0);
    w_u32(actor_address + 0x3C, 0);
    w_u32(actor_address + 0x24, 0x3B8E);
    w_u32(actor_address + 0x20, context_value);
    return actor_address;
}

uint32 sub_800DCFA4(uint32 actor_address, uint32 unused_first, uint32 unused_second)
{
    uint32 parameter_address, value;

    FUNCTION_MARKER(0x800DCFA4, "s16c");
    (void)unused_first;
    (void)unused_second;
    if (gcl_get_option(0x63))
    {
        parameter_address = gcl_next_parameter();
        gcl_parameter_to_vector(parameter_address, actor_address + 0x2C);
        parameter_address = gcl_next_parameter();
        gcl_parameter_to_vector(parameter_address, actor_address + 0x34);
    }
    value = gcl_option_integer_or(0x73, 0x1000);
    w_u32(actor_address + 0x48, value);
    value = gcl_option_integer_or(0x77, 0x19A);
    w_u32(actor_address + 0x50, value);
    value = gcl_option_integer_or(0x66, 0x80);
    w_u32(actor_address + 0x54, value);
    value = gcl_option_integer_or(0x62, 1);
    w_u32(actor_address + 0x58, value);
    value = sub_800DD57C(0x72);
    w_u32(actor_address + 0x5C, value);
    value = gcl_option_integer_or(0x61, 0xC85);
    w_u32(actor_address + 0x64, value);
    w_u32(actor_address + 0x40, 0);
    w_u32(actor_address + 0x44, 0);
    w_u32(actor_address + 0x3C, 0);
    return 0;
}

static uint32 sub_800D1800(uint32 actor_address)
{
    uint32 counter, index, entry_address, child_address, count, sound_code;
    sint32 selected_sound, sound_value, distance, minimum_distance;

    FUNCTION_MARKER(0x800D1800, "s16c");
    counter = r_u32(0x800E183C) - 1;
    w_u32(0x800E183C, counter);
    if ((sint32)counter < 0)
    {
        w_u32(0x800E183C, 0);
    }
    counter = r_u32(0x800E183C);
    if ((sint32)counter > 0)
    {
        return counter;
    }
    minimum_distance = 100000;
    index = 0;
    selected_sound = 0;
    count = r_u32(actor_address + 8);
    if ((sint32)count > 0)
    {
        entry_address = actor_address;
        do
        {
            if (r_u32(entry_address + 0xCC) == 2)
            {
                child_address = r_u32(entry_address + 0xD4);
                sound_value = r_s16(child_address + 0xB4A);
                if (sound_value)
                {
                    distance = r_s32(child_address + 0xC24);
                    if (distance < minimum_distance)
                    {
                        selected_sound = sound_value;
                        minimum_distance = distance;
                    }
                }
                w_u16(child_address + 0xB4A, 0);
            }
            count = r_u32(actor_address + 8);
            index += 1;
            entry_address += 0x10;
        } while ((sint32)index < (sint32)count);
    }
    if (!selected_sound)
    {
        return 0x1E;
    }
    w_u32(0x800E183C, 0x1E);
    sound_code = sub_800D153C(selected_sound);
    return sub_8003472C(0, sound_code);
}

uint32 sub_800D18E8(uint32 record_address)
{
    uint32 state, value, link_address, mode, count, limit, result;

    FUNCTION_MARKER(0x800D18E8, "s16c");
    state = r_u32(record_address + 8);
    if (state == 1)
    {
        value = r_u32(record_address) - 1;
        w_u32(record_address, value);
        if (value)
        {
            return value;
        }
        link_address = r_u32(record_address + 0xC);
        value = r_u8(link_address + 0xB81);
        if (!value)
        {
            return 2;
        }
        w_u32(record_address + 8, 2);
        w_u32(record_address, 0);
        value = r_u32(0x800E18B0) + 1;
        w_u32(0x800E18B0, value);
        return value;
    }
    if ((sint32)state < 2)
    {
        if (state)
        {
            return 1;
        }
        value = r_u32(record_address + 4);
        if (value != 1)
        {
            return value;
        }
        link_address = r_u32(record_address + 0xC);
        w_u32(record_address + 8, 1);
        value = r_s8(link_address + 0xB78) + 1;
        w_u32(record_address, value);
        return value;
    }
    if (state != 2)
    {
        return 2;
    }
    mode = r_u32(0x800E1838);
    if (!mode)
    {
        value = r_u32(0x800E1988) & 1;
        if (!value)
        {
            return 0;
        }
        result = sub_800D1290();
        w_u32(record_address + 4, state);
        w_u32(record_address + 8, 0);
        return result;
    }
    if (mode != 1)
    {
        return mode;
    }
    limit = r_u32(0x800E18B4);
    count = r_u32(0x800E18B0);
    if ((sint32)count >= (sint32)(limit + 1) && limit != 0xFF)
    {
        return 0xFF;
    }
    if ((sint32)count < 0)
    {
        w_u32(0x800E18B0, 0);
    }
    result = sub_800D1290();
    w_u32(record_address + 4, state);
    w_u32(record_address + 8, 0);
    (void)r_u32(0x800E18B4);
    (void)r_u32(0x800E18B0);
    return preserve_result(result);
}

uint32 sub_800CB6D0(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CB6D0, "s16c");
    if (r_s16(actor_address + 0xB92) != 2)
    {
        return 2;
    }
    return sub_800D43C4(0x800AE190, actor_address + 0x20, 0x8F);
}

static uint32 sub_800D15FC(void)
{
    uint32 now, previous;

    FUNCTION_MARKER(0x800D15FC, "s16c");
    if (r_s32(0x800E1990) >= 6000)
    {
        return 0;
    }
    now = get_frame_clock();
    previous = r_u32(0x800E1994);
    if ((sint32)(now - previous) < 0x29)
    {
        return 1;
    }
    if (r_s16(0x800E199A))
    {
        sub_80034898(0x800AE190, 10, 2);
    }
    now = get_frame_clock();
    w_u32(0x800E1994, now);
    return now;
}

uint32 sub_800D2638(uint32 actor_address)
{
    uint32 message_words[2];
    uint32 count, message_address, code;

    FUNCTION_MARKER(0x800D2638, "s16c");
    count = find_current_message(r_u32(actor_address + 0x24), xport_host_ref(message_words));
    if ((sint32)count <= 0)
    {
        return count;
    }
    message_address = message_words[0];
    do
    {
        code = r_u16(message_address + 4);
        if (code == 0x2761)
        {
            w_u16(0x800E199A, 1);
        }
        else if (code == 0xED7F)
        {
            w_u16(0x800E199A, 0);
        }
        count -= 1;
        message_address += 0x14;
    } while ((sint32)count > 0);
    return message_address;
}

uint32 sub_800C743C(uint32 actor_address)
{
    uint32 record_address;

    FUNCTION_MARKER(0x800C743C, "s16c");
    if (sub_800C71AC() || sub_800C70C4(actor_address) || sub_800C7380(actor_address))
    {
        record_address = r_u32(actor_address + 0x900);
        w_u16(record_address, 1);
        return 1;
    }
    return 0;
}

uint32 sub_800CD444(uint32 actor_address)
{
    uint32 vector_address, hazard_address, hazard_data, zone, mask;
    sint32 selector;

    FUNCTION_MARKER(0x800CD444, "s16c");
    vector_address = actor_address + 0xBE0;
    selector = r_s8(actor_address + 0xBA0);
    sub_800D387C_s16c(selector, vector_address);
    hazard_address = r_u32(actor_address + 0x4C);
    hazard_data = r_u32(hazard_address + 8);
    zone = sub_8005E6E8(hazard_data, xport_guest_ref(vector_address), 0xFFFFFFFF);
    hazard_address = r_u32(actor_address + 0x4C);
    w_u32(actor_address + 0xBF4, zone);
    mask = r_u32(hazard_address);
    w_u32(actor_address + 0xBF8, mask);
    return mask;
}

static uint32 sub_800CD8C0(uint32 actor_address)
{
    uint32 value;

    FUNCTION_MARKER(0x800CD8C0, "s16c");
    w_u16(actor_address + 0xB22, 5);
    w_u16(actor_address + 0xB24, 5);
    value = sub_800D39B0();
    w_u8(actor_address + 0xBA0, value);
    w_u32(actor_address + 0xB28, 0);
    return value;
}

static uint32 sub_800CE01C_s16c(uint32 actor_address)
{
    uint32 timer, flags, mask;

    FUNCTION_MARKER(0x800CE01C, "s16c");
    timer = r_u32(actor_address + 0xB44);
    if (timer == 0x7D01)
    {
        if (sub_800CE1F0(actor_address))
        {
            w_u16(actor_address + 0xB4C, 0);
            w_u32(actor_address + 0xB44, 0);
            return 1;
        }
        flags = r_u32(actor_address + 0xB38);
        mask = r_u32(actor_address + 0xB40);
        w_u32(actor_address + 0xB38, flags | mask);
        return 0;
    }
    if (!timer)
    {
        return 1;
    }
    flags = r_u32(actor_address + 0xB38);
    mask = r_u32(actor_address + 0xB40);
    timer = r_u32(actor_address + 0xB44) - 1;
    w_u32(actor_address + 0xB38, flags | mask);
    w_u32(actor_address + 0xB44, timer);
    return 0;
}

uint32 sub_800CEEA0(uint32 actor_address)
{
    uint32 hazard_address, mask, bits, hazard_data, zone, prior_zone;
    sint32 distance;

    FUNCTION_MARKER(0x800CEEA0, "s16c");
    sub_800CCD44();
    hazard_address = r_u32(actor_address + 0x4C);
    mask = r_u32(actor_address + 0xBF8);
    bits = r_u32(hazard_address);
    if (!(bits & mask))
    {
        return 0xFFFFFFFF;
    }
    if (r_u32(actor_address + 0xB28) & 0x10)
    {
        hazard_data = r_u32(hazard_address + 8);
        zone = sub_8005E6E8(hazard_data, xport_guest_ref(actor_address + 0x20), 0xFFFFFFFF);
        prior_zone = r_u32(actor_address + 0xBF4);
        hazard_address = r_u32(actor_address + 0x4C);
        w_u32(actor_address + 0xC04, zone);
        hazard_data = r_u32(hazard_address + 8);
        distance = sub_8005E8C4(hazard_data, zone, prior_zone);
        if (distance >= 2)
        {
            return 0xFFFFFFFF;
        }
    }
    return sub_800CE63C(actor_address, 1500);
}

uint32 sub_800CEF3C(uint32 actor_address)
{
    uint32 flags, previous, value, frame;

    FUNCTION_MARKER(0x800CEF3C, "s16c");
    flags = r_u32(actor_address + 0xB38);
    previous = r_u32(actor_address + 0xB28);
    w_u32(actor_address + 0xB38, flags | 0x10000);
    if (!previous)
    {
        value = sub_800176AC(8);
        w_u32(actor_address + 0xB28, value);
    }
    if ((sint32)previous < 9 && !(previous & 1))
    {
        flags = r_u32(actor_address + 0xB38);
        w_u32(actor_address + 0xB38, flags | 0x40000);
    }
    if ((sint32)previous < 12)
    {
        value = r_u32(actor_address + 0xB28);
        frame = r_u32(actor_address + 0xC28);
        value += 1;
        w_u16(actor_address + 0xB48, frame);
        w_u32(actor_address + 0xB28, value);
        return 0;
    }
    return 1;
}

uint32 sub_800CF3B4(uint32 actor_address)
{
    sint32 state;
    uint32 value;

    FUNCTION_MARKER(0x800CF3B4, "s16c");
    state = r_s16(actor_address + 0xB26);
    if (state == 0)
    {
        value = sub_800CE95C(actor_address);
        if (!value)
        {
            return 0;
        }
        w_u16(actor_address + 0xB26, 2);
        value = 2;
    }
    else if (state == 2)
    {
        value = sub_800CE63C(actor_address, 250);
        if (!value)
        {
            return 0;
        }
    }
    else if (state == 3)
    {
        if (sub_800CDB7C(actor_address))
        {
            w_u16(actor_address + 0xB26, 2);
            sub_800CD018_s16c(actor_address);
            w_u32(actor_address + 0xB28, 0);
        }
        value = r_u32(actor_address + 0xB28) + 1;
        w_u32(actor_address + 0xB28, value);
        return 0;
    }
    else
    {
        return 0;
    }
    sub_800CD018_s16c(actor_address);
    w_u32(actor_address + 0xB28, 0);
    return 0;
}

uint32 sub_800CBD90(uint32 actor_address)
{
    uint32 hazard_address, hazard_data, position_address, predicate, result, flags;
    sint32 first_value, second_value, third_value;

    FUNCTION_MARKER(0x800CBD90, "s16c");
    if (!(r_u8(actor_address + 0xBA3) & 0x10))
    {
        return 5;
    }
    if (r_s16(actor_address + 0xB22) == 5)
    {
        return 5;
    }
    position_address = actor_address + 0x20;
    hazard_address = r_u32(actor_address + 0x4C);
    hazard_data = r_u32(hazard_address + 8);
    predicate = sub_800D3D08_s16c(hazard_data, position_address);
    if (!predicate)
    {
        return 0;
    }
    first_value = r_s16(actor_address + 0xB8C);
    second_value = r_s16(actor_address + 0xB8E);
    third_value = r_s16(actor_address + 0xB90);
    result = sub_800D39C0_s16c(hazard_data, position_address, first_value, second_value, third_value);
    if ((sint32)result < 0)
    {
        return result;
    }
    flags = r_u8(actor_address + 0xBA1) | 0x10;
    w_u8(actor_address + 0xBA1, flags);
    return flags;
}

uint32 sub_800CC220(uint32 actor_address)
{
    uint32 record_address, record_flags, mode, direction, angle, frame_flag, actor_flag, result;
    sint32 current, target;

    FUNCTION_MARKER(0x800CC220, "s16c");
    record_address = r_u32(actor_address + 0x900);
    record_flags = r_u16(record_address + 6);
    if (!(record_flags & 8))
    {
        return 0;
    }
    sub_80017310(xport_guest_ref(record_address + 0x34), xport_guest_ref(actor_address + 0x64), xport_guest_ref(actor_address + 0x64));
    record_flags = r_u16(record_address + 6);
    w_u16(record_address + 6, record_flags & 0xFFF7);
    mode = r_s16(actor_address + 0x8E0);
    mode -= 1;
    if (mode >= 2)
    {
        return 0;
    }
    direction = r_s16(record_address + 0x3A);
    angle = 0;
    if (direction)
    {
        frame_flag = r_u32(0x800ADA50) & 0x100;
        actor_flag = r_u8(actor_address + 0xB78) & 1;
        if ((frame_flag != 0) != (actor_flag != 0))
        {
            direction += 2;
        }
        angle = (direction << 10) & 0xFFF;
    }
    current = r_s16(actor_address + 0x56);
    target = r_s16(actor_address + 0x8E4);
    w_u16(actor_address + 0x6E, angle);
    result = sub_800278D0(current, target);
    w_u16(actor_address + 0x56, result);
    return result;
}

uint32 sub_800CBE38(uint32 actor_address)
{
    uint32 result;

    FUNCTION_MARKER(0x800CBE38, "s16c");
    w_u8(actor_address + 0xBA1, 0);
    sub_800CBA0C();
    if (r_u32(0x800E1838) == 1)
    {
        return 1;
    }
    result = sub_800CB988(actor_address);
    result = sub_800CBBCC_s16c(actor_address);
    return sub_800CBD90(actor_address);
}

static uint32 sub_800CF488(uint32 actor_address)
{
    uint32 predicate, frame, flags;

    FUNCTION_MARKER(0x800CF488, "s16c");
    if (r_s16(actor_address + 0xB24) == 3)
    {
        predicate = sub_800CDAA4(actor_address);
        if (predicate)
        {
            sub_800CCF1C(actor_address);
            frame = r_u32(actor_address + 0x9E8);
            w_u32(actor_address + 0xB34, frame);
            sub_800CD6B8(actor_address, frame);
            w_u32(actor_address + 0xB3C, 1);
        }
    }
    flags = r_u8(actor_address + 0xBA1);
    if (flags & 4)
    {
        return sub_800CD890(actor_address);
    }
    if (flags & 1)
    {
        return sub_800CD798(actor_address);
    }
    if (r_s32(actor_address + 0xB98) < 2)
    {
        return 1;
    }
    return sub_800CD6D4(actor_address);
}

uint32 sub_800D06B4(uint32 actor_address)
{
    uint32 flags, result;

    FUNCTION_MARKER(0x800D06B4, "s16c");
    if (sub_800CE334(actor_address))
    {
        w_u16(actor_address + 0xB22, 0xD);
        w_u16(actor_address + 0xB24, 0x22);
        w_u16(actor_address + 0xB26, 3);
        w_u32(actor_address + 0xB3C, 0);
        w_u32(actor_address + 0xB28, 0);
    }
    if (r_s32(actor_address + 0xB98) >= 2)
    {
        sub_800CD6D4(actor_address);
    }
    if (r_u8(actor_address + 0xBA1) & 2)
    {
        sub_800CDAB8(actor_address);
    }
    if (r_u8(actor_address + 0xBA1) & 1)
    {
        sub_800CD798(actor_address);
    }
    flags = r_u8(actor_address + 0xBA1);
    if (flags & 0x10)
    {
        result = sub_800CD8C0(actor_address);
        w_u32(actor_address + 0xB3C, 0);
        return result;
    }
    if (flags & 4)
    {
        result = sub_800CD890(actor_address);
        w_u32(actor_address + 0xB3C, 0);
        return result;
    }
    return 0;
}

void sub_800DDDF4(uint32 packet_address, sint32 packet_count)
{
    FUNCTION_MARKER(0x800DDDF4, "s16c");
    if (packet_count > 0)
    {
        do
        {
            sub_800E039C(packet_address);
            w_u8(packet_address + 4, 0x80);
            w_u8(packet_address + 5, 0x80);
            w_u8(packet_address + 6, 0x80);
            packet_count -= 1;
            packet_address += 0x28;
        } while (packet_count > 0);
    }
}

static uint32 sub_800C8B90(uint32 actor_address, sint32 state)
{
    uint32 predicate, record_address, result;

    FUNCTION_MARKER(0x800C8B90, "s16c");
    w_u16(actor_address + 0xB90, 0);
    if (state == 0)
    {
        w_u16(actor_address + 0x8E0, 0x15);
        sub_80036E78(actor_address + 0x9C, r_s16(0x800C5A62), 0, 4);
    }
    predicate = sub_800C743C(actor_address);
    if (predicate)
    {
        return predicate;
    }
    record_address = r_u32(actor_address + 0x900);
    w_u16(record_address, r_u16(record_address) | 0x9F);
    result = r_s16(actor_address + 0xB6);
    if (result == 0)
    {
        return result;
    }
    w_u32(actor_address + 0x8FC, 1);
    w_u32(actor_address + 0x8EC, 0x800C7CF4);
    w_u32(actor_address + 0x8F4, 0);
    w_u16(actor_address + 0x70, 0);
    w_u16(actor_address + 0x6C, 0);
    return sub_800371C4(actor_address + 0x9C, 0);
}

uint32 sub_800C9760(uint32 actor_address, sint32 state)
{
    uint32 flags, result;
    sint32 motion;

    FUNCTION_MARKER(0x800C9760, "s16c");
    flags = r_u32(actor_address + 0xB70);
    w_u16(actor_address + 0x8E6, 0);
    w_u32(actor_address + 0xB70, flags | 8);
    if (state == 0)
    {
        if (r_s32(actor_address + 0x8DC) < 3)
        {
            if (r_s16(actor_address + 0xB5A) < 0x5A)
            {
                w_u16(actor_address + 0x8E0, 0x2A);
                motion = r_s16(0x800C5A8C);
            }
            else
            {
                w_u16(actor_address + 0x8E0, 0x2C);
                motion = r_s16(0x800C5A90);
            }
        }
        else if (r_s16(actor_address + 0xB5A) < 0x5A)
        {
            w_u16(actor_address + 0x8E0, 0x2B);
            motion = r_s16(0x800C5A8E);
        }
        else
        {
            w_u16(actor_address + 0x8E0, 0x2D);
            motion = r_s16(0x800C5A92);
        }
        sub_80036E78(actor_address + 0x9C, motion, 0, 4);
    }
    result = r_s16(actor_address + 0xB6);
    if (result == 0)
    {
        return result;
    }
    w_u32(actor_address + 0x8EC, 0x800C7CF4);
    w_u32(actor_address + 0x8F4, 0);
    w_u16(actor_address + 0x70, 0);
    w_u16(actor_address + 0x6C, 0);
    return sub_800371C4(actor_address + 0x9C, 0);
}

uint32 sub_800DE60C(uint32 actor_address, uint32 owner_value, uint32 source_value, uint32 side_length, uint32 mode)
{
    uint32 square, scaled, block_address, packet_address;
    sint32 packet_count;

    FUNCTION_MARKER(0x800DE60C, "s16c");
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
    sub_800DDDF4(packet_address, packet_count);
    block_address = r_u32(actor_address + 0x48);
    packet_address = r_u32(block_address + 0x3C);
    sub_800DDDF4(packet_address, packet_count);
    return 0;
}

uint32 sub_800DE6D8(uint32 owner_value, uint32 source_value, uint32 side_length, uint32 mode)
{
    uint32 actor_address, result;

    FUNCTION_MARKER(0x800DE6D8, "s16c");
    actor_address = actor_new(3, 0x6C);
    if (actor_address == 0)
    {
        return actor_address;
    }
    actor_set_named(actor_address, 0x800DE1E0, 0x800DE5DC, 0x800E16DC);
    result = sub_800DE60C(actor_address, owner_value, source_value, side_length, mode);
    if ((sint32)result < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x60, 1);
    result = string_code(0x800E16E8);
    w_u32(actor_address + 0x20, result);
    return actor_address;
}

static uint32 sub_800DBDA4(uint32 first_word, uint32 second_word, uint32 third_word, uint32 fourth_word, uint32 fifth_word, uint32 sixth_word)
{
    uint32 actor_address, result;

    FUNCTION_MARKER(0x800DBDA4, "s16c");
    actor_address = actor_new(3, 0x70);
    if (actor_address == 0)
    {
        return actor_address;
    }
    actor_set_named(actor_address, 0x800DB4E8, 0x800DB7DC, 0x800E16A4);
    result = sub_800DBAC8_s16c(actor_address, first_word, second_word, third_word, fourth_word, fifth_word, sixth_word);
    if ((sint32)result < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800C93E8(uint32 actor_address, sint32 state)
{
    uint32 flags, predicate, record_address, result;

    FUNCTION_MARKER(0x800C93E8, "s16c");
    flags = r_u32(actor_address + 0xB70);
    w_u16(actor_address + 0x8E6, 0);
    w_u16(actor_address + 0xB90, 0);
    w_u32(actor_address + 0xB70, flags | 8);
    if (state == 0)
    {
        w_u16(actor_address + 0x8E0, 0x20);
        sub_80036E78(actor_address + 0x9C, r_s16(0x800C5A78), 0, 4);
    }
    predicate = sub_800C743C(actor_address);
    if (predicate)
    {
        return predicate;
    }
    if (state == 10)
    {
        w_u32(actor_address + 0x8DC, 1);
        w_u16(actor_address + 0x8E0, 0x25);
        sub_80036E78(actor_address + 0x9C, r_s16(0x800C5A82), 0, 4);
    }
    else
    {
        record_address = r_u32(actor_address + 0x900);
        w_u16(record_address, r_u16(record_address) | 0x9F);
    }
    if (state == 0x22)
    {
        sub_8003472C(actor_address + 0x20, 0x51);
    }
    if (state == 0x38)
    {
        sub_8003472C(actor_address + 0x20, 0x33);
    }
    if (state < 0x3C)
    {
        return 1;
    }
    result = r_s16(actor_address + 0xB6);
    if (result == 0)
    {
        return result;
    }
    w_u32(actor_address + 0x8EC, 0x800C9530);
    w_u32(actor_address + 0x8F4, 0);
    w_u16(actor_address + 0x70, 0);
    w_u16(actor_address + 0x6C, 0);
    return sub_800371C4(actor_address + 0x9C, 0);
}

uint32 sub_800C6A34(uint32 actor_address)
{
    uint32 index, value, input_address, slot;
    sint32 count, direction;

    FUNCTION_MARKER(0x800C6A34, "s16c");
    for (index = 0; index < 8; index += 1)
    {
        value = r_u16(0x800C5A28 + index * 2);
        w_u32(actor_address + 0xBB0 + index * 4, value);
    }
    input_address = gcl_get_option(0x74);
    if (input_address)
    {
        count = (sint32)sub_800C69D8(input_address, actor_address + 0xBB4);
        if (count >= 5)
        {
            preserve_result(0xC00);
            return 0xFFFFFFFF;
        }
    }
    direction = 0xC00;
    slot = 6;
    do
    {
        w_u16(actor_address + 0xBD0 + slot, direction);
        direction -= 0x400;
        slot -= 2;
    } while (direction >= 0);
    input_address = gcl_get_option(0x69);
    if (input_address == 0)
    {
        return 0;
    }
    count = (sint32)sub_800C697C(input_address, actor_address + 0xBD0);
    if (count < 5)
    {
        return 0;
    }
    preserve_result(0);
    return 0xFFFFFFFF;
}

uint32 sub_800CD57C(uint32 actor_address)
{
    uint32 substate;

    FUNCTION_MARKER(0x800CD57C, "s16c");
    if (r_u8(actor_address + 0xB7C) == 0xFF)
    {
        sub_800CD270(actor_address);
        w_u16(actor_address + 0xB20, 1);
        if (r_u32(0x800E1860) == 1)
        {
            w_u16(actor_address + 0xB22, 8);
            substate = 0x12;
        }
        else
        {
            w_u16(actor_address + 0xB22, 10);
            substate = 0x1D;
        }
    }
    else
    {
        sub_800CD56C(actor_address);
        w_u16(actor_address + 0xB20, 1);
        w_u16(actor_address + 0xB22, 10);
        substate = 0x1C;
    }
    w_u16(actor_address + 0xB24, substate);
    w_u32(actor_address + 0xB28, 0);
    w_u32(actor_address + 0xB3C, 1);
    return 1;
}

uint32 sub_800CD8FC(uint32 actor_address)
{
    uint32 hazard_address, hazard_data, zone, prior_zone;
    sint32 distance;

    FUNCTION_MARKER(0x800CD8FC, "s16c");
    hazard_address = r_u32(actor_address + 0x4C);
    hazard_data = r_u32(hazard_address + 8);
    zone = sub_8005E6E8(hazard_data, xport_guest_ref(actor_address + 0x20), 0xFFFFFFFF);
    prior_zone = r_u8(actor_address + 0xBF4);
    w_u32(actor_address + 0xC04, zone);
    distance = (sint32)sub_8005ED5C(hazard_data, zone & 0xFF, prior_zone);
    if (distance < 200)
    {
        w_u32(actor_address + 0xB3C, 0);
    }
    else
    {
        w_u32(actor_address + 0xB3C, 1);
    }
    return 1;
}

uint32 sub_800C8290(uint32 actor_address, sint32 state)
{
    uint32 record_address, record_flags, value, predicate, angle, height;

    FUNCTION_MARKER(0x800C8290, "s16c");
    record_address = r_u32(actor_address + 0x900);
    record_flags = r_u16(record_address);
    value = r_u32(0x800E1814);
    w_u16(record_address, record_flags | 0x9F);
    w_u16(actor_address + 0xB90, value);
    if (state == 0)
    {
        w_u16(actor_address + 0x8E0, 0xD);
        sub_80036E78(actor_address + 0x9C, r_s16(0x800C5A52), 0, 4);
    }
    predicate = sub_800C743C(actor_address);
    if (predicate)
    {
        return predicate;
    }
    if (!(r_u32(actor_address + 0xB38) & 0x2000000))
    {
        w_u32(actor_address + 0x8EC, 0x800C7CF4);
        w_u32(actor_address + 0x8F4, 0);
        w_u16(actor_address + 0x70, 0);
        w_u16(actor_address + 0x6C, 0);
        return sub_800371C4(actor_address + 0x9C, 0);
    }
    angle = r_u16(actor_address + 0xB48);
    height = r_u16(actor_address + 0x2A);
    w_u16(actor_address + 0x64, 0);
    w_u16(actor_address + 0x68, 0);
    w_u16(actor_address + 0x6E, angle);
    w_u16(actor_address + 0xB8C, height);
    return angle;
}

uint32 sub_800CD4DC(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CD4DC, "s16c");
    if (r_u8(actor_address + 0xB7C) == 0xFF)
    {
        w_u16(actor_address + 0xB20, 1);
        w_u16(actor_address + 0xB22, 8);
        w_u16(actor_address + 0xB24, 0x13);
    }
    else
    {
        w_u16(actor_address + 0xB20, 1);
        w_u16(actor_address + 0xB22, 10);
        w_u16(actor_address + 0xB24, 0x1C);
        sub_800CD56C(actor_address);
    }
    w_u32(actor_address + 0xB28, 0);
    w_u32(actor_address + 0xB3C, 1);
    return 1;
}

uint32 sub_800CF328(uint32 actor_address)
{
    sint32 substate;
    uint32 counter;

    FUNCTION_MARKER(0x800CF328, "s16c");
    substate = r_s16(actor_address + 0xB26);
    if (substate == 1)
    {
        if (sub_800CE334(actor_address))
        {
            w_u16(actor_address + 0xB26, 3);
            w_u32(actor_address + 0xB28, 0);
        }
    }
    else if (substate == 3)
    {
        if (sub_800CDB7C(actor_address))
        {
            w_u16(actor_address + 0xB26, 1);
            w_u32(actor_address + 0xB28, 0);
            sub_800CCD44_s16c(actor_address);
        }
        counter = r_u32(actor_address + 0xB28);
        w_u32(actor_address + 0xB28, counter + 1);
    }
    return 0;
}

static uint32 sub_800CA590(uint32 actor_address, sint32 state)
{
    uint32 result, resource_address;

    FUNCTION_MARKER(0x800CA590, "s16c");
    if (state == 0)
    {
        w_u16(actor_address + 0x8E2, 10);
        sub_80036ED8(actor_address + 0x9C, r_s16(0x800C5A4C), 0, 4, 0x3FE);
    }
    if (!(r_u32(actor_address + 0xB38) & 2))
    {
        w_u16(actor_address + 0x8E2, 0);
        result = sub_80036ED8(actor_address + 0x9C, r_s16(0x800C5A38), 0, 4, 0);
        resource_address = r_u32(actor_address + 0xB68);
        w_u32(actor_address + 0x8F0, 0);
        w_u32(actor_address + 0x8F8, 0);
        w_u16(actor_address + 0x8E2, 0);
        w_u16(actor_address + 0x70, 0);
        w_u16(actor_address + 0x6C, 0);
        if (resource_address)
        {
            result = sub_8001543C(resource_address);
            w_u32(actor_address + 0xB68, 0);
        }
        return result;
    }
    if (state < 4)
    {
        result = r_u16(actor_address + 0x2A) + ((uint32)state << 8);
    }
    else
    {
        result = r_u16(actor_address + 0x2A) + 0x400;
    }
    result &= 0xFFF;
    w_u16(actor_address + 0xB8C, result);
    return result;
}

static uint32 sub_800D0898(uint32 actor_address)
{
    sint32 substate;
    uint32 flags;

    FUNCTION_MARKER(0x800D0898, "s16c");
    substate = r_s16(actor_address + 0xB24);
    if (substate == 0x20)
    {
        sub_800CDC98(actor_address);
    }
    else if (substate == 0x21)
    {
        sub_800CF328(actor_address);
    }
    else if (substate == 0x22)
    {
        sub_800CF3B4(actor_address);
    }
    if (r_s32(actor_address + 0xB98) >= 2)
    {
        sub_800CD6D4(actor_address);
    }
    flags = r_u8(actor_address + 0xBA1);
    if (flags & 2)
    {
        return sub_800CDAB8(actor_address);
    }
    if (flags & 1)
    {
        return sub_800CD798(actor_address);
    }
    if (flags & 0x10)
    {
        return sub_800CD8C0(actor_address);
    }
    if (flags & 4)
    {
        return sub_800CD890(actor_address);
    }
    return 0;
}

uint32 sub_800C85F4(uint32 actor_address, sint32 state)
{
    uint32 record_address, record_flags, value, flags, callback_address, reset_motion, angle, height;
    sint32 motion;

    FUNCTION_MARKER(0x800C85F4, "s16c");
    record_address = r_u32(actor_address + 0x900);
    record_flags = r_u16(record_address);
    value = r_u32(0x800E1814);
    w_u16(record_address, record_flags | 0x9F);
    flags = r_u32(actor_address + 0xB38);
    w_u16(actor_address + 0xB90, value);
    if (state == 0)
    {
        if (flags & 0x10000)
        {
            w_u16(actor_address + 0x8E0, 3);
            motion = r_s16(0x800C5A3E);
        }
        else
        {
            w_u16(actor_address + 0x8E0, 5);
            motion = r_s16(0x800C5A42);
        }
        sub_80036E78(actor_address + 0x9C, motion, 0, 4);
        sub_800371C4(actor_address + 0x9C, actor_address + 0x724);
    }
    sub_800C7894(actor_address);
    if (sub_800C743C(actor_address))
    {
        return 0x30000;
    }
    reset_motion = 0;
    if (!(flags & 0x30000))
    {
        callback_address = 0x800C7CF4;
        reset_motion = 1;
    }
    else if (flags & 0x40000)
    {
        callback_address = 0x800C8784;
    }
    else if (flags & 0x80000)
    {
        callback_address = 0x800C8850;
    }
    else if (flags & 0x100000)
    {
        callback_address = 0x800C8858;
        reset_motion = 1;
    }
    else if (flags & 0x200000)
    {
        callback_address = 0x800C8AA8;
    }
    else
    {
        angle = r_u32(actor_address + 0xC28);
        height = r_u16(actor_address + 0x2A);
        w_u16(actor_address + 0x64, 0);
        w_u16(actor_address + 0x68, 0);
        w_u16(actor_address + 0x6E, angle);
        w_u16(actor_address + 0xB8C, height);
        return angle;
    }
    w_u32(actor_address + 0x8EC, callback_address);
    w_u32(actor_address + 0x8F4, 0);
    w_u16(actor_address + 0x70, 0);
    w_u16(actor_address + 0x6C, 0);
    if (reset_motion)
    {
        return sub_800371C4(actor_address + 0x9C, 0);
    }
    return callback_address;
}

uint32 sub_800C6B10(uint32 actor_address)
{
    uint32 input_address;
    sint32 count;

    FUNCTION_MARKER(0x800C6B10, "s16c");
    w_u8(actor_address + 0xC34, 0);
    input_address = gcl_get_option(0x6A);
    if (input_address == 0)
    {
        return 0;
    }
    count = (sint32)sub_800C6920(input_address, actor_address + 0xC35);
    if (count >= 8)
    {
        preserve_result(0);
        return 0xFFFFFFFF;
    }
    w_u8(actor_address + 0xC34, count);
    return 0;
}

uint32 sub_800C81B0(uint32 actor_address, sint32 state)
{
    uint32 record_address, record_flags, value, predicate, angle, height;

    FUNCTION_MARKER(0x800C81B0, "s16c");
    record_address = r_u32(actor_address + 0x900);
    record_flags = r_u16(record_address);
    value = r_u32(0x800E1814);
    w_u16(record_address, record_flags | 0x9F);
    w_u16(actor_address + 0xB90, value);
    if (state == 0)
    {
        w_u16(actor_address + 0x8E0, 0x10);
        sub_80036E78(actor_address + 0x9C, r_s16(0x800C5A58), 0, 4);
    }
    predicate = sub_800C743C(actor_address);
    if (predicate)
    {
        return predicate;
    }
    if (r_s16(actor_address + 0xB6) == 0 && (r_u32(actor_address + 0xB38) & 0x20))
    {
        angle = r_u32(actor_address + 0xC28);
        height = r_u16(actor_address + 0x2A);
        w_u16(actor_address + 0x64, 0);
        w_u16(actor_address + 0x68, 0);
        w_u16(actor_address + 0x6E, angle);
        w_u16(actor_address + 0xB8C, height);
        return angle;
    }
    w_u32(actor_address + 0x8EC, 0x800C7CF4);
    w_u32(actor_address + 0x8F4, 0);
    w_u16(actor_address + 0x70, 0);
    w_u16(actor_address + 0x6C, 0);
    return sub_800371C4(actor_address + 0x9C, 0);
}

uint32 sub_800CD620(uint32 actor_address)
{
    uint32 sentinel, substate;

    FUNCTION_MARKER(0x800CD620, "s16c");
    sentinel = r_u8(actor_address + 0xB7C);
    w_u16(actor_address + 0xB20, 1);
    w_u16(actor_address + 0xB22, 10);
    substate = 0x1D;
    if (sentinel != 0xFF)
    {
        sub_800CD56C(actor_address);
        substate = 0x1C;
    }
    w_u16(actor_address + 0xB24, substate);
    w_u32(actor_address + 0xB28, 0);
    w_u32(actor_address + 0xB3C, 1);
    return 1;
}

uint32 sub_800C8784(uint32 actor_address, sint32 state)
{
    uint32 record_address, record_flags, value, angle, predicate;

    FUNCTION_MARKER(0x800C8784, "s16c");
    record_address = r_u32(actor_address + 0x900);
    record_flags = r_u16(record_address);
    value = r_u32(0x800E1814);
    w_u16(record_address, record_flags | 0x9F);
    w_u16(actor_address + 0xB90, value);
    if (state == 0)
    {
        w_u16(actor_address + 0x8E0, 4);
        sub_80036E78(actor_address + 0x9C, r_s16(0x800C5A40), 0, 0);
        sub_800CB87C(actor_address, 3);
        sub_800371C4(actor_address + 0x9C, actor_address + 0x724);
    }
    sub_800C7894(actor_address);
    angle = r_u32(actor_address + 0xC28);
    w_u16(actor_address + 0x6E, angle);
    predicate = sub_800C743C(actor_address);
    if (predicate)
    {
        return predicate;
    }
    w_u32(actor_address + 0x8EC, 0x800C85F4);
    w_u32(actor_address + 0x8F4, 0);
    w_u16(actor_address + 0x70, 0);
    w_u16(actor_address + 0x6C, 0);
    w_u16(actor_address + 0x64, 0);
    w_u16(actor_address + 0x68, 0);
    return 0x800C85F4;
}

uint32 sub_800CD798(uint32 actor_address)
{
    sint32 mode;
    uint32 flags, result;

    FUNCTION_MARKER(0x800CD798, "s16c");
    mode = r_s32(0x800AE1A4);
    if (mode == 5)
    {
        w_u16(actor_address + 0xB22, 1);
        result = 8;
        w_u16(actor_address + 0xB24, result);
    }
    else if (mode == 200)
    {
        sub_800CCDCC(actor_address);
        sub_800D0F00();
        flags = r_u32(actor_address + 0xB70);
        w_u16(actor_address + 0xB22, 1);
        result = (flags & 0x10) ? 0xF : 6;
        w_u16(actor_address + 0xB24, result);
    }
    else if (mode == 0xFF)
    {
        sub_800CCDCC(actor_address);
        sub_800D0F00();
        w_u16(actor_address + 0xB22, 7);
        result = 0x10;
        w_u16(actor_address + 0xB24, result);
    }
    else
    {
        sub_800CCDCC(actor_address);
        flags = r_u32(actor_address + 0xB70);
        w_u16(actor_address + 0xB22, 1);
        result = (flags & 0x10) ? 0xE : 5;
        w_u16(actor_address + 0xB24, result);
        w_u8(actor_address + 0xB9C, 0);
    }
    w_u32(actor_address + 0xB28, 0);
    return result;
}

static uint32 sub_800C617C(uint32 actor_address)
{
    uint32 object_address, selection_address, previous_state, flags, output_address, hazard_address, mask, visible;

    FUNCTION_MARKER(0x800C617C, "s16c");
    if (r_s16(actor_address + 0x9E4) == 0)
    {
        object_address = r_u32(actor_address + 0x9C);
        flags = r_u32(object_address + 0x28);
        w_u32(object_address + 0x28, flags | 0x80);
        object_address = r_u32(actor_address + 0x7A4);
        flags = r_u32(object_address + 0x28);
        w_u32(object_address + 0x28, flags | 0x80);
        output_address = r_u32(actor_address + 0xAF4);
        w_u32(output_address, 0);
        output_address = r_u32(actor_address + 0xAFC);
        w_u32(output_address, 0);
        return output_address;
    }
    if (r_s8(actor_address + 0xB7B) == 1)
    {
        if ((r_u32(0x800ADB44) & 0x50) || r_s16(0x800B9F7A) != 0)
        {
            previous_state = r_u32(actor_address + 0x180);
            if (previous_state != 1)
            {
                object_address = r_u32(actor_address + 0x9C);
                selection_address = r_u32(actor_address + 0x188);
                w_u32(actor_address + 0x180, 1);
                sub_800C6468(object_address, selection_address, previous_state);
            }
        }
        else
        {
            previous_state = r_u32(actor_address + 0x180);
            if (previous_state != 0)
            {
                object_address = r_u32(actor_address + 0x9C);
                selection_address = r_u32(actor_address + 0x184);
                w_u32(actor_address + 0x180, 0);
                sub_800C6468(object_address, selection_address, previous_state);
            }
        }
    }
    object_address = r_u32(actor_address + 0x9C);
    flags = r_u32(object_address + 0x28);
    w_u32(object_address + 0x28, flags & 0xFFFFFF7F);
    object_address = r_u32(actor_address + 0x7A4);
    flags = r_u32(object_address + 0x28);
    w_u32(object_address + 0x28, flags & 0xFFFFFF7F);
    output_address = r_u32(actor_address + 0xAF4);
    w_u32(output_address, 1);
    hazard_address = r_u32(actor_address + 0x4C);
    mask = r_u32(0x800AE18C);
    flags = r_u32(hazard_address);
    visible = (flags & mask) != 0;
    output_address = r_u32(actor_address + 0xAFC);
    w_u32(output_address, visible);
    return output_address;
}

static uint32 sub_800CDD00_s16c(uint32 actor_address)
{
    uint32 resource_address, data_address, table_address, descriptor_address, selector;
    uint32 source_address, source_tail, destination_address, index, value, zone;
    uint32 address, left_address, lane, left_word, right_word, mask, first_word, second_word;
    sint32 count, limit;

    FUNCTION_MARKER(0x800CDD00, "s16c");
    resource_address = sub_80033364(r_u32(actor_address + 0xBEC));
    data_address = r_u32(resource_address + 8);
    table_address = r_u32(data_address);
    selector = (uint32)r_s8(actor_address + 0xB7D);
    table_address = r_u32(table_address + 0x18);
    descriptor_address = table_address + (selector << 3);
    count = r_s16(descriptor_address);
    w_u32(actor_address + 0x9E8, count);
    if (count <= 0)
    {
        return 0xFFFFFFFF;
    }
    source_address = r_u32(descriptor_address + 4);
    source_tail = source_address + 6;
    destination_address = actor_address;
    index = 0;
    do
    {
        value = r_u16(source_address);
        w_u16(destination_address + 0x9EC, value);
        value = r_u16(source_tail - 2);
        source_address += 8;
        w_u16(destination_address + 0x9EE, value);
        value = r_u16(source_tail - 4);
        index += 1;
        w_u16(destination_address + 0x9F0, value);
        value = r_u16(source_tail);
        source_tail += 8;
        w_u16(destination_address + 0x9F2, value);
        limit = r_s32(actor_address + 0x9E8);
        destination_address += 8;
    } while ((sint32)index < limit);
    address = actor_address + 0x9EC;
    left_address = address + 3;
    lane = left_address & 3;
    left_word = r_masked_u32(left_address & 0xFFFFFFFC, (1 << (lane + 1)) - 1);
    left_word <<= (3 - lane) * 8;
    lane = address & 3;
    right_word = r_masked_u32(address & 0xFFFFFFFC, (0xF << lane) & 0xF);
    mask = 0xFFFFFFFF >> (lane * 8);
    first_word = (left_word & ~mask) | (right_word >> (lane * 8));
    address = actor_address + 0x9F0;
    left_address = address + 3;
    lane = left_address & 3;
    left_word = r_masked_u32(left_address & 0xFFFFFFFC, (1 << (lane + 1)) - 1);
    left_word <<= (3 - lane) * 8;
    lane = address & 3;
    right_word = r_masked_u32(address & 0xFFFFFFFC, (0xF << lane) & 0xF);
    mask = 0xFFFFFFFF >> (lane * 8);
    second_word = (left_word & ~mask) | (right_word >> (lane * 8));
    address = actor_address + 0xBD8;
    left_address = address + 3;
    lane = left_address & 3;
    w_masked_u32(left_address & 0xFFFFFFFC, first_word >> ((3 - lane) * 8), (1 << (lane + 1)) - 1);
    lane = address & 3;
    w_masked_u32(address & 0xFFFFFFFC, first_word << (lane * 8), (0xF << lane) & 0xF);
    address = actor_address + 0xBDC;
    left_address = address + 3;
    lane = left_address & 3;
    w_masked_u32(left_address & 0xFFFFFFFC, second_word >> ((3 - lane) * 8), (1 << (lane + 1)) - 1);
    lane = address & 3;
    w_masked_u32(address & 0xFFFFFFFC, second_word << (lane * 8), (0xF << lane) & 0xF);
    data_address = r_u32(resource_address + 8);
    zone = sub_8005E6E8(data_address, xport_guest_ref(actor_address + 0xBD8), 0xFFFFFFFF);
    w_u32(actor_address + 0xBE8, zone);
    return 0;
}

static uint32 sub_800D040C(uint32 actor_address)
{
    sint32 substate, current_distance, base_distance;
    uint32 phase_result;

    FUNCTION_MARKER(0x800D040C, "s16c");
    substate = r_s16(actor_address + 0xB24);
    if (substate == 0x12)
    {
        sub_800CCD44_s16c(actor_address);
        if (sub_800CE3A8(actor_address))
        {
            w_u16(actor_address + 0xB24, 0x13);
            w_u32(actor_address + 0xB28, 0);
        }
    }
    else if (substate == 0x13)
    {
        sub_800CCD44_s16c(actor_address);
        if (sub_800CE334(actor_address))
        {
            w_u16(actor_address + 0xB24, 0x14);
            w_u32(actor_address + 0xB28, 0);
        }
    }
    else if (substate == 0x14)
    {
        phase_result = sub_800CEEA0(actor_address);
        if ((sint32)phase_result < 0)
        {
            w_u16(actor_address + 0xB24, 0x13);
            w_u32(actor_address + 0xB28, 0);
        }
        else if ((sint32)phase_result > 0)
        {
            sub_800CD760(actor_address);
        }
    }
    current_distance = r_s32(actor_address + 0xC24);
    base_distance = r_s32(actor_address + 0xBFC);
    if (current_distance < base_distance)
    {
        if (base_distance < 4000 && r_s16(actor_address + 0xB92) != 2)
        {
            return sub_800D0E9C();
        }
        sub_800CD760(actor_address);
    }
    if (r_s16(actor_address + 0xB92) == 2)
    {
        w_u32(actor_address + 0xB98, 0xFF);
    }
    return sub_800D0E9C();
}

uint32 sub_800CD6BC(uint32 actor_address)
{
    uint32 result, sentinel, hazard_address, hazard_data, predicate, can_move;

    FUNCTION_MARKER(0x800CD6BC, "s16c");
    w_u32(0x800E1860, 0);
    if (r_u32(actor_address + 0xB70) & 4)
    {
        w_u16(actor_address + 0xB20, 2);
        result = sub_800CD890(actor_address);
        w_u32(actor_address + 0xB3C, 0);
        return result;
    }
    sentinel = r_u8(actor_address + 0xB7C);
    if (sentinel == 0xFF)
    {
        can_move = r_s32(actor_address + 0xBFC) < 30000;
    }
    else
    {
        hazard_address = r_u32(actor_address + 0x4C);
        hazard_data = r_u32(hazard_address + 8);
        predicate = sub_8005F178(hazard_data, actor_address + 0x20);
        can_move = predicate == 0;
        if (can_move)
        {
            sub_800CD56C(actor_address);
        }
    }
    w_u16(actor_address + 0xB20, 2);
    if (can_move)
    {
        w_u16(actor_address + 0xB22, 0xB);
        w_u32(actor_address + 0xB3C, 1);
        result = 1;
    }
    else
    {
        w_u16(actor_address + 0xB22, 0xD);
        w_u16(actor_address + 0xB24, 0x22);
        w_u16(actor_address + 0xB26, 3);
        w_u32(actor_address + 0xB3C, 0);
        result = 3;
    }
    w_u32(actor_address + 0xB28, 0);
    return result;
}

uint32 sub_800D00F4(uint32 actor_address)
{
    sint32 substate;
    uint32 predicate, selection;

    FUNCTION_MARKER(0x800D00F4, "s16c");
    substate = r_s16(actor_address + 0xB24);
    if (substate == 0xE)
    {
        predicate = sub_800CE0B0(actor_address);
        if (predicate == 0)
        {
            return predicate;
        }
        sub_800CD760(actor_address);
        selection = r_u32(0x800E1838) ? 0xF6 : 0xF0;
        w_u16(actor_address + 0xB4A, selection);
        w_u32(actor_address + 0xB98, 0xFF);
        return sub_800D0E9C();
    }
    if (substate == 0x10)
    {
        predicate = sub_800CE148(actor_address);
        if (predicate == 0)
        {
            return predicate;
        }
        if (r_s16(0x800E19A0) < 2)
        {
            sub_800CD620(actor_address);
        }
        else
        {
            sub_800D0E9C();
            sub_800CD57C(actor_address);
        }
        w_u32(actor_address + 0xB98, 0xFF);
        return 0xFF;
    }
    if (substate == 0x11)
    {
        sub_800D0E9C();
        sub_800CD4DC(actor_address);
        w_u16(actor_address + 0xB4A, 0xF6);
        w_u32(actor_address + 0xB98, 0xFF);
        return 0xFF;
    }
    return substate < 0x11 ? 0xE : 0x11;
}
