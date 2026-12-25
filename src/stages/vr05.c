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
