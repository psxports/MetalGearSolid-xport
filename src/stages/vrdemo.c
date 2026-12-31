#include "vrdemo.h"
#include <stdlib.h>
#include <string.h>

uint32 sub_800C7344(uint32 option)
{
    FUNCTION_MARKER(0x800C7344, "vrdemo");
    return gcl_option_integer_or(option & 0xFF, 0);
}

uint32 sub_800C7368(uint32 option, uint32 default_value)
{
    uint32 parameter_address;

    FUNCTION_MARKER(0x800C7368, "vrdemo");
    parameter_address = gcl_get_option(option & 0xFF);
    if (parameter_address)
        return gcl_parameter_to_int(parameter_address) & 0xFFFF;
    return default_value & 0xFFFF;
}

uint32 sub_800C73B0(uint32 option)
{
    FUNCTION_MARKER(0x800C73B0, "vrdemo");
    return sub_800C7368(option & 0xFF, 0) & 0xFFFF;
}

uint32 sub_800C73D4(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address)
{
    uint32 parameter_address;

    FUNCTION_MARKER(0x800C73D4, "vrdemo");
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

uint32 sub_800C7454(uint32 option, uint32 vector_address)
{
    FUNCTION_MARKER(0x800C7454, "vrdemo");
    return sub_800C73D4(option & 0xFF, 0, 0, 0, vector_address);
}

uint32 sub_800C7484(uint32 message_id, uint32 candidate_count, uint32 codes_address)
{
    uint32 message_storage;
    uint32 message_address;
    uint32 remaining;
    uint32 code;
    uint32 index;
    uint32 result;

    FUNCTION_MARKER(0x800C7484, "vrdemo");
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
                w_u32(0x800CB980, r_u16(message_address + 6));
            }
        }
        --remaining;
        message_address += 20;
    }
    return result;
}

uint32 sub_800C7574(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address)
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

    FUNCTION_MARKER(0x800C7574, "vrdemo");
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

uint32 sub_800C7834(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result)
{
    uint32 entry_address;
    uint32 index;
    uint32 resource_address;
    uint32 result;

    FUNCTION_MARKER(0x800C7834, "vrdemo");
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

sint32 sub_800C7088(uint32 actor_address, uint32 flags, uint32 duration)
{
    uint32 packets_address;
    uint32 draw_mode;
    uint32 first_word;
    uint32 second_word;
    uint32 third_word;
    uint32 fourth_word;
    uint32 brightness;

    FUNCTION_MARKER(0x800C7088, "vrdemo");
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

uint32 sub_800C6DFC(uint32 actor_address)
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

    FUNCTION_MARKER(0x800C6DFC, "vrdemo");
    if (r_u32(0x800AE0A8) == 0)
    {
        message = sub_800C7484(r_u16(actor_address + 0x20), 2, 0x800C59A0);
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

uint32 sub_800C71B4(uint32 flags, uint32 duration)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800C71B4, "vrdemo");
    actor_address = actor_new(3, 60);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800C6DFC, 0x800C7058, 0x800CB8D8);
    if (sub_800C7088(actor_address, flags, duration) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, 0x62FE);
    return actor_address;
}

uint32 sub_800C7254(uint32 message_id)
{
    uint32 actor_address;
    uint32 flags;
    uint32 duration;

    FUNCTION_MARKER(0x800C7254, "vrdemo");
    actor_address = actor_new(3, 60);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800C6DFC, 0x800C7058, 0x800CB8D8);
    flags = sub_800C7344(109);
    duration = sub_800C7344(115);
    if (sub_800C7088(actor_address, flags, duration) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, message_id);
    return actor_address;
}

uint32 sub_800CAD74(void)
{
    uint32 descriptor[6];
    uint32 pixels_address, first, second, bytes;
    uint32 *pixels;
    sint32 width, height;
    PSX_RECT *texture_rectangle;
    PSX_RECT palette_rectangle;

    FUNCTION_MARKER(0x800CAD74, "vrdemo");
    lookup_texture_resource(descriptor, 43, 42);
    pixels_address = descriptor[0];
    width = r_s16(0x800C6DF8);
    height = r_s16(0x800C6DFA);
    bytes = width > 0 && height > 0 ? (uint32)width * (uint32)height * 2 : 0;
    bytes = (bytes + 3) & ~3u;
    texture_rectangle = (PSX_RECT *)psx_addr(0x800C6DF4, 8);
    pixels = (uint32 *)psx_addr(pixels_address, bytes);
    LoadImagePSX(texture_rectangle, pixels);
    first = r_u32(0x800C6DF4);
    first = r_u32(0x800C6DF4);
    second = r_u32(0x800C6DF8);
    second = r_u32(0x800C6DF8);
    palette_rectangle.x = (sint16)first;
    palette_rectangle.y = (sint16)(first >> 16);
    palette_rectangle.w = (sint16)second;
    palette_rectangle.h = (sint16)(second >> 16);
    pixels_address = descriptor[1];
    height = r_u16(0x800C6DFA);
    palette_rectangle.w = 16;
    palette_rectangle.h = 1;
    palette_rectangle.y = (sint16)((uint16)palette_rectangle.y + (uint32)height);
    pixels = (uint32 *)psx_addr(pixels_address, 32);
    LoadImagePSX(&palette_rectangle, pixels);
    return ((uint32)(sint32)palette_rectangle.y << 6) | (((uint16)palette_rectangle.x >> 4) & 0x3F);
}

uint64 sub_800C8A58(uint32 actor_address)
{
    uint32 index;
    uint32 first;
    uint32 second;
    uint32 address;
    uint32 lane;

    FUNCTION_MARKER(0x800C8A58, "vrdemo");
    for (index = 0; index < 4; ++index)
    {
        initialize_menu_texture_pair(0x800C5A74 + index * 120, 0, 0);
    }
    w_u16(actor_address + 0x24, 0);
    w_u16(actor_address + 0x22, 3);
    w_u16(actor_address + 0x20, 0);
    first = r_u32(0x800C5A8C);
    first = r_u32(0x800C5A8C);
    second = r_u32(0x800C5A90);
    second = r_u32(0x800C5A90);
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

uint32 sub_800C90E4(uint32 owner_address, uint32 script_address)
{
    uint32 actor_address;
    uint32 flags;

    FUNCTION_MARKER(0x800C90E4, "vrdemo");
    flags = r_u32(0x800ADB44);
    w_u32(0x800ADB44, flags | 0x4000);
    actor_address = actor_new(3, 788);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800C8AF0, 0x800C8F68, 0x800CB930);
    if ((sint32)sub_800C8F70(actor_address, script_address) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 40, owner_address);
    return actor_address;
}

uint32 sub_800CB234(uint32 actor_address)
{
    uint32 selection;
    uint32 target_address;
    uint32 height;
    uint32 x;
    uint32 y;
    uint32 width;

    FUNCTION_MARKER(0x800CB234, "vrdemo");
    selection = r_u32(actor_address + 0x2CC);
    target_address = 0x800C5C8C + selection * 160;
    advance_menu_rectangle(actor_address + 0x2EC, actor_address + 0x2EC, target_address);
    height = (uint32)r_s16(actor_address + 0x2F2);
    x = (uint32)r_s16(actor_address + 0x2EC);
    y = (uint32)r_s16(actor_address + 0x2EE);
    width = (uint32)r_s16(actor_address + 0x2F0);
    return draw_selection_panel(actor_address, x, y, width, height);
}

uint32 sub_800C7CE4(uint32 actor_address)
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

    FUNCTION_MARKER(0x800C7CE4, "vrdemo");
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
    name_address = side ? 0x800CB8E4 : 0x800CB8F0;
    texture_hash = string_code(name_address);
    build_background_sprite(actor_address, texture_hash, packet_address, 160, 0xFFFFFF90);
    next = r_u32(actor_address + 0x74) + 1;
    w_u32(actor_address + 0x6C, 0);
    side = r_u32(actor_address + 0x70);
    w_u32(actor_address + 0x70, (side + 1) & 1);
    quotient = (uint32)((sint32)next / 3);
    product = quotient * 3;
    w_u32(actor_address + 0x74, next - product);
    return product;
}

uint32 sub_800C7DE0(uint32 actor_address)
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

    FUNCTION_MARKER(0x800C7DE0, "vrdemo");
    sub_800C7CE4(actor_address);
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

uint32 sub_800C8264(uint32 actor_address)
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

    FUNCTION_MARKER(0x800C8264, "vrdemo");
    step = (uint32)(r_s32(actor_address + 0xCC) / 2);
    sub_800CBF0C(actor_address);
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

uint32 sub_800C83F0(uint32 actor_address)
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

    FUNCTION_MARKER(0x800C83F0, "vrdemo");
    sub_800C8264(actor_address);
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

uint32 sub_800C85C4(uint32 actor_address, uint32 script_address)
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

    FUNCTION_MARKER(0x800C85C4, "vrdemo");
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
    texture_hash = string_code(0x800CB908);
    texture_address = find_texture(texture_hash);
    w_u32(actor_address + 0xC4, texture_address);
    texture_hash = string_code(0x800CB914);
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

uint32 sub_800C7ED0(uint32 actor_address, uint32 script_address)
{
    uint32 primitive_address;
    uint32 parameter_address;
    uint32 texture_hash;
    uint32 script;

    FUNCTION_MARKER(0x800C7ED0, "vrdemo");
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
    texture_hash = string_code(0x800CB8F0);
    build_background_sprite(actor_address, texture_hash, actor_address + 0x24, 0xFFFFFF60, 0xFFFFFF90);
    texture_hash = string_code(0x800CB8E4);
    build_background_sprite(actor_address, texture_hash, actor_address + 0x3C, 0, 0xFFFFFF90);
    texture_hash = string_code(0x800CB8F0);
    build_background_sprite(actor_address, texture_hash, actor_address + 0x54, 160, 0xFFFFFF90);
    return 0;
}

uint32 sub_800C8010(uint32 unused_argument, uint32 script_address)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800C8010, "vrdemo");
    (void)unused_argument;
    actor_address = actor_new(3, 152);
    if (actor_address == 0)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800C7DE0, 0x800C7E90, 0x800CB8FC);
    if ((sint32)sub_800C7ED0(actor_address, script_address) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800C87FC(uint32 unused_argument, uint32 script_address)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800C87FC, "vrdemo");
    (void)unused_argument;
    actor_address = actor_new(3, 232);
    if (actor_address == 0)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800C83F0, 0x800C84B0, 0x800CB920);
    if ((sint32)sub_800C85C4(actor_address, script_address) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800C96D0(uint32 current_address, uint32 target_address, uint32 packets_address, uint32 panel_address)
{
    uint32 x;
    uint32 y;
    uint32 width;
    uint32 height;

    FUNCTION_MARKER(0x800C96D0, "vrdemo");
    advance_menu_rectangle(current_address, current_address, target_address);
    x = (uint32)r_s16(current_address);
    y = (uint32)r_s16(current_address + 2);
    width = (uint32)r_s16(current_address + 4);
    height = (uint32)r_s16(current_address + 6);
    return draw_menu_frame(packets_address, panel_address, x, y, width, height);
}

uint32 sub_800C8880(uint32 actor_address)
{
    uint32 saved_clock;
    uint32 flags;
    uint32 direction;
    uint32 timer;
    uint32 delay;
    uint32 table_address;
    uint32 candidate_bits;
    sint32 current;
    sint32 candidate;

    FUNCTION_MARKER(0x800C8880, "vrdemo");
    if (r_u16(0x800B2D62) & 0x20)
    {
        if (r_s16(actor_address + 0x22) == 0)
        {
            saved_clock = r_u32(actor_address + 0x30);
            flags = r_u32(0x800AE0A8);
            w_u16(actor_address + 0x2E0, 0);
            w_u16(0x800B2D42, 0);
            w_u16(0x800B2D40, 0);
            w_u32(0x800AE0A8, flags & 0xFFFFFFFB);
            w_u32(0x800ADB44, saved_clock);
        }
        else
        {
            current = r_s16(actor_address + 0x22);
            w_u16(actor_address + 0x20, 30);
            if (current == 1)
            {
                function_80034b24(0x01FFFF0A, 0);
            }
            else
            {
                function_80034b24(0x01FFFF0B, 0);
                play_ui_sound(0, 63, 33);
            }
        }
    }
    direction = r_u16(0x800B2D60);
    flags = r_u32(actor_address + 0x34);
    direction &= 0x5000;
    delay = 10;
    if (direction == flags)
    {
        timer = r_u16(actor_address + 0x2C);
        w_u16(actor_address + 0x2C, timer - 1);
        if ((sint32)(timer << 16) > 0)
        {
            return 0;
        }
        delay = 1;
    }
    else
    {
        w_u32(actor_address + 0x34, direction);
    }
    w_u16(actor_address + 0x2C, delay);
    if (direction == 0)
    {
        return 0;
    }
    current = r_s16(actor_address + 0x22);
    direction = (direction >> 12) & 4;
    table_address = 0x800C5A7C + (uint32)current * 120 + direction;
    candidate_bits = r_u16(table_address);
    candidate = r_s16(table_address);
    if (candidate == -1)
    {
        return 0;
    }
    while (r_s32(0x800C5A84 + (uint32)candidate * 120) <= 0)
    {
        current = (sint16)candidate_bits;
        table_address = 0x800C5A7C + (uint32)current * 120 + direction;
        candidate = r_s16(table_address);
        candidate_bits = r_u16(table_address);
        if (candidate == -1)
        {
            return 0;
        }
    }
    w_u16(actor_address + 0x24, candidate_bits);
    play_ui_sound(0, 63, 31);
    return 0;
}

uint32 sub_800C8AF0(uint32 actor_address)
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

    FUNCTION_MARKER(0x800C8AF0, "vrdemo");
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
            sub_800C8A58(actor_address);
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
    draw_ui_text(0x800CB928, NULL, 0);
    selected = r_u16(actor_address + 0x24);
    w_u16(actor_address + 0x22, (uint32)selected);
    for (index = 0; index < 3; ++index)
    {
        sub_800C981C(0x800C5A74 + index * 120);
    }
    sub_800C8880(actor_address);
    selected = r_s16(actor_address + 0x24);
    frame = r_u32(0x800AE0A0);
    sub_800C96D0(actor_address + 0x38, 0x800C5A8C + (uint32)selected * 120, actor_address + frame * 320 + 0x40, actor_address + (frame << 4) + 0x2C0);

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
            result = execute_menu_record(0x800C5A74 + (uint32)selected * 120, flags);
            w_u16(actor_address + 0x2E0, 0);
        }
    }
    return result;
}

static uint32 sub_800CB7D8(uint32 script_address)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800CB7D8, "vrdemo");
    w_u32(0x800ADB44, r_u32(0x800ADB44) | 0x004A2000);
    actor_address = actor_new(6, 756);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800CB29C, 0x800CB630, 0x800CB974);
    if (sub_800CB6FC(actor_address, script_address) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}
