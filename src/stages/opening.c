#include "opening.h"
#include "../batch.h"
#include <stdlib.h>
#include <string.h>

uint32 sub_800CC470(uint32 option)
{
    FUNCTION_MARKER(0x800CC470, "opening");
    return gcl_option_integer_or(option & 0xFF, 0);
}

uint32 sub_800CC494(uint32 option, uint32 default_value)
{
    uint32 parameter_address;

    FUNCTION_MARKER(0x800CC494, "opening");
    parameter_address = gcl_get_option(option & 0xFF);
    if (parameter_address)
        return gcl_parameter_to_int(parameter_address) & 0xFFFF;
    return default_value & 0xFFFF;
}

uint32 sub_800CC4DC(uint32 option)
{
    FUNCTION_MARKER(0x800CC4DC, "opening");
    return sub_800CC494(option & 0xFF, 0) & 0xFFFF;
}

uint32 sub_800CC500(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address)
{
    uint32 parameter_address;

    FUNCTION_MARKER(0x800CC500, "opening");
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

uint32 sub_800CC580(uint32 option, uint32 vector_address)
{
    FUNCTION_MARKER(0x800CC580, "opening");
    return sub_800CC500(option & 0xFF, 0, 0, 0, vector_address);
}

uint32 sub_800CC5B0(uint32 message_id, uint32 candidate_count, uint32 codes_address)
{
    uint32 message_storage;
    uint32 message_address;
    uint32 remaining;
    uint32 code;
    uint32 index;
    uint32 result;

    FUNCTION_MARKER(0x800CC5B0, "opening");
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
                w_u32(0x800D018C, r_u16(message_address + 6));
            }
        }
        --remaining;
        message_address += 20;
    }
    return result;
}

uint32 sub_800CC660(void)
{
    FUNCTION_MARKER(0x800CC660, "opening");
    return r_u32(0x800D018C);
}

uint32 sub_800CC6A0(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address)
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

    FUNCTION_MARKER(0x800CC6A0, "opening");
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

uint32 sub_800CC960(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result)
{
    uint32 entry_address;
    uint32 index;
    uint32 resource_address;
    uint32 result;

    FUNCTION_MARKER(0x800CC960, "opening");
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

sint32 sub_800CD908(uint32 actor_address, uint32 flags, uint32 duration)
{
    uint32 packets_address;
    uint32 draw_mode;
    uint32 first_word;
    uint32 second_word;
    uint32 third_word;
    uint32 fourth_word;
    uint32 brightness;

    FUNCTION_MARKER(0x800CD908, "opening");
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

uint32 sub_800CD67C(uint32 actor_address)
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

    FUNCTION_MARKER(0x800CD67C, "opening");
    if (r_u32(0x800AE0A8) == 0)
    {
        message = sub_800CC5B0(r_u16(actor_address + 0x20), 2, 0x800C5A28);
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

uint32 sub_800CDA34(uint32 flags, uint32 duration)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800CDA34, "opening");
    actor_address = actor_new(3, 60);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800CD67C, 0x800CD8D8, 0x800D0094);
    if (sub_800CD908(actor_address, flags, duration) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, 0x62FE);
    return actor_address;
}

uint32 sub_800CDAD4(uint32 message_id)
{
    uint32 actor_address;
    uint32 flags;
    uint32 duration;

    FUNCTION_MARKER(0x800CDAD4, "opening");
    actor_address = actor_new(3, 60);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800CD67C, 0x800CD8D8, 0x800D0094);
    flags = sub_800CC470(109);
    duration = sub_800CC470(115);
    if (sub_800CD908(actor_address, flags, duration) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, message_id);
    return actor_address;
}

sint32 sub_800CE7AC(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 packets_address;
    uint32 source_address;
    uint32 destination_address;
    uint32 first_word, second_word, third_word, fourth_word;
    uint32 color;

    FUNCTION_MARKER(0x800CE7AC, "opening");
    packets_address = allocate_heap2_block(224);
    w_u32(actor_address + 0x30, packets_address);
    if (packets_address == 0)
        report_assertion(0x800D00BC, 195);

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

uint32 sub_800CEA78(uint32 time_value, uint32 enable_value)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800CEA78, "opening");
    actor_address = actor_new(3, 84);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800CE3DC, 0x800CE77C, 0x800D00BC);
    if (sub_800CE7AC(actor_address, time_value, enable_value) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, 0x7A05);
    return actor_address;
}

uint32 sub_800CEB24(uint32 message_id)
{
    uint32 actor_address;
    uint32 time_value;
    uint32 enable_value;

    FUNCTION_MARKER(0x800CEB24, "opening");
    actor_address = actor_new(3, 84);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800CE3DC, 0x800CE77C, 0x800D00BC);
    time_value = sub_800CC470(116);
    enable_value = sub_800CC470(101);
    if (sub_800CE7AC(actor_address, time_value, enable_value) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, message_id);
    return actor_address;
}

uint32 sub_800CE3DC(uint32 actor_address)
{
    uint32 message, state, ordering_address, frame, packets_address;
    uint32 field_address, threshold, progress, product, divisor, brightness;
    uint32 colors[2];
    uint32 index, packet_address, packet_tag, head, linked, color, frame_offset;
    uint32 result, remaining;

    FUNCTION_MARKER(0x800CE3DC, "opening");
    if (r_u32(0x800AE0A8) == 0)
    {
        message = sub_800CC5B0(r_u16(actor_address + 0x20), 2, 0x800C5A2C);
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

uint32 sub_800C5E7C(uint32 unused_parameter, uint32 vector_address)
{
    uint32 count;
    uint32 parameter_address;

    FUNCTION_MARKER(0x800C5E7C, "opening");
    count = 0;
    while ((parameter_address = gcl_next_parameter()) != 0)
    {
        gcl_parameter_to_vector(parameter_address, vector_address);
        vector_address += 8;
        ++count;
    }
    return count;
}

uint32 sub_800CF16C(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800CF16C, "opening");
    actor_address = actor_new(7, 0x40);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800CEBD0, 0x800CEED8, 0x800D00D4);
    if ((sint32)sub_800CEF08(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800CE040(uint32 actor_address, uint32 unused_argument, uint32 unused_context)
{
    uint32 count, allocation_size, records, cursor, remaining, parameter;
    uint32 x, y, value, texture;

    FUNCTION_MARKER(0x800CE040, "opening");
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
        sub_800CDB80(records, x, y, texture, texture);
        cursor += 0x84;
        records += 0x84;
    } while ((sint32)remaining > 0);
    return 0;
}

uint32 sub_800CE164(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800CE164, "opening");
    actor_address = actor_new(3, 0x28);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800CDF54, 0x800CE010, 0x800D00B4);
    if ((sint32)sub_800CE040(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800CDB80(uint32 record_address, uint32 x, uint32 y, uint32 first_texture, uint32 second_texture)
{
    uint32 a, b, c, d, texture_page, offset;

    FUNCTION_MARKER(0x800CDB80, "opening");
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

uint32 sub_800CDF54(uint32 actor_address)
{
    uint32 records, index, remaining, ordering_table, finished, state, count;

    FUNCTION_MARKER(0x800CDF54, "opening");
    records = r_u32(actor_address + 0x20);
    index = r_u32(0x800AE0A0);
    remaining = r_u32(actor_address + 0x24);
    ordering_table = r_u32(0x800B4358 + (index << 2));
    finished = 0;
    while ((sint32)remaining > 0)
    {
        sub_800CDD64(ordering_table, records);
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

uint32 sub_800CDD64(uint32 ordering_table, uint32 record_address)
{
    uint32 color, intensity, state, timer, delta, duration;
    uint32 index, packet, packet_color, tag, table_tag, result;

    FUNCTION_MARKER(0x800CDD64, "opening");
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

uint32 sub_800CE1F8(uint32 actor_address)
{
    uint32 index, record_address, ordering_table, state;

    FUNCTION_MARKER(0x800CE1F8, "opening");
    index = r_u32(0x800AE0A0);
    record_address = r_u32(actor_address + 0x20);
    ordering_table = r_u32(0x800B4358 + (index << 2));
    sub_800CDD64(ordering_table, record_address);
    state = r_u32(record_address + 0x70);
    if (state == 4)
        return request_actor_destruction(actor_address);
    return 4;
}

uint32 sub_800CE290(uint32 x, uint32 y, uint32 delay, uint32 duration, uint32 first_texture, uint32 second_texture)
{
    uint32 actor_address, record_address;

    FUNCTION_MARKER(0x800CE290, "opening");
    actor_address = actor_new(3, 0x24);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800CE1F8, 0x800CE260, 0x800D00B4);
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
    sub_800CDB80(record_address, x, y, first_texture, second_texture);
    return actor_address;
}

uint32 sub_800CE3B4(uint32 x, uint32 y, uint32 delay, uint32 duration, uint32 texture)
{
    FUNCTION_MARKER(0x800CE3B4, "opening");
    return sub_800CE290(x, y, delay, duration, texture, texture);
}

uint32 sub_800C79F8(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800C79F8, "opening");
    actor_address = actor_new(4, 0x1968);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800C6668, 0x800C6C20, 0x800CFFAC);
    if ((sint32)sub_800C6E0C(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800CAE38(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800CAE38, "opening");
    actor_address = actor_new(5, 0x14C);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800CAC28, 0x800CACDC, 0x800D003C);
    if ((sint32)sub_800CAD1C(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800CAD1C(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 value, primitive_address, hash, texture, first_packet, second_packet;
    uint32 a, b, c, d;

    FUNCTION_MARKER(0x800CAD1C, "opening");
    value = r_u32(0x800AE130);
    w_u32(actor_address + 0x20, value);
    sub_800CA9B0(actor_address + 0x28, 8, context);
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
    hash = string_code(0x800D0034);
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

uint32 sub_800C6160(uint32 actor_address, uint32 row, uint32 phase, uint32 slot)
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

    FUNCTION_MARKER(0x800C6160, "opening");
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

uint32 sub_800C6D20(uint32 actor_address, uint32 row, uint32 phase, uint32 direction)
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

    FUNCTION_MARKER(0x800C6D20, "opening");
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

uint32 sub_800C6668(uint32 actor_address)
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

    FUNCTION_MARKER(0x800C6668, "opening");
    w_u32(0x800AE130, r_u32(actor_address + 0x1948));
    command_codes[0] = string_code(0x800CFF38);
    command_codes[1] = string_code(0x800CFF40);
    command_codes[2] = string_code(0x800CFF48);
    command_codes[3] = string_code(0x800CFF50);
    command_codes[4] = string_code(0x800CFF58);
    command_codes[5] = string_code(0x800CFF60);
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
            sub_800C6160(actor_address, row, phase, 0);
            sub_800C6160(actor_address, row, opposite_phase, 1);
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

uint32 sub_800C6E0C(uint32 actor_address, uint32 argument, uint32 context)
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

    FUNCTION_MARKER(0x800C6E0C, "opening");
    w_u32(actor_address + 0x1944, 0);
    w_u32(actor_address + 0x194C, argument);
    w_u32(actor_address + 0x1948, context);
    w_u32(0x800AE130, context);
    result = gcl_get_option('l');
    w_u32(actor_address + 0x1954, result != 0);
    parameter = gcl_get_option('p');
    if (parameter != 0)
    {
        count_bits = sub_800C5E7C(parameter, actor_address + 0xFA4);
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
        count_bits = sub_800C5E7C(parameter, actor_address + 0xFC4);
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
                sub_800C6D20(actor_address, row, phase, direction);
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
    result = string_code(0x800CFF80);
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
            result = string_code(0x800CFF88);
            object_address = actor_address + 0x24 + row * 0xE4;
            sub_800369B8(object_address, result, 0x6D, 0);
            result = sub_80036DD0(object_address);
            set_character_object_context(object_address, actor_address + 0xE64 + row * 64, result);
            result = string_code(0x800CFF94);
            object_address = actor_address + 0x3B4 + row * 0xE4;
            sub_800369B8(object_address, result, 0x6D, 0);
            sub_80036DD0(object_address);
            result = string_code(0x800CFFA0);
            object_address = actor_address + 0x744 + row * 0xE4;
            sub_800369B8(object_address, result, 0x16D, 0);
            result = sub_80036DD0(object_address);
            set_character_object_context(object_address, actor_address + 0xF64, result);
            result = string_code(0x800CFFA0);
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

uint32 sub_800C5CC0(uint32 actor_address)
{
    FUNCTION_MARKER(0x800C5CC0, "opening");
    uint32 value = 0xFFFFFFFF;
    if (gcl_get_option('p')) {
        uint32 parameter = gcl_next_parameter();
        value = sub_800219DC(parameter);
    }
    w_u32(actor_address + 0x20, value);
    value = 0xFFFF;
    if (gcl_get_option('m')) {
        uint32 parameter = gcl_next_parameter();
        value = sub_800219DC(parameter);
    }
    w_u32(actor_address + 0x24, value);
    value = 8;
    if (gcl_get_option('s')) {
        uint32 parameter = gcl_next_parameter();
        value = sub_800219DC(parameter);
    }
    w_u32(actor_address + 0x2C, value);
    return 0;
}

uint32 sub_800C5D6C(void)
{
    FUNCTION_MARKER(0x800C5D6C, "opening");
    uint32 actor_address = actor_new(3, 0x30);
    if (!actor_address) {
        return 0;
    }
    actor_set_named(actor_address, 0x800C5BFC, 0x800C5C7C, 0x800CFF2C);
    if ((sint32)sub_800C5CC0(actor_address) < 0) {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800CA1B4(uint32 actor_address, uint32 record_index, uint32 position_address, uint32 rotation_address, uint32 width, uint32 height)
{
    FUNCTION_MARKER(0x800CA1B4, "opening");
    uint32 words[2];
    for (uint32 index = 0; index < 2; ++index) {
        uint32 address = position_address + index * 4;
        uint32 lane = address & 3;
        uint32 left_mask = (1u << (((address + 3) & 3) + 1)) - 1;
        uint32 left = r_masked_u32((address + 3) & ~3u, left_mask);
        uint32 right = r_masked_u32(address & ~3u, (15u << lane) & 15);
        if (!lane) {
            words[index] = right;
        } else {
            words[index] = ((left & ((1u << (lane * 8)) - 1)) << ((4 - lane) * 8)) | (right >> (lane * 8));
        }
    }
    words[0] = ((words[0] - 22000) & 0xFFFF) | ((((words[0] >> 16) - 22000) & 0xFFFF) << 16);
    words[1] = (words[1] & 0xFFFF0000) | ((words[1] + 22000) & 0xFFFF);
    uint32 result = actor_address + (record_index << 3);
    w_masked_u32(result + 0x50C, words[0], 15);
    w_masked_u32(result + 0x50C, words[0], 15);
    w_masked_u32(result + 0x510, words[1], 15);
    w_masked_u32(result + 0x510, words[1], 15);
    for (uint32 index = 0; index < 2; ++index) {
        uint32 address = rotation_address + index * 4;
        uint32 lane = address & 3;
        uint32 left_mask = (1u << (((address + 3) & 3) + 1)) - 1;
        uint32 left = r_masked_u32((address + 3) & ~3u, left_mask);
        uint32 right = r_masked_u32(address & ~3u, (15u << lane) & 15);
        if (!lane) {
            words[index] = right;
        } else {
            words[index] = ((left & ((1u << (lane * 8)) - 1)) << ((4 - lane) * 8)) | (right >> (lane * 8));
        }
    }
    w_masked_u32(result + 0x534, words[0], 15);
    w_masked_u32(result + 0x534, words[0], 15);
    w_masked_u32(result + 0x538, words[1], 15);
    w_masked_u32(result + 0x538, words[1], 15);
    uint32 slot = actor_address + (record_index << 2);
    w_u32(slot + 0x55C, width);
    w_u32(slot + 0x570, height);
    return result;
}

uint32 sub_800CF6A8(uint32 texture_address, uint32 rectangle_address)
{
    FUNCTION_MARKER(0x800CF6A8, "opening");
    uint32 u = r_u8(texture_address + 8);
    uint32 page = r_u16(texture_address + 4);
    w_u16(rectangle_address, (u >> 2) + ((page << 6) & 0x3C0));
    page = r_u16(texture_address + 4);
    uint32 v = r_u8(texture_address + 9);
    w_u16(rectangle_address + 2, v + ((page << 4) & 0x100) + ((page >> 2) & 0x200));
    uint32 width = r_u8(texture_address + 10);
    w_u16(rectangle_address + 4, (width + 3) >> 2);
    uint32 height = r_u8(texture_address + 11);
    w_u16(rectangle_address + 6, height);
    return height;
}

uint64 sub_800CF718(uint32 actor_address, uint32 record_address, uint32 packet_address, uint32 character_offset)
{
    FUNCTION_MARKER(0x800CF718, "opening");
    sint32 actor_x = r_s16(actor_address + 0x30);
    sint32 record_x = r_s16(record_address + 8);
    sint32 column = r_s16(record_address);
    sint32 actor_y = r_s16(actor_address + 0x32);
    sint32 record_y = r_s16(record_address + 10);
    uint32 u = r_u16(actor_address + 0x38);
    sint32 row = r_s16(record_address + 6);
    uint32 v = r_u16(actor_address + 0x3A);
    PSX_RECT rectangle;
    rectangle.x = (sint16)(u + character_offset);
    rectangle.y = (sint16)v;
    rectangle.w = 1;
    rectangle.h = 7;
    SetDrawMove((DR_MOVE *)psx_addr(packet_address, sizeof(DR_MOVE)), &rectangle, actor_x + record_x + column, actor_y + record_y + (row - 2) * 7);
    uint32 counter = r_u16(record_address);
    sint32 limit = r_s16(record_address + 4);
    ++counter;
    w_u16(record_address, counter);
    sint32 incremented = (sint16)counter;
    uint32 reset = limit - 2 < incremented;
    if (reset) {
        w_u16(record_address, 1);
        w_u16(record_address + 2, 1);
    }
    return ((uint64)reset << 32) | (uint32)incremented;
}

static uint32 sub_800CF7D8(uint32 actor_address, uint32 record_address, uint32 packet_address)
{
    FUNCTION_MARKER(0x800CF7D8, "opening");
    sint32 actor_x = r_s16(actor_address + 0x30);
    sint32 actor_y = r_s16(actor_address + 0x32);
    sint32 record_x = r_s16(record_address + 8);
    sint32 record_y = r_s16(record_address + 10);
    uint32 width = r_u16(record_address + 12);
    uint32 height = r_u16(record_address + 14);
    sint32 x = actor_x + record_x;
    sint32 y = actor_y + record_y;
    PSX_RECT rectangle;
    rectangle.x = (sint16)x;
    rectangle.y = (sint16)(y + 14);
    rectangle.w = (sint16)width;
    rectangle.h = (sint16)(height - 14);
    SetDrawMove((DR_MOVE *)psx_addr(packet_address, sizeof(DR_MOVE)), &rectangle, x, y + 7);
    w_u16(record_address + 2, 0);
    w_u16(record_address, 1);
    return 1;
}

uint32 sub_800CF8A0(uint32 character)
{
    FUNCTION_MARKER(0x800CF8A0, "opening");
    character &= 0xFF;
    return character < 28 ? character : 0;
}

uint32 sub_800CF8BC(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CF8BC, "opening");
    uint32 count = r_u32(actor_address + 0x20);
    sint32 width = r_s16(actor_address + 0x34);
    uint32 result = count + 1;
    w_u32(actor_address + 0x20, result);
    if (!width) {
        return result;
    }
    if ((sint32)result < 2) {
        return 1;
    }
    uint32 frame = r_u32(0x800AE0A0);
    uint32 record_address = r_u32(actor_address + 0x24);
    uint32 buffer_address = r_u32(actor_address + 0x40);
    uint32 packet_address = buffer_address + frame * 96 + 24;
    uint32 ordering_address = r_u32(0x800B4358 + (frame << 2));
    uint32 linked;
    for (uint32 index = 0; index < 2; ++index) {
        uint32 cursor = r_u32(record_address + 20);
        if (r_u8(cursor) == 0xFF) {
            uint32 start = r_u32(record_address + 16);
            w_u32(record_address + 20, start);
        }
        cursor = r_u32(record_address + 20);
        sint32 state = r_s16(record_address + 2);
        uint32 character = r_u8(cursor);
        w_u32(record_address + 20, cursor + 1);
        if (state || character == 0x80) {
            (void)sub_800CF7D8(actor_address, record_address, packet_address);
        } else {
            uint32 current_base = r_u32(actor_address + 0x24);
            if (record_address == current_base + 24) {
                character = sub_800176AC(32) & 0xFF;
            }
            character = sub_800CF8A0(character);
            (void)sub_800CF718(actor_address, record_address, packet_address, character & 0xFF);
        }
        record_address += 24;
        uint32 tag = r_u32(packet_address);
        uint32 head = r_u32(ordering_address);
        w_u32(packet_address, (tag & 0xFF000000) | (head & 0xFFFFFF));
        head = r_u32(ordering_address);
        linked = (head & 0xFF000000) | (packet_address & 0xFFFFFF);
        packet_address += 24;
        w_u32(ordering_address, linked);
    }
    frame = r_u32(0x800AE0A0);
    buffer_address = r_u32(actor_address + 0x40);
    uint32 offset = frame * 12;
    packet_address = buffer_address + offset;
    uint32 tag = r_u32(packet_address);
    w_u32(packet_address, (tag & 0xFF000000) | (linked & 0xFFFFFF));
    uint32 head = r_u32(ordering_address);
    buffer_address = r_u32(actor_address + 0x40);
    w_u32(ordering_address, (head & 0xFF000000) | ((buffer_address + offset) & 0xFFFFFF));
    uint32 timer = r_u32(actor_address + 0x20);
    if (timer == 2) {
        return sub_800CF854(actor_address);
    }
    return 2;
}

uint32 sub_800CF854(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CF854, "opening");
    PSX_RECT rectangle;
    rectangle.x = (sint16)r_u16(actor_address + 0x30);
    rectangle.y = (sint16)r_u16(actor_address + 0x32);
    rectangle.w = (sint16)r_u16(actor_address + 0x34);
    rectangle.h = (sint16)r_u16(actor_address + 0x36);
    return (uint32)ClearImage(&rectangle, 0, 0, 0);
}

uint32 sub_800CA93C(void)
{
    FUNCTION_MARKER(0x800CA93C, "opening");
    uint32 actor_address = actor_new(4, 0x5E4);
    if (!actor_address) {
        return 0;
    }
    actor_set_named(actor_address, 0x800C9F20, 0x800C9FA8, 0x800D0028);
    if ((sint32)sub_800CA37C(actor_address) < 0) {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800CFD78(void)
{
    FUNCTION_MARKER(0x800CFD78, "opening");
    uint32 actor_address = actor_new(5, 0x8C);
    if (!actor_address) {
        return 0;
    }
    actor_set_named(actor_address, 0x800CF8BC, 0x800CFAD0, 0x800D00E8);
    if ((sint32)sub_800CFB58(actor_address) < 0) {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

void sub_800CF5B4(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CF5B4, "opening");
    sub_800CF514_opening(actor_address);
    return;
}

uint32 sub_800CBA74(uint32 first_argument, uint32 second_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800CBA74, "opening");
    actor_address = actor_new(3, 0x4C);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800CB6E8, 0x800CB8F4, 0x800D0060);
    if ((sint32)sub_800CB924(actor_address, first_argument, second_argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, second_argument);
    w_u32(actor_address + 0x24, first_argument);
    return actor_address;
}

uint32 sub_800CD1B0(uint32 first_argument, uint32 second_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800CD1B0, "opening");
    actor_address = actor_new(3, 0x88);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800CCF04, 0x800CD0B4, 0x800D0088);
    if ((sint32)sub_800CD0E8_opening(actor_address, first_argument, second_argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, second_argument);
    w_u32(actor_address + 0x24, first_argument);
    return actor_address;
}

uint32 sub_800C89C4(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument)
{
    uint32 allocation, mode, packets_address, value;

    FUNCTION_MARKER(0x800C89C4, "opening");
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
    sub_800C8270(packets_address, actor_address, 1, 0, mode, 1);
    packets_address = r_u32(actor_address + 0x34);
    sub_800C8270(packets_address, actor_address, 1, 1, mode, 1);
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

uint32 sub_800C8AE0(uint32 first_argument, uint32 second_argument, uint32 third_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800C8AE0, "opening");
    actor_address = actor_new(7, 0x80);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800C8828, 0x800C8994, 0x800CFFC4);
    if ((sint32)sub_800C89C4(actor_address, first_argument, second_argument, third_argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, 0xFFFFFFFF);
    return actor_address;
}

static uint32 sub_800C8B90(uint32 saved_argument)
{
    uint32 actor_address, option_address, first_argument, second_argument, third_argument;

    FUNCTION_MARKER(0x800C8B90, "opening");
    first_argument = 0;
    second_argument = 0;
    third_argument = 0;
    actor_address = actor_new(7, 0x80);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800C8828, 0x800C8994, 0x800CFFC4);
    option_address = gcl_get_option(100);
    if (option_address)
    {
        first_argument = sub_800219DC(option_address);
        second_argument = sub_800219DC(option_address);
        third_argument = sub_800219DC(option_address);
    }
    if ((sint32)sub_800C89C4(actor_address, first_argument, second_argument, third_argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, saved_argument);
    return actor_address;
}

uint32 sub_800CD35C(uint32 actor_address)
{
    uint32 allocation_address, mode;

    FUNCTION_MARKER(0x800CD35C, "opening");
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
    sub_800CCCE8(actor_address, allocation_address + 0x10);
    return sub_800CCCE8(actor_address, allocation_address + 0x250);
}

uint32 sub_800CD250(uint32 source_address, uint32 value, uint32 mode)
{
    uint32 actor_address, context_value;
    uint32 address, left_address, lane, left_word, right_word, mask;
    uint32 first_word, second_word;

    FUNCTION_MARKER(0x800CD250, "opening");
    actor_address = actor_new(3, 0x88);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800CCF04, 0x800CD0B4, 0x800D0088);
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

static uint32 sub_800CD0E8_opening(uint32 actor_address, uint32 unused_first, uint32 unused_second)
{
    uint32 parameter_address, value;

    FUNCTION_MARKER(0x800CD0E8, "opening");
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
    value = sub_800CC470(0x72);
    w_u32(actor_address + 0x5C, value);
    value = gcl_option_integer_or(0x61, 0xC85);
    w_u32(actor_address + 0x64, value);
    w_u32(actor_address + 0x40, 0);
    w_u32(actor_address + 0x44, 0);
    w_u32(actor_address + 0x3C, 0);
    return 0;
}

uint32 sub_800C8828(uint32 actor_address)
{
    uint32 message_id, value, buffer_index, packet_address, ordering_table;
    uint32 first_mode, second_mode, index, packet_tag, head_tag;
    sint32 mode;

    FUNCTION_MARKER(0x800C8828, "opening");
    message_id = r_u32(actor_address + 0x20);
    if (message_id != 0xFFFFFFFF && sub_80027864(actor_address, message_id, 0x3223))
    {
        return request_actor_destruction(actor_address);
    }
    value = r_u32(actor_address + 0x5C) + 1;
    w_u32(actor_address + 0x5C, value);
    sub_800C80D0();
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
    sub_800C8270(packet_address, actor_address, 0, buffer_index, first_mode, second_mode);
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

uint32 sub_800C80D0(void)
{
    uint32 buffer_index, first_packet, second_packet, third_packet, ordering_table;
    uint32 secondary_table, packet_tag, head_tag, code, result;

    FUNCTION_MARKER(0x800C80D0, "opening");
    buffer_index = r_u32(0x800AE0A0);
    first_packet = 0x800D00F4 + (buffer_index << 4);
    ordering_table = r_u32(0x800B416C + (buffer_index << 2));
    sub_800CFE0C(first_packet);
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
    second_packet = 0x800D0114 + (((buffer_index << 1) + buffer_index) << 2);
    w_u32(ordering_table + 0x3FC, (head_tag & 0xFF000000) | (first_packet & 0xFFFFFF));
    sub_800931A4(second_packet, 1);
    packet_tag = r_u32(second_packet);
    head_tag = r_u32(ordering_table + 0x3FC);
    buffer_index = r_u32(0x800AE0A0);
    third_packet = 0x800D0134 + (((buffer_index << 1) + buffer_index) << 2);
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
