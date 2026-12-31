#include "d01a.h"
#include "../batch.h"
#include <string.h>
#include <stdlib.h>

uint32 sub_800D08E8(uint32 option)
{
    FUNCTION_MARKER(0x800D08E8, "d01a");
    return gcl_option_integer_or(option & 0xFF, 0);
}

void sub_800CA138(uint32 value)
{
    FUNCTION_MARKER(0x800CA138, "d01a");
    w_u32(0x800D433C, value);
}

uint32 sub_800CF754(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800CF754, "d01a");
    actor_address = actor_new(4, 0x1968);
    if (!actor_address)
        return 0;
    actor_set_named(actor_address, 0x800CE3C4, 0x800CE97C, 0x800D4024);
    if ((sint32)sub_800CEB68(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D1EF0(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D1EF0, "d01a");
    actor_address = actor_new(7, 0x40);
    if (!actor_address)
        return 0;
    actor_set_named(actor_address, 0x800D1954, 0x800D1C5C, 0x800D405C);
    if ((sint32)sub_800D1C8C(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D090C(uint32 option, uint32 default_value)
{
    uint32 parameter_address;

    FUNCTION_MARKER(0x800D090C, "d01a");
    parameter_address = gcl_get_option(option & 0xFF);
    if (parameter_address)
        return gcl_parameter_to_int(parameter_address) & 0xFFFF;
    return default_value & 0xFFFF;
}

uint32 sub_800D0954(uint32 option)
{
    FUNCTION_MARKER(0x800D0954, "d01a");
    return sub_800D090C(option & 0xFF, 0) & 0xFFFF;
}

uint32 sub_800D0978(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address)
{
    uint32 parameter_address;

    FUNCTION_MARKER(0x800D0978, "d01a");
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

uint32 sub_800D09F8(uint32 option, uint32 vector_address)
{
    FUNCTION_MARKER(0x800D09F8, "d01a");
    return sub_800D0978(option & 0xFF, 0, 0, 0, vector_address);
}

uint32 sub_800D0DD8(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result)
{
    uint32 entry_address;
    uint32 index;
    uint32 resource_address;
    uint32 result;

    FUNCTION_MARKER(0x800D0DD8, "d01a");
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

uint32 sub_800D0A28(uint32 message_id, uint32 candidate_count, uint32 codes_address)
{
    uint32 message_storage;
    uint32 message_address;
    uint32 remaining;
    uint32 code;
    uint32 index;
    uint32 result;

    FUNCTION_MARKER(0x800D0A28, "d01a");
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
                w_u32(0x800D4400, r_u16(message_address + 6));
            }
        }
        --remaining;
        message_address += 20;
    }
    return result;
}

uint32 sub_800D0B18(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address)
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

    FUNCTION_MARKER(0x800D0B18, "d01a");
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

uint32 sub_800D03A0(uint32 actor_address)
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

    FUNCTION_MARKER(0x800D03A0, "d01a");
    if (r_u32(0x800AE0A8) == 0)
    {
        message = sub_800D0A28(r_u16(actor_address + 0x20), 2, 0x800C5B78);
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

sint32 sub_800D062C(uint32 actor_address, uint32 flags, uint32 duration)
{
    uint32 packets_address;
    uint32 draw_mode;
    uint32 first_word;
    uint32 second_word;
    uint32 third_word;
    uint32 fourth_word;
    uint32 brightness;

    FUNCTION_MARKER(0x800D062C, "d01a");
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

uint32 sub_800D0758(uint32 flags, uint32 duration)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D0758, "d01a");
    actor_address = actor_new(3, 60);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800D03A0, 0x800D05FC, 0x800D4038);
    if (sub_800D062C(actor_address, flags, duration) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, 0x62FE);
    return actor_address;
}

uint32 sub_800D07F8(uint32 message_id)
{
    uint32 actor_address;
    uint32 flags;
    uint32 duration;

    FUNCTION_MARKER(0x800D07F8, "d01a");
    actor_address = actor_new(3, 60);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800D03A0, 0x800D05FC, 0x800D4038);
    flags = sub_800D08E8(109);
    duration = sub_800D08E8(115);
    if (sub_800D062C(actor_address, flags, duration) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, message_id);
    return actor_address;
}

uint32 sub_800D17FC(uint32 time_value, uint32 enable_value)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D17FC, "d01a");
    actor_address = actor_new(3, 84);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800D1160, 0x800D1500, 0x800D4044);
    if (sub_800D1530(actor_address, time_value, enable_value) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, 0x7A05);
    return actor_address;
}

uint32 sub_800D18A8(uint32 message_id)
{
    uint32 actor_address;
    uint32 time_value;
    uint32 enable_value;

    FUNCTION_MARKER(0x800D18A8, "d01a");
    actor_address = actor_new(3, 84);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800D1160, 0x800D1500, 0x800D4044);
    time_value = sub_800D08E8(116);
    enable_value = sub_800D08E8(101);
    if (sub_800D1530(actor_address, time_value, enable_value) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, message_id);
    return actor_address;
}

uint32 sub_800CD1B8(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CD1B8, "d01a");
    return sub_800CD09C(actor_address);
}

sint32 sub_800D1530(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 packets_address;
    uint32 source_address;
    uint32 destination_address;
    uint32 first_word, second_word, third_word, fourth_word;
    uint32 color;

    FUNCTION_MARKER(0x800D1530, "d01a");
    packets_address = allocate_heap2_block(224);
    w_u32(actor_address + 0x30, packets_address);
    if (packets_address == 0)
        report_assertion(0x800D4044, 195);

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

uint32 sub_800D1160(uint32 actor_address)
{
    uint32 message, state, ordering_address, frame, packets_address;
    uint32 field_address, threshold, progress, product, divisor, brightness;
    uint32 colors[2];
    uint32 index, packet_address, packet_tag, head, linked, color, frame_offset;
    uint32 result, remaining;

    FUNCTION_MARKER(0x800D1160, "d01a");
    if (r_u32(0x800AE0A8) == 0)
    {
        message = sub_800D0A28(r_u16(actor_address + 0x20), 2, 0x800C5B7C);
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

uint32 sub_800C6D94(uint32 unused_parameter, uint32 vector_address)
{
    uint32 count;
    uint32 parameter_address;

    FUNCTION_MARKER(0x800C6D94, "d01a");
    count = 0;
    while ((parameter_address = gcl_next_parameter()) != 0)
    {
        gcl_parameter_to_vector(parameter_address, vector_address);
        vector_address += 8;
        ++count;
    }
    return count;
}

uint32 sub_800CDBD8(uint32 unused_parameter, uint32 vector_address)
{
    uint32 count;
    uint32 parameter_address;

    FUNCTION_MARKER(0x800CDBD8, "d01a");
    count = 0;
    while ((parameter_address = gcl_next_parameter()) != 0)
    {
        gcl_parameter_to_vector(parameter_address, vector_address);
        vector_address += 8;
        ++count;
    }
    return count;
}

uint32 sub_800CA2C0(uint32 vector_address, uint32 flags)
{
    uint32 x, y, z, previous_flags, timer;

    FUNCTION_MARKER(0x800CA2C0, "d01a");
    x = r_u16(vector_address);
    w_u16(0x800D4150, x);
    previous_flags = r_u32(0x800D4148);
    y = r_u16(vector_address + 2);
    w_u16(0x800D4152, y);
    z = r_u16(vector_address + 4);
    timer = r_u32(0x800D40B8);
    w_u32(0x800D4148, previous_flags | 1 | flags);
    w_u16(0x800D4154, z);
    if (!timer)
    {
        w_u32(0x800D40B8, 32);
    }
    return 32;
}

uint32 sub_800CA388(void)
{
    uint32 remaining;

    FUNCTION_MARKER(0x800CA388, "d01a");
    if (r_u32(0x800D40B8) == 32)
    {
        play_ui_sound(0, 63, 83);
    }
    remaining = r_u32(0x800D40B8) - 1;
    w_u32(0x800D40B8, remaining);
    if (remaining & 0x80000000)
    {
        w_u32(0x800D40B8, 0);
    }
    return remaining;
}

uint32 sub_800CA31C(void)
{
    uint32 remaining;

    FUNCTION_MARKER(0x800CA31C, "d01a");
    remaining = r_u32(0x800D4380);
    if (remaining != 0 && !(remaining & 0x80000000))
    {
        sub_8005F5F0(0x800C5B38, 1);
        sub_8005F5F0(0x800C5B3C, 2);
        remaining = r_u32(0x800D4380) - 1;
        w_u32(0x800D4380, remaining);
    }
    else
    {
        w_u32(0x800D4380, 0);
    }
    return remaining;
}

uint32 sub_800CA158(void)
{
    uint32 scalar, flags, first, second;

    FUNCTION_MARKER(0x800CA158, "d01a");
    scalar = r_u32(0x800D41A8);
    w_u32(0x800D41F4, scalar);
    flags = r_u32(0x800D4334);
    /* retain both physical reads and writes of each aligned vector word */
    r_masked_u32(0x800D4348, 15);
    first = r_masked_u32(0x800D4348, 15);
    r_masked_u32(0x800D434C, 15);
    second = r_masked_u32(0x800D434C, 15);
    w_masked_u32(0x800D41FC, first, 15);
    w_masked_u32(0x800D41FC, first, 15);
    w_masked_u32(0x800D4200, second, 15);
    w_masked_u32(0x800D4200, second, 15);
    w_u32(0x800D41F8, flags);
    w_u32(0x800D41F0, 1);
    return 1;
}

static uint32 sub_800CA3E8(void)
{
    uint32 count, index, entry_address;

    FUNCTION_MARKER(0x800CA3E8, "d01a");
    count = r_u32(0x800D41B8);
    if (!count || (count & 0x80000000))
    {
        return count;
    }
    index = 0;
    entry_address = 0x800D42F8;
    do
    {
        w_u32(entry_address, 255);
        count = r_u32(0x800D41B8);
        ++index;
        entry_address += 4;
    } while ((index ^ 0x80000000) < (count ^ 0x80000000));
    return 0;
}

uint32 sub_800CA6E0(uint32 *output)
{
    uint32 value;

    FUNCTION_MARKER(0x800CA6E0, "d01a");
    value = 128;
    if (r_u32(0x800D4354) & 1)
    {
        value = 130;
    }
    *output = value;
    return value;
}

static uint32 sub_800CA734(uint32 *output)
{
    sint32 selection;

    FUNCTION_MARKER(0x800CA734, "d01a");
    selection = sub_800CA6A0(3);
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

uint32 sub_800CA790(uint32 *output)
{
    sint32 selection;

    FUNCTION_MARKER(0x800CA790, "d01a");
    selection = sub_800CA6A0(2);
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

sint32 sub_800CA6A0(sint32 divisor)
{
    sint32 dividend;

    FUNCTION_MARKER(0x800CA6A0, "d01a");
    dividend = r_s32(0x800D41BC);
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

uint32 sub_800CDEBC(uint32 actor_address, uint32 row, uint32 phase, uint32 slot)
{
    uint32 buffer_index;
    uint32 primitive_address;
    uint32 packet_buffer;
    uint32 packet_address;
    uint32 state_address;
    uint32 point_address;
    uint32 vertex_address;
    uint32 first_word;
    uint32 second_word;
    uint16 x;
    uint16 y;
    uint16 z;
    sint32 intensity;
    sint32 direction;
    sint32 level;
    sint32 vertical_extent;
    sint32 near_extent;
    sint32 far_extent;
    sint32 first_coordinate;
    sint32 second_coordinate;
    sint32 coordinate;
    sint32 vertical;
    uint32 vertex;

    FUNCTION_MARKER(0x800CDEBC, "d01a");
    buffer_index = r_u32(0x800AE0A0);
    primitive_address = r_u32(actor_address + 0x1008);
    packet_buffer = r_u32(primitive_address + 0x40 + (buffer_index << 2));
    state_address = actor_address + (phase << 3) + (row << 8);
    packet_address = packet_buffer + row * 0x50 + slot * 0x28;
    if (r_s16(state_address + 0x151C) == 0)
    {
        return sub_800D8B0C(packet_address, 0);
    }
    vertex_address = actor_address + 0x100C + (row << 6) + (slot << 5);
    point_address = actor_address + 0x111C + (row << 8) + (phase << 3);
    /* both aligned accesses of each original LWL/LWR pair are retained */
    (void)r_u32(point_address);
    first_word = r_u32(point_address);
    (void)r_u32(point_address + 4);
    second_word = r_u32(point_address + 4);
    x = first_word;
    y = first_word >> 16;
    z = second_word;
    intensity = r_s16(state_address + 0x1520);
    direction = r_s16(state_address + 0x151E);
    level = 255 - intensity;
    vertical_extent = level * 4 + 150;
    near_extent = level * 12 + 50;
    far_extent = level * 9 + 50;
    if (direction >= 0 && direction <= 3)
    {
        if (direction == 0)
        {
            first_coordinate = x - near_extent;
            second_coordinate = x + far_extent;
        }
        else if (direction == 2)
        {
            first_coordinate = x + near_extent;
            second_coordinate = x - far_extent;
        }
        else if (direction == 1)
        {
            first_coordinate = z - near_extent;
            second_coordinate = z + far_extent;
        }
        else
        {
            first_coordinate = z + near_extent;
            second_coordinate = z - far_extent;
        }
        for (vertex = 0; vertex < 4; ++vertex)
        {
            coordinate = (vertex & 1) ? second_coordinate : first_coordinate;
            vertical = vertex < 2 ? y + vertical_extent : y - vertical_extent;
            if (direction == 0 || direction == 2)
            {
                w_u16(vertex_address, coordinate);
                w_u16(vertex_address + 2, vertical);
                w_u16(vertex_address + 4, z);
            }
            else
            {
                w_u16(vertex_address, x);
                w_u16(vertex_address + 4, coordinate);
                w_u16(vertex_address + 2, vertical);
            }
            vertex_address += 8;
        }
    }
    return sub_800D8B0C(packet_address, intensity);
}

uint32 sub_800CEA7C(uint32 actor_address, uint32 row, uint32 phase, uint32 direction)
{
    uint32 first_address;
    uint32 second_address;
    uint32 distance_bits;
    sint32 distance;
    uint32 state_address;
    uint32 scaled_bits;
    sint32 scaled_distance;
    sint32 quotient;
    sint32 intensity;

    FUNCTION_MARKER(0x800CEA7C, "d01a");
    first_address = actor_address + 0xFA4 + (row << 3);
    second_address = actor_address + 0x111C + (row << 8) + (phase << 3);
    distance_bits = sub_80017494(xport_guest_ref(first_address), xport_guest_ref(second_address));
    memcpy(&distance, &distance_bits, sizeof(distance));
    state_address = actor_address + (row << 8) + (phase << 3);
    if (distance >= 3501 && r_s16(state_address + 0x151C) != 0)
    {
        w_u16(state_address + 0x151C, 0);
        return 0x25720000;
    }
    scaled_bits = (distance_bits << 8) - distance_bits;
    memcpy(&scaled_distance, &scaled_bits, sizeof(scaled_distance));
    quotient = scaled_distance / 3500;
    w_u16(state_address + 0x151E, direction);
    intensity = 255 - quotient;
    w_u16(state_address + 0x1520, intensity);
    return intensity;
}

uint32 sub_800CE3C4(uint32 actor_address)
{
    uint16 command_codes[6];
    uint32 rotation_words[2];
    uint32 command;
    uint32 enabled;
    uint32 count_bits;
    uint32 position_address;
    uint32 rotation_address;
    uint32 row_address;
    uint32 matrix_address;
    uint32 object_offset;
    uint32 distance_bits;
    uint32 clock;
    uint32 elapsed_bits;
    uint32 selector;
    uint32 packet_address;
    uint32 ordering_table;
    uint32 header;
    uint32 link;
    uint32 first_word;
    uint32 second_word;
    uint32 duration;
    uint32 state;
    uint32 delta_bits;
    sint32 count;
    sint32 row;
    sint32 distance;
    sint32 minimum_distance = 0x10000;
    sint32 phase;
    sint32 opposite_phase;
    sint32 elapsed;
    sint32 delta;
    sint32 first_component;
    sint32 second_component;

    FUNCTION_MARKER(0x800CE3C4, "d01a");
    w_u32(0x800AE130, r_u32(actor_address + 0x1948));
    command_codes[0] = string_code(0x800D3FB0);
    command_codes[1] = string_code(0x800D3FB8);
    command_codes[2] = string_code(0x800D3FC0);
    command_codes[3] = string_code(0x800D3FC8);
    command_codes[4] = string_code(0x800D3FD0);
    command_codes[5] = string_code(0x800D3FD8);
    command = sub_800DA6C4(r_u16(actor_address + 0x194C), 6, xport_host_ref(command_codes));
    switch (command)
    {
    case 0:
    case 2:
        w_u32(actor_address + 0x1950, 1);
        sub_800D9160(actor_address);
        w_u32(actor_address + 0x1940, 0);
        w_u32(actor_address + 0x195C, 1);
        break;
    case 1:
    case 3:
        w_u32(actor_address + 0x1950, 0);
        sub_800D9220(actor_address);
        break;
    case 4:
        w_u32(actor_address + 0x195C, 1);
        break;
    case 5:
        w_u32(actor_address + 0x195C, 0);
        break;
    default:
        break;
    }
    if (r_u32(actor_address + 0x1958) == 0)
    {
        count = r_s32(actor_address + 0x1004);
        w_u32(actor_address + 0x1958, 1);
        if (count > 0)
        {
            row = 0;
            position_address = actor_address + 0xFA4;
            rotation_address = actor_address + 0xFC4;
            object_offset = 0;
            matrix_address = actor_address + 0xE64;
            do
            {
                sub_8001C6F0(xport_guest_ref(position_address), xport_guest_ref(rotation_address));
                sub_80036B50(actor_address + 0x3B4 + object_offset);
                sub_80036B50(actor_address + 0x24 + object_offset);
                sub_8001AD44(position_address, matrix_address);
                matrix_address += 0x40;
                object_offset += 0xE4;
                rotation_address += 8;
                count = r_s32(actor_address + 0x1004);
                ++row;
                position_address += 8;
            } while (row < count);
        }
    }
    if (r_u32(actor_address + 0x1950) == 0 && r_u32(actor_address + 0x193C) == 0)
    {
        return 0;
    }
    count_bits = r_u32(actor_address + 0x1940);
    enabled = r_u32(actor_address + 0x1950);
    w_u32(actor_address + 0x1940, count_bits + 1);
    if (enabled == 1)
    {
        position_address = actor_address + 0xFA4;
        rotation_address = actor_address + 0xFE4;
        object_offset = 0;
        row_address = actor_address;
        count = r_s32(actor_address + 0x1004);
        w_u32(actor_address + 0x193C, enabled);
        if (count > 0)
        {
            row = 0;
            do
            {
                w_u16(rotation_address + 2, r_u16(rotation_address + 2) + 0x80);
                sub_8001C6F0(xport_guest_ref(position_address), xport_guest_ref(rotation_address));
                sub_80036B50(actor_address + 0x744 + object_offset);
                /* preserve the two physical reads in each aligned LWL/LWR pair */
                (void)r_u32(rotation_address);
                rotation_words[0] = r_u32(rotation_address);
                (void)r_u32(rotation_address + 4);
                rotation_words[1] = r_u32(rotation_address + 4);
                rotation_words[0] = (rotation_words[0] & 0xFFFF) | (((rotation_words[0] >> 16) + 0x800) & 0xFFFF) << 16;
                sub_8001C6F0(xport_guest_ref(position_address), xport_host_ref(rotation_words));
                sub_80036B50(actor_address + 0xAD4 + object_offset);
                sub_80036B50(actor_address + 0x3B4 + object_offset);
                if (r_u32(actor_address + 0x1954) == 1)
                {
                    minimum_distance = 0;
                }
                else
                {
                    distance_bits = sub_80017494(xport_guest_ref(position_address), xport_guest_ref(0x800B9FD8));
                    memcpy(&distance, &distance_bits, sizeof(distance));
                    w_u32(row_address + 0x110C, distance_bits);
                    if (distance < minimum_distance)
                    {
                        minimum_distance = distance;
                    }
                }
                row_address += 4;
                ++row;
                position_address += 8;
                rotation_address += 8;
                object_offset += 0xE4;
                count = r_s32(actor_address + 0x1004);
            } while (row < count);
        }
    }
    else
    {
        minimum_distance = 0;
    }
    phase = r_s32(actor_address + 0x1940) % 32;
    clock = get_frame_clock();
    elapsed_bits = clock - r_u32(actor_address + 0x1960);
    memcpy(&elapsed, &elapsed_bits, sizeof(elapsed));
    if (elapsed >= 64)
    {
        clock = get_frame_clock();
        enabled = r_u32(actor_address + 0x1950);
        w_u32(actor_address + 0x1960, clock);
        if (enabled == 1 && r_u32(actor_address + 0x195C) == 1)
        {
            play_ui_sound(0, 127, r_u32(actor_address + 0x1964));
        }
    }
    opposite_phase = phase + 16;
    if (opposite_phase >= 32)
    {
        opposite_phase = phase - 16;
    }
    count = r_s32(actor_address + 0x1004);
    if (count > 0)
    {
        row = 0;
        do
        {
            sub_800CDEBC(actor_address, row, phase, 0);
            sub_800CDEBC(actor_address, row, opposite_phase, 1);
            count = r_s32(actor_address + 0x1004);
            ++row;
        } while (row < count);
    }
    enabled = r_u32(actor_address + 0x193C);
    if (enabled != 1 || minimum_distance >= 0x4000)
    {
        return minimum_distance < 0x4000;
    }
    selector = r_u32(0x800AE0A0);
    packet_address = r_u32(actor_address + 0x20) + (selector << 4);
    ordering_table = r_u32(0x800B416C + (selector << 2));
    header = r_u32(packet_address + 0x10);
    link = r_u32(ordering_table);
    w_u32(packet_address + 0x10, (header & 0xFF000000) | (link & 0xFFFFFF));
    header = r_u32(ordering_table);
    link = (r_u32(actor_address + 0x20) + (selector << 4) + 0x10) & 0xFFFFFF;
    header = (header & 0xFF000000) | link;
    w_u32(ordering_table, header);
    packet_address = r_u32(actor_address + 0x20) + (selector << 3);
    first_word = r_u32(packet_address);
    w_u32(packet_address, (first_word & 0xFF000000) | link);
    header = r_u32(ordering_table);
    link = (r_u32(actor_address + 0x20) + (selector << 3)) & 0xFFFFFF;
    w_u32(ordering_table, (header & 0xFF000000) | link);
    sub_800D8BC0(actor_address);
    count_bits = r_u32(actor_address + 0x1924);
    duration = r_u32(actor_address + 0x1920);
    if (count_bits != duration)
    {
        return duration;
    }
    w_u32(actor_address + 0x1924, 0);
    (void)r_u32(actor_address + 0x1930);
    first_word = r_u32(actor_address + 0x1930);
    (void)r_u32(actor_address + 0x1934);
    second_word = r_u32(actor_address + 0x1934);
    w_u32(actor_address + 0x1928, first_word);
    w_u32(actor_address + 0x1928, first_word);
    w_u32(actor_address + 0x192C, second_word);
    w_u32(actor_address + 0x192C, second_word);
    state = r_u32(actor_address + 0x1938);
    if (state == 0 || state == 1)
    {
        first_component = 0;
        second_component = 0;
        if (state == 0)
        {
            delta_bits = 0x4000u - minimum_distance;
            memcpy(&delta, &delta_bits, sizeof(delta));
            first_component = delta / 128;
            second_component = delta / 512;
        }
        sub_800D8D80(actor_address, r_u32(actor_address + 0x191C), first_component, second_component, 0);
        state = r_u32(actor_address + 0x1938);
    }
    ++state;
    w_u32(actor_address + 0x1938, state);
    memcpy(&count, &state, sizeof(count));
    if (count >= 2)
    {
        w_u32(actor_address + 0x1938, 0);
    }
    if (r_u32(actor_address + 0x1938) == 1)
    {
        enabled = r_u32(actor_address + 0x1950);
        if (enabled == 0)
        {
            w_u32(actor_address + 0x193C, 0);
        }
        return enabled;
    }
    return 1;
}

uint32 sub_800CEB68(uint32 actor_address, uint32 argument, uint32 context)
{
    uint8 points[4][16][8];
    sint32 ratios[4][16];
    sint32 limits[4];
    sint32 count = 0;
    sint32 cosine;
    sint32 sine;
    sint32 numerator;
    sint32 magnitude;
    sint32 first_delta;
    sint32 second_delta;
    uint32 count_bits = 0;
    uint32 parameter;
    uint32 result;
    uint32 row;
    uint32 point;
    uint32 side;
    uint32 phase;
    uint32 sector;
    uint32 previous;
    uint32 selected;
    uint32 sample;
    uint32 direction;
    uint32 first_word;
    uint32 second_word;
    uint32 third_word;
    uint32 fourth_word;
    uint32 product;
    uint32 first_bits;
    uint32 second_bits;
    uint32 magnitude_bits;
    uint32 primitive_address;
    uint32 texture_address;
    uint32 object_address;
    uint32 packet_address;
    uint32 source_address;
    uint32 destination_address;

    FUNCTION_MARKER(0x800CEB68, "d01a");
    w_u32(actor_address + 0x1944, 0);
    w_u32(actor_address + 0x194C, argument);
    w_u32(actor_address + 0x1948, context);
    w_u32(0x800AE130, context);
    result = gcl_get_option('l');
    w_u32(actor_address + 0x1954, result != 0);
    parameter = gcl_get_option('p');
    if (parameter != 0)
    {
        count_bits = sub_800CDBD8(parameter, actor_address + 0xFA4);
        w_u32(actor_address + 0x1004, count_bits);
        memcpy(&count, &count_bits, sizeof(count));
        if (count >= 5)
        {
            return 0xFFFFFFFF;
        }
    }
    parameter = gcl_get_option('d');
    if (parameter != 0)
    {
        count_bits = sub_800CDBD8(parameter, actor_address + 0xFC4);
        memcpy(&count, &count_bits, sizeof(count));
        if (count >= 5)
        {
            return 0xFFFFFFFF;
        }
        for (row = 0; count > 0 && row < (uint32)count; ++row)
        {
            (void)r_u32(0x800ADAF4);
            first_word = r_u32(0x800ADAF4);
            (void)r_u32(0x800ADAF8);
            second_word = r_u32(0x800ADAF8);
            destination_address = actor_address + 0xFE4 + row * 8;
            w_u32(destination_address, first_word);
            w_u32(destination_address, first_word);
            w_u32(destination_address + 4, second_word);
            w_u32(destination_address + 4, second_word);
        }
    }
    if (count_bits != r_u32(actor_address + 0x1004))
    {
        return 0xFFFFFFFF;
    }
    parameter = gcl_get_option('s');
    result = parameter != 0 ? sub_800219DC(parameter) : 0xB5;
    w_u32(actor_address + 0x1964, result);
    parameter = gcl_get_option('w');
    if (parameter != 0 && count > 0)
    {
        for (row = 0; row < (uint32)count; ++row)
        {
            /* all indexed stock creations supply four w values per row */
            for (side = 0; side < 4; ++side)
            {
                parameter = gcl_next_parameter();
                if (parameter == 0)
                {
                    break;
                }
                result = sub_800219DC(parameter);
                memcpy(&limits[side], &result, sizeof(result));
            }
            for (point = 0; point < 16; ++point)
            {
                cosine = rcos(-960 + (sint32)point * 128);
                sine = rsin(-960 + (sint32)point * 128);
                if (cosine == 0)
                {
                    cosine = 1;
                }
                for (side = 0; side < 4; ++side)
                {
                    source_address = actor_address + 0xFA4 + row * 8;
                    (void)r_u32(source_address);
                    first_word = r_u32(source_address);
                    (void)r_u32(source_address + 4);
                    second_word = r_u32(source_address + 4);
                    memcpy(points[side][point], &first_word, sizeof(first_word));
                    memcpy(points[side][point] + 4, &second_word, sizeof(second_word));
                    product = (uint32)limits[side] * (uint32)sine;
                    memcpy(&numerator, &product, sizeof(numerator));
                    /* the fixed SDK angles have positive cosine, so division cannot trap */
                    ratios[side][point] = numerator / cosine;
                    if (side == 0)
                    {
                        first_bits = 0 - (uint32)ratios[side][point];
                        second_bits = 0 - (uint32)limits[side];
                    }
                    else if (side == 1)
                    {
                        first_bits = 0 - (uint32)limits[side];
                        second_bits = (uint32)ratios[side][point];
                    }
                    else if (side == 2)
                    {
                        first_bits = (uint32)ratios[side][point];
                        second_bits = (uint32)limits[side];
                    }
                    else
                    {
                        first_bits = (uint32)limits[side];
                        second_bits = 0 - (uint32)ratios[side][point];
                    }
                    first_delta = (sint32)(first_bits & 0x7FFF) - (sint32)(first_bits & 0x8000);
                    second_delta = (sint32)(second_bits & 0x7FFF) - (sint32)(second_bits & 0x8000);
                    sub_800D992C(points[side][point], first_delta, second_delta);
                }
            }
            direction = 0;
            for (phase = 0; phase < 32; ++phase)
            {
                sector = phase / 8;
                previous = (sector + 3) % 4;
                sample = phase % 8 + 8;
                destination_address = actor_address + 0x151C + row * 256 + phase * 8;
                w_u16(destination_address, 1);
                magnitude_bits = (uint32)ratios[previous][sample];
                if (ratios[previous][sample] < 0)
                {
                    magnitude_bits = 0 - magnitude_bits;
                }
                memcpy(&magnitude, &magnitude_bits, sizeof(magnitude));
                selected = sector;
                sample = phase % 8;
                if (magnitude < limits[sector] || limits[sector] == -1)
                {
                    if (limits[previous] != -1)
                    {
                        selected = previous;
                        sample += 8;
                    }
                    else if (limits[sector] == -1)
                    {
                        w_u16(destination_address, 0);
                        selected = 4;
                    }
                }
                if (selected < 4)
                {
                    memcpy(&first_word, points[selected][sample], sizeof(first_word));
                    memcpy(&second_word, points[selected][sample] + 4, sizeof(second_word));
                    destination_address = actor_address + 0x111C + row * 256 + phase * 8;
                    w_u32(destination_address, first_word);
                    w_u32(destination_address, first_word);
                    w_u32(destination_address + 4, second_word);
                    w_u32(destination_address + 4, second_word);
                    direction = selected == 1 ? 3 : selected == 3 ? 1 : selected;
                }
                sub_800CEA7C(actor_address, row, phase, direction);
            }
        }
    }
    primitive_address = sub_8001C50C(0x1012, r_u32(actor_address + 0x1004) << 1, 0, actor_address + 0x100C, 0);
    if (primitive_address != 0)
    {
        sub_800189C0(primitive_address);
        result = r_u32(0x800AE130);
        w_u16(primitive_address + 0x28, result);
    }
    w_u32(actor_address + 0x1008, primitive_address);
    if (primitive_address == 0)
    {
        return 0xFFFFFFFF;
    }
    w_u16(primitive_address + 0x2E, 5000);
    result = string_code(0x800D3FF8);
    texture_address = sub_8001E310(result);
    if (texture_address == 0)
    {
        return 0xFFFFFFFF;
    }
    count_bits = r_u32(actor_address + 0x1004) << 1;
    packet_address = r_u32(primitive_address + 0x40);
    result = sub_800D8B28(packet_address, count_bits, texture_address, texture_address);
    count_bits = r_u32(actor_address + 0x1004) << 1;
    packet_address = r_u32(primitive_address + 0x44);
    result = sub_800D8B28(packet_address, count_bits, texture_address, result);
    count = r_s32(actor_address + 0x1004);
    w_u32(actor_address + 0xF78, 16);
    w_u32(actor_address + 0xF7C, 16);
    w_u32(actor_address + 0xF80, 16);
    if (count > 0)
    {
        row = 0;
        do
        {
            result = string_code(0x800D4000);
            object_address = actor_address + 0x24 + row * 0xE4;
            sub_800369B8(object_address, result, 0x6D, 0);
            result = sub_80036DD0(object_address);
            set_character_object_context(object_address, actor_address + 0xE64 + row * 64, result);
            result = string_code(0x800D400C);
            object_address = actor_address + 0x3B4 + row * 0xE4;
            sub_800369B8(object_address, result, 0x6D, 0);
            sub_80036DD0(object_address);
            result = string_code(0x800D4018);
            object_address = actor_address + 0x744 + row * 0xE4;
            sub_800369B8(object_address, result, 0x16D, 0);
            result = sub_80036DD0(object_address);
            set_character_object_context(object_address, actor_address + 0xF64, result);
            result = string_code(0x800D4018);
            object_address = actor_address + 0xAD4 + row * 0xE4;
            sub_800369B8(object_address, result, 0x16D, 0);
            result = sub_80036DD0(object_address);
            set_character_object_context(object_address, actor_address + 0xF64, result);
            ++row;
            count = r_s32(actor_address + 0x1004);
        } while (count > 0 && row < (uint32)count);
    }
    packet_address = allocate_heap2_block(48);
    w_u32(actor_address + 0x20, packet_address);
    if (packet_address == 0)
    {
        return 0xFFFFFFFF;
    }
    w_u8(packet_address + 3, 1);
    w_u8(packet_address + 11, 1);
    w_u8(packet_address + 19, 3);
    w_u8(packet_address + 23, 0x62);
    w_u16(packet_address + 24, -160);
    w_u16(packet_address + 26, -112);
    w_u16(packet_address + 28, 320);
    w_u32(packet_address + 4, 0xE1000220);
    w_u32(packet_address + 12, 0xE1000220);
    w_u16(packet_address + 30, 224);
    first_word = r_u32(packet_address + 16);
    second_word = r_u32(packet_address + 20);
    third_word = r_u32(packet_address + 24);
    fourth_word = r_u32(packet_address + 28);
    w_u32(packet_address + 32, first_word);
    w_u32(packet_address + 36, second_word);
    w_u32(packet_address + 40, third_word);
    w_u32(packet_address + 44, fourth_word);
    w_u8(packet_address + 20, 0);
    w_u8(packet_address + 21, 0);
    w_u8(packet_address + 22, 0);
    w_u8(packet_address + 36, 0);
    w_u8(packet_address + 37, 0);
    w_u8(packet_address + 38, 0);
    (void)r_u32(0x800ADAF4);
    first_word = r_u32(0x800ADAF4);
    (void)r_u32(0x800ADAF8);
    second_word = r_u32(0x800ADAF8);
    w_u32(actor_address + 0x1928, first_word);
    w_u32(actor_address + 0x1928, first_word);
    w_u32(actor_address + 0x192C, second_word);
    w_u32(actor_address + 0x192C, second_word);
    w_u16(actor_address + 0x1930, 0);
    w_u16(actor_address + 0x1932, 0);
    w_u16(actor_address + 0x1934, 0);
    w_u32(actor_address + 0x1920, 1);
    w_u32(actor_address + 0x1938, 0);
    w_u32(actor_address + 0x193C, 0);
    w_u32(actor_address + 0x191C, 8);
    w_u32(actor_address + 0x1940, 0);
    w_u32(actor_address + 0x1950, 0);
    sub_800D9220(actor_address);
    w_u32(actor_address + 0x1944, 1);
    w_u32(actor_address + 0x1958, 0);
    w_u32(actor_address + 0x195C, 1);
    result = get_frame_clock();
    w_u32(actor_address + 0x1960, result);
    return 0;
}

uint32 sub_800CD09C(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CD09C, "d01a");
    sint32 state = r_s32(actor_address + 0x34);
    switch (state) {
    case 0:
        if (r_s32(actor_address + 0x3C) >= 101) {
            w_u32(actor_address + 0x3C, 0);
            w_u32(actor_address + 0x34, 1);
        }
        w_u32(actor_address + 0x3C, r_u32(actor_address + 0x3C) + 1);
        break;
    case 1:
        if (sub_800D4FAC(actor_address)) {
            w_u32(actor_address + 0x3C, 30);
            w_u32(actor_address + 0x38, 2);
            w_u32(actor_address + 0x34, 5);
        }
        break;
    case 2:
        if (sub_800D4F60(actor_address)) {
            w_u32(actor_address + 0x3C, 0);
            w_u32(actor_address + 0x34, 0);
        }
        break;
    case 5: {
        uint32 remaining = r_u32(actor_address + 0x3C) - 1;
        w_u32(actor_address + 0x3C, remaining);
        if ((sint32)remaining <= 0) {
            uint32 next_state = r_u32(actor_address + 0x38);
            w_u32(actor_address + 0x3C, 0);
            w_u32(actor_address + 0x34, next_state);
        }
        break;
    }
    default:
        break;
    }
    uint32 index = r_u32(0x800AE0A0);
    uint32 objects_address = r_u32(actor_address + 0x20);
    uint32 texture_address = r_u32(actor_address + 0x2C);
    uint32 packet_address = r_u32(objects_address + (index << 2) + 0x40);
    return sub_800D5024(packet_address, texture_address, actor_address);
}

uint32 sub_800CCFA8(uint32 packet_address, uint8 color)
{
    FUNCTION_MARKER(0x800CCFA8, "d01a");
    uint32 texture_address = sub_8001E310(string_code(0x800D3F8C));
    w_u8(packet_address + 3, 9);
    w_u8(packet_address + 7, 0x2E);
    w_u8(packet_address + 4, color);
    w_u8(packet_address + 5, color);
    w_u8(packet_address + 6, color);
    uint32 width = r_u8(texture_address + 0xA) + 1;
    uint32 u = r_u8(texture_address + 8);
    w_u8(packet_address + 0x1C, u);
    w_u8(packet_address + 0xC, u);
    uint32 right = u + width / 8 - 1;
    w_u8(packet_address + 0x24, right);
    w_u8(packet_address + 0x14, right);
    uint32 height = r_u8(texture_address + 0xB) + 1;
    uint32 v = r_u8(texture_address + 9);
    w_u8(packet_address + 0x15, v);
    w_u8(packet_address + 0xD, v);
    uint32 bottom = v + height / 4 - 1;
    w_u8(packet_address + 0x25, bottom);
    w_u8(packet_address + 0x1D, bottom);
    uint32 clut = r_u16(texture_address + 4);
    w_u16(packet_address + 0x16, clut);
    uint32 flags = r_u16(packet_address + 0x16);
    uint32 page = r_u16(texture_address + 6);
    uint32 result = (flags & 0xFF9F) | 0x20;
    w_u16(packet_address + 0xE, page);
    w_u16(packet_address + 0x16, result);
    return result;
}

sint32 sub_800CD24C(uint32 actor_address, uint32 context)
{
    FUNCTION_MARKER(0x800CD24C, "d01a");
    w_u32(0x800AE130, context);
    uint32 primitive_address = sub_8001C50C(0x412, 1, 0, actor_address + 0x24, 0x800C5B70);
    if (primitive_address) {
        sub_800189C0(primitive_address);
        w_u16(primitive_address + 0x28, r_u32(0x800AE130));
    }
    w_u32(actor_address + 0x20, primitive_address);
    if (!primitive_address) {
        return -1;
    }
    uint32 texture_address = sub_8001E310(string_code(0x800D3F8C));
    w_u32(actor_address + 0x2C, texture_address);
    if (!texture_address) {
        return -1;
    }
    sub_800CCFA8(r_u32(primitive_address + 0x40), 0x80);
    sub_800CCFA8(r_u32(primitive_address + 0x44), 0x80);
    uint32 start = sub_800176AC(0x1F);
    w_u32(actor_address + 0x30, start);
    w_u32(actor_address + 0x3C, 0);
    w_u32(actor_address + 0x34, 0);
    return 0;
}

uint32 sub_800CD338(uint32 argument, uint32 context)
{
    FUNCTION_MARKER(0x800CD338, "d01a");
    (void)argument;
    uint32 actor_address = actor_new(5, 0x40);
    if (!actor_address) {
        return 0;
    }
    actor_set_named(actor_address, 0x800CD1B8, 0x800CD1D8, 0x800D3F94);
    sub_80021B60(xport_guest_ref(actor_address + 0x24));
    if (sub_800CD24C(actor_address, context) < 0) {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800CC2B8(uint32 unused_argument, uint32 output_address)
{
    uint32 count, parameter_address, value;

    FUNCTION_MARKER(0x800CC2B8, "d01a");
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

uint32 sub_800C6ED0(uint32 unused_argument, uint32 argument)
{
    uint32 actor_address, option_address, vector_count;

    FUNCTION_MARKER(0x800C6ED0, "d01a");
    actor_address = actor_new(5, 0x68);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0, 0x800C6D54, 0x800D3C34);
    option_address = gcl_get_option('p');
    vector_count = sub_800C6D94(option_address, actor_address + 0x24);
    if ((sint32)sub_800C6DEC(actor_address, argument, vector_count) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800CB334(uint32 actor_address, uint32 record_address)
{
    uint32 count, index;
    sint32 identifier;

    FUNCTION_MARKER(0x800CB334, "d01a");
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

uint32 sub_800CC15C(uint32 first_argument, uint32 second_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800CC15C, "d01a");
    actor_address = actor_new(4, 0x28);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800CB9C8, 0x800CBA60, 0x800D3EE4);
    sub_800CBC8C(actor_address, first_argument, second_argument);
    return actor_address;
}

uint32 sub_800CB97C(void)
{
    uint32 counter;

    FUNCTION_MARKER(0x800CB97C, "d01a");
    if (!r_s16(0x800D4332))
    {
        return 0xFF;
    }
    if (r_u32(0x800AE1A4) != 0xFF)
    {
        return 0xFF;
    }
    counter = r_u16(0x800D4330);
    w_u16(0x800D4332, 0);
    counter += 1;
    w_u16(0x800D4330, counter);
    return counter;
}

uint32 sub_800CD724(uint32 actor_address)
{
    uint32 object_address, mesh_address, flags;

    FUNCTION_MARKER(0x800CD724, "d01a");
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
    sub_800CD43C_d01a(actor_address);
    return sub_800CD66C(actor_address);
}

static uint32 sub_800D00DC(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument)
{
    uint32 allocation, mode, packets_address, value;

    FUNCTION_MARKER(0x800D00DC, "d01a");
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
    sub_800CF988_d01a(packets_address, actor_address, 1, 0, mode, 1);
    packets_address = r_u32(actor_address + 0x34);
    sub_800CF988_d01a(packets_address, actor_address, 1, 1, mode, 1);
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

static uint32 sub_800D01F8_d01a(uint32 first_argument, uint32 second_argument, uint32 third_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D01F8, "d01a");
    actor_address = actor_new(7, 0x80);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800CFF40, 0x800D00AC, 0x800D4030);
    if ((sint32)sub_800D00DC(actor_address, first_argument, second_argument, third_argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, 0xFFFFFFFF);
    return actor_address;
}

uint32 sub_800D02A8(uint32 saved_argument)
{
    uint32 actor_address, option_address, first_argument, second_argument, third_argument;

    FUNCTION_MARKER(0x800D02A8, "d01a");
    first_argument = 0;
    second_argument = 0;
    third_argument = 0;
    actor_address = actor_new(7, 0x80);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800CFF40, 0x800D00AC, 0x800D4030);
    option_address = gcl_get_option(100);
    if (option_address)
    {
        first_argument = sub_800219DC(option_address);
        second_argument = sub_800219DC(option_address);
        third_argument = sub_800219DC(option_address);
    }
    if ((sint32)sub_800D00DC(actor_address, first_argument, second_argument, third_argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, saved_argument);
    return actor_address;
}

static uint32 sub_800D32E4(uint32 first_argument, uint32 second_argument, uint32 third_argument, uint32 fourth_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D32E4, "d01a");
    actor_address = actor_new(7, 0x588);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D2F88, 0x800D311C, 0x800D407C);
    if ((sint32)sub_800D313C(actor_address, first_argument, second_argument, third_argument, fourth_argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800CD7EC(uint32 actor_address, uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue)
{
    uint32 primitive_address, state, code, texture_address, slot_address, packet_address;
    uint32 index, u, width, v, height, right, bottom, attribute, vertex_address;
    uint32 address, left_address, lane, left_word, right_word, mask, first_word, second_word;

    FUNCTION_MARKER(0x800CD7EC, "d01a");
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
    code = string_code(0x800D3F9C);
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

uint32 sub_800CDA30(uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue, uint32 unused_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800CDA30, "d01a");
    (void)unused_argument;
    actor_address = actor_new(5, 0x58);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800CD724, 0x800CD7AC, 0x800D3FA4);
    if ((sint32)sub_800CD7EC(actor_address, reference_address, packed_first, packed_second, first_value_address, second_value_address, red, green, blue) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

void sub_800CAD58(uint32 target_value, uint32 record_address)
{
    uint32 value, minimum, comparison;

    FUNCTION_MARKER(0x800CAD58, "d01a");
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
    minimum = r_u32(0x800D433C);
    comparison = (sint32)value < (sint32)minimum;
    if (comparison)
    {
        w_u32(record_address + 0x14, minimum);
    }
    sub_800CA138(0);
}

uint32 sub_800CAABC(uint32 actor_address)
{
    uint32 counter, index, entry_address, child_address, count, sound_code;
    sint32 selected_sound, sound_value, distance, minimum_distance;

    FUNCTION_MARKER(0x800CAABC, "d01a");
    counter = r_u32(0x800D41CC) - 1;
    w_u32(0x800D41CC, counter);
    if ((sint32)counter < 0)
    {
        w_u32(0x800D41CC, 0);
    }
    counter = r_u32(0x800D41CC);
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
    w_u32(0x800D41CC, 0x1E);
    sound_code = sub_800CA7F8(selected_sound);
    return sub_8003472C(0, sound_code);
}

static uint32 sub_800CABA4_d01a(uint32 record_address)
{
    uint32 state, value, link_address, mode, count, limit, result;

    FUNCTION_MARKER(0x800CABA4, "d01a");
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
        value = r_u32(0x800D4240) + 1;
        w_u32(0x800D4240, value);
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
    mode = r_u32(0x800D41C8);
    if (!mode)
    {
        value = r_u32(0x800D4318) & 1;
        if (!value)
        {
            return 0;
        }
        result = sub_800CA54C();
        w_u32(record_address + 4, state);
        w_u32(record_address + 8, 0);
        return result;
    }
    if (mode != 1)
    {
        return mode;
    }
    limit = r_u32(0x800D4244);
    count = r_u32(0x800D4240);
    if ((sint32)count >= (sint32)(limit + 1) && limit != 0xFF)
    {
        return 0xFF;
    }
    if ((sint32)count < 0)
    {
        w_u32(0x800D4240, 0);
    }
    result = sub_800CA54C();
    w_u32(record_address + 4, state);
    w_u32(record_address + 8, 0);
    (void)r_u32(0x800D4244);
    (void)r_u32(0x800D4240);
    return preserve_result(result);
}

uint32 sub_800CFF40(uint32 actor_address)
{
    uint32 message_id, value, buffer_index, packet_address, ordering_table;
    uint32 first_mode, second_mode, index, packet_tag, head_tag;
    sint32 mode;

    FUNCTION_MARKER(0x800CFF40, "d01a");
    message_id = r_u32(actor_address + 0x20);
    if (message_id != 0xFFFFFFFF && sub_80027864(actor_address, message_id, 0x3223))
    {
        return request_actor_destruction(actor_address);
    }
    value = r_u32(actor_address + 0x5C) + 1;
    w_u32(actor_address + 0x5C, value);
    sub_800CF7E8();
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
    sub_800CF988_d01a(packet_address, actor_address, 0, buffer_index, first_mode, second_mode);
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

uint32 sub_800CF7E8(void)
{
    uint32 buffer_index, first_packet, second_packet, third_packet, ordering_table;
    uint32 secondary_table, packet_tag, head_tag, code, result;

    FUNCTION_MARKER(0x800CF7E8, "d01a");
    buffer_index = r_u32(0x800AE0A0);
    first_packet = 0x800D43A8 + (buffer_index << 4);
    ordering_table = r_u32(0x800B416C + (buffer_index << 2));
    sub_800D3AE8(first_packet);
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
    second_packet = 0x800D43C8 + (((buffer_index << 1) + buffer_index) << 2);
    w_u32(ordering_table + 0x3FC, (head_tag & 0xFF000000) | (first_packet & 0xFFFFFF));
    sub_800931A4(second_packet, 1);
    packet_tag = r_u32(second_packet);
    head_tag = r_u32(ordering_table + 0x3FC);
    buffer_index = r_u32(0x800AE0A0);
    third_packet = 0x800D43E8 + (((buffer_index << 1) + buffer_index) << 2);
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

uint32 sub_800CA8B8(void)
{
    uint32 now, previous;

    FUNCTION_MARKER(0x800CA8B8, "d01a");
    if (r_s32(0x800D4320) >= 6000)
    {
        return 0;
    }
    now = get_frame_clock();
    previous = r_u32(0x800D4324);
    if ((sint32)(now - previous) < 0x29)
    {
        return 1;
    }
    if (r_s16(0x800D432A))
    {
        sub_80034898(0x800AE190, 10, 2);
    }
    now = get_frame_clock();
    w_u32(0x800D4324, now);
    return now;
}

uint32 sub_800CB8F4(uint32 actor_address)
{
    uint32 message_words[2];
    uint32 count, message_address, code;

    FUNCTION_MARKER(0x800CB8F4, "d01a");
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
            w_u16(0x800D432A, 1);
        }
        else if (code == 0xED7F)
        {
            w_u16(0x800D432A, 0);
        }
        count -= 1;
        message_address += 0x14;
    } while ((sint32)count > 0);
    return message_address;
}
