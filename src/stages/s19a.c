#include "s19a.h"
#include "../batch.h"
#include <stdlib.h>
#include <string.h>

uint32 sub_800DB81C(uint32 option)
{
    FUNCTION_MARKER(0x800DB81C, "s19a");
    return gcl_option_integer_or(option & 0xFF, 0);
}

uint32 sub_800DB840(uint32 option, uint32 default_value)
{
    uint32 parameter_address;

    FUNCTION_MARKER(0x800DB840, "s19a");
    parameter_address = gcl_get_option(option & 0xFF);
    if (parameter_address)
        return gcl_parameter_to_int(parameter_address) & 0xFFFF;
    return default_value & 0xFFFF;
}

uint32 sub_800DB888(uint32 option)
{
    FUNCTION_MARKER(0x800DB888, "s19a");
    return sub_800DB840(option & 0xFF, 0) & 0xFFFF;
}

uint32 sub_800DB8AC(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address)
{
    uint32 parameter_address;

    FUNCTION_MARKER(0x800DB8AC, "s19a");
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

uint32 sub_800DB92C(uint32 option, uint32 vector_address)
{
    FUNCTION_MARKER(0x800DB92C, "s19a");
    return sub_800DB8AC(option & 0xFF, 0, 0, 0, vector_address);
}

uint32 sub_800DB95C(uint32 message_id, uint32 candidate_count, uint32 codes_address)
{
    uint32 message_storage;
    uint32 message_address;
    uint32 remaining;
    uint32 code;
    uint32 index;
    uint32 result;

    FUNCTION_MARKER(0x800DB95C, "s19a");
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
                w_u32(0x800E4238, r_u16(message_address + 6));
            }
        }
        --remaining;
        message_address += 20;
    }
    return result;
}

uint32 sub_800DBA4C(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address)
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

    FUNCTION_MARKER(0x800DBA4C, "s19a");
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

uint32 sub_800DBD0C(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result)
{
    uint32 entry_address;
    uint32 index;
    uint32 resource_address;
    uint32 result;

    FUNCTION_MARKER(0x800DBD0C, "s19a");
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

sint32 sub_800DFDA4(uint32 actor_address, uint32 flags, uint32 duration)
{
    uint32 packets_address;
    uint32 draw_mode;
    uint32 first_word;
    uint32 second_word;
    uint32 third_word;
    uint32 fourth_word;
    uint32 brightness;

    FUNCTION_MARKER(0x800DFDA4, "s19a");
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

uint32 sub_800DFB18(uint32 actor_address)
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

    FUNCTION_MARKER(0x800DFB18, "s19a");
    if (r_u32(0x800AE0A8) == 0)
    {
        message = sub_800DB95C(r_u16(actor_address + 0x20), 2, 0x800C6098);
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

uint32 sub_800DFED0(uint32 flags, uint32 duration)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800DFED0, "s19a");
    actor_address = actor_new(3, 60);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800DFB18, 0x800DFD74, 0x800E3A00);
    if (sub_800DFDA4(actor_address, flags, duration) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, 0x62FE);
    return actor_address;
}

uint32 sub_800DFF70(uint32 message_id)
{
    uint32 actor_address;
    uint32 flags;
    uint32 duration;

    FUNCTION_MARKER(0x800DFF70, "s19a");
    actor_address = actor_new(3, 60);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800DFB18, 0x800DFD74, 0x800E3A00);
    flags = sub_800DB81C(109);
    duration = sub_800DB81C(115);
    if (sub_800DFDA4(actor_address, flags, duration) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, message_id);
    return actor_address;
}

sint32 sub_800E03EC(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 packets_address;
    uint32 source_address;
    uint32 destination_address;
    uint32 first_word, second_word, third_word, fourth_word;
    uint32 color;

    FUNCTION_MARKER(0x800E03EC, "s19a");
    packets_address = allocate_heap2_block(224);
    w_u32(actor_address + 0x30, packets_address);
    if (packets_address == 0)
        report_assertion(0x800E3A0C, 195);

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

uint32 sub_800E06B8(uint32 time_value, uint32 enable_value)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800E06B8, "s19a");
    actor_address = actor_new(3, 84);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E001C, 0x800E03BC, 0x800E3A0C);
    if (sub_800E03EC(actor_address, time_value, enable_value) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, 0x7A05);
    return actor_address;
}

uint32 sub_800E0764(uint32 message_id)
{
    uint32 actor_address;
    uint32 time_value;
    uint32 enable_value;

    FUNCTION_MARKER(0x800E0764, "s19a");
    actor_address = actor_new(3, 84);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E001C, 0x800E03BC, 0x800E3A0C);
    time_value = sub_800DB81C(116);
    enable_value = sub_800DB81C(101);
    if (sub_800E03EC(actor_address, time_value, enable_value) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, message_id);
    return actor_address;
}

uint32 sub_800E001C(uint32 actor_address)
{
    uint32 message, state, ordering_address, frame, packets_address;
    uint32 field_address, threshold, progress, product, divisor, brightness;
    uint32 colors[2];
    uint32 index, packet_address, packet_tag, head, linked, color, frame_offset;
    uint32 result, remaining;

    FUNCTION_MARKER(0x800E001C, "s19a");
    if (r_u32(0x800AE0A8) == 0)
    {
        message = sub_800DB95C(r_u16(actor_address + 0x20), 2, 0x800C609C);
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

uint32 sub_800C7B4C(uint32 unused_parameter, uint32 vector_address)
{
    uint32 count;
    uint32 parameter_address;

    FUNCTION_MARKER(0x800C7B4C, "s19a");
    count = 0;
    while ((parameter_address = gcl_next_parameter()) != 0)
    {
        gcl_parameter_to_vector(parameter_address, vector_address);
        vector_address += 8;
        ++count;
    }
    return count;
}

uint32 sub_800E08B8(void)
{
    FUNCTION_MARKER(0x800E08B8, "s19a");
    w_u32(0x800E427C, 1);
    return 1;
}

uint32 sub_800E08CC(void)
{
    FUNCTION_MARKER(0x800E08CC, "s19a");
    w_u32(0x800E427C, 2);
    return 2;
}

uint32 sub_800CD61C(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800CD61C, "s19a");
    actor_address = actor_new(4, 0xE84);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800CC6EC, 0x800CD180, 0x800E3484);
    if ((sint32)sub_800CD33C(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800CD91C(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800CD91C, "s19a");
    actor_address = actor_new(5, 0x2C);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800CD6B0, 0x800CD74C, 0x800E3494);
    if ((sint32)sub_800CD814(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800E11B8(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 value, previous;

    FUNCTION_MARKER(0x800E11B8, "s19a");
    w_u32(actor_address + 0x24, argument);
    w_u32(actor_address + 0x20, context);
    sub_800DB92C(0x70, actor_address + 0x28);
    value = sub_800DB81C(0x72);
    w_u32(actor_address + 0x30, value);
    value = sub_800DB81C(0x73);
    w_u32(actor_address + 0x34, value);
    value = sub_800DB81C(0x6C);
    w_u32(actor_address + 0x38, value);
    value = sub_800DB81C(0x74);
    previous = r_u32(actor_address + 0x38);
    w_u32(actor_address + 0x3C, value);
    w_u32(actor_address + 0x40, previous);
    return 0;
}

uint32 sub_800E122C(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800E122C, "s19a");
    actor_address = actor_new(5, 0x48);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E1028, 0x800E11B0, 0x800E3A24);
    if ((sint32)sub_800E11B8(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800E1028(uint32 actor_address)
{
    uint32 timer, context, squared, distance, radius, amplitude, duration;
    uint32 product, quotient, random_value, result;
    sint32 x, y, z;

    FUNCTION_MARKER(0x800E1028, "s19a");
    timer = r_u32(actor_address + 0x40);
    context = r_u32(actor_address + 0x20);
    --timer;
    w_u32(0x800AE130, context);
    w_u32(actor_address + 0x40, timer);
    if ((sint32)timer < 0)
        return request_actor_destruction(actor_address);
    x = r_s16(0x800AE190);
    x = (x - r_s16(actor_address + 0x28)) >> 2;
    y = r_s16(0x800AE192);
    y = (y - r_s16(actor_address + 0x2A)) >> 2;
    z = r_s16(actor_address + 0x2C);
    z = (r_s16(0x800AE194) - z) >> 2;
    squared = (uint32)x * (uint32)x + (uint32)y * (uint32)y + (uint32)z * (uint32)z;
    distance = SquareRoot0PSX(squared, 0x800A7330) << 2;
    radius = r_u32(actor_address + 0x30);
    if ((sint32)radius < (sint32)distance)
        return 1;
    timer = r_u32(actor_address + 0x40);
    amplitude = r_u32(actor_address + 0x34);
    product = timer * amplitude;
    duration = r_u32(actor_address + 0x38);
    if (duration == 0)
        xport_mips_break(7);
    if (duration == 0xFFFFFFFF && product == 0x80000000)
        xport_mips_break(6);
    quotient = (uint32)((sint32)product / (sint32)duration);
    product = (radius - distance) * quotient;
    if (radius == 0)
        xport_mips_break(7);
    if (radius == 0xFFFFFFFF && product == 0x80000000)
        xport_mips_break(6);
    quotient = (uint32)((sint32)product / (sint32)radius);
    random_value = sub_8009114C();
    product = random_value * quotient;
    result = r_u32(0x800AE218);
    result += (uint32)((sint32)product >> 15);
    w_u32(0x800AE218, result);
    return result;
}

uint32 sub_800E1644(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800E1644, "s19a");
    actor_address = actor_new(5, 0x34);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E1448, 0x800E14C0, 0x800E3A30);
    if ((sint32)sub_800E1574(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800E13C4(uint32 actor_address)
{
    uint32 parameter, value;

    FUNCTION_MARKER(0x800E13C4, "s19a");
    parameter = gcl_get_option(0x63);
    if (parameter == 0)
        return 0xFFFFFFFF;
    parameter = gcl_next_parameter();
    gcl_parameter_to_vector(parameter, actor_address + 0x20);
    parameter = gcl_next_parameter();
    gcl_parameter_to_vector(parameter, actor_address + 0x28);
    value = gcl_option_integer_or(0x61, 0x140);
    w_u32(actor_address + 0x30, value);
    value = sub_800DB81C(0x6D);
    w_u32(actor_address + 0x34, value);
    return 0;
}

uint32 sub_800E1574(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 value, child;

    FUNCTION_MARKER(0x800E1574, "s19a");
    (void)context;
    w_u32(actor_address + 0x20, argument);
    w_u32(actor_address + 0x28, 1);
    value = sub_800DB81C(0x74);
    w_u32(actor_address + 0x2C, value);
    value = sub_800DB81C(0x65);
    w_u32(actor_address + 0x30, value);
    child = actor_new(2, 0x40);
    w_u32(actor_address + 0x24, child);
    if (child == 0)
        return 0xFFFFFFFF;
    actor_set_named(child, 0x800E12C0, 0x800E13B4, 0x800E3A30);
    sub_800E13C4(child);
    w_u32(child + 0x38, actor_address + 0x2C);
    w_u32(child + 0x3C, actor_address + 0x28);
    w_u32(actor_address + 0x28, 0);
    return 0;
}

uint32 sub_800E14C0(uint32 actor_address)
{
    uint32 owned, child, flags, state, holder, object_address, value, result;

    FUNCTION_MARKER(0x800E14C0, "s19a");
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

uint32 sub_800E1448(uint32 actor_address)
{
    uint32 message_id, selection, result, procedure;

    FUNCTION_MARKER(0x800E1448, "s19a");
    message_id = r_u16(actor_address + 0x20);
    selection = sub_800DB95C(message_id, 1, 0x800C60A0);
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

uint32 sub_800DF900(uint32 resource, uint32 model_context, uint32 flags)
{
    uint32 key, resource_address, object_address;

    FUNCTION_MARKER(0x800DF900, "s19a");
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

uint32 sub_800DF99C(uint32 resource, uint32 model_context)
{
    FUNCTION_MARKER(0x800DF99C, "s19a");
    return sub_800DF900(resource, model_context, 0x57);
}

uint32 sub_800E0F94(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800E0F94, "s19a");
    (void)context;
    actor_address = actor_new(0x3, 0x28);
    if (!actor_address)
        return 0;
    actor_set_named(actor_address, 0x800E0DA8, 0x800E0EC8, 0x800E3A18);
    if ((sint32)sub_800E0EE8(actor_address, argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800E0810(void)
{
    FUNCTION_MARKER(0x800E0810, "s19a");
    function_80016768(0x800E4258, 0xB0);
    w_u32(0x800E4258 + 0x0C, 0);
    w_u32(0x800E4258 + 0x10, 0);
    w_u32(0x800E4258 + 0x14, 0xFFFFFFFF);
    w_u32(0x800E4258 + 0x2C, 0xFFFFFFFF);
    w_u32(0x800E4258 + 0x24, 0);
    w_u32(0x800E4258 + 0x08, 5);
    sub_8003A020();
    return 0x800E4258 + 0x2C;
}

uint32 sub_800E0BB0(uint32 index)
{
    uint32 status, value, result;

    FUNCTION_MARKER(0x800E0BB0, "s19a");
    status = sub_80039F48();
    result = status;
    if (!r_u32(0x800E4258 + 0x28))
    {
        w_u32(0x800E4258 + 0x0C, 0);
        w_u32(0x800E4258 + 0x10, index);
        value = r_u32(0x800E4258 + 0x2C + (index << 2));
        w_u32(0x800E4258 + 0x14, value);
        result = 2;
        if (status != 2)
            result = sub_8003A020();
    }
    return result;
}

uint32 sub_800E0EE8(uint32 actor_address, uint32 argument)
{
    uint32 list_address, parameter_address, value, remaining;

    FUNCTION_MARKER(0x800E0EE8, "s19a");
    if (gcl_get_option(0x76))
    {
        list_address = sub_800E0810();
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
    sub_800E0BB0(0);
    w_u32(actor_address + 0x20, argument);
    return 0;
}

uint32 sub_800E0DA8(uint32 actor_address)
{
    uint32 count, message_address, code, value;

    FUNCTION_MARKER(0x800E0DA8, "s19a");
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
            sub_800E0884();
        else if (code == 0x4B0D)
            sub_800E0C28(r_u16(message_address + 6), 1);
        else if (code == 0xF7E9)
            sub_800E08B8();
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
    return sub_800E08F0();
}

uint32 sub_800E0884(void)
{
    uint32 value;

    FUNCTION_MARKER(0x800E0884, "s19a");
    value = r_u32(0x800E4258 + 0x28);
    if (!value)
    {
        value = r_u32(0x800E4258 + 0x0C) + 1;
        w_u32(0x800E4258 + 0x0C, value);
    }
    return value;
}

uint32 sub_800E0C28(uint32 index, uint32 repeat)
{
    uint32 status, value, result;

    FUNCTION_MARKER(0x800E0C28, "s19a");
    status = sub_80039F48();
    result = status;
    if (!r_u32(0x800E4258 + 0x28))
    {
        w_u32(0x800E4258 + 0x1C, index);
        value = r_u32(0x800E4258 + 0x2C + (index << 2));
        w_u32(0x800E4258 + 0x18, repeat);
        w_u32(0x800E4258 + 0x20, value);
        if (status != 2)
        {
            sub_8003A020();
            w_u32(0x800E4258 + 0x08, 5);
        }
        result = r_u32(0x800E4258) | 2;
        w_u32(0x800E4258, result);
    }
    return result;
}

uint32 sub_800E08F0(void)
{
    uint32 value, status, flags, next, index, result;

    FUNCTION_MARKER(0x800E08F0, "s19a");
    value = r_u32(0x800E4258 + 0x08);
    if (value)
    {
        --value;
        w_u32(0x800E4258 + 0x08, value);
        return value;
    }
    status = sub_80039F48();
    if (status == 0)
    {
        result = 2;
        if (r_u32(0x800E4258 + 0x24) == 2)
        {
            result = sub_8003A020();
            w_u32(0x800E4258 + 0x08, 1);
        }
    }
    else if (status == 1)
    {
        if (r_u32(0x800AE0A8))
            return 2;
        if (r_u32(0x800E4258 + 0x24) == 2)
        {
            sub_8003A020();
            w_u32(0x800E4258 + 0x08, 0);
        }
        flags = r_u32(0x800E4258);
        if (flags & 2)
        {
            value = r_u32(0x800E4258 + 0x18);
            result = value - 1;
            if (value)
            {
                w_u32(0x800E4258 + 0x18, result);
                result = sub_80039FD4();
            }
        }
        else
        {
            value = r_u32(0x800E4258 + 0x0C);
            result = value - 1;
            if (value)
            {
                w_u32(0x800E4258 + 0x0C, result);
                sub_80039FD4();
                result = 0xFFFFFFFF;
                w_u32(0x800E4258 + 0x04, result);
            }
        }
    }
    else if (status == 2)
    {
        value = r_u32(0x800E4258 + 0x24);
        if (value)
        {
            sub_8003A020();
            result = 5;
            w_u32(0x800E4258 + 0x08, result);
        }
        else
        {
            result = r_u32(0x800E4258 + 0x28);
            if (result == 1)
                w_u32(0x800E4258 + 0x28, 2);
        }
    }
    else
    {
        value = r_u32(0x800E4258 + 0x28);
        result = 2;
        if (value != 2)
        {
            flags = r_u32(0x800E4258);
            if (!(flags & 2))
            {
                next = r_u32(0x800E4258 + 0x14);
                result = 0xFFFFFFFF;
                if (next != 0xFFFFFFFF)
                {
                    sub_8003A10C(next, 0x40000000);
                    flags = r_u32(0x800E4258);
                    result = flags & 1;
                    w_u32(0x800E4258 + 0x04, next);
                    if (!result)
                    {
                        index = r_u32(0x800E4258 + 0x10) + 1;
                        w_u32(0x800E4258 + 0x10, index);
                        index = r_u32(0x800E4258 + 0x10);
                        result = r_u32(0x800E4258 + 0x2C + (index << 2));
                        w_u32(0x800E4258 + 0x14, result);
                    }
                }
            }
            else
            {
                value = r_u32(0x800E4258 + 0x18);
                result = 0xFFFFFFFF;
                if ((sint32)value <= 0)
                {
                    next = r_u32(0x800E4258 + 0x04);
                    w_u32(0x800E4258, flags & 0xFFFFFFFD);
                    if (next != 0xFFFFFFFF)
                        result = sub_8003A10C(next, 0x40000000);
                }
                else
                {
                    next = r_u32(0x800E4258 + 0x20);
                    if (next != 0xFFFFFFFF)
                    {
                        sub_8003A10C(next, 0x40000000);
                        index = r_u32(0x800E4258 + 0x1C) + 1;
                        w_u32(0x800E4258 + 0x1C, index);
                        result = r_u32(0x800E4258 + 0x2C + (index << 2));
                        w_u32(0x800E4258 + 0x20, result);
                    }
                }
            }
        }
    }
    w_u32(0x800E4258 + 0x24, 0);
    return result;
}

uint32 sub_800E0CE8(uint32 request_next)
{
    uint32 result, status;

    FUNCTION_MARKER(0x800E0CE8, "s19a");
    result = r_u32(0x800E4258 + 0x28);
    if (result)
        return result;
    result = r_u32(0x800E4258) & 2;
    if (!result)
        return 0;
    w_u32(0x800E4258 + 0x18, 0);
    status = sub_80039F48();
    if (status != 2)
    {
        sub_8003A020();
        w_u32(0x800E4258 + 0x08, 5);
        return 5;
    }
    if (request_next == 1)
        return sub_800E08B8();
    return 1;
}

uint32 sub_800E0D7C(void)
{
    FUNCTION_MARKER(0x800E0D7C, "s19a");
    if (!r_u32(0x800E4258 + 0x28))
        w_u32(0x800E4258 + 0x28, 1);
    return 1;
}

uint32 sub_800E0EC8(uint32 incoming_result)
{
    FUNCTION_MARKER(0x800E0EC8, "s19a");
    return preserve_result(incoming_result);
}

uint32 sub_800CC0FC(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CC0FC, "s19a");
    return sub_800CB064(actor_address);
}

uint32 sub_800DF754(uint32 actor_address, uint32 unused_argument, uint32 context)
{
    uint32 hash;
    uint32 segment_address;
    uint32 context_address;
    uint32 map_address;

    FUNCTION_MARKER(0x800DF754, "s19a");
    (void)unused_argument;
    w_u32(0x800AE130, context);
    w_u32(actor_address + 0x20, context);
    hash = string_code(0x800E39F8);
    sub_800DF898(actor_address + 0x24, hash, 0x57);
    segment_address = actor_address + 0x110;
    sub_800DBA4C(segment_address, 0, 0x800C6088, 0x800C6090);
    context_address = sub_80033364(context);
    map_address = r_u32(context_address + 8);
    w_u32(actor_address + 0x10C, map_address);
    sub_800722D4(map_address, segment_address, 0x200);
    sub_800DF6C4(actor_address);
    w_u32(actor_address + 0x124, 0);
    w_u32(actor_address + 0x120, 0);
    return 0;
}

uint32 sub_800DF804(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800DF804, "s19a");
    actor_address = actor_new(5, 0x128);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800DF568, 0x800DF67C, 0x800E39EC);
    if ((sint32)sub_800DF754(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800E17FC(uint32 actor_address, uint32 matrix_address, uint32 flags, uint32 duration)
{
    uint32 context;
    uint32 first, second, third, fourth;

    FUNCTION_MARKER(0x800E17FC, "s19a");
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
    w_u32(actor_address + 0x58, flags);
    w_u32(actor_address + 0x5C, duration);
    sub_800E1ADC(actor_address);
    w_u32(actor_address + 0x60, 80);
    return 0;
}

uint32 sub_800E188C(uint32 matrix_address, uint32 flags, uint32 duration)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800E188C, "s19a");
    actor_address = actor_new(5, 0x1AC);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800E16D8, 0x800E17BC, 0x800E3A3C);
    if ((sint32)sub_800E17FC(actor_address, matrix_address, flags, duration) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800E2090(uint32 matrix_address, uint32 flags, uint32 duration)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800E2090, "s19a");
    actor_address = actor_new(5, 0x164);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800E1EDC, 0x800E1FC0, 0x800E3A48);
    if ((sint32)sub_800E2000(actor_address, matrix_address, flags, duration) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800E2000(uint32 actor_address, uint32 matrix_address, uint32 flags, uint32 duration)
{
    uint32 context;
    uint32 first, second, third, fourth;

    FUNCTION_MARKER(0x800E2000, "s19a");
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
    sub_800E2204(actor_address);
    w_u32(actor_address + 0x58, 40);
    return 0;
}

uint32 sub_800E2204(uint32 actor_address)
{
    uint32 texture_address, primitive_address, packet_address, result;
    uint32 first, second, third;

    FUNCTION_MARKER(0x800E2204, "s19a");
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
    w_u16(primitive_address + 0x2E, 1000);
    return 1000;
}

uint32 sub_800E1ADC(uint32 actor_address)
{
    uint32 texture_address, primitive_address, packet_address, result;
    uint32 first, second, third;

    FUNCTION_MARKER(0x800E1ADC, "s19a");
    texture_address = sub_8001E310(0x512D);
    w_u32(actor_address + 0x28, texture_address);
    primitive_address = sub_8007BDA0(16, actor_address + 0x6C);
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
    w_u16(primitive_address + 0x2E, 500);
    return 500;
}

uint32 sub_800E16D8(uint32 actor_address)
{
    uint32 flags, context, matrix_address;
    uint32 first, second, third, fourth, lifetime, result;

    FUNCTION_MARKER(0x800E16D8, "s19a");
    flags = r_u32(actor_address + 0x58);
    context = r_u32(actor_address + 0x20);
    w_u32(0x800AE130, context);
    if (flags & 1)
    {
        matrix_address = r_u32(actor_address + 0x4C);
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
    }
    if (r_s32(actor_address + 0x5C) <= 0)
    {
        sub_800E1BA4(actor_address, 1);
        lifetime = r_u32(actor_address + 0x60);
        if (!lifetime)
        {
            return request_actor_destruction(actor_address);
        }
        w_u32(actor_address + 0x60, lifetime - 1);
    }
    else
    {
        sub_800E1BA4(actor_address, 1);
    }
    result = r_u32(actor_address + 0x5C) - 1;
    w_u32(actor_address + 0x5C, result);
    return result;
}

uint32 sub_800E1EDC(uint32 actor_address)
{
    uint32 flags, context, matrix_address;
    uint32 first, second, third, fourth, lifetime, result;

    FUNCTION_MARKER(0x800E1EDC, "s19a");
    flags = r_u32(actor_address + 0x50);
    context = r_u32(actor_address + 0x20);
    w_u32(0x800AE130, context);
    if (flags & 1)
    {
        matrix_address = r_u32(actor_address + 0x4C);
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
    }
    if (r_s32(actor_address + 0x54) <= 0)
    {
        sub_800E22CC(actor_address, 0);
        lifetime = r_u32(actor_address + 0x58);
        if (!lifetime)
        {
            return request_actor_destruction(actor_address);
        }
        w_u32(actor_address + 0x58, lifetime - 1);
    }
    else
    {
        sub_800E22CC(actor_address, 1);
    }
    result = r_u32(actor_address + 0x54) - 1;
    w_u32(actor_address + 0x54, result);
    return result;
}

uint32 sub_800E1BA4(uint32 actor_address, uint32 spawn)
{
    uint32 buffer_index, primitive_address, packet_address;
    uint32 index, value, position_address, velocity_address, life_address, frame_address;
    uint32 cursor, texture_address, width, u, column, frame_bits, left, right, result = 0;
    sint32 cooldown, frame, row, height, v, top, bottom, lifetime, color;
    uint32 remaining;

    FUNCTION_MARKER(0x800E1BA4, "s19a");
    buffer_index = r_u32(0x800AE0A0);
    primitive_address = r_u32(actor_address + 0x24);
    packet_address = r_u32(primitive_address + (buffer_index << 2) + 0x40);
    if (spawn)
    {
        cooldown = r_s32(actor_address + 0x64);
        if (cooldown < 0)
        {
            index = r_u32(actor_address + 0x68);
            value = r_u32(actor_address + 0x60);
            w_u16(actor_address + 0x16C + (index << 2), value);
            value = sub_800176AC(16);
            index = r_u32(actor_address + 0x68);
            w_u16(actor_address + 0x16E + (index << 2), value);
            set_transform_matrix(xport_guest_ref(actor_address + 0x2C));
            index = r_u32(actor_address + 0x68);
            transform_short_vectors(xport_guest_ref(actor_address + 0x50), xport_guest_ref(actor_address + 0x6C + (index << 3)), 1);
            index = r_u32(actor_address + 0x68);
            w_u16(actor_address + 0x72 + (index << 3), 750);
            value = sub_800176DC(8);
            index = r_u32(actor_address + 0x68);
            w_u16(actor_address + 0xEC + (index << 3), value);
            value = sub_800176DC(8);
            index = r_u32(actor_address + 0x68);
            w_u16(actor_address + 0xEE + (index << 3), value + 30);
            value = sub_800176DC(8);
            index = r_u32(actor_address + 0x68);
            w_u16(actor_address + 0xF0 + (index << 3), value);
            index = r_u32(actor_address + 0x68);
            w_u32(actor_address + 0x64, 12);
            w_u32(actor_address + 0x68, (index + 1) & 15);
        }
        else
        {
            w_u32(actor_address + 0x64, cooldown - 1);
        }
    }
    life_address = actor_address + 0x16C;
    frame_address = actor_address + 0x16E;
    position_address = actor_address + 0x6C;
    velocity_address = actor_address + 0xEC;
    cursor = packet_address + 6;
    remaining = 16;
    do
    {
        lifetime = r_s16(life_address);
        if (lifetime)
        {
            value = r_u16(position_address + 6);
            w_u16(position_address + 6, value + 5);
            value = r_u16(position_address);
            index = r_u16(velocity_address);
            w_u16(position_address, value + index);
            value = r_u16(position_address + 2);
            index = r_u16(velocity_address + 2);
            w_u16(position_address + 2, value + index);
            value = r_u16(position_address + 4);
            index = r_u16(velocity_address + 4);
            w_u16(position_address + 4, value + index);
            frame_bits = r_u16(frame_address);
            frame = (sint16)frame_bits;
            column = frame_bits & 7;
            row = frame / 8;
            texture_address = r_u32(actor_address + 0x28);
            width = r_u8(texture_address + 10) + 1;
            u = r_u8(texture_address + 8);
            left = u + width * column / 8;
            w_u8(cursor + 22, left);
            w_u8(cursor + 6, left);
            right = u + width * (column + 1) / 8 - 1;
            w_u8(cursor + 30, right);
            w_u8(cursor + 14, right);
            texture_address = r_u32(actor_address + 0x28);
            height = r_u8(texture_address + 11) + 1;
            v = r_u8(texture_address + 9);
            top = v + height * row / 4;
            w_u8(cursor + 15, top);
            w_u8(cursor + 7, top);
            bottom = v + height * (row + 1) / 4 - 1;
            w_u8(cursor + 31, bottom);
            w_u8(cursor + 23, bottom);
            frame_bits = r_u16(frame_address) + 1;
            w_u16(frame_address, frame_bits);
            if ((sint16)frame_bits >= 30)
            {
                w_u16(frame_address, 0);
            }
            lifetime = r_s16(life_address);
            color = lifetime * 2;
            if (color >= 256)
            {
                color = 255;
            }
            w_u8(cursor - 2, color);
            w_u8(cursor - 1, color);
            w_u8(cursor, color);
            result = r_u16(life_address) - 1;
            w_u16(life_address, result);
        }
        else
        {
            result = 0;
            w_u16(position_address + 6, 0);
            w_u8(cursor - 2, 0);
            w_u8(cursor - 1, 0);
            w_u8(cursor, 0);
        }
        position_address += 8;
        velocity_address += 8;
        frame_address += 4;
        life_address += 4;
        cursor += 40;
        --remaining;
    } while (remaining);
    return result;
}

uint32 sub_800E22CC(uint32 actor_address, uint32 spawn)
{
    uint32 index, value, base, life_address, position_address, frame_address;
    uint32 buffer_index, primitive_address, packet_address, cursor, texture_address;
    uint32 width, u, column, frame_bits, left, right, result = 0, remaining;
    sint32 cooldown, random_value, frame, row, height, v, top, bottom, lifetime, color, shade;

    FUNCTION_MARKER(0x800E22CC, "s19a");
    if (spawn)
    {
        cooldown = r_s32(actor_address + 0x5C);
        if (cooldown < 0)
        {
            index = r_u32(actor_address + 0x60);
            value = r_u32(actor_address + 0x58);
            life_address = actor_address + 0xE4 + (index << 3);
            w_u16(life_address, value);
            w_u16(life_address + 2, 255);
            value = sub_800176AC(16);
            w_u16(life_address + 4, value);
            index = r_u32(actor_address + 0x60);
            position_address = actor_address + 0x64 + (index << 3);
            random_value = (sint32)sub_800176DC(256);
            base = r_u32(actor_address + 0x40);
            w_u16(position_address, base + random_value / 2);
            random_value = (sint32)sub_800176DC(256);
            base = r_u32(actor_address + 0x48);
            w_u16(position_address + 4, base + random_value / 2);
            value = r_u32(actor_address + 0x58) * 20;
            w_u16(position_address + 6, value);
            if ((sint16)value < 400)
            {
                w_u16(position_address + 6, 400);
            }
            base = r_u32(actor_address + 0x44);
            value = r_u16(position_address + 6);
            w_u16(position_address + 2, base + value);
            index = r_u32(actor_address + 0x60);
            w_u32(actor_address + 0x5C, 12);
            w_u32(actor_address + 0x60, (index + 1) & 15);
        }
        else
        {
            w_u32(actor_address + 0x5C, cooldown - 1);
        }
    }
    life_address = actor_address + 0xE4;
    frame_address = actor_address + 0xE8;
    position_address = actor_address + 0x64;
    buffer_index = r_u32(0x800AE0A0);
    primitive_address = r_u32(actor_address + 0x24);
    packet_address = r_u32(primitive_address + (buffer_index << 2) + 0x40);
    cursor = packet_address + 6;
    remaining = 16;
    do
    {
        lifetime = r_s16(life_address);
        if (lifetime)
        {
            frame_bits = r_u16(frame_address);
            frame = (sint16)frame_bits;
            column = frame_bits & 3;
            row = frame / 4;
            texture_address = r_u32(actor_address + 0x28);
            width = r_u8(texture_address + 10) + 1;
            u = r_u8(texture_address + 8);
            left = u + width * column / 4;
            w_u8(cursor + 22, left);
            w_u8(cursor + 6, left);
            right = u + width * (column + 1) / 4 - 1;
            w_u8(cursor + 30, right);
            w_u8(cursor + 14, right);
            texture_address = r_u32(actor_address + 0x28);
            height = r_u8(texture_address + 11) + 1;
            v = r_u8(texture_address + 9);
            top = v + height * row / 4;
            w_u8(cursor + 15, top);
            w_u8(cursor + 7, top);
            bottom = v + height * (row + 1) / 4 - 1;
            w_u8(cursor + 31, bottom);
            w_u8(cursor + 23, bottom);
            frame_bits = r_u16(frame_address) + 1;
            w_u16(frame_address, frame_bits);
            if ((sint16)frame_bits >= 16)
            {
                w_u16(frame_address, 0);
            }
            lifetime = r_s16(life_address);
            color = lifetime * 16;
            if (color >= 256)
            {
                color = 255;
            }
            shade = r_s16(life_address + 2);
            if (shade > 0)
            {
                color -= shade;
                if (color < 0)
                {
                    color = 0;
                }
                w_u16(life_address + 2, shade / 2);
            }
            w_u8(cursor - 2, color);
            w_u8(cursor - 1, color);
            w_u8(cursor, color);
            value = r_u16(position_address + 6) - 10;
            w_u16(position_address + 6, value);
            if ((sint16)value < 400)
            {
                w_u16(position_address + 6, 400);
            }
            if (r_s16(position_address + 6) != 400)
            {
                value = r_u16(position_address + 2);
                w_u16(position_address + 2, value - 10);
            }
            result = r_u16(life_address) - 1;
            w_u16(life_address, result);
        }
        else
        {
            result = 0;
            w_u16(position_address + 6, 0);
            w_u8(cursor - 2, 0);
            w_u8(cursor - 1, 0);
            w_u8(cursor, 0);
        }
        position_address += 8;
        frame_address += 8;
        life_address += 8;
        cursor += 40;
        --remaining;
    } while (remaining);
    return result;
}

uint32 sub_800E1930(uint32 matrix_address, uint32 vector_address, uint32 flags, uint32 duration)
{
    uint32 actor_address, word, address, left_address, lane, value, right, mask;
    uint32 values[2];

    FUNCTION_MARKER(0x800E1930, "s19a");
    actor_address = actor_new(5, 0x1AC);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800E16D8, 0x800E17BC, 0x800E3A3C);
    if ((sint32)sub_800E17FC(actor_address, matrix_address, flags, duration) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    for (word = 0; word < 2; ++word)
    {
        address = vector_address + word * 4;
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
        address = actor_address + 0x50 + word * 4;
        left_address = address + 3;
        lane = left_address & 3;
        w_masked_u32(left_address & 0xFFFFFFFC, values[word] >> ((3 - lane) * 8), (1 << (lane + 1)) - 1);
        lane = address & 3;
        w_masked_u32(address & 0xFFFFFFFC, values[word] << (lane * 8), (0xF << lane) & 0xF);
    }
    return actor_address;
}

uint32 sub_800CA224(void)
{
    uint32 remaining;

    FUNCTION_MARKER(0x800CA224, "s19a");
    if (r_u32(0x800E3A68) == 32)
    {
        play_ui_sound(0, 63, 83);
    }
    remaining = r_u32(0x800E3A68) - 1;
    w_u32(0x800E3A68, remaining);
    if (remaining & 0x80000000)
    {
        w_u32(0x800E3A68, 0);
    }
    return remaining;
}

static uint32 sub_800D6308(uint32 actor_address, uint32 color)
{
    uint32 primitive_address;

    FUNCTION_MARKER(0x800D6308, "s19a");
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

uint32 sub_800D63A8(uint32 first_address, uint32 second_address, uint32 color)
{
    uint32 actor_address, status;

    FUNCTION_MARKER(0x800D63A8, "s19a");
    actor_address = actor_new(5, 0xA8);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D6294, 0x800D62C8, 0x800E37B8);
    status = sub_800D6308(actor_address, color);
    if ((sint32)status < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    sub_800D436C(first_address, second_address, actor_address + 0x24);
    w_u32(actor_address + 0xA4, 8);
    return actor_address;
}

static uint32 sub_800D71F8(uint32 actor_address)
{
    uint32 count;
    uint32 flags;
    uint32 mask;

    FUNCTION_MARKER(0x800D71F8, "s19a");
    count = r_u32(actor_address + 0xB44);
    if (count)
    {
        flags = r_u32(actor_address + 0xB38);
        mask = r_u32(actor_address + 0xB40);
        count = r_u32(actor_address + 0xB44);
        w_u32(actor_address + 0xB38, flags | mask);
        w_u32(actor_address + 0xB44, count - 1);
    }
    return sub_800D779C(actor_address, 350) != 0;
}

uint32 sub_800CA5D0(uint32 *output)
{
    sint32 selection;

    FUNCTION_MARKER(0x800CA5D0, "s19a");
    selection = sub_800CA53C(3);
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

uint32 sub_800CA62C(uint32 *output)
{
    sint32 selection;

    FUNCTION_MARKER(0x800CA62C, "s19a");
    selection = sub_800CA53C(2);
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

uint32 sub_800D9AB4(uint32 *output)
{
    sint32 selection;

    FUNCTION_MARKER(0x800D9AB4, "s19a");
    selection = sub_800D97CC(2);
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

static uint32 sub_800D980C(uint32 *output)
{
    sint32 selection;

    FUNCTION_MARKER(0x800D980C, "s19a");
    selection = sub_800D97CC(2);
    if (selection == 0 || selection == 1)
    {
        preserve_result(1);
        *output = 128;
        return 128;
    }
    return 1;
}

uint32 sub_800D9864(uint32 *output)
{
    sint32 selection;

    FUNCTION_MARKER(0x800D9864, "s19a");
    selection = sub_800D97CC(2);
    if (selection == 0 || selection == 1)
    {
        preserve_result(1);
        *output = 135;
        return 135;
    }
    return 1;
}

uint32 sub_800D98BC(uint32 *output)
{
    sint32 selection;

    FUNCTION_MARKER(0x800D98BC, "s19a");
    selection = sub_800D97CC(2);
    if (selection == 0 || selection == 1)
    {
        preserve_result(1);
        *output = 139;
        return 139;
    }
    return 1;
}

uint32 sub_800D9914(uint32 *output)
{
    sint32 selection;

    FUNCTION_MARKER(0x800D9914, "s19a");
    selection = sub_800D97CC(2);
    if (selection == 0 || selection == 1)
    {
        preserve_result(1);
        *output = 138;
        return 138;
    }
    return 1;
}

uint32 sub_800D996C(uint32 *output)
{
    sint32 selection;

    FUNCTION_MARKER(0x800D996C, "s19a");
    selection = sub_800D97CC(2);
    if (selection == 0 || selection == 1)
    {
        preserve_result(1);
        *output = 134;
        return 134;
    }
    return 1;
}

uint32 sub_800D9A5C(uint32 *output)
{
    sint32 selection;

    FUNCTION_MARKER(0x800D9A5C, "s19a");
    selection = sub_800D97CC(2);
    if (selection == 0 || selection == 1)
    {
        preserve_result(1);
        *output = 133;
        return 133;
    }
    return 1;
}

uint32 sub_800D99C4(uint32 *output)
{
    sint32 selection;

    FUNCTION_MARKER(0x800D99C4, "s19a");
    selection = sub_800D97CC(3);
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

uint32 sub_800C8CE4(uint32 actor_address)
{
    uint32 primitive_address;
    uint32 texture_address;
    uint32 packet_address;
    uint32 value;

    FUNCTION_MARKER(0x800C8CE4, "s19a");
    w_u16(actor_address + 0x1A4, 50);
    w_u16(actor_address + 0x1A6, 300);
    w_u16(actor_address + 0x1A8, 350);
    primitive_address = sub_8001C50C(0x412, 1, 0, actor_address + 0x1A4, 0x800C5A80);
    if (primitive_address != 0)
    {
        sub_800189C0(primitive_address);
        value = r_u32(0x800AE130);
        w_u16(primitive_address + 0x28, value);
    }
    w_u32(actor_address + 0x1B4, primitive_address);
    if (primitive_address == 0)
    {
        return 0xFFFFFFFF;
    }
    w_u16(primitive_address + 0x2E, 500);
    value = string_code(0x800E2C24);
    texture_address = sub_8001E310(value);
    w_u32(actor_address + 0x1B8, texture_address);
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

uint32 sub_800C8BF8(uint32 actor_address)
{
    uint32 value;

    FUNCTION_MARKER(0x800C8BF8, "s19a");
    value = string_code(0x800E2C1C);
    value = initialize_character_object(actor_address + 0xC0, value, 0x32D, 0);
    set_character_object_context(actor_address + 0xC0, actor_address + 0xF4, value);
    w_u16(actor_address + 0xE6, -25);
    w_u16(actor_address + 0xE4, 0);
    w_u16(actor_address + 0xE8, -450);
    return 0;
}

uint32 sub_800C8DD0(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 control_address;
    uint32 position_parameter;
    uint32 direction_parameter;
    uint32 first_word;
    uint32 second_word;
    uint32 object_address;
    uint32 target_address;
    uint32 value;

    FUNCTION_MARKER(0x800C8DD0, "s19a");
    control_address = actor_address + 0x20;
    value = sub_80026EC0(control_address, argument, context);
    if ((sint32)value < 0)
    {
        return 0xFFFFFFFF;
    }
    position_parameter = gcl_get_option(112);
    direction_parameter = gcl_get_option(100);
    value = sub_800276FC(control_address, position_parameter, direction_parameter);
    value = sub_8002777C(control_address, 13, value);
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
    value = string_code(0x800E2C30);
    initialize_character_object(actor_address + 0x9C, value, 0x32D, 0);
    object_address = r_u32(actor_address + 0x9C);
    value = actor_address + 0x134;
    w_u32(object_address + 0x38, value);
    value = set_character_object_context(actor_address + 0x9C, actor_address + 0x144, value);
    preserve_result(value);
    w_u16(actor_address + 0x272, 175);
    w_u16(actor_address + 0x270, 0);
    w_u16(actor_address + 0x274, 600);
    sub_800C8BF8(actor_address);
    sub_800C8CE4(actor_address);
    target_address = sub_8002EBF4();
    w_u32(actor_address + 0x2A0, target_address);
    if (target_address == 0)
    {
        return 0xFFFFFFFF;
    }
    sub_8002F564(target_address, 21, 2, 0x800C5A88);
    return 0;
}

uint32 sub_800C89CC(uint32 actor_address)
{
    uint32 value;
    uint32 first_word;
    uint32 second_word;
    uint32 primitive_address;

    FUNCTION_MARKER(0x800C89CC, "s19a");
    value = gcl_get_option(109);
    if (value != 0)
    {
        value = sub_800219DC(value);
        w_u16(actor_address + 0x348, value);
    }
    else
    {
        w_u16(actor_address + 0x348, 0);
    }
    w_u16(actor_address + 0x348, 0);
    value = gcl_get_option(108);
    if (value != 0)
    {
        value = sub_800219DC(value);
        w_u16(actor_address + 0x34A, value);
    }
    else
    {
        w_u16(actor_address + 0x34A, 0);
    }
    value = gcl_get_option(119);
    if (value != 0)
    {
        value = sub_800219DC(value);
        w_u16(actor_address + 0x34C, value);
        if ((value & 0xFFFF) > 512)
        {
            w_u16(actor_address + 0x34C, 512);
        }
    }
    else
    {
        w_u16(actor_address + 0x34C, 0);
    }
    value = gcl_get_option(120);
    if (value != 0)
    {
        value = sub_800219DC(value);
        w_u16(actor_address + 0x34E, value);
        if ((value & 0xFFFF) > 1024)
        {
            w_u16(actor_address + 0x34E, 1024);
        }
    }
    else
    {
        w_u16(actor_address + 0x34E, 0);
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
    w_u32(actor_address + 0x278, first_word);
    w_u32(actor_address + 0x278, first_word);
    w_u32(actor_address + 0x27C, second_word);
    w_u32(actor_address + 0x27C, second_word);
    if (r_s16(actor_address + 0x278) > 512)
    {
        w_u16(actor_address + 0x278, 512);
    }
    w_u16(actor_address + 0xEC, 0);
    primitive_address = r_u32(actor_address + 0x1B4);
    (void)r_u32(actor_address + 0x1B8);
    sub_800D35A0(primitive_address, 0, 255, 0);
    value = gcl_get_option(114);
    if (value != 0)
    {
        value = sub_800C7B4C(value, actor_address + 0x1C0);
        w_u16(actor_address + 0x1BC, value);
        w_u16(actor_address + 0x1BE, 0);
    }
    else
    {
        w_u16(actor_address + 0x1BC, 0);
    }
    value = gcl_get_option(111);
    w_u32(actor_address + 0x2BC, value == 0 ? 1 : 0);
    value = r_u16(actor_address + 0x348);
    if (value == 2)
    {
        (void)r_u32(actor_address + 0x1C0);
        first_word = r_u32(actor_address + 0x1C0);
        (void)r_u32(actor_address + 0x1C4);
        second_word = r_u32(actor_address + 0x1C4);
        w_u32(actor_address + 0x240, first_word);
        w_u32(actor_address + 0x240, first_word);
        w_u32(actor_address + 0x244, second_word);
        w_u32(actor_address + 0x244, second_word);
        value = r_u16(actor_address + 0x348);
    }
    w_u32(actor_address + 0x2A8, 0);
    w_u32(actor_address + 0x2B0, value == 2 ? 3 : 1);
    value = r_u32(actor_address + 0x2BC);
    w_u32(actor_address + 0x2B4, 0);
    w_u32(actor_address + 0x2C0, 0);
    w_u32(actor_address + 0x2A4, value == 0 ? 1 : 0);
    return 0;
}

uint32 sub_800DF898(uint32 object_address, uint32 hash, uint32 flags)
{
    uint32 context, map, object;

    FUNCTION_MARKER(0x800DF898, "s19a");
    function_80016768(object_address, 0xE4);
    context = r_u32(0x800AE130);
    w_u32(object_address + 4, flags);
    w_u16(object_address + 0xC, context);
    map = sub_80033364(context);
    object = sub_800DF9BC(hash, r_u32(map + 0xC));
    w_u32(object_address, object);
    return object;
}

uint32 sub_800DF9BC(uint32 resource, uint32 model_context)
{
    FUNCTION_MARKER(0x800DF9BC, "s19a");
    set_transform_matrix(xport_guest_ref(0x8009FB84));
    return sub_800DF99C(resource, model_context);
}

sint32 sub_800CC13C(void)
{
    FUNCTION_MARKER(0x800CC13C, "s19a");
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

uint32 sub_800CC1BC(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CC1BC, "s19a");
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
    sint32 mode = sub_800CC13C();
    if (mode < 0) {
        return mode;
    }
    uint32 mode_offset = mode * 4;
    sint32 index = sub_800CC0FC(actor_address);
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

uint32 sub_800CC378(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CC378, "s19a");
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

uint32 sub_800CC5F0(void)
{
    FUNCTION_MARKER(0x800CC5F0, "s19a");
    uint32 actor_address = actor_new(4, 0xA4);
    if (!actor_address) {
        return 0;
    }
    actor_set_named(actor_address, 0x800CC1BC, 0x800CC370, 0x800E3364);
    if ((sint32)sub_800CC378(actor_address) < 0) {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800C6930(uint32 actor_address)
{
    FUNCTION_MARKER(0x800C6930, "s19a");
    uint32 parameter = gcl_get_option('m');
    w_u32(actor_address + 0x20, sub_800219DC(parameter));
    parameter = gcl_get_option('n');
    uint32 count = sub_800219DC(parameter);
    w_u32(actor_address + 0x24, count);
    uint32 cursor = allocate_heap2_block(count << 3);
    if (!cursor) {
        report_assertion(0x800E2BA4, 0x4D);
    }
    w_u32(actor_address + 0x28, cursor);
    if (!gcl_get_option('s')) {
        report_assertion(0x800E2BA4, 0x50);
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
            report_assertion(0x800E2BA4, 0x57);
        }
        w_u32(cursor + 4, sub_800219DC(parameter));
        ++processed;
        cursor += 8;
    }
    return 0;
}

uint32 sub_800C6874(uint32 actor_address)
{
    FUNCTION_MARKER(0x800C6874, "s19a");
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

uint32 sub_800C6A48(void)
{
    FUNCTION_MARKER(0x800C6A48, "s19a");
    uint32 actor_address = actor_new(6, 0x2C);
    if (!actor_address) {
        return 0;
    }
    actor_set_named(actor_address, 0x800C6874, 0x800C690C, 0x800E2BA4);
    if ((sint32)sub_800C6930(actor_address) < 0) {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800C6ABC(uint32 actor_address, uint32 packet_address, sint32 digit, sint32 divisor)
{
    FUNCTION_MARKER(0x800C6ABC, "s19a");
    uint32 width = r_u32(actor_address + 0x48);
    uint32 left_product = width * digit;
    uint32 left_quotient;
    if (!divisor) {
        left_quotient = (sint32)left_product < 0 ? 1 : 0xFFFFFFFF;
        trap(7);
    } else if (divisor == -1 && left_product == 0x80000000) {
        left_quotient = 0x80000000;
        trap(6);
    } else {
        left_quotient = (uint32)((sint32)left_product / divisor);
    }
    uint32 next_digit = digit + 1u;
    uint32 right_product = width * next_digit;
    uint32 right_quotient;
    if (!divisor) {
        right_quotient = (sint32)right_product < 0 ? 1 : 0xFFFFFFFF;
        trap(7);
    } else if (divisor == -1 && right_product == 0x80000000) {
        right_quotient = 0x80000000;
        trap(6);
    } else {
        right_quotient = (uint32)((sint32)right_product / divisor);
    }
    uint32 u = r_u32(actor_address + 0x44);
    uint32 v = r_u32(actor_address + 0x4C);
    uint32 height = r_u32(actor_address + 0x50);
    w_u8(packet_address + 13, v);
    w_u8(packet_address + 21, v);
    uint32 result = v + height;
    w_u8(packet_address + 29, result);
    w_u8(packet_address + 37, result);
    uint32 left = u + left_quotient;
    w_u8(packet_address + 12, left);
    w_u8(packet_address + 28, left);
    uint32 right = u + right_quotient;
    w_u8(packet_address + 20, right);
    w_u8(packet_address + 36, right);
    return result;
}

static uint32 sub_800C6B80(uint32 actor_address)
{
    FUNCTION_MARKER(0x800C6B80, "s19a");
    uint32 ticks = r_u32(actor_address + 0x5C);
    uint32 primitive_address = r_u32(actor_address + 0x20);
    uint32 front_address = r_u32(primitive_address + 0x40);
    uint32 back_address = r_u32(primitive_address + 0x44);
    sint32 seconds = (sint32)ticks / 30;
    if (ticks == seconds * 30u) {
        sint32 eligible = r_s32(actor_address + 0x60);
        if (eligible >= 0) {
            uint32 tick_argument = ticks;
            GCL_ARGUMENTS arguments;
            arguments.count = 1;
            arguments.values = xport_host_ref(&tick_argument);
            uint32 procedure = r_u32(actor_address + 0x60);
            (void)gcl_exec_procedure_ref(procedure, xport_host_ref(&arguments));
        }
    }
    if (!seconds) {
        sint32 procedure = r_s32(actor_address + 0x64);
        if (procedure >= 0) {
            (void)gcl_exec_procedure_ref(procedure, xport_guest_ref(0));
            w_u32(actor_address + 0x64, 0xFFFFFFFF);
        }
    }
    sint32 minutes = seconds / 60;
    sint32 remaining_seconds = seconds % 60;
    sint32 second_tens = remaining_seconds / 10;
    sint32 second_units = remaining_seconds % 10;
    sint32 minute_tens = minutes / 10;
    sint32 minute_units = minutes % 10;
    (void)sub_800C6ABC(actor_address, front_address, second_units, 10);
    (void)sub_800C6ABC(actor_address, back_address, second_units, 10);
    (void)sub_800C6ABC(actor_address, front_address + 40, second_tens, 10);
    (void)sub_800C6ABC(actor_address, back_address + 40, second_tens, 10);
    (void)sub_800C6ABC(actor_address, front_address + 120, minute_units, 10);
    (void)sub_800C6ABC(actor_address, back_address + 120, minute_units, 10);
    (void)sub_800C6ABC(actor_address, front_address + 160, minute_tens, 10);
    (void)sub_800C6ABC(actor_address, back_address + 160, minute_tens, 10);
    ticks = r_u32(actor_address + 0x5C);
    w_u32(actor_address + 0x5C, ticks - 1);
    uint32 frame = r_u32(0x800AE0A0);
    primitive_address = r_u32(actor_address + 0x20);
    uint32 destination = r_u32(primitive_address + (frame << 2) + 0x40);
    uint32 result = 0;
    for (uint32 index = 0; index < 5; ++index) {
        result = r_u16(actor_address + 0x24);
        w_u16(destination, result);
        destination += 40;
    }
    return result;
}

uint32 sub_800C6E1C(uint32 actor_address)
{
    FUNCTION_MARKER(0x800C6E1C, "s19a");
    uint32 parameter = gcl_get_option('t');
    uint32 ticks = parameter ? sub_800219DC(parameter) + 29 : 0x1535;
    w_u32(actor_address + 0x5C, ticks);
    parameter = gcl_get_option('e');
    uint32 procedure = parameter ? sub_800219DC(gcl_next_parameter()) : 0xFFFFFFFF;
    w_u32(actor_address + 0x60, procedure);
    parameter = gcl_get_option('z');
    procedure = parameter ? sub_800219DC(gcl_next_parameter()) : 0xFFFFFFFF;
    w_u32(actor_address + 0x64, procedure);
    uint32 primitive_address = sub_8001C50C(0x812, 5, 0, 0, 0);
    if (primitive_address) {
        (void)sub_800189C0(primitive_address);
        w_u16(primitive_address + 0x28, r_u32(0x800AE130));
    }
    w_u32(actor_address + 0x20, primitive_address);
    uint32 front_address = r_u32(primitive_address + 0x40);
    uint32 back_address = r_u32(primitive_address + 0x44);
    uint32 texture_address = sub_8001E310(string_code(0x800E2BAC));
    for (uint32 quad = 0; quad < 5; ++quad) {
        if (quad == 2) {
            texture_address = sub_8001E310(string_code(0x800E2BE8));
            (void)r_u8(texture_address + 8);
            (void)preserve_result(texture_address);
            w_u8(front_address + 83, 9);
            w_u8(front_address + 87, 0x2C);
            (void)preserve_result(string_code(0x800E2C00));
        }
        if (quad == 3) {
            texture_address = sub_8001E310(string_code(0x800E2BAC));
            w_u32(actor_address + 0x44, r_u8(texture_address + 8));
            w_u32(actor_address + 0x48, r_u8(texture_address + 10) + 1);
            w_u32(actor_address + 0x4C, r_u8(texture_address + 9));
            w_u32(actor_address + 0x50, r_u8(texture_address + 11) + 1);
        }
        for (uint32 buffer = 0; buffer < 2; ++buffer) {
            uint32 packet_address = (buffer ? back_address : front_address) + quad * 40;
            if (quad != 2 || buffer) {
                w_u8(packet_address + 3, 9);
                w_u8(packet_address + 7, 0x2C);
            }
            uint32 u = r_u8(texture_address + 8);
            uint32 width = r_u8(texture_address + 10);
            uint32 v;
            uint32 bottom;
            uint32 right;
            if (quad == 2) {
                v = r_u8(texture_address + 9);
                uint32 height = r_u8(texture_address + 11);
                right = u + width;
                bottom = v + height;
                w_u8(packet_address + 12, u);
                w_u8(packet_address + 13, v);
                w_u8(packet_address + 20, right);
                w_u8(packet_address + 21, v);
                w_u8(packet_address + 28, u);
                w_u8(packet_address + 29, bottom);
                w_u8(packet_address + 36, right);
                w_u8(packet_address + 37, bottom);
            } else {
                uint32 height = r_u8(texture_address + 11) + 1;
                v = r_u8(texture_address + 9);
                bottom = v + height;
                right = u + (width + 1) / 10;
                w_u8(packet_address + 12, u);
                w_u8(packet_address + 13, v);
                w_u8(packet_address + 21, v);
                w_u8(packet_address + 28, u);
                w_u8(packet_address + 29, bottom);
                w_u8(packet_address + 37, bottom);
                w_u8(packet_address + 20, right);
                w_u8(packet_address + 36, right);
                (void)preserve_result((width + 1) / 10);
            }
            uint32 page = r_u16(texture_address + 4);
            w_u16(packet_address + 22, page);
            if (quad == 2) {
                uint32 clut = r_u16(texture_address + 6);
                w_u16(packet_address + 14, clut);
                (void)preserve_result(clut);
                page = r_u16(packet_address + 22);
            } else {
                page = r_u16(packet_address + 22);
                uint32 clut = r_u16(texture_address + 6);
                w_u16(packet_address + 14, clut);
            }
            (void)preserve_result(((page << 4) & 0x100) + ((page >> 2) & 0x200));
            w_u8(packet_address + 4, 0xFF);
            w_u8(packet_address + 5, 0xD0);
            w_u8(packet_address + 6, 0xD0);
            uint32 left = 134 - quad * 16;
            w_u16(packet_address + 8, left);
            w_u16(packet_address + 10, 0xFF9C);
            w_u16(packet_address + 16, left + 16);
            w_u16(packet_address + 18, 0xFF9C);
            w_u16(packet_address + 24, left);
            w_u16(packet_address + 26, 0xFFAE);
            w_u16(packet_address + 32, left + 16);
            w_u16(packet_address + 34, 0xFFAE);
            SetSemiTrans((POLY_FT4 *)psx_addr(packet_address, sizeof(POLY_FT4)), 1);
        }
    }
    w_u32(actor_address + 0x24, 1);
    for (uint32 offset = 0x28; offset <= 0x40; offset += 4) {
        w_u32(actor_address + offset, 0);
    }
    w_u32(actor_address + 0x54, 0);
    return 0;
}

uint32 sub_800C7AAC(void)
{
    FUNCTION_MARKER(0x800C7AAC, "s19a");
    uint32 actor_address = actor_new(5, 0x68);
    if (!actor_address) {
        return 0;
    }
    actor_set_named(actor_address, 0x800C6B80, 0x800C6DDC, 0x800E2C14);
    if ((sint32)sub_800C6E1C(actor_address) < 0) {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800CF72C(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CF72C, "s19a");
    uint32 state = r_u32(actor_address + 0xC18);
    if (state == 3) {
        return sub_800CE4C0(actor_address);
    }
    if (state == 4) {
        return sub_800CE4D4(actor_address);
    }
    return 4;
}

uint32 sub_800CEB70(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CEB70, "s19a");
    sub_800CDB04(actor_address);
    sub_800CF7CC(actor_address);
    return sub_800CE9D8(actor_address);
}

uint32 sub_800CF7CC(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CF7CC, "s19a");
    uint32 state = r_u32(actor_address + 0xC10);
    w_u16(actor_address + 0xC0A, 0xFFFFFFFF);
    w_u32(actor_address + 0xBFC, 0);
    if (state == 0) {
        sub_800CF77C(actor_address);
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

uint32 sub_800CF77C(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CF77C, "s19a");
    uint32 state = r_u32(actor_address + 0xC14);
    if (state == 0) {
        return sub_800CF560(actor_address);
    }
    if (state == 1) {
        return sub_800CF72C(actor_address);
    }
    return 1;
}

uint32 sub_800CF560(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CF560, "s19a");
    uint32 state = r_u32(actor_address + 0xC18);
    uint32 result;
    if (state == 0) {
        result = sub_800CF444(actor_address);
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
        result = state == 1 ? sub_800CF498(actor_address) : sub_800CF31C(actor_address);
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
    result = sub_800CF15C(actor_address);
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

uint32 sub_800CF444(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CF444, "s19a");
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

uint32 sub_800CF498(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CF498, "s19a");
    uint32 result = sub_800CEE6C(actor_address);
    if (result != 0) {
        return 1;
    }
    uint32 count = r_u32(actor_address + 0xC1C);
    w_u32(actor_address + 0xC1C, count + 1);
    return 0;
}

uint32 sub_800CEE6C(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CEE6C, "s19a");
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

uint32 sub_800CF0F0(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CF0F0, "s19a");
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

uint32 sub_800CF15C(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CF15C, "s19a");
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
            sub_800CF02C(actor_address, command);
        } else if (command == 30) {
            uint32 incoming_result = preserve_result(command << 2);
            sub_800CE0A0(actor_address, parameter, incoming_result);
        } else {
            uint32 action = r_u32(0x800C5C50 + (command << 2));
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

static uint32 sub_800CF31C(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CF31C, "s19a");
    sint32 state = r_s16(actor_address + 0xC08);
    if (state == 32001) {
        if (sub_800CF0F0(actor_address) != 0) {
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

static uint32 sub_800CF02C(uint32 actor_address, uint32 voice_command)
{
    FUNCTION_MARKER(0x800CF02C, "s19a");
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

uint32 sub_800DB744(uint32 argument, uint32 context)
{
    FUNCTION_MARKER(0x800DB744, "s19a");
    uint32 actor_address = actor_new(5, 0x2B0);
    if (actor_address == 0) {
        return 0;
    }
    actor_set_named(actor_address, 0x800DAE58, 0x800DB354, 0x800E3958);
    if ((sint32)sub_800DB554(actor_address, argument, context) < 0) {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800DCDB8(uint32 argument, uint32 context)
{
    FUNCTION_MARKER(0x800DCDB8, "s19a");
    uint32 actor_address = actor_new(5, 0x620);
    if (actor_address == 0) {
        return 0;
    }
    actor_set_named(actor_address, 0x800DC0CC, 0x800DC9C4, 0x800E3974);
    if ((sint32)sub_800DCAFC(actor_address, argument, context) < 0) {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

void sub_800C9FD4(uint32 value)
{
    FUNCTION_MARKER(0x800C9FD4, "s19a");
    w_u32(0x800E3CEC, value);
}

static void sub_800D9498(uint32 value)
{
    FUNCTION_MARKER(0x800D9498, "s19a");
    w_u32(0x800E421C, value);
}

static uint32 sub_800CA1B8(void)
{
    uint32 remaining;

    FUNCTION_MARKER(0x800CA1B8, "s19a");
    remaining = r_u32(0x800E3D30);
    if (remaining != 0 && !(remaining & 0x80000000))
    {
        sub_8005F5F0(0x800C5BB0, 1);
        sub_8005F5F0(0x800C5BB4, 2);
        remaining = r_u32(0x800E3D30) - 1;
        w_u32(0x800E3D30, remaining);
    }
    else
    {
        w_u32(0x800E3D30, 0);
    }
    return remaining;
}

uint32 sub_800CA57C(uint32 *output)
{
    uint32 value;

    FUNCTION_MARKER(0x800CA57C, "s19a");
    value = 128;
    if (r_u32(0x800E3D04) & 1)
    {
        value = 130;
    }
    *output = value;
    return value;
}

uint32 sub_800CA284(void)
{
    uint32 count, index, entry_address;

    FUNCTION_MARKER(0x800CA284, "s19a");
    count = r_u32(0x800E3B68);
    if (!count || (count & 0x80000000))
    {
        return count;
    }
    index = 0;
    entry_address = 0x800E3CA8;
    do
    {
        w_u32(entry_address, 255);
        count = r_u32(0x800E3B68);
        ++index;
        entry_address += 4;
    } while ((index ^ 0x80000000) < (count ^ 0x80000000));
    return 0;
}

sint32 sub_800CA53C(sint32 divisor)
{
    sint32 dividend;

    FUNCTION_MARKER(0x800CA53C, "s19a");
    dividend = r_s32(0x800E3B6C);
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

sint32 sub_800D97CC(sint32 divisor)
{
    sint32 dividend;

    FUNCTION_MARKER(0x800D97CC, "s19a");
    dividend = r_s32(0x800E4108);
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

uint32 sub_800CA15C(uint32 vector_address, uint32 flags)
{
    uint32 x, y, z, previous_flags, timer;

    FUNCTION_MARKER(0x800CA15C, "s19a");
    x = r_u16(vector_address);
    w_u16(0x800E3B00, x);
    previous_flags = r_u32(0x800E3AF8);
    y = r_u16(vector_address + 2);
    w_u16(0x800E3B02, y);
    z = r_u16(vector_address + 4);
    timer = r_u32(0x800E3A68);
    w_u32(0x800E3AF8, previous_flags | 1 | flags);
    w_u16(0x800E3B04, z);
    if (!timer)
    {
        w_u32(0x800E3A68, 32);
    }
    return 32;
}

uint32 sub_800D9510(void)
{
    uint32 owner_address, object_address, scalar, flags, first, second;

    FUNCTION_MARKER(0x800D9510, "s19a");
    owner_address = r_u32(0x800B7E50);
    object_address = r_u32(r_u32(owner_address + 0x2C) + 8);
    scalar = sub_8005E6E8(object_address, xport_guest_ref(0x800AE178), 0xFFFFFFFF);
    w_u32(0x800E4120, scalar);
    flags = r_u32(0x800AE18C);
    /* retain both physical reads and writes of each aligned vector word */
    r_masked_u32(0x800AE178, 15);
    first = r_masked_u32(0x800AE178, 15);
    r_masked_u32(0x800AE17C, 15);
    second = r_masked_u32(0x800AE17C, 15);
    w_masked_u32(0x800E4128, first, 15);
    w_masked_u32(0x800E4128, first, 15);
    w_masked_u32(0x800E412C, second, 15);
    w_masked_u32(0x800E412C, second, 15);
    w_u32(0x800E4124, flags);
    return flags;
}

void sub_800D00BC(uint32 actor_address)
{
    FUNCTION_MARKER(0x800D00BC, "s19a");
    sub_800D0044(actor_address);
    return;
}

void sub_800DE84C(uint32 actor_address)
{
    FUNCTION_MARKER(0x800DE84C, "s19a");
    sub_800DE15C(actor_address);
    sub_800DE07C(actor_address);
    return;
}

static uint32 sub_800C8FB0_s19a(uint32 argument, uint32 context)
{
    uint32 actor_address;
    uint32 value;

    FUNCTION_MARKER(0x800C8FB0, "s19a");
    actor_address = actor_new(4, 0x350);
    if (actor_address == 0)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800C8608, 0x800C8F40, 0x800E2C3C);
    value = sub_800C8DD0(actor_address, argument, context);
    if ((sint32)value < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    sub_800C89CC(actor_address);
    return actor_address;
}

uint32 sub_800D5994(void)
{
    FUNCTION_MARKER(0x800D5994, "s19a");
    return r_u32(0x800E3F60);
}

uint32 sub_800CEB00(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CEB00, "s19a");
    w_u32(actor_address + 0xBD0, 0x800CE75C);
    w_u32(actor_address + 0xBD8, 0);
    w_u16(actor_address + 0x70, 0);
    w_u16(actor_address + 0x6C, 0);
    return 0x800CE75C;
}

uint32 sub_800D6EE8(uint32 actor_address)
{
    uint32 counter, value;

    FUNCTION_MARKER(0x800D6EE8, "s19a");
    counter = r_u32(actor_address + 0xB28);
    value = r_u32(actor_address + 0xC2C);
    w_u32(actor_address + 0xB28, counter + 1);
    w_u16(actor_address + 0xB48, value);
    return 0;
}

uint32 sub_800CC820(uint32 unused_argument, uint32 output_address)
{
    uint32 count, parameter_address, value;

    FUNCTION_MARKER(0x800CC820, "s19a");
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

uint32 sub_800CC87C(uint32 unused_argument, uint32 output_address)
{
    uint32 count, parameter_address, value;

    FUNCTION_MARKER(0x800CC87C, "s19a");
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

uint32 sub_800D0180(uint32 unused_argument, uint32 output_address)
{
    uint32 count, parameter_address, value;

    FUNCTION_MARKER(0x800D0180, "s19a");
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

uint32 sub_800D9678(uint32 unused_argument, uint32 output_address)
{
    uint32 count, parameter_address, value;

    FUNCTION_MARKER(0x800D9678, "s19a");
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

uint32 sub_800CC8D8(uint32 unused_argument, uint32 output_address)
{
    uint32 count, parameter_address, value;

    FUNCTION_MARKER(0x800CC8D8, "s19a");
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

uint32 sub_800D01DC(uint32 unused_argument, uint32 output_address)
{
    uint32 count, parameter_address, value;

    FUNCTION_MARKER(0x800D01DC, "s19a");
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

uint32 sub_800CB1D0(uint32 actor_address, uint32 record_address)
{
    uint32 count, index;
    sint32 identifier;

    FUNCTION_MARKER(0x800CB1D0, "s19a");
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

static uint32 sub_800CBFF8(uint32 first_argument, uint32 second_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800CBFF8, "s19a");
    actor_address = actor_new(4, 0x28);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800CB864, 0x800CB8FC, 0x800E3310);
    sub_800CBB28(actor_address, first_argument, second_argument);
    return actor_address;
}

uint32 sub_800D0748(uint32 first_argument, uint32 second_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D0748, "s19a");
    actor_address = actor_new(4, 0xC40);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800CFB68, 0x800D00BC, 0x800E3604);
    sub_800D0314(actor_address, first_argument, second_argument);
    return actor_address;
}

uint32 sub_800DA70C(uint32 first_argument, uint32 second_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800DA70C, "s19a");
    actor_address = actor_new(4, 0x24);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800DA3F0, 0x800DA440, 0x800E3938);
    sub_800DA490_s19a(actor_address, first_argument, second_argument);
    return actor_address;
}

uint32 sub_800DADD4(uint32 argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800DADD4, "s19a");
    actor_address = actor_new(5, 0x39C);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800DAADC, 0x800DABDC, 0x800E394C);
    if ((sint32)sub_800DAC1C_s19a(actor_address, argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

static uint32 sub_800CDAB8_s19a(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue)
{
    uint32 blend_enabled, code, u, v, width, height, right, bottom;
    uint32 page, clut, result;

    FUNCTION_MARKER(0x800CDAB8, "s19a");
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

uint32 sub_800D5440(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue)
{
    uint32 blend_enabled, code, u, v, width, height, right, bottom;
    uint32 page, clut, result;

    FUNCTION_MARKER(0x800D5440, "s19a");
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

uint32 sub_800CD6B0(uint32 actor_address)
{
    uint32 destination, source, first, second, third, fourth, state, flags;

    FUNCTION_MARKER(0x800CD6B0, "s19a");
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

uint32 sub_800CE6B0(uint32 flags)
{
    uint32 index;

    FUNCTION_MARKER(0x800CE6B0, "s19a");
    for (index = 0; index < 13; ++index)
    {
        if (flags & (1U << index))
        {
            return index + 2;
        }
    }
    return 0xFFFFFFFF;
}

uint32 sub_800D484C(uint32 actor_address, uint32 selector)
{
    uint32 entry_address, slot_address, index, callback;

    FUNCTION_MARKER(0x800D484C, "s19a");
    entry_address = 0x800C5DB0 + (selector << 2);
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

static uint32 sub_800D4898(uint32 actor_address, uint32 callback)
{
    uint32 index, slot_address;

    FUNCTION_MARKER(0x800D4898, "s19a");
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

uint32 sub_800D6F04(uint32 actor_address)
{
    uint32 counter;

    FUNCTION_MARKER(0x800D6F04, "s19a");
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

static uint32 sub_800D5B14(uint32 container_address, uint32 point_address, uint32 identifier)
{
    uint32 header_address, records_address, record_address, count, index, code;
    sint32 signed_count, coordinate, boundary;

    FUNCTION_MARKER(0x800D5B14, "s19a");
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

uint32 sub_800D5BF8(uint32 container_address, uint32 point_address)
{
    uint32 header_address, records_address, record_address, count, index, code;
    sint32 signed_count, coordinate, boundary;

    FUNCTION_MARKER(0x800D5BF8, "s19a");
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

uint32 sub_800CB818(void)
{
    uint32 counter;

    FUNCTION_MARKER(0x800CB818, "s19a");
    if (!r_s16(0x800E3CE2))
    {
        return 0xFF;
    }
    if (r_u32(0x800AE1A4) != 0xFF)
    {
        return 0xFF;
    }
    counter = r_u16(0x800E3CE0);
    w_u16(0x800E3CE2, 0);
    counter += 1;
    w_u16(0x800E3CE0, counter);
    return counter;
}

uint32 sub_800CE314(uint32 actor_address)
{
    uint32 active;

    FUNCTION_MARKER(0x800CE314, "s19a");
    active = r_u32(actor_address + 0xBFC) & 0x1FFF;
    if (!active)
    {
        return 0;
    }
    w_u32(actor_address + 0xBD0, 0x800CE75C);
    w_u32(actor_address + 0xBD8, 0);
    w_u16(actor_address + 0x70, 0);
    w_u16(actor_address + 0x6C, 0);
    return 1;
}

static uint32 sub_800CDF00_s19a(uint32 actor_address, uint32 identifier)
{
    uint32 object_address, item_address, index;
    sint32 count;

    FUNCTION_MARKER(0x800CDF00, "s19a");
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

static uint32 sub_800CC77C(uint32 actor_address)
{
    uint32 control_address, object_address, table_address, selector;
    uint32 record_address, source_address, destination_address, index;
    sint32 selector_offset, count;

    FUNCTION_MARKER(0x800CC77C, "s19a");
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

uint32 sub_800D94B8(void)
{
    uint32 saved_value, first_word, second_word;
    uint32 address, left_address, lane, left_word, right_word, mask;

    FUNCTION_MARKER(0x800D94B8, "s19a");
    first_word = r_u32(0x800E4228);
    w_u32(0x800E4120, first_word);
    saved_value = r_u32(0x800E422C);
    address = 0x800E4230;
    left_address = address + 3;
    lane = left_address & 3;
    left_word = r_masked_u32(left_address & 0xFFFFFFFC, (1U << (lane + 1)) - 1);
    left_word <<= (3 - lane) * 8;
    lane = address & 3;
    right_word = r_masked_u32(address & 0xFFFFFFFC, (0xFU << lane) & 0xF);
    mask = 0xFFFFFFFF >> (lane * 8);
    first_word = (left_word & ~mask) | (right_word >> (lane * 8));
    address = 0x800E4230 + 4;
    left_address = address + 3;
    lane = left_address & 3;
    left_word = r_masked_u32(left_address & 0xFFFFFFFC, (1U << (lane + 1)) - 1);
    left_word <<= (3 - lane) * 8;
    lane = address & 3;
    right_word = r_masked_u32(address & 0xFFFFFFFC, (0xFU << lane) & 0xF);
    mask = 0xFFFFFFFF >> (lane * 8);
    second_word = (left_word & ~mask) | (right_word >> (lane * 8));
    address = 0x800E4128;
    left_address = address + 3;
    lane = left_address & 3;
    w_masked_u32(left_address & 0xFFFFFFFC, first_word >> ((3 - lane) * 8), (1U << (lane + 1)) - 1);
    lane = address & 3;
    w_masked_u32(address & 0xFFFFFFFC, first_word << (lane * 8), (0xFU << lane) & 0xF);
    address = 0x800E4128 + 4;
    left_address = address + 3;
    lane = left_address & 3;
    w_masked_u32(left_address & 0xFFFFFFFC, second_word >> ((3 - lane) * 8), (1U << (lane + 1)) - 1);
    lane = address & 3;
    w_masked_u32(address & 0xFFFFFFFC, second_word << (lane * 8), (0xFU << lane) & 0xF);
    w_u32(0x800E4124, saved_value);
    return saved_value;
}

uint32 sub_800DA248(void)
{
    uint32 state, low_byte, saved_value, first_word, second_word;
    uint32 address, left_address, lane, left_word, right_word, mask;

    FUNCTION_MARKER(0x800DA248, "s19a");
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
    address = 0x800E4230;
    left_address = address + 3;
    lane = left_address & 3;
    w_masked_u32(left_address & 0xFFFFFFFC, first_word >> ((3 - lane) * 8), (1U << (lane + 1)) - 1);
    lane = address & 3;
    w_masked_u32(address & 0xFFFFFFFC, first_word << (lane * 8), (0xFU << lane) & 0xF);
    address = 0x800E4230 + 4;
    left_address = address + 3;
    lane = left_address & 3;
    w_masked_u32(left_address & 0xFFFFFFFC, second_word >> ((3 - lane) * 8), (1U << (lane + 1)) - 1);
    lane = address & 3;
    w_masked_u32(address & 0xFFFFFFFC, second_word << (lane * 8), (0xFU << lane) & 0xF);
    w_u32(0x800E4228, state);
    w_u32(0x800E422C, saved_value);
    return saved_value;
}

uint32 sub_800D6938(uint32 actor_address)
{
    uint32 result, first_word, second_word;
    uint32 address, left_address, lane, left_word, right_word, mask;

    FUNCTION_MARKER(0x800D6938, "s19a");
    result = r_u32(0x800E4120);
    w_u32(actor_address + 0xBF0, result);
    address = 0x800E4128;
    left_address = address + 3;
    lane = left_address & 3;
    left_word = r_masked_u32(left_address & 0xFFFFFFFC, (1U << (lane + 1)) - 1);
    left_word <<= (3 - lane) * 8;
    lane = address & 3;
    right_word = r_masked_u32(address & 0xFFFFFFFC, (0xFU << lane) & 0xF);
    mask = 0xFFFFFFFF >> (lane * 8);
    first_word = (left_word & ~mask) | (right_word >> (lane * 8));
    address = 0x800E4128 + 4;
    left_address = address + 3;
    lane = left_address & 3;
    left_word = r_masked_u32(left_address & 0xFFFFFFFC, (1U << (lane + 1)) - 1);
    left_word <<= (3 - lane) * 8;
    lane = address & 3;
    right_word = r_masked_u32(address & 0xFFFFFFFC, (0xFU << lane) & 0xF);
    mask = 0xFFFFFFFF >> (lane * 8);
    second_word = (left_word & ~mask) | (right_word >> (lane * 8));
    address = actor_address + 0xBDC;
    left_address = address + 3;
    lane = left_address & 3;
    w_masked_u32(left_address & 0xFFFFFFFC, first_word >> ((3 - lane) * 8), (1U << (lane + 1)) - 1);
    lane = address & 3;
    w_masked_u32(address & 0xFFFFFFFC, first_word << (lane * 8), (0xFU << lane) & 0xF);
    address = actor_address + 0xBE0;
    left_address = address + 3;
    lane = left_address & 3;
    w_masked_u32(left_address & 0xFFFFFFFC, second_word >> ((3 - lane) * 8), (1U << (lane + 1)) - 1);
    lane = address & 3;
    w_masked_u32(address & 0xFFFFFFFC, second_word << (lane * 8), (0xFU << lane) & 0xF);
    result = r_u32(0x800E4124);
    w_u32(actor_address + 0xBF4, result);
    return result;
}

uint32 sub_800D00DC(uint32 actor_address)
{
    uint32 object_address, table_address, selector, record_address;
    uint32 source_address, destination_address, index;
    sint32 count;

    FUNCTION_MARKER(0x800D00DC, "s19a");
    object_address = r_u32(actor_address + 0x4C);
    object_address = r_u32(object_address + 8);
    object_address = r_u32(object_address);
    selector = (uint32)r_s8(actor_address + 0xB79);
    table_address = r_u32(object_address + 0x18);
    record_address = table_address + (selector << 3);
    count = r_s16(record_address);
    w_u32(actor_address + 0x9E8, (uint32)count);
    if (count <= 0)
    {
        return 0xFFFFFFFF;
    }
    source_address = r_u32(record_address + 4);
    destination_address = actor_address;
    index = 0;
    do
    {
        w_u16(destination_address + 0x9EC, r_u16(source_address));
        w_u16(destination_address + 0x9EE, r_u16(source_address + 4));
        w_u16(destination_address + 0x9F0, r_u16(source_address + 2));
        w_u16(destination_address + 0x9F2, r_u16(source_address + 6));
        source_address += 8;
        index += 1;
        count = r_s32(actor_address + 0x9E8);
        destination_address += 8;
    } while ((sint32)index < count);
    return 0;
}

uint32 sub_800D686C(uint32 actor_address)
{
    uint32 result, first_word, second_word;
    uint32 address, left_address, lane, left_word, right_word, mask;

    FUNCTION_MARKER(0x800D686C, "s19a");
    result = r_u32(0x800E4228);
    w_u32(actor_address + 0xBF0, result);
    address = 0x800E4230;
    left_address = address + 3;
    lane = left_address & 3;
    left_word = r_masked_u32(left_address & 0xFFFFFFFC, (1U << (lane + 1)) - 1);
    left_word <<= (3 - lane) * 8;
    lane = address & 3;
    right_word = r_masked_u32(address & 0xFFFFFFFC, (0xFU << lane) & 0xF);
    mask = 0xFFFFFFFF >> (lane * 8);
    first_word = (left_word & ~mask) | (right_word >> (lane * 8));
    address = 0x800E4230 + 4;
    left_address = address + 3;
    lane = left_address & 3;
    left_word = r_masked_u32(left_address & 0xFFFFFFFC, (1U << (lane + 1)) - 1);
    left_word <<= (3 - lane) * 8;
    lane = address & 3;
    right_word = r_masked_u32(address & 0xFFFFFFFC, (0xFU << lane) & 0xF);
    mask = 0xFFFFFFFF >> (lane * 8);
    second_word = (left_word & ~mask) | (right_word >> (lane * 8));
    address = actor_address + 0xBDC;
    left_address = address + 3;
    lane = left_address & 3;
    w_masked_u32(left_address & 0xFFFFFFFC, first_word >> ((3 - lane) * 8), (1U << (lane + 1)) - 1);
    lane = address & 3;
    w_masked_u32(address & 0xFFFFFFFC, first_word << (lane * 8), (0xFU << lane) & 0xF);
    address = actor_address + 0xBE0;
    left_address = address + 3;
    lane = left_address & 3;
    w_masked_u32(left_address & 0xFFFFFFFC, second_word >> ((3 - lane) * 8), (1U << (lane + 1)) - 1);
    lane = address & 3;
    w_masked_u32(address & 0xFFFFFFFC, second_word << (lane * 8), (0xFU << lane) & 0xF);
    result = r_u32(0x800E422C);
    w_u32(actor_address + 0xBF4, result);
    return result;
}

uint32 sub_800D9594(uint32 group, uint32 identifier)
{
    uint32 count, index, record_address;

    FUNCTION_MARKER(0x800D9594, "s19a");
    if (r_u16(0x800E4164) != group)
    {
        return 0;
    }
    count = r_u16(0x800E4166);
    record_address = 0x800E4164;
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

static uint32 sub_800D5D24_s19a(uint32 actor_address, uint32 first_argument, uint32 second_argument)
{
    uint32 result, count, next, value;

    FUNCTION_MARKER(0x800D5D24, "s19a");
    w_u32(actor_address + 0x20, 0);
    result = sub_800D5B14(first_argument, second_argument, 0xCA85);
    if (result)
    {
        w_u32(actor_address + 0x24, 60);
        return 0;
    }
    count = r_u32(actor_address + 0x24);
    if ((sint32)count <= 0)
    {
        return sub_800D5B14(first_argument, second_argument, 0xDC55);
    }
    next = r_u32(actor_address + 0x24);
    value = 360 - (count << 1);
    w_u32(actor_address + 0x20, value);
    w_u32(actor_address + 0x24, next - 1);
    return 1;
}

uint32 sub_800CD814(uint32 actor_address, uint32 controller, uint32 output_address)
{
    uint32 primitive_address, state, code, texture_address, packets_address;

    FUNCTION_MARKER(0x800CD814, "s19a");
    w_u32(actor_address + 0x24, controller);
    primitive_address = sub_8001C50C(0x412, 1, 0, 0x800C5BF0, 0x800C5BE8);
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
    code = string_code(0x800E348C);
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

uint32 sub_800D5F14(uint32 actor_address)
{
    uint32 selector, pose_address, root_address, state_address, state, resource_address;
    sint32 identifier, index;

    FUNCTION_MARKER(0x800D5F14, "s19a");
    selector = sub_800D5DEC(actor_address);
    if (!selector)
    {
        return 0;
    }
    if (r_s16(0x800E40EA) >= 0x30)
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
    sub_800D5E7C_s19a();
    root_address = r_u32(0x800B7E50);
    index = r_s16(0x800E40E8);
    state_address = r_u32(root_address + 0x2C);
    identifier = r_s16(root_address + 0x78);
    state = r_u32(state_address);
    resource_address = r_u32(actor_address + 0x20);
    index -= 1;
    w_u32(0x800AE130, state);
    return sub_800D5798_s19a(pose_address, selector, identifier, index, resource_address);
}

uint32 sub_800D5DEC(uint32 actor_address)
{
    uint32 root_address, link_address, resource_address, result, mode;

    FUNCTION_MARKER(0x800D5DEC, "s19a");
    root_address = r_u32(0x800B7E50);
    link_address = r_u32(root_address + 0x2C);
    resource_address = r_u32(link_address + 8);
    result = sub_800D3FF8();
    if (!result)
    {
        return 0;
    }
    result = sub_800D5D24_s19a(actor_address, resource_address, 0x800AE190);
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

static uint32 sub_800D0E5C_s19a(sint32 first_angle, sint32 second_angle)
{
    uint32 difference;

    FUNCTION_MARKER(0x800D0E5C, "s19a");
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

static uint32 sub_800D5798_s19a(uint32 pose_address, uint32 selector, sint32 identifier, sint32 index, uint32 resource_address)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D5798, "s19a");
    actor_address = actor_new(4, 0x54);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D53B0, 0x800D5720, 0x800E37AC);
    w_u32(actor_address + 0x4C, index);
    if ((sint32)sub_800D5540(actor_address, pose_address, selector, identifier) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x48, resource_address);
    return actor_address;
}

uint32 sub_800D53B0(uint32 actor_address)
{
    uint32 count, next, scaled, value, primitive_address;
    sint32 quotient;

    FUNCTION_MARKER(0x800D53B0, "s19a");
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

uint32 sub_800D1050(uint32 actor_address)
{
    uint32 control_address;

    FUNCTION_MARKER(0x800D1050, "s19a");
    control_address = actor_address + 0x904;
    sub_8002F614(control_address, 7, 5, 0, 3, 0x800C5EC0);
    sub_8002ED58(control_address, actor_address + 0x20);
    return sub_8002F0C8(control_address);
}

static uint32 sub_800D50B4(uint32 actor_address)
{
    FUNCTION_MARKER(0x800D50B4, "s19a");
    if (r_s16(actor_address + 0x8E0) < 49)
    {
        sub_800CDF70(actor_address);
        sub_800D4ED8(actor_address);
        sub_800D4D9C(actor_address);
        sub_800D4DF4(actor_address);
        sub_800D934C(actor_address);
        sub_800D48D0(actor_address);
    }
    return sub_800D3568_s19a(actor_address);
}

uint32 sub_800D5CEC(uint32 container_address, uint32 point_address)
{
    FUNCTION_MARKER(0x800D5CEC, "s19a");
    if (r_s16(0x800E40EA) <= 0)
    {
        return 0;
    }
    return sub_800D5BF8(container_address, point_address);
}

static uint32 sub_800D6654(uint32 actor_address, uint32 parent_address, sint32 joint_index)
{
    uint32 object_address;

    FUNCTION_MARKER(0x800D6654, "s19a");
    object_address = actor_address + 0x28;
    /* the original diagnostic call has no effects and its result is discarded */
    preserve_result(0x800E37C4);
    sub_800369B8(object_address, 0x3B88, 0x36D, 0);
    attach_character_object_joint(object_address, parent_address, joint_index);
    return 0;
}

uint32 sub_800D07CC(uint32 actor_address)
{
    uint32 record_address, flags, callback_address, object_address;

    FUNCTION_MARKER(0x800D07CC, "s19a");
    record_address = r_u32(actor_address + 0x900);
    flags = r_u16(record_address + 6);
    if (!(flags & 2))
    {
        return 0;
    }
    object_address = actor_address + 0x9C;
    if (r_s16(record_address + 0x3E) == 0x24)
    {
        callback_address = 0x800D1F14;
    }
    else
    {
        callback_address = 0x800D22B0;
    }
    w_u32(actor_address + 0x8EC, callback_address);
    w_u32(actor_address + 0x8F4, 0);
    w_u16(actor_address + 0x70, 0);
    w_u16(actor_address + 0x6C, 0);
    sub_800371C4(object_address, 0);
    w_u16(record_address + 6, 0);
    return 1;
}

uint32 sub_800D66C8(uint32 reference_value, uint32 parent_address, sint32 joint_index, uint32 mode, uint32 unused_argument, uint32 source_address, uint32 configuration)
{
    uint32 actor_address;
    uint32 address, left_address, lane, left_word, right_word, mask;
    uint32 first_word, second_word;

    FUNCTION_MARKER(0x800D66C8, "s19a");
    (void)unused_argument;
    actor_address = actor_new(5, 0x124);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D6460, 0x800D6634, 0x800E37D8);
    if ((sint32)sub_800D6654(actor_address, parent_address, joint_index) < 0)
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

void sub_800CABF4(uint32 target_value, uint32 record_address)
{
    uint32 value, minimum, comparison;

    FUNCTION_MARKER(0x800CABF4, "s19a");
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
    minimum = r_u32(0x800E3CEC);
    comparison = (sint32)value < (sint32)minimum;
    if (comparison)
    {
        w_u32(record_address + 0x14, minimum);
    }
    sub_800C9FD4(0);
}

static uint32 sub_800D9174(uint32 actor_address)
{
    sint32 state;

    FUNCTION_MARKER(0x800D9174, "s19a");
    state = r_s16(actor_address + 0xB22);
    if (state == 8)
    {
        sub_800D8B40(actor_address);
    }
    else if (state < 9)
    {
        if (state == 7)
        {
            sub_800D8840_s19a(actor_address);
        }
    }
    else if (state == 9)
    {
        sub_800D893C(actor_address);
    }
    else if (state == 10)
    {
        sub_800D8C34(actor_address);
    }
    if (r_u32(0x800E4118) == 1)
    {
        return 1;
    }
    return sub_800D6BE0(actor_address);
}

uint32 sub_800CA958(uint32 actor_address)
{
    uint32 counter, index, entry_address, child_address, count, sound_code;
    sint32 selected_sound, sound_value, distance, minimum_distance;

    FUNCTION_MARKER(0x800CA958, "s19a");
    counter = r_u32(0x800E3B7C) - 1;
    w_u32(0x800E3B7C, counter);
    if ((sint32)counter < 0)
    {
        w_u32(0x800E3B7C, 0);
    }
    counter = r_u32(0x800E3B7C);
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
    w_u32(0x800E3B7C, 0x1E);
    sound_code = sub_800CA694(selected_sound);
    return sub_8003472C(0, sound_code);
}

uint32 sub_800CAA40(uint32 record_address)
{
    uint32 state, value, link_address, mode, count, limit, result;

    FUNCTION_MARKER(0x800CAA40, "s19a");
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
        value = r_u32(0x800E3BF0) + 1;
        w_u32(0x800E3BF0, value);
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
    mode = r_u32(0x800E3B78);
    if (!mode)
    {
        value = r_u32(0x800E3CC8) & 1;
        if (!value)
        {
            return 0;
        }
        result = sub_800CA3E8_s19a();
        w_u32(record_address + 4, state);
        w_u32(record_address + 8, 0);
        return result;
    }
    if (mode != 1)
    {
        return mode;
    }
    limit = r_u32(0x800E3BF4);
    count = r_u32(0x800E3BF0);
    if ((sint32)count >= (sint32)(limit + 1) && limit != 0xFF)
    {
        return 0xFF;
    }
    if ((sint32)count < 0)
    {
        w_u32(0x800E3BF0, 0);
    }
    result = sub_800CA3E8_s19a();
    w_u32(record_address + 4, state);
    w_u32(record_address + 8, 0);
    (void)r_u32(0x800E3BF4);
    (void)r_u32(0x800E3BF0);
    return preserve_result(result);
}

uint32 sub_800CA754(void)
{
    uint32 now, previous;

    FUNCTION_MARKER(0x800CA754, "s19a");
    if (r_s32(0x800E3CD0) >= 6000)
    {
        return 0;
    }
    now = get_frame_clock();
    previous = r_u32(0x800E3CD4);
    if ((sint32)(now - previous) < 0x29)
    {
        return 1;
    }
    if (r_s16(0x800E3CDA))
    {
        sub_80034898(0x800AE190, 10, 2);
    }
    now = get_frame_clock();
    w_u32(0x800E3CD4, now);
    return now;
}

uint32 sub_800CB790(uint32 actor_address)
{
    uint32 message_words[2];
    uint32 count, message_address, code;

    FUNCTION_MARKER(0x800CB790, "s19a");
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
            w_u16(0x800E3CDA, 1);
        }
        else if (code == 0xED7F)
        {
            w_u16(0x800E3CDA, 0);
        }
        count -= 1;
        message_address += 0x14;
    } while ((sint32)count > 0);
    return message_address;
}

uint32 sub_800DFA3C(uint32 object_address, uint32 record_address)
{
    uint32 light_count, result;

    FUNCTION_MARKER(0x800DFA3C, "s19a");
    light_count = r_u32(record_address);
    result = sub_80033DE8(object_address, record_address + 4, light_count);
    return sub_800D5620(object_address, result);
}
