#include "vr05.h"
#include "../batch.h"
#include <stdlib.h>
#include <string.h>

uint32 sub_800D98F4(uint32 option)
{
    FUNCTION_MARKER(0x800D98F4, "vr05");
    return gcl_option_integer_or(option & 0xFF, 0);
}

uint32 sub_800D9918(uint32 option, uint32 default_value)
{
    uint32 parameter_address;

    FUNCTION_MARKER(0x800D9918, "vr05");
    parameter_address = gcl_get_option(option & 0xFF);
    if (parameter_address)
        return gcl_parameter_to_int(parameter_address) & 0xFFFF;
    return default_value & 0xFFFF;
}

uint32 sub_800D9960(uint32 option)
{
    FUNCTION_MARKER(0x800D9960, "vr05");
    return sub_800D9918(option & 0xFF, 0) & 0xFFFF;
}

uint32 sub_800D9984(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address)
{
    uint32 parameter_address;

    FUNCTION_MARKER(0x800D9984, "vr05");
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

uint32 sub_800D9A04(uint32 option, uint32 vector_address)
{
    FUNCTION_MARKER(0x800D9A04, "vr05");
    return sub_800D9984(option & 0xFF, 0, 0, 0, vector_address);
}

uint32 sub_800D472C(void)
{
    FUNCTION_MARKER(0x800D472C, "vr05");
    return r_u32(0x800E4868);
}

uint32 sub_800D9A34(uint32 message_id, uint32 candidate_count, uint32 codes_address)
{
    uint32 message_storage;
    uint32 message_address;
    uint32 remaining;
    uint32 code;
    uint32 index;
    uint32 result;

    FUNCTION_MARKER(0x800D9A34, "vr05");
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
                w_u32(0x800E49F8, r_u16(message_address + 6));
            }
        }
        --remaining;
        message_address += 20;
    }
    return result;
}

uint32 sub_800D9B24(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address)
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

    FUNCTION_MARKER(0x800D9B24, "vr05");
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

uint32 sub_800D9DE4(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result)
{
    uint32 entry_address;
    uint32 index;
    uint32 resource_address;
    uint32 result;

    FUNCTION_MARKER(0x800D9DE4, "vr05");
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

sint32 sub_800DA938(uint32 actor_address, uint32 flags, uint32 duration)
{
    uint32 packets_address;
    uint32 draw_mode;
    uint32 first_word;
    uint32 second_word;
    uint32 third_word;
    uint32 fourth_word;
    uint32 brightness;

    FUNCTION_MARKER(0x800DA938, "vr05");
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

uint32 sub_800DA6AC(uint32 actor_address)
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

    FUNCTION_MARKER(0x800DA6AC, "vr05");
    if (r_u32(0x800AE0A8) == 0)
    {
        message = sub_800D9A34(r_u16(actor_address + 0x20), 2, 0x800C5D6C);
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

uint32 sub_800DAA64(uint32 flags, uint32 duration)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800DAA64, "vr05");
    actor_address = actor_new(3, 60);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800DA6AC, 0x800DA908, 0x800E43BC);
    if (sub_800DA938(actor_address, flags, duration) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, 0x62FE);
    return actor_address;
}

uint32 sub_800DAB04(uint32 message_id)
{
    uint32 actor_address;
    uint32 flags;
    uint32 duration;

    FUNCTION_MARKER(0x800DAB04, "vr05");
    actor_address = actor_new(3, 60);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800DA6AC, 0x800DA908, 0x800E43BC);
    flags = sub_800D98F4(109);
    duration = sub_800D98F4(115);
    if (sub_800DA938(actor_address, flags, duration) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, message_id);
    return actor_address;
}

uint32 sub_800D6854(uint32 unused_parameter, uint32 vector_address)
{
    uint32 count;
    uint32 parameter_address;

    FUNCTION_MARKER(0x800D6854, "vr05");
    count = 0;
    while ((parameter_address = gcl_next_parameter()) != 0)
    {
        gcl_parameter_to_vector(parameter_address, vector_address);
        vector_address += 8;
        ++count;
    }
    return count;
}

void sub_800E280C(uint32 actor_address)
{
    uint32 previous_address;
    uint32 current_address;
    uint32 output_address;
    uint32 first;
    uint32 second;
    sint32 count;
    sint32 value;

    FUNCTION_MARKER(0x800E280C, "vr05");
    previous_address = 0x800C6316;
    count = r_s16(0x800C6314);
    w_u16(0x1F800004, 0);
    output_address = actor_address + 0x1CF8;
    current_address = 0x800C631C;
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

uint32 sub_800D1BF8(uint32 value, uint32 incoming_result)
{
    FUNCTION_MARKER(0x800D1BF8, "vr05");
    w_u32(0x800E47FC, value);
    return incoming_result;
}

uint32 sub_800D67C0(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D67C0, "vr05");
    actor_address = actor_new(5, 0x2C);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800D6554, 0x800D65F0, 0x800E4320);
    if ((sint32)sub_800D66B8(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D5A38(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D5A38, "vr05");
    actor_address = actor_new(4, 0xBC);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800D55CC, 0x800D5804, 0x800E42A4);
    if ((sint32)sub_800D58AC(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D8D70(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D8D70, "vr05");
    actor_address = actor_new(5, 0x14C);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800D8B60, 0x800D8C14, 0x800E4380);
    if ((sint32)sub_800D8C54(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D8C54(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 value, primitive_address, hash, texture, first_packet, second_packet;
    uint32 a, b, c, d;

    FUNCTION_MARKER(0x800D8C54, "vr05");
    value = r_u32(0x800AE130);
    w_u32(actor_address + 0x20, value);
    sub_800D88E8(actor_address + 0x28, 8, context);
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
    hash = string_code(0x800E4378);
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

uint32 sub_800DA618(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800DA618, "vr05");
    actor_address = actor_new(1, 0x48);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800DA384, 0x800DA458, 0x800E43B0);
    if ((sint32)sub_800DA4A4(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D5FEC(uint32 actor_address)
{
    FUNCTION_MARKER(0x800D5FEC, "vr05");
    return sub_800CB064(actor_address);
}

uint32 sub_800C7734(uint32 actor_address, uint32 incoming_result)
{
    FUNCTION_MARKER(0x800C7734, "vr05");
    return sub_800C6B5C(actor_address, incoming_result);
}

uint32 sub_800C6D84(uint32 actor_address)
{
    uint32 count_word, message_address, code, pointer, offset, result;
    sint32 remaining;
    sint16 position[3];

    FUNCTION_MARKER(0x800C6D84, "vr05");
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
            if (r_u32(0x800E473C + offset) == 2)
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

uint32 sub_800C6FA4(uint32 actor_address)
{
    FUNCTION_MARKER(0x800C6FA4, "vr05");
    sub_800C6D84(actor_address);
    return sub_800C63C4(actor_address);
}

uint32 sub_800E10E4(void)
{
    uint32 descriptor[6];
    uint32 pixels_address, first, second, bytes;
    uint32 *pixels;
    sint32 width, height;
    PSX_RECT *texture_rectangle;
    PSX_RECT palette_rectangle;

    FUNCTION_MARKER(0x800E10E4, "vr05");
    lookup_texture_resource(descriptor, 43, 42);
    pixels_address = descriptor[0];
    width = r_s16(0x800C630C);
    height = r_s16(0x800C630E);
    bytes = width > 0 && height > 0 ? (uint32)width * (uint32)height * 2 : 0;
    bytes = (bytes + 3) & ~3u;
    texture_rectangle = (PSX_RECT *)psx_addr(0x800C6308, 8);
    pixels = (uint32 *)psx_addr(pixels_address, bytes);
    LoadImagePSX(texture_rectangle, pixels);
    first = r_u32(0x800C6308);
    first = r_u32(0x800C6308);
    second = r_u32(0x800C630C);
    second = r_u32(0x800C630C);
    palette_rectangle.x = (sint16)first;
    palette_rectangle.y = (sint16)(first >> 16);
    palette_rectangle.w = (sint16)second;
    palette_rectangle.h = (sint16)(second >> 16);
    pixels_address = descriptor[1];
    height = r_u16(0x800C630E);
    palette_rectangle.w = 16;
    palette_rectangle.h = 1;
    palette_rectangle.y = (sint16)((uint16)palette_rectangle.y + (uint32)height);
    pixels = (uint32 *)psx_addr(pixels_address, 32);
    LoadImagePSX(&palette_rectangle, pixels);
    return ((uint32)(sint32)palette_rectangle.y << 6) | (((uint16)palette_rectangle.x >> 4) & 0x3F);
}

uint64 sub_800E2BD8(uint32 actor_address)
{
    uint32 index;
    uint32 first;
    uint32 second;
    uint32 address;
    uint32 lane;

    FUNCTION_MARKER(0x800E2BD8, "vr05");
    for (index = 0; index < 4; ++index)
    {
        initialize_menu_texture_pair(0x800C6820 + index * 120, 0, 0);
    }
    w_u16(actor_address + 0x24, 0);
    w_u16(actor_address + 0x22, 3);
    w_u16(actor_address + 0x20, 0);
    first = r_u32(0x800C6838);
    first = r_u32(0x800C6838);
    second = r_u32(0x800C683C);
    second = r_u32(0x800C683C);
    address = actor_address + 0x3B;
    lane = address & 3;
    w_masked_u32(address & 0xFFFFFFFC, first >> ((3 - lane) * 8), (1 << (lane + 1)) - 1);
    address = actor_address + 0x38;
    lane = address & 3;
    w_masked_u32(address & 0xFFFFFFFC, first << (lane * 8), (0xF << lane) & 0xF);
    address = actor_address + 0x3F;
    lane = address & 3;
    w_masked_u32(address & 0xFFFFFFFC, second >> ((3 - lane) * 8), (1 << (lane + 1)) - 1);
    address = actor_address + 0x3C;
    lane = address & 3;
    w_masked_u32(address & 0xFFFFFFFC, second << (lane * 8), (0xF << lane) & 0xF);
    return ((uint64)second << 32) | first;
}

uint32 sub_800E3264(uint32 owner_address, uint32 script_address)
{
    uint32 actor_address;
    uint32 flags;

    FUNCTION_MARKER(0x800E3264, "vr05");
    flags = r_u32(0x800ADB44);
    w_u32(0x800ADB44, flags | 0x4000);
    actor_address = actor_new(3, 788);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800E2C70, 0x800E30E8, 0x800E4568);
    if ((sint32)sub_800E30F0(actor_address, script_address) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 40, owner_address);
    return actor_address;
}

uint32 sub_800DBBC8(uint32 actor_address, uint32 texture_hash, uint32 packet_address, uint32 x, uint32 y)
{
    uint32 texture_address;
    uint32 page;
    uint32 coordinate;
    uint32 color_index;
    uint32 color;
    uint32 blue;
    uint32 palette;

    FUNCTION_MARKER(0x800DBBC8, "vr05");
    texture_address = find_texture(texture_hash);
    page = r_u16(texture_address + 4);
    w_u32(packet_address, 0x05000000);
    w_u8(packet_address + 11, 0x64);
    w_u32(packet_address + 4, (page & 0x9FF) | 0xE1000200);
    coordinate = r_u8(texture_address + 8);
    w_u8(packet_address + 16, coordinate);
    coordinate = r_u8(texture_address + 9);
    w_u8(packet_address + 17, coordinate);
    color_index = r_u32(actor_address + 0x80);
    color = r_u32(0x800C5D74 + color_index * 12);
    w_u8(packet_address + 8, color);
    color_index = r_u32(actor_address + 0x80);
    color = r_u32(0x800C5D78 + color_index * 12);
    w_u8(packet_address + 9, color);
    color_index = r_u32(actor_address + 0x80);
    blue = r_u32(0x800C5D7C + color_index * 12);
    w_u16(packet_address + 20, 160);
    w_u16(packet_address + 12, x);
    w_u16(packet_address + 14, y);
    w_u16(packet_address + 22, 224);
    w_u8(packet_address + 10, blue);
    palette = r_u16(texture_address + 6);
    w_u16(packet_address + 18, palette);
    return palette;
}

uint32 sub_800DBCF0(uint32 actor_address)
{
    uint32 index;
    uint32 coordinate_address;
    uint32 coordinate;
    uint32 packet_address;
    uint32 name_address;
    uint32 texture_hash;
    uint32 next;
    uint32 side;
    uint32 quotient;
    uint32 product;

    FUNCTION_MARKER(0x800DBCF0, "vr05");
    coordinate_address = actor_address + 0x30;
    for (index = 0; index < 3; ++index)
    {
        coordinate = r_u16(coordinate_address);
        w_u16(coordinate_address, coordinate - 1);
        coordinate_address += 24;
    }
    if (r_u32(actor_address + 0x6C) != 160)
    {
        return 160;
    }
    index = r_u32(actor_address + 0x74);
    side = r_u32(actor_address + 0x70);
    packet_address = actor_address + index * 24 + 0x24;
    name_address = side ? 0x800E441C : 0x800E4428;
    texture_hash = string_code(name_address);
    sub_800DBBC8(actor_address, texture_hash, packet_address, 160, 0xFFFFFF90);
    next = r_u32(actor_address + 0x74) + 1;
    w_u32(actor_address + 0x6C, 0);
    side = r_u32(actor_address + 0x70);
    w_u32(actor_address + 0x70, (side + 1) & 1);
    quotient = (uint32)((sint32)next / 3);
    product = quotient * 3;
    w_u32(actor_address + 0x74, next - product);
    return product;
}

uint32 sub_800DBDEC(uint32 actor_address)
{
    uint32 result;
    uint32 frame;
    uint32 primitive_address;
    uint32 source_address;
    uint32 destination_address;
    uint32 index;
    uint32 word0;
    uint32 word1;
    uint32 word2;
    uint32 word3;

    FUNCTION_MARKER(0x800DBDEC, "vr05");
    sub_800DBCF0(actor_address);
    result = r_u32(actor_address + 0x7C);
    if (result != 0)
    {
        return result;
    }
    frame = r_u32(0x800AE0A0);
    primitive_address = r_u32(actor_address + 0x20);
    destination_address = r_u32(primitive_address + (frame << 2) + 0x40);
    source_address = actor_address + 0x24;
    for (index = 0; index < 3; ++index)
    {
        word0 = r_u32(source_address);
        word1 = r_u32(source_address + 4);
        word2 = r_u32(source_address + 8);
        word3 = r_u32(source_address + 12);
        w_u32(destination_address, word0);
        w_u32(destination_address + 4, word1);
        w_u32(destination_address + 8, word2);
        w_u32(destination_address + 12, word3);
        word0 = r_u32(source_address + 16);
        word1 = r_u32(source_address + 20);
        w_u32(destination_address + 16, word0);
        w_u32(destination_address + 20, word1);
        w_u16(destination_address, 0xE800);
        destination_address += 24;
        source_address += 24;
    }
    result = r_u32(actor_address + 0x6C) + 1;
    w_u32(actor_address + 0x6C, result);
    return result;
}

uint32 sub_800DC270(uint32 actor_address)
{
    uint32 step;
    uint32 first_texture;
    uint32 first_v_texture;
    uint32 second_u_texture;
    uint32 texture;
    uint32 red;
    uint32 green;
    uint32 blue;
    uint32 u;
    uint32 v;
    uint32 final_v;
    uint32 frame;

    FUNCTION_MARKER(0x800DC270, "vr05");
    step = (uint32)(r_s32(actor_address + 0xCC) / 2);
    sub_800DC0A0(actor_address);
    first_texture = r_u32(actor_address + 0xC4);
    first_v_texture = r_u32(actor_address + 0xC4);
    red = r_u32(actor_address + 0xD8);
    green = r_u32(actor_address + 0xDC);
    blue = r_u32(actor_address + 0xE0);
    u = r_u8(first_texture + 8);
    second_u_texture = r_u32(actor_address + 0xC4);
    w_u8(actor_address + 0x40, u + step);
    w_u8(actor_address + 0x30, u + step);
    v = r_u8(first_v_texture + 9);
    texture = r_u32(actor_address + 0xC4);
    w_u8(actor_address + 0x39, v + step);
    w_u8(actor_address + 0x31, v + step);
    u = r_u8(texture + 8);
    v = r_u8(texture + 9);
    w_u8(actor_address + 0x28, red);
    w_u8(actor_address + 0x29, green);
    w_u8(actor_address + 0x2A, blue);
    w_u8(actor_address + 0x48, u - 97);
    w_u8(actor_address + 0x38, u - 97);
    w_u8(actor_address + 0x49, v + 111);
    w_u8(actor_address + 0x41, v + 111);
    u = r_u8(second_u_texture + 8);
    w_u8(actor_address + 0x61, 112);
    w_u8(actor_address + 0x59, 112);
    texture = r_u32(actor_address + 0xC4);
    w_u8(actor_address + 0x68, u + step);
    w_u8(actor_address + 0x58, u + step);
    u = r_u8(texture + 8);
    w_u8(actor_address + 0x71, 223 - step);
    w_u8(actor_address + 0x69, 223 - step);
    w_u8(actor_address + 0x70, u - 97);
    w_u8(actor_address + 0x60, u - 97);
    w_u8(actor_address + 0x50, red);
    texture = r_u32(actor_address + 0xC8);
    w_u8(actor_address + 0x51, green);
    w_u8(actor_address + 0x52, blue);
    w_u8(actor_address + 0x90, 0);
    w_u8(actor_address + 0x80, 0);
    v = r_u8(texture + 9);
    w_u8(actor_address + 0x89, v + step);
    w_u8(actor_address + 0x81, v + step);
    texture = r_u32(actor_address + 0xC8);
    final_v = r_u8(texture + 9);
    w_u8(actor_address + 0x98, 159 - step);
    w_u8(actor_address + 0x88, 159 - step);
    w_u8(actor_address + 0xC0, 159 - step);
    w_u8(actor_address + 0xB0, 159 - step);
    frame = r_u32(actor_address + 0xCC);
    w_u8(actor_address + 0x78, red);
    w_u8(actor_address + 0x79, green);
    w_u8(actor_address + 0x7A, blue);
    w_u8(actor_address + 0xB8, 0);
    w_u8(actor_address + 0xA8, 0);
    w_u8(actor_address + 0xB1, 0);
    w_u8(actor_address + 0xA9, 0);
    w_u8(actor_address + 0xC1, 111 - step);
    w_u8(actor_address + 0xB9, 111 - step);
    w_u8(actor_address + 0xA0, red);
    w_u8(actor_address + 0xA1, green);
    w_u8(actor_address + 0xA2, blue);
    w_u8(actor_address + 0x99, final_v + 111);
    w_u8(actor_address + 0x91, final_v + 111);
    if (frame == 177)
    {
        w_u32(actor_address + 0xCC, 0);
    }
    return 177;
}

uint32 sub_800DC3FC(uint32 actor_address)
{
    uint32 frame;
    uint32 primitive_address;
    uint32 source_address;
    uint32 destination_address;
    uint32 quad;
    uint32 group;
    uint32 offset;
    uint32 word0;
    uint32 word1;
    uint32 word2;
    uint32 word3;
    uint32 result;

    FUNCTION_MARKER(0x800DC3FC, "vr05");
    sub_800DC270(actor_address);
    frame = r_u32(0x800AE0A0);
    primitive_address = r_u32(actor_address + 0x20);
    destination_address = r_u32(primitive_address + (frame << 2) + 0x40);
    source_address = actor_address + 0x24;
    for (quad = 0; quad < 4; ++quad)
    {
        for (group = 0; group < 2; ++group)
        {
            offset = group * 16;
            word0 = r_u32(source_address + offset);
            word1 = r_u32(source_address + offset + 4);
            word2 = r_u32(source_address + offset + 8);
            word3 = r_u32(source_address + offset + 12);
            w_u32(destination_address + offset, word0);
            w_u32(destination_address + offset + 4, word1);
            w_u32(destination_address + offset + 8, word2);
            w_u32(destination_address + offset + 12, word3);
        }
        word0 = r_u32(source_address + 32);
        word1 = r_u32(source_address + 36);
        w_u32(destination_address + 32, word0);
        w_u32(destination_address + 36, word1);
        w_u16(destination_address, 0xE7FF);
        destination_address += 40;
        source_address += 40;
    }
    result = r_u32(actor_address + 0xCC) + 1;
    w_u32(actor_address + 0xCC, result);
    return result;
}

uint32 sub_800DC0A0(uint32 actor_address)
{
    FUNCTION_MARKER(0x800DC0A0, "vr05");
    uint32 sequence;
    uint32 next;
    uint32 current_color;
    uint32 next_color;
    uint32 current_offset;
    uint32 next_offset;
    uint32 component;
    uint32 palette;
    uint32 phase;
    uint32 table_address;
    uint32 first;
    uint32 second;
    uint32 weighted;
    uint32 color;
    uint32 frame;
    uint32 result;

    sequence = r_u32(actor_address + 0xE4);
    next = sequence + 1;
    current_color = r_u32(0x800C5E34 + (sequence << 2));
    next = (uint32)((sint32)next % 4);
    next_color = r_u32(0x800C5E34 + (next << 2));
    current_offset = current_color * 12;
    next_offset = next_color * 12;
    for (component = 0; component < 3; ++component)
    {
        palette = r_u32(actor_address + 0xD4);
        phase = r_u32(actor_address + 0xD0);
        table_address = 0x800C5DA4 + palette * 36;
        first = r_u32(table_address + current_offset + component * 4);
        first *= 900 - phase;
        second = r_u32(table_address + next_offset + component * 4);
        weighted = first + second * phase;
        color = (uint32)((sint32)weighted / 900);
        w_u32(actor_address + 0xD8 + component * 4, color);
        frame = r_u32(actor_address + 0xCC);
        if ((sint32)frame < 30)
        {
            weighted = color * frame;
            w_u32(actor_address + 0xD8 + component * 4, (uint32)((sint32)weighted / 30));
        }
        else if ((sint32)frame >= 148)
        {
            weighted = color * (177 - frame);
            w_u32(actor_address + 0xD8 + component * 4, (uint32)((sint32)weighted / 30));
        }
    }
    phase = r_u32(actor_address + 0xD0) + 1;
    w_u32(actor_address + 0xD0, phase);
    if ((sint32)phase < 901)
    {
        return 1;
    }
    sequence = r_u32(actor_address + 0xE4);
    w_u32(actor_address + 0xD0, 0);
    result = (uint32)((sint32)(sequence + 1) % 4);
    w_u32(actor_address + 0xE4, result);
    return result;
}

uint32 sub_800DC5D0(uint32 actor_address, uint32 script_address)
{
    uint32 parameter_address;
    uint32 primitive_address;
    uint32 texture_hash;
    uint32 texture_address;
    uint32 frame;
    uint32 source_address;
    uint32 packet_address;
    uint32 packet;
    uint32 group;
    uint32 offset;
    uint32 first;
    uint32 second;
    uint32 third;
    uint32 fourth;

    FUNCTION_MARKER(0x800DC5D0, "vr05");
    w_u32(0x800AE130, script_address);
    parameter_address = gcl_get_option(116);
    if (parameter_address)
    {
        w_u32(actor_address + 0xD4, gcl_parameter_to_int(parameter_address));
    }
    else
    {
        w_u32(actor_address + 0xD4, 0);
    }
    primitive_address = graphics_new_primitive(0x812, 4, 0, 0, 0);
    if (primitive_address)
    {
        graphics_queue_primitive(primitive_address);
        w_u16(primitive_address + 0x28, r_u32(0x800AE130));
    }
    w_u32(actor_address + 0x20, primitive_address);
    texture_hash = string_code(0x800E4440);
    texture_address = find_texture(texture_hash);
    w_u32(actor_address + 0xC4, texture_address);
    texture_hash = string_code(0x800E444C);
    texture_address = find_texture(texture_hash);
    w_u32(actor_address + 0xC8, texture_address);
    texture_address = r_u32(actor_address + 0xC4);
    build_texture_quad(actor_address, texture_address, actor_address + 0x24, 0, 0, 159, 111, 0xFFFFFF60, 0xFFFFFF90);
    texture_address = r_u32(actor_address + 0xC4);
    build_texture_quad(actor_address, texture_address, actor_address + 0x4C, 0, 112, 159, 111, 0xFFFFFF60, 0);
    texture_address = r_u32(actor_address + 0xC8);
    build_texture_quad(actor_address, texture_address, actor_address + 0x74, 0, 0, 159, 111, 0, 0xFFFFFF90);
    texture_address = r_u32(actor_address + 0xC8);
    build_texture_quad(actor_address, texture_address, actor_address + 0x9C, 0, 112, 159, 111, 0, 0);
    frame = r_u32(0x800AE0A0);
    primitive_address = r_u32(actor_address + 0x20);
    w_u32(actor_address + 0xCC, 0);
    packet_address = r_u32(primitive_address + 0x40 + (frame << 2));
    source_address = actor_address + 0x24;
    for (packet = 0; packet < 4; ++packet)
    {
        for (group = 0; group < 2; ++group)
        {
            offset = group * 16;
            first = r_u32(source_address + offset);
            second = r_u32(source_address + offset + 4);
            third = r_u32(source_address + offset + 8);
            fourth = r_u32(source_address + offset + 12);
            w_u32(packet_address + offset, first);
            w_u32(packet_address + offset + 4, second);
            w_u32(packet_address + offset + 8, third);
            w_u32(packet_address + offset + 12, fourth);
        }
        first = r_u32(source_address + 32);
        second = r_u32(source_address + 36);
        w_u32(packet_address + 32, first);
        w_u32(packet_address + 36, second);
        w_u16(packet_address, 0xE7FF);
        packet_address += 40;
        source_address += 40;
    }
    return 0;
}

uint32 sub_800DBEDC(uint32 actor_address, uint32 script_address)
{
    uint32 primitive_address;
    uint32 parameter_address;
    uint32 texture_hash;
    uint32 script;

    FUNCTION_MARKER(0x800DBEDC, "vr05");
    w_u32(0x800AE130, script_address);
    configure_custom_primitive(24, 2, 12, 0);
    primitive_address = graphics_new_primitive(0x817, 3, 0, 0, 0);
    if (primitive_address != 0)
    {
        graphics_queue_primitive(primitive_address);
        script = r_u32(0x800AE130);
        w_u16(primitive_address + 0x28, script);
    }
    w_u32(actor_address + 0x20, primitive_address);
    w_u32(actor_address + 0x7C, 0);
    parameter_address = gcl_get_option(116);
    if (parameter_address != 0)
    {
        w_u32(actor_address + 0x80, gcl_parameter_to_int(parameter_address));
    }
    else
    {
        w_u32(actor_address + 0x80, 0);
    }
    texture_hash = string_code(0x800E4428);
    sub_800DBBC8(actor_address, texture_hash, actor_address + 0x24, 0xFFFFFF60, 0xFFFFFF90);
    texture_hash = string_code(0x800E441C);
    sub_800DBBC8(actor_address, texture_hash, actor_address + 0x3C, 0, 0xFFFFFF90);
    texture_hash = string_code(0x800E4428);
    sub_800DBBC8(actor_address, texture_hash, actor_address + 0x54, 160, 0xFFFFFF90);
    return 0;
}

uint32 sub_800DC01C(uint32 unused_argument, uint32 script_address)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800DC01C, "vr05");
    (void)unused_argument;
    actor_address = actor_new(3, 152);
    if (actor_address == 0)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800DBDEC, 0x800DBE9C, 0x800E4434);
    if ((sint32)sub_800DBEDC(actor_address, script_address) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800DC808(uint32 unused_argument, uint32 script_address)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800DC808, "vr05");
    (void)unused_argument;
    actor_address = actor_new(3, 232);
    if (actor_address == 0)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800DC3FC, 0x800DC4BC, 0x800E4458);
    if ((sint32)sub_800DC5D0(actor_address, script_address) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800DE158(uint32 unused_argument, uint32 script_address)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800DE158, "vr05");
    (void)unused_argument;
    actor_address = actor_new(5, 3304);
    if (actor_address == 0)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800DDD04, 0x800DDD7C, 0x800E4484);
    if ((sint32)sub_800DE040(actor_address, script_address) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800E1590(uint32 current_address, uint32 target_address, uint32 packets_address, uint32 panel_address)
{
    uint32 x;
    uint32 y;
    uint32 width;
    uint32 height;

    FUNCTION_MARKER(0x800E1590, "vr05");
    advance_menu_rectangle(current_address, current_address, target_address);
    x = (uint32)r_s16(current_address);
    y = (uint32)r_s16(current_address + 2);
    width = (uint32)r_s16(current_address + 4);
    height = (uint32)r_s16(current_address + 6);
    return draw_menu_frame(packets_address, panel_address, x, y, width, height);
}

uint32 sub_800D7874(uint32 position_address, uint32 parameter, uint32 mode)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D7874, "vr05");
    actor_address = actor_new(5, 0x108);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D7368, 0x800D7514, 0x800E434C);
    if ((sint32)sub_800D7534(actor_address, position_address, parameter, mode) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D50A0(uint32 actor_address, uint32 color)
{
    uint32 primitive_address;

    FUNCTION_MARKER(0x800D50A0, "vr05");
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

uint32 sub_800D5140(uint32 first_address, uint32 second_address, uint32 color)
{
    uint32 actor_address, status;

    FUNCTION_MARKER(0x800D5140, "vr05");
    actor_address = actor_new(5, 0xA8);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D502C, 0x800D5060, 0x800E4258);
    status = sub_800D50A0(actor_address, color);
    if ((sint32)status < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    sub_800D436C(first_address, second_address, actor_address + 0x24);
    w_u32(actor_address + 0xA4, 8);
    return actor_address;
}

uint32 sub_800D3E48(uint32 actor_address)
{
    uint32 remaining, destination_address, source_address, offset;
    uint32 first, second, third, fourth;

    FUNCTION_MARKER(0x800D3E48, "vr05");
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

uint32 sub_800D3F18(uint32 actor_address)
{
    uint32 output_address = actor_address + 0x30;
    uint32 alignment = output_address & 3;
    uint32 right = alignment << 3;
    uint32 left = (0 - right) & 31;
    uint32 left_mask = (1U << (((alignment + 3) & 3) + 1)) - 1;
    uint32 right_mask = (15U << alignment) & 15;
    uint32 first, second, primitive_address, texture_address, code;

    FUNCTION_MARKER(0x800D3F18, "vr05");
    /* retain both physical reads of each aligned parameter word */
    r_masked_u32(0x800E4230, 15);
    first = r_masked_u32(0x800E4230, 15);
    r_masked_u32(0x800E4234, 15);
    second = r_masked_u32(0x800E4234, 15);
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
    code = string_code(0x800E4238);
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

uint32 sub_800D402C(uint32 packets_address, uint32 position_address, uint32 unused_texture_name_address, uint32 y_offset)
{
    uint32 actor_address, output_address, first, second, low, status, y;
    uint32 source_alignment = position_address & 3;
    uint32 source_right = source_alignment << 3;
    uint32 source_left = (0 - source_right) & 31;
    uint32 source_left_mask = (1U << (((source_alignment + 3) & 3) + 1)) - 1;
    uint32 source_right_mask = (15U << source_alignment) & 15;
    uint32 output_alignment, output_right, output_left, output_left_mask, output_right_mask;

    FUNCTION_MARKER(0x800D402C, "vr05");
    (void)unused_texture_name_address;
    actor_address = actor_new(5, 0x40);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D3E48, 0x800D3ED8, 0x800E4240);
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
    status = sub_800D3F18(actor_address);
    if ((sint32)status < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D1D80(uint32 vector_address, uint32 flags)
{
    uint32 x, y, z, previous_flags, timer;

    FUNCTION_MARKER(0x800D1D80, "vr05");
    x = r_u16(vector_address);
    w_u16(0x800E4610, x);
    previous_flags = r_u32(0x800E4608);
    y = r_u16(vector_address + 2);
    w_u16(0x800E4612, y);
    z = r_u16(vector_address + 4);
    timer = r_u32(0x800E4578);
    w_u32(0x800E4608, previous_flags | 1 | flags);
    w_u16(0x800E4614, z);
    if (!timer)
    {
        w_u32(0x800E4578, 32);
    }
    return 32;
}

uint32 sub_800D1E48(void)
{
    uint32 remaining;

    FUNCTION_MARKER(0x800D1E48, "vr05");
    if (r_u32(0x800E4578) == 32)
    {
        play_ui_sound(0, 63, 83);
    }
    remaining = r_u32(0x800E4578) - 1;
    w_u32(0x800E4578, remaining);
    if (remaining & 0x80000000)
    {
        w_u32(0x800E4578, 0);
    }
    return remaining;
}

uint32 sub_800D1DDC(void)
{
    uint32 remaining;

    FUNCTION_MARKER(0x800D1DDC, "vr05");
    remaining = r_u32(0x800E4840);
    if (remaining != 0 && !(remaining & 0x80000000))
    {
        sub_8005F5F0(0x800C5CD8, 1);
        sub_8005F5F0(0x800C5CDC, 2);
        remaining = r_u32(0x800E4840) - 1;
        w_u32(0x800E4840, remaining);
    }
    else
    {
        w_u32(0x800E4840, 0);
    }
    return remaining;
}

uint32 sub_800D1BA0(uint32 value)
{
    uint32 count, index, entry_address, entry;

    FUNCTION_MARKER(0x800D1BA0, "vr05");
    count = r_u32(0x800E4678);
    if (!count || (count & 0x80000000))
    {
        return 0;
    }
    index = 0;
    entry_address = 0x800E47B8;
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

static uint32 sub_800D1EA8(void)
{
    uint32 count, index, entry_address;

    FUNCTION_MARKER(0x800D1EA8, "vr05");
    count = r_u32(0x800E4678);
    if (!count || (count & 0x80000000))
    {
        return count;
    }
    index = 0;
    entry_address = 0x800E47B8;
    do
    {
        w_u32(entry_address, 255);
        count = r_u32(0x800E4678);
        ++index;
        entry_address += 4;
    } while ((index ^ 0x80000000) < (count ^ 0x80000000));
    return 0;
}

static uint32 sub_800D1C18(void)
{
    uint32 scalar, flags, first, second;

    FUNCTION_MARKER(0x800D1C18, "vr05");
    scalar = r_u32(0x800E4668);
    w_u32(0x800E46B4, scalar);
    flags = r_u32(0x800E47F4);
    /* retain both physical reads and writes of each aligned vector word */
    r_masked_u32(0x800E4808, 15);
    first = r_masked_u32(0x800E4808, 15);
    r_masked_u32(0x800E480C, 15);
    second = r_masked_u32(0x800E480C, 15);
    w_masked_u32(0x800E46BC, first, 15);
    w_masked_u32(0x800E46BC, first, 15);
    w_masked_u32(0x800E46C0, second, 15);
    w_masked_u32(0x800E46C0, second, 15);
    w_u32(0x800E46B8, flags);
    w_u32(0x800E46B0, 1);
    return 1;
}

uint32 sub_800D1C7C(void)
{
    uint32 owner_address, object_address, scalar, flags, first, second;

    FUNCTION_MARKER(0x800D1C7C, "vr05");
    owner_address = r_u32(0x800B7E50);
    object_address = r_u32(r_u32(owner_address + 0x2C) + 8);
    scalar = sub_8005E6E8(object_address, xport_guest_ref(0x800AE178), 0xFFFFFFFF);
    w_u32(0x800E46B4, scalar);
    flags = r_u32(0x800AE18C);
    /* retain both physical reads and writes of each aligned vector word */
    r_masked_u32(0x800AE178, 15);
    first = r_masked_u32(0x800AE178, 15);
    r_masked_u32(0x800AE17C, 15);
    second = r_masked_u32(0x800AE17C, 15);
    w_masked_u32(0x800E46BC, first, 15);
    w_masked_u32(0x800E46BC, first, 15);
    w_masked_u32(0x800E46C0, second, 15);
    w_masked_u32(0x800E46C0, second, 15);
    w_u32(0x800E46B8, flags);
    return flags;
}

uint32 sub_800CC318(uint32 actor_address, uint32 mode)
{
    uint32 mask_address, flags, packets_address, effect_address;

    FUNCTION_MARKER(0x800CC318, "vr05");
    mask_address = r_u32(actor_address + 0x4C);
    flags = r_u32(0x800AE18C);
    if (!(r_u32(mask_address) & flags))
    {
        return 0;
    }
    packets_address = r_u32(actor_address + 0x9C) + 0x270;
    if (!mode)
    {
        sub_800D1D80(actor_address + 0x20, 16);
    }
    if (r_u32(actor_address + 0xB6C))
    {
        sub_8001543C(r_u32(actor_address + 0xB60));
    }
    effect_address = sub_800CD1FC(packets_address, mode);
    w_u32(actor_address + 0xB60, effect_address);
    w_u32(actor_address + 0xB6C, 30);
    return 30;
}

uint32 sub_800CEE2C(uint32 actor_address)
{
    sint32 count;
    uint32 packets_address, flags, next_count;

    FUNCTION_MARKER(0x800CEE2C, "vr05");
    count = r_s32(actor_address + 0xB28);
    if (!count)
    {
        sub_800CC318(actor_address, 0);
        packets_address = r_u32(actor_address + 0x9C) + 0x270;
        sub_800D402C(packets_address, actor_address + 0x20, 0x800E3F9C, 0);
        w_u32(0x800E4840, 10);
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

uint32 sub_800CEEC4(uint32 actor_address)
{
    uint32 count;

    FUNCTION_MARKER(0x800CEEC4, "vr05");
    if (!r_u32(actor_address + 0xB28))
    {
        sub_800CC318(actor_address, 0);
        sub_800CF268(actor_address);
        w_u32(0x800E4840, 10);
    }
    count = r_u32(actor_address + 0xB28);
    if (count >= 21)
    {
        return 1;
    }
    w_u32(actor_address + 0xB28, count + 1);
    return 0;
}

uint32 sub_800CF0B0(uint32 actor_address)
{
    uint32 result, count;

    FUNCTION_MARKER(0x800CF0B0, "vr05");
    if (!(r_u32(actor_address + 0xB28) & 31))
    {
        w_u32(actor_address + 0xC04, 0xFFFFFFFF);
        w_u32(actor_address + 0xBF0, 0xFFFFFFFF);
        sub_800CE860(actor_address);
    }
    result = sub_800CE860(actor_address);
    w_u16(actor_address + 0xB48, result);
    if (result & 0x8000)
    {
        return 1;
    }
    count = r_u32(actor_address + 0xB28);
    w_u32(actor_address + 0xB28, count + 1);
    return 0;
}

uint32 sub_800CF124(uint32 actor_address)
{
    uint32 result, count;

    FUNCTION_MARKER(0x800CF124, "vr05");
    if (sub_800CEF38(actor_address))
    {
        return 1;
    }
    if (!(r_u32(actor_address + 0xB28) & 31))
    {
        w_u32(actor_address + 0xC04, 0xFFFFFFFF);
        w_u32(actor_address + 0xBF0, 0xFFFFFFFF);
        sub_800CE860(actor_address);
    }
    result = sub_800CE860(actor_address);
    w_u16(actor_address + 0xB48, result);
    if (result & 0x8000)
    {
        return 1;
    }
    count = r_u32(actor_address + 0xB28);
    w_u32(actor_address + 0xB28, count + 1);
    return 0;
}

uint32 sub_800CF268(uint32 actor_address)
{
    uint32 direction;

    FUNCTION_MARKER(0x800CF268, "vr05");
    direction = sub_800CE6C8(xport_guest_ref(actor_address + 0x20), xport_guest_ref(actor_address + 0xBE0));
    w_u16(actor_address + 0xB48, direction);
    return direction;
}

uint32 sub_800CF594(uint32 actor_address)
{
    uint32 count;
    uint32 flags;
    uint32 mask;

    FUNCTION_MARKER(0x800CF594, "vr05");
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

uint32 sub_800CF2F8(uint32 actor_address)
{
    uint32 owner_address;
    uint32 object_address;
    sint32 previous_index;
    sint32 selected_index;

    FUNCTION_MARKER(0x800CF2F8, "vr05");
    owner_address = r_u32(actor_address + 0x4C);
    previous_index = r_s8(actor_address + 0xBA0);
    object_address = r_u32(owner_address + 8);
    selected_index = sub_800D4644(object_address, previous_index, actor_address + 0x20);
    if (selected_index < 0)
    {
        w_u8(actor_address + 0xBA0, 0xFF);
        return 0;
    }
    w_u8(actor_address + 0xBA0, selected_index);
    return 1;
}

uint32 sub_800CF484(uint32 actor_address)
{
    uint32 flags;
    uint32 count;

    FUNCTION_MARKER(0x800CF484, "vr05");
    if (!(r_u32(0x800E4814) & 0x2000))
    {
        return 1;
    }
    flags = r_u32(actor_address + 0xB38);
    count = r_u32(actor_address + 0xB28);
    w_u32(actor_address + 0xB38, flags | 4);
    w_u32(actor_address + 0xB28, count + 1);
    return 0;
}

uint32 sub_800CF3AC(uint32 actor_address)
{
    uint32 count;
    uint32 global_flags;
    uint32 heading;
    uint32 flags;

    FUNCTION_MARKER(0x800CF3AC, "vr05");
    count = r_u32(actor_address + 0xB28);
    if (count == 0)
    {
        global_flags = r_u32(0x800E4814);
        if (global_flags & 0x2000)
        {
            w_u16(actor_address + 0xB24, 13);
            return 0;
        }
        heading = r_u32(actor_address + 0xC28);
        w_u32(0x800E4814, global_flags | 0x2000);
        w_u16(actor_address + 0xB48, heading);
    }
    count = r_u32(actor_address + 0xB28);
    if (count == 63 && !(r_u8(actor_address + 0xBA1) & 0x10) && !r_u32(0x800E4688))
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

uint32 sub_800CF82C(uint32 actor_address)
{
    uint16 difference[3];
    uint32 direction;
    uint32 flags;
    uint32 count;

    FUNCTION_MARKER(0x800CF82C, "vr05");
    subtract_short_vectors(xport_guest_ref(0x800AE178), xport_guest_ref(actor_address + 0x20), xport_host_ref(difference));
    direction = vector_direction(xport_host_ref(difference));
    w_u16(actor_address + 0xB48, direction);
    flags = r_u32(actor_address + 0xB38);
    count = r_u32(actor_address + 0xB28);
    w_u32(actor_address + 0xB38, flags | 0x02000000);
    if (count == 0)
    {
        sub_800CC318(actor_address, 4);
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

uint32 sub_800CF8C8(uint32 actor_address)
{
    uint32 count;
    uint32 speed;
    uint32 heading;

    FUNCTION_MARKER(0x800CF8C8, "vr05");
    count = r_u32(actor_address + 0xB28);
    if (count)
    {
        w_u16(actor_address + 0xB48, 0xFFFF);
    }
    else
    {
        speed = r_u32(0x800E4688) ? 150 : 136;
        w_u16(actor_address + 0xB4A, speed);
        sub_800CC318(actor_address, 5);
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

uint32 sub_800CF998(uint32 actor_address)
{
    uint32 count;
    uint32 heading;

    FUNCTION_MARKER(0x800CF998, "vr05");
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
        sub_800CC318(actor_address, 5);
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

uint32 sub_800CFABC(uint32 actor_address)
{
    uint32 count;
    uint32 speed;

    FUNCTION_MARKER(0x800CFABC, "vr05");
    count = r_u32(actor_address + 0xB28);
    if (count == 20)
    {
        sub_800CC318(actor_address, 5);
        speed = r_u32(0x800E4688) ? 132 : 244;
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

uint32 sub_800CFB34(uint32 actor_address)
{
    uint32 count;

    FUNCTION_MARKER(0x800CFB34, "vr05");
    count = r_u32(actor_address + 0xB28);
    if (count == 20)
    {
        sub_800CC318(actor_address, 5);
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

uint32 sub_800CF63C(uint32 actor_address)
{
    uint32 flags;
    uint32 count;
    uint32 heading;
    sint32 state;

    FUNCTION_MARKER(0x800CF63C, "vr05");
    if (r_u32(actor_address + 0xB70) & 0x80)
    {
        flags = r_u32(actor_address + 0xB38);
        w_u32(actor_address + 0xB38, flags | 0x00800000);
    }
    count = r_u32(actor_address + 0xB28);
    if (count == 0)
    {
        if (!r_u32(0x800E4688))
        {
            state = r_s8(actor_address + 0xB9C);
            if (state < 2)
            {
                w_u16(actor_address + 0xB4A, 136);
            }
            state = r_s8(actor_address + 0xB9C);
            if (state < 4)
            {
                sub_800CC318(actor_address, 4);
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
            sub_800CC318(actor_address, 4);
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
            if (r_u32(0x800E4688))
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

uint32 sub_800D21A0(uint32 *output)
{
    uint32 value;

    FUNCTION_MARKER(0x800D21A0, "vr05");
    value = 128;
    if (r_u32(0x800E4814) & 1)
    {
        value = 130;
    }
    *output = value;
    return value;
}

static uint32 sub_800D21F4(uint32 *output)
{
    sint32 selection;

    FUNCTION_MARKER(0x800D21F4, "vr05");
    selection = sub_800D2160(3);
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

uint32 sub_800D2250(uint32 *output)
{
    sint32 selection;

    FUNCTION_MARKER(0x800D2250, "vr05");
    selection = sub_800D2160(2);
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

sint32 sub_800D2160(sint32 divisor)
{
    sint32 dividend;

    FUNCTION_MARKER(0x800D2160, "vr05");
    dividend = r_s32(0x800E467C);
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

static uint32 sub_800CFB98(uint32 actor_address)
{
    uint32 flags;
    uint32 count;

    FUNCTION_MARKER(0x800CFB98, "vr05");
    flags = r_u32(actor_address + 0xB38);
    count = r_u32(actor_address + 0xB28);
    w_u32(actor_address + 0xB38, flags | 4);
    if (count == 20)
    {
        sub_800CC318(actor_address, 5);
        if (!r_u32(0x800E4688))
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

sint32 sub_800D602C(void)
{
    FUNCTION_MARKER(0x800D602C, "vr05");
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

uint32 sub_800D60AC(uint32 actor_address)
{
    FUNCTION_MARKER(0x800D60AC, "vr05");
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
    sint32 mode = sub_800D602C();
    if (mode < 0) {
        return mode;
    }
    uint32 mode_offset = mode * 4;
    sint32 index = sub_800D5FEC(actor_address);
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

uint32 sub_800D6268(uint32 actor_address)
{
    FUNCTION_MARKER(0x800D6268, "vr05");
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

uint32 sub_800D64E0(void)
{
    FUNCTION_MARKER(0x800D64E0, "vr05");
    uint32 actor_address = actor_new(4, 0xA4);
    if (!actor_address) {
        return 0;
    }
    actor_set_named(actor_address, 0x800D60AC, 0x800D6260, 0x800E430C);
    if ((sint32)sub_800D6268(actor_address) < 0) {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

static uint32 sub_800CFA2C(uint32 actor_address)
{
    uint32 count;
    uint32 speed;
    uint32 heading;

    FUNCTION_MARKER(0x800CFA2C, "vr05");
    count = r_u32(actor_address + 0xB28);
    if (count)
    {
        w_u16(actor_address + 0xB48, 0xFFFF);
    }
    else
    {
        speed = 136;
        w_u16(actor_address + 0xB4A, speed);
        sub_800CC318(actor_address, 4);
        heading = r_u32(actor_address + 0xC28);
        w_u16(actor_address + 0xB48, heading);
    }
    count = r_u32(actor_address + 0xB28);
    if (count >= 16)
    {
        if (!r_u32(0x800E4688))
        {
            w_u16(actor_address + 0xB4A, 243);
        }
        return 1;
    }
    w_u32(actor_address + 0xB28, count + 1);
    return 0;
}

uint32 sub_800D71D8(uint32 argument, uint32 context)
{
    FUNCTION_MARKER(0x800D71D8, "vr05");
    uint32 actor_address = actor_new(5, 0x390);
    if (actor_address == 0) {
        return 0;
    }
    actor_set_named(actor_address, 0x800D698C, 0x800D7198, 0x800E4334);
    if ((sint32)sub_800D6EA8(actor_address, argument, context) < 0) {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

static uint32 sub_800CF350(uint32 actor_address)
{
    sint32 current_index;
    sint32 previous_index;

    FUNCTION_MARKER(0x800CF350, "vr05");
    current_index = r_u8(actor_address + 0xB7E);
    previous_index = r_s8(actor_address + 0xB7D);
    if (current_index == previous_index)
    {
        return 0;
    }
    preserve_result(0);
    current_index = r_u8(actor_address + 0xB7E);
    w_u8(actor_address + 0xB7D, current_index);
    sub_800CEA7C(actor_address);
    return 1;
}

static uint32 sub_800E2C70(uint32 actor_address)
{
    sint32 fade_timer;
    sint32 selected;
    sint32 color;
    uint32 timer;
    uint32 flags;
    uint32 saved_clock;
    uint32 pad;
    uint32 result;
    uint32 index;
    uint32 frame;
    uint32 slot_address;
    uint32 ordering_address;
    uint32 ordering_tag;
    uint32 first_packet;
    uint32 second_packet;
    uint32 packet_tag;
    uint32 closing;

    FUNCTION_MARKER(0x800E2C70, "vr05");
    fade_timer = r_s16(actor_address + 0x20);
    closing = fade_timer != 0;
    if (closing)
    {
        if (r_s16(actor_address + 0x22) == 1)
            w_u16(actor_address + 0x20, (uint32)fade_timer - 1);
        timer = r_u16(actor_address + 0x20) - 1;
        color = (29 - (sint16)timer) * 223 / 28 + 32;
        w_u16(actor_address + 0x20, timer);
        if (color >= 256)
            color = 255;
        frame = r_u32(0x800AE0A0);
        w_u8(actor_address + (frame << 4) + 0x2E8, (uint32)color);
        frame = r_u32(0x800AE0A0);
        w_u8(actor_address + (frame << 4) + 0x2E9, (uint32)color);
        frame = r_u32(0x800AE0A0);
        w_u8(actor_address + (frame << 4) + 0x2EA, (uint32)color);
        goto link_menu_packets;
    }
    if (r_u16(0x800B2D62) & 0x800)
    {
        if (r_s16(actor_address + 0x2E0) == 0)
        {
            result = r_u32(0x800ADB44) & 0x10000000;
            if (result)
                return result;
            result = r_u32(0x800AE0A8) & 4;
            if (result)
                return result;
            sub_800E2BD8(actor_address);
            saved_clock = r_u32(0x800ADB44);
            w_u16(actor_address + 0x2E0, 1);
            w_u32(actor_address + 0x30, saved_clock);
            pad = r_u16(0x800B2D60);
            w_u32(0x800ADB44, saved_clock | 0x4A0000);
            w_u16(actor_address + 0x2C, 10);
            w_u32(actor_address + 0x34, pad & 0x5000);
        }
        else
        {
            flags = r_u32(0x800AE0A8);
            saved_clock = r_u32(actor_address + 0x30);
            w_u16(actor_address + 0x2E0, 0);
            w_u32(0x800AE0A8, flags & 0xFFFFFFFB);
            w_u32(0x800ADB44, saved_clock);
        }
    }
    result = (uint32)r_s16(actor_address + 0x2E0);
    if (result == 0)
        return result;
    if (r_u32(0x800ADB44) & 0x10000000)
    {
        flags = r_u32(0x800AE0A8);
        saved_clock = r_u32(actor_address + 0x30);
        w_u16(actor_address + 0x2E0, 0);
        w_u32(0x800AE0A8, flags & 0xFFFFFFFB);
        w_u32(0x800ADB44, saved_clock);
        return 0xFFFFFFFB;
    }
    flags = r_u32(0x800AE0A8);
    w_u32(0x800AE0A8, flags | 4);
    set_ui_text_position(160, 80, 18);
    draw_ui_text(0x800E4560, NULL, 0);
    selected = r_u16(actor_address + 0x24);
    w_u16(actor_address + 0x22, (uint32)selected);
    for (index = 0; index < 3; ++index)
    {
        sub_800E16DC(0x800C6820 + index * 120);
    }
    sub_800E2A00(actor_address);
    selected = r_s16(actor_address + 0x24);
    frame = r_u32(0x800AE0A0);
    sub_800E1590(actor_address + 0x38, 0x800C6838 + (uint32)selected * 120, actor_address + frame * 320 + 0x40, actor_address + (frame << 4) + 0x2C0);

link_menu_packets:
    frame = r_u32(0x800AE0A0);
    slot_address = 0x800B4358 + (frame << 2);
    first_packet = actor_address + (frame << 4) + 0x2E4;
    second_packet = actor_address + (frame << 3) + 0x304;
    ordering_address = r_u32(slot_address);
    packet_tag = r_u32(first_packet);
    ordering_tag = r_u32(ordering_address);
    w_u32(first_packet, (packet_tag & 0xFF000000) | (ordering_tag & 0xFFFFFF));
    ordering_address = r_u32(slot_address);
    ordering_tag = r_u32(ordering_address);
    w_u32(ordering_address, (ordering_tag & 0xFF000000) | (first_packet & 0xFFFFFF));
    ordering_address = r_u32(slot_address);
    packet_tag = r_u32(second_packet);
    ordering_tag = r_u32(ordering_address);
    w_u32(second_packet, (packet_tag & 0xFF000000) | (ordering_tag & 0xFFFFFF));
    ordering_address = r_u32(slot_address);
    ordering_tag = r_u32(ordering_address);
    result = (ordering_tag & 0xFF000000) | (second_packet & 0xFFFFFF);
    w_u32(ordering_address, result);
    if (closing)
    {
        result = (uint32)r_s16(actor_address + 0x20);
        if (result == 0)
        {
            w_u16(0x800B2D42, 0);
            w_u16(0x800B2D40, 0);
            selected = r_s16(actor_address + 0x22);
            flags = r_u32(0x800AE0A8) & 0xFFFFFFFB;
            w_u32(0x800AE0A8, flags);
            result = execute_menu_record(0x800C6820 + (uint32)selected * 120, flags);
            w_u16(actor_address + 0x2E0, 0);
        }
    }
    return result;
}

void sub_800D1B88(uint32 index, uint32 value)
{
    FUNCTION_MARKER(0x800D1B88, "vr05");
    w_u32(0x800E47B8 + (index << 2), value);
}

uint32 sub_800C77F8(uint32 unused_argument, uint32 output_address)
{
    uint32 count, parameter_address, value;

    FUNCTION_MARKER(0x800C77F8, "vr05");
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

uint32 sub_800C7854(uint32 unused_argument, uint32 output_address)
{
    uint32 count, parameter_address, value;

    FUNCTION_MARKER(0x800C7854, "vr05");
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

static uint32 sub_800C78B0(uint32 unused_argument, uint32 output_address)
{
    uint32 count, parameter_address, value;

    FUNCTION_MARKER(0x800C78B0, "vr05");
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

uint32 sub_800C7754(uint32 actor_address)
{
    uint32 control_address, pointer_address, resource_address, table_address;
    uint32 selector, entry_address, points_address, output_address, copied, value;
    sint32 count;

    FUNCTION_MARKER(0x800C7754, "vr05");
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

uint32 sub_800C7F18(uint32 first_argument, uint32 second_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800C7F18, "vr05");
    actor_address = actor_new(4, 0xC4C);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800C71B8, 0x800C7734, 0x800E3560);
    sub_800C7A58(actor_address, first_argument, second_argument);
    return actor_address;
}

uint32 sub_800CD82C(uint32 actor_address, uint32 record_address)
{
    uint32 count, index;
    sint32 identifier;

    FUNCTION_MARKER(0x800CD82C, "vr05");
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

uint32 sub_800D2DF4(uint32 actor_address, uint32 record_address)
{
    uint32 count, index;
    sint32 identifier;

    FUNCTION_MARKER(0x800D2DF4, "vr05");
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

uint32 sub_800D3C1C(uint32 first_argument, uint32 second_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D3C1C, "vr05");
    actor_address = actor_new(4, 0x28);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D3488, 0x800D3520, 0x800E4224);
    sub_800D374C(actor_address, first_argument, second_argument);
    return actor_address;
}

uint32 sub_800D5EE8(uint32 argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D5EE8, "vr05");
    actor_address = actor_new(6, 0x15C);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D5D98, 0x800D5E2C, 0x800E42B8);
    if ((sint32)sub_800D5E4C(actor_address, argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D8580(uint32 first_argument, uint32 second_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D8580, "vr05");
    actor_address = actor_new(5, 0x88);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D82F8, 0x800D8478, 0x800E436C);
    if ((sint32)sub_800D8480(actor_address, first_argument, second_argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, second_argument);
    w_u32(actor_address + 0x24, first_argument);
    return actor_address;
}

uint32 sub_800D41D8(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue)
{
    uint32 blend_enabled, code, u, v, width, height, right, bottom;
    uint32 page, clut, result;

    FUNCTION_MARKER(0x800D41D8, "vr05");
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

uint32 sub_800CC754(uint32 actor_address, uint32 selector)
{
    uint32 entry_address, slot_address, index, callback;

    FUNCTION_MARKER(0x800CC754, "vr05");
    entry_address = 0x800C5B18 + (selector << 2);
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

static uint32 sub_800CC7A0(uint32 actor_address, uint32 callback)
{
    uint32 index, slot_address;

    FUNCTION_MARKER(0x800CC7A0, "vr05");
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

static uint32 sub_800CE790_vr05(uint32 actor_address)
{
    uint32 counter, rotation, next;

    FUNCTION_MARKER(0x800CE790, "vr05");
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

uint32 sub_800CE820(uint32 actor_address)
{
    uint32 counter;

    FUNCTION_MARKER(0x800CE820, "vr05");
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

static uint32 sub_800CFD54(uint32 actor_address)
{
    uint32 flags, counter, mode, action_flags, value;

    FUNCTION_MARKER(0x800CFD54, "vr05");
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

uint32 sub_800CFDE8(uint32 actor_address)
{
    uint32 flags, counter, value;

    FUNCTION_MARKER(0x800CFDE8, "vr05");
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

static uint32 sub_800CFE58(uint32 actor_address)
{
    uint32 flags, counter, value;

    FUNCTION_MARKER(0x800CFE58, "vr05");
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

uint32 sub_800D6554(uint32 actor_address)
{
    uint32 destination, source, first, second, third, fourth, state, flags;

    FUNCTION_MARKER(0x800D6554, "vr05");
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

uint32 sub_800D48AC(uint32 container_address, uint32 point_address, uint32 identifier)
{
    uint32 header_address, records_address, record_address, count, index, code;
    sint32 signed_count, coordinate, boundary;

    FUNCTION_MARKER(0x800D48AC, "vr05");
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

uint32 sub_800D4990(uint32 container_address, uint32 point_address)
{
    uint32 header_address, records_address, record_address, count, index, code;
    sint32 signed_count, coordinate, boundary;

    FUNCTION_MARKER(0x800D4990, "vr05");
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

uint32 sub_800CC860(uint32 actor_address)
{
    uint32 result, object_address, flags;

    FUNCTION_MARKER(0x800CC860, "vr05");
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

uint32 sub_800CCD68(uint32 actor_address)
{
    uint32 value, step, flags, retain;
    sint32 mode;

    FUNCTION_MARKER(0x800CCD68, "vr05");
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
            step = r_u32(0x800E4838);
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

uint32 sub_800D343C(void)
{
    uint32 counter;

    FUNCTION_MARKER(0x800D343C, "vr05");
    if (!r_s16(0x800E47F2))
    {
        return 0xFF;
    }
    if (r_u32(0x800AE1A4) != 0xFF)
    {
        return 0xFF;
    }
    counter = r_u16(0x800E47F0);
    w_u16(0x800E47F2, 0);
    counter += 1;
    w_u16(0x800E47F0, counter);
    return counter;
}

uint32 sub_800D3684(void)
{
    uint32 flags, result, global_flags;

    FUNCTION_MARKER(0x800D3684, "vr05");
    flags = r_u32(0x800E4814);
    result = flags | 0x1000;
    if (flags & 0x1000)
    {
        return result;
    }
    w_u32(0x800E4814, result);
    global_flags = r_u32(0x800ADB44);
    w_u32(0x800E4604, 0);
    result = global_flags | 0x10000000;
    w_u32(0x800ADB44, result);
    return result;
}

uint32 sub_800E0174(uint32 packet_address, uint32 frame)
{
    uint32 result;

    FUNCTION_MARKER(0x800E0174, "vr05");
    result = 0;
    if (frame < 6)
    {
        result = 0xFFFFFF94 - frame * 148 / 5;
    }
    w_u8(packet_address + 4, result);
    w_u8(packet_address + 5, result);
    w_u8(packet_address + 6, result);
    return result;
}

uint32 sub_800D5D0C(uint32 actor_address)
{
    uint32 mode, object_address, flags, object_reference, result;

    FUNCTION_MARKER(0x800D5D0C, "vr05");
    mode = r_u32(actor_address + 0x110);
    if (mode == 0xDD2)
    {
        object_address = r_u32(actor_address + 0x20);
        flags = r_u32(object_address + 0x28);
        object_reference = r_u32(0x800AE1A0);
        w_u32(object_address + 0x28, flags | 0x80);
        object_address = r_u32(object_reference);
        result = r_u32(object_address + 0x28) & 0xFFFFFF7F;
        w_u32(object_address + 0x28, result);
        return result;
    }
    if (mode == 0xD5CC)
    {
        object_address = r_u32(actor_address + 0x20);
        flags = r_u32(object_address + 0x28);
        object_reference = r_u32(0x800AE1A0);
        w_u32(object_address + 0x28, flags & 0xFFFFFF7F);
        object_address = r_u32(object_reference);
        result = r_u32(object_address + 0x28) | 0x80;
        w_u32(object_address + 0x28, result);
        return result;
    }
    return 0xD5CC;
}

uint32 sub_800DECCC(uint32 rectangle_address)
{
    uint32 cursor, row, y, x;

    FUNCTION_MARKER(0x800DECCC, "vr05");
    cursor = r_u32(0x800C5E4C);
    row = r_u32(0x800C5E50);
    w_u16(rectangle_address + 4, 0x10);
    w_u16(rectangle_address + 6, 1);
    w_u16(rectangle_address + 2, row);
    y = r_u16(rectangle_address + 2);
    w_u16(rectangle_address, cursor);
    cursor += 0x10;
    w_u32(0x800C5E4C, cursor);
    x = r_u16(rectangle_address);
    return ((y << 6) | ((x >> 4) & 0x3F)) & 0xFFFF;
}

uint32 sub_800C6B94(uint32 first_argument, uint32 second_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800C6B94, "vr05");
    actor_address = actor_new(5, 0x28);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800C6A00, 0x800C6B20, 0x800E3460);
    if ((sint32)sub_800C6B28(actor_address, first_argument, second_argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D4ABC(uint32 actor_address, uint32 first_argument, uint32 second_argument)
{
    uint32 result, count, next, value;

    FUNCTION_MARKER(0x800D4ABC, "vr05");
    w_u32(actor_address + 0x20, 0);
    result = sub_800D48AC(first_argument, second_argument, 0xCA85);
    if (result)
    {
        w_u32(actor_address + 0x24, 60);
        return 0;
    }
    count = r_u32(actor_address + 0x24);
    if ((sint32)count <= 0)
    {
        return sub_800D48AC(first_argument, second_argument, 0xDC55);
    }
    next = r_u32(actor_address + 0x24);
    value = 360 - (count << 1);
    w_u32(actor_address + 0x20, value);
    w_u32(actor_address + 0x24, next - 1);
    return 1;
}

uint32 sub_800D66B8(uint32 actor_address, uint32 controller, uint32 output_address)
{
    uint32 primitive_address, state, code, texture_address, packets_address;

    FUNCTION_MARKER(0x800D66B8, "vr05");
    w_u32(actor_address + 0x24, controller);
    primitive_address = sub_8001C50C(0x412, 1, 0, 0x800C5D60, 0x800C5D58);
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
    code = string_code(0x800E4318);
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

uint32 sub_800D4CAC(uint32 actor_address)
{
    uint32 selector, pose_address, root_address, state_address, state, resource_address;
    sint32 identifier, index;

    FUNCTION_MARKER(0x800D4CAC, "vr05");
    selector = sub_800D4B84(actor_address);
    if (!selector)
    {
        return 0;
    }
    if (r_s16(0x800E49F2) >= 0x30)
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
    sub_800D4C14();
    root_address = r_u32(0x800B7E50);
    index = r_s16(0x800E49F0);
    state_address = r_u32(root_address + 0x2C);
    identifier = r_s16(root_address + 0x78);
    state = r_u32(state_address);
    resource_address = r_u32(actor_address + 0x20);
    index -= 1;
    w_u32(0x800AE130, state);
    return sub_800D4530(pose_address, selector, identifier, index, resource_address);
}

uint32 sub_800D4B84(uint32 actor_address)
{
    uint32 root_address, link_address, resource_address, result, mode;

    FUNCTION_MARKER(0x800D4B84, "vr05");
    root_address = r_u32(0x800B7E50);
    link_address = r_u32(root_address + 0x2C);
    resource_address = r_u32(link_address + 8);
    result = sub_800D3FF8();
    if (!result)
    {
        return 0;
    }
    result = sub_800D4ABC(actor_address, resource_address, 0x800AE190);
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

static uint32 sub_800C8718(sint32 first_angle, sint32 second_angle)
{
    uint32 difference;

    FUNCTION_MARKER(0x800C8718, "vr05");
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

uint32 sub_800D4530(uint32 pose_address, uint32 selector, sint32 identifier, sint32 index, uint32 resource_address)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D4530, "vr05");
    actor_address = actor_new(4, 0x54);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D4148, 0x800D44B8, 0x800E424C);
    w_u32(actor_address + 0x4C, index);
    if ((sint32)sub_800D42D8(actor_address, pose_address, selector, identifier) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x48, resource_address);
    return actor_address;
}

uint32 sub_800D4148(uint32 actor_address)
{
    uint32 count, next, scaled, value, primitive_address;
    sint32 quotient;

    FUNCTION_MARKER(0x800D4148, "vr05");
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

uint32 sub_800CD088(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CD088, "vr05");
    if (r_s16(actor_address + 0x8E0) < 49)
    {
        sub_800CBCD0(actor_address);
        sub_800CCE68(actor_address);
        sub_800CCD10(actor_address);
        sub_800CCD68(actor_address);
        sub_800D1A88(actor_address);
        sub_800CC7D8(actor_address);
    }
    return sub_800CB214(actor_address);
}

uint32 sub_800D4A84(uint32 container_address, uint32 point_address)
{
    FUNCTION_MARKER(0x800D4A84, "vr05");
    if (r_s16(0x800E49F2) <= 0)
    {
        return 0;
    }
    return sub_800D4990(container_address, point_address);
}

uint32 sub_800D53EC(uint32 actor_address, uint32 parent_address, sint32 joint_index)
{
    uint32 object_address;

    FUNCTION_MARKER(0x800D53EC, "vr05");
    object_address = actor_address + 0x28;
    /* the original diagnostic call has no effects and its result is discarded */
    preserve_result(0x800E4264);
    sub_800369B8(object_address, 0x3B88, 0x36D, 0);
    attach_character_object_joint(object_address, parent_address, joint_index);
    return 0;
}

uint32 sub_800C7F9C(uint32 actor_address)
{
    uint32 record_address, flags, callback_address, object_address;

    FUNCTION_MARKER(0x800C7F9C, "vr05");
    record_address = r_u32(actor_address + 0x900);
    flags = r_u16(record_address + 6);
    if (!(flags & 2))
    {
        return 0;
    }
    object_address = actor_address + 0x9C;
    if (r_s16(record_address + 0x3E) == 0x24)
    {
        callback_address = 0x800C9B14;
    }
    else
    {
        callback_address = 0x800C9F0C;
    }
    w_u32(actor_address + 0x8EC, callback_address);
    w_u32(actor_address + 0x8F4, 0);
    w_u16(actor_address + 0x70, 0);
    w_u16(actor_address + 0x6C, 0);
    sub_800371C4(object_address, 0);
    w_u16(record_address + 6, 0);
    return 1;
}

uint32 sub_800D5460(uint32 reference_value, uint32 parent_address, sint32 joint_index, uint32 mode, uint32 unused_argument, uint32 source_address, uint32 configuration)
{
    uint32 actor_address;
    uint32 address, left_address, lane, left_word, right_word, mask;
    uint32 first_word, second_word;

    FUNCTION_MARKER(0x800D5460, "vr05");
    (void)unused_argument;
    actor_address = actor_new(5, 0x124);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D51F8, 0x800D53CC, 0x800E4278);
    if ((sint32)sub_800D53EC(actor_address, parent_address, joint_index) < 0)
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

uint32 sub_800D2818(uint32 target_value, uint32 record_address)
{
    uint32 value, minimum, comparison;

    FUNCTION_MARKER(0x800D2818, "vr05");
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
    minimum = r_u32(0x800E47FC);
    comparison = (sint32)value < (sint32)minimum;
    if (comparison)
    {
        w_u32(record_address + 0x14, minimum);
    }
    return sub_800D1BF8(0, comparison);
}

uint32 sub_800D1860(uint32 actor_address)
{
    sint32 state;

    FUNCTION_MARKER(0x800D1860, "vr05");
    state = r_s16(actor_address + 0xB22);
    if (state == 8)
    {
        sub_800D1188(actor_address);
    }
    else if (state < 9)
    {
        if (state == 7)
        {
            sub_800D0E70_vr05(actor_address);
        }
    }
    else if (state == 9)
    {
        sub_800D0F88_vr05(actor_address);
    }
    else if (state == 10)
    {
        sub_800D12AC_vr05(actor_address);
    }
    if (r_u32(0x800E4688) == 1)
    {
        return 1;
    }
    return sub_800CE438(actor_address);
}

uint32 sub_800D257C(uint32 actor_address)
{
    uint32 counter, index, entry_address, child_address, count, sound_code;
    sint32 selected_sound, sound_value, distance, minimum_distance;

    FUNCTION_MARKER(0x800D257C, "vr05");
    counter = r_u32(0x800E468C) - 1;
    w_u32(0x800E468C, counter);
    if ((sint32)counter < 0)
    {
        w_u32(0x800E468C, 0);
    }
    counter = r_u32(0x800E468C);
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
    w_u32(0x800E468C, 0x1E);
    sound_code = sub_800D22B8_vr05(selected_sound);
    return sub_8003472C(0, sound_code);
}

static uint32 sub_800D2664(uint32 record_address)
{
    uint32 state, value, link_address, mode, count, limit, result;

    FUNCTION_MARKER(0x800D2664, "vr05");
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
        value = r_u32(0x800E4700) + 1;
        w_u32(0x800E4700, value);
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
    mode = r_u32(0x800E4688);
    if (!mode)
    {
        value = r_u32(0x800E47D8) & 1;
        if (!value)
        {
            return 0;
        }
        result = sub_800D200C();
        w_u32(record_address + 4, state);
        w_u32(record_address + 8, 0);
        return result;
    }
    if (mode != 1)
    {
        return mode;
    }
    limit = r_u32(0x800E4704);
    count = r_u32(0x800E4700);
    if ((sint32)count >= (sint32)(limit + 1) && limit != 0xFF)
    {
        return 0xFF;
    }
    if ((sint32)count < 0)
    {
        w_u32(0x800E4700, 0);
    }
    result = sub_800D200C();
    w_u32(record_address + 4, state);
    w_u32(record_address + 8, 0);
    (void)r_u32(0x800E4704);
    (void)r_u32(0x800E4700);
    return preserve_result(result);
}

uint32 sub_800CC5A8(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CC5A8, "vr05");
    if (r_s16(actor_address + 0xB92) != 2)
    {
        return 2;
    }
    return sub_800D5140(0x800AE190, actor_address + 0x20, 0x8F);
}

static uint32 sub_800D2378(void)
{
    uint32 now, previous;

    FUNCTION_MARKER(0x800D2378, "vr05");
    if (r_s32(0x800E47E0) >= 6000)
    {
        return 0;
    }
    now = get_frame_clock();
    previous = r_u32(0x800E47E4);
    if ((sint32)(now - previous) < 0x29)
    {
        return 1;
    }
    if (r_s16(0x800E47EA))
    {
        sub_80034898(0x800AE190, 10, 2);
    }
    now = get_frame_clock();
    w_u32(0x800E47E4, now);
    return now;
}

uint32 sub_800D33B4(uint32 actor_address)
{
    uint32 message_words[2];
    uint32 count, message_address, code;

    FUNCTION_MARKER(0x800D33B4, "vr05");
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
            w_u16(0x800E47EA, 1);
        }
        else if (code == 0xED7F)
        {
            w_u16(0x800E47EA, 0);
        }
        count -= 1;
        message_address += 0x14;
    } while ((sint32)count > 0);
    return message_address;
}

uint32 sub_800C8314(uint32 actor_address)
{
    uint32 record_address;

    FUNCTION_MARKER(0x800C8314, "vr05");
    if (sub_800C8084() || sub_800C7F9C(actor_address) || sub_800C8258(actor_address))
    {
        record_address = r_u32(actor_address + 0x900);
        w_u16(record_address, 1);
        return 1;
    }
    return 0;
}

uint32 sub_800CE1C0(uint32 actor_address)
{
    uint32 vector_address, hazard_address, hazard_data, zone, mask;
    sint32 selector;

    FUNCTION_MARKER(0x800CE1C0, "vr05");
    vector_address = actor_address + 0xBE0;
    selector = r_s8(actor_address + 0xBA0);
    sub_800D45F8(selector, vector_address);
    hazard_address = r_u32(actor_address + 0x4C);
    hazard_data = r_u32(hazard_address + 8);
    zone = sub_8005E6E8(hazard_data, xport_guest_ref(vector_address), 0xFFFFFFFF);
    hazard_address = r_u32(actor_address + 0x4C);
    w_u32(actor_address + 0xBF4, zone);
    mask = r_u32(hazard_address);
    w_u32(actor_address + 0xBF8, mask);
    return mask;
}

static uint32 sub_800CE63C_vr05(uint32 actor_address)
{
    uint32 value;

    FUNCTION_MARKER(0x800CE63C, "vr05");
    w_u16(actor_address + 0xB22, 5);
    w_u16(actor_address + 0xB24, 5);
    value = sub_800D472C();
    w_u8(actor_address + 0xBA0, value);
    w_u32(actor_address + 0xB28, 0);
    return value;
}

uint32 sub_800CED98(uint32 actor_address)
{
    uint32 timer, flags, mask;

    FUNCTION_MARKER(0x800CED98, "vr05");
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

uint32 sub_800CFC1C(uint32 actor_address)
{
    uint32 hazard_address, mask, bits, hazard_data, zone, prior_zone;
    sint32 distance;

    FUNCTION_MARKER(0x800CFC1C, "vr05");
    sub_800CDAC0_vr05();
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

uint32 sub_800CFCB8(uint32 actor_address)
{
    uint32 flags, previous, value, frame;

    FUNCTION_MARKER(0x800CFCB8, "vr05");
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

uint32 sub_800D0130(uint32 actor_address)
{
    sint32 state;
    uint32 value;

    FUNCTION_MARKER(0x800D0130, "vr05");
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
            sub_800CDD94(actor_address);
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
    sub_800CDD94(actor_address);
    w_u32(actor_address + 0xB28, 0);
    return 0;
}

uint32 sub_800CCC68(uint32 actor_address)
{
    uint32 hazard_address, hazard_data, position_address, predicate, result, flags;
    sint32 first_value, second_value, third_value;

    FUNCTION_MARKER(0x800CCC68, "vr05");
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
    predicate = sub_800D4A84(hazard_data, position_address);
    if (!predicate)
    {
        return 0;
    }
    first_value = r_s16(actor_address + 0xB8C);
    second_value = r_s16(actor_address + 0xB8E);
    third_value = r_s16(actor_address + 0xB90);
    result = sub_800D473C_vr05(hazard_data, position_address, first_value, second_value, third_value);
    if ((sint32)result < 0)
    {
        return result;
    }
    flags = r_u8(actor_address + 0xBA1) | 0x10;
    w_u8(actor_address + 0xBA1, flags);
    return flags;
}

uint32 sub_800CD0F8(uint32 actor_address)
{
    uint32 record_address, record_flags, mode, direction, angle, frame_flag, actor_flag, result;
    sint32 current, target;

    FUNCTION_MARKER(0x800CD0F8, "vr05");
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

uint32 sub_800CCD10(uint32 actor_address)
{
    uint32 result;

    FUNCTION_MARKER(0x800CCD10, "vr05");
    w_u8(actor_address + 0xBA1, 0);
    sub_800CC8E4();
    if (r_u32(0x800E4688) == 1)
    {
        return 1;
    }
    result = sub_800CC860(actor_address);
    result = sub_800CCAA4_vr05(actor_address);
    return sub_800CCC68(actor_address);
}

static uint32 sub_800D0204(uint32 actor_address)
{
    uint32 predicate, frame, flags;

    FUNCTION_MARKER(0x800D0204, "vr05");
    if (r_s16(actor_address + 0xB24) == 3)
    {
        predicate = sub_800CE820(actor_address);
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
        return sub_800CE514_vr05(actor_address);
    }
    if (r_s32(actor_address + 0xB98) < 2)
    {
        return 1;
    }
    return sub_800CD6D4(actor_address);
}

static uint32 sub_800D1430(uint32 actor_address)
{
    uint32 flags, result;

    FUNCTION_MARKER(0x800D1430, "vr05");
    if (sub_800CF0B0(actor_address))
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
        sub_800CE514_vr05(actor_address);
    }
    flags = r_u8(actor_address + 0xBA1);
    if (flags & 0x10)
    {
        result = sub_800CE63C_vr05(actor_address);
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

void sub_800D8E04(uint32 packet_address, sint32 packet_count)
{
    FUNCTION_MARKER(0x800D8E04, "vr05");
    if (packet_count > 0)
    {
        do
        {
            sub_800E3380(packet_address);
            w_u8(packet_address + 4, 0x80);
            w_u8(packet_address + 5, 0x80);
            w_u8(packet_address + 6, 0x80);
            packet_count -= 1;
            packet_address += 0x28;
        } while (packet_count > 0);
    }
}

uint32 sub_800C9A68(uint32 actor_address, sint32 state)
{
    uint32 predicate, record_address, result;

    FUNCTION_MARKER(0x800C9A68, "vr05");
    w_u16(actor_address + 0xB90, 0);
    if (state == 0)
    {
        w_u16(actor_address + 0x8E0, 0x15);
        sub_80036E78(actor_address + 0x9C, r_s16(0x800C5A9A), 0, 4);
    }
    predicate = sub_800C8314(actor_address);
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
    w_u32(actor_address + 0x8EC, 0x800C8BCC);
    w_u32(actor_address + 0x8F4, 0);
    w_u16(actor_address + 0x70, 0);
    w_u16(actor_address + 0x6C, 0);
    return sub_800371C4(actor_address + 0x9C, 0);
}

uint32 sub_800CA638(uint32 actor_address, sint32 state)
{
    uint32 flags, result;
    sint32 motion;

    FUNCTION_MARKER(0x800CA638, "vr05");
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
                motion = r_s16(0x800C5AC4);
            }
            else
            {
                w_u16(actor_address + 0x8E0, 0x2C);
                motion = r_s16(0x800C5AC8);
            }
        }
        else if (r_s16(actor_address + 0xB5A) < 0x5A)
        {
            w_u16(actor_address + 0x8E0, 0x2B);
            motion = r_s16(0x800C5AC6);
        }
        else
        {
            w_u16(actor_address + 0x8E0, 0x2D);
            motion = r_s16(0x800C5ACA);
        }
        sub_80036E78(actor_address + 0x9C, motion, 0, 4);
    }
    result = r_s16(actor_address + 0xB6);
    if (result == 0)
    {
        return result;
    }
    w_u32(actor_address + 0x8EC, 0x800C8BCC);
    w_u32(actor_address + 0x8F4, 0);
    w_u16(actor_address + 0x70, 0);
    w_u16(actor_address + 0x6C, 0);
    return sub_800371C4(actor_address + 0x9C, 0);
}

static uint32 sub_800D961C(uint32 actor_address, uint32 owner_value, uint32 source_value, uint32 side_length, uint32 mode)
{
    uint32 square, scaled, block_address, packet_address;
    sint32 packet_count;

    FUNCTION_MARKER(0x800D961C, "vr05");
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
    sub_800D8E04(packet_address, packet_count);
    block_address = r_u32(actor_address + 0x48);
    packet_address = r_u32(block_address + 0x3C);
    sub_800D8E04(packet_address, packet_count);
    return 0;
}

uint32 sub_800D96E8(uint32 owner_value, uint32 source_value, uint32 side_length, uint32 mode)
{
    uint32 actor_address, result;

    FUNCTION_MARKER(0x800D96E8, "vr05");
    actor_address = actor_new(3, 0x6C);
    if (actor_address == 0)
    {
        return actor_address;
    }
    actor_set_named(actor_address, 0x800D91F0, 0x800D95EC, 0x800E438C);
    result = sub_800D961C(actor_address, owner_value, source_value, side_length, mode);
    if ((sint32)result < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x60, 1);
    result = string_code(0x800E4398);
    w_u32(actor_address + 0x20, result);
    return actor_address;
}

static uint32 sub_800CA2C0(uint32 actor_address, sint32 state)
{
    uint32 flags, predicate, record_address, result;

    FUNCTION_MARKER(0x800CA2C0, "vr05");
    flags = r_u32(actor_address + 0xB70);
    w_u16(actor_address + 0x8E6, 0);
    w_u16(actor_address + 0xB90, 0);
    w_u32(actor_address + 0xB70, flags | 8);
    if (state == 0)
    {
        w_u16(actor_address + 0x8E0, 0x20);
        sub_80036E78(actor_address + 0x9C, r_s16(0x800C5AB0), 0, 4);
    }
    predicate = sub_800C8314(actor_address);
    if (predicate)
    {
        return predicate;
    }
    if (state == 10)
    {
        w_u32(actor_address + 0x8DC, 1);
        w_u16(actor_address + 0x8E0, 0x25);
        sub_80036E78(actor_address + 0x9C, r_s16(0x800C5ABA), 0, 4);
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
    w_u32(actor_address + 0x8EC, 0x800CA408);
    w_u32(actor_address + 0x8F4, 0);
    w_u16(actor_address + 0x70, 0);
    w_u16(actor_address + 0x6C, 0);
    return sub_800371C4(actor_address + 0x9C, 0);
}

static uint32 sub_800C790C(uint32 actor_address)
{
    uint32 index, value, input_address, slot;
    sint32 count, direction;

    FUNCTION_MARKER(0x800C790C, "vr05");
    for (index = 0; index < 8; index += 1)
    {
        value = r_u16(0x800C5A60 + index * 2);
        w_u32(actor_address + 0xBB0 + index * 4, value);
    }
    input_address = gcl_get_option(0x74);
    if (input_address)
    {
        count = (sint32)sub_800C78B0(input_address, actor_address + 0xBB4);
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
    count = (sint32)sub_800C7854(input_address, actor_address + 0xBD0);
    if (count < 5)
    {
        return 0;
    }
    preserve_result(0);
    return 0xFFFFFFFF;
}

uint32 sub_800CE2F8(uint32 actor_address)
{
    uint32 substate;

    FUNCTION_MARKER(0x800CE2F8, "vr05");
    if (r_u8(actor_address + 0xB7C) == 0xFF)
    {
        sub_800CDFEC(actor_address);
        w_u16(actor_address + 0xB20, 1);
        if (r_u32(0x800E46B0) == 1)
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

static uint32 sub_800CE678(uint32 actor_address)
{
    uint32 hazard_address, hazard_data, zone, prior_zone;
    sint32 distance;

    FUNCTION_MARKER(0x800CE678, "vr05");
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

static uint32 sub_800C9168_vr05(uint32 actor_address, sint32 state)
{
    uint32 record_address, record_flags, value, predicate, angle, height;

    FUNCTION_MARKER(0x800C9168, "vr05");
    record_address = r_u32(actor_address + 0x900);
    record_flags = r_u16(record_address);
    value = r_u32(0x800E4664);
    w_u16(record_address, record_flags | 0x9F);
    w_u16(actor_address + 0xB90, value);
    if (state == 0)
    {
        w_u16(actor_address + 0x8E0, 0xD);
        sub_80036E78(actor_address + 0x9C, r_s16(0x800C5A8A), 0, 4);
    }
    predicate = sub_800C8314(actor_address);
    if (predicate)
    {
        return predicate;
    }
    if (!(r_u32(actor_address + 0xB38) & 0x2000000))
    {
        w_u32(actor_address + 0x8EC, 0x800C8BCC);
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

static uint32 sub_800CE258(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CE258, "vr05");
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

uint32 sub_800CB468(uint32 actor_address, sint32 state)
{
    uint32 result, resource_address;

    FUNCTION_MARKER(0x800CB468, "vr05");
    if (state == 0)
    {
        w_u16(actor_address + 0x8E2, 10);
        sub_80036ED8(actor_address + 0x9C, r_s16(0x800C5A84), 0, 4, 0x3FE);
    }
    if (!(r_u32(actor_address + 0xB38) & 2))
    {
        w_u16(actor_address + 0x8E2, 0);
        result = sub_80036ED8(actor_address + 0x9C, r_s16(0x800C5A70), 0, 4, 0);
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

uint32 sub_800D1614(uint32 actor_address)
{
    sint32 substate;
    uint32 flags;

    FUNCTION_MARKER(0x800D1614, "vr05");
    substate = r_s16(actor_address + 0xB24);
    if (substate == 0x20)
    {
        sub_800CDC98(actor_address);
    }
    else if (substate == 0x21)
    {
        sub_800D00A4_vr05(actor_address);
    }
    else if (substate == 0x22)
    {
        sub_800D0130(actor_address);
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
        return sub_800CE514_vr05(actor_address);
    }
    if (flags & 0x10)
    {
        return sub_800CE63C_vr05(actor_address);
    }
    if (flags & 4)
    {
        return sub_800CD890(actor_address);
    }
    return 0;
}

uint32 sub_800C94CC(uint32 actor_address, sint32 state)
{
    uint32 record_address, record_flags, value, flags, callback_address, reset_motion, angle, height;
    sint32 motion;

    FUNCTION_MARKER(0x800C94CC, "vr05");
    record_address = r_u32(actor_address + 0x900);
    record_flags = r_u16(record_address);
    value = r_u32(0x800E4664);
    w_u16(record_address, record_flags | 0x9F);
    flags = r_u32(actor_address + 0xB38);
    w_u16(actor_address + 0xB90, value);
    if (state == 0)
    {
        if (flags & 0x10000)
        {
            w_u16(actor_address + 0x8E0, 3);
            motion = r_s16(0x800C5A76);
        }
        else
        {
            w_u16(actor_address + 0x8E0, 5);
            motion = r_s16(0x800C5A7A);
        }
        sub_80036E78(actor_address + 0x9C, motion, 0, 4);
        sub_800371C4(actor_address + 0x9C, actor_address + 0x724);
    }
    sub_800C876C(actor_address);
    if (sub_800C8314(actor_address))
    {
        return 0x30000;
    }
    reset_motion = 0;
    if (!(flags & 0x30000))
    {
        callback_address = 0x800C8BCC;
        reset_motion = 1;
    }
    else if (flags & 0x40000)
    {
        callback_address = 0x800C965C;
    }
    else if (flags & 0x80000)
    {
        callback_address = 0x800C9728;
    }
    else if (flags & 0x100000)
    {
        callback_address = 0x800C9730;
        reset_motion = 1;
    }
    else if (flags & 0x200000)
    {
        callback_address = 0x800C9980;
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

uint32 sub_800C79E8(uint32 actor_address)
{
    uint32 input_address;
    sint32 count;

    FUNCTION_MARKER(0x800C79E8, "vr05");
    w_u8(actor_address + 0xC34, 0);
    input_address = gcl_get_option(0x6A);
    if (input_address == 0)
    {
        return 0;
    }
    count = (sint32)sub_800C77F8(input_address, actor_address + 0xC35);
    if (count >= 8)
    {
        preserve_result(0);
        return 0xFFFFFFFF;
    }
    w_u8(actor_address + 0xC34, count);
    return 0;
}

uint32 sub_800C9088(uint32 actor_address, sint32 state)
{
    uint32 record_address, record_flags, value, predicate, angle, height;

    FUNCTION_MARKER(0x800C9088, "vr05");
    record_address = r_u32(actor_address + 0x900);
    record_flags = r_u16(record_address);
    value = r_u32(0x800E4664);
    w_u16(record_address, record_flags | 0x9F);
    w_u16(actor_address + 0xB90, value);
    if (state == 0)
    {
        w_u16(actor_address + 0x8E0, 0x10);
        sub_80036E78(actor_address + 0x9C, r_s16(0x800C5A90), 0, 4);
    }
    predicate = sub_800C8314(actor_address);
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
    w_u32(actor_address + 0x8EC, 0x800C8BCC);
    w_u32(actor_address + 0x8F4, 0);
    w_u16(actor_address + 0x70, 0);
    w_u16(actor_address + 0x6C, 0);
    return sub_800371C4(actor_address + 0x9C, 0);
}

uint32 sub_800CE39C(uint32 actor_address)
{
    uint32 sentinel, substate;

    FUNCTION_MARKER(0x800CE39C, "vr05");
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

uint32 sub_800C965C(uint32 actor_address, sint32 state)
{
    uint32 record_address, record_flags, value, angle, predicate;

    FUNCTION_MARKER(0x800C965C, "vr05");
    record_address = r_u32(actor_address + 0x900);
    record_flags = r_u16(record_address);
    value = r_u32(0x800E4664);
    w_u16(record_address, record_flags | 0x9F);
    w_u16(actor_address + 0xB90, value);
    if (state == 0)
    {
        w_u16(actor_address + 0x8E0, 4);
        sub_80036E78(actor_address + 0x9C, r_s16(0x800C5A78), 0, 0);
        sub_800CC754(actor_address, 3);
        sub_800371C4(actor_address + 0x9C, actor_address + 0x724);
    }
    sub_800C876C(actor_address);
    angle = r_u32(actor_address + 0xC28);
    w_u16(actor_address + 0x6E, angle);
    predicate = sub_800C8314(actor_address);
    if (predicate)
    {
        return predicate;
    }
    w_u32(actor_address + 0x8EC, 0x800C94CC);
    w_u32(actor_address + 0x8F4, 0);
    w_u16(actor_address + 0x70, 0);
    w_u16(actor_address + 0x6C, 0);
    w_u16(actor_address + 0x64, 0);
    w_u16(actor_address + 0x68, 0);
    return 0x800C94CC;
}

static uint32 sub_800CE514_vr05(uint32 actor_address)
{
    sint32 mode;
    uint32 flags, result;

    FUNCTION_MARKER(0x800CE514, "vr05");
    mode = r_s32(0x800AE1A4);
    if (mode == 5)
    {
        w_u16(actor_address + 0xB22, 1);
        result = 8;
        w_u16(actor_address + 0xB24, result);
    }
    else if (mode == 200)
    {
        sub_800CDB48(actor_address);
        sub_800D1C7C();
        flags = r_u32(actor_address + 0xB70);
        w_u16(actor_address + 0xB22, 1);
        result = (flags & 0x10) ? 0xF : 6;
        w_u16(actor_address + 0xB24, result);
    }
    else if (mode == 0xFF)
    {
        sub_800CDB48(actor_address);
        sub_800D1C7C();
        w_u16(actor_address + 0xB22, 7);
        result = 0x10;
        w_u16(actor_address + 0xB24, result);
    }
    else
    {
        sub_800CDB48(actor_address);
        flags = r_u32(actor_address + 0xB70);
        w_u16(actor_address + 0xB22, 1);
        result = (flags & 0x10) ? 0xE : 5;
        w_u16(actor_address + 0xB24, result);
        w_u8(actor_address + 0xB9C, 0);
    }
    w_u32(actor_address + 0xB28, 0);
    return result;
}

uint32 sub_800C7054(uint32 actor_address)
{
    uint32 object_address, selection_address, previous_state, flags, output_address, hazard_address, mask, visible;

    FUNCTION_MARKER(0x800C7054, "vr05");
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

static sint32 sub_800CEA7C(uint32 actor_address)
{
    uint32 resource_address, data_address, table_address, descriptor_address, selector;
    uint32 source_address, source_tail, destination_address, index, value, zone;
    uint32 address, left_address, lane, left_word, right_word, mask, first_word, second_word;
    sint32 count, limit;

    FUNCTION_MARKER(0x800CEA7C, "vr05");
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

static uint32 sub_800D0E70_vr05(uint32 actor_address)
{
    sint32 substate;
    uint32 predicate, selection;

    FUNCTION_MARKER(0x800D0E70, "vr05");
    substate = r_s16(actor_address + 0xB24);
    if (substate == 0xE)
    {
        predicate = sub_800CEE2C(actor_address);
        if (predicate == 0)
        {
            return predicate;
        }
        sub_800CD760(actor_address);
        selection = r_u32(0x800E4688) ? 0xF6 : 0xF0;
        w_u16(actor_address + 0xB4A, selection);
        w_u32(actor_address + 0xB98, 0xFF);
        return sub_800D1C18();
    }
    if (substate == 0x10)
    {
        predicate = sub_800CEEC4(actor_address);
        if (predicate == 0)
        {
            return predicate;
        }
        if (r_s16(0x800E47F0) < 2)
        {
            sub_800CE39C(actor_address);
        }
        else
        {
            sub_800D1C18();
            sub_800CE2F8(actor_address);
        }
        w_u32(actor_address + 0xB98, 0xFF);
        return 0xFF;
    }
    if (substate == 0x11)
    {
        sub_800D1C18();
        sub_800CE258(actor_address);
        w_u16(actor_address + 0xB4A, 0xF6);
        w_u32(actor_address + 0xB98, 0xFF);
        return 0xFF;
    }
    return substate < 0x11 ? 0xE : 0x11;
}
