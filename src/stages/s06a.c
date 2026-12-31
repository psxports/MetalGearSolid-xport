#include "s06a.h"
#include "../batch.h"
#include <stdlib.h>
#include <string.h>

uint32 sub_800DFDB4(uint32 option)
{
    FUNCTION_MARKER(0x800DFDB4, "s06a");
    return gcl_option_integer_or(option & 0xFF, 0);
}

uint32 sub_800DFDD8(uint32 option, uint32 default_value)
{
    uint32 parameter_address;

    FUNCTION_MARKER(0x800DFDD8, "s06a");
    parameter_address = gcl_get_option(option & 0xFF);
    if (parameter_address)
        return gcl_parameter_to_int(parameter_address) & 0xFFFF;
    return default_value & 0xFFFF;
}

uint32 sub_800DFE20(uint32 option)
{
    FUNCTION_MARKER(0x800DFE20, "s06a");
    return sub_800DFDD8(option & 0xFF, 0) & 0xFFFF;
}

uint32 sub_800DFE44(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address)
{
    uint32 parameter_address;

    FUNCTION_MARKER(0x800DFE44, "s06a");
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

uint32 sub_800DFEC4(uint32 option, uint32 vector_address)
{
    FUNCTION_MARKER(0x800DFEC4, "s06a");
    return sub_800DFE44(option & 0xFF, 0, 0, 0, vector_address);
}

uint32 sub_800D5F8C(void)
{
    FUNCTION_MARKER(0x800D5F8C, "s06a");
    return r_u32(0x800E6180);
}

uint32 sub_800DFEF4(uint32 message_id, uint32 candidate_count, uint32 codes_address)
{
    uint32 message_storage;
    uint32 message_address;
    uint32 remaining;
    uint32 code;
    uint32 index;
    uint32 result;

    FUNCTION_MARKER(0x800DFEF4, "s06a");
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
                w_u32(0x800E6518, r_u16(message_address + 6));
            }
        }
        --remaining;
        message_address += 20;
    }
    return result;
}

uint32 sub_800DFFA4(void)
{
    FUNCTION_MARKER(0x800DFFA4, "s06a");
    return r_u32(0x800E6518);
}

uint32 sub_800DFFE4(uint32 destination_address, XportMemoryRef matrix, XportMemoryRef first_input, XportMemoryRef second_input)
{
    uint16 first[4];
    uint16 second[4];
    uint16 *vector;
    XportMemoryRef input;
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

    FUNCTION_MARKER(0x800DFFE4, "s06a");
    if (matrix.kind == XPORT_MEMORY_REF_GUEST ? matrix.guest_address != 0 : matrix.host_pointer != 0)
    {
        set_transform_matrix(matrix);
        transform_short_vectors(first_input, xport_host_ref(first), 1);
        transform_short_vectors(second_input, xport_host_ref(second), 1);
    }
    else
    {
        for (group = 0; group < 2; ++group)
        {
            input = group ? second_input : first_input;
            vector = group ? second : first;
            for (word = 0; word < 2; ++word)
            {
                if (input.kind == XPORT_MEMORY_REF_GUEST)
                {
                    address = input.guest_address + word * 4;
                    left_address = address + 3;
                    lane = left_address & 3;
                    value = r_masked_u32(left_address & 0xFFFFFFFC, (1 << (lane + 1)) - 1);
                    value <<= (3 - lane) * 8;
                    lane = address & 3;
                    right = r_masked_u32(address & 0xFFFFFFFC, (0xF << lane) & 0xF);
                    mask = 0xFFFFFFFF >> (lane * 8);
                    value = (value & ~mask) | (right >> (lane * 8));
                }
                else
                    memcpy(&value, (const uint8 *)input.host_pointer + word * 4, sizeof(value));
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

uint32 sub_800E02A4(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result)
{
    uint32 entry_address;
    uint32 index;
    uint32 resource_address;
    uint32 result;

    FUNCTION_MARKER(0x800E02A4, "s06a");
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

sint32 sub_800E2A6C(uint32 actor_address, uint32 flags, uint32 duration)
{
    uint32 packets_address;
    uint32 draw_mode;
    uint32 first_word;
    uint32 second_word;
    uint32 third_word;
    uint32 fourth_word;
    uint32 brightness;

    FUNCTION_MARKER(0x800E2A6C, "s06a");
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

uint32 sub_800E27E0(uint32 actor_address)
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

    FUNCTION_MARKER(0x800E27E0, "s06a");
    if (r_u32(0x800AE0A8) == 0)
    {
        message = sub_800DFEF4(r_u16(actor_address + 0x20), 2, 0x800C5EF4);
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

uint32 sub_800E2B98(uint32 flags, uint32 duration)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800E2B98, "s06a");
    actor_address = actor_new(3, 60);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E27E0, 0x800E2A3C, 0x800E5E24);
    if (sub_800E2A6C(actor_address, flags, duration) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, 0x62FE);
    return actor_address;
}

uint32 sub_800E2C38(uint32 message_id)
{
    uint32 actor_address;
    uint32 flags;
    uint32 duration;

    FUNCTION_MARKER(0x800E2C38, "s06a");
    actor_address = actor_new(3, 60);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E27E0, 0x800E2A3C, 0x800E5E24);
    flags = sub_800DFDB4(109);
    duration = sub_800DFDB4(115);
    if (sub_800E2A6C(actor_address, flags, duration) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, message_id);
    return actor_address;
}

sint32 sub_800E33E0(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 packets_address;
    uint32 source_address;
    uint32 destination_address;
    uint32 first_word, second_word, third_word, fourth_word;
    uint32 color;

    FUNCTION_MARKER(0x800E33E0, "s06a");
    packets_address = allocate_heap2_block(224);
    w_u32(actor_address + 0x30, packets_address);
    if (packets_address == 0)
        report_assertion(0x800E5E3C, 195);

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

uint32 sub_800E36AC(uint32 time_value, uint32 enable_value)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800E36AC, "s06a");
    actor_address = actor_new(3, 84);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E3010, 0x800E33B0, 0x800E5E3C);
    if (sub_800E33E0(actor_address, time_value, enable_value) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, 0x7A05);
    return actor_address;
}

uint32 sub_800E3758(uint32 message_id)
{
    uint32 actor_address;
    uint32 time_value;
    uint32 enable_value;

    FUNCTION_MARKER(0x800E3758, "s06a");
    actor_address = actor_new(3, 84);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E3010, 0x800E33B0, 0x800E5E3C);
    time_value = sub_800DFDB4(116);
    enable_value = sub_800DFDB4(101);
    if (sub_800E33E0(actor_address, time_value, enable_value) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, message_id);
    return actor_address;
}

uint32 sub_800E3010(uint32 actor_address)
{
    uint32 message, state, ordering_address, frame, packets_address;
    uint32 field_address, threshold, progress, product, divisor, brightness;
    uint32 colors[2];
    uint32 index, packet_address, packet_tag, head, linked, color, frame_offset;
    uint32 result, remaining;

    FUNCTION_MARKER(0x800E3010, "s06a");
    if (r_u32(0x800AE0A8) == 0)
    {
        message = sub_800DFEF4(r_u16(actor_address + 0x20), 2, 0x800C5EF8);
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

uint32 sub_800C82B0(uint32 unused_parameter, uint32 vector_address)
{
    uint32 count;
    uint32 parameter_address;

    FUNCTION_MARKER(0x800C82B0, "s06a");
    count = 0;
    while ((parameter_address = gcl_next_parameter()) != 0)
    {
        gcl_parameter_to_vector(parameter_address, vector_address);
        vector_address += 8;
        ++count;
    }
    return count;
}

uint32 sub_800D6E58(uint32 unused_parameter, uint32 vector_address)
{
    uint32 count;
    uint32 parameter_address;

    FUNCTION_MARKER(0x800D6E58, "s06a");
    count = 0;
    while ((parameter_address = gcl_next_parameter()) != 0)
    {
        gcl_parameter_to_vector(parameter_address, vector_address);
        vector_address += 8;
        ++count;
    }
    return count;
}

uint32 sub_800DD7A0(uint32 unused_parameter, uint32 vector_address)
{
    uint32 count;
    uint32 parameter_address;

    FUNCTION_MARKER(0x800DD7A0, "s06a");
    count = 0;
    while ((parameter_address = gcl_next_parameter()) != 0)
    {
        gcl_parameter_to_vector(parameter_address, vector_address);
        vector_address += 8;
        ++count;
    }
    return count;
}

uint32 sub_800DF47C(uint32 unused_parameter, uint32 vector_address)
{
    uint32 count;
    uint32 parameter_address;

    FUNCTION_MARKER(0x800DF47C, "s06a");
    count = 0;
    while ((parameter_address = gcl_next_parameter()) != 0)
    {
        gcl_parameter_to_vector(parameter_address, vector_address);
        vector_address += 8;
        ++count;
    }
    return count;
}

uint32 sub_800D3458(uint32 value, uint32 incoming_result)
{
    FUNCTION_MARKER(0x800D3458, "s06a");
    w_u32(0x800E6114, value);
    return incoming_result;
}

uint32 sub_800DB910(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800DB910, "s06a");
    actor_address = actor_new(4, 0xE84);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800DA9E0, 0x800DB474, 0x800E5CD4);
    if ((sint32)sub_800DB630(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800DA8C4(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800DA8C4, "s06a");
    actor_address = actor_new(5, 0x2C);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800DA658, 0x800DA6F4, 0x800E5BB4);
    if ((sint32)sub_800DA7BC(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800E3EA4(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800E3EA4, "s06a");
    actor_address = actor_new(5, 0x3C);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E3D14, 0x800E3D6C, 0x800E5E54);
    if ((sint32)sub_800E3D94(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D9970(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D9970, "s06a");
    actor_address = actor_new(4, 0xBC);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800D9504, 0x800D973C, 0x800E5B20);
    if ((sint32)sub_800D97E4(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800E44AC(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 value, previous;

    FUNCTION_MARKER(0x800E44AC, "s06a");
    w_u32(actor_address + 0x24, argument);
    w_u32(actor_address + 0x20, context);
    sub_800DFEC4(0x70, actor_address + 0x28);
    value = sub_800DFDB4(0x72);
    w_u32(actor_address + 0x30, value);
    value = sub_800DFDB4(0x73);
    w_u32(actor_address + 0x34, value);
    value = sub_800DFDB4(0x6C);
    w_u32(actor_address + 0x38, value);
    value = sub_800DFDB4(0x74);
    previous = r_u32(actor_address + 0x38);
    w_u32(actor_address + 0x3C, value);
    w_u32(actor_address + 0x40, previous);
    return 0;
}

uint32 sub_800E4520(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800E4520, "s06a");
    actor_address = actor_new(5, 0x48);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E431C, 0x800E44A4, 0x800E5E6C);
    if ((sint32)sub_800E44AC(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800E431C(uint32 actor_address)
{
    uint32 timer, context, squared, distance, radius, amplitude, duration;
    uint32 product, quotient, random_value, result;
    sint32 x, y, z;

    FUNCTION_MARKER(0x800E431C, "s06a");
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

uint32 sub_800E2E7C(uint32 actor_address)
{
    uint32 parameter, value, flags, count;

    FUNCTION_MARKER(0x800E2E7C, "s06a");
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

uint32 sub_800E2F7C(uint32 unused_argument, uint32 unused_context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800E2F7C, "s06a");
    actor_address = actor_new(2, 0x3C);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E2CE4, 0x800E2E58, 0x800E5E30);
    if ((sint32)sub_800E2E7C(actor_address) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800DF31C(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800DF31C, "s06a");
    actor_address = actor_new(4, 0x1968);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800DDF8C, 0x800DE544, 0x800E5DB0);
    if ((sint32)sub_800DE730(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800E4938(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800E4938, "s06a");
    actor_address = actor_new(5, 0x34);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E473C, 0x800E47B4, 0x800E5E78);
    if ((sint32)sub_800E4868(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800E46B8(uint32 actor_address)
{
    uint32 parameter, value;

    FUNCTION_MARKER(0x800E46B8, "s06a");
    parameter = gcl_get_option(0x63);
    if (parameter == 0)
        return 0xFFFFFFFF;
    parameter = gcl_next_parameter();
    gcl_parameter_to_vector(parameter, actor_address + 0x20);
    parameter = gcl_next_parameter();
    gcl_parameter_to_vector(parameter, actor_address + 0x28);
    value = gcl_option_integer_or(0x61, 0x140);
    w_u32(actor_address + 0x30, value);
    value = sub_800DFDB4(0x6D);
    w_u32(actor_address + 0x34, value);
    return 0;
}

uint32 sub_800E4868(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 value, child;

    FUNCTION_MARKER(0x800E4868, "s06a");
    (void)context;
    w_u32(actor_address + 0x20, argument);
    w_u32(actor_address + 0x28, 1);
    value = sub_800DFDB4(0x74);
    w_u32(actor_address + 0x2C, value);
    value = sub_800DFDB4(0x65);
    w_u32(actor_address + 0x30, value);
    child = actor_new(2, 0x40);
    w_u32(actor_address + 0x24, child);
    if (child == 0)
        return 0xFFFFFFFF;
    actor_set_named(child, 0x800E45B4, 0x800E46A8, 0x800E5E78);
    sub_800E46B8(child);
    w_u32(child + 0x38, actor_address + 0x2C);
    w_u32(child + 0x3C, actor_address + 0x28);
    w_u32(actor_address + 0x28, 0);
    return 0;
}

uint32 sub_800E47B4(uint32 actor_address)
{
    uint32 owned, child, flags, state, holder, object_address, value, result;

    FUNCTION_MARKER(0x800E47B4, "s06a");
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

uint32 sub_800E473C(uint32 actor_address)
{
    uint32 message_id, selection, result, procedure;

    FUNCTION_MARKER(0x800E473C, "s06a");
    message_id = r_u16(actor_address + 0x20);
    selection = sub_800DFEF4(message_id, 1, 0x800C5F04);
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

uint32 sub_800E215C(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800E215C, "s06a");
    actor_address = actor_new(5, 0x1C8);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E1A6C, 0x800E1D64, 0x800E5E18);
    if ((sint32)sub_800E1E0C(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800E1D64(uint32 actor_address, uint32 incoming_result)
{
    uint32 result;

    FUNCTION_MARKER(0x800E1D64, "s06a");
    sub_800E2AA0(actor_address, incoming_result);
    result = sub_800E28F8(actor_address);
    sub_8002ECBC(r_u32(actor_address + 0x178), result);
    return sub_800E0E00(r_u32(actor_address + 0x28));
}

uint32 sub_800E2560(uint32 object_address, uint32 resource, uint32 flags)
{
    uint32 context, map, object;

    FUNCTION_MARKER(0x800E2560, "s06a");
    function_80016768(object_address, 0xE4);
    context = r_u32(0x800AE130);
    w_u32(object_address + 4, flags);
    w_u16(object_address + 0xC, context);
    map = sub_80033364(context);
    object = sub_800E2664(resource, r_u32(map + 0xC));
    w_u32(object_address, object);
    return object;
}

uint32 sub_800E1E0C(uint32 actor_address, uint32 argument, uint32 context)
{
    MATRIX matrix;
    uint16 first_point[4], second_point[4];
    uint32 map, value, parameter, hash, object, bounds, first, second, index, flag;
    sint32 half;

    FUNCTION_MARKER(0x800E1E0C, "s06a");
    w_u32(0x800AE130, context);
    w_u32(actor_address + 0x20, context);
    w_u32(actor_address + 0x24, argument);
    w_u32(actor_address + 0x198, 0);
    map = sub_80033364(context);
    value = r_u32(map + 8);
    w_u32(actor_address + 0x10C, value);
    sub_800DFEC4(0x70, actor_address + 0x160);
    sub_800DFEC4(0x64, actor_address + 0x170);
    value = sub_800DFDB4(0x61);
    w_u32(actor_address + 0x1AC, value);
    value = sub_800DFDB4(0x72);
    w_u32(actor_address + 0x1A0, value);
    value = gcl_option_integer_or(0x73, 20);
    w_u32(actor_address + 0x194, value);
    value = sub_800DFDB4(0x68);
    w_u32(actor_address + 0x190, value);
    value = sub_800DFDB4(0x6F);
    w_u32(actor_address + 0x1A8, value);
    parameter = gcl_get_option(0x65);
    if (parameter != 0)
    {
        parameter = gcl_next_parameter();
        value = gcl_parameter_to_int(parameter);
        w_u32(actor_address + 0x1BC, value);
        parameter = gcl_next_parameter();
        value = gcl_parameter_to_int(parameter);
        w_u32(actor_address + 0x1C0, value);
    }
    sub_8001C6F0(xport_guest_ref(actor_address + 0x160), xport_guest_ref(actor_address + 0x170));
    hash = sub_800DFE20(0x6D) & 0xFFFF;
    if (hash == 0)
        return 0xFFFFFFFF;
    sub_800E2560(actor_address + 0x28, hash, 0x57);
    object = r_u32(actor_address + 0x28);
    bounds = r_u32(object + 0x24);
    first = r_u32(bounds + 0x38);
    second = r_u32(bounds + 0x2C);
    w_u32(actor_address + 0x18C, first - second);
    value = r_u32(bounds + 0x28);
    first_point[0] = (uint16)value;
    value = r_u32(bounds + 0x2C);
    first_point[1] = (uint16)value;
    value = r_u32(bounds + 0x34);
    second_point[0] = (uint16)value;
    value = r_u32(bounds + 0x38);
    second_point[1] = (uint16)value;
    sub_8001C6F0(xport_guest_ref(actor_address + 0x160), xport_guest_ref(actor_address + 0x170));
    ReadRotMatrix(&matrix);
    value = (uint32)(sint32)matrix.m[2][2];
    memcpy((uint8 *)&matrix + 16, &value, sizeof(value));
    first_point[3] = 0;
    second_point[3] = 0;
    value = r_u16(bounds + 0x3C);
    second_point[2] = (uint16)value;
    first_point[2] = (uint16)value;
    sub_800DFFE4(actor_address + 0x140, xport_host_ref(&matrix), xport_host_ref(first_point), xport_host_ref(second_point));
    value = r_u16(bounds + 0x30);
    second_point[2] = (uint16)value;
    first_point[2] = (uint16)value;
    sub_800DFFE4(actor_address + 0x150, xport_host_ref(&matrix), xport_host_ref(first_point), xport_host_ref(second_point));
    for (index = 0; index < 3; ++index)
    {
        first = r_u32(bounds + 0x34 + index * 4);
        second = r_u32(bounds + 0x28 + index * 4);
        half = (sint32)(first + second);
        w_u16(actor_address + 0x1B0 + index * 2, half / 2);
    }
    transform_short_vectors(xport_guest_ref(actor_address + 0x1B0), xport_guest_ref(actor_address + 0x1B0), 1);
    first = r_u32(bounds + 0x34);
    second = r_u32(bounds + 0x28);
    half = (sint32)(first - second);
    w_u16(actor_address + 0x17C, half / 2);
    first = r_u32(bounds + 0x3C);
    second = r_u32(bounds + 0x30);
    w_u16(actor_address + 0x17E, 200);
    half = (sint32)(first - second);
    flag = r_u32(actor_address + 0x1AC);
    w_u16(actor_address + 0x180, half / 2 - 100);
    if (flag != 0)
    {
        first = r_u16(actor_address + 0x146);
        second = r_u16(actor_address + 0x14E);
        w_u16(actor_address + 0x146, first - 250);
        first = r_u16(actor_address + 0x156);
        w_u16(actor_address + 0x14E, second - 250);
        second = r_u16(actor_address + 0x15E);
        w_u16(actor_address + 0x156, first - 250);
        w_u16(actor_address + 0x15E, second - 250);
    }
    sub_800E2950(actor_address);
    sub_800E2A48(actor_address);
    sub_800E289C(actor_address);
    (void)r_u32(actor_address + 0x160);
    first = r_u32(actor_address + 0x160);
    (void)r_u32(actor_address + 0x164);
    second = r_u32(actor_address + 0x164);
    w_u32(actor_address + 0x168, first);
    w_u32(actor_address + 0x168, first);
    w_u32(actor_address + 0x16C, second);
    w_u32(actor_address + 0x16C, second);
    value = r_u32(actor_address + 0x190);
    w_u32(actor_address + 0x184, 0);
    w_u32(actor_address + 0x19C, 0);
    w_u32(actor_address + 0x1C4, 0);
    if (value == 0)
    {
        value = r_u32(actor_address + 0x18C);
        w_u32(actor_address + 0x190, value);
    }
    value = r_u32(actor_address + 0x1A8);
    if (value != 0)
    {
        value = r_u32(actor_address + 0x190);
        w_u32(actor_address + 0x188, value);
    }
    else
        w_u32(actor_address + 0x188, 0);
    sub_800E1DAC(actor_address);
    object = r_u32(actor_address + 0x28);
    value = r_u32(actor_address + 0x1A0);
    w_u16(object + 0x98, value);
    return 0;
}

uint32 sub_800E244C(uint32 actor_address)
{
    uint32 position[2];
    uint16 delta[4];
    uint32 first, second, shift, value, result;

    FUNCTION_MARKER(0x800E244C, "s06a");
    (void)r_u32(actor_address + 0x160);
    first = r_u32(actor_address + 0x160);
    (void)r_u32(actor_address + 0x164);
    second = r_u32(actor_address + 0x164);
    shift = r_u32(actor_address + 0x188);
    position[0] = (first & 0xFFFF) | ((((first >> 16) + shift) & 0xFFFF) << 16);
    position[1] = second;
    subtract_short_vectors(xport_host_ref(position), xport_guest_ref(actor_address + 0x168), xport_host_ref(delta));
    w_u32(actor_address + 0x168, position[0]);
    w_u32(actor_address + 0x168, position[0]);
    w_u32(actor_address + 0x16C, position[1]);
    w_u32(actor_address + 0x16C, position[1]);
    value = r_u16(actor_address + 0x144);
    w_u16(actor_address + 0x144, value + delta[1]);
    value = r_u16(actor_address + 0x14C);
    w_u16(actor_address + 0x14C, value + delta[1]);
    value = r_u16(actor_address + 0x154);
    w_u16(actor_address + 0x154, value + delta[1]);
    value = r_u16(actor_address + 0x15C);
    shift = r_u32(actor_address + 0x188);
    w_u16(actor_address + 0x15C, value + delta[1]);
    if (shift - 751 < 499)
        result = r_s16(actor_address + 0x162) + 1250;
    else
        result = r_s16(actor_address + 0x162) + shift;
    w_u16(actor_address + 0x124, result);
    w_u16(actor_address + 0x12C, result);
    w_u16(actor_address + 0x134, result);
    w_u16(actor_address + 0x13C, result);
    w_u16(actor_address + 0x114, result);
    w_u16(actor_address + 0x11C, result);
    return result;
}

uint32 sub_800E1A6C(uint32 actor_address)
{
    uint32 message, context, state, flag, value, result, target, step, timer;
    uint32 automatic_closed, reached, in_progress, procedure, span, offset;
    sint32 half;

    FUNCTION_MARKER(0x800E1A6C, "s06a");
    automatic_closed = 0;
    reached = 0;
    in_progress = 0;
    value = r_u16(actor_address + 0x24);
    context = r_u32(actor_address + 0x20);
    w_u32(0x800AE130, context);
    message = sub_800DFEF4(value, 2, 0x800C5EF0);
    if (message == 0)
    {
        state = r_u32(actor_address + 0x1A8);
        if (state != 1)
        {
            if (state == 0)
                w_u32(actor_address + 0x1C4, 1);
            w_u32(actor_address + 0x1A8, 1);
            w_u32(actor_address + 0x1A4, 5);
            value = sub_80034AA0(actor_address + 0x1B0, 124, 2000);
            preserve_result(value);
        }
    }
    if (message == 1)
    {
        state = r_u32(actor_address + 0x1A8);
        if (state != 0)
        {
            if (state == 1)
                w_u32(actor_address + 0x1C4, state);
            w_u32(actor_address + 0x1A8, 0);
            w_u32(actor_address + 0x1A4, 5);
            value = sub_80034AA0(actor_address + 0x1B0, 124, 2000);
            preserve_result(value);
        }
    }
    flag = r_u32(actor_address + 0x1AC);
    if (flag != 0)
    {
        value = r_u32(0x800AE180);
        if (value == 3)
        {
            state = r_u32(actor_address + 0x1A8);
            if (state == 1)
            {
                w_u32(actor_address + 0x1A8, 0);
                w_u32(actor_address + 0x1C4, state);
                w_u32(actor_address + 0x1A4, 5);
                sub_80034AA0(actor_address + 0x1B0, 124, 2000);
                automatic_closed = 1;
            }
        }
        if (automatic_closed == 0)
        {
            value = r_u32(0x800AE180);
            if (value == 0)
            {
                state = r_u32(actor_address + 0x1A8);
                if (state == 0)
                {
                    w_u32(actor_address + 0x1A8, 1);
                    w_u32(actor_address + 0x1C4, 1);
                    w_u32(actor_address + 0x1A4, 5);
                    sub_80034AA0(actor_address + 0x1B0, 124, 2000);
                }
            }
        }
    }
    value = r_u32(actor_address + 0x1A4);
    if (value != 0)
        w_u32(actor_address + 0x1A4, value - 1);
    else
    {
        state = r_u32(actor_address + 0x1A8);
        if (state == 0)
        {
            value = r_u32(actor_address + 0x188);
            step = r_u32(actor_address + 0x194);
            result = sub_800279B8(value, 0, step);
            w_u32(actor_address + 0x188, result);
            reached = result == 0;
            in_progress = result != 0;
        }
        else if (state == 1)
        {
            value = r_u32(actor_address + 0x188);
            target = r_u32(actor_address + 0x190);
            step = r_u32(actor_address + 0x194);
            result = sub_800279B8(value, target, step);
            target = r_u32(actor_address + 0x190);
            w_u32(actor_address + 0x188, result);
            reached = result == target;
            in_progress = result != target;
        }
        if (reached != 0)
        {
            flag = r_u32(actor_address + 0x1C4);
            if (flag != 0)
            {
                procedure = r_u32(actor_address + (state == 0 ? 0x1BC : 0x1C0));
                if (procedure != 0)
                    gcl_exec_procedure_ref(procedure, xport_guest_ref(0));
                sub_80034AA0(actor_address + 0x1B0, 110, 2000);
                w_u32(actor_address + 0x1C4, 0);
            }
        }
        else if (in_progress != 0)
        {
            flag = r_u32(actor_address + 0x1C4);
            if (flag != 0)
            {
                timer = r_u32(actor_address + 0x1B8) + 1;
                w_u32(actor_address + 0x1B8, timer);
                if ((sint32)timer >= 14)
                    w_u32(actor_address + 0x1B8, 0);
                timer = r_u32(actor_address + 0x1B8);
                if (timer == 0)
                    sub_80034AA0(actor_address + 0x1B0, 111, 2000);
            }
        }
    }
    sub_800E244C(actor_address);
    sub_8001C6F0(xport_guest_ref(actor_address + 0x168), xport_guest_ref(actor_address + 0x170));
    sub_80036B50(actor_address + 0x28);
    target = r_u32(actor_address + 0x178);
    value = r_u16(actor_address + 0x1B0);
    w_u16(target + 8, value);
    target = r_u32(actor_address + 0x178);
    value = r_u16(actor_address + 0x1B4);
    w_u16(target + 0xC, value);
    span = r_u32(actor_address + 0x18C);
    offset = r_u32(actor_address + 0x188);
    value = r_u16(actor_address + 0x1B2);
    half = (sint32)span / 2;
    result = value - (uint32)half + offset;
    target = r_u32(actor_address + 0x178);
    result += 250;
    w_u16(target + 0xA, result);
    return result;
}

uint32 sub_800E1DAC(uint32 actor_address)
{
    uint32 target_address;

    FUNCTION_MARKER(0x800E1DAC, "s06a");
    target_address = sub_8002EBF4();
    w_u32(actor_address + 0x178, target_address);
    if (!target_address)
        report_assertion(0x800E5E18, 253);
    return sub_8002F564(target_address, 8, 0, actor_address + 0x17C);
}

uint32 sub_800E25C8(uint32 resource, uint32 model_context, uint32 flags)
{
    uint32 key, resource_address, object_address;

    FUNCTION_MARKER(0x800E25C8, "s06a");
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

uint32 sub_800E2664(uint32 resource, uint32 model_context)
{
    FUNCTION_MARKER(0x800E2664, "s06a");
    return sub_800E25C8(resource, model_context, 0x57);
}

uint32 sub_800DA0F0(uint32 actor_address)
{
    FUNCTION_MARKER(0x800DA0F0, "s06a");
    return sub_800CB064(actor_address);
}

uint32 sub_800C8E38(uint32 actor_address, uint32 incoming_result)
{
    FUNCTION_MARKER(0x800C8E38, "s06a");
    return sub_800C6B5C(actor_address, incoming_result);
}

uint32 sub_800C8488(uint32 actor_address)
{
    uint32 count_word, message_address, code, pointer, offset, result;
    sint32 remaining;
    sint16 position[3];

    FUNCTION_MARKER(0x800C8488, "s06a");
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
            if (r_u32(0x800E6054 + offset) == 2)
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

uint32 sub_800C86A8(uint32 actor_address)
{
    FUNCTION_MARKER(0x800C86A8, "s06a");
    sub_800C8488(actor_address);
    return sub_800C63C4(actor_address);
}

uint32 sub_800D6900(uint32 actor_address, uint32 color)
{
    uint32 primitive_address;

    FUNCTION_MARKER(0x800D6900, "s06a");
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

uint32 sub_800D69A0(uint32 first_address, uint32 second_address, uint32 color)
{
    uint32 actor_address, status;

    FUNCTION_MARKER(0x800D69A0, "s06a");
    actor_address = actor_new(5, 0xA8);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D688C, 0x800D68C0, 0x800E5904);
    status = sub_800D6900(actor_address, color);
    if ((sint32)status < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    sub_800D436C(first_address, second_address, actor_address + 0x24);
    w_u32(actor_address + 0xA4, 8);
    return actor_address;
}

uint32 sub_800D5778(uint32 actor_address)
{
    uint32 output_address = actor_address + 0x30;
    uint32 alignment = output_address & 3;
    uint32 right = alignment << 3;
    uint32 left = (0 - right) & 31;
    uint32 left_mask = (1U << (((alignment + 3) & 3) + 1)) - 1;
    uint32 right_mask = (15U << alignment) & 15;
    uint32 first, second, primitive_address, texture_address, code;

    FUNCTION_MARKER(0x800D5778, "s06a");
    /* retain both physical reads of each aligned parameter word */
    r_masked_u32(0x800E58DC, 15);
    first = r_masked_u32(0x800E58DC, 15);
    r_masked_u32(0x800E58E0, 15);
    second = r_masked_u32(0x800E58E0, 15);
    w_masked_u32((output_address + 3) & 0xFFFFFFFC, first >> left, left_mask);
    w_masked_u32(output_address & 0xFFFFFFFC, first << right, right_mask);
    w_masked_u32((output_address + 7) & 0xFFFFFFFC, second >> left, left_mask);
    w_masked_u32((output_address + 4) & 0xFFFFFFFC, second << right, right_mask);
    primitive_address = sub_8001C50C(0x412, 1, 0, 0x800C5D6C, output_address);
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
    code = string_code(0x800E58E4);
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

uint32 sub_800D35E0(uint32 vector_address, uint32 flags)
{
    uint32 x, y, z, previous_flags, timer;

    FUNCTION_MARKER(0x800D35E0, "s06a");
    x = r_u16(vector_address);
    w_u16(0x800E5F28, x);
    previous_flags = r_u32(0x800E5F20);
    y = r_u16(vector_address + 2);
    w_u16(0x800E5F2A, y);
    z = r_u16(vector_address + 4);
    timer = r_u32(0x800E5E90);
    w_u32(0x800E5F20, previous_flags | 1 | flags);
    w_u16(0x800E5F2C, z);
    if (!timer)
    {
        w_u32(0x800E5E90, 32);
    }
    return 32;
}

uint32 sub_800D36A8(void)
{
    uint32 remaining;

    FUNCTION_MARKER(0x800D36A8, "s06a");
    if (r_u32(0x800E5E90) == 32)
    {
        play_ui_sound(0, 63, 83);
    }
    remaining = r_u32(0x800E5E90) - 1;
    w_u32(0x800E5E90, remaining);
    if (remaining & 0x80000000)
    {
        w_u32(0x800E5E90, 0);
    }
    return remaining;
}

uint32 sub_800D363C(void)
{
    uint32 remaining;

    FUNCTION_MARKER(0x800D363C, "s06a");
    remaining = r_u32(0x800E6158);
    if (remaining != 0 && !(remaining & 0x80000000))
    {
        sub_8005F5F0(0x800C5D44, 1);
        sub_8005F5F0(0x800C5D48, 2);
        remaining = r_u32(0x800E6158) - 1;
        w_u32(0x800E6158, remaining);
    }
    else
    {
        w_u32(0x800E6158, 0);
    }
    return remaining;
}

uint32 sub_800D3400(uint32 value)
{
    uint32 count, index, entry_address, entry;

    FUNCTION_MARKER(0x800D3400, "s06a");
    count = r_u32(0x800E5F90);
    if (!count || (count & 0x80000000))
    {
        return 0;
    }
    index = 0;
    entry_address = 0x800E60D0;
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

uint32 sub_800D3478(void)
{
    uint32 scalar, flags, first, second;

    FUNCTION_MARKER(0x800D3478, "s06a");
    scalar = r_u32(0x800E5F80);
    w_u32(0x800E5FCC, scalar);
    flags = r_u32(0x800E610C);
    /* retain both physical reads and writes of each aligned vector word */
    r_masked_u32(0x800E6120, 15);
    first = r_masked_u32(0x800E6120, 15);
    r_masked_u32(0x800E6124, 15);
    second = r_masked_u32(0x800E6124, 15);
    w_masked_u32(0x800E5FD4, first, 15);
    w_masked_u32(0x800E5FD4, first, 15);
    w_masked_u32(0x800E5FD8, second, 15);
    w_masked_u32(0x800E5FD8, second, 15);
    w_u32(0x800E5FD0, flags);
    w_u32(0x800E5FC8, 1);
    return 1;
}

static uint32 sub_800D3708(void)
{
    uint32 count, index, entry_address;

    FUNCTION_MARKER(0x800D3708, "s06a");
    count = r_u32(0x800E5F90);
    if (!count || (count & 0x80000000))
    {
        return count;
    }
    index = 0;
    entry_address = 0x800E60D0;
    do
    {
        w_u32(entry_address, 255);
        count = r_u32(0x800E5F90);
        ++index;
        entry_address += 4;
    } while ((index ^ 0x80000000) < (count ^ 0x80000000));
    return 0;
}

static uint32 sub_800D56A8(uint32 actor_address)
{
    uint32 remaining, destination_address, source_address, offset;
    uint32 first, second, third, fourth;

    FUNCTION_MARKER(0x800D56A8, "s06a");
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

uint32 sub_800D588C(uint32 packets_address, uint32 position_address, uint32 unused_texture_name_address, uint32 y_offset)
{
    uint32 actor_address, output_address, first, second, low, status, y;
    uint32 source_alignment = position_address & 3;
    uint32 source_right = source_alignment << 3;
    uint32 source_left = (0 - source_right) & 31;
    uint32 source_left_mask = (1U << (((source_alignment + 3) & 3) + 1)) - 1;
    uint32 source_right_mask = (15U << source_alignment) & 15;
    uint32 output_alignment, output_right, output_left, output_left_mask, output_right_mask;

    FUNCTION_MARKER(0x800D588C, "s06a");
    (void)unused_texture_name_address;
    actor_address = actor_new(5, 0x40);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D56A8, 0x800D5738, 0x800E58EC);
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
    status = sub_800D5778(actor_address);
    if ((sint32)status < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D34DC(void)
{
    uint32 owner_address, object_address, scalar, flags, first, second;

    FUNCTION_MARKER(0x800D34DC, "s06a");
    owner_address = r_u32(0x800B7E50);
    object_address = r_u32(r_u32(owner_address + 0x2C) + 8);
    scalar = sub_8005E6E8(object_address, xport_guest_ref(0x800AE178), 0xFFFFFFFF);
    w_u32(0x800E5FCC, scalar);
    flags = r_u32(0x800AE18C);
    /* retain both physical reads and writes of each aligned vector word */
    r_masked_u32(0x800AE178, 15);
    first = r_masked_u32(0x800AE178, 15);
    r_masked_u32(0x800AE17C, 15);
    second = r_masked_u32(0x800AE17C, 15);
    w_masked_u32(0x800E5FD4, first, 15);
    w_masked_u32(0x800E5FD4, first, 15);
    w_masked_u32(0x800E5FD8, second, 15);
    w_masked_u32(0x800E5FD8, second, 15);
    w_u32(0x800E5FD0, flags);
    return flags;
}

uint32 sub_800CDA1C(uint32 actor_address, uint32 mode)
{
    uint32 mask_address, flags, packets_address, effect_address;

    FUNCTION_MARKER(0x800CDA1C, "s06a");
    mask_address = r_u32(actor_address + 0x4C);
    flags = r_u32(0x800AE18C);
    if (!(r_u32(mask_address) & flags))
    {
        return 0;
    }
    packets_address = r_u32(actor_address + 0x9C) + 0x270;
    if (!mode)
    {
        sub_800D35E0(actor_address + 0x20, 16);
    }
    if (r_u32(actor_address + 0xB6C))
    {
        sub_8001543C(r_u32(actor_address + 0xB60));
    }
    effect_address = sub_800CEA5C(packets_address, mode);
    w_u32(actor_address + 0xB60, effect_address);
    w_u32(actor_address + 0xB6C, 30);
    return 30;
}

uint32 sub_800D068C(uint32 actor_address)
{
    sint32 count;
    uint32 packets_address, flags, next_count;

    FUNCTION_MARKER(0x800D068C, "s06a");
    count = r_s32(actor_address + 0xB28);
    if (!count)
    {
        sub_800CDA1C(actor_address, 0);
        packets_address = r_u32(actor_address + 0x9C) + 0x270;
        sub_800D588C(packets_address, actor_address + 0x20, 0x800E5648, 0);
        w_u32(0x800E6158, 10);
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

uint32 sub_800D0724(uint32 actor_address)
{
    uint32 count;

    FUNCTION_MARKER(0x800D0724, "s06a");
    if (!r_u32(actor_address + 0xB28))
    {
        sub_800CDA1C(actor_address, 0);
        sub_800D0AC8(actor_address);
        w_u32(0x800E6158, 10);
    }
    count = r_u32(actor_address + 0xB28);
    if (count >= 21)
    {
        return 1;
    }
    w_u32(actor_address + 0xB28, count + 1);
    return 0;
}

uint32 sub_800D0984(uint32 actor_address)
{
    uint32 result, count;

    FUNCTION_MARKER(0x800D0984, "s06a");
    if (sub_800D0798(actor_address))
    {
        return 1;
    }
    if (!(r_u32(actor_address + 0xB28) & 31))
    {
        w_u32(actor_address + 0xC04, 0xFFFFFFFF);
        w_u32(actor_address + 0xBF0, 0xFFFFFFFF);
        sub_800D00C0(actor_address);
    }
    result = sub_800D00C0(actor_address);
    w_u16(actor_address + 0xB48, result);
    if (result & 0x8000)
    {
        return 1;
    }
    count = r_u32(actor_address + 0xB28);
    w_u32(actor_address + 0xB28, count + 1);
    return 0;
}

uint32 sub_800D0AC8(uint32 actor_address)
{
    uint32 direction;

    FUNCTION_MARKER(0x800D0AC8, "s06a");
    direction = sub_800CE6C8(xport_guest_ref(actor_address + 0x20), xport_guest_ref(actor_address + 0xBE0));
    w_u16(actor_address + 0xB48, direction);
    return direction;
}

uint32 sub_800D0DF4(uint32 actor_address)
{
    uint32 count;
    uint32 flags;
    uint32 mask;

    FUNCTION_MARKER(0x800D0DF4, "s06a");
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

uint32 sub_800D0B58(uint32 actor_address)
{
    uint32 owner_address;
    uint32 object_address;
    sint32 previous_index;
    sint32 selected_index;

    FUNCTION_MARKER(0x800D0B58, "s06a");
    owner_address = r_u32(actor_address + 0x4C);
    previous_index = r_s8(actor_address + 0xBA0);
    object_address = r_u32(owner_address + 8);
    selected_index = sub_800D5EA4(object_address, previous_index, actor_address + 0x20);
    if (selected_index < 0)
    {
        w_u8(actor_address + 0xBA0, 0xFF);
        return 0;
    }
    w_u8(actor_address + 0xBA0, selected_index);
    return 1;
}

uint32 sub_800D0CE4(uint32 actor_address)
{
    uint32 flags;
    uint32 count;

    FUNCTION_MARKER(0x800D0CE4, "s06a");
    if (!(r_u32(0x800E612C) & 0x2000))
    {
        return 1;
    }
    flags = r_u32(actor_address + 0xB38);
    count = r_u32(actor_address + 0xB28);
    w_u32(actor_address + 0xB38, flags | 4);
    w_u32(actor_address + 0xB28, count + 1);
    return 0;
}

uint32 sub_800D0BB0(uint32 actor_address)
{
    sint32 current_index;
    sint32 previous_index;

    FUNCTION_MARKER(0x800D0BB0, "s06a");
    current_index = r_u8(actor_address + 0xB7E);
    previous_index = r_s8(actor_address + 0xB7D);
    if (current_index == previous_index)
    {
        return 0;
    }
    preserve_result(0);
    current_index = r_u8(actor_address + 0xB7E);
    w_u8(actor_address + 0xB7D, current_index);
    sub_800D02DC(actor_address);
    return 1;
}

uint32 sub_800D0C0C(uint32 actor_address)
{
    uint32 count;
    uint32 global_flags;
    uint32 heading;
    uint32 flags;

    FUNCTION_MARKER(0x800D0C0C, "s06a");
    count = r_u32(actor_address + 0xB28);
    if (count == 0)
    {
        global_flags = r_u32(0x800E612C);
        if (global_flags & 0x2000)
        {
            w_u16(actor_address + 0xB24, 13);
            return 0;
        }
        heading = r_u32(actor_address + 0xC28);
        w_u32(0x800E612C, global_flags | 0x2000);
        w_u16(actor_address + 0xB48, heading);
    }
    count = r_u32(actor_address + 0xB28);
    if (count == 63 && !(r_u8(actor_address + 0xBA1) & 0x10) && !r_u32(0x800E5FA0))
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

uint32 sub_800D11F8(uint32 actor_address)
{
    uint32 count;
    uint32 heading;

    FUNCTION_MARKER(0x800D11F8, "s06a");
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
        sub_800CDA1C(actor_address, 5);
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

uint32 sub_800D128C(uint32 actor_address)
{
    uint32 count;
    uint32 speed;
    uint32 heading;

    FUNCTION_MARKER(0x800D128C, "s06a");
    count = r_u32(actor_address + 0xB28);
    if (count)
    {
        w_u16(actor_address + 0xB48, 0xFFFF);
    }
    else
    {
        speed = 136;
        w_u16(actor_address + 0xB4A, speed);
        sub_800CDA1C(actor_address, 4);
        heading = r_u32(actor_address + 0xC28);
        w_u16(actor_address + 0xB48, heading);
    }
    count = r_u32(actor_address + 0xB28);
    if (count >= 16)
    {
        if (!r_u32(0x800E5FA0))
        {
            w_u16(actor_address + 0xB4A, 243);
        }
        return 1;
    }
    w_u32(actor_address + 0xB28, count + 1);
    return 0;
}

uint32 sub_800D1394(uint32 actor_address)
{
    uint32 count;

    FUNCTION_MARKER(0x800D1394, "s06a");
    count = r_u32(actor_address + 0xB28);
    if (count == 20)
    {
        sub_800CDA1C(actor_address, 5);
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

static uint32 sub_800D3A00(uint32 *output)
{
    uint32 value;

    FUNCTION_MARKER(0x800D3A00, "s06a");
    value = 128;
    if (r_u32(0x800E612C) & 1)
    {
        value = 130;
    }
    *output = value;
    return value;
}

uint32 sub_800D3A54(uint32 *output)
{
    sint32 selection;

    FUNCTION_MARKER(0x800D3A54, "s06a");
    selection = sub_800D39C0(3);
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

uint32 sub_800D3AB0(uint32 *output)
{
    sint32 selection;

    FUNCTION_MARKER(0x800D3AB0, "s06a");
    selection = sub_800D39C0(2);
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

sint32 sub_800D39C0(sint32 divisor)
{
    sint32 dividend;

    FUNCTION_MARKER(0x800D39C0, "s06a");
    dividend = r_s32(0x800E5F94);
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

uint32 sub_800DDA84(uint32 actor_address, uint32 row, uint32 phase, uint32 slot)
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

    FUNCTION_MARKER(0x800DDA84, "s06a");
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

uint32 sub_800DE644(uint32 actor_address, uint32 row, uint32 phase, uint32 direction)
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

    FUNCTION_MARKER(0x800DE644, "s06a");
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

uint32 sub_800DDF8C(uint32 actor_address)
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

    FUNCTION_MARKER(0x800DDF8C, "s06a");
    w_u32(0x800AE130, r_u32(actor_address + 0x1948));
    command_codes[0] = string_code(0x800E5D3C);
    command_codes[1] = string_code(0x800E5D44);
    command_codes[2] = string_code(0x800E5D4C);
    command_codes[3] = string_code(0x800E5D54);
    command_codes[4] = string_code(0x800E5D5C);
    command_codes[5] = string_code(0x800E5D64);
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
            sub_800DDA84(actor_address, row, phase, 0);
            sub_800DDA84(actor_address, row, opposite_phase, 1);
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

uint32 sub_800DE730(uint32 actor_address, uint32 argument, uint32 context)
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

    FUNCTION_MARKER(0x800DE730, "s06a");
    w_u32(actor_address + 0x1944, 0);
    w_u32(actor_address + 0x194C, argument);
    w_u32(actor_address + 0x1948, context);
    w_u32(0x800AE130, context);
    result = gcl_get_option('l');
    w_u32(actor_address + 0x1954, result != 0);
    parameter = gcl_get_option('p');
    if (parameter != 0)
    {
        count_bits = sub_800DD7A0(parameter, actor_address + 0xFA4);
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
        count_bits = sub_800DD7A0(parameter, actor_address + 0xFC4);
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
                sub_800DE644(actor_address, row, phase, direction);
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
    result = string_code(0x800E5D84);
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
            result = string_code(0x800E5D8C);
            object_address = actor_address + 0x24 + row * 0xE4;
            sub_800369B8(object_address, result, 0x6D, 0);
            result = sub_80036DD0(object_address);
            set_character_object_context(object_address, actor_address + 0xE64 + row * 64, result);
            result = string_code(0x800E5D98);
            object_address = actor_address + 0x3B4 + row * 0xE4;
            sub_800369B8(object_address, result, 0x6D, 0);
            sub_80036DD0(object_address);
            result = string_code(0x800E5DA4);
            object_address = actor_address + 0x744 + row * 0xE4;
            sub_800369B8(object_address, result, 0x16D, 0);
            result = sub_80036DD0(object_address);
            set_character_object_context(object_address, actor_address + 0xF64, result);
            result = string_code(0x800E5DA4);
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

uint32 sub_800D8658(uint32 actor_address)
{
    uint32 primitive_address;
    uint32 texture_address;
    uint32 packet_address;
    uint32 value;

    FUNCTION_MARKER(0x800D8658, "s06a");
    w_u16(actor_address + 0x184, 50);
    w_u16(actor_address + 0x186, 300);
    w_u16(actor_address + 0x188, 350);
    primitive_address = sub_8001C50C(0x412, 1, 0, actor_address + 0x184, 0x800C5D84);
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
    value = string_code(0x800E5954);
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

uint32 sub_800D855C(uint32 actor_address)
{
    uint32 value;

    FUNCTION_MARKER(0x800D855C, "s06a");
    value = string_code(0x800E594C);
    value = initialize_character_object(actor_address + 0xC0, value, 0x36D, 0);
    set_character_object_context(actor_address + 0xC0, actor_address + 0xF4, value);
    sub_8001AF5C(actor_address + 0x20, actor_address + 0xF4);
    w_u16(actor_address + 0xE6, -25);
    w_u16(actor_address + 0xE4, 0);
    w_u16(actor_address + 0xE8, -450);
    return 0;
}

uint32 sub_800D8744(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 control_address;
    uint32 position_parameter;
    uint32 direction_parameter;
    uint32 first_word;
    uint32 second_word;
    uint32 object_address;
    uint32 target_address;
    uint32 value;

    FUNCTION_MARKER(0x800D8744, "s06a");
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
    value = string_code(0x800E5960);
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
    sub_800D855C(actor_address);
    sub_800D8658(actor_address);
    target_address = sub_8002EBF4();
    w_u32(actor_address + 0x1CC, target_address);
    if (target_address == 0)
    {
        return 0xFFFFFFFF;
    }
    sub_8002F564(target_address, 20, 2, 0x800C5D8C);
    w_u16(actor_address + 0x284, 1);
    w_u16(actor_address + 0x286, 0);
    w_u16(actor_address + 0x288, 1);
    w_u16(actor_address + 0x28A, 1);
    return 0;
}

uint32 sub_800D8954(uint32 argument, uint32 context)
{
    uint32 actor_address;
    uint32 value;

    FUNCTION_MARKER(0x800D8954, "s06a");
    actor_address = actor_new(4, 0x290);
    if (actor_address == 0)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D80B0, 0x800D88E4, 0x800E596C);
    value = sub_800D8744(actor_address, argument, context);
    if ((sint32)value < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    sub_800D82F0(actor_address);
    return actor_address;
}

uint32 sub_800D82F0(uint32 actor_address)
{
    uint32 value;
    uint32 first_word;
    uint32 second_word;
    uint32 primitive_address;
    uint32 matrix_result;

    FUNCTION_MARKER(0x800D82F0, "s06a");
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
        value = sub_800D6E58(value, actor_address + 0x1A0);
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

uint32 sub_800D13F8(uint32 actor_address)
{
    uint32 flags;
    uint32 count;

    FUNCTION_MARKER(0x800D13F8, "s06a");
    flags = r_u32(actor_address + 0xB38);
    count = r_u32(actor_address + 0xB28);
    w_u32(actor_address + 0xB38, flags | 4);
    if (count == 20)
    {
        sub_800CDA1C(actor_address, 5);
        if (!r_u32(0x800E5FA0))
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

uint32 sub_800E2684(uint32 resource, uint32 model_context)
{
    FUNCTION_MARKER(0x800E2684, "s06a");
    set_transform_matrix(xport_guest_ref(0x8009FB84));
    return sub_800E2664(resource, model_context);
}

static uint32 sub_800D9A04(uint32 actor_address)
{
    FUNCTION_MARKER(0x800D9A04, "s06a");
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

static uint32 sub_800D9B38(uint32 actor_address)
{
    FUNCTION_MARKER(0x800D9B38, "s06a");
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

uint32 sub_800D9BFC(uint32 actor_address)
{
    FUNCTION_MARKER(0x800D9BFC, "s06a");
    sub_800D9A04(actor_address);
    sub_800D55D4(actor_address);
    sub_800D9B38(actor_address);
    if (sub_80027864(actor_address, r_u32(actor_address + 0x14C), 0x3223)) {
        return request_actor_destruction(actor_address);
    }
    return 0;
}

uint32 sub_800D9C54(uint32 actor_address)
{
    FUNCTION_MARKER(0x800D9C54, "s06a");
    preserve_result(0);
    w_u32(r_u32(actor_address + 0x20) + 0x28, 0x57);
    return release_character_object(actor_address + 0x20, 0x57);
}

uint32 sub_800D9C9C(uint32 actor_address, XportMemoryRef position_ref, XportMemoryRef rotation_ref, sint32 mode, uint32 context)
{
    FUNCTION_MARKER(0x800D9C9C, "s06a");
    uint8 position[8];
    VECTOR scale;
    uint32 resource_hash = mode;
    if (!xport_guest_copy(xport_host_ref(position), position_ref, sizeof(position))) {
        abort();
    }
    if (mode == 0) {
        resource_hash = string_code(0x800E5B38);
        uint16 y;
        memcpy(&y, position + 2, sizeof(y));
        y += 200;
        memcpy(position + 2, &y, sizeof(y));
        scale.vx = 0x2000;
        scale.vy = 0x4000;
        scale.vz = 0x2000;
    } else {
        if (mode == 1) {
            resource_hash = string_code(0x800E5B40);
        } else if (mode == 2) {
            resource_hash = string_code(0x800E5B48);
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

sint32 sub_800DA130(void)
{
    FUNCTION_MARKER(0x800DA130, "s06a");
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

static uint32 sub_800DA1B0(uint32 actor_address)
{
    FUNCTION_MARKER(0x800DA1B0, "s06a");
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
    sint32 mode = sub_800DA130();
    if (mode < 0) {
        return mode;
    }
    uint32 mode_offset = mode * 4;
    sint32 index = sub_800DA0F0(actor_address);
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

uint32 sub_800DA36C(uint32 actor_address)
{
    FUNCTION_MARKER(0x800DA36C, "s06a");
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

uint32 sub_800DA5E4(void)
{
    FUNCTION_MARKER(0x800DA5E4, "s06a");
    uint32 actor_address = actor_new(4, 0xA4);
    if (!actor_address) {
        return 0;
    }
    actor_set_named(actor_address, 0x800DA1B0, 0x800DA364, 0x800E5BA0);
    if ((sint32)sub_800DA36C(actor_address) < 0) {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800DD5C4(uint32 actor_address)
{
    FUNCTION_MARKER(0x800DD5C4, "s06a");
    uint32 state = r_u32(actor_address + 0xC18);
    if (state == 3) {
        return sub_800CE4C0(actor_address);
    }
    if (state == 4) {
        return sub_800CE4D4(actor_address);
    }
    return 4;
}

static uint32 sub_800DCB64(uint32 actor_address)
{
    FUNCTION_MARKER(0x800DCB64, "s06a");
    sub_800CDB04(actor_address);
    sub_800DD664(actor_address);
    return sub_800DC9CC(actor_address);
}

static uint32 sub_800DD664(uint32 actor_address)
{
    FUNCTION_MARKER(0x800DD664, "s06a");
    uint32 state = r_u32(actor_address + 0xC10);
    w_u16(actor_address + 0xC0A, 0xFFFFFFFF);
    w_u32(actor_address + 0xBFC, 0);
    if (state == 0) {
        sub_800DD614(actor_address);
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

uint32 sub_800DD614(uint32 actor_address)
{
    FUNCTION_MARKER(0x800DD614, "s06a");
    uint32 state = r_u32(actor_address + 0xC14);
    if (state == 0) {
        return sub_800DD3F8(actor_address);
    }
    if (state == 1) {
        return sub_800DD5C4(actor_address);
    }
    return 1;
}

uint32 sub_800DD3F8(uint32 actor_address)
{
    FUNCTION_MARKER(0x800DD3F8, "s06a");
    uint32 state = r_u32(actor_address + 0xC18);
    uint32 result;
    if (state == 0) {
        result = sub_800DD2DC(actor_address);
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
        result = state == 1 ? sub_800DD330(actor_address) : sub_800DD1B4(actor_address);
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
    result = sub_800DCFF4(actor_address);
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

uint32 sub_800DD2DC(uint32 actor_address)
{
    FUNCTION_MARKER(0x800DD2DC, "s06a");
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

uint32 sub_800DD330(uint32 actor_address)
{
    FUNCTION_MARKER(0x800DD330, "s06a");
    uint32 result = sub_800DCD04(actor_address);
    if (result != 0) {
        return 1;
    }
    uint32 count = r_u32(actor_address + 0xC1C);
    w_u32(actor_address + 0xC1C, count + 1);
    return 0;
}

uint32 sub_800DCD04(uint32 actor_address)
{
    FUNCTION_MARKER(0x800DCD04, "s06a");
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

uint32 sub_800DCF88(uint32 actor_address)
{
    FUNCTION_MARKER(0x800DCF88, "s06a");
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

uint32 sub_800DCFF4(uint32 actor_address)
{
    FUNCTION_MARKER(0x800DCFF4, "s06a");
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
            sub_800DCEC4(actor_address, command);
        } else if (command == 30) {
            uint32 incoming_result = preserve_result(command << 2);
            sub_800CE0A0(actor_address, parameter, incoming_result);
        } else {
            uint32 action = r_u32(0x800C5E60 + (command << 2));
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

uint32 sub_800DD1B4(uint32 actor_address)
{
    FUNCTION_MARKER(0x800DD1B4, "s06a");
    sint32 state = r_s16(actor_address + 0xC08);
    if (state == 32001) {
        if (sub_800DCF88(actor_address) != 0) {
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

uint32 sub_800DCEC4(uint32 actor_address, uint32 voice_command)
{
    FUNCTION_MARKER(0x800DCEC4, "s06a");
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

static uint32 sub_800D1128(uint32 actor_address)
{
    uint32 count;
    uint32 speed;
    uint32 heading;

    FUNCTION_MARKER(0x800D1128, "s06a");
    count = r_u32(actor_address + 0xB28);
    if (count)
    {
        w_u16(actor_address + 0xB48, 0xFFFF);
    }
    else
    {
        speed = r_u32(0x800E5FA0) ? 150 : 136;
        w_u16(actor_address + 0xB4A, speed);
        sub_800CDA1C(actor_address, 5);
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

static uint32 sub_800D0E9C(uint32 actor_address)
{
    uint32 flags;
    uint32 count;
    uint32 heading;
    sint32 state;

    FUNCTION_MARKER(0x800D0E9C, "s06a");
    if (r_u32(actor_address + 0xB70) & 0x80)
    {
        flags = r_u32(actor_address + 0xB38);
        w_u32(actor_address + 0xB38, flags | 0x00800000);
    }
    count = r_u32(actor_address + 0xB28);
    if (count == 0)
    {
        if (!r_u32(0x800E5FA0))
        {
            state = r_s8(actor_address + 0xB9C);
            if (state < 2)
            {
                w_u16(actor_address + 0xB4A, 136);
            }
            state = r_s8(actor_address + 0xB9C);
            if (state < 4)
            {
                sub_800CDA1C(actor_address, 4);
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
            sub_800CDA1C(actor_address, 4);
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
            if (r_u32(0x800E5FA0))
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

static uint32 sub_800D108C(uint32 actor_address)
{
    uint16 difference[3];
    uint32 direction;
    uint32 flags;
    uint32 count;

    FUNCTION_MARKER(0x800D108C, "s06a");
    subtract_short_vectors(xport_guest_ref(0x800AE178), xport_guest_ref(actor_address + 0x20), xport_host_ref(difference));
    direction = vector_direction(xport_host_ref(difference));
    w_u16(actor_address + 0xB48, direction);
    flags = r_u32(actor_address + 0xB38);
    count = r_u32(actor_address + 0xB28);
    w_u32(actor_address + 0xB38, flags | 0x02000000);
    if (count == 0)
    {
        sub_800CDA1C(actor_address, 4);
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

static uint32 sub_800D131C_s06a(uint32 actor_address)
{
    uint32 count;
    uint32 speed;

    FUNCTION_MARKER(0x800D131C, "s06a");
    count = r_u32(actor_address + 0xB28);
    if (count == 20)
    {
        sub_800CDA1C(actor_address, 5);
        speed = r_u32(0x800E5FA0) ? 132 : 244;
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

static uint32 sub_800D0910_s06a(uint32 actor_address)
{
    uint32 result, count;

    FUNCTION_MARKER(0x800D0910, "s06a");
    if (!(r_u32(actor_address + 0xB28) & 31))
    {
        w_u32(actor_address + 0xC04, 0xFFFFFFFF);
        w_u32(actor_address + 0xBF0, 0xFFFFFFFF);
        sub_800D00C0(actor_address);
    }
    result = sub_800D00C0(actor_address);
    w_u16(actor_address + 0xB48, result);
    if (result & 0x8000)
    {
        return 1;
    }
    count = r_u32(actor_address + 0xB28);
    w_u32(actor_address + 0xB28, count + 1);
    return 0;
}

void sub_800D33E8(uint32 index, uint32 value)
{
    FUNCTION_MARKER(0x800D33E8, "s06a");
    w_u32(0x800E60D0 + (index << 2), value);
}

uint32 sub_800DCAF4(uint32 actor_address)
{
    FUNCTION_MARKER(0x800DCAF4, "s06a");
    w_u32(actor_address + 0xBD0, 0x800DC750);
    w_u32(actor_address + 0xBD8, 0);
    w_u16(actor_address + 0x70, 0);
    w_u16(actor_address + 0x6C, 0);
    return 0x800DC750;
}

uint32 sub_800C8EFC(uint32 unused_argument, uint32 output_address)
{
    uint32 count, parameter_address, value;

    FUNCTION_MARKER(0x800C8EFC, "s06a");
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

uint32 sub_800C8F58(uint32 unused_argument, uint32 output_address)
{
    uint32 count, parameter_address, value;

    FUNCTION_MARKER(0x800C8F58, "s06a");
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

uint32 sub_800DAB14(uint32 unused_argument, uint32 output_address)
{
    uint32 count, parameter_address, value;

    FUNCTION_MARKER(0x800DAB14, "s06a");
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

uint32 sub_800DAB70(uint32 unused_argument, uint32 output_address)
{
    uint32 count, parameter_address, value;

    FUNCTION_MARKER(0x800DAB70, "s06a");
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

uint32 sub_800C8FB4(uint32 unused_argument, uint32 output_address)
{
    uint32 count, parameter_address, value;

    FUNCTION_MARKER(0x800C8FB4, "s06a");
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

uint32 sub_800DABCC(uint32 unused_argument, uint32 output_address)
{
    uint32 count, parameter_address, value;

    FUNCTION_MARKER(0x800DABCC, "s06a");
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

uint32 sub_800C8E58(uint32 actor_address)
{
    uint32 control_address, pointer_address, resource_address, table_address;
    uint32 selector, entry_address, points_address, output_address, copied, value;
    sint32 count;

    FUNCTION_MARKER(0x800C8E58, "s06a");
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

static uint32 sub_800C83EC(uint32 unused_argument, uint32 argument)
{
    uint32 actor_address, option_address, vector_count;

    FUNCTION_MARKER(0x800C83EC, "s06a");
    actor_address = actor_new(5, 0x68);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0, 0x800C8270, 0x800E4B0C);
    option_address = gcl_get_option('p');
    vector_count = sub_800C82B0(option_address, actor_address + 0x24);
    if ((sint32)sub_800C8308(actor_address, argument, vector_count) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800DF60C(uint32 unused_argument, uint32 argument)
{
    uint32 actor_address, option_address, vector_count;

    FUNCTION_MARKER(0x800DF60C, "s06a");
    actor_address = actor_new(5, 0x68);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0, 0x800DF43C, 0x800E5DC8);
    option_address = gcl_get_option('p');
    vector_count = sub_800DF47C(option_address, actor_address + 0x24);
    if ((sint32)sub_800DF4D4(actor_address, argument, vector_count) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800C961C(uint32 first_argument, uint32 second_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800C961C, "s06a");
    actor_address = actor_new(4, 0xC4C);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800C88BC, 0x800C8E38, 0x800E4B88);
    sub_800C915C(actor_address, first_argument, second_argument);
    return actor_address;
}

uint32 sub_800CF08C(uint32 actor_address, uint32 record_address)
{
    uint32 count, index;
    sint32 identifier;

    FUNCTION_MARKER(0x800CF08C, "s06a");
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

uint32 sub_800D4654(uint32 actor_address, uint32 record_address)
{
    uint32 count, index;
    sint32 identifier;

    FUNCTION_MARKER(0x800D4654, "s06a");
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

uint32 sub_800D547C(uint32 first_argument, uint32 second_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D547C, "s06a");
    actor_address = actor_new(4, 0x28);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D4CE8, 0x800D4D80, 0x800E58D0);
    sub_800D4FAC_s06a(actor_address, first_argument, second_argument);
    return actor_address;
}

uint32 sub_800DFCEC(uint32 argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800DFCEC, "s06a");
    actor_address = actor_new(5, 0x39C);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800DF9F4, 0x800DFAF4, 0x800E5DDC);
    if ((sint32)sub_800DFB34(actor_address, argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800E0AF4(uint32 first_argument, uint32 second_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800E0AF4, "s06a");
    actor_address = actor_new(3, 0x88);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800E0848, 0x800E09F8, 0x800E5DE8);
    if ((sint32)sub_800E0A2C(actor_address, first_argument, second_argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, second_argument);
    w_u32(actor_address + 0x24, first_argument);
    return actor_address;
}

uint32 sub_800E3C74(uint32 first_argument, uint32 second_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800E3C74, "s06a");
    actor_address = actor_new(5, 0x58);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800E383C, 0x800E3B9C, 0x800E5E48);
    if ((sint32)sub_800E3BA4(actor_address, first_argument, second_argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, second_argument);
    w_u32(actor_address + 0x24, first_argument);
    return actor_address;
}

uint32 sub_800E427C(uint32 first_argument, uint32 second_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800E427C, "s06a");
    actor_address = actor_new(5, 0x50);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800E3F38, 0x800E41F8, 0x800E5E60);
    if ((sint32)sub_800E4200(actor_address, first_argument, second_argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, second_argument);
    w_u32(actor_address + 0x24, first_argument);
    return actor_address;
}

static uint32 sub_800D5A38(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue)
{
    uint32 blend_enabled, code, u, v, width, height, right, bottom;
    uint32 page, clut, result;

    FUNCTION_MARKER(0x800D5A38, "s06a");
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

uint32 sub_800DBAAC(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue)
{
    uint32 blend_enabled, code, u, v, width, height, right, bottom;
    uint32 page, clut, result;

    FUNCTION_MARKER(0x800DBAAC, "s06a");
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

uint32 sub_800CDE58(uint32 actor_address, uint32 selector)
{
    uint32 entry_address, slot_address, index, callback;

    FUNCTION_MARKER(0x800CDE58, "s06a");
    entry_address = 0x800C5B4C + (selector << 2);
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

uint32 sub_800CDEA4(uint32 actor_address, uint32 callback)
{
    uint32 index, slot_address;

    FUNCTION_MARKER(0x800CDEA4, "s06a");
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

uint32 sub_800CFFF0(uint32 actor_address)
{
    uint32 counter, rotation, next;

    FUNCTION_MARKER(0x800CFFF0, "s06a");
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

uint32 sub_800D0080(uint32 actor_address)
{
    uint32 counter;

    FUNCTION_MARKER(0x800D0080, "s06a");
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

uint32 sub_800D15B4(uint32 actor_address)
{
    uint32 flags, counter, mode, action_flags, value;

    FUNCTION_MARKER(0x800D15B4, "s06a");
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

uint32 sub_800D1648(uint32 actor_address)
{
    uint32 flags, counter, value;

    FUNCTION_MARKER(0x800D1648, "s06a");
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

static uint32 sub_800D16B8(uint32 actor_address)
{
    uint32 flags, counter, value;

    FUNCTION_MARKER(0x800D16B8, "s06a");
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

uint32 sub_800DA658(uint32 actor_address)
{
    uint32 destination, source, first, second, third, fourth, state, flags;

    FUNCTION_MARKER(0x800DA658, "s06a");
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

static uint32 sub_800DC6A4(uint32 flags)
{
    uint32 index;

    FUNCTION_MARKER(0x800DC6A4, "s06a");
    for (index = 0; index < 13; ++index)
    {
        if (flags & (1U << index))
        {
            return index + 2;
        }
    }
    return 0xFFFFFFFF;
}

uint32 sub_800D610C(uint32 container_address, uint32 point_address, uint32 identifier)
{
    uint32 header_address, records_address, record_address, count, index, code;
    sint32 signed_count, coordinate, boundary;

    FUNCTION_MARKER(0x800D610C, "s06a");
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

uint32 sub_800D61F0(uint32 container_address, uint32 point_address)
{
    uint32 header_address, records_address, record_address, count, index, code;
    sint32 signed_count, coordinate, boundary;

    FUNCTION_MARKER(0x800D61F0, "s06a");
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

uint32 sub_800CDF64(uint32 actor_address)
{
    uint32 result, object_address, flags;

    FUNCTION_MARKER(0x800CDF64, "s06a");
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

uint32 sub_800CE46C(uint32 actor_address)
{
    uint32 value, step, flags, retain;
    sint32 mode;

    FUNCTION_MARKER(0x800CE46C, "s06a");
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
            step = r_u32(0x800E6150);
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

uint32 sub_800D4C9C(void)
{
    uint32 counter;

    FUNCTION_MARKER(0x800D4C9C, "s06a");
    if (!r_s16(0x800E610A))
    {
        return 0xFF;
    }
    if (r_u32(0x800AE1A4) != 0xFF)
    {
        return 0xFF;
    }
    counter = r_u16(0x800E6108);
    w_u16(0x800E610A, 0);
    counter += 1;
    w_u16(0x800E6108, counter);
    return counter;
}

uint32 sub_800D4EE4(void)
{
    uint32 flags, result, global_flags;

    FUNCTION_MARKER(0x800D4EE4, "s06a");
    flags = r_u32(0x800E612C);
    result = flags | 0x1000;
    if (flags & 0x1000)
    {
        return result;
    }
    w_u32(0x800E612C, result);
    global_flags = r_u32(0x800ADB44);
    w_u32(0x800E5F1C, 0);
    result = global_flags | 0x10000000;
    w_u32(0x800ADB44, result);
    return result;
}

uint32 sub_800DBEF4(uint32 actor_address, uint32 identifier)
{
    uint32 object_address, item_address, index;
    sint32 count;

    FUNCTION_MARKER(0x800DBEF4, "s06a");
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

uint32 sub_800DC308(uint32 actor_address)
{
    uint32 active;

    FUNCTION_MARKER(0x800DC308, "s06a");
    active = r_u32(actor_address + 0xBFC) & 0x1FFF;
    if (!active)
    {
        return 0;
    }
    w_u32(actor_address + 0xBD0, 0x800DC750);
    w_u32(actor_address + 0xBD8, 0);
    w_u16(actor_address + 0x70, 0);
    w_u16(actor_address + 0x6C, 0);
    return 1;
}

uint32 sub_800DAA70(uint32 actor_address)
{
    uint32 control_address, object_address, table_address, selector;
    uint32 record_address, source_address, destination_address, index;
    sint32 selector_offset, count;

    FUNCTION_MARKER(0x800DAA70, "s06a");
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

uint32 sub_800C62E0(uint32 actor_address)
{
    uint32 buffer_index, object_address, packet_address, index, color;
    sint32 count, selected;

    FUNCTION_MARKER(0x800C62E0, "s06a");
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

uint32 sub_800C6514(void)
{
    uint32 address, left_address, lane, left_word, right_word, mask;
    uint32 first_word, second_word;
    uint32 first_source, second_source;

    FUNCTION_MARKER(0x800C6514, "s06a");
    first_source = r_u32(0x800E5E88);
    second_source = r_u32(0x800E5E88);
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

uint32 sub_800CD018(uint32 actor_address, uint32 frame)
{
    uint32 result, child_address;
    sint32 action;

    FUNCTION_MARKER(0x800CD018, "s06a");
    w_u16(actor_address + 0xB90, 0);
    if (!frame)
    {
        w_u16(actor_address + 0x8E2, 0x00000013);
        action = r_s16(0x800C5ACA);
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
    action = r_s16(0x800C5AA4);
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

static uint32 sub_800CCC50(uint32 actor_address, uint32 frame)
{
    uint32 result, child_address;
    sint32 action;

    FUNCTION_MARKER(0x800CCC50, "s06a");
    w_u16(actor_address + 0xB90, 3000);
    if (!frame)
    {
        w_u16(actor_address + 0x8E2, 0x0000000B);
        action = r_s16(0x800C5ABA);
        sub_80036ED8(actor_address + 0x9C, action, 0, 4, 0x3FE);
    }
    result = r_u32(actor_address + 0xB38) & 0x00000004;
    if (result)
    {
        return result;
    }
    w_u16(actor_address + 0x8E2, 0);
    action = r_s16(0x800C5AA4);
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

uint32 sub_800CCE7C(uint32 actor_address, uint32 frame)
{
    uint32 result, child_address;
    sint32 action;

    FUNCTION_MARKER(0x800CCE7C, "s06a");
    w_u16(actor_address + 0xB90, 0);
    if (!frame)
    {
        w_u16(actor_address + 0x8E2, 0x00000016);
        action = r_s16(0x800C5AD0);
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
    action = r_s16(0x800C5AA4);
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

uint32 sub_800CCD00(uint32 actor_address, uint32 frame)
{
    uint32 result, child_address;
    sint32 action;

    FUNCTION_MARKER(0x800CCD00, "s06a");
    w_u16(actor_address + 0xB90, 3000);
    if (!frame)
    {
        w_u16(actor_address + 0x8E2, 0x0000000E);
        action = r_s16(0x800C5AC0);
        sub_80036ED8(actor_address + 0x9C, action, 0, 4, 0x3FE);
    }
    result = r_u32(actor_address + 0xB38) & 0x00002000;
    if (result)
    {
        return result;
    }
    w_u16(actor_address + 0x8E2, 0);
    action = r_s16(0x800C5AA4);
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

static uint32 sub_800E3D14_s06a(uint32 actor_address)
{
    uint32 message_id, state, result;

    FUNCTION_MARKER(0x800E3D14, "s06a");
    message_id = r_u16(actor_address + 0x24);
    state = r_u32(actor_address + 0x20);
    w_u32(0x800AE130, state);
    result = sub_800DFEF4(message_id, 2, 0x800C5EFC);
    if (result == 1)
    {
        return request_actor_destruction(actor_address);
    }
    return result;
}

uint32 sub_800C80A8(uint32 first_argument, uint32 second_argument)
{
    uint32 actor_address, saved_context, columns, rows;

    FUNCTION_MARKER(0x800C80A8, "s06a");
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
    actor_set_named(actor_address, 0x800C7CE8, 0x800C7D38, 0x800E4AE4);
    if (!sub_800C7E68(actor_address, second_argument, first_argument, columns, rows))
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800C79C4(uint32 actor_address, uint32 identifier)
{
    uint32 record_address, next_address, tag, length;

    FUNCTION_MARKER(0x800C79C4, "s06a");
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
        report_assertion(0x800E4AE4, 0x59);
    }
    return 0;
}

static uint32 sub_800C7A48(uint32 actor_address, uint32 identifier)
{
    uint32 record_address;

    FUNCTION_MARKER(0x800C7A48, "s06a");
    record_address = sub_800C79C4(actor_address, identifier);
    w_u32(actor_address + 0x38, record_address);
    w_u32(actor_address + 0x3C, record_address);
    w_u32(actor_address + 0x30, 0);
    w_u16(actor_address + 0x2A, 0xFFFF);
    return 0xFFFFFFFF;
}

uint32 sub_800C7CE8(uint32 actor_address)
{
    uint32 result;

    FUNCTION_MARKER(0x800C7CE8, "s06a");
    sub_800C7A84(actor_address);
    result = r_u32(actor_address + 0x30);
    if ((sint32)result < 0)
    {
        return result;
    }
    if (!result)
    {
        return sub_800C7B54(actor_address);
    }
    result -= 1;
    w_u32(actor_address + 0x30, result);
    return result;
}

uint32 sub_800DA7BC(uint32 actor_address, uint32 controller, uint32 output_address)
{
    uint32 primitive_address, state, code, texture_address, packets_address;

    FUNCTION_MARKER(0x800DA7BC, "s06a");
    w_u32(actor_address + 0x24, controller);
    primitive_address = sub_8001C50C(0x412, 1, 0, 0x800C5E28, 0x800C5E20);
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
    code = string_code(0x800E5BAC);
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

uint32 sub_800D631C(uint32 actor_address, uint32 first_argument, uint32 second_argument)
{
    uint32 result, count, next, value;

    FUNCTION_MARKER(0x800D631C, "s06a");
    w_u32(actor_address + 0x20, 0);
    result = sub_800D610C(first_argument, second_argument, 0xCA85);
    if (result)
    {
        w_u32(actor_address + 0x24, 60);
        return 0;
    }
    count = r_u32(actor_address + 0x24);
    if ((sint32)count <= 0)
    {
        return sub_800D610C(first_argument, second_argument, 0xDC55);
    }
    next = r_u32(actor_address + 0x24);
    value = 360 - (count << 1);
    w_u32(actor_address + 0x20, value);
    w_u32(actor_address + 0x24, next - 1);
    return 1;
}

uint32 sub_800C7A84(uint32 actor_address)
{
    uint32 message_words[2];
    uint32 result, count, message_address, opcode;

    FUNCTION_MARKER(0x800C7A84, "s06a");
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
            sub_800C7A48(actor_address, r_u16(message_address + 6));
        }
        else if (opcode == 0x0E4E)
        {
            sub_800C776C(actor_address, r_u16(message_address + 6));
            w_u32(actor_address + 0x3C, 0);
        }
        else if (opcode == 0xC927)
        {
            sub_800C776C(actor_address, 0);
            w_u32(actor_address + 0x3C, 0);
        }
        result = message_words[0] + 0x14;
        count -= 1;
        message_words[0] = result;
    } while ((sint32)count > 0);
    return result;
}

uint32 sub_800D650C(uint32 actor_address)
{
    uint32 selector, pose_address, root_address, state_address, state, resource_address;
    sint32 identifier, index;

    FUNCTION_MARKER(0x800D650C, "s06a");
    selector = sub_800D63E4(actor_address);
    if (!selector)
    {
        return 0;
    }
    if (r_s16(0x800E630A) >= 0x30)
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
    sub_800D6474();
    root_address = r_u32(0x800B7E50);
    index = r_s16(0x800E6308);
    state_address = r_u32(root_address + 0x2C);
    identifier = r_s16(root_address + 0x78);
    state = r_u32(state_address);
    resource_address = r_u32(actor_address + 0x20);
    index -= 1;
    w_u32(0x800AE130, state);
    return sub_800D5D90(pose_address, selector, identifier, index, resource_address);
}

uint32 sub_800D63E4(uint32 actor_address)
{
    uint32 root_address, link_address, resource_address, result, mode;

    FUNCTION_MARKER(0x800D63E4, "s06a");
    root_address = r_u32(0x800B7E50);
    link_address = r_u32(root_address + 0x2C);
    resource_address = r_u32(link_address + 8);
    result = sub_800D3FF8();
    if (!result)
    {
        return 0;
    }
    result = sub_800D631C(actor_address, resource_address, 0x800AE190);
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

uint32 sub_800C9E1C(sint32 first_angle, sint32 second_angle)
{
    uint32 difference;

    FUNCTION_MARKER(0x800C9E1C, "s06a");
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

uint32 sub_800D5D90(uint32 pose_address, uint32 selector, sint32 identifier, sint32 index, uint32 resource_address)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D5D90, "s06a");
    actor_address = actor_new(4, 0x54);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D59A8, 0x800D5D18, 0x800E58F8);
    w_u32(actor_address + 0x4C, index);
    if ((sint32)sub_800D5B38_s06a(actor_address, pose_address, selector, identifier) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x48, resource_address);
    return actor_address;
}

uint32 sub_800D59A8(uint32 actor_address)
{
    uint32 count, next, scaled, value, primitive_address;
    sint32 quotient;

    FUNCTION_MARKER(0x800D59A8, "s06a");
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

uint32 sub_800CA010(uint32 actor_address)
{
    uint32 control_address;

    FUNCTION_MARKER(0x800CA010, "s06a");
    control_address = actor_address + 0x904;
    sub_8002F614(control_address, 7, 5, 0, 3, 0x800C5D24);
    sub_8002ED58(control_address, actor_address + 0x20);
    return sub_8002F0C8(control_address);
}

static uint32 sub_800CE78C(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CE78C, "s06a");
    if (r_s16(actor_address + 0x8E0) < 49)
    {
        sub_800CBCD0(actor_address);
        sub_800CE56C_s06a(actor_address);
        sub_800CE414(actor_address);
        sub_800CE46C(actor_address);
        sub_800D32E8_s06a(actor_address);
        sub_800CDEDC(actor_address);
    }
    return sub_800CC918(actor_address);
}

uint32 sub_800D62E4(uint32 container_address, uint32 point_address)
{
    FUNCTION_MARKER(0x800D62E4, "s06a");
    if (r_s16(0x800E630A) <= 0)
    {
        return 0;
    }
    return sub_800D61F0(container_address, point_address);
}

static uint32 sub_800D6C4C(uint32 actor_address, uint32 parent_address, sint32 joint_index)
{
    uint32 object_address;

    FUNCTION_MARKER(0x800D6C4C, "s06a");
    object_address = actor_address + 0x28;
    /* the original diagnostic call has no effects and its result is discarded */
    preserve_result(0x800E5910);
    sub_800369B8(object_address, 0x3B88, 0x36D, 0);
    attach_character_object_joint(object_address, parent_address, joint_index);
    return 0;
}

uint32 sub_800C96A0(uint32 actor_address)
{
    uint32 record_address, flags, callback_address, object_address;

    FUNCTION_MARKER(0x800C96A0, "s06a");
    record_address = r_u32(actor_address + 0x900);
    flags = r_u16(record_address + 6);
    if (!(flags & 2))
    {
        return 0;
    }
    object_address = actor_address + 0x9C;
    if (r_s16(record_address + 0x3E) == 0x24)
    {
        callback_address = 0x800CB218;
    }
    else
    {
        callback_address = 0x800CB610;
    }
    w_u32(actor_address + 0x8EC, callback_address);
    w_u32(actor_address + 0x8F4, 0);
    w_u16(actor_address + 0x70, 0);
    w_u16(actor_address + 0x6C, 0);
    sub_800371C4(object_address, 0);
    w_u16(record_address + 6, 0);
    return 1;
}

static uint32 sub_800D6CC0(uint32 reference_value, uint32 parent_address, sint32 joint_index, uint32 mode, uint32 unused_argument, uint32 source_address, uint32 configuration)
{
    uint32 actor_address;
    uint32 address, left_address, lane, left_word, right_word, mask;
    uint32 first_word, second_word;

    FUNCTION_MARKER(0x800D6CC0, "s06a");
    (void)unused_argument;
    actor_address = actor_new(5, 0x124);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D6A58, 0x800D6C2C, 0x800E5924);
    if ((sint32)sub_800D6C4C(actor_address, parent_address, joint_index) < 0)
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

uint32 sub_800D4078(uint32 target_value, uint32 record_address)
{
    uint32 value, minimum, comparison;

    FUNCTION_MARKER(0x800D4078, "s06a");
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
    minimum = r_u32(0x800E6114);
    comparison = (sint32)value < (sint32)minimum;
    if (comparison)
    {
        w_u32(record_address + 0x14, minimum);
    }
    return sub_800D3458(0, comparison);
}

static uint32 sub_800D30C0(uint32 actor_address)
{
    sint32 state;

    FUNCTION_MARKER(0x800D30C0, "s06a");
    state = r_s16(actor_address + 0xB22);
    if (state == 8)
    {
        sub_800D29E8_s06a(actor_address);
    }
    else if (state < 9)
    {
        if (state == 7)
        {
            sub_800D26D0(actor_address);
        }
    }
    else if (state == 9)
    {
        sub_800D27E8(actor_address);
    }
    else if (state == 10)
    {
        sub_800D2B0C(actor_address);
    }
    if (r_u32(0x800E5FA0) == 1)
    {
        return 1;
    }
    return sub_800CFC98(actor_address);
}

uint32 sub_800E0CA0(uint32 actor_address)
{
    uint32 allocation_address, mode;

    FUNCTION_MARKER(0x800E0CA0, "s06a");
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
    sub_800E062C(actor_address, allocation_address + 0x10);
    return sub_800E062C(actor_address, allocation_address + 0x250);
}

uint32 sub_800E0B94(uint32 source_address, uint32 value, uint32 mode)
{
    uint32 actor_address, context_value;
    uint32 address, left_address, lane, left_word, right_word, mask;
    uint32 first_word, second_word;

    FUNCTION_MARKER(0x800E0B94, "s06a");
    actor_address = actor_new(3, 0x88);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800E0848, 0x800E09F8, 0x800E5DE8);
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

uint32 sub_800E0A2C(uint32 actor_address, uint32 unused_first, uint32 unused_second)
{
    uint32 parameter_address, value;

    FUNCTION_MARKER(0x800E0A2C, "s06a");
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
    value = sub_800DFDB4(0x72);
    w_u32(actor_address + 0x5C, value);
    value = gcl_option_integer_or(0x61, 0xC85);
    w_u32(actor_address + 0x64, value);
    w_u32(actor_address + 0x40, 0);
    w_u32(actor_address + 0x44, 0);
    w_u32(actor_address + 0x3C, 0);
    return 0;
}

static uint32 sub_800D3DDC(uint32 actor_address)
{
    uint32 counter, index, entry_address, child_address, count, sound_code;
    sint32 selected_sound, sound_value, distance, minimum_distance;

    FUNCTION_MARKER(0x800D3DDC, "s06a");
    counter = r_u32(0x800E5FA4) - 1;
    w_u32(0x800E5FA4, counter);
    if ((sint32)counter < 0)
    {
        w_u32(0x800E5FA4, 0);
    }
    counter = r_u32(0x800E5FA4);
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
    w_u32(0x800E5FA4, 0x1E);
    sound_code = sub_800D3B18_s06a(selected_sound);
    return sub_8003472C(0, sound_code);
}

static uint32 sub_800D3EC4(uint32 record_address)
{
    uint32 state, value, link_address, mode, count, limit, result;

    FUNCTION_MARKER(0x800D3EC4, "s06a");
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
        value = r_u32(0x800E6018) + 1;
        w_u32(0x800E6018, value);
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
    mode = r_u32(0x800E5FA0);
    if (!mode)
    {
        value = r_u32(0x800E60F0) & 1;
        if (!value)
        {
            return 0;
        }
        result = sub_800D386C();
        w_u32(record_address + 4, state);
        w_u32(record_address + 8, 0);
        return result;
    }
    if (mode != 1)
    {
        return mode;
    }
    limit = r_u32(0x800E601C);
    count = r_u32(0x800E6018);
    if ((sint32)count >= (sint32)(limit + 1) && limit != 0xFF)
    {
        return 0xFF;
    }
    if ((sint32)count < 0)
    {
        w_u32(0x800E6018, 0);
    }
    result = sub_800D386C();
    w_u32(record_address + 4, state);
    w_u32(record_address + 8, 0);
    (void)r_u32(0x800E601C);
    (void)r_u32(0x800E6018);
    return preserve_result(result);
}

uint32 sub_800CDCAC(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CDCAC, "s06a");
    if (r_s16(actor_address + 0xB92) != 2)
    {
        return 2;
    }
    return sub_800D69A0(0x800AE190, actor_address + 0x20, 0x8F);
}

static uint32 sub_800D3BD8(void)
{
    uint32 now, previous;

    FUNCTION_MARKER(0x800D3BD8, "s06a");
    if (r_s32(0x800E60F8) >= 6000)
    {
        return 0;
    }
    now = get_frame_clock();
    previous = r_u32(0x800E60FC);
    if ((sint32)(now - previous) < 0x29)
    {
        return 1;
    }
    if (r_s16(0x800E6102))
    {
        sub_80034898(0x800AE190, 10, 2);
    }
    now = get_frame_clock();
    w_u32(0x800E60FC, now);
    return now;
}

static uint32 sub_800D4C14(uint32 actor_address)
{
    uint32 message_words[2];
    uint32 count, message_address, code;

    FUNCTION_MARKER(0x800D4C14, "s06a");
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
            w_u16(0x800E6102, 1);
        }
        else if (code == 0xED7F)
        {
            w_u16(0x800E6102, 0);
        }
        count -= 1;
        message_address += 0x14;
    } while ((sint32)count > 0);
    return message_address;
}

uint32 sub_800E2704(uint32 object_address, uint32 record_address)
{
    uint32 light_count, result;

    FUNCTION_MARKER(0x800E2704, "s06a");
    light_count = r_u32(record_address);
    result = sub_80033DE8(object_address, record_address + 4, light_count);
    return sub_800D5620(object_address, result);
}

static uint32 sub_800C9A18(uint32 actor_address)
{
    uint32 record_address;

    FUNCTION_MARKER(0x800C9A18, "s06a");
    if (sub_800C9788() || sub_800C96A0(actor_address) || sub_800C995C_s06a(actor_address))
    {
        record_address = r_u32(actor_address + 0x900);
        w_u16(record_address, 1);
        return 1;
    }
    return 0;
}

uint32 sub_800CFA20(uint32 actor_address)
{
    uint32 vector_address, hazard_address, hazard_data, zone, mask;
    sint32 selector;

    FUNCTION_MARKER(0x800CFA20, "s06a");
    vector_address = actor_address + 0xBE0;
    selector = r_s8(actor_address + 0xBA0);
    sub_800D5E58(selector, vector_address);
    hazard_address = r_u32(actor_address + 0x4C);
    hazard_data = r_u32(hazard_address + 8);
    zone = sub_8005E6E8(hazard_data, xport_guest_ref(vector_address), 0xFFFFFFFF);
    hazard_address = r_u32(actor_address + 0x4C);
    w_u32(actor_address + 0xBF4, zone);
    mask = r_u32(hazard_address);
    w_u32(actor_address + 0xBF8, mask);
    return mask;
}

uint32 sub_800CFE9C(uint32 actor_address)
{
    uint32 value;

    FUNCTION_MARKER(0x800CFE9C, "s06a");
    w_u16(actor_address + 0xB22, 5);
    w_u16(actor_address + 0xB24, 5);
    value = sub_800D5F8C();
    w_u8(actor_address + 0xBA0, value);
    w_u32(actor_address + 0xB28, 0);
    return value;
}

uint32 sub_800D05F8(uint32 actor_address)
{
    uint32 timer, flags, mask;

    FUNCTION_MARKER(0x800D05F8, "s06a");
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

static uint32 sub_800D147C(uint32 actor_address)
{
    uint32 hazard_address, mask, bits, hazard_data, zone, prior_zone;
    sint32 distance;

    FUNCTION_MARKER(0x800D147C, "s06a");
    sub_800CF320_s06a();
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

static uint32 sub_800D1518(uint32 actor_address)
{
    uint32 flags, previous, value, frame;

    FUNCTION_MARKER(0x800D1518, "s06a");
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

static uint32 sub_800D1990(uint32 actor_address)
{
    sint32 state;
    uint32 value;

    FUNCTION_MARKER(0x800D1990, "s06a");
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
            sub_800CF5F4(actor_address);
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
    sub_800CF5F4(actor_address);
    w_u32(actor_address + 0xB28, 0);
    return 0;
}

uint32 sub_800CE36C(uint32 actor_address)
{
    uint32 hazard_address, hazard_data, position_address, predicate, result, flags;
    sint32 first_value, second_value, third_value;

    FUNCTION_MARKER(0x800CE36C, "s06a");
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
    predicate = sub_800D62E4(hazard_data, position_address);
    if (!predicate)
    {
        return 0;
    }
    first_value = r_s16(actor_address + 0xB8C);
    second_value = r_s16(actor_address + 0xB8E);
    third_value = r_s16(actor_address + 0xB90);
    result = sub_800D5F9C(hazard_data, position_address, first_value, second_value, third_value);
    if ((sint32)result < 0)
    {
        return result;
    }
    flags = r_u8(actor_address + 0xBA1) | 0x10;
    w_u8(actor_address + 0xBA1, flags);
    return flags;
}

uint32 sub_800CE7FC(uint32 actor_address)
{
    uint32 record_address, record_flags, mode, direction, angle, frame_flag, actor_flag, result;
    sint32 current, target;

    FUNCTION_MARKER(0x800CE7FC, "s06a");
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

uint32 sub_800CE414(uint32 actor_address)
{
    uint32 result;

    FUNCTION_MARKER(0x800CE414, "s06a");
    w_u8(actor_address + 0xBA1, 0);
    sub_800CDFE8();
    if (r_u32(0x800E5FA0) == 1)
    {
        return 1;
    }
    result = sub_800CDF64(actor_address);
    result = sub_800CE1A8(actor_address);
    return sub_800CE36C(actor_address);
}

uint32 sub_800D1A64(uint32 actor_address)
{
    uint32 predicate, frame, flags;

    FUNCTION_MARKER(0x800D1A64, "s06a");
    if (r_s16(actor_address + 0xB24) == 3)
    {
        predicate = sub_800D0080(actor_address);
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
        return sub_800CFD74(actor_address);
    }
    if (r_s32(actor_address + 0xB98) < 2)
    {
        return 1;
    }
    return sub_800CD6D4(actor_address);
}

static uint32 sub_800D2C90(uint32 actor_address)
{
    uint32 flags, result;

    FUNCTION_MARKER(0x800D2C90, "s06a");
    if (sub_800D0910_s06a(actor_address))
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
        sub_800CFD74(actor_address);
    }
    flags = r_u8(actor_address + 0xBA1);
    if (flags & 0x10)
    {
        result = sub_800CFE9C(actor_address);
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

void sub_800E0FC0(uint32 packet_address, sint32 packet_count)
{
    FUNCTION_MARKER(0x800E0FC0, "s06a");
    if (packet_count > 0)
    {
        do
        {
            sub_800E49CC(packet_address);
            w_u8(packet_address + 4, 0x80);
            w_u8(packet_address + 5, 0x80);
            w_u8(packet_address + 6, 0x80);
            packet_count -= 1;
            packet_address += 0x28;
        } while (packet_count > 0);
    }
}

uint32 sub_800CB16C(uint32 actor_address, sint32 state)
{
    uint32 predicate, record_address, result;

    FUNCTION_MARKER(0x800CB16C, "s06a");
    w_u16(actor_address + 0xB90, 0);
    if (state == 0)
    {
        w_u16(actor_address + 0x8E0, 0x15);
        sub_80036E78(actor_address + 0x9C, r_s16(0x800C5ACE), 0, 4);
    }
    predicate = sub_800C9A18(actor_address);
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
    w_u32(actor_address + 0x8EC, 0x800CA2D0);
    w_u32(actor_address + 0x8F4, 0);
    w_u16(actor_address + 0x70, 0);
    w_u16(actor_address + 0x6C, 0);
    return sub_800371C4(actor_address + 0x9C, 0);
}

uint32 sub_800CBD3C(uint32 actor_address, sint32 state)
{
    uint32 flags, result;
    sint32 motion;

    FUNCTION_MARKER(0x800CBD3C, "s06a");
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
                motion = r_s16(0x800C5AF8);
            }
            else
            {
                w_u16(actor_address + 0x8E0, 0x2C);
                motion = r_s16(0x800C5AFC);
            }
        }
        else if (r_s16(actor_address + 0xB5A) < 0x5A)
        {
            w_u16(actor_address + 0x8E0, 0x2B);
            motion = r_s16(0x800C5AFA);
        }
        else
        {
            w_u16(actor_address + 0x8E0, 0x2D);
            motion = r_s16(0x800C5AFE);
        }
        sub_80036E78(actor_address + 0x9C, motion, 0, 4);
    }
    result = r_s16(actor_address + 0xB6);
    if (result == 0)
    {
        return result;
    }
    w_u32(actor_address + 0x8EC, 0x800CA2D0);
    w_u32(actor_address + 0x8F4, 0);
    w_u16(actor_address + 0x70, 0);
    w_u16(actor_address + 0x6C, 0);
    return sub_800371C4(actor_address + 0x9C, 0);
}

uint32 sub_800E17D8(uint32 actor_address, uint32 owner_value, uint32 source_value, uint32 side_length, uint32 mode)
{
    uint32 square, scaled, block_address, packet_address;
    sint32 packet_count;

    FUNCTION_MARKER(0x800E17D8, "s06a");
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
    sub_800E0FC0(packet_address, packet_count);
    block_address = r_u32(actor_address + 0x48);
    packet_address = r_u32(block_address + 0x3C);
    sub_800E0FC0(packet_address, packet_count);
    return 0;
}

uint32 sub_800E18A4(uint32 owner_value, uint32 source_value, uint32 side_length, uint32 mode)
{
    uint32 actor_address, result;

    FUNCTION_MARKER(0x800E18A4, "s06a");
    actor_address = actor_new(3, 0x6C);
    if (actor_address == 0)
    {
        return actor_address;
    }
    actor_set_named(actor_address, 0x800E13AC, 0x800E17A8, 0x800E5DF4);
    result = sub_800E17D8(actor_address, owner_value, source_value, side_length, mode);
    if ((sint32)result < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x60, 1);
    result = string_code(0x800E5E00);
    w_u32(actor_address + 0x20, result);
    return actor_address;
}

uint32 sub_800CB9C4(uint32 actor_address, sint32 state)
{
    uint32 flags, predicate, record_address, result;

    FUNCTION_MARKER(0x800CB9C4, "s06a");
    flags = r_u32(actor_address + 0xB70);
    w_u16(actor_address + 0x8E6, 0);
    w_u16(actor_address + 0xB90, 0);
    w_u32(actor_address + 0xB70, flags | 8);
    if (state == 0)
    {
        w_u16(actor_address + 0x8E0, 0x20);
        sub_80036E78(actor_address + 0x9C, r_s16(0x800C5AE4), 0, 4);
    }
    predicate = sub_800C9A18(actor_address);
    if (predicate)
    {
        return predicate;
    }
    if (state == 10)
    {
        w_u32(actor_address + 0x8DC, 1);
        w_u16(actor_address + 0x8E0, 0x25);
        sub_80036E78(actor_address + 0x9C, r_s16(0x800C5AEE), 0, 4);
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
    w_u32(actor_address + 0x8EC, 0x800CBB0C);
    w_u32(actor_address + 0x8F4, 0);
    w_u16(actor_address + 0x70, 0);
    w_u16(actor_address + 0x6C, 0);
    return sub_800371C4(actor_address + 0x9C, 0);
}

static uint32 sub_800C9010(uint32 actor_address)
{
    uint32 index, value, input_address, slot;
    sint32 count, direction;

    FUNCTION_MARKER(0x800C9010, "s06a");
    for (index = 0; index < 8; index += 1)
    {
        value = r_u16(0x800C5A94 + index * 2);
        w_u32(actor_address + 0xBB0 + index * 4, value);
    }
    input_address = gcl_get_option(0x74);
    if (input_address)
    {
        count = (sint32)sub_800C8FB4(input_address, actor_address + 0xBB4);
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
    count = (sint32)sub_800C8F58(input_address, actor_address + 0xBD0);
    if (count < 5)
    {
        return 0;
    }
    preserve_result(0);
    return 0xFFFFFFFF;
}

static uint32 sub_800CFB58(uint32 actor_address)
{
    uint32 substate;

    FUNCTION_MARKER(0x800CFB58, "s06a");
    if (r_u8(actor_address + 0xB7C) == 0xFF)
    {
        sub_800CF84C(actor_address);
        w_u16(actor_address + 0xB20, 1);
        if (r_u32(0x800E5FC8) == 1)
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

uint32 sub_800CFED8(uint32 actor_address)
{
    uint32 hazard_address, hazard_data, zone, prior_zone;
    sint32 distance;

    FUNCTION_MARKER(0x800CFED8, "s06a");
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

static uint32 sub_800CA86C_s06a(uint32 actor_address, sint32 state)
{
    uint32 record_address, record_flags, value, predicate, angle, height;

    FUNCTION_MARKER(0x800CA86C, "s06a");
    record_address = r_u32(actor_address + 0x900);
    record_flags = r_u16(record_address);
    value = r_u32(0x800E5F7C);
    w_u16(record_address, record_flags | 0x9F);
    w_u16(actor_address + 0xB90, value);
    if (state == 0)
    {
        w_u16(actor_address + 0x8E0, 0xD);
        sub_80036E78(actor_address + 0x9C, r_s16(0x800C5ABE), 0, 4);
    }
    predicate = sub_800C9A18(actor_address);
    if (predicate)
    {
        return predicate;
    }
    if (!(r_u32(actor_address + 0xB38) & 0x2000000))
    {
        w_u32(actor_address + 0x8EC, 0x800CA2D0);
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

uint32 sub_800CFAB8(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CFAB8, "s06a");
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

uint32 sub_800CCB6C(uint32 actor_address, sint32 state)
{
    uint32 result, resource_address;

    FUNCTION_MARKER(0x800CCB6C, "s06a");
    if (state == 0)
    {
        w_u16(actor_address + 0x8E2, 10);
        sub_80036ED8(actor_address + 0x9C, r_s16(0x800C5AB8), 0, 4, 0x3FE);
    }
    if (!(r_u32(actor_address + 0xB38) & 2))
    {
        w_u16(actor_address + 0x8E2, 0);
        result = sub_80036ED8(actor_address + 0x9C, r_s16(0x800C5AA4), 0, 4, 0);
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

static uint32 sub_800D2E74(uint32 actor_address)
{
    sint32 substate;
    uint32 flags;

    FUNCTION_MARKER(0x800D2E74, "s06a");
    substate = r_s16(actor_address + 0xB24);
    if (substate == 0x20)
    {
        sub_800CDC98(actor_address);
    }
    else if (substate == 0x21)
    {
        sub_800D1904(actor_address);
    }
    else if (substate == 0x22)
    {
        sub_800D1990(actor_address);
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
        return sub_800CFD74(actor_address);
    }
    if (flags & 0x10)
    {
        return sub_800CFE9C(actor_address);
    }
    if (flags & 4)
    {
        return sub_800CD890(actor_address);
    }
    return 0;
}

uint32 sub_800CABD0(uint32 actor_address, sint32 state)
{
    uint32 record_address, record_flags, value, flags, callback_address, reset_motion, angle, height;
    sint32 motion;

    FUNCTION_MARKER(0x800CABD0, "s06a");
    record_address = r_u32(actor_address + 0x900);
    record_flags = r_u16(record_address);
    value = r_u32(0x800E5F7C);
    w_u16(record_address, record_flags | 0x9F);
    flags = r_u32(actor_address + 0xB38);
    w_u16(actor_address + 0xB90, value);
    if (state == 0)
    {
        if (flags & 0x10000)
        {
            w_u16(actor_address + 0x8E0, 3);
            motion = r_s16(0x800C5AAA);
        }
        else
        {
            w_u16(actor_address + 0x8E0, 5);
            motion = r_s16(0x800C5AAE);
        }
        sub_80036E78(actor_address + 0x9C, motion, 0, 4);
        sub_800371C4(actor_address + 0x9C, actor_address + 0x724);
    }
    sub_800C9E70(actor_address);
    if (sub_800C9A18(actor_address))
    {
        return 0x30000;
    }
    reset_motion = 0;
    if (!(flags & 0x30000))
    {
        callback_address = 0x800CA2D0;
        reset_motion = 1;
    }
    else if (flags & 0x40000)
    {
        callback_address = 0x800CAD60;
    }
    else if (flags & 0x80000)
    {
        callback_address = 0x800CAE2C;
    }
    else if (flags & 0x100000)
    {
        callback_address = 0x800CAE34;
        reset_motion = 1;
    }
    else if (flags & 0x200000)
    {
        callback_address = 0x800CB084;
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

uint32 sub_800C90EC(uint32 actor_address)
{
    uint32 input_address;
    sint32 count;

    FUNCTION_MARKER(0x800C90EC, "s06a");
    w_u8(actor_address + 0xC34, 0);
    input_address = gcl_get_option(0x6A);
    if (input_address == 0)
    {
        return 0;
    }
    count = (sint32)sub_800C8EFC(input_address, actor_address + 0xC35);
    if (count >= 8)
    {
        preserve_result(0);
        return 0xFFFFFFFF;
    }
    w_u8(actor_address + 0xC34, count);
    return 0;
}

uint32 sub_800CA78C(uint32 actor_address, sint32 state)
{
    uint32 record_address, record_flags, value, predicate, angle, height;

    FUNCTION_MARKER(0x800CA78C, "s06a");
    record_address = r_u32(actor_address + 0x900);
    record_flags = r_u16(record_address);
    value = r_u32(0x800E5F7C);
    w_u16(record_address, record_flags | 0x9F);
    w_u16(actor_address + 0xB90, value);
    if (state == 0)
    {
        w_u16(actor_address + 0x8E0, 0x10);
        sub_80036E78(actor_address + 0x9C, r_s16(0x800C5AC4), 0, 4);
    }
    predicate = sub_800C9A18(actor_address);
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
    w_u32(actor_address + 0x8EC, 0x800CA2D0);
    w_u32(actor_address + 0x8F4, 0);
    w_u16(actor_address + 0x70, 0);
    w_u16(actor_address + 0x6C, 0);
    return sub_800371C4(actor_address + 0x9C, 0);
}

uint32 sub_800CFBFC(uint32 actor_address)
{
    uint32 sentinel, substate;

    FUNCTION_MARKER(0x800CFBFC, "s06a");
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

static uint32 sub_800CAD60(uint32 actor_address, sint32 state)
{
    uint32 record_address, record_flags, value, angle, predicate;

    FUNCTION_MARKER(0x800CAD60, "s06a");
    record_address = r_u32(actor_address + 0x900);
    record_flags = r_u16(record_address);
    value = r_u32(0x800E5F7C);
    w_u16(record_address, record_flags | 0x9F);
    w_u16(actor_address + 0xB90, value);
    if (state == 0)
    {
        w_u16(actor_address + 0x8E0, 4);
        sub_80036E78(actor_address + 0x9C, r_s16(0x800C5AAC), 0, 0);
        sub_800CDE58(actor_address, 3);
        sub_800371C4(actor_address + 0x9C, actor_address + 0x724);
    }
    sub_800C9E70(actor_address);
    angle = r_u32(actor_address + 0xC28);
    w_u16(actor_address + 0x6E, angle);
    predicate = sub_800C9A18(actor_address);
    if (predicate)
    {
        return predicate;
    }
    w_u32(actor_address + 0x8EC, 0x800CABD0);
    w_u32(actor_address + 0x8F4, 0);
    w_u16(actor_address + 0x70, 0);
    w_u16(actor_address + 0x6C, 0);
    w_u16(actor_address + 0x64, 0);
    w_u16(actor_address + 0x68, 0);
    return 0x800CABD0;
}

uint32 sub_800CFD74(uint32 actor_address)
{
    sint32 mode;
    uint32 flags, result;

    FUNCTION_MARKER(0x800CFD74, "s06a");
    mode = r_s32(0x800AE1A4);
    if (mode == 5)
    {
        w_u16(actor_address + 0xB22, 1);
        result = 8;
        w_u16(actor_address + 0xB24, result);
    }
    else if (mode == 200)
    {
        sub_800CF3A8(actor_address);
        sub_800D34DC();
        flags = r_u32(actor_address + 0xB70);
        w_u16(actor_address + 0xB22, 1);
        result = (flags & 0x10) ? 0xF : 6;
        w_u16(actor_address + 0xB24, result);
    }
    else if (mode == 0xFF)
    {
        sub_800CF3A8(actor_address);
        sub_800D34DC();
        w_u16(actor_address + 0xB22, 7);
        result = 0x10;
        w_u16(actor_address + 0xB24, result);
    }
    else
    {
        sub_800CF3A8(actor_address);
        flags = r_u32(actor_address + 0xB70);
        w_u16(actor_address + 0xB22, 1);
        result = (flags & 0x10) ? 0xE : 5;
        w_u16(actor_address + 0xB24, result);
        w_u8(actor_address + 0xB9C, 0);
    }
    w_u32(actor_address + 0xB28, 0);
    return result;
}

uint32 sub_800C8758(uint32 actor_address)
{
    uint32 object_address, selection_address, previous_state, flags, output_address, hazard_address, mask, visible;

    FUNCTION_MARKER(0x800C8758, "s06a");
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

static uint32 sub_800D02DC_s06a(uint32 actor_address)
{
    uint32 resource_address, data_address, table_address, descriptor_address, selector;
    uint32 source_address, source_tail, destination_address, index, value, zone;
    uint32 address, left_address, lane, left_word, right_word, mask, first_word, second_word;
    sint32 count, limit;

    FUNCTION_MARKER(0x800D02DC, "s06a");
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

uint32 sub_800CFC98(uint32 actor_address)
{
    uint32 result, sentinel, hazard_address, hazard_data, predicate, can_move;

    FUNCTION_MARKER(0x800CFC98, "s06a");
    w_u32(0x800E5FC8, 0);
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

uint32 sub_800D26D0(uint32 actor_address)
{
    sint32 substate;
    uint32 predicate, selection;

    FUNCTION_MARKER(0x800D26D0, "s06a");
    substate = r_s16(actor_address + 0xB24);
    if (substate == 0xE)
    {
        predicate = sub_800D068C(actor_address);
        if (predicate == 0)
        {
            return predicate;
        }
        sub_800CD760(actor_address);
        selection = r_u32(0x800E5FA0) ? 0xF6 : 0xF0;
        w_u16(actor_address + 0xB4A, selection);
        w_u32(actor_address + 0xB98, 0xFF);
        return sub_800D3478();
    }
    if (substate == 0x10)
    {
        predicate = sub_800D0724(actor_address);
        if (predicate == 0)
        {
            return predicate;
        }
        if (r_s16(0x800E6108) < 2)
        {
            sub_800CFBFC(actor_address);
        }
        else
        {
            sub_800D3478();
            sub_800CFB58(actor_address);
        }
        w_u32(actor_address + 0xB98, 0xFF);
        return 0xFF;
    }
    if (substate == 0x11)
    {
        sub_800D3478();
        sub_800CFAB8(actor_address);
        w_u16(actor_address + 0xB4A, 0xF6);
        w_u32(actor_address + 0xB98, 0xFF);
        return 0xFF;
    }
    return substate < 0x11 ? 0xE : 0x11;
}
