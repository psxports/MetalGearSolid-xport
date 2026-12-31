#include "vr06.h"
#include "../batch.h"
#include <stdlib.h>
#include <string.h>

uint32 sub_800D9D24(uint32 option)
{
    FUNCTION_MARKER(0x800D9D24, "vr06");
    return gcl_option_integer_or(option & 0xFF, 0);
}

uint32 sub_800D9D48(uint32 option, uint32 default_value)
{
    uint32 parameter_address;

    FUNCTION_MARKER(0x800D9D48, "vr06");
    parameter_address = gcl_get_option(option & 0xFF);
    if (parameter_address)
        return gcl_parameter_to_int(parameter_address) & 0xFFFF;
    return default_value & 0xFFFF;
}

uint32 sub_800D9D90(uint32 option)
{
    FUNCTION_MARKER(0x800D9D90, "vr06");
    return sub_800D9D48(option & 0xFF, 0) & 0xFFFF;
}

uint32 sub_800D9DB4(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address)
{
    uint32 parameter_address;

    FUNCTION_MARKER(0x800D9DB4, "vr06");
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

uint32 sub_800D9E34(uint32 option, uint32 vector_address)
{
    FUNCTION_MARKER(0x800D9E34, "vr06");
    return sub_800D9DB4(option & 0xFF, 0, 0, 0, vector_address);
}

uint32 sub_800D5668(void)
{
    FUNCTION_MARKER(0x800D5668, "vr06");
    return r_u32(0x800E4CB0);
}

uint32 sub_800D9E64(uint32 message_id, uint32 candidate_count, uint32 codes_address)
{
    uint32 message_storage;
    uint32 message_address;
    uint32 remaining;
    uint32 code;
    uint32 index;
    uint32 result;

    FUNCTION_MARKER(0x800D9E64, "vr06");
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
                w_u32(0x800E4E40, r_u16(message_address + 6));
            }
        }
        --remaining;
        message_address += 20;
    }
    return result;
}

uint32 sub_800D9F54(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address)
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

    FUNCTION_MARKER(0x800D9F54, "vr06");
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

uint32 sub_800DA214(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result)
{
    uint32 entry_address;
    uint32 index;
    uint32 resource_address;
    uint32 result;

    FUNCTION_MARKER(0x800DA214, "vr06");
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

sint32 sub_800DAD68(uint32 actor_address, uint32 flags, uint32 duration)
{
    uint32 packets_address;
    uint32 draw_mode;
    uint32 first_word;
    uint32 second_word;
    uint32 third_word;
    uint32 fourth_word;
    uint32 brightness;

    FUNCTION_MARKER(0x800DAD68, "vr06");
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

uint32 sub_800DAADC(uint32 actor_address)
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

    FUNCTION_MARKER(0x800DAADC, "vr06");
    if (r_u32(0x800AE0A8) == 0)
    {
        message = sub_800D9E64(r_u16(actor_address + 0x20), 2, 0x800C5D8C);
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

uint32 sub_800DAE94(uint32 flags, uint32 duration)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800DAE94, "vr06");
    actor_address = actor_new(3, 60);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800DAADC, 0x800DAD38, 0x800E4808);
    if (sub_800DAD68(actor_address, flags, duration) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, 0x62FE);
    return actor_address;
}

uint32 sub_800DAF34(uint32 message_id)
{
    uint32 actor_address;
    uint32 flags;
    uint32 duration;

    FUNCTION_MARKER(0x800DAF34, "vr06");
    actor_address = actor_new(3, 60);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800DAADC, 0x800DAD38, 0x800E4808);
    flags = sub_800D9D24(109);
    duration = sub_800D9D24(115);
    if (sub_800DAD68(actor_address, flags, duration) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, message_id);
    return actor_address;
}

uint32 sub_800D7790(uint32 unused_parameter, uint32 vector_address)
{
    uint32 count;
    uint32 parameter_address;

    FUNCTION_MARKER(0x800D7790, "vr06");
    count = 0;
    while ((parameter_address = gcl_next_parameter()) != 0)
    {
        gcl_parameter_to_vector(parameter_address, vector_address);
        vector_address += 8;
        ++count;
    }
    return count;
}

void sub_800E2C3C(uint32 actor_address)
{
    uint32 previous_address;
    uint32 current_address;
    uint32 output_address;
    uint32 first;
    uint32 second;
    sint32 count;
    sint32 value;

    FUNCTION_MARKER(0x800E2C3C, "vr06");
    previous_address = 0x800C6336;
    count = r_s16(0x800C6334);
    w_u16(0x1F800004, 0);
    output_address = actor_address + 0x1CF8;
    current_address = 0x800C633C;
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

uint32 sub_800D2B34(uint32 value, uint32 incoming_result)
{
    FUNCTION_MARKER(0x800D2B34, "vr06");
    w_u32(0x800E4C44, value);
    return incoming_result;
}

uint32 sub_800D76FC(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D76FC, "vr06");
    actor_address = actor_new(5, 0x2C);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800D7490, 0x800D752C, 0x800E478C);
    if ((sint32)sub_800D75F4(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D6974(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D6974, "vr06");
    actor_address = actor_new(4, 0xBC);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800D6508, 0x800D6740, 0x800E4710);
    if ((sint32)sub_800D67E8(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800DAA48(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800DAA48, "vr06");
    actor_address = actor_new(1, 0x48);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800DA7B4, 0x800DA888, 0x800E47FC);
    if ((sint32)sub_800DA8D4(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D6F28(uint32 actor_address)
{
    FUNCTION_MARKER(0x800D6F28, "vr06");
    return sub_800CB064(actor_address);
}

uint32 sub_800C8670(uint32 actor_address, uint32 incoming_result)
{
    FUNCTION_MARKER(0x800C8670, "vr06");
    return sub_800C6B5C(actor_address, incoming_result);
}

uint32 sub_800C7CC0(uint32 actor_address)
{
    uint32 count_word, message_address, code, pointer, offset, result;
    sint32 remaining;
    sint16 position[3];

    FUNCTION_MARKER(0x800C7CC0, "vr06");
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
            if (r_u32(0x800E4B84 + offset) == 2)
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

uint32 sub_800C7EE0(uint32 actor_address)
{
    FUNCTION_MARKER(0x800C7EE0, "vr06");
    sub_800C7CC0(actor_address);
    return sub_800C63C4(actor_address);
}

uint32 sub_800E1514(void)
{
    uint32 descriptor[6];
    uint32 pixels_address, first, second, bytes;
    uint32 *pixels;
    sint32 width, height;
    PSX_RECT *texture_rectangle;
    PSX_RECT palette_rectangle;

    FUNCTION_MARKER(0x800E1514, "vr06");
    lookup_texture_resource(descriptor, 43, 42);
    pixels_address = descriptor[0];
    width = r_s16(0x800C632C);
    height = r_s16(0x800C632E);
    bytes = width > 0 && height > 0 ? (uint32)width * (uint32)height * 2 : 0;
    bytes = (bytes + 3) & ~3u;
    texture_rectangle = (PSX_RECT *)psx_addr(0x800C6328, 8);
    pixels = (uint32 *)psx_addr(pixels_address, bytes);
    LoadImagePSX(texture_rectangle, pixels);
    first = r_u32(0x800C6328);
    first = r_u32(0x800C6328);
    second = r_u32(0x800C632C);
    second = r_u32(0x800C632C);
    palette_rectangle.x = (sint16)first;
    palette_rectangle.y = (sint16)(first >> 16);
    palette_rectangle.w = (sint16)second;
    palette_rectangle.h = (sint16)(second >> 16);
    pixels_address = descriptor[1];
    height = r_u16(0x800C632E);
    palette_rectangle.w = 16;
    palette_rectangle.h = 1;
    palette_rectangle.y = (sint16)((uint16)palette_rectangle.y + (uint32)height);
    pixels = (uint32 *)psx_addr(pixels_address, 32);
    LoadImagePSX(&palette_rectangle, pixels);
    return ((uint32)(sint32)palette_rectangle.y << 6) | (((uint16)palette_rectangle.x >> 4) & 0x3F);
}

uint64 sub_800E3008(uint32 actor_address)
{
    uint32 index;
    uint32 first;
    uint32 second;
    uint32 address;
    uint32 lane;

    FUNCTION_MARKER(0x800E3008, "vr06");
    for (index = 0; index < 4; ++index)
    {
        initialize_menu_texture_pair(0x800C6840 + index * 120, 0, 0);
    }
    w_u16(actor_address + 0x24, 0);
    w_u16(actor_address + 0x22, 3);
    w_u16(actor_address + 0x20, 0);
    first = r_u32(0x800C6858);
    first = r_u32(0x800C6858);
    second = r_u32(0x800C685C);
    second = r_u32(0x800C685C);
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

uint32 sub_800E3694(uint32 owner_address, uint32 script_address)
{
    uint32 actor_address;
    uint32 flags;

    FUNCTION_MARKER(0x800E3694, "vr06");
    flags = r_u32(0x800ADB44);
    w_u32(0x800ADB44, flags | 0x4000);
    actor_address = actor_new(3, 788);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800E30A0, 0x800E3518, 0x800E49B4);
    if ((sint32)sub_800E3520(actor_address, script_address) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 40, owner_address);
    return actor_address;
}

uint32 sub_800DBFF8(uint32 actor_address, uint32 texture_hash, uint32 packet_address, uint32 x, uint32 y)
{
    uint32 texture_address;
    uint32 page;
    uint32 coordinate;
    uint32 color_index;
    uint32 color;
    uint32 blue;
    uint32 palette;

    FUNCTION_MARKER(0x800DBFF8, "vr06");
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
    color = r_u32(0x800C5D94 + color_index * 12);
    w_u8(packet_address + 8, color);
    color_index = r_u32(actor_address + 0x80);
    color = r_u32(0x800C5D98 + color_index * 12);
    w_u8(packet_address + 9, color);
    color_index = r_u32(actor_address + 0x80);
    blue = r_u32(0x800C5D9C + color_index * 12);
    w_u16(packet_address + 20, 160);
    w_u16(packet_address + 12, x);
    w_u16(packet_address + 14, y);
    w_u16(packet_address + 22, 224);
    w_u8(packet_address + 10, blue);
    palette = r_u16(texture_address + 6);
    w_u16(packet_address + 18, palette);
    return palette;
}

uint32 sub_800DC120(uint32 actor_address)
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

    FUNCTION_MARKER(0x800DC120, "vr06");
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
    name_address = side ? 0x800E4868 : 0x800E4874;
    texture_hash = string_code(name_address);
    sub_800DBFF8(actor_address, texture_hash, packet_address, 160, 0xFFFFFF90);
    next = r_u32(actor_address + 0x74) + 1;
    w_u32(actor_address + 0x6C, 0);
    side = r_u32(actor_address + 0x70);
    w_u32(actor_address + 0x70, (side + 1) & 1);
    quotient = (uint32)((sint32)next / 3);
    product = quotient * 3;
    w_u32(actor_address + 0x74, next - product);
    return product;
}

uint32 sub_800DC21C(uint32 actor_address)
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

    FUNCTION_MARKER(0x800DC21C, "vr06");
    sub_800DC120(actor_address);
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

uint32 sub_800DC6A0(uint32 actor_address)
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

    FUNCTION_MARKER(0x800DC6A0, "vr06");
    step = (uint32)(r_s32(actor_address + 0xCC) / 2);
    sub_800DC4D0(actor_address);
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

uint32 sub_800DC82C(uint32 actor_address)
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

    FUNCTION_MARKER(0x800DC82C, "vr06");
    sub_800DC6A0(actor_address);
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

uint32 sub_800DC4D0(uint32 actor_address)
{
    FUNCTION_MARKER(0x800DC4D0, "vr06");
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
    current_color = r_u32(0x800C5E54 + (sequence << 2));
    next = (uint32)((sint32)next % 4);
    next_color = r_u32(0x800C5E54 + (next << 2));
    current_offset = current_color * 12;
    next_offset = next_color * 12;
    for (component = 0; component < 3; ++component)
    {
        palette = r_u32(actor_address + 0xD4);
        phase = r_u32(actor_address + 0xD0);
        table_address = 0x800C5DC4 + palette * 36;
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

uint32 sub_800DCA00(uint32 actor_address, uint32 script_address)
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

    FUNCTION_MARKER(0x800DCA00, "vr06");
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
    texture_hash = string_code(0x800E488C);
    texture_address = find_texture(texture_hash);
    w_u32(actor_address + 0xC4, texture_address);
    texture_hash = string_code(0x800E4898);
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

uint32 sub_800DC30C(uint32 actor_address, uint32 script_address)
{
    uint32 primitive_address;
    uint32 parameter_address;
    uint32 texture_hash;
    uint32 script;

    FUNCTION_MARKER(0x800DC30C, "vr06");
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
    texture_hash = string_code(0x800E4874);
    sub_800DBFF8(actor_address, texture_hash, actor_address + 0x24, 0xFFFFFF60, 0xFFFFFF90);
    texture_hash = string_code(0x800E4868);
    sub_800DBFF8(actor_address, texture_hash, actor_address + 0x3C, 0, 0xFFFFFF90);
    texture_hash = string_code(0x800E4874);
    sub_800DBFF8(actor_address, texture_hash, actor_address + 0x54, 160, 0xFFFFFF90);
    return 0;
}

uint32 sub_800DC44C(uint32 unused_argument, uint32 script_address)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800DC44C, "vr06");
    (void)unused_argument;
    actor_address = actor_new(3, 152);
    if (actor_address == 0)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800DC21C, 0x800DC2CC, 0x800E4880);
    if ((sint32)sub_800DC30C(actor_address, script_address) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800DCC38(uint32 unused_argument, uint32 script_address)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800DCC38, "vr06");
    (void)unused_argument;
    actor_address = actor_new(3, 232);
    if (actor_address == 0)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800DC82C, 0x800DC8EC, 0x800E48A4);
    if ((sint32)sub_800DCA00(actor_address, script_address) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800DE588(uint32 unused_argument, uint32 script_address)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800DE588, "vr06");
    (void)unused_argument;
    actor_address = actor_new(5, 3304);
    if (actor_address == 0)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800DE134, 0x800DE1AC, 0x800E48D0);
    if ((sint32)sub_800DE470(actor_address, script_address) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D87B0(uint32 position_address, uint32 parameter, uint32 mode)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D87B0, "vr06");
    actor_address = actor_new(5, 0x108);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D82A4, 0x800D8450, 0x800E47B8);
    if ((sint32)sub_800D8470(actor_address, position_address, parameter, mode) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D4D84(uint32 actor_address)
{
    uint32 remaining, destination_address, source_address, offset;
    uint32 first, second, third, fourth;

    FUNCTION_MARKER(0x800D4D84, "vr06");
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

uint32 sub_800D2CBC(uint32 vector_address, uint32 flags)
{
    uint32 x, y, z, previous_flags, timer;

    FUNCTION_MARKER(0x800D2CBC, "vr06");
    x = r_u16(vector_address);
    w_u16(0x800E4A58, x);
    previous_flags = r_u32(0x800E4A50);
    y = r_u16(vector_address + 2);
    w_u16(0x800E4A5A, y);
    z = r_u16(vector_address + 4);
    timer = r_u32(0x800E49C0);
    w_u32(0x800E4A50, previous_flags | 1 | flags);
    w_u16(0x800E4A5C, z);
    if (!timer)
    {
        w_u32(0x800E49C0, 32);
    }
    return 32;
}

uint32 sub_800D2D84(void)
{
    uint32 remaining;

    FUNCTION_MARKER(0x800D2D84, "vr06");
    if (r_u32(0x800E49C0) == 32)
    {
        play_ui_sound(0, 63, 83);
    }
    remaining = r_u32(0x800E49C0) - 1;
    w_u32(0x800E49C0, remaining);
    if (remaining & 0x80000000)
    {
        w_u32(0x800E49C0, 0);
    }
    return remaining;
}

uint32 sub_800D2D18(void)
{
    uint32 remaining;

    FUNCTION_MARKER(0x800D2D18, "vr06");
    remaining = r_u32(0x800E4C88);
    if (remaining != 0 && !(remaining & 0x80000000))
    {
        sub_8005F5F0(0x800C5CF8, 1);
        sub_8005F5F0(0x800C5CFC, 2);
        remaining = r_u32(0x800E4C88) - 1;
        w_u32(0x800E4C88, remaining);
    }
    else
    {
        w_u32(0x800E4C88, 0);
    }
    return remaining;
}

uint32 sub_800D2DE4(void)
{
    uint32 count, index, entry_address;

    FUNCTION_MARKER(0x800D2DE4, "vr06");
    count = r_u32(0x800E4AC0);
    if (!count || (count & 0x80000000))
    {
        return count;
    }
    index = 0;
    entry_address = 0x800E4C00;
    do
    {
        w_u32(entry_address, 255);
        count = r_u32(0x800E4AC0);
        ++index;
        entry_address += 4;
    } while ((index ^ 0x80000000) < (count ^ 0x80000000));
    return 0;
}

uint32 sub_800D2ADC(uint32 value)
{
    uint32 count, index, entry_address, entry;

    FUNCTION_MARKER(0x800D2ADC, "vr06");
    count = r_u32(0x800E4AC0);
    if (!count || (count & 0x80000000))
    {
        return 0;
    }
    index = 0;
    entry_address = 0x800E4C00;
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

uint32 sub_800D2B54(void)
{
    uint32 scalar, flags, first, second;

    FUNCTION_MARKER(0x800D2B54, "vr06");
    scalar = r_u32(0x800E4AB0);
    w_u32(0x800E4AFC, scalar);
    flags = r_u32(0x800E4C3C);
    /* retain both physical reads and writes of each aligned vector word */
    r_masked_u32(0x800E4C50, 15);
    first = r_masked_u32(0x800E4C50, 15);
    r_masked_u32(0x800E4C54, 15);
    second = r_masked_u32(0x800E4C54, 15);
    w_masked_u32(0x800E4B04, first, 15);
    w_masked_u32(0x800E4B04, first, 15);
    w_masked_u32(0x800E4B08, second, 15);
    w_masked_u32(0x800E4B08, second, 15);
    w_u32(0x800E4B00, flags);
    w_u32(0x800E4AF8, 1);
    return 1;
}

static uint32 sub_800D4E54(uint32 actor_address)
{
    uint32 output_address = actor_address + 0x30;
    uint32 alignment = output_address & 3;
    uint32 right = alignment << 3;
    uint32 left = (0 - right) & 31;
    uint32 left_mask = (1U << (((alignment + 3) & 3) + 1)) - 1;
    uint32 right_mask = (15U << alignment) & 15;
    uint32 first, second, primitive_address, texture_address, code;

    FUNCTION_MARKER(0x800D4E54, "vr06");
    /* retain both physical reads of each aligned parameter word */
    r_masked_u32(0x800E469C, 15);
    first = r_masked_u32(0x800E469C, 15);
    r_masked_u32(0x800E46A0, 15);
    second = r_masked_u32(0x800E46A0, 15);
    w_masked_u32((output_address + 3) & 0xFFFFFFFC, first >> left, left_mask);
    w_masked_u32(output_address & 0xFFFFFFFC, first << right, right_mask);
    w_masked_u32((output_address + 7) & 0xFFFFFFFC, second >> left, left_mask);
    w_masked_u32((output_address + 4) & 0xFFFFFFFC, second << right, right_mask);
    primitive_address = sub_8001C50C(0x412, 1, 0, 0x800C5D20, output_address);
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
    code = string_code(0x800E46A4);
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

uint32 sub_800D4F68(uint32 packets_address, uint32 position_address, uint32 unused_texture_name_address, uint32 y_offset)
{
    uint32 actor_address, output_address, first, second, low, status, y;
    uint32 source_alignment = position_address & 3;
    uint32 source_right = source_alignment << 3;
    uint32 source_left = (0 - source_right) & 31;
    uint32 source_left_mask = (1U << (((source_alignment + 3) & 3) + 1)) - 1;
    uint32 source_right_mask = (15U << source_alignment) & 15;
    uint32 output_alignment, output_right, output_left, output_left_mask, output_right_mask;

    FUNCTION_MARKER(0x800D4F68, "vr06");
    (void)unused_texture_name_address;
    actor_address = actor_new(5, 0x40);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D4D84, 0x800D4E14, 0x800E46AC);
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
    status = sub_800D4E54(actor_address);
    if ((sint32)status < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D2BB8(void)
{
    uint32 owner_address, object_address, scalar, flags, first, second;

    FUNCTION_MARKER(0x800D2BB8, "vr06");
    owner_address = r_u32(0x800B7E50);
    object_address = r_u32(r_u32(owner_address + 0x2C) + 8);
    scalar = sub_8005E6E8(object_address, xport_guest_ref(0x800AE178), 0xFFFFFFFF);
    w_u32(0x800E4AFC, scalar);
    flags = r_u32(0x800AE18C);
    /* retain both physical reads and writes of each aligned vector word */
    r_masked_u32(0x800AE178, 15);
    first = r_masked_u32(0x800AE178, 15);
    r_masked_u32(0x800AE17C, 15);
    second = r_masked_u32(0x800AE17C, 15);
    w_masked_u32(0x800E4B04, first, 15);
    w_masked_u32(0x800E4B04, first, 15);
    w_masked_u32(0x800E4B08, second, 15);
    w_masked_u32(0x800E4B08, second, 15);
    w_u32(0x800E4B00, flags);
    return flags;
}

uint32 sub_800CD254(uint32 actor_address, uint32 mode)
{
    uint32 mask_address, flags, packets_address, effect_address;

    FUNCTION_MARKER(0x800CD254, "vr06");
    mask_address = r_u32(actor_address + 0x4C);
    flags = r_u32(0x800AE18C);
    if (!(r_u32(mask_address) & flags))
    {
        return 0;
    }
    packets_address = r_u32(actor_address + 0x9C) + 0x270;
    if (!mode)
    {
        sub_800D2CBC(actor_address + 0x20, 16);
    }
    if (r_u32(actor_address + 0xB6C))
    {
        sub_8001543C(r_u32(actor_address + 0xB60));
    }
    effect_address = sub_800CE138(packets_address, mode);
    w_u32(actor_address + 0xB60, effect_address);
    w_u32(actor_address + 0xB6C, 30);
    return 30;
}

uint32 sub_800CFD68(uint32 actor_address)
{
    sint32 count;
    uint32 packets_address, flags, next_count;

    FUNCTION_MARKER(0x800CFD68, "vr06");
    count = r_s32(actor_address + 0xB28);
    if (!count)
    {
        sub_800CD254(actor_address, 0);
        packets_address = r_u32(actor_address + 0x9C) + 0x270;
        sub_800D4F68(packets_address, actor_address + 0x20, 0x800E4408, 0);
        w_u32(0x800E4C88, 10);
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

uint32 sub_800CFE00(uint32 actor_address)
{
    uint32 count;

    FUNCTION_MARKER(0x800CFE00, "vr06");
    if (!r_u32(actor_address + 0xB28))
    {
        sub_800CD254(actor_address, 0);
        sub_800D01A4(actor_address);
        w_u32(0x800E4C88, 10);
    }
    count = r_u32(actor_address + 0xB28);
    if (count >= 21)
    {
        return 1;
    }
    w_u32(actor_address + 0xB28, count + 1);
    return 0;
}

uint32 sub_800CFFEC(uint32 actor_address)
{
    uint32 result, count;

    FUNCTION_MARKER(0x800CFFEC, "vr06");
    if (!(r_u32(actor_address + 0xB28) & 31))
    {
        w_u32(actor_address + 0xC04, 0xFFFFFFFF);
        w_u32(actor_address + 0xBF0, 0xFFFFFFFF);
        sub_800CF79C(actor_address);
    }
    result = sub_800CF79C(actor_address);
    w_u16(actor_address + 0xB48, result);
    if (result & 0x8000)
    {
        return 1;
    }
    count = r_u32(actor_address + 0xB28);
    w_u32(actor_address + 0xB28, count + 1);
    return 0;
}

uint32 sub_800D0060(uint32 actor_address)
{
    uint32 result, count;

    FUNCTION_MARKER(0x800D0060, "vr06");
    if (sub_800CFE74(actor_address))
    {
        return 1;
    }
    if (!(r_u32(actor_address + 0xB28) & 31))
    {
        w_u32(actor_address + 0xC04, 0xFFFFFFFF);
        w_u32(actor_address + 0xBF0, 0xFFFFFFFF);
        sub_800CF79C(actor_address);
    }
    result = sub_800CF79C(actor_address);
    w_u16(actor_address + 0xB48, result);
    if (result & 0x8000)
    {
        return 1;
    }
    count = r_u32(actor_address + 0xB28);
    w_u32(actor_address + 0xB28, count + 1);
    return 0;
}

uint32 sub_800D01A4(uint32 actor_address)
{
    uint32 direction;

    FUNCTION_MARKER(0x800D01A4, "vr06");
    direction = sub_800CE6C8(xport_guest_ref(actor_address + 0x20), xport_guest_ref(actor_address + 0xBE0));
    w_u16(actor_address + 0xB48, direction);
    return direction;
}

uint32 sub_800D04D0(uint32 actor_address)
{
    uint32 count;
    uint32 flags;
    uint32 mask;

    FUNCTION_MARKER(0x800D04D0, "vr06");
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

uint32 sub_800D0234(uint32 actor_address)
{
    uint32 owner_address;
    uint32 object_address;
    sint32 previous_index;
    sint32 selected_index;

    FUNCTION_MARKER(0x800D0234, "vr06");
    owner_address = r_u32(actor_address + 0x4C);
    previous_index = r_s8(actor_address + 0xBA0);
    object_address = r_u32(owner_address + 8);
    selected_index = sub_800D5580(object_address, previous_index, actor_address + 0x20);
    if (selected_index < 0)
    {
        w_u8(actor_address + 0xBA0, 0xFF);
        return 0;
    }
    w_u8(actor_address + 0xBA0, selected_index);
    return 1;
}

uint32 sub_800D03C0(uint32 actor_address)
{
    uint32 flags;
    uint32 count;

    FUNCTION_MARKER(0x800D03C0, "vr06");
    if (!(r_u32(0x800E4C5C) & 0x2000))
    {
        return 1;
    }
    flags = r_u32(actor_address + 0xB38);
    count = r_u32(actor_address + 0xB28);
    w_u32(actor_address + 0xB38, flags | 4);
    w_u32(actor_address + 0xB28, count + 1);
    return 0;
}

uint32 sub_800D028C(uint32 actor_address)
{
    sint32 current_index;
    sint32 previous_index;

    FUNCTION_MARKER(0x800D028C, "vr06");
    current_index = r_u8(actor_address + 0xB7E);
    previous_index = r_s8(actor_address + 0xB7D);
    if (current_index == previous_index)
    {
        return 0;
    }
    preserve_result(0);
    current_index = r_u8(actor_address + 0xB7E);
    w_u8(actor_address + 0xB7D, current_index);
    sub_800CF9B8(actor_address);
    return 1;
}

uint32 sub_800D02E8(uint32 actor_address)
{
    uint32 count;
    uint32 global_flags;
    uint32 heading;
    uint32 flags;

    FUNCTION_MARKER(0x800D02E8, "vr06");
    count = r_u32(actor_address + 0xB28);
    if (count == 0)
    {
        global_flags = r_u32(0x800E4C5C);
        if (global_flags & 0x2000)
        {
            w_u16(actor_address + 0xB24, 13);
            return 0;
        }
        heading = r_u32(actor_address + 0xC28);
        w_u32(0x800E4C5C, global_flags | 0x2000);
        w_u16(actor_address + 0xB48, heading);
    }
    count = r_u32(actor_address + 0xB28);
    if (count == 63 && !(r_u8(actor_address + 0xBA1) & 0x10) && !r_u32(0x800E4AD0))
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

uint32 sub_800D0768(uint32 actor_address)
{
    uint16 difference[3];
    uint32 direction;
    uint32 flags;
    uint32 count;

    FUNCTION_MARKER(0x800D0768, "vr06");
    subtract_short_vectors(xport_guest_ref(0x800AE178), xport_guest_ref(actor_address + 0x20), xport_host_ref(difference));
    direction = vector_direction(xport_host_ref(difference));
    w_u16(actor_address + 0xB48, direction);
    flags = r_u32(actor_address + 0xB38);
    count = r_u32(actor_address + 0xB28);
    w_u32(actor_address + 0xB38, flags | 0x02000000);
    if (count == 0)
    {
        sub_800CD254(actor_address, 4);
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

uint32 sub_800D0804(uint32 actor_address)
{
    uint32 count;
    uint32 speed;
    uint32 heading;

    FUNCTION_MARKER(0x800D0804, "vr06");
    count = r_u32(actor_address + 0xB28);
    if (count)
    {
        w_u16(actor_address + 0xB48, 0xFFFF);
    }
    else
    {
        speed = r_u32(0x800E4AD0) ? 150 : 136;
        w_u16(actor_address + 0xB4A, speed);
        sub_800CD254(actor_address, 5);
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

uint32 sub_800D08D4(uint32 actor_address)
{
    uint32 count;
    uint32 heading;

    FUNCTION_MARKER(0x800D08D4, "vr06");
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
        sub_800CD254(actor_address, 5);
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

uint32 sub_800D0968(uint32 actor_address)
{
    uint32 count;
    uint32 speed;
    uint32 heading;

    FUNCTION_MARKER(0x800D0968, "vr06");
    count = r_u32(actor_address + 0xB28);
    if (count)
    {
        w_u16(actor_address + 0xB48, 0xFFFF);
    }
    else
    {
        speed = 136;
        w_u16(actor_address + 0xB4A, speed);
        sub_800CD254(actor_address, 4);
        heading = r_u32(actor_address + 0xC28);
        w_u16(actor_address + 0xB48, heading);
    }
    count = r_u32(actor_address + 0xB28);
    if (count >= 16)
    {
        if (!r_u32(0x800E4AD0))
        {
            w_u16(actor_address + 0xB4A, 243);
        }
        return 1;
    }
    w_u32(actor_address + 0xB28, count + 1);
    return 0;
}

uint32 sub_800D0A70(uint32 actor_address)
{
    uint32 count;

    FUNCTION_MARKER(0x800D0A70, "vr06");
    count = r_u32(actor_address + 0xB28);
    if (count == 20)
    {
        sub_800CD254(actor_address, 5);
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

uint32 sub_800D0578(uint32 actor_address)
{
    uint32 flags;
    uint32 count;
    uint32 heading;
    sint32 state;

    FUNCTION_MARKER(0x800D0578, "vr06");
    if (r_u32(actor_address + 0xB70) & 0x80)
    {
        flags = r_u32(actor_address + 0xB38);
        w_u32(actor_address + 0xB38, flags | 0x00800000);
    }
    count = r_u32(actor_address + 0xB28);
    if (count == 0)
    {
        if (!r_u32(0x800E4AD0))
        {
            state = r_s8(actor_address + 0xB9C);
            if (state < 2)
            {
                w_u16(actor_address + 0xB4A, 136);
            }
            state = r_s8(actor_address + 0xB9C);
            if (state < 4)
            {
                sub_800CD254(actor_address, 4);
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
            sub_800CD254(actor_address, 4);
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
            if (r_u32(0x800E4AD0))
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

uint32 sub_800D3130(uint32 *output)
{
    sint32 selection;

    FUNCTION_MARKER(0x800D3130, "vr06");
    selection = sub_800D309C(3);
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

static uint32 sub_800D318C(uint32 *output)
{
    sint32 selection;

    FUNCTION_MARKER(0x800D318C, "vr06");
    selection = sub_800D309C(2);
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

sint32 sub_800D309C(sint32 divisor)
{
    sint32 dividend;

    FUNCTION_MARKER(0x800D309C, "vr06");
    dividend = r_s32(0x800E4AC4);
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

uint32 sub_800D0AD4(uint32 actor_address)
{
    uint32 flags;
    uint32 count;

    FUNCTION_MARKER(0x800D0AD4, "vr06");
    flags = r_u32(actor_address + 0xB38);
    count = r_u32(actor_address + 0xB28);
    w_u32(actor_address + 0xB38, flags | 4);
    if (count == 20)
    {
        sub_800CD254(actor_address, 5);
        if (!r_u32(0x800E4AD0))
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

sint32 sub_800D6F68(void)
{
    FUNCTION_MARKER(0x800D6F68, "vr06");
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

uint32 sub_800D6FE8(uint32 actor_address)
{
    FUNCTION_MARKER(0x800D6FE8, "vr06");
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
    sint32 mode = sub_800D6F68();
    if (mode < 0) {
        return mode;
    }
    uint32 mode_offset = mode * 4;
    sint32 index = sub_800D6F28(actor_address);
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

uint32 sub_800D71A4(uint32 actor_address)
{
    FUNCTION_MARKER(0x800D71A4, "vr06");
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

uint32 sub_800D741C(void)
{
    FUNCTION_MARKER(0x800D741C, "vr06");
    uint32 actor_address = actor_new(4, 0xA4);
    if (!actor_address) {
        return 0;
    }
    actor_set_named(actor_address, 0x800D6FE8, 0x800D719C, 0x800E4778);
    if ((sint32)sub_800D71A4(actor_address) < 0) {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

static uint32 sub_800D8114(uint32 argument, uint32 context)
{
    FUNCTION_MARKER(0x800D8114, "vr06");
    uint32 actor_address = actor_new(5, 0x390);
    if (actor_address == 0) {
        return 0;
    }
    actor_set_named(actor_address, 0x800D78C8, 0x800D80D4, 0x800E47A0);
    if ((sint32)sub_800D7DE4(actor_address, argument, context) < 0) {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

static uint32 sub_800D09F8(uint32 actor_address)
{
    uint32 count;
    uint32 speed;

    FUNCTION_MARKER(0x800D09F8, "vr06");
    count = r_u32(actor_address + 0xB28);
    if (count == 20)
    {
        sub_800CD254(actor_address, 5);
        speed = r_u32(0x800E4AD0) ? 132 : 244;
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

static uint32 sub_800D607C(uint32 first_address, uint32 second_address, uint32 color)
{
    uint32 actor_address, status;

    FUNCTION_MARKER(0x800D607C, "vr06");
    actor_address = actor_new(5, 0xA8);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D5F68, 0x800D5F9C, 0x800E46C4);
    status = sub_800D5FDC_vr06(actor_address, color);
    if ((sint32)status < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    sub_800D436C(first_address, second_address, actor_address + 0x24);
    w_u32(actor_address + 0xA4, 8);
    return actor_address;
}

static uint32 sub_800D5FDC_vr06(uint32 actor_address, uint32 color)
{
    uint32 primitive_address;

    FUNCTION_MARKER(0x800D5FDC, "vr06");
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

uint32 sub_800E30A0(uint32 actor_address)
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

    FUNCTION_MARKER(0x800E30A0, "vr06");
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
            sub_800E3008(actor_address);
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
    draw_ui_text(0x800E49AC, NULL, 0);
    selected = r_u16(actor_address + 0x24);
    w_u16(actor_address + 0x22, (uint32)selected);
    for (index = 0; index < 3; ++index)
    {
        sub_800E1B0C(0x800C6840 + index * 120);
    }
    sub_800E2E30(actor_address);
    selected = r_s16(actor_address + 0x24);
    frame = r_u32(0x800AE0A0);
    sub_800E19C0(actor_address + 0x38, 0x800C6858 + (uint32)selected * 120, actor_address + frame * 320 + 0x40, actor_address + (frame << 4) + 0x2C0);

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
            result = execute_menu_record(0x800C6840 + (uint32)selected * 120, flags);
            w_u16(actor_address + 0x2E0, 0);
        }
    }
    return result;
}

static uint32 sub_800E19C0(uint32 current_address, uint32 target_address, uint32 packets_address, uint32 panel_address)
{
    uint32 x;
    uint32 y;
    uint32 width;
    uint32 height;

    FUNCTION_MARKER(0x800E19C0, "vr06");
    advance_menu_rectangle(current_address, current_address, target_address);
    x = (uint32)r_s16(current_address);
    y = (uint32)r_s16(current_address + 2);
    width = (uint32)r_s16(current_address + 4);
    height = (uint32)r_s16(current_address + 6);
    return draw_menu_frame(packets_address, panel_address, x, y, width, height);
}

static uint32 sub_800D30DC_vr06(uint32 *output)
{
    uint32 value;

    FUNCTION_MARKER(0x800D30DC, "vr06");
    value = 128;
    if (r_u32(0x800E4C5C) & 1)
    {
        value = 130;
    }
    *output = value;
    return value;
}

void sub_800D2AC4(uint32 index, uint32 value)
{
    FUNCTION_MARKER(0x800D2AC4, "vr06");
    w_u32(0x800E4C00 + (index << 2), value);
}

uint32 sub_800C8734(uint32 unused_argument, uint32 output_address)
{
    uint32 count, parameter_address, value;

    FUNCTION_MARKER(0x800C8734, "vr06");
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

static uint32 sub_800C8790(uint32 unused_argument, uint32 output_address)
{
    uint32 count, parameter_address, value;

    FUNCTION_MARKER(0x800C8790, "vr06");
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

uint32 sub_800C87EC(uint32 unused_argument, uint32 output_address)
{
    uint32 count, parameter_address, value;

    FUNCTION_MARKER(0x800C87EC, "vr06");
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

uint32 sub_800C8690(uint32 actor_address)
{
    uint32 control_address, pointer_address, resource_address, table_address;
    uint32 selector, entry_address, points_address, output_address, copied, value;
    sint32 count;

    FUNCTION_MARKER(0x800C8690, "vr06");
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

uint32 sub_800C8E54(uint32 first_argument, uint32 second_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800C8E54, "vr06");
    actor_address = actor_new(4, 0xC4C);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800C80F4, 0x800C8670, 0x800E39CC);
    sub_800C8994(actor_address, first_argument, second_argument);
    return actor_address;
}

static uint32 sub_800CE768(uint32 actor_address, uint32 record_address)
{
    uint32 count, index;
    sint32 identifier;

    FUNCTION_MARKER(0x800CE768, "vr06");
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

uint32 sub_800D3D30(uint32 actor_address, uint32 record_address)
{
    uint32 count, index;
    sint32 identifier;

    FUNCTION_MARKER(0x800D3D30, "vr06");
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

uint32 sub_800D4B58(uint32 first_argument, uint32 second_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D4B58, "vr06");
    actor_address = actor_new(4, 0x28);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D43C4, 0x800D445C, 0x800E4690);
    sub_800D4688_vr06(actor_address, first_argument, second_argument);
    return actor_address;
}

uint32 sub_800D6E24(uint32 argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D6E24, "vr06");
    actor_address = actor_new(6, 0x15C);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D6CD4, 0x800D6D68, 0x800E4724);
    if ((sint32)sub_800D6D88(actor_address, argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D5114(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue)
{
    uint32 blend_enabled, code, u, v, width, height, right, bottom;
    uint32 page, clut, result;

    FUNCTION_MARKER(0x800D5114, "vr06");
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

uint32 sub_800CD690(uint32 actor_address, uint32 selector)
{
    uint32 entry_address, slot_address, index, callback;

    FUNCTION_MARKER(0x800CD690, "vr06");
    entry_address = 0x800C5B38 + (selector << 2);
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

uint32 sub_800CD6DC(uint32 actor_address, uint32 callback)
{
    uint32 index, slot_address;

    FUNCTION_MARKER(0x800CD6DC, "vr06");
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

uint32 sub_800CF6CC(uint32 actor_address)
{
    uint32 counter, rotation, next;

    FUNCTION_MARKER(0x800CF6CC, "vr06");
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

static uint32 sub_800CF75C(uint32 actor_address)
{
    uint32 counter;

    FUNCTION_MARKER(0x800CF75C, "vr06");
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

uint32 sub_800D0C90(uint32 actor_address)
{
    uint32 flags, counter, mode, action_flags, value;

    FUNCTION_MARKER(0x800D0C90, "vr06");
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

uint32 sub_800D0D24(uint32 actor_address)
{
    uint32 flags, counter, value;

    FUNCTION_MARKER(0x800D0D24, "vr06");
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

uint32 sub_800D0D94(uint32 actor_address)
{
    uint32 flags, counter, value;

    FUNCTION_MARKER(0x800D0D94, "vr06");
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

uint32 sub_800D7490(uint32 actor_address)
{
    uint32 destination, source, first, second, third, fourth, state, flags;

    FUNCTION_MARKER(0x800D7490, "vr06");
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

static uint32 sub_800D57E8(uint32 container_address, uint32 point_address, uint32 identifier)
{
    uint32 header_address, records_address, record_address, count, index, code;
    sint32 signed_count, coordinate, boundary;

    FUNCTION_MARKER(0x800D57E8, "vr06");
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

uint32 sub_800D58CC(uint32 container_address, uint32 point_address)
{
    uint32 header_address, records_address, record_address, count, index, code;
    sint32 signed_count, coordinate, boundary;

    FUNCTION_MARKER(0x800D58CC, "vr06");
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

uint32 sub_800CD79C(uint32 actor_address)
{
    uint32 result, object_address, flags;

    FUNCTION_MARKER(0x800CD79C, "vr06");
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

static uint32 sub_800CDCA4(uint32 actor_address)
{
    uint32 value, step, flags, retain;
    sint32 mode;

    FUNCTION_MARKER(0x800CDCA4, "vr06");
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
            step = r_u32(0x800E4C80);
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

uint32 sub_800D4378(void)
{
    uint32 counter;

    FUNCTION_MARKER(0x800D4378, "vr06");
    if (!r_s16(0x800E4C3A))
    {
        return 0xFF;
    }
    if (r_u32(0x800AE1A4) != 0xFF)
    {
        return 0xFF;
    }
    counter = r_u16(0x800E4C38);
    w_u16(0x800E4C3A, 0);
    counter += 1;
    w_u16(0x800E4C38, counter);
    return counter;
}

static uint32 sub_800D45C0(void)
{
    uint32 flags, result, global_flags;

    FUNCTION_MARKER(0x800D45C0, "vr06");
    flags = r_u32(0x800E4C5C);
    result = flags | 0x1000;
    if (flags & 0x1000)
    {
        return result;
    }
    w_u32(0x800E4C5C, result);
    global_flags = r_u32(0x800ADB44);
    w_u32(0x800E4A4C, 0);
    result = global_flags | 0x10000000;
    w_u32(0x800ADB44, result);
    return result;
}

uint32 sub_800E05A4(uint32 packet_address, uint32 frame)
{
    uint32 result;

    FUNCTION_MARKER(0x800E05A4, "vr06");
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

uint32 sub_800D6C48(uint32 actor_address)
{
    uint32 mode, object_address, flags, object_reference, result;

    FUNCTION_MARKER(0x800D6C48, "vr06");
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

static uint32 sub_800DF0FC_vr06(uint32 rectangle_address)
{
    uint32 cursor, row, y, x;

    FUNCTION_MARKER(0x800DF0FC, "vr06");
    cursor = r_u32(0x800C5E6C);
    row = r_u32(0x800C5E70);
    w_u16(rectangle_address + 4, 0x10);
    w_u16(rectangle_address + 6, 1);
    w_u16(rectangle_address + 2, row);
    y = r_u16(rectangle_address + 2);
    w_u16(rectangle_address, cursor);
    cursor += 0x10;
    w_u32(0x800C5E6C, cursor);
    x = r_u16(rectangle_address);
    return ((y << 6) | ((x >> 4) & 0x3F)) & 0xFFFF;
}

uint32 sub_800CC488(uint32 actor_address, uint32 frame)
{
    uint32 result, child_address;
    sint32 action;

    FUNCTION_MARKER(0x800CC488, "vr06");
    w_u16(actor_address + 0xB90, 3000);
    if (!frame)
    {
        w_u16(actor_address + 0x8E2, 0x0000000B);
        action = r_s16(0x800C5AA6);
        sub_80036ED8(actor_address + 0x9C, action, 0, 4, 0x3FE);
    }
    result = r_u32(actor_address + 0xB38) & 0x00000004;
    if (result)
    {
        return result;
    }
    w_u16(actor_address + 0x8E2, 0);
    action = r_s16(0x800C5A90);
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

uint32 sub_800CC538(uint32 actor_address, uint32 frame)
{
    uint32 result, child_address;
    sint32 action;

    FUNCTION_MARKER(0x800CC538, "vr06");
    w_u16(actor_address + 0xB90, 3000);
    if (!frame)
    {
        w_u16(actor_address + 0x8E2, 0x0000000E);
        action = r_s16(0x800C5AAC);
        sub_80036ED8(actor_address + 0x9C, action, 0, 4, 0x3FE);
    }
    result = r_u32(actor_address + 0xB38) & 0x00002000;
    if (result)
    {
        return result;
    }
    w_u16(actor_address + 0x8E2, 0);
    action = r_s16(0x800C5A90);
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

static uint32 sub_800CC850_vr06(uint32 actor_address, uint32 frame)
{
    uint32 result, child_address;
    sint32 action;

    FUNCTION_MARKER(0x800CC850, "vr06");
    w_u16(actor_address + 0xB90, 0);
    if (!frame)
    {
        w_u16(actor_address + 0x8E2, 0x00000013);
        action = r_s16(0x800C5AB6);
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
    action = r_s16(0x800C5A90);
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

uint32 sub_800CC6B4(uint32 actor_address, uint32 frame)
{
    uint32 result, child_address;
    sint32 action;

    FUNCTION_MARKER(0x800CC6B4, "vr06");
    w_u16(actor_address + 0xB90, 0);
    if (!frame)
    {
        w_u16(actor_address + 0x8E2, 0x00000016);
        action = r_s16(0x800C5ABC);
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
    action = r_s16(0x800C5A90);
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

uint32 sub_800C6BB4(uint32 first_argument, uint32 second_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800C6BB4, "vr06");
    actor_address = actor_new(5, 0x28);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800C6A20, 0x800C6B40, 0x800E3890);
    if ((sint32)sub_800C6B48(actor_address, first_argument, second_argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D59F8(uint32 actor_address, uint32 first_argument, uint32 second_argument)
{
    uint32 result, count, next, value;

    FUNCTION_MARKER(0x800D59F8, "vr06");
    w_u32(actor_address + 0x20, 0);
    result = sub_800D57E8(first_argument, second_argument, 0xCA85);
    if (result)
    {
        w_u32(actor_address + 0x24, 60);
        return 0;
    }
    count = r_u32(actor_address + 0x24);
    if ((sint32)count <= 0)
    {
        return sub_800D57E8(first_argument, second_argument, 0xDC55);
    }
    next = r_u32(actor_address + 0x24);
    value = 360 - (count << 1);
    w_u32(actor_address + 0x20, value);
    w_u32(actor_address + 0x24, next - 1);
    return 1;
}

uint32 sub_800D75F4(uint32 actor_address, uint32 controller, uint32 output_address)
{
    uint32 primitive_address, state, code, texture_address, packets_address;

    FUNCTION_MARKER(0x800D75F4, "vr06");
    w_u32(actor_address + 0x24, controller);
    primitive_address = sub_8001C50C(0x412, 1, 0, 0x800C5D80, 0x800C5D78);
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
    code = string_code(0x800E4784);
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

uint32 sub_800D5BE8(uint32 actor_address)
{
    uint32 selector, pose_address, root_address, state_address, state, resource_address;
    sint32 identifier, index;

    FUNCTION_MARKER(0x800D5BE8, "vr06");
    selector = sub_800D5AC0(actor_address);
    if (!selector)
    {
        return 0;
    }
    if (r_s16(0x800E4E3A) >= 0x30)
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
    sub_800D5B50_vr06();
    root_address = r_u32(0x800B7E50);
    index = r_s16(0x800E4E38);
    state_address = r_u32(root_address + 0x2C);
    identifier = r_s16(root_address + 0x78);
    state = r_u32(state_address);
    resource_address = r_u32(actor_address + 0x20);
    index -= 1;
    w_u32(0x800AE130, state);
    return sub_800D546C_vr06(pose_address, selector, identifier, index, resource_address);
}

uint32 sub_800D5AC0(uint32 actor_address)
{
    uint32 root_address, link_address, resource_address, result, mode;

    FUNCTION_MARKER(0x800D5AC0, "vr06");
    root_address = r_u32(0x800B7E50);
    link_address = r_u32(root_address + 0x2C);
    resource_address = r_u32(link_address + 8);
    result = sub_800D3FF8();
    if (!result)
    {
        return 0;
    }
    result = sub_800D59F8(actor_address, resource_address, 0x800AE190);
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

uint32 sub_800C9654(sint32 first_angle, sint32 second_angle)
{
    uint32 difference;

    FUNCTION_MARKER(0x800C9654, "vr06");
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

static uint32 sub_800D546C_vr06(uint32 pose_address, uint32 selector, sint32 identifier, sint32 index, uint32 resource_address)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D546C, "vr06");
    actor_address = actor_new(4, 0x54);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D5084, 0x800D53F4, 0x800E46B8);
    w_u32(actor_address + 0x4C, index);
    if ((sint32)sub_800D5214(actor_address, pose_address, selector, identifier) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x48, resource_address);
    return actor_address;
}

static uint32 sub_800D5084(uint32 actor_address)
{
    uint32 count, next, scaled, value, primitive_address;
    sint32 quotient;

    FUNCTION_MARKER(0x800D5084, "vr06");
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

uint32 sub_800C9848(uint32 actor_address)
{
    uint32 control_address;

    FUNCTION_MARKER(0x800C9848, "vr06");
    control_address = actor_address + 0x904;
    sub_8002F614(control_address, 7, 5, 0, 3, 0x800C5CD8);
    sub_8002ED58(control_address, actor_address + 0x20);
    return sub_8002F0C8(control_address);
}

uint32 sub_800CDFC4(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CDFC4, "vr06");
    if (r_s16(actor_address + 0x8E0) < 49)
    {
        sub_800CBCD0(actor_address);
        sub_800CDDA4(actor_address);
        sub_800CDC4C(actor_address);
        sub_800CDCA4(actor_address);
        sub_800D29C4(actor_address);
        sub_800CD714(actor_address);
    }
    return sub_800CC150(actor_address);
}

static uint32 sub_800D59C0(uint32 container_address, uint32 point_address)
{
    FUNCTION_MARKER(0x800D59C0, "vr06");
    if (r_s16(0x800E4E3A) <= 0)
    {
        return 0;
    }
    return sub_800D58CC(container_address, point_address);
}

uint32 sub_800D6328(uint32 actor_address, uint32 parent_address, sint32 joint_index)
{
    uint32 object_address;

    FUNCTION_MARKER(0x800D6328, "vr06");
    object_address = actor_address + 0x28;
    /* the original diagnostic call has no effects and its result is discarded */
    preserve_result(0x800E46D0);
    sub_800369B8(object_address, 0x3B88, 0x36D, 0);
    attach_character_object_joint(object_address, parent_address, joint_index);
    return 0;
}

uint32 sub_800C8ED8(uint32 actor_address)
{
    uint32 record_address, flags, callback_address, object_address;

    FUNCTION_MARKER(0x800C8ED8, "vr06");
    record_address = r_u32(actor_address + 0x900);
    flags = r_u16(record_address + 6);
    if (!(flags & 2))
    {
        return 0;
    }
    object_address = actor_address + 0x9C;
    if (r_s16(record_address + 0x3E) == 0x24)
    {
        callback_address = 0x800CAA50;
    }
    else
    {
        callback_address = 0x800CAE48;
    }
    w_u32(actor_address + 0x8EC, callback_address);
    w_u32(actor_address + 0x8F4, 0);
    w_u16(actor_address + 0x70, 0);
    w_u16(actor_address + 0x6C, 0);
    sub_800371C4(object_address, 0);
    w_u16(record_address + 6, 0);
    return 1;
}

static uint32 sub_800D639C(uint32 reference_value, uint32 parent_address, sint32 joint_index, uint32 mode, uint32 unused_argument, uint32 source_address, uint32 configuration)
{
    uint32 actor_address;
    uint32 address, left_address, lane, left_word, right_word, mask;
    uint32 first_word, second_word;

    FUNCTION_MARKER(0x800D639C, "vr06");
    (void)unused_argument;
    actor_address = actor_new(5, 0x124);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D6134, 0x800D6308, 0x800E46E4);
    if ((sint32)sub_800D6328(actor_address, parent_address, joint_index) < 0)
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

static uint32 sub_800D3754_vr06(uint32 target_value, uint32 record_address)
{
    uint32 value, minimum, comparison;

    FUNCTION_MARKER(0x800D3754, "vr06");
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
    minimum = r_u32(0x800E4C44);
    comparison = (sint32)value < (sint32)minimum;
    if (comparison)
    {
        w_u32(record_address + 0x14, minimum);
    }
    return sub_800D2B34(0, comparison);
}

uint32 sub_800D279C(uint32 actor_address)
{
    sint32 state;

    FUNCTION_MARKER(0x800D279C, "vr06");
    state = r_s16(actor_address + 0xB22);
    if (state == 8)
    {
        sub_800D20C4(actor_address);
    }
    else if (state < 9)
    {
        if (state == 7)
        {
            sub_800D1DAC(actor_address);
        }
    }
    else if (state == 9)
    {
        sub_800D1EC4(actor_address);
    }
    else if (state == 10)
    {
        sub_800D21E8_vr06(actor_address);
    }
    if (r_u32(0x800E4AD0) == 1)
    {
        return 1;
    }
    return sub_800CF374_vr06(actor_address);
}

static uint32 sub_800D34B8(uint32 actor_address)
{
    uint32 counter, index, entry_address, child_address, count, sound_code;
    sint32 selected_sound, sound_value, distance, minimum_distance;

    FUNCTION_MARKER(0x800D34B8, "vr06");
    counter = r_u32(0x800E4AD4) - 1;
    w_u32(0x800E4AD4, counter);
    if ((sint32)counter < 0)
    {
        w_u32(0x800E4AD4, 0);
    }
    counter = r_u32(0x800E4AD4);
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
    w_u32(0x800E4AD4, 0x1E);
    sound_code = sub_800D31F4(selected_sound);
    return sub_8003472C(0, sound_code);
}

static uint32 sub_800D35A0_vr06(uint32 record_address)
{
    uint32 state, value, link_address, mode, count, limit, result;

    FUNCTION_MARKER(0x800D35A0, "vr06");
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
        value = r_u32(0x800E4B48) + 1;
        w_u32(0x800E4B48, value);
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
    mode = r_u32(0x800E4AD0);
    if (!mode)
    {
        value = r_u32(0x800E4C20) & 1;
        if (!value)
        {
            return 0;
        }
        result = sub_800D2F48_vr06();
        w_u32(record_address + 4, state);
        w_u32(record_address + 8, 0);
        return result;
    }
    if (mode != 1)
    {
        return mode;
    }
    limit = r_u32(0x800E4B4C);
    count = r_u32(0x800E4B48);
    if ((sint32)count >= (sint32)(limit + 1) && limit != 0xFF)
    {
        return 0xFF;
    }
    if ((sint32)count < 0)
    {
        w_u32(0x800E4B48, 0);
    }
    result = sub_800D2F48_vr06();
    w_u32(record_address + 4, state);
    w_u32(record_address + 8, 0);
    (void)r_u32(0x800E4B4C);
    (void)r_u32(0x800E4B48);
    return preserve_result(result);
}

uint32 sub_800CD4E4(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CD4E4, "vr06");
    if (r_s16(actor_address + 0xB92) != 2)
    {
        return 2;
    }
    return sub_800D607C(0x800AE190, actor_address + 0x20, 0x8F);
}

uint32 sub_800D32B4(void)
{
    uint32 now, previous;

    FUNCTION_MARKER(0x800D32B4, "vr06");
    if (r_s32(0x800E4C28) >= 6000)
    {
        return 0;
    }
    now = get_frame_clock();
    previous = r_u32(0x800E4C2C);
    if ((sint32)(now - previous) < 0x29)
    {
        return 1;
    }
    if (r_s16(0x800E4C32))
    {
        sub_80034898(0x800AE190, 10, 2);
    }
    now = get_frame_clock();
    w_u32(0x800E4C2C, now);
    return now;
}

uint32 sub_800D42F0(uint32 actor_address)
{
    uint32 message_words[2];
    uint32 count, message_address, code;

    FUNCTION_MARKER(0x800D42F0, "vr06");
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
            w_u16(0x800E4C32, 1);
        }
        else if (code == 0xED7F)
        {
            w_u16(0x800E4C32, 0);
        }
        count -= 1;
        message_address += 0x14;
    } while ((sint32)count > 0);
    return message_address;
}

uint32 sub_800C9250(uint32 actor_address)
{
    uint32 record_address;

    FUNCTION_MARKER(0x800C9250, "vr06");
    if (sub_800C8FC0() || sub_800C8ED8(actor_address) || sub_800C9194(actor_address))
    {
        record_address = r_u32(actor_address + 0x900);
        w_u16(record_address, 1);
        return 1;
    }
    return 0;
}

uint32 sub_800CF0FC(uint32 actor_address)
{
    uint32 vector_address, hazard_address, hazard_data, zone, mask;
    sint32 selector;

    FUNCTION_MARKER(0x800CF0FC, "vr06");
    vector_address = actor_address + 0xBE0;
    selector = r_s8(actor_address + 0xBA0);
    sub_800D5534(selector, vector_address);
    hazard_address = r_u32(actor_address + 0x4C);
    hazard_data = r_u32(hazard_address + 8);
    zone = sub_8005E6E8(hazard_data, xport_guest_ref(vector_address), 0xFFFFFFFF);
    hazard_address = r_u32(actor_address + 0x4C);
    w_u32(actor_address + 0xBF4, zone);
    mask = r_u32(hazard_address);
    w_u32(actor_address + 0xBF8, mask);
    return mask;
}

uint32 sub_800CF578(uint32 actor_address)
{
    uint32 value;

    FUNCTION_MARKER(0x800CF578, "vr06");
    w_u16(actor_address + 0xB22, 5);
    w_u16(actor_address + 0xB24, 5);
    value = sub_800D5668();
    w_u8(actor_address + 0xBA0, value);
    w_u32(actor_address + 0xB28, 0);
    return value;
}

uint32 sub_800CFCD4(uint32 actor_address)
{
    uint32 timer, flags, mask;

    FUNCTION_MARKER(0x800CFCD4, "vr06");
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

static uint32 sub_800D0B58(uint32 actor_address)
{
    uint32 hazard_address, mask, bits, hazard_data, zone, prior_zone;
    sint32 distance;

    FUNCTION_MARKER(0x800D0B58, "vr06");
    sub_800CE9FC();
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

uint32 sub_800D0BF4(uint32 actor_address)
{
    uint32 flags, previous, value, frame;

    FUNCTION_MARKER(0x800D0BF4, "vr06");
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

uint32 sub_800D106C(uint32 actor_address)
{
    sint32 state;
    uint32 value;

    FUNCTION_MARKER(0x800D106C, "vr06");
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
            sub_800CECD0(actor_address);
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
    sub_800CECD0(actor_address);
    w_u32(actor_address + 0xB28, 0);
    return 0;
}

uint32 sub_800CDBA4(uint32 actor_address)
{
    uint32 hazard_address, hazard_data, position_address, predicate, result, flags;
    sint32 first_value, second_value, third_value;

    FUNCTION_MARKER(0x800CDBA4, "vr06");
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
    predicate = sub_800D59C0(hazard_data, position_address);
    if (!predicate)
    {
        return 0;
    }
    first_value = r_s16(actor_address + 0xB8C);
    second_value = r_s16(actor_address + 0xB8E);
    third_value = r_s16(actor_address + 0xB90);
    result = sub_800D5678(hazard_data, position_address, first_value, second_value, third_value);
    if ((sint32)result < 0)
    {
        return result;
    }
    flags = r_u8(actor_address + 0xBA1) | 0x10;
    w_u8(actor_address + 0xBA1, flags);
    return flags;
}

uint32 sub_800CE034(uint32 actor_address)
{
    uint32 record_address, record_flags, mode, direction, angle, frame_flag, actor_flag, result;
    sint32 current, target;

    FUNCTION_MARKER(0x800CE034, "vr06");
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

uint32 sub_800CDC4C(uint32 actor_address)
{
    uint32 result;

    FUNCTION_MARKER(0x800CDC4C, "vr06");
    w_u8(actor_address + 0xBA1, 0);
    sub_800CD820();
    if (r_u32(0x800E4AD0) == 1)
    {
        return 1;
    }
    result = sub_800CD79C(actor_address);
    result = sub_800CD9E0(actor_address);
    return sub_800CDBA4(actor_address);
}

static uint32 sub_800D1140(uint32 actor_address)
{
    uint32 predicate, frame, flags;

    FUNCTION_MARKER(0x800D1140, "vr06");
    if (r_s16(actor_address + 0xB24) == 3)
    {
        predicate = sub_800CF75C(actor_address);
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
        return sub_800CF450(actor_address);
    }
    if (r_s32(actor_address + 0xB98) < 2)
    {
        return 1;
    }
    return sub_800CD6D4(actor_address);
}

uint32 sub_800D236C(uint32 actor_address)
{
    uint32 flags, result;

    FUNCTION_MARKER(0x800D236C, "vr06");
    if (sub_800CFFEC(actor_address))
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
        sub_800CF450(actor_address);
    }
    flags = r_u8(actor_address + 0xBA1);
    if (flags & 0x10)
    {
        result = sub_800CF578(actor_address);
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

void sub_800D9234(uint32 packet_address, sint32 packet_count)
{
    FUNCTION_MARKER(0x800D9234, "vr06");
    if (packet_count > 0)
    {
        do
        {
            sub_800E37B0_vr06(packet_address);
            w_u8(packet_address + 4, 0x80);
            w_u8(packet_address + 5, 0x80);
            w_u8(packet_address + 6, 0x80);
            packet_count -= 1;
            packet_address += 0x28;
        } while (packet_count > 0);
    }
}

static uint32 sub_800CA9A4(uint32 actor_address, sint32 state)
{
    uint32 predicate, record_address, result;

    FUNCTION_MARKER(0x800CA9A4, "vr06");
    w_u16(actor_address + 0xB90, 0);
    if (state == 0)
    {
        w_u16(actor_address + 0x8E0, 0x15);
        sub_80036E78(actor_address + 0x9C, r_s16(0x800C5ABA), 0, 4);
    }
    predicate = sub_800C9250(actor_address);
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
    w_u32(actor_address + 0x8EC, 0x800C9B08);
    w_u32(actor_address + 0x8F4, 0);
    w_u16(actor_address + 0x70, 0);
    w_u16(actor_address + 0x6C, 0);
    return sub_800371C4(actor_address + 0x9C, 0);
}

uint32 sub_800CB574(uint32 actor_address, sint32 state)
{
    uint32 flags, result;
    sint32 motion;

    FUNCTION_MARKER(0x800CB574, "vr06");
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
                motion = r_s16(0x800C5AE4);
            }
            else
            {
                w_u16(actor_address + 0x8E0, 0x2C);
                motion = r_s16(0x800C5AE8);
            }
        }
        else if (r_s16(actor_address + 0xB5A) < 0x5A)
        {
            w_u16(actor_address + 0x8E0, 0x2B);
            motion = r_s16(0x800C5AE6);
        }
        else
        {
            w_u16(actor_address + 0x8E0, 0x2D);
            motion = r_s16(0x800C5AEA);
        }
        sub_80036E78(actor_address + 0x9C, motion, 0, 4);
    }
    result = r_s16(actor_address + 0xB6);
    if (result == 0)
    {
        return result;
    }
    w_u32(actor_address + 0x8EC, 0x800C9B08);
    w_u32(actor_address + 0x8F4, 0);
    w_u16(actor_address + 0x70, 0);
    w_u16(actor_address + 0x6C, 0);
    return sub_800371C4(actor_address + 0x9C, 0);
}

uint32 sub_800D9A4C(uint32 actor_address, uint32 owner_value, uint32 source_value, uint32 side_length, uint32 mode)
{
    uint32 square, scaled, block_address, packet_address;
    sint32 packet_count;

    FUNCTION_MARKER(0x800D9A4C, "vr06");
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
    sub_800D9234(packet_address, packet_count);
    block_address = r_u32(actor_address + 0x48);
    packet_address = r_u32(block_address + 0x3C);
    sub_800D9234(packet_address, packet_count);
    return 0;
}

uint32 sub_800D9B18(uint32 owner_value, uint32 source_value, uint32 side_length, uint32 mode)
{
    uint32 actor_address, result;

    FUNCTION_MARKER(0x800D9B18, "vr06");
    actor_address = actor_new(3, 0x6C);
    if (actor_address == 0)
    {
        return actor_address;
    }
    actor_set_named(actor_address, 0x800D9620, 0x800D9A1C, 0x800E47D8);
    result = sub_800D9A4C(actor_address, owner_value, source_value, side_length, mode);
    if ((sint32)result < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x60, 1);
    result = string_code(0x800E47E4);
    w_u32(actor_address + 0x20, result);
    return actor_address;
}

uint32 sub_800CB1FC(uint32 actor_address, sint32 state)
{
    uint32 flags, predicate, record_address, result;

    FUNCTION_MARKER(0x800CB1FC, "vr06");
    flags = r_u32(actor_address + 0xB70);
    w_u16(actor_address + 0x8E6, 0);
    w_u16(actor_address + 0xB90, 0);
    w_u32(actor_address + 0xB70, flags | 8);
    if (state == 0)
    {
        w_u16(actor_address + 0x8E0, 0x20);
        sub_80036E78(actor_address + 0x9C, r_s16(0x800C5AD0), 0, 4);
    }
    predicate = sub_800C9250(actor_address);
    if (predicate)
    {
        return predicate;
    }
    if (state == 10)
    {
        w_u32(actor_address + 0x8DC, 1);
        w_u16(actor_address + 0x8E0, 0x25);
        sub_80036E78(actor_address + 0x9C, r_s16(0x800C5ADA), 0, 4);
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
    w_u32(actor_address + 0x8EC, 0x800CB344);
    w_u32(actor_address + 0x8F4, 0);
    w_u16(actor_address + 0x70, 0);
    w_u16(actor_address + 0x6C, 0);
    return sub_800371C4(actor_address + 0x9C, 0);
}

static uint32 sub_800C8848(uint32 actor_address)
{
    uint32 index, value, input_address, slot;
    sint32 count, direction;

    FUNCTION_MARKER(0x800C8848, "vr06");
    for (index = 0; index < 8; index += 1)
    {
        value = r_u16(0x800C5A80 + index * 2);
        w_u32(actor_address + 0xBB0 + index * 4, value);
    }
    input_address = gcl_get_option(0x74);
    if (input_address)
    {
        count = (sint32)sub_800C87EC(input_address, actor_address + 0xBB4);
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
    count = (sint32)sub_800C8790(input_address, actor_address + 0xBD0);
    if (count < 5)
    {
        return 0;
    }
    preserve_result(0);
    return 0xFFFFFFFF;
}

static uint32 sub_800CF234(uint32 actor_address)
{
    uint32 substate;

    FUNCTION_MARKER(0x800CF234, "vr06");
    if (r_u8(actor_address + 0xB7C) == 0xFF)
    {
        sub_800CEF28_vr06(actor_address);
        w_u16(actor_address + 0xB20, 1);
        if (r_u32(0x800E4AF8) == 1)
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

static uint32 sub_800CF5B4(uint32 actor_address)
{
    uint32 hazard_address, hazard_data, zone, prior_zone;
    sint32 distance;

    FUNCTION_MARKER(0x800CF5B4, "vr06");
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

static uint32 sub_800CA0A4_vr06(uint32 actor_address, sint32 state)
{
    uint32 record_address, record_flags, value, predicate, angle, height;

    FUNCTION_MARKER(0x800CA0A4, "vr06");
    record_address = r_u32(actor_address + 0x900);
    record_flags = r_u16(record_address);
    value = r_u32(0x800E4AAC);
    w_u16(record_address, record_flags | 0x9F);
    w_u16(actor_address + 0xB90, value);
    if (state == 0)
    {
        w_u16(actor_address + 0x8E0, 0xD);
        sub_80036E78(actor_address + 0x9C, r_s16(0x800C5AAA), 0, 4);
    }
    predicate = sub_800C9250(actor_address);
    if (predicate)
    {
        return predicate;
    }
    if (!(r_u32(actor_address + 0xB38) & 0x2000000))
    {
        w_u32(actor_address + 0x8EC, 0x800C9B08);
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

uint32 sub_800CF194(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CF194, "vr06");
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

uint32 sub_800D0FE0(uint32 actor_address)
{
    sint32 substate;
    uint32 counter;

    FUNCTION_MARKER(0x800D0FE0, "vr06");
    substate = r_s16(actor_address + 0xB26);
    if (substate == 1)
    {
        if (sub_800CFFEC(actor_address))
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
            sub_800CE9FC_vr06(actor_address);
        }
        counter = r_u32(actor_address + 0xB28);
        w_u32(actor_address + 0xB28, counter + 1);
    }
    return 0;
}

uint32 sub_800CC3A4(uint32 actor_address, sint32 state)
{
    uint32 result, resource_address;

    FUNCTION_MARKER(0x800CC3A4, "vr06");
    if (state == 0)
    {
        w_u16(actor_address + 0x8E2, 10);
        sub_80036ED8(actor_address + 0x9C, r_s16(0x800C5AA4), 0, 4, 0x3FE);
    }
    if (!(r_u32(actor_address + 0xB38) & 2))
    {
        w_u16(actor_address + 0x8E2, 0);
        result = sub_80036ED8(actor_address + 0x9C, r_s16(0x800C5A90), 0, 4, 0);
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

uint32 sub_800D2550(uint32 actor_address)
{
    sint32 substate;
    uint32 flags;

    FUNCTION_MARKER(0x800D2550, "vr06");
    substate = r_s16(actor_address + 0xB24);
    if (substate == 0x20)
    {
        sub_800CDC98(actor_address);
    }
    else if (substate == 0x21)
    {
        sub_800D0FE0(actor_address);
    }
    else if (substate == 0x22)
    {
        sub_800D106C(actor_address);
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
        return sub_800CF450(actor_address);
    }
    if (flags & 0x10)
    {
        return sub_800CF578(actor_address);
    }
    if (flags & 4)
    {
        return sub_800CD890(actor_address);
    }
    return 0;
}

uint32 sub_800CA408(uint32 actor_address, sint32 state)
{
    uint32 record_address, record_flags, value, flags, callback_address, reset_motion, angle, height;
    sint32 motion;

    FUNCTION_MARKER(0x800CA408, "vr06");
    record_address = r_u32(actor_address + 0x900);
    record_flags = r_u16(record_address);
    value = r_u32(0x800E4AAC);
    w_u16(record_address, record_flags | 0x9F);
    flags = r_u32(actor_address + 0xB38);
    w_u16(actor_address + 0xB90, value);
    if (state == 0)
    {
        if (flags & 0x10000)
        {
            w_u16(actor_address + 0x8E0, 3);
            motion = r_s16(0x800C5A96);
        }
        else
        {
            w_u16(actor_address + 0x8E0, 5);
            motion = r_s16(0x800C5A9A);
        }
        sub_80036E78(actor_address + 0x9C, motion, 0, 4);
        sub_800371C4(actor_address + 0x9C, actor_address + 0x724);
    }
    sub_800C96A8(actor_address);
    if (sub_800C9250(actor_address))
    {
        return 0x30000;
    }
    reset_motion = 0;
    if (!(flags & 0x30000))
    {
        callback_address = 0x800C9B08;
        reset_motion = 1;
    }
    else if (flags & 0x40000)
    {
        callback_address = 0x800CA598;
    }
    else if (flags & 0x80000)
    {
        callback_address = 0x800CA664;
    }
    else if (flags & 0x100000)
    {
        callback_address = 0x800CA66C;
        reset_motion = 1;
    }
    else if (flags & 0x200000)
    {
        callback_address = 0x800CA8BC;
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

uint32 sub_800C8924(uint32 actor_address)
{
    uint32 input_address;
    sint32 count;

    FUNCTION_MARKER(0x800C8924, "vr06");
    w_u8(actor_address + 0xC34, 0);
    input_address = gcl_get_option(0x6A);
    if (input_address == 0)
    {
        return 0;
    }
    count = (sint32)sub_800C8734(input_address, actor_address + 0xC35);
    if (count >= 8)
    {
        preserve_result(0);
        return 0xFFFFFFFF;
    }
    w_u8(actor_address + 0xC34, count);
    return 0;
}

uint32 sub_800C9FC4(uint32 actor_address, sint32 state)
{
    uint32 record_address, record_flags, value, predicate, angle, height;

    FUNCTION_MARKER(0x800C9FC4, "vr06");
    record_address = r_u32(actor_address + 0x900);
    record_flags = r_u16(record_address);
    value = r_u32(0x800E4AAC);
    w_u16(record_address, record_flags | 0x9F);
    w_u16(actor_address + 0xB90, value);
    if (state == 0)
    {
        w_u16(actor_address + 0x8E0, 0x10);
        sub_80036E78(actor_address + 0x9C, r_s16(0x800C5AB0), 0, 4);
    }
    predicate = sub_800C9250(actor_address);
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
    w_u32(actor_address + 0x8EC, 0x800C9B08);
    w_u32(actor_address + 0x8F4, 0);
    w_u16(actor_address + 0x70, 0);
    w_u16(actor_address + 0x6C, 0);
    return sub_800371C4(actor_address + 0x9C, 0);
}

uint32 sub_800CF2D8(uint32 actor_address)
{
    uint32 sentinel, substate;

    FUNCTION_MARKER(0x800CF2D8, "vr06");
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

uint32 sub_800CA598(uint32 actor_address, sint32 state)
{
    uint32 record_address, record_flags, value, angle, predicate;

    FUNCTION_MARKER(0x800CA598, "vr06");
    record_address = r_u32(actor_address + 0x900);
    record_flags = r_u16(record_address);
    value = r_u32(0x800E4AAC);
    w_u16(record_address, record_flags | 0x9F);
    w_u16(actor_address + 0xB90, value);
    if (state == 0)
    {
        w_u16(actor_address + 0x8E0, 4);
        sub_80036E78(actor_address + 0x9C, r_s16(0x800C5A98), 0, 0);
        sub_800CD690(actor_address, 3);
        sub_800371C4(actor_address + 0x9C, actor_address + 0x724);
    }
    sub_800C96A8(actor_address);
    angle = r_u32(actor_address + 0xC28);
    w_u16(actor_address + 0x6E, angle);
    predicate = sub_800C9250(actor_address);
    if (predicate)
    {
        return predicate;
    }
    w_u32(actor_address + 0x8EC, 0x800CA408);
    w_u32(actor_address + 0x8F4, 0);
    w_u16(actor_address + 0x70, 0);
    w_u16(actor_address + 0x6C, 0);
    w_u16(actor_address + 0x64, 0);
    w_u16(actor_address + 0x68, 0);
    return 0x800CA408;
}

uint32 sub_800CF450(uint32 actor_address)
{
    sint32 mode;
    uint32 flags, result;

    FUNCTION_MARKER(0x800CF450, "vr06");
    mode = r_s32(0x800AE1A4);
    if (mode == 5)
    {
        w_u16(actor_address + 0xB22, 1);
        result = 8;
        w_u16(actor_address + 0xB24, result);
    }
    else if (mode == 200)
    {
        sub_800CEA84(actor_address);
        sub_800D2BB8();
        flags = r_u32(actor_address + 0xB70);
        w_u16(actor_address + 0xB22, 1);
        result = (flags & 0x10) ? 0xF : 6;
        w_u16(actor_address + 0xB24, result);
    }
    else if (mode == 0xFF)
    {
        sub_800CEA84(actor_address);
        sub_800D2BB8();
        w_u16(actor_address + 0xB22, 7);
        result = 0x10;
        w_u16(actor_address + 0xB24, result);
    }
    else
    {
        sub_800CEA84(actor_address);
        flags = r_u32(actor_address + 0xB70);
        w_u16(actor_address + 0xB22, 1);
        result = (flags & 0x10) ? 0xE : 5;
        w_u16(actor_address + 0xB24, result);
        w_u8(actor_address + 0xB9C, 0);
    }
    w_u32(actor_address + 0xB28, 0);
    return result;
}

uint32 sub_800C7F90(uint32 actor_address)
{
    uint32 object_address, selection_address, previous_state, flags, output_address, hazard_address, mask, visible;

    FUNCTION_MARKER(0x800C7F90, "vr06");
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

static uint32 sub_800CF9B8_vr06(uint32 actor_address)
{
    uint32 resource_address, data_address, table_address, descriptor_address, selector;
    uint32 source_address, source_tail, destination_address, index, value, zone;
    uint32 address, left_address, lane, left_word, right_word, mask, first_word, second_word;
    sint32 count, limit;

    FUNCTION_MARKER(0x800CF9B8, "vr06");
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

uint32 sub_800D20C4(uint32 actor_address)
{
    sint32 substate, current_distance, base_distance;
    uint32 phase_result;

    FUNCTION_MARKER(0x800D20C4, "vr06");
    substate = r_s16(actor_address + 0xB24);
    if (substate == 0x12)
    {
        sub_800CE9FC_vr06(actor_address);
        if (sub_800D0060(actor_address))
        {
            w_u16(actor_address + 0xB24, 0x13);
            w_u32(actor_address + 0xB28, 0);
        }
    }
    else if (substate == 0x13)
    {
        sub_800CE9FC_vr06(actor_address);
        if (sub_800CFFEC(actor_address))
        {
            w_u16(actor_address + 0xB24, 0x14);
            w_u32(actor_address + 0xB28, 0);
        }
    }
    else if (substate == 0x14)
    {
        phase_result = sub_800D0B58(actor_address);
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
            return sub_800D2B54();
        }
        sub_800CD760(actor_address);
    }
    if (r_s16(actor_address + 0xB92) == 2)
    {
        w_u32(actor_address + 0xB98, 0xFF);
    }
    return sub_800D2B54();
}

static uint32 sub_800CF374_vr06(uint32 actor_address)
{
    uint32 result, sentinel, hazard_address, hazard_data, predicate, can_move;

    FUNCTION_MARKER(0x800CF374, "vr06");
    w_u32(0x800E4AF8, 0);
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

uint32 sub_800D1DAC(uint32 actor_address)
{
    sint32 substate;
    uint32 predicate, selection;

    FUNCTION_MARKER(0x800D1DAC, "vr06");
    substate = r_s16(actor_address + 0xB24);
    if (substate == 0xE)
    {
        predicate = sub_800CFD68(actor_address);
        if (predicate == 0)
        {
            return predicate;
        }
        sub_800CD760(actor_address);
        selection = r_u32(0x800E4AD0) ? 0xF6 : 0xF0;
        w_u16(actor_address + 0xB4A, selection);
        w_u32(actor_address + 0xB98, 0xFF);
        return sub_800D2B54();
    }
    if (substate == 0x10)
    {
        predicate = sub_800CFE00(actor_address);
        if (predicate == 0)
        {
            return predicate;
        }
        if (r_s16(0x800E4C38) < 2)
        {
            sub_800CF2D8(actor_address);
        }
        else
        {
            sub_800D2B54();
            sub_800CF234(actor_address);
        }
        w_u32(actor_address + 0xB98, 0xFF);
        return 0xFF;
    }
    if (substate == 0x11)
    {
        sub_800D2B54();
        sub_800CF194(actor_address);
        w_u16(actor_address + 0xB4A, 0xF6);
        w_u32(actor_address + 0xB98, 0xFF);
        return 0xFF;
    }
    return substate < 0x11 ? 0xE : 0x11;
}
