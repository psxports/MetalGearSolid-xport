#include "s07b.h"
#include "../batch.h"
#include <stdlib.h>
#include <string.h>

uint32 sub_800E45A4(uint32 option)
{
    FUNCTION_MARKER(0x800E45A4, "s07b");
    return gcl_option_integer_or(option & 0xFF, 0);
}

uint32 sub_800E45C8(uint32 option, uint32 default_value)
{
    uint32 parameter_address;

    FUNCTION_MARKER(0x800E45C8, "s07b");
    parameter_address = gcl_get_option(option & 0xFF);
    if (parameter_address)
        return gcl_parameter_to_int(parameter_address) & 0xFFFF;
    return default_value & 0xFFFF;
}

uint32 sub_800E4610(uint32 option)
{
    FUNCTION_MARKER(0x800E4610, "s07b");
    return sub_800E45C8(option & 0xFF, 0) & 0xFFFF;
}

uint32 sub_800E4634(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address)
{
    uint32 parameter_address;

    FUNCTION_MARKER(0x800E4634, "s07b");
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

uint32 sub_800E46B4(uint32 option, uint32 vector_address)
{
    FUNCTION_MARKER(0x800E46B4, "s07b");
    return sub_800E4634(option & 0xFF, 0, 0, 0, vector_address);
}

uint32 sub_800E46E4(uint32 message_id, uint32 candidate_count, uint32 codes_address)
{
    uint32 message_storage;
    uint32 message_address;
    uint32 remaining;
    uint32 code;
    uint32 index;
    uint32 result;

    FUNCTION_MARKER(0x800E46E4, "s07b");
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
                w_u32(0x800E8CC0, r_u16(message_address + 6));
            }
        }
        --remaining;
        message_address += 20;
    }
    return result;
}

uint32 sub_800E4794(void)
{
    FUNCTION_MARKER(0x800E4794, "s07b");
    return r_u32(0x800E8CC0);
}

uint32 sub_800E47D4(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address)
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

    FUNCTION_MARKER(0x800E47D4, "s07b");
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

uint32 sub_800E4A94(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result)
{
    uint32 entry_address;
    uint32 index;
    uint32 resource_address;
    uint32 result;

    FUNCTION_MARKER(0x800E4A94, "s07b");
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

sint32 sub_800E50A8(uint32 actor_address, uint32 flags, uint32 duration)
{
    uint32 packets_address;
    uint32 draw_mode;
    uint32 first_word;
    uint32 second_word;
    uint32 third_word;
    uint32 fourth_word;
    uint32 brightness;

    FUNCTION_MARKER(0x800E50A8, "s07b");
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

uint32 sub_800E4E1C(uint32 actor_address)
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

    FUNCTION_MARKER(0x800E4E1C, "s07b");
    if (r_u32(0x800AE0A8) == 0)
    {
        message = sub_800E46E4(r_u16(actor_address + 0x20), 2, 0x800C60A8);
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

uint32 sub_800E51D4(uint32 flags, uint32 duration)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800E51D4, "s07b");
    actor_address = actor_new(3, 60);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E4E1C, 0x800E5078, 0x800E85F8);
    if (sub_800E50A8(actor_address, flags, duration) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, 0x62FE);
    return actor_address;
}

uint32 sub_800E5274(uint32 message_id)
{
    uint32 actor_address;
    uint32 flags;
    uint32 duration;

    FUNCTION_MARKER(0x800E5274, "s07b");
    actor_address = actor_new(3, 60);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E4E1C, 0x800E5078, 0x800E85F8);
    flags = sub_800E45A4(109);
    duration = sub_800E45A4(115);
    if (sub_800E50A8(actor_address, flags, duration) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, message_id);
    return actor_address;
}

sint32 sub_800E6278(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 packets_address;
    uint32 source_address;
    uint32 destination_address;
    uint32 first_word, second_word, third_word, fourth_word;
    uint32 color;

    FUNCTION_MARKER(0x800E6278, "s07b");
    packets_address = allocate_heap2_block(224);
    w_u32(actor_address + 0x30, packets_address);
    if (packets_address == 0)
        report_assertion(0x800E862C, 195);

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

uint32 sub_800E6544(uint32 time_value, uint32 enable_value)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800E6544, "s07b");
    actor_address = actor_new(3, 84);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E5EA8, 0x800E6248, 0x800E862C);
    if (sub_800E6278(actor_address, time_value, enable_value) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, 0x7A05);
    return actor_address;
}

uint32 sub_800E65F0(uint32 message_id)
{
    uint32 actor_address;
    uint32 time_value;
    uint32 enable_value;

    FUNCTION_MARKER(0x800E65F0, "s07b");
    actor_address = actor_new(3, 84);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E5EA8, 0x800E6248, 0x800E862C);
    time_value = sub_800E45A4(116);
    enable_value = sub_800E45A4(101);
    if (sub_800E6278(actor_address, time_value, enable_value) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, message_id);
    return actor_address;
}

uint32 sub_800E5EA8(uint32 actor_address)
{
    uint32 message, state, ordering_address, frame, packets_address;
    uint32 field_address, threshold, progress, product, divisor, brightness;
    uint32 colors[2];
    uint32 index, packet_address, packet_tag, head, linked, color, frame_offset;
    uint32 result, remaining;

    FUNCTION_MARKER(0x800E5EA8, "s07b");
    if (r_u32(0x800AE0A8) == 0)
    {
        message = sub_800E46E4(r_u16(actor_address + 0x20), 2, 0x800C60AC);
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

uint32 sub_800E05B8(uint32 unused_parameter, uint32 vector_address)
{
    uint32 count;
    uint32 parameter_address;

    FUNCTION_MARKER(0x800E05B8, "s07b");
    count = 0;
    while ((parameter_address = gcl_next_parameter()) != 0)
    {
        gcl_parameter_to_vector(parameter_address, vector_address);
        vector_address += 8;
        ++count;
    }
    return count;
}

uint32 sub_800E234C(uint32 unused_parameter, uint32 vector_address)
{
    uint32 count;
    uint32 parameter_address;

    FUNCTION_MARKER(0x800E234C, "s07b");
    count = 0;
    while ((parameter_address = gcl_next_parameter()) != 0)
    {
        gcl_parameter_to_vector(parameter_address, vector_address);
        vector_address += 8;
        ++count;
    }
    return count;
}

sint32 sub_800E23A4(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 parameter_address, value, packets_address, mode;
    uint32 first_word, second_word, third_word, fourth_word;

    FUNCTION_MARKER(0x800E23A4, "s07b");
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
        sub_800E234C(parameter_address, actor_address + 0x44);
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

uint32 sub_800E2848(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800E2848, "s07b");
    actor_address = actor_new(3, 0x70);
    if (!actor_address)
        return 0;
    actor_set_named(actor_address, 0x800E2020, 0x800E2314, 0x800E85CC);
    if (sub_800E23A4(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800E2314(uint32 actor_address, uint32 incoming_result)
{
    uint32 block_address;
    uint32 result;

    FUNCTION_MARKER(0x800E2314, "s07b");
    block_address = r_u32(actor_address + 0x20);
    result = incoming_result;
    if (block_address != 0)
        result = defer_heap2_block_free(block_address);
    w_u32(0x800C60A0, 0);
    return result;
}

uint32 sub_800E1E48(uint32 actor_address)
{
    uint32 result, elapsed, duration, index, progress, divisor, product;
    uint32 frame, packets_address;
    sint32 target, start;
    uint16 colors[3];

    FUNCTION_MARKER(0x800E1E48, "s07b");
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

uint32 sub_800DE368(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800DE368, "s07b");
    actor_address = actor_new(4, 0xE84);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800DD438, 0x800DDECC, 0x800E846C);
    if ((sint32)sub_800DE088(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800DE668(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800DE668, "s07b");
    actor_address = actor_new(5, 0x2C);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800DE3FC, 0x800DE498, 0x800E847C);
    if ((sint32)sub_800DE560(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800E682C(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800E682C, "s07b");
    actor_address = actor_new(5, 0x3C);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E669C, 0x800E66F4, 0x800E8638);
    if ((sint32)sub_800E671C(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800E6E5C(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800E6E5C, "s07b");
    actor_address = actor_new(7, 0x40);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E68C0, 0x800E6BC8, 0x800E8650);
    if ((sint32)sub_800E6BF8(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800E54B8(uint32 actor_address)
{
    uint32 parameter, value, flags, count;

    FUNCTION_MARKER(0x800E54B8, "s07b");
    if (gcl_get_option(0x6D))
    {
        parameter = gcl_next_parameter();
        value = gcl_parameter_to_int(parameter);
        w_u32(actor_address + 0x20, value);
    }
    if (gcl_get_option(0x65))
    {
        parameter = gcl_next_parameter();
        value = gcl_parameter_to_int(parameter);
        w_u32(actor_address + 0x2C, value);
    }
    if (gcl_get_option(0x63))
    {
        parameter = gcl_next_parameter();
        value = gcl_parameter_to_int(parameter);
    }
    else
        value = 8;
    w_u32(actor_address + 0x24, value);
    if (gcl_get_option(0x6C))
    {
        parameter = gcl_next_parameter();
        value = gcl_parameter_to_int(parameter);
    }
    else
    {
        value = (uint32)r_s16(0x800B752E);
        parameter = r_u32(actor_address + 0x20);
        value = parameter - value;
    }
    w_u32(actor_address + 0x34, value);
    flags = r_u32(0x800ADB44);
    count = r_u32(actor_address + 0x24);
    w_u32(actor_address + 0x28, count);
    w_u32(0x800ADB44, flags | 0x10008000);
    return 0;
}

uint32 sub_800E55B8(uint32 unused_argument, uint32 unused_context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800E55B8, "s07b");
    actor_address = actor_new(2, 0x3C);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E5320, 0x800E5494, 0x800E8604);
    if ((sint32)sub_800E54B8(actor_address) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800E5B0C(uint32 actor_address, uint32 unused_argument, uint32 unused_context)
{
    uint32 count, allocation_size, records, cursor, remaining, parameter;
    uint32 x, y, value, texture;

    FUNCTION_MARKER(0x800E5B0C, "s07b");
    count = gcl_option_integer_or(0x6E, 1);
    allocation_size = ((count << 5) + count) << 2;
    w_u32(actor_address + 0x24, count);
    records = allocate_heap2_block(allocation_size);
    w_u32(actor_address + 0x20, records);
    if (records == 0)
        return 0xFFFFFFFF;
    if (gcl_get_option(0x64) == 0)
        return 0xFFFFFFFF;
    remaining = r_u32(actor_address + 0x24);
    if ((sint32)remaining <= 0)
        return 0;
    cursor = records + 0x78;
    do
    {
        --remaining;
        parameter = gcl_next_parameter();
        x = gcl_parameter_to_int(parameter);
        parameter = gcl_next_parameter();
        y = gcl_parameter_to_int(parameter);
        parameter = gcl_next_parameter();
        value = gcl_parameter_to_int(parameter);
        w_u32(cursor - 4, value << 1);
        parameter = gcl_next_parameter();
        value = gcl_parameter_to_int(parameter);
        w_u32(cursor, value - 0x10);
        parameter = gcl_next_parameter();
        value = gcl_parameter_to_int(parameter);
        texture = find_texture(value);
        sub_800E564C(records, x, y, texture, texture);
        cursor += 0x84;
        records += 0x84;
    } while ((sint32)remaining > 0);
    return 0;
}

uint32 sub_800E5C30(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800E5C30, "s07b");
    actor_address = actor_new(3, 0x28);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E5A20, 0x800E5ADC, 0x800E8624);
    if ((sint32)sub_800E5B0C(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800E564C(uint32 record_address, uint32 x, uint32 y, uint32 first_texture, uint32 second_texture)
{
    uint32 a, b, c, d, texture_page, offset;

    FUNCTION_MARKER(0x800E564C, "s07b");
    SetSprt(psx_addr(record_address + 8, 20));
    SetSemiTrans(psx_addr(record_address + 8, 20), 1);
    w_u8(record_address + 0xC, 0);
    w_u8(record_address + 0xD, 0);
    w_u8(record_address + 0xE, 0);
    w_u16(record_address + 0x10, x);
    w_u16(record_address + 0x12, y);
    w_u8(record_address + 0x14, r_u8(second_texture + 8));
    w_u8(record_address + 0x15, r_u8(second_texture + 9));
    w_u16(record_address + 0x18, r_u8(second_texture + 0xA) + 1);
    w_u16(record_address + 0x1A, r_u8(second_texture + 0xB) + 1);
    w_u16(record_address + 0x16, r_u16(second_texture + 6));
    a = r_u32(record_address + 8);
    b = r_u32(record_address + 0xC);
    c = r_u32(record_address + 0x10);
    d = r_u32(record_address + 0x14);
    w_u32(record_address + 0x24, a);
    w_u32(record_address + 0x28, b);
    w_u32(record_address + 0x2C, c);
    w_u32(record_address + 0x30, d);
    a = r_u32(record_address + 0x18);
    w_u32(record_address + 0x34, a);
    w_u8(record_address + 0x30, r_u8(first_texture + 8));
    w_u8(record_address + 0x31, r_u8(first_texture + 9));
    w_u16(record_address + 0x34, r_u8(first_texture + 0xA) + 1);
    w_u16(record_address + 0x36, r_u8(first_texture + 0xB) + 1);
    w_u16(record_address + 0x32, r_u16(first_texture + 6));
    texture_page = (r_u16(first_texture + 4) & 0xFF9F) | 0x20;
    SetDrawMode1(psx_addr(record_address + 0x1C, 8), 0, 1, texture_page);
    texture_page = (r_u16(second_texture + 4) & 0xFF9F) | 0x40;
    SetDrawMode1(psx_addr(record_address, 8), 0, 1, texture_page);
    MargePrim(record_address, record_address + 8);
    MargePrim(record_address + 0x1C, record_address + 0x24);
    MargePrim(record_address, record_address + 0x1C);
    for (offset = 0; offset != 0x30; offset += 0x10)
    {
        a = r_u32(record_address + offset);
        b = r_u32(record_address + offset + 4);
        c = r_u32(record_address + offset + 8);
        d = r_u32(record_address + offset + 0xC);
        w_u32(record_address + offset + 0x38, a);
        w_u32(record_address + offset + 0x3C, b);
        w_u32(record_address + offset + 0x40, c);
        w_u32(record_address + offset + 0x44, d);
    }
    a = r_u32(record_address + 0x30);
    b = r_u32(record_address + 0x34);
    w_u32(record_address + 0x68, a);
    w_u32(record_address + 0x6C, b);
    w_u32(record_address + 0x70, 0);
    w_u32(record_address + 0x80, 0);
    w_u32(record_address + 0x7C, 0);
    return a;
}

uint32 sub_800E5A20(uint32 actor_address)
{
    uint32 records, index, remaining, ordering_table, finished, state, count;

    FUNCTION_MARKER(0x800E5A20, "s07b");
    records = r_u32(actor_address + 0x20);
    index = r_u32(0x800AE0A0);
    remaining = r_u32(actor_address + 0x24);
    ordering_table = r_u32(0x800B4358 + (index << 2));
    finished = 0;
    while ((sint32)remaining > 0)
    {
        sub_800E5830(ordering_table, records);
        state = r_u32(records + 0x70);
        if (state == 4)
            ++finished;
        --remaining;
        records += 0x84;
    }
    count = r_u32(actor_address + 0x24);
    if (finished == count)
        return request_actor_destruction(actor_address);
    return count;
}

uint32 sub_800E5830(uint32 ordering_table, uint32 record_address)
{
    uint32 color, intensity, state, timer, delta, duration;
    uint32 index, packet, packet_color, tag, table_tag, result;

    FUNCTION_MARKER(0x800E5830, "s07b");
    color = 0;
    if (r_u32(0x800AE0A8) != 0)
    {
        intensity = r_u32(record_address + 0x80);
        color = intensity | (intensity << 8) | (intensity << 16);
    }
    else
    {
        state = r_u32(record_address + 0x70);
        switch (state)
        {
        case 0:
            timer = r_u32(record_address + 0x74);
            delta = r_u32(0x800AE0A4);
            timer -= delta;
            w_u32(record_address + 0x74, timer);
            if ((sint32)timer <= 0)
            {
                w_u32(record_address + 0x74, 0x10);
                state = r_u32(record_address + 0x70);
                w_u32(record_address + 0x80, 0);
                w_u32(record_address + 0x7C, 1);
                w_u32(record_address + 0x70, state + 1);
            }
            break;
        case 1:
            intensity = r_u32(record_address + 0x80);
            timer = r_u32(record_address + 0x74);
            intensity += 8;
            --timer;
            w_u32(record_address + 0x74, timer);
            if ((sint32)intensity > 0x80)
                intensity = 0x80;
            timer = r_u32(record_address + 0x74);
            w_u32(record_address + 0x80, intensity);
            color = intensity | (intensity << 8) | (intensity << 16);
            if ((sint32)timer <= 0)
            {
                duration = r_u32(record_address + 0x78);
                state = r_u32(record_address + 0x70);
                w_u32(record_address + 0x74, duration << 1);
                w_u32(record_address + 0x70, state + 1);
            }
            break;
        case 2:
            color = 0x808080;
            timer = r_u32(record_address + 0x74);
            delta = r_u32(0x800AE0A4);
            timer -= delta;
            w_u32(record_address + 0x74, timer);
            if ((sint32)timer <= 0)
            {
                w_u32(record_address + 0x74, 0x10);
                state = r_u32(record_address + 0x70);
                w_u32(record_address + 0x80, 0x80);
                w_u32(record_address + 0x70, state + 1);
            }
            break;
        case 3:
            intensity = r_u32(record_address + 0x80);
            timer = r_u32(record_address + 0x74);
            intensity -= 8;
            --timer;
            w_u32(record_address + 0x74, timer);
            if ((sint32)intensity < 0)
                intensity = 0;
            timer = r_u32(record_address + 0x74);
            w_u32(record_address + 0x80, intensity);
            color = intensity | (intensity << 8) | (intensity << 16);
            if ((sint32)timer <= 0)
            {
                state = r_u32(record_address + 0x70);
                w_u32(record_address + 0x7C, 0);
                w_u32(record_address + 0x70, state + 1);
            }
            break;
        default:
            break;
        }
    }
    result = r_u32(record_address + 0x7C);
    if (result == 0)
        return result;
    index = r_u32(0x800AE0A0);
    packet = record_address + (((index << 3) - index) << 3);
    packet_color = r_u32(packet + 0xC);
    tag = r_u32(packet);
    color |= packet_color & 0xFF000000;
    w_u32(packet + 0xC, color);
    w_u32(packet + 0x28, color);
    table_tag = r_u32(ordering_table);
    tag = (tag & 0xFF000000) | (table_tag & 0xFFFFFF);
    w_u32(packet, tag);
    table_tag = r_u32(ordering_table);
    result = (table_tag & 0xFF000000) | (packet & 0xFFFFFF);
    w_u32(ordering_table, result);
    return result;
}

uint32 sub_800E5CC4(uint32 actor_address)
{
    uint32 index, record_address, ordering_table, state;

    FUNCTION_MARKER(0x800E5CC4, "s07b");
    index = r_u32(0x800AE0A0);
    record_address = r_u32(actor_address + 0x20);
    ordering_table = r_u32(0x800B4358 + (index << 2));
    sub_800E5830(ordering_table, record_address);
    state = r_u32(record_address + 0x70);
    if (state == 4)
        return request_actor_destruction(actor_address);
    return 4;
}

uint32 sub_800E5D5C(uint32 x, uint32 y, uint32 delay, uint32 duration, uint32 first_texture, uint32 second_texture)
{
    uint32 actor_address, record_address;

    FUNCTION_MARKER(0x800E5D5C, "s07b");
    actor_address = actor_new(3, 0x24);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E5CC4, 0x800E5D2C, 0x800E8624);
    record_address = allocate_heap2_block(0x84);
    w_u32(actor_address + 0x20, record_address);
    if (record_address == 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(record_address + 0x74, delay << 1);
    w_u32(record_address + 0x78, duration - 0x10);
    if ((first_texture & 0xFFFF0000) == 0)
    {
        first_texture = find_texture(first_texture);
        second_texture = find_texture(second_texture);
    }
    sub_800E564C(record_address, x, y, first_texture, second_texture);
    return actor_address;
}

uint32 sub_800E5E80(uint32 x, uint32 y, uint32 delay, uint32 duration, uint32 texture)
{
    FUNCTION_MARKER(0x800E5E80, "s07b");
    return sub_800E5D5C(x, y, delay, duration, texture, texture);
}

uint32 sub_800E78B8(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800E78B8, "s07b");
    actor_address = actor_new(5, 0x34);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E76BC, 0x800E7734, 0x800E8660);
    if ((sint32)sub_800E77E8(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800E7638(uint32 actor_address)
{
    uint32 parameter, value;

    FUNCTION_MARKER(0x800E7638, "s07b");
    parameter = gcl_get_option(0x63);
    if (parameter == 0)
        return 0xFFFFFFFF;
    parameter = gcl_next_parameter();
    gcl_parameter_to_vector(parameter, actor_address + 0x20);
    parameter = gcl_next_parameter();
    gcl_parameter_to_vector(parameter, actor_address + 0x28);
    value = gcl_option_integer_or(0x61, 0x140);
    w_u32(actor_address + 0x30, value);
    value = sub_800E45A4(0x6D);
    w_u32(actor_address + 0x34, value);
    return 0;
}

uint32 sub_800E77E8(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 value, child;

    FUNCTION_MARKER(0x800E77E8, "s07b");
    (void)context;
    w_u32(actor_address + 0x20, argument);
    w_u32(actor_address + 0x28, 1);
    value = sub_800E45A4(0x74);
    w_u32(actor_address + 0x2C, value);
    value = sub_800E45A4(0x65);
    w_u32(actor_address + 0x30, value);
    child = actor_new(2, 0x40);
    w_u32(actor_address + 0x24, child);
    if (child == 0)
        return 0xFFFFFFFF;
    actor_set_named(child, 0x800E7534, 0x800E7628, 0x800E8660);
    sub_800E7638(child);
    w_u32(child + 0x38, actor_address + 0x2C);
    w_u32(child + 0x3C, actor_address + 0x28);
    w_u32(actor_address + 0x28, 0);
    return 0;
}

uint32 sub_800E7734(uint32 actor_address)
{
    uint32 owned, child, flags, state, holder, object_address, value, result;

    FUNCTION_MARKER(0x800E7734, "s07b");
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

uint32 sub_800E76BC(uint32 actor_address)
{
    uint32 message_id, selection, result, procedure;

    FUNCTION_MARKER(0x800E76BC, "s07b");
    message_id = r_u16(actor_address + 0x20);
    selection = sub_800E46E4(message_id, 1, 0x800C60D4);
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

uint32 sub_800E1AEC(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800E1AEC, "s07b");
    actor_address = actor_new(4, 0x3C0);
    if (!actor_address)
        return 0;
    actor_set_named(actor_address, 0x800E1038, 0x800E1634, 0x800E8584);
    if ((sint32)sub_800E1744(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800E1744(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 parameter_address, value;

    FUNCTION_MARKER(0x800E1744, "s07b");
    w_u32(actor_address + 0x3B0, 0);
    w_u32(actor_address + 0x48, 0);
    w_u32(actor_address + 0x3AC, 0xFF);
    w_u32(actor_address + 0x24, argument);
    w_u32(actor_address + 0x20, context);
    w_u32(0x800AE130, context);
    parameter_address = gcl_get_option(0x62);
    if (!parameter_address)
        return 0xFFFFFFFF;
    sub_800E05B8(parameter_address, actor_address + 0x34);
    parameter_address = gcl_get_option(0x68);
    if (parameter_address)
        value = sub_800219DC(parameter_address);
    else
        value = 0;
    w_u32(actor_address + 0x44, value);
    value = sub_800E1674(actor_address);
    return (sint32)value < 0 ? 0xFFFFFFFF : 0;
}

uint32 sub_800E06BC(uint32 actor_address, uint32 packet_address, uint32 count, uint32 texture_address, uint32 incoming_result)
{
    uint32 remaining, x, width, y, height, right, bottom, clut, result;

    FUNCTION_MARKER(0x800E06BC, "s07b");
    remaining = count - 1;
    if ((sint32)remaining < 0)
        return incoming_result;
    do
    {
        w_u8(packet_address + 3, 9);
        w_u8(packet_address + 7, 0x2E);
        if (r_u32(actor_address + 0x3BC) == 1)
        {
            w_u8(packet_address + 4, 150);
            w_u8(packet_address + 5, 150);
            w_u8(packet_address + 6, 250);
        }
        else
        {
            w_u8(packet_address + 4, 80);
            w_u8(packet_address + 5, 80);
            w_u8(packet_address + 6, 80);
        }
        x = r_u8(texture_address + 8);
        width = r_u8(texture_address + 10);
        y = r_u8(texture_address + 9);
        height = r_u8(texture_address + 11);
        right = x + width;
        w_u8(packet_address + 13, y);
        w_u8(packet_address + 21, y);
        bottom = y + height;
        w_u8(packet_address + 12, x);
        w_u8(packet_address + 20, right);
        w_u8(packet_address + 28, x);
        w_u8(packet_address + 29, bottom);
        w_u8(packet_address + 36, right);
        w_u8(packet_address + 37, bottom);
        result = r_u16(texture_address + 4);
        --remaining;
        w_u16(packet_address + 22, result);
        result = r_u16(packet_address + 22);
        clut = r_u16(texture_address + 6);
        result |= 0x20;
        w_u16(packet_address + 14, clut);
        w_u16(packet_address + 22, result);
        packet_address += 0x28;
    } while ((sint32)remaining >= 0);
    return result;
}

uint32 sub_800E1674(uint32 actor_address)
{
    uint32 texture_address, primitive_address, packet_address, result;

    FUNCTION_MARKER(0x800E1674, "s07b");
    texture_address = sub_8001E310(string_code(0x800E857C));
    if (!texture_address)
        return 0xFFFFFFFF;
    primitive_address = sub_8001C50C(18, 17, 0, actor_address + 0xD4, 0);
    if (primitive_address)
    {
        sub_800189C0(primitive_address);
        w_u16(primitive_address + 0x28, r_u32(0x800AE130));
    }
    w_u32(actor_address + 0x30, primitive_address);
    if (!primitive_address)
        return 0xFFFFFFFF;
    packet_address = r_u32(primitive_address + 0x40);
    w_u16(primitive_address + 0x2E, 200);
    result = sub_800E06BC(actor_address, packet_address, 17, texture_address, 200);
    packet_address = r_u32(primitive_address + 0x44);
    sub_800E06BC(actor_address, packet_address, 17, texture_address, result);
    return 0;
}

uint32 sub_800E077C(uint32 actor_address, uint32 first_address, uint32 second_address)
{
    uint32 mode, index, value, group, word;
    uint32 source_address, destination_address, address, left_address;
    uint32 lane, right, mask, values[2];
    sint32 upper, lower;

    FUNCTION_MARKER(0x800E077C, "s07b");
    mode = r_u32(actor_address + 0x3BC);
    for (index = 0; index < 5; ++index)
    {
        if (mode == 1)
        {
            value = sub_800176DC(32);
            value += r_u32(actor_address + 0x3B8);
        }
        else
            value = sub_800176AC(4096);
        w_u16(actor_address + 0x31C + index * 8, value);
        value = sub_800176AC(4096);
        w_u16(actor_address + 0x33E + index * 8, value);
        value = sub_800176AC(4096);
        w_u32(actor_address + 0x360 + index * 16, value);
    }
    upper = r_s16(actor_address + 0x34E);
    lower = r_s16(actor_address + 0x346);
    if (upper < lower)
        w_u16(actor_address + 0x346, upper);
    upper = r_s16(actor_address + 0x356);
    lower = r_s16(actor_address + 0x346);
    if (upper < lower)
        w_u16(actor_address + 0x346, upper);
    upper = r_s16(actor_address + 0x356);
    lower = r_s16(actor_address + 0x34E);
    if (upper < lower)
        w_u16(actor_address + 0x34E, upper);
    for (group = 0; group < 4; ++group)
    {
        if (group == 0)
        {
            source_address = first_address;
            destination_address = actor_address + 0x2F4;
        }
        else if (group == 1)
        {
            source_address = second_address;
            destination_address = actor_address + 0x2FC;
        }
        else if (group == 2)
        {
            source_address = actor_address + 0x2F4;
            destination_address = actor_address + 0x4C;
        }
        else
        {
            source_address = actor_address + 0x2FC;
            destination_address = actor_address + 0xCC;
        }
        for (word = 0; word < 2; ++word)
        {
            address = source_address + word * 4;
            left_address = address + 3;
            lane = left_address & 3;
            value = r_masked_u32(left_address & 0xFFFFFFFC, (1 << (lane + 1)) - 1);
            value <<= (3 - lane) * 8;
            lane = address & 3;
            right = r_masked_u32(address & 0xFFFFFFFC, (0xF << lane) & 0xF);
            mask = 0xFFFFFFFF >> (lane * 8);
            values[word] = (value & ~mask) | (right >> (lane * 8));
        }
        for (word = 0; word < 2; ++word)
        {
            address = destination_address + word * 4;
            left_address = address + 3;
            lane = left_address & 3;
            w_masked_u32(left_address & 0xFFFFFFFC, values[word] >> ((3 - lane) * 8), (1 << (lane + 1)) - 1);
            lane = address & 3;
            w_masked_u32(address & 0xFFFFFFFC, values[word] << (lane * 8), (0xF << lane) & 0xF);
        }
    }
    w_u16(actor_address + 0x33E, 0);
    w_u16(actor_address + 0x35E, 0x1000);
    w_u32(actor_address + 0x360, 0);
    w_u32(actor_address + 0x3A0, 0);
    return 0x1000;
}

uint32 sub_800E095C(uint32 actor_address)
{
    uint32 endpoint, random_fraction, height_fraction, product, z_product;
    uint32 output_address, group, word, source_address, destination_address;
    uint32 address, left_address, lane, value, right, mask, values[2];
    sint32 upper, lower, lower_z, upper_z, delta;

    FUNCTION_MARKER(0x800E095C, "s07b");
    for (endpoint = 0; endpoint < 2; ++endpoint)
    {
        output_address = actor_address + 0x2F4 + endpoint * 8;
        random_fraction = sub_800176AC(256);
        upper = r_s16(actor_address + 0x3C);
        lower = r_s16(actor_address + 0x34);
        product = (uint32)(upper - lower) * random_fraction;
        delta = (sint32)product >> 8;
        w_u16(output_address, lower + delta);
        height_fraction = sub_800176AC(256);
        product = r_u32(actor_address + 0x44) * height_fraction;
        lower_z = r_s16(actor_address + 0x38);
        upper_z = r_s16(actor_address + 0x40);
        z_product = (uint32)(upper_z - lower_z) * random_fraction;
        value = r_u16(actor_address + 0x36);
        delta = (sint32)product >> 8;
        w_u16(output_address + 2, value + delta);
        delta = (sint32)z_product >> 8;
        w_u16(output_address + 4, lower_z + delta);
    }
    for (group = 0; group < 2; ++group)
    {
        source_address = actor_address + 0x2F4 + group * 8;
        destination_address = actor_address + 0x304 + group * 8;
        for (word = 0; word < 2; ++word)
        {
            address = source_address + word * 4;
            left_address = address + 3;
            lane = left_address & 3;
            value = r_masked_u32(left_address & 0xFFFFFFFC, (1 << (lane + 1)) - 1);
            value <<= (3 - lane) * 8;
            lane = address & 3;
            right = r_masked_u32(address & 0xFFFFFFFC, (0xF << lane) & 0xF);
            mask = 0xFFFFFFFF >> (lane * 8);
            values[word] = (value & ~mask) | (right >> (lane * 8));
        }
        for (word = 0; word < 2; ++word)
        {
            address = destination_address + word * 4;
            left_address = address + 3;
            lane = left_address & 3;
            w_masked_u32(left_address & 0xFFFFFFFC, values[word] >> ((3 - lane) * 8), (1 << (lane + 1)) - 1);
            lane = address & 3;
            w_masked_u32(address & 0xFFFFFFFC, values[word] << (lane * 8), (0xF << lane) & 0xF);
        }
    }
    return sub_800E077C(actor_address, actor_address + 0x304, actor_address + 0x30C);
}

uint32 sub_800DCE48(uint32 actor_address)
{
    FUNCTION_MARKER(0x800DCE48, "s07b");
    return sub_800CB064(actor_address);
}

uint32 sub_800E1C54(uint32 position_address, uint32 direction_address, uint32 parameter)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800E1C54, "s07b");
    actor_address = actor_new(4, 0x3C0);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800E1038, 0x800E1634, 0x800E8584);
    if ((sint32)sub_800E194C(actor_address, position_address, direction_address, parameter) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}
