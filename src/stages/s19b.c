#include "s19b.h"
#include "../batch.h"
#include <stdlib.h>
#include <string.h>

uint32 sub_800CD1DC(uint32 option)
{
    FUNCTION_MARKER(0x800CD1DC, "s19b");
    return gcl_option_integer_or(option & 0xFF, 0);
}

uint32 sub_800CD200(uint32 option, uint32 default_value)
{
    uint32 parameter_address;

    FUNCTION_MARKER(0x800CD200, "s19b");
    parameter_address = gcl_get_option(option & 0xFF);
    if (parameter_address)
        return gcl_parameter_to_int(parameter_address) & 0xFFFF;
    return default_value & 0xFFFF;
}

uint32 sub_800CD248(uint32 option)
{
    FUNCTION_MARKER(0x800CD248, "s19b");
    return sub_800CD200(option & 0xFF, 0) & 0xFFFF;
}

uint32 sub_800CD26C(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address)
{
    uint32 parameter_address;

    FUNCTION_MARKER(0x800CD26C, "s19b");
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

uint32 sub_800CD2EC(uint32 option, uint32 vector_address)
{
    FUNCTION_MARKER(0x800CD2EC, "s19b");
    return sub_800CD26C(option & 0xFF, 0, 0, 0, vector_address);
}

uint32 sub_800CD31C(uint32 message_id, uint32 candidate_count, uint32 codes_address)
{
    uint32 message_storage;
    uint32 message_address;
    uint32 remaining;
    uint32 code;
    uint32 index;
    uint32 result;

    FUNCTION_MARKER(0x800CD31C, "s19b");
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
                w_u32(0x800E12F0, r_u16(message_address + 6));
            }
        }
        --remaining;
        message_address += 20;
    }
    return result;
}

uint32 sub_800CD40C(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address)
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

    FUNCTION_MARKER(0x800CD40C, "s19b");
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

uint32 sub_800CD6CC(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result)
{
    uint32 entry_address;
    uint32 index;
    uint32 resource_address;
    uint32 result;

    FUNCTION_MARKER(0x800CD6CC, "s19b");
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

sint32 sub_800DDBE0(uint32 actor_address, uint32 flags, uint32 duration)
{
    uint32 packets_address;
    uint32 draw_mode;
    uint32 first_word;
    uint32 second_word;
    uint32 third_word;
    uint32 fourth_word;
    uint32 brightness;

    FUNCTION_MARKER(0x800DDBE0, "s19b");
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

uint32 sub_800DD954(uint32 actor_address)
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

    FUNCTION_MARKER(0x800DD954, "s19b");
    if (r_u32(0x800AE0A8) == 0)
    {
        message = sub_800CD31C(r_u16(actor_address + 0x20), 2, 0x800C6228);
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

uint32 sub_800DDD0C(uint32 flags, uint32 duration)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800DDD0C, "s19b");
    actor_address = actor_new(3, 60);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800DD954, 0x800DDBB0, 0x800E1224);
    if (sub_800DDBE0(actor_address, flags, duration) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, 0x62FE);
    return actor_address;
}

uint32 sub_800DDDAC(uint32 message_id)
{
    uint32 actor_address;
    uint32 flags;
    uint32 duration;

    FUNCTION_MARKER(0x800DDDAC, "s19b");
    actor_address = actor_new(3, 60);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800DD954, 0x800DDBB0, 0x800E1224);
    flags = sub_800CD1DC(109);
    duration = sub_800CD1DC(115);
    if (sub_800DDBE0(actor_address, flags, duration) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, message_id);
    return actor_address;
}

sint32 sub_800DE228(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 packets_address;
    uint32 source_address;
    uint32 destination_address;
    uint32 first_word, second_word, third_word, fourth_word;
    uint32 color;

    FUNCTION_MARKER(0x800DE228, "s19b");
    packets_address = allocate_heap2_block(224);
    w_u32(actor_address + 0x30, packets_address);
    if (packets_address == 0)
        report_assertion(0x800E1230, 195);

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

uint32 sub_800DE4F4(uint32 time_value, uint32 enable_value)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800DE4F4, "s19b");
    actor_address = actor_new(3, 84);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800DDE58, 0x800DE1F8, 0x800E1230);
    if (sub_800DE228(actor_address, time_value, enable_value) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, 0x7A05);
    return actor_address;
}

uint32 sub_800DE5A0(uint32 message_id)
{
    uint32 actor_address;
    uint32 time_value;
    uint32 enable_value;

    FUNCTION_MARKER(0x800DE5A0, "s19b");
    actor_address = actor_new(3, 84);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800DDE58, 0x800DE1F8, 0x800E1230);
    time_value = sub_800CD1DC(116);
    enable_value = sub_800CD1DC(101);
    if (sub_800DE228(actor_address, time_value, enable_value) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, message_id);
    return actor_address;
}

uint32 sub_800DDE58(uint32 actor_address)
{
    uint32 message, state, ordering_address, frame, packets_address;
    uint32 field_address, threshold, progress, product, divisor, brightness;
    uint32 colors[2];
    uint32 index, packet_address, packet_tag, head, linked, color, frame_offset;
    uint32 result, remaining;

    FUNCTION_MARKER(0x800DDE58, "s19b");
    if (r_u32(0x800AE0A8) == 0)
    {
        message = sub_800CD31C(r_u16(actor_address + 0x20), 2, 0x800C622C);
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

uint32 sub_800DF100(void)
{
    FUNCTION_MARKER(0x800DF100, "s19b");
    w_u32(0x800E1B54, 1);
    return 1;
}

uint32 sub_800DF114(void)
{
    FUNCTION_MARKER(0x800DF114, "s19b");
    w_u32(0x800E1B54, 2);
    return 2;
}

uint32 sub_800D3E08(uint32 value, uint32 incoming_result)
{
    FUNCTION_MARKER(0x800D3E08, "s19b");
    w_u32(0x800E1938, value);
    return incoming_result;
}

uint32 sub_800E01E0(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800E01E0, "s19b");
    actor_address = actor_new(5, 0x34);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800DFFE4, 0x800E005C, 0x800E1254);
    if ((sint32)sub_800E0110(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800DFF60(uint32 actor_address)
{
    uint32 parameter, value;

    FUNCTION_MARKER(0x800DFF60, "s19b");
    parameter = gcl_get_option(0x63);
    if (parameter == 0)
        return 0xFFFFFFFF;
    parameter = gcl_next_parameter();
    gcl_parameter_to_vector(parameter, actor_address + 0x20);
    parameter = gcl_next_parameter();
    gcl_parameter_to_vector(parameter, actor_address + 0x28);
    value = gcl_option_integer_or(0x61, 0x140);
    w_u32(actor_address + 0x30, value);
    value = sub_800CD1DC(0x6D);
    w_u32(actor_address + 0x34, value);
    return 0;
}

uint32 sub_800E0110(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 value, child;

    FUNCTION_MARKER(0x800E0110, "s19b");
    (void)context;
    w_u32(actor_address + 0x20, argument);
    w_u32(actor_address + 0x28, 1);
    value = sub_800CD1DC(0x74);
    w_u32(actor_address + 0x2C, value);
    value = sub_800CD1DC(0x65);
    w_u32(actor_address + 0x30, value);
    child = actor_new(2, 0x40);
    w_u32(actor_address + 0x24, child);
    if (child == 0)
        return 0xFFFFFFFF;
    actor_set_named(child, 0x800DFE5C, 0x800DFF50, 0x800E1254);
    sub_800DFF60(child);
    w_u32(child + 0x38, actor_address + 0x2C);
    w_u32(child + 0x3C, actor_address + 0x28);
    w_u32(actor_address + 0x28, 0);
    return 0;
}

uint32 sub_800E005C(uint32 actor_address)
{
    uint32 owned, child, flags, state, holder, object_address, value, result;

    FUNCTION_MARKER(0x800E005C, "s19b");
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

uint32 sub_800DFFE4(uint32 actor_address)
{
    uint32 message_id, selection, result, procedure;

    FUNCTION_MARKER(0x800DFFE4, "s19b");
    message_id = r_u16(actor_address + 0x20);
    selection = sub_800CD31C(message_id, 1, 0x800C6260);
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

uint32 sub_800D4DB0(uint32 resource, uint32 model_context, uint32 flags)
{
    uint32 key, resource_address, object_address;

    FUNCTION_MARKER(0x800D4DB0, "s19b");
    key = resource_key(resource, 0x6B);
    resource_address = find_resource_buffer(key);
    object_address = graphics_create_object(resource_address, flags, 0);
    sub_8001C824(object_address);
    if (model_context)
        sub_80033DE8(object_address, model_context + 4, r_u32(model_context));
    else
        sub_80033DE8(object_address, 0, 0);
    graphics_enqueue_object(object_address);
    w_u16(object_address + 0x2C, r_u32(0x800AE130));
    return object_address;
}

uint32 sub_800D4E4C(uint32 resource, uint32 model_context)
{
    FUNCTION_MARKER(0x800D4E4C, "s19b");
    return sub_800D4DB0(resource, model_context, 0x57);
}

uint32 sub_800DF7DC(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800DF7DC, "s19b");
    (void)context;
    actor_address = actor_new(0x3, 0x28);
    if (!actor_address)
        return 0;
    actor_set_named(actor_address, 0x800DF5F0, 0x800DF710, 0x800E1248);
    if ((sint32)sub_800DF730(actor_address, argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800DF058(void)
{
    FUNCTION_MARKER(0x800DF058, "s19b");
    function_80016768(0x800E1B30, 0xB0);
    w_u32(0x800E1B30 + 0x0C, 0);
    w_u32(0x800E1B30 + 0x10, 0);
    w_u32(0x800E1B30 + 0x14, 0xFFFFFFFF);
    w_u32(0x800E1B30 + 0x2C, 0xFFFFFFFF);
    w_u32(0x800E1B30 + 0x24, 0);
    w_u32(0x800E1B30 + 0x08, 5);
    sub_8003A020();
    return 0x800E1B30 + 0x2C;
}

uint32 sub_800DF3F8(uint32 index)
{
    uint32 status, value, result;

    FUNCTION_MARKER(0x800DF3F8, "s19b");
    status = sub_80039F48();
    result = status;
    if (!r_u32(0x800E1B30 + 0x28))
    {
        w_u32(0x800E1B30 + 0x0C, 0);
        w_u32(0x800E1B30 + 0x10, index);
        value = r_u32(0x800E1B30 + 0x2C + (index << 2));
        w_u32(0x800E1B30 + 0x14, value);
        result = 2;
        if (status != 2)
            result = sub_8003A020();
    }
    return result;
}

uint32 sub_800DF730(uint32 actor_address, uint32 argument)
{
    uint32 list_address, parameter_address, value, remaining;

    FUNCTION_MARKER(0x800DF730, "s19b");
    if (gcl_get_option(0x76))
    {
        list_address = sub_800DF058();
        remaining = 32;
        while (remaining)
        {
            parameter_address = gcl_next_parameter();
            if (!parameter_address)
            {
                w_u32(list_address, 0xFFFFFFFF);
                break;
            }
            value = sub_800219DC(parameter_address);
            w_u32(list_address, value);
            --remaining;
            list_address += 4;
        }
    }
    sub_800DF3F8(0);
    w_u32(actor_address + 0x20, argument);
    return 0;
}

uint32 sub_800DF5F0(uint32 actor_address)
{
    uint32 count, message_address, code, value;

    FUNCTION_MARKER(0x800DF5F0, "s19b");
    if (r_s32(0x800ADB4C) > 0)
    {
        w_u32(actor_address + 0x24, 1);
        return 1;
    }
    count = find_current_message(r_u32(actor_address + 0x20), xport_host_ref(&message_address));
    while ((sint32)count > 0)
    {
        code = r_u16(message_address + 4);
        if (code == 0x8298)
            sub_800DF0CC();
        else if (code == 0x4B0D)
            sub_800DF470(r_u16(message_address + 6), 1);
        else if (code == 0xF7E9)
            sub_800DF100();
        else if (code == 0x3223)
        {
            sub_8003A020();
            return request_actor_destruction(actor_address);
        }
        --count;
        message_address += 0x14;
    }
    value = r_u32(actor_address + 0x24);
    if (value)
        return value;
    return sub_800DF138();
}

uint32 sub_800DF0CC(void)
{
    uint32 value;

    FUNCTION_MARKER(0x800DF0CC, "s19b");
    value = r_u32(0x800E1B30 + 0x28);
    if (!value)
    {
        value = r_u32(0x800E1B30 + 0x0C) + 1;
        w_u32(0x800E1B30 + 0x0C, value);
    }
    return value;
}

uint32 sub_800DF470(uint32 index, uint32 repeat)
{
    uint32 status, value, result;

    FUNCTION_MARKER(0x800DF470, "s19b");
    status = sub_80039F48();
    result = status;
    if (!r_u32(0x800E1B30 + 0x28))
    {
        w_u32(0x800E1B30 + 0x1C, index);
        value = r_u32(0x800E1B30 + 0x2C + (index << 2));
        w_u32(0x800E1B30 + 0x18, repeat);
        w_u32(0x800E1B30 + 0x20, value);
        if (status != 2)
        {
            sub_8003A020();
            w_u32(0x800E1B30 + 0x08, 5);
        }
        result = r_u32(0x800E1B30) | 2;
        w_u32(0x800E1B30, result);
    }
    return result;
}

uint32 sub_800DF138(void)
{
    uint32 value, status, flags, next, index, result;

    FUNCTION_MARKER(0x800DF138, "s19b");
    value = r_u32(0x800E1B30 + 0x08);
    if (value)
    {
        --value;
        w_u32(0x800E1B30 + 0x08, value);
        return value;
    }
    status = sub_80039F48();
    if (status == 0)
    {
        result = 2;
        if (r_u32(0x800E1B30 + 0x24) == 2)
        {
            result = sub_8003A020();
            w_u32(0x800E1B30 + 0x08, 1);
        }
    }
    else if (status == 1)
    {
        if (r_u32(0x800AE0A8))
            return 2;
        if (r_u32(0x800E1B30 + 0x24) == 2)
        {
            sub_8003A020();
            w_u32(0x800E1B30 + 0x08, 0);
        }
        flags = r_u32(0x800E1B30);
        if (flags & 2)
        {
            value = r_u32(0x800E1B30 + 0x18);
            result = value - 1;
            if (value)
            {
                w_u32(0x800E1B30 + 0x18, result);
                result = sub_80039FD4();
            }
        }
        else
        {
            value = r_u32(0x800E1B30 + 0x0C);
            result = value - 1;
            if (value)
            {
                w_u32(0x800E1B30 + 0x0C, result);
                sub_80039FD4();
                result = 0xFFFFFFFF;
                w_u32(0x800E1B30 + 0x04, result);
            }
        }
    }
    else if (status == 2)
    {
        value = r_u32(0x800E1B30 + 0x24);
        if (value)
        {
            sub_8003A020();
            result = 5;
            w_u32(0x800E1B30 + 0x08, result);
        }
        else
        {
            result = r_u32(0x800E1B30 + 0x28);
            if (result == 1)
                w_u32(0x800E1B30 + 0x28, 2);
        }
    }
    else
    {
        value = r_u32(0x800E1B30 + 0x28);
        result = 2;
        if (value != 2)
        {
            flags = r_u32(0x800E1B30);
            if (!(flags & 2))
            {
                next = r_u32(0x800E1B30 + 0x14);
                result = 0xFFFFFFFF;
                if (next != 0xFFFFFFFF)
                {
                    sub_8003A10C(next, 0x40000000);
                    flags = r_u32(0x800E1B30);
                    result = flags & 1;
                    w_u32(0x800E1B30 + 0x04, next);
                    if (!result)
                    {
                        index = r_u32(0x800E1B30 + 0x10) + 1;
                        w_u32(0x800E1B30 + 0x10, index);
                        index = r_u32(0x800E1B30 + 0x10);
                        result = r_u32(0x800E1B30 + 0x2C + (index << 2));
                        w_u32(0x800E1B30 + 0x14, result);
                    }
                }
            }
            else
            {
                value = r_u32(0x800E1B30 + 0x18);
                result = 0xFFFFFFFF;
                if ((sint32)value <= 0)
                {
                    next = r_u32(0x800E1B30 + 0x04);
                    w_u32(0x800E1B30, flags & 0xFFFFFFFD);
                    if (next != 0xFFFFFFFF)
                        result = sub_8003A10C(next, 0x40000000);
                }
                else
                {
                    next = r_u32(0x800E1B30 + 0x20);
                    if (next != 0xFFFFFFFF)
                    {
                        sub_8003A10C(next, 0x40000000);
                        index = r_u32(0x800E1B30 + 0x1C) + 1;
                        w_u32(0x800E1B30 + 0x1C, index);
                        result = r_u32(0x800E1B30 + 0x2C + (index << 2));
                        w_u32(0x800E1B30 + 0x20, result);
                    }
                }
            }
        }
    }
    w_u32(0x800E1B30 + 0x24, 0);
    return result;
}

uint32 sub_800DF530(uint32 request_next)
{
    uint32 result, status;

    FUNCTION_MARKER(0x800DF530, "s19b");
    result = r_u32(0x800E1B30 + 0x28);
    if (result)
        return result;
    result = r_u32(0x800E1B30) & 2;
    if (!result)
        return 0;
    w_u32(0x800E1B30 + 0x18, 0);
    status = sub_80039F48();
    if (status != 2)
    {
        sub_8003A020();
        w_u32(0x800E1B30 + 0x08, 5);
        return 5;
    }
    if (request_next == 1)
        return sub_800DF100();
    return 1;
}

uint32 sub_800DF5C4(void)
{
    FUNCTION_MARKER(0x800DF5C4, "s19b");
    if (!r_u32(0x800E1B30 + 0x28))
        w_u32(0x800E1B30 + 0x28, 1);
    return 1;
}

uint32 sub_800CDBF0(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800CDBF0, "s19b");
    actor_address = actor_new(3, 0x44);
    if (!actor_address)
        return 0;
    actor_set_named(actor_address, 0x800CDA54, 0x800CDAC0, 0x800E0FC8);
    if ((sint32)sub_800CDB14(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800CDB14(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 start, extent, value;

    FUNCTION_MARKER(0x800CDB14, "s19b");
    w_u32(actor_address + 0x24, argument);
    w_u32(0x800AE130, context);
    w_u32(actor_address + 0x20, context);
    start = gcl_option_integer_or(0x73, 50);
    extent = gcl_option_integer_or(0x65, 50);
    value = sub_800CD1DC(0x6D);
    w_u32(actor_address + 0x2C, value);
    sub_800CDC84(start, extent);
    w_u32(actor_address + 0x28, start);
    value = sub_80018D4C(1, 0x800CE838);
    w_u32(actor_address + 0x30, value);
    value = sub_80018D4C(2, 0x800CF74C);
    w_u32(actor_address + 0x34, value);
    value = sub_80018D4C(3, 0x800CFE48);
    w_u32(actor_address + 0x38, value);
    value = sub_80018D4C(6, 0x800CE1D4);
    w_u32(actor_address + 0x3C, value);
    w_u32(actor_address + 0x40, 1);
    return 0;
}

uint32 sub_800CDC84(uint32 start, uint32 extent)
{
    uint32 output_address = 0x800E1308 + 0x200;
    uint32 end = start + extent;
    uint32 current, original_start, divisor, numerator, quotient, remaining;
    uint32 index, result;

    FUNCTION_MARKER(0x800CDC84, "s19b");
    w_u32(0x800E1308 + 0x600, 0x800E1308);
    w_u32(0x800E1304, extent);
    w_u32(0x800E12FC, extent);
    w_u32(0x800E1300, end);
    w_u32(0x800E1308 + 0x604, 0x800E1308 + 0x200);
    w_u32(0x800E1308 + 0x608, 0x800E1308 + 0x400);
    w_u32(0x800E12F8, start);
    current = start;
    if ((sint32)start < (sint32)end)
    {
        do
        {
            original_start = r_u32(0x800E12F8);
            divisor = r_u32(0x800E1304);
            numerator = (current - original_start) << 12;
            if (!divisor)
                trap(7);
            if (divisor == 0xFFFFFFFF && numerator == 0x80000000)
                trap(6);
            quotient = (uint32)((sint64)(sint32)numerator / (sint32)divisor);
            ++current;
            w_u16(output_address, quotient);
            end = r_u32(0x800E1300);
            output_address += 2;
        } while ((sint32)current < (sint32)end);
    }
    remaining = 255 - r_u32(0x800E1304);
    while ((sint32)remaining > 0)
    {
        w_u16(output_address, 0x1000);
        --remaining;
        output_address += 2;
    }
    output_address = r_u32(0x800E1308 + 0x600);
    for (index = 0; index < 256; ++index)
    {
        w_u16(output_address, 0);
        output_address += 2;
    }
    output_address = r_u32(0x800E1308 + 0x608);
    for (index = 0; index < 256; ++index)
    {
        w_u16(output_address, 0x1000);
        output_address += 2;
    }
    result = r_u32(0x800E1308 + 0x604) - (start << 1);
    w_u32(0x800E1308 + 0x60C, result);
    return result;
}

uint32 sub_800DF710(uint32 incoming_result)
{
    FUNCTION_MARKER(0x800DF710, "s19b");
    return preserve_result(incoming_result);
}

uint32 sub_800D36E0(void)
{
    FUNCTION_MARKER(0x800D36E0, "s19b");
    return sub_800DF0CC();
}

uint32 sub_800C6AB4(uint32 actor_address)
{
    FUNCTION_MARKER(0x800C6AB4, "s19b");
    return sub_800CB064(actor_address);
}

uint32 sub_800DE878(uint32 current_address, uint32 target_address)
{
    FUNCTION_MARKER(0x800DE878, "s19b");
    return sub_80027BBC(current_address, target_address, 3, 0);
}

uint32 sub_800DE898(uint32 current_address, uint32 target_address)
{
    FUNCTION_MARKER(0x800DE898, "s19b");
    return sub_80027C14(current_address, target_address, 3, 0);
}

uint32 sub_800DE8B8(uint32 current_address, uint32 target_address)
{
    FUNCTION_MARKER(0x800DE8B8, "s19b");
    return sub_80027C74(current_address, target_address, 3, 0);
}

uint32 sub_800DE8F8(uint32 current_address, uint32 target_address)
{
    FUNCTION_MARKER(0x800DE8F8, "s19b");
    return sub_80027E58(current_address, target_address, 3, 0);
}

uint32 sub_800DE918(uint32 current_address, uint32 target_address)
{
    FUNCTION_MARKER(0x800DE918, "s19b");
    return sub_80027ED4(current_address, target_address, 3, 0);
}

uint32 sub_800CC448(uint32 matrix_address, uint32 flags, uint32 duration)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800CC448, "s19b");
    actor_address = actor_new(5, 0x1A8);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800CC218, 0x800CC370, 0x800E0FB0);
    if ((sint32)sub_800CC3B0(actor_address, matrix_address, flags, duration) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800CCC0C(uint32 matrix_address, uint32 flags, uint32 duration)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800CCC0C, "s19b");
    actor_address = actor_new(5, 0x164);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800CC9EC, 0x800CCB3C, 0x800E0FBC);
    if ((sint32)sub_800CCB7C(actor_address, matrix_address, flags, duration) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D4D0C(uint32 position_address, uint32 texture_hash)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D4D0C, "s19b");
    actor_address = actor_new(5, 0x3C);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D4AC4, 0x800D4BA0, 0x800E10DC);
    if ((sint32)sub_800D4BE0(actor_address, position_address, texture_hash) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800CCB7C(uint32 actor_address, uint32 matrix_address, uint32 flags, uint32 duration)
{
    uint32 context;
    uint32 first, second, third, fourth;

    FUNCTION_MARKER(0x800CCB7C, "s19b");
    context = r_u32(0x800AE130);
    w_u32(actor_address + 0x4C, matrix_address);
    w_u32(actor_address + 0x20, context);
    first = r_u32(matrix_address);
    second = r_u32(matrix_address + 4);
    third = r_u32(matrix_address + 8);
    fourth = r_u32(matrix_address + 12);
    w_u32(actor_address + 0x2C, first);
    w_u32(actor_address + 0x30, second);
    w_u32(actor_address + 0x34, third);
    w_u32(actor_address + 0x38, fourth);
    first = r_u32(matrix_address + 16);
    second = r_u32(matrix_address + 20);
    third = r_u32(matrix_address + 24);
    fourth = r_u32(matrix_address + 28);
    w_u32(actor_address + 0x3C, first);
    w_u32(actor_address + 0x40, second);
    w_u32(actor_address + 0x44, third);
    w_u32(actor_address + 0x48, fourth);
    w_u32(actor_address + 0x50, flags);
    w_u32(actor_address + 0x54, duration);
    sub_800CCD80(actor_address);
    w_u32(actor_address + 0x58, 40);
    return 0;
}

uint32 sub_800CCD80(uint32 actor_address)
{
    uint32 texture_address, primitive_address, packet_address, result;
    uint32 first, second, third;

    FUNCTION_MARKER(0x800CCD80, "s19b");
    texture_address = sub_8001E310(0x5B68);
    w_u32(actor_address + 0x28, texture_address);
    primitive_address = sub_8007BDA0(16, actor_address + 0x64);
    w_u32(actor_address + 0x24, primitive_address);
    packet_address = r_u32(primitive_address + 0x40);
    result = sub_800D5DC8(packet_address, texture_address, 16, primitive_address);
    packet_address = r_u32(primitive_address + 0x44);
    sub_800D5DC8(packet_address, texture_address, 16, result);
    first = r_u32(0x8009FB84);
    second = r_u32(0x8009FB88);
    third = r_u32(0x8009FB8C);
    w_u32(primitive_address, first);
    w_u32(primitive_address + 4, second);
    w_u32(primitive_address + 8, third);
    first = r_u32(0x8009FB90);
    second = r_u32(0x8009FB94);
    third = r_u32(0x8009FB98);
    w_u32(primitive_address + 12, first);
    w_u32(primitive_address + 16, second);
    w_u32(primitive_address + 20, third);
    first = r_u32(0x8009FB9C);
    second = r_u32(0x8009FBA0);
    w_u32(primitive_address + 24, first);
    w_u32(primitive_address + 28, second);
    w_u16(primitive_address + 0x2E, 500);
    return 500;
}

uint32 sub_800CC3B0(uint32 actor_address, uint32 matrix_address, uint32 flags, uint32 duration)
{
    uint32 context;
    uint32 first, second, third, fourth;

    FUNCTION_MARKER(0x800CC3B0, "s19b");
    context = r_u32(0x800AE130);
    w_u32(actor_address + 0x4C, matrix_address);
    w_u32(actor_address + 0x20, context);
    first = r_u32(matrix_address);
    second = r_u32(matrix_address + 4);
    third = r_u32(matrix_address + 8);
    fourth = r_u32(matrix_address + 12);
    w_u32(actor_address + 0x2C, first);
    w_u32(actor_address + 0x30, second);
    w_u32(actor_address + 0x34, third);
    w_u32(actor_address + 0x38, fourth);
    first = r_u32(matrix_address + 16);
    second = r_u32(matrix_address + 20);
    third = r_u32(matrix_address + 24);
    fourth = r_u32(matrix_address + 28);
    w_u32(actor_address + 0x3C, first);
    w_u32(actor_address + 0x40, second);
    w_u32(actor_address + 0x44, third);
    w_u32(actor_address + 0x48, fourth);
    w_u32(actor_address + 0x50, flags);
    w_u32(actor_address + 0x54, duration);
    sub_800CC5C0(actor_address);
    w_u32(actor_address + 0x58, 80);
    w_u32(actor_address + 0x5C, 20);
    return 0;
}

uint32 sub_800CC5C0(uint32 actor_address)
{
    uint32 texture_address, primitive_address, packet_address, result;
    uint32 first, second, third;

    FUNCTION_MARKER(0x800CC5C0, "s19b");
    texture_address = sub_8001E310(0x512D);
    w_u32(actor_address + 0x28, texture_address);
    primitive_address = sub_8007BDA0(16, actor_address + 0x68);
    w_u32(actor_address + 0x24, primitive_address);
    packet_address = r_u32(primitive_address + 0x40);
    result = sub_800D569C(packet_address, texture_address, 16, primitive_address);
    packet_address = r_u32(primitive_address + 0x44);
    sub_800D569C(packet_address, texture_address, 16, result);
    first = r_u32(0x8009FB84);
    second = r_u32(0x8009FB88);
    third = r_u32(0x8009FB8C);
    w_u32(primitive_address, first);
    w_u32(primitive_address + 4, second);
    w_u32(primitive_address + 8, third);
    first = r_u32(0x8009FB90);
    second = r_u32(0x8009FB94);
    third = r_u32(0x8009FB98);
    w_u32(primitive_address + 12, first);
    w_u32(primitive_address + 16, second);
    w_u32(primitive_address + 20, third);
    first = r_u32(0x8009FB9C);
    second = r_u32(0x8009FBA0);
    w_u32(primitive_address + 24, first);
    w_u32(primitive_address + 28, second);
    w_u16(primitive_address + 0x2E, 250);
    return 250;
}

uint32 sub_800CBF54(uint32 actor_address, uint32 incoming_result)
{
    uint32 primitive_address;

    FUNCTION_MARKER(0x800CBF54, "s19b");
    primitive_address = r_u32(actor_address + 0x2C);
    if (primitive_address)
    {
        incoming_result = sub_80018A6C(primitive_address);
        return sub_8001C65C(primitive_address, incoming_result);
    }
    return incoming_result;
}

uint32 sub_800D4BA0(uint32 actor_address, uint32 incoming_result)
{
    uint32 primitive_address;

    FUNCTION_MARKER(0x800D4BA0, "s19b");
    primitive_address = r_u32(actor_address + 0x38);
    if (primitive_address)
    {
        incoming_result = sub_80018A6C(primitive_address);
        return sub_8001C65C(primitive_address, incoming_result);
    }
    return incoming_result;
}

uint32 sub_800C8618(uint32 actor_address)
{
    FUNCTION_MARKER(0x800C8618, "s19b");
    return request_actor_destruction(actor_address);
}

uint32 sub_800D4E6C(uint32 resource, uint32 model_context)
{
    FUNCTION_MARKER(0x800D4E6C, "s19b");
    set_transform_matrix(xport_guest_ref(0x8009FB84));
    return sub_800D4E4C(resource, model_context);
}

sint32 sub_800DE7F8(sint32 current, sint32 target)
{
    FUNCTION_MARKER(0x800DE7F8, "s19b");
    return sub_800278D0(current, target);
}

sint32 sub_800DE838(sint32 current, sint32 target)
{
    FUNCTION_MARKER(0x800DE838, "s19b");
    return sub_80027930(current, target);
}

sint32 sub_800DE858(sint32 current, sint32 target, sint32 factor)
{
    FUNCTION_MARKER(0x800DE858, "s19b");
    return sub_800279EC(current, target, factor);
}

static sint32 sub_800DE818(sint32 current, sint32 target)
{
    FUNCTION_MARKER(0x800DE818, "s19b");
    return sub_800278FC(current, target);
}

sint32 sub_800C6AF4(void)
{
    FUNCTION_MARKER(0x800C6AF4, "s19b");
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

uint32 sub_800C6B74(uint32 actor_address)
{
    FUNCTION_MARKER(0x800C6B74, "s19b");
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
    sint32 mode = sub_800C6AF4();
    if (mode < 0) {
        return mode;
    }
    uint32 mode_offset = mode * 4;
    sint32 index = sub_800C6AB4(actor_address);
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

uint32 sub_800C6D30(uint32 actor_address)
{
    FUNCTION_MARKER(0x800C6D30, "s19b");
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

uint32 sub_800C6FA8(void)
{
    FUNCTION_MARKER(0x800C6FA8, "s19b");
    uint32 actor_address = actor_new(4, 0xA4);
    if (!actor_address) {
        return 0;
    }
    actor_set_named(actor_address, 0x800C6B74, 0x800C6D28, 0x800E0958);
    if ((sint32)sub_800C6D30(actor_address) < 0) {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800C7658(uint32 argument, uint32 context)
{
    FUNCTION_MARKER(0x800C7658, "s19b");
    uint32 actor_address = actor_new(5, 0x994);
    if (actor_address == 0) {
        return 0;
    }
    actor_set_named(actor_address, 0x800C701C, 0x800C75F8, 0x800E0974);
    if ((sint32)sub_800C73A0(actor_address, argument, context) < 0) {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800CBE44(uint32 argument, uint32 context)
{
    FUNCTION_MARKER(0x800CBE44, "s19b");
    uint32 actor_address = actor_new(5, 0x200);
    if (actor_address == 0) {
        return 0;
    }
    actor_set_named(actor_address, 0x800CB8F4, 0x800CBBB8, 0x800E0F94);
    if ((sint32)sub_800CBC98(actor_address, argument, context) < 0) {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

static uint32 sub_800D1020(uint32 argument, uint32 context)
{
    FUNCTION_MARKER(0x800D1020, "s19b");
    uint32 actor_address = actor_new(4, 0xC84);
    if (actor_address == 0) {
        return 0;
    }
    actor_set_named(actor_address, 0x800D06D0, 0x800D0BB4, 0x800E1034);
    if ((sint32)sub_800D0C9C(actor_address, argument, context) < 0) {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D5B20(uint32 argument, uint32 context)
{
    FUNCTION_MARKER(0x800D5B20, "s19b");
    uint32 actor_address = actor_new(6, 0x3FC);
    if (actor_address == 0) {
        return 0;
    }
    actor_set_named(actor_address, 0x800D50B0, 0x800D5608, 0x800E10F4);
    if ((sint32)sub_800D5720(actor_address, argument, context) < 0) {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D9F64(uint32 argument, uint32 context)
{
    FUNCTION_MARKER(0x800D9F64, "s19b");
    uint32 actor_address = actor_new(5, 0x3FC);
    if (actor_address == 0) {
        return 0;
    }
    actor_set_named(actor_address, 0x800D9688, 0x800D9A88, 0x800E11AC);
    if ((sint32)sub_800D9B50(actor_address, argument, context) < 0) {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800C8740(uint32 object_address)
{
    uint32 result;

    FUNCTION_MARKER(0x800C8740, "s19b");
    result = sub_800C86EC(object_address);
    result = sub_800C8E10(object_address, result);
    return sub_800C8638(object_address, result);
}

uint32 sub_800DC794(uint32 object_address)
{
    uint32 result;

    FUNCTION_MARKER(0x800DC794, "s19b");
    result = sub_800DC740(object_address);
    result = sub_800DCD74(object_address, result);
    return sub_800DC698(object_address, result);
}

uint32 sub_800CBED8(uint32 actor_address)
{
    uint32 counter;
    uint32 context;

    FUNCTION_MARKER(0x800CBED8, "s19b");
    counter = r_u32(actor_address + 0x38);
    context = r_u32(actor_address + 0x20);
    counter += 1;
    w_u32(0x800AE130, context);
    w_u32(actor_address + 0x38, counter);
    if (counter == 1)
        sub_800CAE24(actor_address + 0x24);
    if (counter == 2)
        sub_8007BAD4();
    if ((sint32)counter >= 30)
        return request_actor_destruction(actor_address);
    return 1;
}

uint32 sub_800C8B40(uint32 actor_address)
{
    uint32 value;

    FUNCTION_MARKER(0x800C8B40, "s19b");
    value = r_u32(actor_address + 0x964);
    w_u32(actor_address + 0x93C, 0x100);
    w_u32(actor_address + 0x94C, 2);
    w_u32(actor_address + 0x948, 1);
    w_u32(actor_address + 0x940, value);
    return 1;
}

uint32 sub_800D1588(uint32 source_address, uint32 destination_address)
{
    uint32 value;

    FUNCTION_MARKER(0x800D1588, "s19b");
    value = r_u16(source_address);
    w_u16(destination_address, value);
    value = r_u16(source_address + 4);
    w_u16(destination_address + 2, value);
    value = r_u16(source_address + 2);
    w_u16(destination_address + 4, value);
    return value;
}

uint32 sub_800D4AA4(uint32 actor_address, uint32 intensity, uint32 index)
{
    uint32 packet_address;

    FUNCTION_MARKER(0x800D4AA4, "s19b");
    packet_address = r_u32(actor_address + (index << 2) + 0x40);
    w_u8(packet_address + 4, intensity);
    w_u8(packet_address + 5, intensity);
    w_u8(packet_address + 6, intensity);
    return packet_address;
}

uint32 sub_800DBB50(uint32 actor_address)
{
    uint32 parent_address, value;
    sint32 parent_rotation;

    FUNCTION_MARKER(0x800DBB50, "s19b");
    parent_address = r_u32(actor_address + 0x20);
    parent_rotation = r_s16(parent_address + 10);
    value = r_u32(actor_address + 0x930);
    value -= parent_rotation;
    w_u16(actor_address + 0x7A2, value);
    w_u16(actor_address + 0x7AA, value);
    return value;
}

uint32 sub_800DBB74(uint32 actor_address)
{
    uint32 parent_address, value;
    sint32 parent_rotation;

    FUNCTION_MARKER(0x800DBB74, "s19b");
    parent_address = r_u32(actor_address + 0x20);
    value = r_u32(actor_address + 0x930);
    parent_rotation = r_s16(parent_address + 10);
    value += 0xCC0;
    value -= parent_rotation;
    w_u16(actor_address + 0x7A2, value);
    w_u16(actor_address + 0x7AA, value);
    return value;
}

uint32 sub_800DBB94(uint32 actor_address)
{
    uint32 parent_address, value;
    sint32 parent_rotation;

    FUNCTION_MARKER(0x800DBB94, "s19b");
    parent_address = r_u32(actor_address + 0x20);
    value = r_u32(actor_address + 0x930);
    parent_rotation = r_s16(parent_address + 10);
    value += 0x340;
    value -= parent_rotation;
    w_u16(actor_address + 0x7A2, value);
    w_u16(actor_address + 0x7AA, value);
    return value;
}

uint32 sub_800D32F0(uint32 argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D32F0, "s19b");
    actor_address = actor_new(5, 0x3EC);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D308C, 0x800D31A8, 0x800E109C);
    if ((sint32)sub_800D31E8(actor_address, argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D9604(uint32 argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D9604, "s19b");
    actor_address = actor_new(7, 0x2C);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D92C0, 0x800D94CC, 0x800E11A0);
    if ((sint32)sub_800D950C(actor_address, argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

static uint32 sub_800CDDCC(uint32 value)
{
    uint32 other, adjustment, sum, base, result;

    FUNCTION_MARKER(0x800CDDCC, "s19b");
    if ((sint32)value >= 0x100)
    {
        value = 0xFF;
    }
    other = r_u32(0x800E12FC);
    w_u32(0x800E12F8, value);
    sum = value + other;
    if ((sint32)sum >= 0x100)
    {
        adjustment = 0xFF - value;
        w_u32(0x800E1304, adjustment);
    }
    else
    {
        w_u32(0x800E1304, other);
    }
    adjustment = r_u32(0x800E1304);
    w_u32(0x800E1300, value + adjustment);
    base = r_u32(0x800E190C);
    result = base - (value << 1);
    w_u32(0x800E1914, result);
    return result;
}

uint32 sub_800CFC34(uint32 indices_address, uint32 output_address, uint32 count, uint32 flags_address)
{
    uint32 remaining, present, indices, flags, pointer, value, first, second;
    uint32 first_address, second_address, third_address, fourth_address;

    FUNCTION_MARKER(0x800CFC34, "s19b");
    remaining = count - 1;
    if ((sint32)remaining < 0)
    {
        return output_address;
    }
    do
    {
        present = r_u16(output_address);
        indices = r_u32(indices_address);
        if (present || (indices & 0x80808080))
        {
            flags = r_u32(flags_address);
            first_address = 0x1F800020 + ((indices << 2) & 0x1FC);
            second_address = 0x1F800020 + ((indices >> 6) & 0x1FC);
            third_address = 0x1F800020 + ((indices >> 14) & 0x1FC);
            fourth_address = 0x1F800020 + ((indices >> 22) & 0x1FC);
            if (flags & 0x80808080)
            {
                if (flags & (1U << 7))
                {
                    pointer = r_u32(output_address + 0x4);
                    value = r_u32(pointer);
                }
                else
                {
                    value = r_u32(first_address);
                }
                w_u32(output_address + 0x4, value);
                if (flags & (1U << 15))
                {
                    pointer = r_u32(output_address + 0x10);
                    value = r_u32(pointer);
                }
                else
                {
                    value = r_u32(second_address);
                }
                w_u32(output_address + 0x10, value);
                if (flags & (1U << 23))
                {
                    pointer = r_u32(output_address + 0x28);
                    value = r_u32(pointer);
                }
                else
                {
                    value = r_u32(third_address);
                }
                w_u32(output_address + 0x28, value);
                if (flags & (1U << 31))
                {
                    pointer = r_u32(output_address + 0x1C);
                    value = r_u32(pointer);
                }
                else
                {
                    value = r_u32(fourth_address);
                }
                w_u32(output_address + 0x1C, value);
            }
            else
            {
                first = r_u32(first_address);
                second = r_u32(second_address);
                w_u32(output_address + 4, first);
                w_u32(output_address + 0x10, second);
                first = r_u32(fourth_address);
                second = r_u32(third_address);
                w_u32(output_address + 0x1C, first);
                w_u32(output_address + 0x28, second);
            }
        }
        output_address += 0x34;
        indices_address += 4;
        remaining -= 1;
        flags_address += 4;
    } while ((sint32)remaining >= 0);
    return output_address;
}

uint32 sub_800D470C(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument)
{
    uint32 allocation, mode, packets_address, value;

    FUNCTION_MARKER(0x800D470C, "s19b");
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
    sub_800D3FB8(packets_address, actor_address, 1, 0, mode, 1);
    packets_address = r_u32(actor_address + 0x34);
    sub_800D3FB8(packets_address, actor_address, 1, 1, mode, 1);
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

static uint32 sub_800D4828(uint32 first_argument, uint32 second_argument, uint32 third_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D4828, "s19b");
    actor_address = actor_new(7, 0x80);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D4570, 0x800D46DC, 0x800E10D4);
    if ((sint32)sub_800D470C(actor_address, first_argument, second_argument, third_argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, 0xFFFFFFFF);
    return actor_address;
}

uint32 sub_800D48D8(uint32 saved_argument)
{
    uint32 actor_address, option_address, first_argument, second_argument, third_argument;

    FUNCTION_MARKER(0x800D48D8, "s19b");
    first_argument = 0;
    second_argument = 0;
    third_argument = 0;
    actor_address = actor_new(7, 0x80);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D4570, 0x800D46DC, 0x800E10D4);
    option_address = gcl_get_option(100);
    if (option_address)
    {
        first_argument = sub_800219DC(option_address);
        second_argument = sub_800219DC(option_address);
        third_argument = sub_800219DC(option_address);
    }
    if ((sint32)sub_800D470C(actor_address, first_argument, second_argument, third_argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, saved_argument);
    return actor_address;
}

uint32 sub_800D4570(uint32 actor_address)
{
    uint32 message_id, value, buffer_index, packet_address, ordering_table;
    uint32 first_mode, second_mode, index, packet_tag, head_tag;
    sint32 mode;

    FUNCTION_MARKER(0x800D4570, "s19b");
    message_id = r_u32(actor_address + 0x20);
    if (message_id != 0xFFFFFFFF && sub_80027864(actor_address, message_id, 0x3223))
    {
        return request_actor_destruction(actor_address);
    }
    value = r_u32(actor_address + 0x5C) + 1;
    w_u32(actor_address + 0x5C, value);
    sub_800D3E18();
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
    sub_800D3FB8(packet_address, actor_address, 0, buffer_index, first_mode, second_mode);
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

uint32 sub_800D3E18(void)
{
    uint32 buffer_index, first_packet, second_packet, third_packet, ordering_table;
    uint32 secondary_table, packet_tag, head_tag, code, result;

    FUNCTION_MARKER(0x800D3E18, "s19b");
    buffer_index = r_u32(0x800AE0A0);
    first_packet = 0x800E1958 + (buffer_index << 4);
    ordering_table = r_u32(0x800B416C + (buffer_index << 2));
    sub_800E0274(first_packet);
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
    second_packet = 0x800E1978 + (((buffer_index << 1) + buffer_index) << 2);
    w_u32(ordering_table + 0x3FC, (head_tag & 0xFF000000) | (first_packet & 0xFFFFFF));
    sub_800931A4(second_packet, 1);
    packet_tag = r_u32(second_packet);
    head_tag = r_u32(ordering_table + 0x3FC);
    buffer_index = r_u32(0x800AE0A0);
    third_packet = 0x800E1998 + (((buffer_index << 1) + buffer_index) << 2);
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

static uint32 sub_800D4EEC_s19b(uint32 object_address, uint32 record_address)
{
    uint32 light_count, result;

    FUNCTION_MARKER(0x800D4EEC, "s19b");
    light_count = r_u32(record_address);
    result = sub_80033DE8(object_address, record_address + 4, light_count);
    return sub_800D5620(object_address, result);
}
