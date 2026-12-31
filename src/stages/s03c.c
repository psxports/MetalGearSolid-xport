#include "s03c.h"
#include "../batch.h"
#include <stdlib.h>
#include <string.h>

uint32 sub_800D810C(uint32 option)
{
    FUNCTION_MARKER(0x800D810C, "s03c");
    return gcl_option_integer_or(option & 0xFF, 0);
}

uint32 sub_800D8130(uint32 option, uint32 default_value)
{
    uint32 parameter_address;

    FUNCTION_MARKER(0x800D8130, "s03c");
    parameter_address = gcl_get_option(option & 0xFF);
    if (parameter_address)
        return gcl_parameter_to_int(parameter_address) & 0xFFFF;
    return default_value & 0xFFFF;
}

uint32 sub_800D8178(uint32 option)
{
    FUNCTION_MARKER(0x800D8178, "s03c");
    return sub_800D8130(option & 0xFF, 0) & 0xFFFF;
}

uint32 sub_800D819C(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address)
{
    uint32 parameter_address;

    FUNCTION_MARKER(0x800D819C, "s03c");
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

uint32 sub_800D821C(uint32 option, uint32 vector_address)
{
    FUNCTION_MARKER(0x800D821C, "s03c");
    return sub_800D819C(option & 0xFF, 0, 0, 0, vector_address);
}

uint32 sub_800D824C(uint32 message_id, uint32 candidate_count, uint32 codes_address)
{
    uint32 message_storage;
    uint32 message_address;
    uint32 remaining;
    uint32 code;
    uint32 index;
    uint32 result;

    FUNCTION_MARKER(0x800D824C, "s03c");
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
                w_u32(0x800DB044, r_u16(message_address + 6));
            }
        }
        --remaining;
        message_address += 20;
    }
    return result;
}

uint32 sub_800D82FC(void)
{
    FUNCTION_MARKER(0x800D82FC, "s03c");
    return r_u32(0x800DB044);
}

uint32 sub_800D833C(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address)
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

    FUNCTION_MARKER(0x800D833C, "s03c");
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

uint32 sub_800D85FC(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result)
{
    uint32 entry_address;
    uint32 index;
    uint32 resource_address;
    uint32 result;

    FUNCTION_MARKER(0x800D85FC, "s03c");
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

sint32 sub_800D8C10(uint32 actor_address, uint32 flags, uint32 duration)
{
    uint32 packets_address;
    uint32 draw_mode;
    uint32 first_word;
    uint32 second_word;
    uint32 third_word;
    uint32 fourth_word;
    uint32 brightness;

    FUNCTION_MARKER(0x800D8C10, "s03c");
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

uint32 sub_800D8984(uint32 actor_address)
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

    FUNCTION_MARKER(0x800D8984, "s03c");
    if (r_u32(0x800AE0A8) == 0)
    {
        message = sub_800D824C(r_u16(actor_address + 0x20), 2, 0x800C5C30);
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

uint32 sub_800D8D3C(uint32 flags, uint32 duration)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D8D3C, "s03c");
    actor_address = actor_new(3, 60);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800D8984, 0x800D8BE0, 0x800DAF90);
    if (sub_800D8C10(actor_address, flags, duration) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, 0x62FE);
    return actor_address;
}

uint32 sub_800D8DDC(uint32 message_id)
{
    uint32 actor_address;
    uint32 flags;
    uint32 duration;

    FUNCTION_MARKER(0x800D8DDC, "s03c");
    actor_address = actor_new(3, 60);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800D8984, 0x800D8BE0, 0x800DAF90);
    flags = sub_800D810C(109);
    duration = sub_800D810C(115);
    if (sub_800D8C10(actor_address, flags, duration) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, message_id);
    return actor_address;
}

sint32 sub_800D9258(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 packets_address;
    uint32 source_address;
    uint32 destination_address;
    uint32 first_word, second_word, third_word, fourth_word;
    uint32 color;

    FUNCTION_MARKER(0x800D9258, "s03c");
    packets_address = allocate_heap2_block(224);
    w_u32(actor_address + 0x30, packets_address);
    if (packets_address == 0)
        report_assertion(0x800DAF9C, 195);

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

uint32 sub_800D9524(uint32 time_value, uint32 enable_value)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D9524, "s03c");
    actor_address = actor_new(3, 84);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800D8E88, 0x800D9228, 0x800DAF9C);
    if (sub_800D9258(actor_address, time_value, enable_value) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, 0x7A05);
    return actor_address;
}

uint32 sub_800D95D0(uint32 message_id)
{
    uint32 actor_address;
    uint32 time_value;
    uint32 enable_value;

    FUNCTION_MARKER(0x800D95D0, "s03c");
    actor_address = actor_new(3, 84);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800D8E88, 0x800D9228, 0x800DAF9C);
    time_value = sub_800D810C(116);
    enable_value = sub_800D810C(101);
    if (sub_800D9258(actor_address, time_value, enable_value) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, message_id);
    return actor_address;
}

uint32 sub_800D8E88(uint32 actor_address)
{
    uint32 message, state, ordering_address, frame, packets_address;
    uint32 field_address, threshold, progress, product, divisor, brightness;
    uint32 colors[2];
    uint32 index, packet_address, packet_tag, head, linked, color, frame_offset;
    uint32 result, remaining;

    FUNCTION_MARKER(0x800D8E88, "s03c");
    if (r_u32(0x800AE0A8) == 0)
    {
        message = sub_800D824C(r_u16(actor_address + 0x20), 2, 0x800C5C34);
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

uint32 sub_800D20E8(uint32 unused_parameter, uint32 vector_address)
{
    uint32 count;
    uint32 parameter_address;

    FUNCTION_MARKER(0x800D20E8, "s03c");
    count = 0;
    while ((parameter_address = gcl_next_parameter()) != 0)
    {
        gcl_parameter_to_vector(parameter_address, vector_address);
        vector_address += 8;
        ++count;
    }
    return count;
}

uint32 sub_800D2CA4(uint32 unused_parameter, uint32 vector_address)
{
    uint32 count;
    uint32 parameter_address;

    FUNCTION_MARKER(0x800D2CA4, "s03c");
    count = 0;
    while ((parameter_address = gcl_next_parameter()) != 0)
    {
        gcl_parameter_to_vector(parameter_address, vector_address);
        vector_address += 8;
        ++count;
    }
    return count;
}

uint32 sub_800D2054(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D2054, "s03c");
    actor_address = actor_new(5, 0x2C);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800D1DE8, 0x800D1E84, 0x800DAD04);
    if ((sint32)sub_800D1F4C(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D980C(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D980C, "s03c");
    actor_address = actor_new(5, 0x3C);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800D967C, 0x800D96D4, 0x800DAFA8);
    if ((sint32)sub_800D96FC(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D9E3C(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D9E3C, "s03c");
    actor_address = actor_new(7, 0x40);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800D98A0, 0x800D9BA8, 0x800DAFC0);
    if ((sint32)sub_800D9BD8(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D6FD8(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D6FD8, "s03c");
    actor_address = actor_new(0x5, 0x78);
    if (!actor_address)
        return 0;
    actor_set_named(actor_address, 0x800D6AF0, 0x800D6F14, 0x800DAF64);
    if ((sint32)sub_800D6DD8(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800C68D0(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800C68D0, "s03c");
    actor_address = actor_new(5, 0x108);
    if (!actor_address)
        return 0;
    actor_set_named(actor_address, 0x800C668C, 0x800C6790, 0x800DA5D8);
    if ((sint32)sub_800C67C4(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D1880(uint32 actor_address)
{
    FUNCTION_MARKER(0x800D1880, "s03c");
    return sub_800CB064(actor_address);
}

uint32 sub_800C73E0(uint32 destination_address, uint16 first_component, uint16 second_component, uint32 descriptor, uint32 incoming_result)
{
    FUNCTION_MARKER(0x800C73E0, "s03c");
    w_u16(destination_address + 0xB58, first_component);
    w_u16(destination_address + 0xB5A, second_component);
    w_u32(destination_address + 0xB44, descriptor);
    return incoming_result;
}

uint32 sub_800D49D4(uint32 actor_address)
{
    uint32 primitive_address;
    uint32 texture_address;
    uint32 packet_address;
    uint32 value;

    FUNCTION_MARKER(0x800D49D4, "s03c");
    w_u16(actor_address + 0x318, -90);
    w_u16(actor_address + 0x31A, 300);
    w_u16(actor_address + 0x31C, 350);
    primitive_address = sub_8001C50C(0x412, 1, 0, actor_address + 0x318, 0x800C5B90);
    if (primitive_address != 0)
    {
        sub_800189C0(primitive_address);
        value = r_u32(0x800AE130);
        w_u16(primitive_address + 0x28, value);
    }
    w_u32(actor_address + 0x328, primitive_address);
    if (primitive_address == 0)
    {
        return 0xFFFFFFFF;
    }
    w_u16(primitive_address + 0x2E, 500);
    value = string_code(0x800DAD98);
    texture_address = sub_8001E310(value);
    w_u32(actor_address + 0x32C, texture_address);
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

uint32 sub_800D4AC0(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 control_address;
    uint32 first_word;
    uint32 second_word;
    uint32 target_address;
    uint32 value;

    FUNCTION_MARKER(0x800D4AC0, "s03c");
    control_address = actor_address + 0x20;
    w_u32(actor_address + 0x404, 1);
    w_u32(actor_address + 0x408, 1);
    w_u32(actor_address + 0x3DC, argument);
    value = sub_80026EC0(control_address, argument, context);
    if ((sint32)value < 0)
    {
        return 0xFFFFFFFF;
    }
    value = sub_8002777C(control_address, 7, value);
    value = sub_8002776C(control_address, 0xFFFFFFFF, 0xFFFFFFFE, 0xFFFFFFFF, value);
    sub_80027784(control_address, 4, value);
    /* retain both accesses of each aligned original packed pair */
    (void)r_u32(0x800ADAF4);
    first_word = r_u32(0x800ADAF4);
    (void)r_u32(0x800ADAF8);
    second_word = r_u32(0x800ADAF8);
    w_u32(actor_address + 0x64, first_word);
    w_u32(actor_address + 0x64, first_word);
    w_u32(actor_address + 0x68, second_word);
    w_u32(actor_address + 0x68, second_word);
    value = string_code(0x800DADA4);
    value = sub_800369B8(actor_address + 0x9C, value, 0x26D, 0);
    set_character_object_context(actor_address + 0x9C, actor_address + 0x180, value);
    value = string_code(0x800DADAC);
    value = sub_800369B8(actor_address + 0x1F4, value, 0x26D, 0);
    set_character_object_context(actor_address + 0x1F4, actor_address + 0x2D8, value);
    value = sub_800D49D4(actor_address);
    if (value == 0xFFFFFFFF)
    {
        return 0xFFFFFFFF;
    }
    target_address = sub_8002EBF4();
    w_u32(actor_address + 0x1E0, target_address);
    if (target_address == 0)
    {
        return 0xFFFFFFFF;
    }
    sub_8002F564(target_address, 21, 2, 0x800C5B98);
    sub_800D44F4(actor_address);
    sub_8001AD44(control_address, actor_address + 0x180);
    sub_8001AD44(control_address, actor_address + 0x2D8);
    value = r_u32(0x800C5B84);
    w_u32(0x800DAFE8, 0);
    w_u32(actor_address + 0x40C, 0);
    w_u32(actor_address + 0x410, 0);
    w_u32(actor_address + 0x414, value);
    return 0;
}

uint32 sub_800D4CF4(uint32 argument, uint32 context)
{
    uint32 actor_address;
    uint32 value;

    FUNCTION_MARKER(0x800D4CF4, "s03c");
    actor_address = actor_new(4, 0x418);
    if (actor_address == 0)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D3C58, 0x800D4C7C, 0x800DADB4);
    value = sub_800D4AC0(actor_address, argument, context);
    if ((sint32)value < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    value = r_u32(0x800C5B84);
    w_u32(actor_address + 0x378, context);
    w_u32(0x800C5B84, value + 1);
    return actor_address;
}

sint32 sub_800D18C0(void)
{
    FUNCTION_MARKER(0x800D18C0, "s03c");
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

static uint32 sub_800D1940(uint32 actor_address)
{
    FUNCTION_MARKER(0x800D1940, "s03c");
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
    sint32 mode = sub_800D18C0();
    if (mode < 0) {
        return mode;
    }
    uint32 mode_offset = mode * 4;
    sint32 index = sub_800D1880(actor_address);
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

uint32 sub_800D1AFC(uint32 actor_address)
{
    FUNCTION_MARKER(0x800D1AFC, "s03c");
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

uint32 sub_800D1D74(void)
{
    FUNCTION_MARKER(0x800D1D74, "s03c");
    uint32 actor_address = actor_new(4, 0xA4);
    if (!actor_address) {
        return 0;
    }
    actor_set_named(actor_address, 0x800D1940, 0x800D1AF4, 0x800DACF0);
    if ((sint32)sub_800D1AFC(actor_address) < 0) {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800DA370(void)
{
    FUNCTION_MARKER(0x800DA370, "s03c");
    uint32 result;
    w_u16(0x800C5C4E, 226);
    w_u16(0x800C5C56, 196);
    for (uint32 strip = 0; strip < 15; ++strip) {
        DrawSync(0);
        PSX_RECT *source = xport_guest_ptr(0x800C5C54, sizeof(PSX_RECT));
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
        PSX_RECT *destination = xport_guest_ptr(0x800C5C4C, sizeof(PSX_RECT));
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
        result = r_u16(0x800C5C56) + 2;
        uint32 destination_y = r_u16(0x800C5C4E) + 2;
        w_u16(0x800C5C56, result);
        w_u16(0x800C5C4E, destination_y);
    }
    return result;
}

uint32 sub_800DA470(void)
{
    FUNCTION_MARKER(0x800DA470, "s03c");
    sub_8007BB34(0x800DA370, 0x800DA2F8);
    return 0;
}

uint32 sub_800DA4A0(void)
{
    FUNCTION_MARKER(0x800DA4A0, "s03c");
    uint32 actor_address = actor_new(7, 0x24);
    if (!actor_address) {
        return 0;
    }
    actor_set_named(actor_address, 0x800DA468, 0x800DA0D8, 0x800DAFC8);
    if ((sint32)sub_800DA470() < 0) {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D9F38(void)
{
    FUNCTION_MARKER(0x800D9F38, "s03c");
    uint32 result;
    w_u16(0x800C5C3E, 226);
    w_u16(0x800C5C46, 196);
    for (uint32 strip = 0; strip < 15; ++strip) {
        DrawSync(0);
        PSX_RECT *source = xport_guest_ptr(0x800C5C44, sizeof(PSX_RECT));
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
        PSX_RECT *destination = xport_guest_ptr(0x800C5C3C, sizeof(PSX_RECT));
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
        result = r_u16(0x800C5C46) + 2;
        uint32 destination_y = r_u16(0x800C5C3E) + 2;
        w_u16(0x800C5C46, result);
        w_u16(0x800C5C3E, destination_y);
    }
    return result;
}

uint32 sub_800DA118(uint32 actor_address, uint32 red, uint32 green, uint32 blue)
{
    FUNCTION_MARKER(0x800DA118, "s03c");
    sub_8007BB34(0x800D9F38, 0x800D9ED0);
    uint32 packets = allocate_heap2_block(0x30);
    w_u32(actor_address + 0x20, packets);
    if (!packets) {
        report_assertion(0x800DAFC8, 0xA1);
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

uint32 sub_800DA220(uint32 red, uint32 green, uint32 blue)
{
    FUNCTION_MARKER(0x800DA220, "s03c");
    uint32 actor_address = actor_new(7, 0x24);
    if (!actor_address) {
        return 0;
    }
    actor_set_named(actor_address, 0x800DA030, 0x800DA0D8, 0x800DAFC8);
    uint32 red_component = (red & 0x7FFF) - (red & 0x8000);
    uint32 green_component = (green & 0x7FFF) - (green & 0x8000);
    uint32 blue_component = (blue & 0x7FFF) - (blue & 0x8000);
    if ((sint32)sub_800DA118(actor_address, red_component, green_component, blue_component) < 0) {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800DA2D0(void)
{
    FUNCTION_MARKER(0x800DA2D0, "s03c");
    return sub_800DA220(0x40, 0x20, 0);
}

uint32 sub_800D2A20(uint32 unused_argument, uint32 script_address)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D2A20, "s03c");
    actor_address = actor_new(4, 3484);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800D2288, 0x800D2248, 0x800DAD14);
    if ((sint32)sub_800D26E4(actor_address, script_address) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D6F54(uint32 unused_argument, uint32 script_address)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D6F54, "s03c");
    actor_address = actor_new(5, 120);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800D6AF0, 0x800D6F14, 0x800DAF64);
    if ((sint32)sub_800D6C88(actor_address, script_address) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800C6D70(uint32 actor_address)
{
    uint32 previous_callback;

    FUNCTION_MARKER(0x800C6D70, "s03c");
    previous_callback = r_u32(actor_address + 0xB38);
    w_u32(actor_address + 0xB38, 0x800CA908);
    w_u16(actor_address + 0xB4E, 0);
    w_u16(actor_address + 0xB4C, 0);
    w_u32(actor_address + 0xB3C, 0);
    w_u32(actor_address + 0xB48, previous_callback);
    return 0x800CA908;
}

uint32 sub_800C6EFC(uint32 actor_address)
{
    FUNCTION_MARKER(0x800C6EFC, "s03c");
    return (r_u32(actor_address + 0xB24) & 1) ^ 1;
}

void sub_800C6F10(uint32 actor_address, uint32 index)
{
    FUNCTION_MARKER(0x800C6F10, "s03c");
    w_u32(actor_address + 0xAD0, actor_address + (index << 7) + 0x850);
}

uint32 sub_800D76B0(uint32 argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D76B0, "s03c");
    actor_address = actor_new(5, 0x39C);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D73B8, 0x800D74B8, 0x800DAF78);
    if ((sint32)sub_800D74F8(actor_address, argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D7BFC(uint32 first_argument, uint32 second_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D7BFC, "s03c");
    actor_address = actor_new(3, 0x88);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D7950, 0x800D7B00, 0x800DAF84);
    if ((sint32)sub_800D7B34(actor_address, first_argument, second_argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, second_argument);
    w_u32(actor_address + 0x24, first_argument);
    return actor_address;
}

uint32 sub_800D1DE8(uint32 actor_address)
{
    uint32 destination, source, first, second, third, fourth, state, flags;

    FUNCTION_MARKER(0x800D1DE8, "s03c");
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

uint32 sub_800D2BB4(uint32 actor_address)
{
    uint32 first, second, index, address, left_address, lane, value, alternate;

    FUNCTION_MARKER(0x800D2BB4, "s03c");
    w_u32(actor_address + 0x3A0, 1);
    first = r_masked_u32(0x800AE190, 0xF);
    first = r_masked_u32(0x800AE190, 0xF);
    second = r_masked_u32(0x800AE194, 0xF);
    second = r_masked_u32(0x800AE194, 0xF);
    for (index = 0; index < 2; ++index)
    {
        address = actor_address + 0x3AC + index * 4;
        value = index ? second : first;
        left_address = address + 3;
        lane = left_address & 3;
        w_masked_u32(left_address & 0xFFFFFFFC, value >> ((3 - lane) * 8), (1U << (lane + 1)) - 1);
        lane = address & 3;
        w_masked_u32(address & 0xFFFFFFFC, value << (lane * 8), (0xF << lane) & 0xF);
    }
    alternate = r_u32(0x800A1BBC) == 1;
    if (alternate)
    {
        w_u32(actor_address + 0x3A4, 1);
        first = r_masked_u32(0x800A1BC8, 0xF);
        first = r_masked_u32(0x800A1BC8, 0xF);
        second = r_masked_u32(0x800A1BCC, 0xF);
        second = r_masked_u32(0x800A1BCC, 0xF);
    }
    else
    {
        first = r_masked_u32(0x800AE190, 0xF);
        first = r_masked_u32(0x800AE190, 0xF);
        second = r_masked_u32(0x800AE194, 0xF);
        second = r_masked_u32(0x800AE194, 0xF);
    }
    for (index = 0; index < 2; ++index)
    {
        address = actor_address + 0x3B4 + index * 4;
        value = index ? second : first;
        left_address = address + 3;
        lane = left_address & 3;
        w_masked_u32(left_address & 0xFFFFFFFC, value >> ((3 - lane) * 8), (1U << (lane + 1)) - 1);
        lane = address & 3;
        w_masked_u32(address & 0xFFFFFFFC, value << (lane * 8), (0xF << lane) & 0xF);
    }
    if (!alternate)
    {
        w_u32(actor_address + 0x3A4, 0);
        w_u32(0x800A1BD0, 0);
        w_u32(actor_address + 0x3C4, 0);
    }
    return first;
}

uint32 sub_800D967C(uint32 actor_address)
{
    uint32 message_id, state, result;

    FUNCTION_MARKER(0x800D967C, "s03c");
    message_id = r_u16(actor_address + 0x24);
    state = r_u32(actor_address + 0x20);
    w_u32(0x800AE130, state);
    result = sub_800D824C(message_id, 2, 0x800C5C38);
    if (result == 1)
    {
        return request_actor_destruction(actor_address);
    }
    return result;
}

uint32 sub_800C6598(uint32 first_argument, uint32 second_argument)
{
    uint32 actor_address, saved_context, columns, rows;

    FUNCTION_MARKER(0x800C6598, "s03c");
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
    actor_set_named(actor_address, 0x800C61D8, 0x800C6228, 0x800DA5B4);
    if (!sub_800C6358(actor_address, second_argument, first_argument, columns, rows))
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800CD364(uint32 first_argument, uint32 second_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800CD364, "s03c");
    actor_address = actor_new(5, 0xBE8);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800CCA00, 0x800CCAD0, 0x800DA664);
    if ((sint32)sub_800CD190_s03c(actor_address, first_argument, second_argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

static uint32 sub_800CEBD8(uint32 first_argument, uint32 second_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800CEBD8, "s03c");
    actor_address = actor_new(5, 0x828);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800CE708, 0x800CE7D4, 0x800DAB60);
    if ((sint32)sub_800CE948(actor_address, first_argument, second_argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800CF5BC(uint32 first_argument, uint32 second_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800CF5BC, "s03c");
    actor_address = actor_new(5, 0x814);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800CF280, 0x800CF2FC, 0x800DABA8);
    if ((sint32)sub_800CF440_s03c(actor_address, first_argument, second_argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D0228(uint32 first_argument, uint32 second_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D0228, "s03c");
    actor_address = actor_new(5, 0x168);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800CFE00, 0x800CFEE0, 0x800DAC4C);
    if ((sint32)sub_800D0104(actor_address, first_argument, second_argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

static uint32 sub_800D0724(uint32 first_argument, uint32 second_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D0724, "s03c");
    actor_address = actor_new(5, 0x800);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D02BC, 0x800D04F8, 0x800DAC58);
    if ((sint32)sub_800D05C0(actor_address, first_argument, second_argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800C5EB4(uint32 actor_address, uint32 identifier)
{
    uint32 record_address, next_address, tag, length;

    FUNCTION_MARKER(0x800C5EB4, "s03c");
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
        report_assertion(0x800DA5B4, 0x59);
    }
    return 0;
}

uint32 sub_800C5F38(uint32 actor_address, uint32 identifier)
{
    uint32 record_address;

    FUNCTION_MARKER(0x800C5F38, "s03c");
    record_address = sub_800C5EB4(actor_address, identifier);
    w_u32(actor_address + 0x38, record_address);
    w_u32(actor_address + 0x3C, record_address);
    w_u32(actor_address + 0x30, 0);
    w_u16(actor_address + 0x2A, 0xFFFF);
    return 0xFFFFFFFF;
}

uint32 sub_800C61D8(uint32 actor_address)
{
    uint32 result;

    FUNCTION_MARKER(0x800C61D8, "s03c");
    sub_800C5F74(actor_address);
    result = r_u32(actor_address + 0x30);
    if ((sint32)result < 0)
    {
        return result;
    }
    if (!result)
    {
        return sub_800C6044(actor_address);
    }
    result -= 1;
    w_u32(actor_address + 0x30, result);
    return result;
}

uint32 sub_800D1F4C(uint32 actor_address, uint32 controller, uint32 output_address)
{
    uint32 primitive_address, state, code, texture_address, packets_address;

    FUNCTION_MARKER(0x800D1F4C, "s03c");
    w_u32(actor_address + 0x24, controller);
    primitive_address = sub_8001C50C(0x412, 1, 0, 0x800C5B74, 0x800C5B6C);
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
    code = string_code(0x800DACFC);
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

uint32 sub_800C5F74(uint32 actor_address)
{
    uint32 message_words[2];
    uint32 result, count, message_address, opcode;

    FUNCTION_MARKER(0x800C5F74, "s03c");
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
            sub_800C5F38(actor_address, r_u16(message_address + 6));
        }
        else if (opcode == 0x0E4E)
        {
            sub_800C5C5C(actor_address, r_u16(message_address + 6));
            w_u32(actor_address + 0x3C, 0);
        }
        else if (opcode == 0xC927)
        {
            sub_800C5C5C(actor_address, 0);
            w_u32(actor_address + 0x3C, 0);
        }
        result = message_words[0] + 0x14;
        count -= 1;
        message_words[0] = result;
    } while ((sint32)count > 0);
    return result;
}

static uint32 sub_800D13E8(uint32 actor_address)
{
    uint32 object_address, mesh_address, flags;

    FUNCTION_MARKER(0x800D13E8, "s03c");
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
    sub_800D1100_s03c(actor_address);
    return sub_800D1330(actor_address);
}

static uint32 sub_800D67E8(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument)
{
    uint32 allocation, mode, packets_address, value;

    FUNCTION_MARKER(0x800D67E8, "s03c");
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
    sub_800D6094(packets_address, actor_address, 1, 0, mode, 1);
    packets_address = r_u32(actor_address + 0x34);
    sub_800D6094(packets_address, actor_address, 1, 1, mode, 1);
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

uint32 sub_800D6904(uint32 first_argument, uint32 second_argument, uint32 third_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D6904, "s03c");
    actor_address = actor_new(7, 0x80);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D664C, 0x800D67B8, 0x800DAF54);
    if ((sint32)sub_800D67E8(actor_address, first_argument, second_argument, third_argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, 0xFFFFFFFF);
    return actor_address;
}

uint32 sub_800D69B4(uint32 saved_argument)
{
    uint32 actor_address, option_address, first_argument, second_argument, third_argument;

    FUNCTION_MARKER(0x800D69B4, "s03c");
    first_argument = 0;
    second_argument = 0;
    third_argument = 0;
    actor_address = actor_new(7, 0x80);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D664C, 0x800D67B8, 0x800DAF54);
    option_address = gcl_get_option(100);
    if (option_address)
    {
        first_argument = sub_800219DC(option_address);
        second_argument = sub_800219DC(option_address);
        third_argument = sub_800219DC(option_address);
    }
    if ((sint32)sub_800D67E8(actor_address, first_argument, second_argument, third_argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, saved_argument);
    return actor_address;
}

uint32 sub_800D14B0(uint32 actor_address, uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue)
{
    uint32 primitive_address, state, code, texture_address, slot_address, packet_address;
    uint32 index, u, width, v, height, right, bottom, attribute, vertex_address;
    uint32 address, left_address, lane, left_word, right_word, mask, first_word, second_word;

    FUNCTION_MARKER(0x800D14B0, "s03c");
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
    code = string_code(0x800DAC94);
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

uint32 sub_800D16F4(uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue, uint32 unused_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D16F4, "s03c");
    (void)unused_argument;
    actor_address = actor_new(5, 0x58);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D13E8, 0x800D1470, 0x800DAC9C);
    if ((sint32)sub_800D14B0(actor_address, reference_address, packed_first, packed_second, first_value_address, second_value_address, red, green, blue) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

static uint32 sub_800D7DA8(uint32 actor_address)
{
    uint32 allocation_address, mode;

    FUNCTION_MARKER(0x800D7DA8, "s03c");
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
    sub_800D7734(actor_address, allocation_address + 0x10);
    return sub_800D7734(actor_address, allocation_address + 0x250);
}

uint32 sub_800D7C9C(uint32 source_address, uint32 value, uint32 mode)
{
    uint32 actor_address, context_value;
    uint32 address, left_address, lane, left_word, right_word, mask;
    uint32 first_word, second_word;

    FUNCTION_MARKER(0x800D7C9C, "s03c");
    actor_address = actor_new(3, 0x88);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D7950, 0x800D7B00, 0x800DAF84);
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

uint32 sub_800D7B34(uint32 actor_address, uint32 unused_first, uint32 unused_second)
{
    uint32 parameter_address, value;

    FUNCTION_MARKER(0x800D7B34, "s03c");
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
    value = sub_800D810C(0x72);
    w_u32(actor_address + 0x5C, value);
    value = gcl_option_integer_or(0x61, 0xC85);
    w_u32(actor_address + 0x64, value);
    w_u32(actor_address + 0x40, 0);
    w_u32(actor_address + 0x44, 0);
    w_u32(actor_address + 0x3C, 0);
    return 0;
}

uint32 sub_800D664C(uint32 actor_address)
{
    uint32 message_id, value, buffer_index, packet_address, ordering_table;
    uint32 first_mode, second_mode, index, packet_tag, head_tag;
    sint32 mode;

    FUNCTION_MARKER(0x800D664C, "s03c");
    message_id = r_u32(actor_address + 0x20);
    if (message_id != 0xFFFFFFFF && sub_80027864(actor_address, message_id, 0x3223))
    {
        return request_actor_destruction(actor_address);
    }
    value = r_u32(actor_address + 0x5C) + 1;
    w_u32(actor_address + 0x5C, value);
    sub_800D5EF4();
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
    sub_800D6094(packet_address, actor_address, 0, buffer_index, first_mode, second_mode);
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

uint32 sub_800D5EF4(void)
{
    uint32 buffer_index, first_packet, second_packet, third_packet, ordering_table;
    uint32 secondary_table, packet_tag, head_tag, code, result;

    FUNCTION_MARKER(0x800D5EF4, "s03c");
    buffer_index = r_u32(0x800AE0A0);
    first_packet = 0x800DAFEC + (buffer_index << 4);
    ordering_table = r_u32(0x800B416C + (buffer_index << 2));
    sub_800DA534(first_packet);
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
    second_packet = 0x800DB00C + (((buffer_index << 1) + buffer_index) << 2);
    w_u32(ordering_table + 0x3FC, (head_tag & 0xFF000000) | (first_packet & 0xFFFFFF));
    sub_800931A4(second_packet, 1);
    packet_tag = r_u32(second_packet);
    head_tag = r_u32(ordering_table + 0x3FC);
    buffer_index = r_u32(0x800AE0A0);
    third_packet = 0x800DB02C + (((buffer_index << 1) + buffer_index) << 2);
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
