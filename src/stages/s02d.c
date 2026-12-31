#include "s02d.h"
#include "../batch.h"
#include <stdlib.h>
#include <string.h>

uint32 sub_800DE7F0(uint32 option)
{
    FUNCTION_MARKER(0x800DE7F0, "s02d");
    return gcl_option_integer_or(option & 0xFF, 0);
}

uint32 sub_800DE814(uint32 option, uint32 default_value)
{
    uint32 parameter_address;

    FUNCTION_MARKER(0x800DE814, "s02d");
    parameter_address = gcl_get_option(option & 0xFF);
    if (parameter_address)
        return gcl_parameter_to_int(parameter_address) & 0xFFFF;
    return default_value & 0xFFFF;
}

uint32 sub_800DE85C(uint32 option)
{
    FUNCTION_MARKER(0x800DE85C, "s02d");
    return sub_800DE814(option & 0xFF, 0) & 0xFFFF;
}

uint32 sub_800DE880(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address)
{
    uint32 parameter_address;

    FUNCTION_MARKER(0x800DE880, "s02d");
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

uint32 sub_800DE900(uint32 option, uint32 vector_address)
{
    FUNCTION_MARKER(0x800DE900, "s02d");
    return sub_800DE880(option & 0xFF, 0, 0, 0, vector_address);
}

uint32 sub_800D6308(void)
{
    FUNCTION_MARKER(0x800D6308, "s02d");
    return r_u32(0x800E6440);
}

uint32 sub_800DE930(uint32 message_id, uint32 candidate_count, uint32 codes_address)
{
    uint32 message_storage;
    uint32 message_address;
    uint32 remaining;
    uint32 code;
    uint32 index;
    uint32 result;

    FUNCTION_MARKER(0x800DE930, "s02d");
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
                w_u32(0x800E65D0, r_u16(message_address + 6));
            }
        }
        --remaining;
        message_address += 20;
    }
    return result;
}

uint32 sub_800DE9E0(void)
{
    FUNCTION_MARKER(0x800DE9E0, "s02d");
    return r_u32(0x800E65D0);
}

uint32 sub_800DEA20(uint32 destination_address, XportMemoryRef matrix, XportMemoryRef first_input, XportMemoryRef second_input)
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

    FUNCTION_MARKER(0x800DEA20, "s02d");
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

uint32 sub_800DECE0(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result)
{
    uint32 entry_address;
    uint32 index;
    uint32 resource_address;
    uint32 result;

    FUNCTION_MARKER(0x800DECE0, "s02d");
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

sint32 sub_800E367C(uint32 actor_address, uint32 flags, uint32 duration)
{
    uint32 packets_address;
    uint32 draw_mode;
    uint32 first_word;
    uint32 second_word;
    uint32 third_word;
    uint32 fourth_word;
    uint32 brightness;

    FUNCTION_MARKER(0x800E367C, "s02d");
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

uint32 sub_800E33F0(uint32 actor_address)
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

    FUNCTION_MARKER(0x800E33F0, "s02d");
    if (r_u32(0x800AE0A8) == 0)
    {
        message = sub_800DE930(r_u16(actor_address + 0x20), 2, 0x800C5E68);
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

uint32 sub_800E37A8(uint32 flags, uint32 duration)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800E37A8, "s02d");
    actor_address = actor_new(3, 60);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E33F0, 0x800E364C, 0x800E60DC);
    if (sub_800E367C(actor_address, flags, duration) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, 0x62FE);
    return actor_address;
}

uint32 sub_800E3848(uint32 message_id)
{
    uint32 actor_address;
    uint32 flags;
    uint32 duration;

    FUNCTION_MARKER(0x800E3848, "s02d");
    actor_address = actor_new(3, 60);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E33F0, 0x800E364C, 0x800E60DC);
    flags = sub_800DE7F0(109);
    duration = sub_800DE7F0(115);
    if (sub_800E367C(actor_address, flags, duration) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, message_id);
    return actor_address;
}

uint32 sub_800D71D4(uint32 unused_parameter, uint32 vector_address)
{
    uint32 count;
    uint32 parameter_address;

    FUNCTION_MARKER(0x800D71D4, "s02d");
    count = 0;
    while ((parameter_address = gcl_next_parameter()) != 0)
    {
        gcl_parameter_to_vector(parameter_address, vector_address);
        vector_address += 8;
        ++count;
    }
    return count;
}

uint32 sub_800DACE4(uint32 unused_parameter, uint32 vector_address)
{
    uint32 count;
    uint32 parameter_address;

    FUNCTION_MARKER(0x800DACE4, "s02d");
    count = 0;
    while ((parameter_address = gcl_next_parameter()) != 0)
    {
        gcl_parameter_to_vector(parameter_address, vector_address);
        vector_address += 8;
        ++count;
    }
    return count;
}

uint32 sub_800D37D4(uint32 value, uint32 incoming_result)
{
    FUNCTION_MARKER(0x800D37D4, "s02d");
    w_u32(0x800E63D4, value);
    return incoming_result;
}

uint32 sub_800DAC40(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800DAC40, "s02d");
    actor_address = actor_new(5, 0x2C);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800DA9D4, 0x800DAA70, 0x800E5FAC);
    if ((sint32)sub_800DAB38(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D9CEC(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D9CEC, "s02d");
    actor_address = actor_new(4, 0xBC);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800D9880, 0x800D9AB8, 0x800E5F18);
    if ((sint32)sub_800D9B60(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800DD298(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800DD298, "s02d");
    actor_address = actor_new(5, 0x14C);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800DD088, 0x800DD13C, 0x800E601C);
    if ((sint32)sub_800DD17C(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800DD17C(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 value, primitive_address, hash, texture, first_packet, second_packet;
    uint32 a, b, c, d;

    FUNCTION_MARKER(0x800DD17C, "s02d");
    value = r_u32(0x800AE130);
    w_u32(actor_address + 0x20, value);
    sub_800DCE10(actor_address + 0x28, 8, context);
    primitive_address = graphics_new_primitive(0x12, 8, 0, actor_address + 0x28, 0);
    if (primitive_address != 0)
    {
        graphics_queue_primitive(primitive_address);
        value = r_u32(0x800AE130);
        w_u16(primitive_address + 0x28, value);
    }
    w_u32(actor_address + 0x24, primitive_address);
    if (primitive_address == 0)
        return 0xFFFFFFFF;
    hash = string_code(0x800E6014);
    texture = find_texture(hash);
    if (texture == 0)
        return 0xFFFFFFFF;
    first_packet = r_u32(primitive_address + 0x40);
    second_packet = r_u32(primitive_address + 0x44);
    sub_800DD404(first_packet, second_packet, 8, texture, texture);
    a = r_u32(argument);
    b = r_u32(argument + 4);
    c = r_u32(argument + 8);
    d = r_u32(argument + 0xC);
    w_u32(actor_address + 0x128, a);
    w_u32(actor_address + 0x12C, b);
    w_u32(actor_address + 0x130, c);
    w_u32(actor_address + 0x134, d);
    a = r_u32(argument + 0x10);
    b = r_u32(argument + 0x14);
    c = r_u32(argument + 0x18);
    d = r_u32(argument + 0x1C);
    w_u32(actor_address + 0x138, a);
    w_u32(actor_address + 0x13C, b);
    w_u32(actor_address + 0x140, c);
    w_u32(actor_address + 0x144, d);
    w_u32(actor_address + 0x148, 0x40);
    return 0;
}

uint32 sub_800DB75C(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800DB75C, "s02d");
    actor_address = actor_new(4, 0xC8);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800DB15C, 0x800DB4C8, 0x800E5FD8);
    if ((sint32)sub_800DB64C(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800DB64C(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 parameter, first, second, result;

    FUNCTION_MARKER(0x800DB64C, "s02d");
    w_u32(actor_address + 0xC4, 0);
    w_u32(actor_address + 0x24, argument);
    w_u32(actor_address + 0x20, context);
    w_u32(0x800AE130, context);
    parameter = gcl_get_option(0x62);
    if (parameter != 0)
    {
        w_u32(actor_address + 0xB0, 1);
        sub_800DACE4(parameter, actor_address + 0xB4);
    }
    else
        w_u32(actor_address + 0xB0, 0);
    parameter = gcl_get_option(0x72);
    if (parameter != 0)
        result = gcl_parameter_to_int(parameter);
    else
        result = 0;
    w_u32(actor_address + 0xAC, result);
    parameter = gcl_get_option(0x73);
    if (parameter != 0)
        sub_800DACE4(parameter, actor_address + 0x78);
    else
    {
        /* retain the paired word loads and stores */
        (void)r_u32(0x800ADAF4);
        first = r_u32(0x800ADAF4);
        (void)r_u32(0x800ADAF8);
        second = r_u32(0x800ADAF8);
        w_u32(actor_address + 0x78, first);
        w_u32(actor_address + 0x78, first);
        w_u32(actor_address + 0x7C, second);
        w_u32(actor_address + 0x7C, second);
    }
    result = sub_800DB530(actor_address);
    if ((sint32)result < 0)
        return 0xFFFFFFFF;
    w_u32(actor_address + 0xA8, 0);
    w_u32(actor_address + 0xA4, 0);
    w_u32(actor_address + 0x8C, 0);
    w_u32(actor_address + 0x88, 0);
    w_u32(actor_address + 0x84, 0);
    w_u32(actor_address + 0x80, 0);
    return 0;
}

uint32 sub_800DB530(uint32 actor_address)
{
    uint32 hash, texture, index, primitive, value, packet, result;

    FUNCTION_MARKER(0x800DB530, "s02d");
    hash = string_code(0x800E5FD0);
    texture = find_texture(hash);
    if (texture == 0)
        return 0xFFFFFFFF;
    index = 0;
    do
    {
        primitive = graphics_new_primitive(0x412, 1, 0, actor_address + 0x58 + index * 8, actor_address + 0x38 + index * 8);
        if (primitive != 0)
        {
            graphics_queue_primitive(primitive);
            value = r_u32(0x800AE130);
            w_u16(primitive + 0x28, value);
        }
        w_u32(actor_address + 0x28 + index * 4, primitive);
        if (primitive == 0)
        {
            if (index != 0)
                sub_800D88B0(actor_address, index, primitive);
            return 0xFFFFFFFF;
        }
        ++index;
        packet = r_u32(primitive + 0x40);
        w_u16(primitive + 0x2E, 0x64);
        result = sub_800D816C(packet, 1, texture, 0x64);
        packet = r_u32(primitive + 0x44);
        sub_800D816C(packet, 1, texture, result);
    } while (index < 4);
    return 0;
}

uint32 sub_800E4980(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800E4980, "s02d");
    actor_address = actor_new(5, 0x34);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E4784, 0x800E47FC, 0x800E610C);
    if ((sint32)sub_800E48B0(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800E4700(uint32 actor_address)
{
    uint32 parameter, value;

    FUNCTION_MARKER(0x800E4700, "s02d");
    parameter = gcl_get_option(0x63);
    if (parameter == 0)
        return 0xFFFFFFFF;
    parameter = gcl_next_parameter();
    gcl_parameter_to_vector(parameter, actor_address + 0x20);
    parameter = gcl_next_parameter();
    gcl_parameter_to_vector(parameter, actor_address + 0x28);
    value = gcl_option_integer_or(0x61, 0x140);
    w_u32(actor_address + 0x30, value);
    value = sub_800DE7F0(0x6D);
    w_u32(actor_address + 0x34, value);
    return 0;
}

uint32 sub_800E48B0(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 value, child;

    FUNCTION_MARKER(0x800E48B0, "s02d");
    (void)context;
    w_u32(actor_address + 0x20, argument);
    w_u32(actor_address + 0x28, 1);
    value = sub_800DE7F0(0x74);
    w_u32(actor_address + 0x2C, value);
    value = sub_800DE7F0(0x65);
    w_u32(actor_address + 0x30, value);
    child = actor_new(2, 0x40);
    w_u32(actor_address + 0x24, child);
    if (child == 0)
        return 0xFFFFFFFF;
    actor_set_named(child, 0x800E45FC, 0x800E46F0, 0x800E610C);
    sub_800E4700(child);
    w_u32(child + 0x38, actor_address + 0x2C);
    w_u32(child + 0x3C, actor_address + 0x28);
    w_u32(actor_address + 0x28, 0);
    return 0;
}

uint32 sub_800E47FC(uint32 actor_address)
{
    uint32 owned, child, flags, state, holder, object_address, value, result;

    FUNCTION_MARKER(0x800E47FC, "s02d");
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

uint32 sub_800E4784(uint32 actor_address)
{
    uint32 message_id, selection, result, procedure;

    FUNCTION_MARKER(0x800E4784, "s02d");
    message_id = r_u16(actor_address + 0x20);
    selection = sub_800DE930(message_id, 1, 0x800C5E6C);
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

uint32 sub_800E2D6C(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800E2D6C, "s02d");
    actor_address = actor_new(5, 0x1C8);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E267C, 0x800E2974, 0x800E60D0);
    if ((sint32)sub_800E2A1C(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800E2974(uint32 actor_address, uint32 incoming_result)
{
    uint32 result;

    FUNCTION_MARKER(0x800E2974, "s02d");
    sub_800E2AA0(actor_address, incoming_result);
    result = sub_800E28F8(actor_address);
    sub_8002ECBC(r_u32(actor_address + 0x178), result);
    return sub_800E0E00(r_u32(actor_address + 0x28));
}

uint32 sub_800E3170(uint32 object_address, uint32 resource, uint32 flags)
{
    uint32 context, map, object;

    FUNCTION_MARKER(0x800E3170, "s02d");
    function_80016768(object_address, 0xE4);
    context = r_u32(0x800AE130);
    w_u32(object_address + 4, flags);
    w_u16(object_address + 0xC, context);
    map = sub_80033364(context);
    object = sub_800E3274(resource, r_u32(map + 0xC));
    w_u32(object_address, object);
    return object;
}

uint32 sub_800E2A1C(uint32 actor_address, uint32 argument, uint32 context)
{
    MATRIX matrix;
    uint16 first_point[4], second_point[4];
    uint32 map, value, parameter, hash, object, bounds, first, second, index, flag;
    sint32 half;

    FUNCTION_MARKER(0x800E2A1C, "s02d");
    w_u32(0x800AE130, context);
    w_u32(actor_address + 0x20, context);
    w_u32(actor_address + 0x24, argument);
    w_u32(actor_address + 0x198, 0);
    map = sub_80033364(context);
    value = r_u32(map + 8);
    w_u32(actor_address + 0x10C, value);
    sub_800DE900(0x70, actor_address + 0x160);
    sub_800DE900(0x64, actor_address + 0x170);
    value = sub_800DE7F0(0x61);
    w_u32(actor_address + 0x1AC, value);
    value = sub_800DE7F0(0x72);
    w_u32(actor_address + 0x1A0, value);
    value = gcl_option_integer_or(0x73, 20);
    w_u32(actor_address + 0x194, value);
    value = sub_800DE7F0(0x68);
    w_u32(actor_address + 0x190, value);
    value = sub_800DE7F0(0x6F);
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
    hash = sub_800DE85C(0x6D) & 0xFFFF;
    if (hash == 0)
        return 0xFFFFFFFF;
    sub_800E3170(actor_address + 0x28, hash, 0x57);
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
    sub_800DEA20(actor_address + 0x140, xport_host_ref(&matrix), xport_host_ref(first_point), xport_host_ref(second_point));
    value = r_u16(bounds + 0x30);
    second_point[2] = (uint16)value;
    first_point[2] = (uint16)value;
    sub_800DEA20(actor_address + 0x150, xport_host_ref(&matrix), xport_host_ref(first_point), xport_host_ref(second_point));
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
    sub_800E29BC(actor_address);
    object = r_u32(actor_address + 0x28);
    value = r_u32(actor_address + 0x1A0);
    w_u16(object + 0x98, value);
    return 0;
}

uint32 sub_800E305C(uint32 actor_address)
{
    uint32 position[2];
    uint16 delta[4];
    uint32 first, second, shift, value, result;

    FUNCTION_MARKER(0x800E305C, "s02d");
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

uint32 sub_800E267C(uint32 actor_address)
{
    uint32 message, context, state, flag, value, result, target, step, timer;
    uint32 automatic_closed, reached, in_progress, procedure, span, offset;
    sint32 half;

    FUNCTION_MARKER(0x800E267C, "s02d");
    automatic_closed = 0;
    reached = 0;
    in_progress = 0;
    value = r_u16(actor_address + 0x24);
    context = r_u32(actor_address + 0x20);
    w_u32(0x800AE130, context);
    message = sub_800DE930(value, 2, 0x800C5E64);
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
    sub_800E305C(actor_address);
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

uint32 sub_800E29BC(uint32 actor_address)
{
    uint32 target_address;

    FUNCTION_MARKER(0x800E29BC, "s02d");
    target_address = sub_8002EBF4();
    w_u32(actor_address + 0x178, target_address);
    if (!target_address)
        report_assertion(0x800E60D0, 253);
    return sub_8002F564(target_address, 8, 0, actor_address + 0x17C);
}

uint32 sub_800E31D8(uint32 resource, uint32 model_context, uint32 flags)
{
    uint32 key, resource_address, object_address;

    FUNCTION_MARKER(0x800E31D8, "s02d");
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

uint32 sub_800E3274(uint32 resource, uint32 model_context)
{
    FUNCTION_MARKER(0x800E3274, "s02d");
    return sub_800E31D8(resource, model_context, 0x57);
}

uint32 sub_800DA46C(uint32 actor_address)
{
    FUNCTION_MARKER(0x800DA46C, "s02d");
    return sub_800CB064(actor_address);
}

uint32 sub_800C91B4(uint32 actor_address, uint32 incoming_result)
{
    FUNCTION_MARKER(0x800C91B4, "s02d");
    return sub_800C6B5C(actor_address, incoming_result);
}

uint32 sub_800C8804(uint32 actor_address)
{
    uint32 count_word, message_address, code, pointer, offset, result;
    sint32 remaining;
    sint16 position[3];

    FUNCTION_MARKER(0x800C8804, "s02d");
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
            if (r_u32(0x800E6314 + offset) == 2)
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

uint32 sub_800C8A24(uint32 actor_address)
{
    FUNCTION_MARKER(0x800C8A24, "s02d");
    sub_800C8804(actor_address);
    return sub_800C63C4(actor_address);
}

uint32 sub_800D6C7C(uint32 actor_address, uint32 color)
{
    uint32 primitive_address;

    FUNCTION_MARKER(0x800D6C7C, "s02d");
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

uint32 sub_800D6D1C(uint32 first_address, uint32 second_address, uint32 color)
{
    uint32 actor_address, status;

    FUNCTION_MARKER(0x800D6D1C, "s02d");
    actor_address = actor_new(5, 0xA8);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D6C08, 0x800D6C3C, 0x800E5CFC);
    status = sub_800D6C7C(actor_address, color);
    if ((sint32)status < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    sub_800D436C(first_address, second_address, actor_address + 0x24);
    w_u32(actor_address + 0xA4, 8);
    return actor_address;
}

uint32 sub_800D5A24(uint32 actor_address)
{
    uint32 remaining, destination_address, source_address, offset;
    uint32 first, second, third, fourth;

    FUNCTION_MARKER(0x800D5A24, "s02d");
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

uint32 sub_800D5AF4(uint32 actor_address)
{
    uint32 output_address = actor_address + 0x30;
    uint32 alignment = output_address & 3;
    uint32 right = alignment << 3;
    uint32 left = (0 - right) & 31;
    uint32 left_mask = (1U << (((alignment + 3) & 3) + 1)) - 1;
    uint32 right_mask = (15U << alignment) & 15;
    uint32 first, second, primitive_address, texture_address, code;

    FUNCTION_MARKER(0x800D5AF4, "s02d");
    /* retain both physical reads of each aligned parameter word */
    r_masked_u32(0x800E5CD4, 15);
    first = r_masked_u32(0x800E5CD4, 15);
    r_masked_u32(0x800E5CD8, 15);
    second = r_masked_u32(0x800E5CD8, 15);
    w_masked_u32((output_address + 3) & 0xFFFFFFFC, first >> left, left_mask);
    w_masked_u32(output_address & 0xFFFFFFFC, first << right, right_mask);
    w_masked_u32((output_address + 7) & 0xFFFFFFFC, second >> left, left_mask);
    w_masked_u32((output_address + 4) & 0xFFFFFFFC, second << right, right_mask);
    primitive_address = sub_8001C50C(0x412, 1, 0, 0x800C5D7C, output_address);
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
    code = string_code(0x800E5CDC);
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

uint32 sub_800D5C08(uint32 packets_address, uint32 position_address, uint32 unused_texture_name_address, uint32 y_offset)
{
    uint32 actor_address, output_address, first, second, low, status, y;
    uint32 source_alignment = position_address & 3;
    uint32 source_right = source_alignment << 3;
    uint32 source_left = (0 - source_right) & 31;
    uint32 source_left_mask = (1U << (((source_alignment + 3) & 3) + 1)) - 1;
    uint32 source_right_mask = (15U << source_alignment) & 15;
    uint32 output_alignment, output_right, output_left, output_left_mask, output_right_mask;

    FUNCTION_MARKER(0x800D5C08, "s02d");
    (void)unused_texture_name_address;
    actor_address = actor_new(5, 0x40);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D5A24, 0x800D5AB4, 0x800E5CE4);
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
    status = sub_800D5AF4(actor_address);
    if ((sint32)status < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D395C(uint32 vector_address, uint32 flags)
{
    uint32 x, y, z, previous_flags, timer;

    FUNCTION_MARKER(0x800D395C, "s02d");
    x = r_u16(vector_address);
    w_u16(0x800E61E8, x);
    previous_flags = r_u32(0x800E61E0);
    y = r_u16(vector_address + 2);
    w_u16(0x800E61EA, y);
    z = r_u16(vector_address + 4);
    timer = r_u32(0x800E6150);
    w_u32(0x800E61E0, previous_flags | 1 | flags);
    w_u16(0x800E61EC, z);
    if (!timer)
    {
        w_u32(0x800E6150, 32);
    }
    return 32;
}

uint32 sub_800D39B8(void)
{
    uint32 remaining;

    FUNCTION_MARKER(0x800D39B8, "s02d");
    remaining = r_u32(0x800E6418);
    if (remaining != 0 && !(remaining & 0x80000000))
    {
        sub_8005F5F0(0x800C5D54, 1);
        sub_8005F5F0(0x800C5D58, 2);
        remaining = r_u32(0x800E6418) - 1;
        w_u32(0x800E6418, remaining);
    }
    else
    {
        w_u32(0x800E6418, 0);
    }
    return remaining;
}

uint32 sub_800D3A84(void)
{
    uint32 count, index, entry_address;

    FUNCTION_MARKER(0x800D3A84, "s02d");
    count = r_u32(0x800E6250);
    if (!count || (count & 0x80000000))
    {
        return count;
    }
    index = 0;
    entry_address = 0x800E6390;
    do
    {
        w_u32(entry_address, 255);
        count = r_u32(0x800E6250);
        ++index;
        entry_address += 4;
    } while ((index ^ 0x80000000) < (count ^ 0x80000000));
    return 0;
}

static uint32 sub_800D377C(uint32 value)
{
    uint32 count, index, entry_address, entry;

    FUNCTION_MARKER(0x800D377C, "s02d");
    count = r_u32(0x800E6250);
    if (!count || (count & 0x80000000))
    {
        return 0;
    }
    index = 0;
    entry_address = 0x800E6390;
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

static uint32 sub_800D3A24(void)
{
    uint32 remaining;

    FUNCTION_MARKER(0x800D3A24, "s02d");
    if (r_u32(0x800E6150) == 32)
    {
        play_ui_sound(0, 63, 83);
    }
    remaining = r_u32(0x800E6150) - 1;
    w_u32(0x800E6150, remaining);
    if (remaining & 0x80000000)
    {
        w_u32(0x800E6150, 0);
    }
    return remaining;
}

static uint32 sub_800D37F4(void)
{
    uint32 scalar, flags, first, second;

    FUNCTION_MARKER(0x800D37F4, "s02d");
    scalar = r_u32(0x800E6240);
    w_u32(0x800E628C, scalar);
    flags = r_u32(0x800E63CC);
    /* retain both physical reads and writes of each aligned vector word */
    r_masked_u32(0x800E63E0, 15);
    first = r_masked_u32(0x800E63E0, 15);
    r_masked_u32(0x800E63E4, 15);
    second = r_masked_u32(0x800E63E4, 15);
    w_masked_u32(0x800E6294, first, 15);
    w_masked_u32(0x800E6294, first, 15);
    w_masked_u32(0x800E6298, second, 15);
    w_masked_u32(0x800E6298, second, 15);
    w_u32(0x800E6290, flags);
    w_u32(0x800E6288, 1);
    return 1;
}

uint32 sub_800D3858(void)
{
    uint32 owner_address, object_address, scalar, flags, first, second;

    FUNCTION_MARKER(0x800D3858, "s02d");
    owner_address = r_u32(0x800B7E50);
    object_address = r_u32(r_u32(owner_address + 0x2C) + 8);
    scalar = sub_8005E6E8(object_address, xport_guest_ref(0x800AE178), 0xFFFFFFFF);
    w_u32(0x800E628C, scalar);
    flags = r_u32(0x800AE18C);
    /* retain both physical reads and writes of each aligned vector word */
    r_masked_u32(0x800AE178, 15);
    first = r_masked_u32(0x800AE178, 15);
    r_masked_u32(0x800AE17C, 15);
    second = r_masked_u32(0x800AE17C, 15);
    w_masked_u32(0x800E6294, first, 15);
    w_masked_u32(0x800E6294, first, 15);
    w_masked_u32(0x800E6298, second, 15);
    w_masked_u32(0x800E6298, second, 15);
    w_u32(0x800E6290, flags);
    return flags;
}

uint32 sub_800CDD98(uint32 actor_address, uint32 mode)
{
    uint32 mask_address, flags, packets_address, effect_address;

    FUNCTION_MARKER(0x800CDD98, "s02d");
    mask_address = r_u32(actor_address + 0x4C);
    flags = r_u32(0x800AE18C);
    if (!(r_u32(mask_address) & flags))
    {
        return 0;
    }
    packets_address = r_u32(actor_address + 0x9C) + 0x270;
    if (!mode)
    {
        sub_800D395C(actor_address + 0x20, 16);
    }
    if (r_u32(actor_address + 0xB6C))
    {
        sub_8001543C(r_u32(actor_address + 0xB60));
    }
    effect_address = sub_800CEDD8(packets_address, mode);
    w_u32(actor_address + 0xB60, effect_address);
    w_u32(actor_address + 0xB6C, 30);
    return 30;
}

uint32 sub_800D0A08(uint32 actor_address)
{
    sint32 count;
    uint32 packets_address, flags, next_count;

    FUNCTION_MARKER(0x800D0A08, "s02d");
    count = r_s32(actor_address + 0xB28);
    if (!count)
    {
        sub_800CDD98(actor_address, 0);
        packets_address = r_u32(actor_address + 0x9C) + 0x270;
        sub_800D5C08(packets_address, actor_address + 0x20, 0x800E5A40, 0);
        w_u32(0x800E6418, 10);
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

uint32 sub_800D0AA0(uint32 actor_address)
{
    uint32 count;

    FUNCTION_MARKER(0x800D0AA0, "s02d");
    if (!r_u32(actor_address + 0xB28))
    {
        sub_800CDD98(actor_address, 0);
        sub_800D0E44(actor_address);
        w_u32(0x800E6418, 10);
    }
    count = r_u32(actor_address + 0xB28);
    if (count >= 21)
    {
        return 1;
    }
    w_u32(actor_address + 0xB28, count + 1);
    return 0;
}

uint32 sub_800D0C8C(uint32 actor_address)
{
    uint32 result, count;

    FUNCTION_MARKER(0x800D0C8C, "s02d");
    if (!(r_u32(actor_address + 0xB28) & 31))
    {
        w_u32(actor_address + 0xC04, 0xFFFFFFFF);
        w_u32(actor_address + 0xBF0, 0xFFFFFFFF);
        sub_800D043C(actor_address);
    }
    result = sub_800D043C(actor_address);
    w_u16(actor_address + 0xB48, result);
    if (result & 0x8000)
    {
        return 1;
    }
    count = r_u32(actor_address + 0xB28);
    w_u32(actor_address + 0xB28, count + 1);
    return 0;
}

uint32 sub_800D0D00(uint32 actor_address)
{
    uint32 result, count;

    FUNCTION_MARKER(0x800D0D00, "s02d");
    if (sub_800D0B14(actor_address))
    {
        return 1;
    }
    if (!(r_u32(actor_address + 0xB28) & 31))
    {
        w_u32(actor_address + 0xC04, 0xFFFFFFFF);
        w_u32(actor_address + 0xBF0, 0xFFFFFFFF);
        sub_800D043C(actor_address);
    }
    result = sub_800D043C(actor_address);
    w_u16(actor_address + 0xB48, result);
    if (result & 0x8000)
    {
        return 1;
    }
    count = r_u32(actor_address + 0xB28);
    w_u32(actor_address + 0xB28, count + 1);
    return 0;
}

uint32 sub_800D0E44(uint32 actor_address)
{
    uint32 direction;

    FUNCTION_MARKER(0x800D0E44, "s02d");
    direction = sub_800CE6C8(xport_guest_ref(actor_address + 0x20), xport_guest_ref(actor_address + 0xBE0));
    w_u16(actor_address + 0xB48, direction);
    return direction;
}

uint32 sub_800D1170(uint32 actor_address)
{
    uint32 count;
    uint32 flags;
    uint32 mask;

    FUNCTION_MARKER(0x800D1170, "s02d");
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

uint32 sub_800D0ED4(uint32 actor_address)
{
    uint32 owner_address;
    uint32 object_address;
    sint32 previous_index;
    sint32 selected_index;

    FUNCTION_MARKER(0x800D0ED4, "s02d");
    owner_address = r_u32(actor_address + 0x4C);
    previous_index = r_s8(actor_address + 0xBA0);
    object_address = r_u32(owner_address + 8);
    selected_index = sub_800D6220(object_address, previous_index, actor_address + 0x20);
    if (selected_index < 0)
    {
        w_u8(actor_address + 0xBA0, 0xFF);
        return 0;
    }
    w_u8(actor_address + 0xBA0, selected_index);
    return 1;
}

static uint32 sub_800D1060(uint32 actor_address)
{
    uint32 flags;
    uint32 count;

    FUNCTION_MARKER(0x800D1060, "s02d");
    if (!(r_u32(0x800E63EC) & 0x2000))
    {
        return 1;
    }
    flags = r_u32(actor_address + 0xB38);
    count = r_u32(actor_address + 0xB28);
    w_u32(actor_address + 0xB38, flags | 4);
    w_u32(actor_address + 0xB28, count + 1);
    return 0;
}

uint32 sub_800D0F2C(uint32 actor_address)
{
    sint32 current_index;
    sint32 previous_index;

    FUNCTION_MARKER(0x800D0F2C, "s02d");
    current_index = r_u8(actor_address + 0xB7E);
    previous_index = r_s8(actor_address + 0xB7D);
    if (current_index == previous_index)
    {
        return 0;
    }
    preserve_result(0);
    current_index = r_u8(actor_address + 0xB7E);
    w_u8(actor_address + 0xB7D, current_index);
    sub_800D0658(actor_address);
    return 1;
}

static uint32 sub_800D0F88(uint32 actor_address)
{
    uint32 count;
    uint32 global_flags;
    uint32 heading;
    uint32 flags;

    FUNCTION_MARKER(0x800D0F88, "s02d");
    count = r_u32(actor_address + 0xB28);
    if (count == 0)
    {
        global_flags = r_u32(0x800E63EC);
        if (global_flags & 0x2000)
        {
            w_u16(actor_address + 0xB24, 13);
            return 0;
        }
        heading = r_u32(actor_address + 0xC28);
        w_u32(0x800E63EC, global_flags | 0x2000);
        w_u16(actor_address + 0xB48, heading);
    }
    count = r_u32(actor_address + 0xB28);
    if (count == 63 && !(r_u8(actor_address + 0xBA1) & 0x10) && !r_u32(0x800E6260))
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

uint32 sub_800D1408(uint32 actor_address)
{
    uint16 difference[3];
    uint32 direction;
    uint32 flags;
    uint32 count;

    FUNCTION_MARKER(0x800D1408, "s02d");
    subtract_short_vectors(xport_guest_ref(0x800AE178), xport_guest_ref(actor_address + 0x20), xport_host_ref(difference));
    direction = vector_direction(xport_host_ref(difference));
    w_u16(actor_address + 0xB48, direction);
    flags = r_u32(actor_address + 0xB38);
    count = r_u32(actor_address + 0xB28);
    w_u32(actor_address + 0xB38, flags | 0x02000000);
    if (count == 0)
    {
        sub_800CDD98(actor_address, 4);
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

uint32 sub_800D14A4(uint32 actor_address)
{
    uint32 count;
    uint32 speed;
    uint32 heading;

    FUNCTION_MARKER(0x800D14A4, "s02d");
    count = r_u32(actor_address + 0xB28);
    if (count)
    {
        w_u16(actor_address + 0xB48, 0xFFFF);
    }
    else
    {
        speed = r_u32(0x800E6260) ? 150 : 136;
        w_u16(actor_address + 0xB4A, speed);
        sub_800CDD98(actor_address, 5);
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

uint32 sub_800D1574(uint32 actor_address)
{
    uint32 count;
    uint32 heading;

    FUNCTION_MARKER(0x800D1574, "s02d");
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
        sub_800CDD98(actor_address, 5);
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

uint32 sub_800D1710(uint32 actor_address)
{
    uint32 count;

    FUNCTION_MARKER(0x800D1710, "s02d");
    count = r_u32(actor_address + 0xB28);
    if (count == 20)
    {
        sub_800CDD98(actor_address, 5);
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

uint32 sub_800D1218(uint32 actor_address)
{
    uint32 flags;
    uint32 count;
    uint32 heading;
    sint32 state;

    FUNCTION_MARKER(0x800D1218, "s02d");
    if (r_u32(actor_address + 0xB70) & 0x80)
    {
        flags = r_u32(actor_address + 0xB38);
        w_u32(actor_address + 0xB38, flags | 0x00800000);
    }
    count = r_u32(actor_address + 0xB28);
    if (count == 0)
    {
        if (!r_u32(0x800E6260))
        {
            state = r_s8(actor_address + 0xB9C);
            if (state < 2)
            {
                w_u16(actor_address + 0xB4A, 136);
            }
            state = r_s8(actor_address + 0xB9C);
            if (state < 4)
            {
                sub_800CDD98(actor_address, 4);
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
            sub_800CDD98(actor_address, 4);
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
            if (r_u32(0x800E6260))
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

uint32 sub_800D3D7C(uint32 *output)
{
    uint32 value;

    FUNCTION_MARKER(0x800D3D7C, "s02d");
    value = 128;
    if (r_u32(0x800E63EC) & 1)
    {
        value = 130;
    }
    *output = value;
    return value;
}

uint32 sub_800D3DD0(uint32 *output)
{
    sint32 selection;

    FUNCTION_MARKER(0x800D3DD0, "s02d");
    selection = sub_800D3D3C(3);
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

uint32 sub_800D3E2C(uint32 *output)
{
    sint32 selection;

    FUNCTION_MARKER(0x800D3E2C, "s02d");
    selection = sub_800D3D3C(2);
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

sint32 sub_800D3D3C(sint32 divisor)
{
    sint32 dividend;

    FUNCTION_MARKER(0x800D3D3C, "s02d");
    dividend = r_s32(0x800E6254);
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

uint32 sub_800D89D4(uint32 actor_address)
{
    uint32 primitive_address;
    uint32 texture_address;
    uint32 packet_address;
    uint32 value;

    FUNCTION_MARKER(0x800D89D4, "s02d");
    w_u16(actor_address + 0x184, 50);
    w_u16(actor_address + 0x186, 300);
    w_u16(actor_address + 0x188, 350);
    primitive_address = sub_8001C50C(0x412, 1, 0, actor_address + 0x184, 0x800C5D94);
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
    value = string_code(0x800E5D4C);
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

uint32 sub_800D88D8(uint32 actor_address)
{
    uint32 value;

    FUNCTION_MARKER(0x800D88D8, "s02d");
    value = string_code(0x800E5D44);
    value = initialize_character_object(actor_address + 0xC0, value, 0x36D, 0);
    set_character_object_context(actor_address + 0xC0, actor_address + 0xF4, value);
    sub_8001AF5C(actor_address + 0x20, actor_address + 0xF4);
    w_u16(actor_address + 0xE6, -25);
    w_u16(actor_address + 0xE4, 0);
    w_u16(actor_address + 0xE8, -450);
    return 0;
}

uint32 sub_800D8AC0(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 control_address;
    uint32 position_parameter;
    uint32 direction_parameter;
    uint32 first_word;
    uint32 second_word;
    uint32 object_address;
    uint32 target_address;
    uint32 value;

    FUNCTION_MARKER(0x800D8AC0, "s02d");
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
    value = string_code(0x800E5D58);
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
    sub_800D88D8(actor_address);
    sub_800D89D4(actor_address);
    target_address = sub_8002EBF4();
    w_u32(actor_address + 0x1CC, target_address);
    if (target_address == 0)
    {
        return 0xFFFFFFFF;
    }
    sub_8002F564(target_address, 20, 2, 0x800C5D9C);
    w_u16(actor_address + 0x284, 1);
    w_u16(actor_address + 0x286, 0);
    w_u16(actor_address + 0x288, 1);
    w_u16(actor_address + 0x28A, 1);
    return 0;
}

uint32 sub_800D8CD0(uint32 argument, uint32 context)
{
    uint32 actor_address;
    uint32 value;

    FUNCTION_MARKER(0x800D8CD0, "s02d");
    actor_address = actor_new(4, 0x290);
    if (actor_address == 0)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D842C, 0x800D8C60, 0x800E5D64);
    value = sub_800D8AC0(actor_address, argument, context);
    if ((sint32)value < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    sub_800D866C(actor_address);
    return actor_address;
}

uint32 sub_800D866C(uint32 actor_address)
{
    uint32 value;
    uint32 first_word;
    uint32 second_word;
    uint32 primitive_address;
    uint32 matrix_result;

    FUNCTION_MARKER(0x800D866C, "s02d");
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
        value = sub_800D71D4(value, actor_address + 0x1A0);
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

uint32 sub_800D1774(uint32 actor_address)
{
    uint32 flags;
    uint32 count;

    FUNCTION_MARKER(0x800D1774, "s02d");
    flags = r_u32(actor_address + 0xB38);
    count = r_u32(actor_address + 0xB28);
    w_u32(actor_address + 0xB38, flags | 4);
    if (count == 20)
    {
        sub_800CDD98(actor_address, 5);
        if (!r_u32(0x800E6260))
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

uint32 sub_800E3294(uint32 resource, uint32 model_context)
{
    FUNCTION_MARKER(0x800E3294, "s02d");
    set_transform_matrix(xport_guest_ref(0x8009FB84));
    return sub_800E3274(resource, model_context);
}

uint32 sub_800D9D80(uint32 actor_address)
{
    FUNCTION_MARKER(0x800D9D80, "s02d");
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

uint32 sub_800D9EB4(uint32 actor_address)
{
    FUNCTION_MARKER(0x800D9EB4, "s02d");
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

uint32 sub_800D9F78(uint32 actor_address)
{
    FUNCTION_MARKER(0x800D9F78, "s02d");
    sub_800D9D80(actor_address);
    sub_800D55D4(actor_address);
    sub_800D9EB4(actor_address);
    if (sub_80027864(actor_address, r_u32(actor_address + 0x14C), 0x3223)) {
        return request_actor_destruction(actor_address);
    }
    return 0;
}

uint32 sub_800D9FD0(uint32 actor_address)
{
    FUNCTION_MARKER(0x800D9FD0, "s02d");
    preserve_result(0);
    w_u32(r_u32(actor_address + 0x20) + 0x28, 0x57);
    return release_character_object(actor_address + 0x20, 0x57);
}

uint32 sub_800DA018(uint32 actor_address, XportMemoryRef position_ref, XportMemoryRef rotation_ref, sint32 mode, uint32 context)
{
    FUNCTION_MARKER(0x800DA018, "s02d");
    uint8 position[8];
    VECTOR scale;
    uint32 resource_hash = mode;
    if (!xport_guest_copy(xport_host_ref(position), position_ref, sizeof(position))) {
        abort();
    }
    if (mode == 0) {
        resource_hash = string_code(0x800E5F30);
        uint16 y;
        memcpy(&y, position + 2, sizeof(y));
        y += 200;
        memcpy(position + 2, &y, sizeof(y));
        scale.vx = 0x2000;
        scale.vy = 0x4000;
        scale.vz = 0x2000;
    } else {
        if (mode == 1) {
            resource_hash = string_code(0x800E5F38);
        } else if (mode == 2) {
            resource_hash = string_code(0x800E5F40);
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

sint32 sub_800DA4AC(void)
{
    FUNCTION_MARKER(0x800DA4AC, "s02d");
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

uint32 sub_800DA52C(uint32 actor_address)
{
    FUNCTION_MARKER(0x800DA52C, "s02d");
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
    sint32 mode = sub_800DA4AC();
    if (mode < 0) {
        return mode;
    }
    uint32 mode_offset = mode * 4;
    sint32 index = sub_800DA46C(actor_address);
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

static uint32 sub_800DA6E8(uint32 actor_address)
{
    FUNCTION_MARKER(0x800DA6E8, "s02d");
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

uint32 sub_800DA960(void)
{
    FUNCTION_MARKER(0x800DA960, "s02d");
    uint32 actor_address = actor_new(4, 0xA4);
    if (!actor_address) {
        return 0;
    }
    actor_set_named(actor_address, 0x800DA52C, 0x800DA6E0, 0x800E5F98);
    if ((sint32)sub_800DA6E8(actor_address) < 0) {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

static uint32 sub_800C8678(uint32 actor_address)
{
    FUNCTION_MARKER(0x800C8678, "s02d");
    uint32 parameter = gcl_get_option('m');
    w_u32(actor_address + 0x20, sub_800219DC(parameter));
    parameter = gcl_get_option('n');
    uint32 count = sub_800219DC(parameter);
    w_u32(actor_address + 0x24, count);
    uint32 cursor = allocate_heap2_block(count << 3);
    if (!cursor) {
        report_assertion(0x800E4F08, 0x4D);
    }
    w_u32(actor_address + 0x28, cursor);
    if (!gcl_get_option('s')) {
        report_assertion(0x800E4F08, 0x50);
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
            report_assertion(0x800E4F08, 0x57);
        }
        w_u32(cursor + 4, sub_800219DC(parameter));
        ++processed;
        cursor += 8;
    }
    return 0;
}

uint32 sub_800C85BC(uint32 actor_address)
{
    FUNCTION_MARKER(0x800C85BC, "s02d");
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

uint32 sub_800C8790(void)
{
    FUNCTION_MARKER(0x800C8790, "s02d");
    uint32 actor_address = actor_new(6, 0x2C);
    if (!actor_address) {
        return 0;
    }
    actor_set_named(actor_address, 0x800C85BC, 0x800C8654, 0x800E4F08);
    if ((sint32)sub_800C8678(actor_address) < 0) {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

static uint32 sub_800D1608_s02d(uint32 actor_address)
{
    uint32 count;
    uint32 speed;
    uint32 heading;

    FUNCTION_MARKER(0x800D1608, "s02d");
    count = r_u32(actor_address + 0xB28);
    if (count)
    {
        w_u16(actor_address + 0xB48, 0xFFFF);
    }
    else
    {
        speed = 136;
        w_u16(actor_address + 0xB4A, speed);
        sub_800CDD98(actor_address, 4);
        heading = r_u32(actor_address + 0xC28);
        w_u16(actor_address + 0xB48, heading);
    }
    count = r_u32(actor_address + 0xB28);
    if (count >= 16)
    {
        if (!r_u32(0x800E6260))
        {
            w_u16(actor_address + 0xB4A, 243);
        }
        return 1;
    }
    w_u32(actor_address + 0xB28, count + 1);
    return 0;
}

static uint32 sub_800D1698(uint32 actor_address)
{
    uint32 count;
    uint32 speed;

    FUNCTION_MARKER(0x800D1698, "s02d");
    count = r_u32(actor_address + 0xB28);
    if (count == 20)
    {
        sub_800CDD98(actor_address, 5);
        speed = r_u32(0x800E6260) ? 132 : 244;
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

static void sub_800D3764(uint32 index, uint32 value)
{
    FUNCTION_MARKER(0x800D3764, "s02d");
    w_u32(0x800E6390 + (index << 2), value);
}

uint32 sub_800C9278(uint32 unused_argument, uint32 output_address)
{
    uint32 count, parameter_address, value;

    FUNCTION_MARKER(0x800C9278, "s02d");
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

uint32 sub_800C92D4(uint32 unused_argument, uint32 output_address)
{
    uint32 count, parameter_address, value;

    FUNCTION_MARKER(0x800C92D4, "s02d");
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

uint32 sub_800C9330(uint32 unused_argument, uint32 output_address)
{
    uint32 count, parameter_address, value;

    FUNCTION_MARKER(0x800C9330, "s02d");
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

uint32 sub_800C91D4(uint32 actor_address)
{
    uint32 control_address, pointer_address, resource_address, table_address;
    uint32 selector, entry_address, points_address, output_address, copied, value;
    sint32 count;

    FUNCTION_MARKER(0x800C91D4, "s02d");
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

static uint32 sub_800C9998(uint32 first_argument, uint32 second_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800C9998, "s02d");
    actor_address = actor_new(4, 0xC4C);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800C8C38, 0x800C91B4, 0x800E4F80);
    sub_800C94D8(actor_address, first_argument, second_argument);
    return actor_address;
}

static uint32 sub_800CF408(uint32 actor_address, uint32 record_address)
{
    uint32 count, index;
    sint32 identifier;

    FUNCTION_MARKER(0x800CF408, "s02d");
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

static uint32 sub_800D49D0(uint32 actor_address, uint32 record_address)
{
    uint32 count, index;
    sint32 identifier;

    FUNCTION_MARKER(0x800D49D0, "s02d");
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

static uint32 sub_800D57F8(uint32 first_argument, uint32 second_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D57F8, "s02d");
    actor_address = actor_new(4, 0x28);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D5064, 0x800D50FC, 0x800E5CC8);
    sub_800D5328(actor_address, first_argument, second_argument);
    return actor_address;
}

uint32 sub_800DBE34(uint32 argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800DBE34, "s02d");
    actor_address = actor_new(5, 0x39C);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800DBB3C, 0x800DBC3C, 0x800E5FEC);
    if ((sint32)sub_800DBC7C(actor_address, argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800DE444(uint32 first_argument, uint32 second_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800DE444, "s02d");
    actor_address = actor_new(5, 0x88);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800DE1BC, 0x800DE33C, 0x800E604C);
    if ((sint32)sub_800DE344_s02d(actor_address, first_argument, second_argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, second_argument);
    w_u32(actor_address + 0x24, first_argument);
    return actor_address;
}

static uint32 sub_800DF530(uint32 first_argument, uint32 second_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800DF530, "s02d");
    actor_address = actor_new(3, 0x88);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800DF284, 0x800DF434, 0x800E6058);
    if ((sint32)sub_800DF468(actor_address, first_argument, second_argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, second_argument);
    w_u32(actor_address + 0x24, first_argument);
    return actor_address;
}

uint32 sub_800E012C(uint32 first_argument, uint32 second_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800E012C, "s02d");
    actor_address = actor_new(5, 0x54);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800DFAB8, 0x800E0024, 0x800E6064);
    if ((sint32)sub_800E002C(actor_address, first_argument, second_argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, second_argument);
    w_u32(actor_address + 0x24, first_argument);
    return actor_address;
}

static uint32 sub_800E1218(uint32 first_argument, uint32 second_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800E1218, "s02d");
    actor_address = actor_new(3, 0x4C);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800E0E8C, 0x800E1098, 0x800E6084);
    if ((sint32)sub_800E10C8(actor_address, first_argument, second_argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, second_argument);
    w_u32(actor_address + 0x24, first_argument);
    return actor_address;
}

uint32 sub_800E3D64(uint32 first_argument, uint32 second_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800E3D64, "s02d");
    actor_address = actor_new(5, 0x58);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800E392C, 0x800E3C8C, 0x800E60E8);
    if ((sint32)sub_800E3C94(actor_address, first_argument, second_argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, second_argument);
    w_u32(actor_address + 0x24, first_argument);
    return actor_address;
}

uint32 sub_800E3FC0(uint32 first_argument, uint32 second_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800E3FC0, "s02d");
    actor_address = actor_new(5, 0x44);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800E3E04, 0x800E3F4C, 0x800E60F4);
    if ((sint32)sub_800E3F5C_s02d(actor_address, first_argument, second_argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, second_argument);
    w_u32(actor_address + 0x24, first_argument);
    return actor_address;
}

uint32 sub_800D5DB4(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue)
{
    uint32 blend_enabled, code, u, v, width, height, right, bottom;
    uint32 page, clut, result;

    FUNCTION_MARKER(0x800D5DB4, "s02d");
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

uint32 sub_800CE1D4(uint32 actor_address, uint32 selector)
{
    uint32 entry_address, slot_address, index, callback;

    FUNCTION_MARKER(0x800CE1D4, "s02d");
    entry_address = 0x800C5B5C + (selector << 2);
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

uint32 sub_800CE220(uint32 actor_address, uint32 callback)
{
    uint32 index, slot_address;

    FUNCTION_MARKER(0x800CE220, "s02d");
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

uint32 sub_800D036C(uint32 actor_address)
{
    uint32 counter, rotation, next;

    FUNCTION_MARKER(0x800D036C, "s02d");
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

uint32 sub_800D03FC(uint32 actor_address)
{
    uint32 counter;

    FUNCTION_MARKER(0x800D03FC, "s02d");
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

uint32 sub_800D1930(uint32 actor_address)
{
    uint32 flags, counter, mode, action_flags, value;

    FUNCTION_MARKER(0x800D1930, "s02d");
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

uint32 sub_800D19C4(uint32 actor_address)
{
    uint32 flags, counter, value;

    FUNCTION_MARKER(0x800D19C4, "s02d");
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

uint32 sub_800D1A34(uint32 actor_address)
{
    uint32 flags, counter, value;

    FUNCTION_MARKER(0x800D1A34, "s02d");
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

uint32 sub_800DA9D4(uint32 actor_address)
{
    uint32 destination, source, first, second, third, fourth, state, flags;

    FUNCTION_MARKER(0x800DA9D4, "s02d");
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

uint32 sub_800D6488(uint32 container_address, uint32 point_address, uint32 identifier)
{
    uint32 header_address, records_address, record_address, count, index, code;
    sint32 signed_count, coordinate, boundary;

    FUNCTION_MARKER(0x800D6488, "s02d");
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

uint32 sub_800D656C(uint32 container_address, uint32 point_address)
{
    uint32 header_address, records_address, record_address, count, index, code;
    sint32 signed_count, coordinate, boundary;

    FUNCTION_MARKER(0x800D656C, "s02d");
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

uint32 sub_800CE2E0(uint32 actor_address)
{
    uint32 result, object_address, flags;

    FUNCTION_MARKER(0x800CE2E0, "s02d");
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

uint32 sub_800CE7E8(uint32 actor_address)
{
    uint32 value, step, flags, retain;
    sint32 mode;

    FUNCTION_MARKER(0x800CE7E8, "s02d");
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
            step = r_u32(0x800E6410);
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

uint32 sub_800D5018(void)
{
    uint32 counter;

    FUNCTION_MARKER(0x800D5018, "s02d");
    if (!r_s16(0x800E63CA))
    {
        return 0xFF;
    }
    if (r_u32(0x800AE1A4) != 0xFF)
    {
        return 0xFF;
    }
    counter = r_u16(0x800E63C8);
    w_u16(0x800E63CA, 0);
    counter += 1;
    w_u16(0x800E63C8, counter);
    return counter;
}

static uint32 sub_800D5260(void)
{
    uint32 flags, result, global_flags;

    FUNCTION_MARKER(0x800D5260, "s02d");
    flags = r_u32(0x800E63EC);
    result = flags | 0x1000;
    if (flags & 0x1000)
    {
        return result;
    }
    w_u32(0x800E63EC, result);
    global_flags = r_u32(0x800ADB44);
    w_u32(0x800E61DC, 0);
    result = global_flags | 0x10000000;
    w_u32(0x800ADB44, result);
    return result;
}

uint32 sub_800C6248(uint32 actor_address)
{
    uint32 buffer_index, object_address, packet_address, index, color;
    sint32 count, selected;

    FUNCTION_MARKER(0x800C6248, "s02d");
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

uint32 sub_800C647C(void)
{
    uint32 address, left_address, lane, left_word, right_word, mask;
    uint32 first_word, second_word;
    uint32 first_source, second_source;

    FUNCTION_MARKER(0x800C647C, "s02d");
    first_source = r_u32(0x800E6148);
    second_source = r_u32(0x800E6148);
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

uint32 sub_800CD394(uint32 actor_address, uint32 frame)
{
    uint32 result, child_address;
    sint32 action;

    FUNCTION_MARKER(0x800CD394, "s02d");
    w_u16(actor_address + 0xB90, 0);
    if (!frame)
    {
        w_u16(actor_address + 0x8E2, 0x00000013);
        action = r_s16(0x800C5ADA);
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
    action = r_s16(0x800C5AB4);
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

uint32 sub_800CD07C(uint32 actor_address, uint32 frame)
{
    uint32 result, child_address;
    sint32 action;

    FUNCTION_MARKER(0x800CD07C, "s02d");
    w_u16(actor_address + 0xB90, 3000);
    if (!frame)
    {
        w_u16(actor_address + 0x8E2, 0x0000000E);
        action = r_s16(0x800C5AD0);
        sub_80036ED8(actor_address + 0x9C, action, 0, 4, 0x3FE);
    }
    result = r_u32(actor_address + 0xB38) & 0x00002000;
    if (result)
    {
        return result;
    }
    w_u16(actor_address + 0x8E2, 0);
    action = r_s16(0x800C5AB4);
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

uint32 sub_800CD1F8(uint32 actor_address, uint32 frame)
{
    uint32 result, child_address;
    sint32 action;

    FUNCTION_MARKER(0x800CD1F8, "s02d");
    w_u16(actor_address + 0xB90, 0);
    if (!frame)
    {
        w_u16(actor_address + 0x8E2, 0x00000016);
        action = r_s16(0x800C5AE0);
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
    action = r_s16(0x800C5AB4);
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

static uint32 sub_800CCFCC(uint32 actor_address, uint32 frame)
{
    uint32 result, child_address;
    sint32 action;

    FUNCTION_MARKER(0x800CCFCC, "s02d");
    w_u16(actor_address + 0xB90, 3000);
    if (!frame)
    {
        w_u16(actor_address + 0x8E2, 0x0000000B);
        action = r_s16(0x800C5ACA);
        sub_80036ED8(actor_address + 0x9C, action, 0, 4, 0x3FE);
    }
    result = r_u32(actor_address + 0xB38) & 0x00000004;
    if (result)
    {
        return result;
    }
    w_u16(actor_address + 0x8E2, 0);
    action = r_s16(0x800C5AB4);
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

uint32 sub_800C823C(uint32 first_argument, uint32 second_argument)
{
    uint32 actor_address, saved_context, columns, rows;

    FUNCTION_MARKER(0x800C823C, "s02d");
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
    actor_set_named(actor_address, 0x800C7E7C, 0x800C7ECC, 0x800E4EE0);
    if (!sub_800C7FFC(actor_address, second_argument, first_argument, columns, rows))
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800C7B58(uint32 actor_address, uint32 identifier)
{
    uint32 record_address, next_address, tag, length;

    FUNCTION_MARKER(0x800C7B58, "s02d");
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
        report_assertion(0x800E4EE0, 0x59);
    }
    return 0;
}

uint32 sub_800C7BDC(uint32 actor_address, uint32 identifier)
{
    uint32 record_address;

    FUNCTION_MARKER(0x800C7BDC, "s02d");
    record_address = sub_800C7B58(actor_address, identifier);
    w_u32(actor_address + 0x38, record_address);
    w_u32(actor_address + 0x3C, record_address);
    w_u32(actor_address + 0x30, 0);
    w_u16(actor_address + 0x2A, 0xFFFF);
    return 0xFFFFFFFF;
}

uint32 sub_800C7E7C(uint32 actor_address)
{
    uint32 result;

    FUNCTION_MARKER(0x800C7E7C, "s02d");
    sub_800C7C18(actor_address);
    result = r_u32(actor_address + 0x30);
    if ((sint32)result < 0)
    {
        return result;
    }
    if (!result)
    {
        return sub_800C7CE8(actor_address);
    }
    result -= 1;
    w_u32(actor_address + 0x30, result);
    return result;
}

uint32 sub_800D6698(uint32 actor_address, uint32 first_argument, uint32 second_argument)
{
    uint32 result, count, next, value;

    FUNCTION_MARKER(0x800D6698, "s02d");
    w_u32(actor_address + 0x20, 0);
    result = sub_800D6488(first_argument, second_argument, 0xCA85);
    if (result)
    {
        w_u32(actor_address + 0x24, 60);
        return 0;
    }
    count = r_u32(actor_address + 0x24);
    if ((sint32)count <= 0)
    {
        return sub_800D6488(first_argument, second_argument, 0xDC55);
    }
    next = r_u32(actor_address + 0x24);
    value = 360 - (count << 1);
    w_u32(actor_address + 0x20, value);
    w_u32(actor_address + 0x24, next - 1);
    return 1;
}

uint32 sub_800DAB38(uint32 actor_address, uint32 controller, uint32 output_address)
{
    uint32 primitive_address, state, code, texture_address, packets_address;

    FUNCTION_MARKER(0x800DAB38, "s02d");
    w_u32(actor_address + 0x24, controller);
    primitive_address = sub_8001C50C(0x412, 1, 0, 0x800C5E38, 0x800C5E30);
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
    code = string_code(0x800E5FA4);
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

uint32 sub_800C7C18(uint32 actor_address)
{
    uint32 message_words[2];
    uint32 result, count, message_address, opcode;

    FUNCTION_MARKER(0x800C7C18, "s02d");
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
            sub_800C7BDC(actor_address, r_u16(message_address + 6));
        }
        else if (opcode == 0x0E4E)
        {
            sub_800C7900(actor_address, r_u16(message_address + 6));
            w_u32(actor_address + 0x3C, 0);
        }
        else if (opcode == 0xC927)
        {
            sub_800C7900(actor_address, 0);
            w_u32(actor_address + 0x3C, 0);
        }
        result = message_words[0] + 0x14;
        count -= 1;
        message_words[0] = result;
    } while ((sint32)count > 0);
    return result;
}

uint32 sub_800D6888(uint32 actor_address)
{
    uint32 selector, pose_address, root_address, state_address, state, resource_address;
    sint32 identifier, index;

    FUNCTION_MARKER(0x800D6888, "s02d");
    selector = sub_800D6760(actor_address);
    if (!selector)
    {
        return 0;
    }
    if (r_s16(0x800E65CA) >= 0x30)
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
    sub_800D67F0();
    root_address = r_u32(0x800B7E50);
    index = r_s16(0x800E65C8);
    state_address = r_u32(root_address + 0x2C);
    identifier = r_s16(root_address + 0x78);
    state = r_u32(state_address);
    resource_address = r_u32(actor_address + 0x20);
    index -= 1;
    w_u32(0x800AE130, state);
    return sub_800D610C_s02d(pose_address, selector, identifier, index, resource_address);
}

uint32 sub_800D6760(uint32 actor_address)
{
    uint32 root_address, link_address, resource_address, result, mode;

    FUNCTION_MARKER(0x800D6760, "s02d");
    root_address = r_u32(0x800B7E50);
    link_address = r_u32(root_address + 0x2C);
    resource_address = r_u32(link_address + 8);
    result = sub_800D3FF8();
    if (!result)
    {
        return 0;
    }
    result = sub_800D6698(actor_address, resource_address, 0x800AE190);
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

uint32 sub_800CA198(sint32 first_angle, sint32 second_angle)
{
    uint32 difference;

    FUNCTION_MARKER(0x800CA198, "s02d");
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

static uint32 sub_800D610C_s02d(uint32 pose_address, uint32 selector, sint32 identifier, sint32 index, uint32 resource_address)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D610C, "s02d");
    actor_address = actor_new(4, 0x54);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D5D24, 0x800D6094, 0x800E5CF0);
    w_u32(actor_address + 0x4C, index);
    if ((sint32)sub_800D5EB4(actor_address, pose_address, selector, identifier) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x48, resource_address);
    return actor_address;
}

static uint32 sub_800D5D24_s02d(uint32 actor_address)
{
    uint32 count, next, scaled, value, primitive_address;
    sint32 quotient;

    FUNCTION_MARKER(0x800D5D24, "s02d");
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

uint32 sub_800CA38C(uint32 actor_address)
{
    uint32 control_address;

    FUNCTION_MARKER(0x800CA38C, "s02d");
    control_address = actor_address + 0x904;
    sub_8002F614(control_address, 7, 5, 0, 3, 0x800C5D34);
    sub_8002ED58(control_address, actor_address + 0x20);
    return sub_8002F0C8(control_address);
}

uint32 sub_800CEB08(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CEB08, "s02d");
    if (r_s16(actor_address + 0x8E0) < 49)
    {
        sub_800CBCD0(actor_address);
        sub_800CE8E8_s02d(actor_address);
        sub_800CE790_s02d(actor_address);
        sub_800CE7E8(actor_address);
        sub_800D3664(actor_address);
        sub_800CE258(actor_address);
    }
    return sub_800CCC94(actor_address);
}

uint32 sub_800D6660(uint32 container_address, uint32 point_address)
{
    FUNCTION_MARKER(0x800D6660, "s02d");
    if (r_s16(0x800E65CA) <= 0)
    {
        return 0;
    }
    return sub_800D656C(container_address, point_address);
}

static uint32 sub_800D6FC8(uint32 actor_address, uint32 parent_address, sint32 joint_index)
{
    uint32 object_address;

    FUNCTION_MARKER(0x800D6FC8, "s02d");
    object_address = actor_address + 0x28;
    /* the original diagnostic call has no effects and its result is discarded */
    preserve_result(0x800E5D08);
    sub_800369B8(object_address, 0x3B88, 0x36D, 0);
    attach_character_object_joint(object_address, parent_address, joint_index);
    return 0;
}

static uint32 sub_800C9A1C(uint32 actor_address)
{
    uint32 record_address, flags, callback_address, object_address;

    FUNCTION_MARKER(0x800C9A1C, "s02d");
    record_address = r_u32(actor_address + 0x900);
    flags = r_u16(record_address + 6);
    if (!(flags & 2))
    {
        return 0;
    }
    object_address = actor_address + 0x9C;
    if (r_s16(record_address + 0x3E) == 0x24)
    {
        callback_address = 0x800CB594;
    }
    else
    {
        callback_address = 0x800CB98C;
    }
    w_u32(actor_address + 0x8EC, callback_address);
    w_u32(actor_address + 0x8F4, 0);
    w_u16(actor_address + 0x70, 0);
    w_u16(actor_address + 0x6C, 0);
    sub_800371C4(object_address, 0);
    w_u16(record_address + 6, 0);
    return 1;
}

uint32 sub_800D703C(uint32 reference_value, uint32 parent_address, sint32 joint_index, uint32 mode, uint32 unused_argument, uint32 source_address, uint32 configuration)
{
    uint32 actor_address;
    uint32 address, left_address, lane, left_word, right_word, mask;
    uint32 first_word, second_word;

    FUNCTION_MARKER(0x800D703C, "s02d");
    (void)unused_argument;
    actor_address = actor_new(5, 0x124);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D6DD4, 0x800D6FA8, 0x800E5D1C);
    if ((sint32)sub_800D6FC8(actor_address, parent_address, joint_index) < 0)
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

static uint32 sub_800D43F4_s02d(uint32 target_value, uint32 record_address)
{
    uint32 value, minimum, comparison;

    FUNCTION_MARKER(0x800D43F4, "s02d");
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
    minimum = r_u32(0x800E63D4);
    comparison = (sint32)value < (sint32)minimum;
    if (comparison)
    {
        w_u32(record_address + 0x14, minimum);
    }
    return sub_800D37D4(0, comparison);
}

static uint32 sub_800D343C(uint32 actor_address)
{
    sint32 state;

    FUNCTION_MARKER(0x800D343C, "s02d");
    state = r_s16(actor_address + 0xB22);
    if (state == 8)
    {
        sub_800D2D64(actor_address);
    }
    else if (state < 9)
    {
        if (state == 7)
        {
            sub_800D2A4C(actor_address);
        }
    }
    else if (state == 9)
    {
        sub_800D2B64(actor_address);
    }
    else if (state == 10)
    {
        sub_800D2E88_s02d(actor_address);
    }
    if (r_u32(0x800E6260) == 1)
    {
        return 1;
    }
    return sub_800D0014_s02d(actor_address);
}

uint32 sub_800DF6DC(uint32 actor_address)
{
    uint32 allocation_address, mode;

    FUNCTION_MARKER(0x800DF6DC, "s02d");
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
    sub_800DF068(actor_address, allocation_address + 0x10);
    return sub_800DF068(actor_address, allocation_address + 0x250);
}

uint32 sub_800DF5D0(uint32 source_address, uint32 value, uint32 mode)
{
    uint32 actor_address, context_value;
    uint32 address, left_address, lane, left_word, right_word, mask;
    uint32 first_word, second_word;

    FUNCTION_MARKER(0x800DF5D0, "s02d");
    actor_address = actor_new(3, 0x88);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800DF284, 0x800DF434, 0x800E6058);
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

uint32 sub_800DF468(uint32 actor_address, uint32 unused_first, uint32 unused_second)
{
    uint32 parameter_address, value;

    FUNCTION_MARKER(0x800DF468, "s02d");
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
    value = sub_800DE7F0(0x72);
    w_u32(actor_address + 0x5C, value);
    value = gcl_option_integer_or(0x61, 0xC85);
    w_u32(actor_address + 0x64, value);
    w_u32(actor_address + 0x40, 0);
    w_u32(actor_address + 0x44, 0);
    w_u32(actor_address + 0x3C, 0);
    return 0;
}

uint32 sub_800D4158(uint32 actor_address)
{
    uint32 counter, index, entry_address, child_address, count, sound_code;
    sint32 selected_sound, sound_value, distance, minimum_distance;

    FUNCTION_MARKER(0x800D4158, "s02d");
    counter = r_u32(0x800E6264) - 1;
    w_u32(0x800E6264, counter);
    if ((sint32)counter < 0)
    {
        w_u32(0x800E6264, 0);
    }
    counter = r_u32(0x800E6264);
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
    w_u32(0x800E6264, 0x1E);
    sound_code = sub_800D3E94(selected_sound);
    return sub_8003472C(0, sound_code);
}

static uint32 sub_800D4240(uint32 record_address)
{
    uint32 state, value, link_address, mode, count, limit, result;

    FUNCTION_MARKER(0x800D4240, "s02d");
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
        value = r_u32(0x800E62D8) + 1;
        w_u32(0x800E62D8, value);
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
    mode = r_u32(0x800E6260);
    if (!mode)
    {
        value = r_u32(0x800E63B0) & 1;
        if (!value)
        {
            return 0;
        }
        result = sub_800D3BE8_s02d();
        w_u32(record_address + 4, state);
        w_u32(record_address + 8, 0);
        return result;
    }
    if (mode != 1)
    {
        return mode;
    }
    limit = r_u32(0x800E62DC);
    count = r_u32(0x800E62D8);
    if ((sint32)count >= (sint32)(limit + 1) && limit != 0xFF)
    {
        return 0xFF;
    }
    if ((sint32)count < 0)
    {
        w_u32(0x800E62D8, 0);
    }
    result = sub_800D3BE8_s02d();
    w_u32(record_address + 4, state);
    w_u32(record_address + 8, 0);
    (void)r_u32(0x800E62DC);
    (void)r_u32(0x800E62D8);
    return preserve_result(result);
}

static uint32 sub_800CE028(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CE028, "s02d");
    if (r_s16(actor_address + 0xB92) != 2)
    {
        return 2;
    }
    return sub_800D6D1C(0x800AE190, actor_address + 0x20, 0x8F);
}

static uint32 sub_800D3F54_s02d(void)
{
    uint32 now, previous;

    FUNCTION_MARKER(0x800D3F54, "s02d");
    if (r_s32(0x800E63B8) >= 6000)
    {
        return 0;
    }
    now = get_frame_clock();
    previous = r_u32(0x800E63BC);
    if ((sint32)(now - previous) < 0x29)
    {
        return 1;
    }
    if (r_s16(0x800E63C2))
    {
        sub_80034898(0x800AE190, 10, 2);
    }
    now = get_frame_clock();
    w_u32(0x800E63BC, now);
    return now;
}

uint32 sub_800D4F90(uint32 actor_address)
{
    uint32 message_words[2];
    uint32 count, message_address, code;

    FUNCTION_MARKER(0x800D4F90, "s02d");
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
            w_u16(0x800E63C2, 1);
        }
        else if (code == 0xED7F)
        {
            w_u16(0x800E63C2, 0);
        }
        count -= 1;
        message_address += 0x14;
    } while ((sint32)count > 0);
    return message_address;
}

static uint32 sub_800E3314_s02d(uint32 object_address, uint32 record_address)
{
    uint32 light_count, result;

    FUNCTION_MARKER(0x800E3314, "s02d");
    light_count = r_u32(record_address);
    result = sub_80033DE8(object_address, record_address + 4, light_count);
    return sub_800D5620(object_address, result);
}

uint32 sub_800C9D94(uint32 actor_address)
{
    uint32 record_address;

    FUNCTION_MARKER(0x800C9D94, "s02d");
    if (sub_800C9B04() || sub_800C9A1C(actor_address) || sub_800C9CD8_s02d(actor_address))
    {
        record_address = r_u32(actor_address + 0x900);
        w_u16(record_address, 1);
        return 1;
    }
    return 0;
}

uint32 sub_800CFD9C(uint32 actor_address)
{
    uint32 vector_address, hazard_address, hazard_data, zone, mask;
    sint32 selector;

    FUNCTION_MARKER(0x800CFD9C, "s02d");
    vector_address = actor_address + 0xBE0;
    selector = r_s8(actor_address + 0xBA0);
    sub_800D61D4(selector, vector_address);
    hazard_address = r_u32(actor_address + 0x4C);
    hazard_data = r_u32(hazard_address + 8);
    zone = sub_8005E6E8(hazard_data, xport_guest_ref(vector_address), 0xFFFFFFFF);
    hazard_address = r_u32(actor_address + 0x4C);
    w_u32(actor_address + 0xBF4, zone);
    mask = r_u32(hazard_address);
    w_u32(actor_address + 0xBF8, mask);
    return mask;
}

uint32 sub_800D0218(uint32 actor_address)
{
    uint32 value;

    FUNCTION_MARKER(0x800D0218, "s02d");
    w_u16(actor_address + 0xB22, 5);
    w_u16(actor_address + 0xB24, 5);
    value = sub_800D6308();
    w_u8(actor_address + 0xBA0, value);
    w_u32(actor_address + 0xB28, 0);
    return value;
}

uint32 sub_800D0974(uint32 actor_address)
{
    uint32 timer, flags, mask;

    FUNCTION_MARKER(0x800D0974, "s02d");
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

uint32 sub_800D17F8(uint32 actor_address)
{
    uint32 hazard_address, mask, bits, hazard_data, zone, prior_zone;
    sint32 distance;

    FUNCTION_MARKER(0x800D17F8, "s02d");
    sub_800CF69C_s02d();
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

static uint32 sub_800D1894(uint32 actor_address)
{
    uint32 flags, previous, value, frame;

    FUNCTION_MARKER(0x800D1894, "s02d");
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

uint32 sub_800D1D0C(uint32 actor_address)
{
    sint32 state;
    uint32 value;

    FUNCTION_MARKER(0x800D1D0C, "s02d");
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
            sub_800CF970(actor_address);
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
    sub_800CF970(actor_address);
    w_u32(actor_address + 0xB28, 0);
    return 0;
}

uint32 sub_800CE6E8(uint32 actor_address)
{
    uint32 hazard_address, hazard_data, position_address, predicate, result, flags;
    sint32 first_value, second_value, third_value;

    FUNCTION_MARKER(0x800CE6E8, "s02d");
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
    predicate = sub_800D6660(hazard_data, position_address);
    if (!predicate)
    {
        return 0;
    }
    first_value = r_s16(actor_address + 0xB8C);
    second_value = r_s16(actor_address + 0xB8E);
    third_value = r_s16(actor_address + 0xB90);
    result = sub_800D6318(hazard_data, position_address, first_value, second_value, third_value);
    if ((sint32)result < 0)
    {
        return result;
    }
    flags = r_u8(actor_address + 0xBA1) | 0x10;
    w_u8(actor_address + 0xBA1, flags);
    return flags;
}

uint32 sub_800CEB78(uint32 actor_address)
{
    uint32 record_address, record_flags, mode, direction, angle, frame_flag, actor_flag, result;
    sint32 current, target;

    FUNCTION_MARKER(0x800CEB78, "s02d");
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

static uint32 sub_800CE790_s02d(uint32 actor_address)
{
    uint32 result;

    FUNCTION_MARKER(0x800CE790, "s02d");
    w_u8(actor_address + 0xBA1, 0);
    sub_800CE364();
    if (r_u32(0x800E6260) == 1)
    {
        return 1;
    }
    result = sub_800CE2E0(actor_address);
    result = sub_800CE524(actor_address);
    return sub_800CE6E8(actor_address);
}

uint32 sub_800D1DE0(uint32 actor_address)
{
    uint32 predicate, frame, flags;

    FUNCTION_MARKER(0x800D1DE0, "s02d");
    if (r_s16(actor_address + 0xB24) == 3)
    {
        predicate = sub_800D03FC(actor_address);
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
        return sub_800D00F0(actor_address);
    }
    if (r_s32(actor_address + 0xB98) < 2)
    {
        return 1;
    }
    return sub_800CD6D4(actor_address);
}

uint32 sub_800D300C(uint32 actor_address)
{
    uint32 flags, result;

    FUNCTION_MARKER(0x800D300C, "s02d");
    if (sub_800D0C8C(actor_address))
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
        sub_800D00F0(actor_address);
    }
    flags = r_u8(actor_address + 0xBA1);
    if (flags & 0x10)
    {
        result = sub_800D0218(actor_address);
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

void sub_800E1BD0(uint32 packet_address, sint32 packet_count)
{
    FUNCTION_MARKER(0x800E1BD0, "s02d");
    if (packet_count > 0)
    {
        do
        {
            sub_800E4D80(packet_address);
            w_u8(packet_address + 4, 0x80);
            w_u8(packet_address + 5, 0x80);
            w_u8(packet_address + 6, 0x80);
            packet_count -= 1;
            packet_address += 0x28;
        } while (packet_count > 0);
    }
}

static uint32 sub_800CB4E8(uint32 actor_address, sint32 state)
{
    uint32 predicate, record_address, result;

    FUNCTION_MARKER(0x800CB4E8, "s02d");
    w_u16(actor_address + 0xB90, 0);
    if (state == 0)
    {
        w_u16(actor_address + 0x8E0, 0x15);
        sub_80036E78(actor_address + 0x9C, r_s16(0x800C5ADE), 0, 4);
    }
    predicate = sub_800C9D94(actor_address);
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
    w_u32(actor_address + 0x8EC, 0x800CA64C);
    w_u32(actor_address + 0x8F4, 0);
    w_u16(actor_address + 0x70, 0);
    w_u16(actor_address + 0x6C, 0);
    return sub_800371C4(actor_address + 0x9C, 0);
}

uint32 sub_800CC0B8(uint32 actor_address, sint32 state)
{
    uint32 flags, result;
    sint32 motion;

    FUNCTION_MARKER(0x800CC0B8, "s02d");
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
                motion = r_s16(0x800C5B08);
            }
            else
            {
                w_u16(actor_address + 0x8E0, 0x2C);
                motion = r_s16(0x800C5B0C);
            }
        }
        else if (r_s16(actor_address + 0xB5A) < 0x5A)
        {
            w_u16(actor_address + 0x8E0, 0x2B);
            motion = r_s16(0x800C5B0A);
        }
        else
        {
            w_u16(actor_address + 0x8E0, 0x2D);
            motion = r_s16(0x800C5B0E);
        }
        sub_80036E78(actor_address + 0x9C, motion, 0, 4);
    }
    result = r_s16(actor_address + 0xB6);
    if (result == 0)
    {
        return result;
    }
    w_u32(actor_address + 0x8EC, 0x800CA64C);
    w_u32(actor_address + 0x8F4, 0);
    w_u16(actor_address + 0x70, 0);
    w_u16(actor_address + 0x6C, 0);
    return sub_800371C4(actor_address + 0x9C, 0);
}

uint32 sub_800E23E8(uint32 actor_address, uint32 owner_value, uint32 source_value, uint32 side_length, uint32 mode)
{
    uint32 square, scaled, block_address, packet_address;
    sint32 packet_count;

    FUNCTION_MARKER(0x800E23E8, "s02d");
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
    sub_800E1BD0(packet_address, packet_count);
    block_address = r_u32(actor_address + 0x48);
    packet_address = r_u32(block_address + 0x3C);
    sub_800E1BD0(packet_address, packet_count);
    return 0;
}

static uint32 sub_800E24B4_s02d(uint32 owner_value, uint32 source_value, uint32 side_length, uint32 mode)
{
    uint32 actor_address, result;

    FUNCTION_MARKER(0x800E24B4, "s02d");
    actor_address = actor_new(3, 0x6C);
    if (actor_address == 0)
    {
        return actor_address;
    }
    actor_set_named(actor_address, 0x800E1FBC, 0x800E23B8, 0x800E60AC);
    result = sub_800E23E8(actor_address, owner_value, source_value, side_length, mode);
    if ((sint32)result < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x60, 1);
    result = string_code(0x800E60B8);
    w_u32(actor_address + 0x20, result);
    return actor_address;
}

uint32 sub_800CBD40(uint32 actor_address, sint32 state)
{
    uint32 flags, predicate, record_address, result;

    FUNCTION_MARKER(0x800CBD40, "s02d");
    flags = r_u32(actor_address + 0xB70);
    w_u16(actor_address + 0x8E6, 0);
    w_u16(actor_address + 0xB90, 0);
    w_u32(actor_address + 0xB70, flags | 8);
    if (state == 0)
    {
        w_u16(actor_address + 0x8E0, 0x20);
        sub_80036E78(actor_address + 0x9C, r_s16(0x800C5AF4), 0, 4);
    }
    predicate = sub_800C9D94(actor_address);
    if (predicate)
    {
        return predicate;
    }
    if (state == 10)
    {
        w_u32(actor_address + 0x8DC, 1);
        w_u16(actor_address + 0x8E0, 0x25);
        sub_80036E78(actor_address + 0x9C, r_s16(0x800C5AFE), 0, 4);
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
    w_u32(actor_address + 0x8EC, 0x800CBE88);
    w_u32(actor_address + 0x8F4, 0);
    w_u16(actor_address + 0x70, 0);
    w_u16(actor_address + 0x6C, 0);
    return sub_800371C4(actor_address + 0x9C, 0);
}

static uint32 sub_800C938C(uint32 actor_address)
{
    uint32 index, value, input_address, slot;
    sint32 count, direction;

    FUNCTION_MARKER(0x800C938C, "s02d");
    for (index = 0; index < 8; index += 1)
    {
        value = r_u16(0x800C5AA4 + index * 2);
        w_u32(actor_address + 0xBB0 + index * 4, value);
    }
    input_address = gcl_get_option(0x74);
    if (input_address)
    {
        count = (sint32)sub_800C9330(input_address, actor_address + 0xBB4);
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
    count = (sint32)sub_800C92D4(input_address, actor_address + 0xBD0);
    if (count < 5)
    {
        return 0;
    }
    preserve_result(0);
    return 0xFFFFFFFF;
}

uint32 sub_800CFED4(uint32 actor_address)
{
    uint32 substate;

    FUNCTION_MARKER(0x800CFED4, "s02d");
    if (r_u8(actor_address + 0xB7C) == 0xFF)
    {
        sub_800CFBC8_s02d(actor_address);
        w_u16(actor_address + 0xB20, 1);
        if (r_u32(0x800E6288) == 1)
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

uint32 sub_800D0254(uint32 actor_address)
{
    uint32 hazard_address, hazard_data, zone, prior_zone;
    sint32 distance;

    FUNCTION_MARKER(0x800D0254, "s02d");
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

uint32 sub_800CABE8(uint32 actor_address, sint32 state)
{
    uint32 record_address, record_flags, value, predicate, angle, height;

    FUNCTION_MARKER(0x800CABE8, "s02d");
    record_address = r_u32(actor_address + 0x900);
    record_flags = r_u16(record_address);
    value = r_u32(0x800E623C);
    w_u16(record_address, record_flags | 0x9F);
    w_u16(actor_address + 0xB90, value);
    if (state == 0)
    {
        w_u16(actor_address + 0x8E0, 0xD);
        sub_80036E78(actor_address + 0x9C, r_s16(0x800C5ACE), 0, 4);
    }
    predicate = sub_800C9D94(actor_address);
    if (predicate)
    {
        return predicate;
    }
    if (!(r_u32(actor_address + 0xB38) & 0x2000000))
    {
        w_u32(actor_address + 0x8EC, 0x800CA64C);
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

uint32 sub_800CFE34(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CFE34, "s02d");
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

static uint32 sub_800CCEE8(uint32 actor_address, sint32 state)
{
    uint32 result, resource_address;

    FUNCTION_MARKER(0x800CCEE8, "s02d");
    if (state == 0)
    {
        w_u16(actor_address + 0x8E2, 10);
        sub_80036ED8(actor_address + 0x9C, r_s16(0x800C5AC8), 0, 4, 0x3FE);
    }
    if (!(r_u32(actor_address + 0xB38) & 2))
    {
        w_u16(actor_address + 0x8E2, 0);
        result = sub_80036ED8(actor_address + 0x9C, r_s16(0x800C5AB4), 0, 4, 0);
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

uint32 sub_800D31F0(uint32 actor_address)
{
    sint32 substate;
    uint32 flags;

    FUNCTION_MARKER(0x800D31F0, "s02d");
    substate = r_s16(actor_address + 0xB24);
    if (substate == 0x20)
    {
        sub_800CDC98(actor_address);
    }
    else if (substate == 0x21)
    {
        sub_800D1C80(actor_address);
    }
    else if (substate == 0x22)
    {
        sub_800D1D0C(actor_address);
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
        return sub_800D00F0(actor_address);
    }
    if (flags & 0x10)
    {
        return sub_800D0218(actor_address);
    }
    if (flags & 4)
    {
        return sub_800CD890(actor_address);
    }
    return 0;
}

uint32 sub_800CAF4C(uint32 actor_address, sint32 state)
{
    uint32 record_address, record_flags, value, flags, callback_address, reset_motion, angle, height;
    sint32 motion;

    FUNCTION_MARKER(0x800CAF4C, "s02d");
    record_address = r_u32(actor_address + 0x900);
    record_flags = r_u16(record_address);
    value = r_u32(0x800E623C);
    w_u16(record_address, record_flags | 0x9F);
    flags = r_u32(actor_address + 0xB38);
    w_u16(actor_address + 0xB90, value);
    if (state == 0)
    {
        if (flags & 0x10000)
        {
            w_u16(actor_address + 0x8E0, 3);
            motion = r_s16(0x800C5ABA);
        }
        else
        {
            w_u16(actor_address + 0x8E0, 5);
            motion = r_s16(0x800C5ABE);
        }
        sub_80036E78(actor_address + 0x9C, motion, 0, 4);
        sub_800371C4(actor_address + 0x9C, actor_address + 0x724);
    }
    sub_800CA1EC(actor_address);
    if (sub_800C9D94(actor_address))
    {
        return 0x30000;
    }
    reset_motion = 0;
    if (!(flags & 0x30000))
    {
        callback_address = 0x800CA64C;
        reset_motion = 1;
    }
    else if (flags & 0x40000)
    {
        callback_address = 0x800CB0DC;
    }
    else if (flags & 0x80000)
    {
        callback_address = 0x800CB1A8;
    }
    else if (flags & 0x100000)
    {
        callback_address = 0x800CB1B0;
        reset_motion = 1;
    }
    else if (flags & 0x200000)
    {
        callback_address = 0x800CB400;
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

uint32 sub_800C9468(uint32 actor_address)
{
    uint32 input_address;
    sint32 count;

    FUNCTION_MARKER(0x800C9468, "s02d");
    w_u8(actor_address + 0xC34, 0);
    input_address = gcl_get_option(0x6A);
    if (input_address == 0)
    {
        return 0;
    }
    count = (sint32)sub_800C9278(input_address, actor_address + 0xC35);
    if (count >= 8)
    {
        preserve_result(0);
        return 0xFFFFFFFF;
    }
    w_u8(actor_address + 0xC34, count);
    return 0;
}

static uint32 sub_800CAB08(uint32 actor_address, sint32 state)
{
    uint32 record_address, record_flags, value, predicate, angle, height;

    FUNCTION_MARKER(0x800CAB08, "s02d");
    record_address = r_u32(actor_address + 0x900);
    record_flags = r_u16(record_address);
    value = r_u32(0x800E623C);
    w_u16(record_address, record_flags | 0x9F);
    w_u16(actor_address + 0xB90, value);
    if (state == 0)
    {
        w_u16(actor_address + 0x8E0, 0x10);
        sub_80036E78(actor_address + 0x9C, r_s16(0x800C5AD4), 0, 4);
    }
    predicate = sub_800C9D94(actor_address);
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
    w_u32(actor_address + 0x8EC, 0x800CA64C);
    w_u32(actor_address + 0x8F4, 0);
    w_u16(actor_address + 0x70, 0);
    w_u16(actor_address + 0x6C, 0);
    return sub_800371C4(actor_address + 0x9C, 0);
}

uint32 sub_800CFF78(uint32 actor_address)
{
    uint32 sentinel, substate;

    FUNCTION_MARKER(0x800CFF78, "s02d");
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

uint32 sub_800CB0DC(uint32 actor_address, sint32 state)
{
    uint32 record_address, record_flags, value, angle, predicate;

    FUNCTION_MARKER(0x800CB0DC, "s02d");
    record_address = r_u32(actor_address + 0x900);
    record_flags = r_u16(record_address);
    value = r_u32(0x800E623C);
    w_u16(record_address, record_flags | 0x9F);
    w_u16(actor_address + 0xB90, value);
    if (state == 0)
    {
        w_u16(actor_address + 0x8E0, 4);
        sub_80036E78(actor_address + 0x9C, r_s16(0x800C5ABC), 0, 0);
        sub_800CE1D4(actor_address, 3);
        sub_800371C4(actor_address + 0x9C, actor_address + 0x724);
    }
    sub_800CA1EC(actor_address);
    angle = r_u32(actor_address + 0xC28);
    w_u16(actor_address + 0x6E, angle);
    predicate = sub_800C9D94(actor_address);
    if (predicate)
    {
        return predicate;
    }
    w_u32(actor_address + 0x8EC, 0x800CAF4C);
    w_u32(actor_address + 0x8F4, 0);
    w_u16(actor_address + 0x70, 0);
    w_u16(actor_address + 0x6C, 0);
    w_u16(actor_address + 0x64, 0);
    w_u16(actor_address + 0x68, 0);
    return 0x800CAF4C;
}

uint32 sub_800D00F0(uint32 actor_address)
{
    sint32 mode;
    uint32 flags, result;

    FUNCTION_MARKER(0x800D00F0, "s02d");
    mode = r_s32(0x800AE1A4);
    if (mode == 5)
    {
        w_u16(actor_address + 0xB22, 1);
        result = 8;
        w_u16(actor_address + 0xB24, result);
    }
    else if (mode == 200)
    {
        sub_800CF724(actor_address);
        sub_800D3858();
        flags = r_u32(actor_address + 0xB70);
        w_u16(actor_address + 0xB22, 1);
        result = (flags & 0x10) ? 0xF : 6;
        w_u16(actor_address + 0xB24, result);
    }
    else if (mode == 0xFF)
    {
        sub_800CF724(actor_address);
        sub_800D3858();
        w_u16(actor_address + 0xB22, 7);
        result = 0x10;
        w_u16(actor_address + 0xB24, result);
    }
    else
    {
        sub_800CF724(actor_address);
        flags = r_u32(actor_address + 0xB70);
        w_u16(actor_address + 0xB22, 1);
        result = (flags & 0x10) ? 0xE : 5;
        w_u16(actor_address + 0xB24, result);
        w_u8(actor_address + 0xB9C, 0);
    }
    w_u32(actor_address + 0xB28, 0);
    return result;
}

uint32 sub_800C8AD4(uint32 actor_address)
{
    uint32 object_address, selection_address, previous_state, flags, output_address, hazard_address, mask, visible;

    FUNCTION_MARKER(0x800C8AD4, "s02d");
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

static uint32 sub_800D0658_s02d(uint32 actor_address)
{
    uint32 resource_address, data_address, table_address, descriptor_address, selector;
    uint32 source_address, source_tail, destination_address, index, value, zone;
    uint32 address, left_address, lane, left_word, right_word, mask, first_word, second_word;
    sint32 count, limit;

    FUNCTION_MARKER(0x800D0658, "s02d");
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

static uint32 sub_800D0014_s02d(uint32 actor_address)
{
    uint32 result, sentinel, hazard_address, hazard_data, predicate, can_move;

    FUNCTION_MARKER(0x800D0014, "s02d");
    w_u32(0x800E6288, 0);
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

uint32 sub_800D2A4C(uint32 actor_address)
{
    sint32 substate;
    uint32 predicate, selection;

    FUNCTION_MARKER(0x800D2A4C, "s02d");
    substate = r_s16(actor_address + 0xB24);
    if (substate == 0xE)
    {
        predicate = sub_800D0A08(actor_address);
        if (predicate == 0)
        {
            return predicate;
        }
        sub_800CD760(actor_address);
        selection = r_u32(0x800E6260) ? 0xF6 : 0xF0;
        w_u16(actor_address + 0xB4A, selection);
        w_u32(actor_address + 0xB98, 0xFF);
        return sub_800D37F4();
    }
    if (substate == 0x10)
    {
        predicate = sub_800D0AA0(actor_address);
        if (predicate == 0)
        {
            return predicate;
        }
        if (r_s16(0x800E63C8) < 2)
        {
            sub_800CFF78(actor_address);
        }
        else
        {
            sub_800D37F4();
            sub_800CFED4(actor_address);
        }
        w_u32(actor_address + 0xB98, 0xFF);
        return 0xFF;
    }
    if (substate == 0x11)
    {
        sub_800D37F4();
        sub_800CFE34(actor_address);
        w_u16(actor_address + 0xB4A, 0xF6);
        w_u32(actor_address + 0xB98, 0xFF);
        return 0xFF;
    }
    return substate < 0x11 ? 0xE : 0x11;
}
