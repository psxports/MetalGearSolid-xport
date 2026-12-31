#include "../batch.h"
#include "s18a.h"
#include <stdlib.h>
#include <string.h>

uint32 sub_800E4878(uint32 option)
{
    FUNCTION_MARKER(0x800E4878, "s18a");
    return gcl_option_integer_or(option & 0xFF, 0);
}

uint32 sub_800E489C(uint32 option, uint32 default_value)
{
    uint32 parameter_address;

    FUNCTION_MARKER(0x800E489C, "s18a");
    parameter_address = gcl_get_option(option & 0xFF);
    if (parameter_address)
        return gcl_parameter_to_int(parameter_address) & 0xFFFF;
    return default_value & 0xFFFF;
}

uint32 sub_800E48E4(uint32 option)
{
    FUNCTION_MARKER(0x800E48E4, "s18a");
    return sub_800E489C(option & 0xFF, 0) & 0xFFFF;
}

uint32 sub_800E4908(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address)
{
    uint32 parameter_address;

    FUNCTION_MARKER(0x800E4908, "s18a");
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

uint32 sub_800E4988(uint32 option, uint32 vector_address)
{
    FUNCTION_MARKER(0x800E4988, "s18a");
    return sub_800E4908(option & 0xFF, 0, 0, 0, vector_address);
}

uint32 sub_800C9858(void)
{
    FUNCTION_MARKER(0x800C9858, "s18a");
    return r_u32(0x800E72C4);
}

uint32 sub_800E49B8(uint32 message_id, uint32 candidate_count, uint32 codes_address)
{
    uint32 message_storage;
    uint32 message_address;
    uint32 remaining;
    uint32 code;
    uint32 index;
    uint32 result;

    FUNCTION_MARKER(0x800E49B8, "s18a");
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
                w_u32(0x800E75A8, r_u16(message_address + 6));
            }
        }
        --remaining;
        message_address += 20;
    }
    return result;
}

uint32 sub_800E4AA8(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address)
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

    FUNCTION_MARKER(0x800E4AA8, "s18a");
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

uint32 sub_800E4D68(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result)
{
    uint32 entry_address;
    uint32 index;
    uint32 resource_address;
    uint32 result;

    FUNCTION_MARKER(0x800E4D68, "s18a");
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

sint32 sub_800E45BC(uint32 actor_address, uint32 flags, uint32 duration)
{
    uint32 packets_address;
    uint32 draw_mode;
    uint32 first_word;
    uint32 second_word;
    uint32 third_word;
    uint32 fourth_word;
    uint32 brightness;

    FUNCTION_MARKER(0x800E45BC, "s18a");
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

uint32 sub_800E4330(uint32 actor_address)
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

    FUNCTION_MARKER(0x800E4330, "s18a");
    if (r_u32(0x800AE0A8) == 0)
    {
        message = sub_800E49B8(r_u16(actor_address + 0x20), 2, 0x800C6438);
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

uint32 sub_800E46E8(uint32 flags, uint32 duration)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800E46E8, "s18a");
    actor_address = actor_new(3, 60);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E4330, 0x800E458C, 0x800E7290);
    if (sub_800E45BC(actor_address, flags, duration) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, 0x62FE);
    return actor_address;
}

uint32 sub_800E4788(uint32 message_id)
{
    uint32 actor_address;
    uint32 flags;
    uint32 duration;

    FUNCTION_MARKER(0x800E4788, "s18a");
    actor_address = actor_new(3, 60);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E4330, 0x800E458C, 0x800E7290);
    flags = sub_800E4878(109);
    duration = sub_800E4878(115);
    if (sub_800E45BC(actor_address, flags, duration) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, message_id);
    return actor_address;
}

sint32 sub_800E54C0(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 packets_address;
    uint32 source_address;
    uint32 destination_address;
    uint32 first_word, second_word, third_word, fourth_word;
    uint32 color;

    FUNCTION_MARKER(0x800E54C0, "s18a");
    packets_address = allocate_heap2_block(224);
    w_u32(actor_address + 0x30, packets_address);
    if (packets_address == 0)
        report_assertion(0x800E729C, 195);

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

uint32 sub_800E578C(uint32 time_value, uint32 enable_value)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800E578C, "s18a");
    actor_address = actor_new(3, 84);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E50F0, 0x800E5490, 0x800E729C);
    if (sub_800E54C0(actor_address, time_value, enable_value) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, 0x7A05);
    return actor_address;
}

uint32 sub_800E5838(uint32 message_id)
{
    uint32 actor_address;
    uint32 time_value;
    uint32 enable_value;

    FUNCTION_MARKER(0x800E5838, "s18a");
    actor_address = actor_new(3, 84);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E50F0, 0x800E5490, 0x800E729C);
    time_value = sub_800E4878(116);
    enable_value = sub_800E4878(101);
    if (sub_800E54C0(actor_address, time_value, enable_value) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, message_id);
    return actor_address;
}

uint32 sub_800E50F0(uint32 actor_address)
{
    uint32 message, state, ordering_address, frame, packets_address;
    uint32 field_address, threshold, progress, product, divisor, brightness;
    uint32 colors[2];
    uint32 index, packet_address, packet_tag, head, linked, color, frame_offset;
    uint32 result, remaining;

    FUNCTION_MARKER(0x800E50F0, "s18a");
    if (r_u32(0x800AE0A8) == 0)
    {
        message = sub_800E49B8(r_u16(actor_address + 0x20), 2, 0x800C643C);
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

uint32 sub_800E2A38(uint32 unused_parameter, uint32 vector_address)
{
    uint32 count;
    uint32 parameter_address;

    FUNCTION_MARKER(0x800E2A38, "s18a");
    count = 0;
    while ((parameter_address = gcl_next_parameter()) != 0)
    {
        gcl_parameter_to_vector(parameter_address, vector_address);
        vector_address += 8;
        ++count;
    }
    return count;
}

uint32 sub_800C9868(uint32 value, uint32 incoming_result)
{
    FUNCTION_MARKER(0x800C9868, "s18a");
    w_u32(0x800E72C4, value);
    return incoming_result;
}

uint32 sub_800D5DE8(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D5DE8, "s18a");
    actor_address = actor_new(4, 0xE84);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800D4EB8, 0x800D594C, 0x800E6DDC);
    if ((sint32)sub_800D5B08(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D60E8(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D60E8, "s18a");
    actor_address = actor_new(5, 0x2C);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800D5E7C, 0x800D5F18, 0x800E6DEC);
    if ((sint32)sub_800D5FE0(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800C711C(uint32 actor_address)
{
    FUNCTION_MARKER(0x800C711C, "s18a");
    return sub_800CB064(actor_address);
}

uint32 sub_800C6A30(uint32 actor_address)
{
    FUNCTION_MARKER(0x800C6A30, "s18a");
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

uint32 sub_800C6B64(uint32 actor_address)
{
    FUNCTION_MARKER(0x800C6B64, "s18a");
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

uint32 sub_800C6C28(uint32 actor_address)
{
    FUNCTION_MARKER(0x800C6C28, "s18a");
    sub_800C6A30(actor_address);
    sub_800D55D4(actor_address);
    sub_800C6B64(actor_address);
    if (sub_80027864(actor_address, r_u32(actor_address + 0x14C), 0x3223)) {
        return request_actor_destruction(actor_address);
    }
    return 0;
}

uint32 sub_800C6C80(uint32 actor_address)
{
    FUNCTION_MARKER(0x800C6C80, "s18a");
    preserve_result(0);
    w_u32(r_u32(actor_address + 0x20) + 0x28, 0x57);
    return release_character_object(actor_address + 0x20, 0x57);
}

uint32 sub_800C6CC8(uint32 actor_address, XportMemoryRef position_ref, XportMemoryRef rotation_ref, sint32 mode, uint32 context)
{
    FUNCTION_MARKER(0x800C6CC8, "s18a");
    uint8 position[8];
    VECTOR scale;
    uint32 resource_hash = mode;
    if (!xport_guest_copy(xport_host_ref(position), position_ref, sizeof(position))) {
        abort();
    }
    if (mode == 0) {
        resource_hash = string_code(0x800E5FBC);
        uint16 y;
        memcpy(&y, position + 2, sizeof(y));
        y += 200;
        memcpy(position + 2, &y, sizeof(y));
        scale.vx = 0x2000;
        scale.vy = 0x4000;
        scale.vz = 0x2000;
    } else {
        if (mode == 1) {
            resource_hash = string_code(0x800E5FC4);
        } else if (mode == 2) {
            resource_hash = string_code(0x800E5FCC);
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

sint32 sub_800C715C(void)
{
    FUNCTION_MARKER(0x800C715C, "s18a");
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

uint32 sub_800C71DC(uint32 actor_address)
{
    FUNCTION_MARKER(0x800C71DC, "s18a");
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
    sint32 mode = sub_800C715C();
    if (mode < 0) {
        return mode;
    }
    uint32 mode_offset = mode * 4;
    sint32 index = sub_800C711C(actor_address);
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

uint32 sub_800C7398(uint32 actor_address)
{
    FUNCTION_MARKER(0x800C7398, "s18a");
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

uint32 sub_800C7610(void)
{
    FUNCTION_MARKER(0x800C7610, "s18a");
    uint32 actor_address = actor_new(4, 0xA4);
    if (!actor_address) {
        return 0;
    }
    actor_set_named(actor_address, 0x800C71DC, 0x800C7390, 0x800E6024);
    if ((sint32)sub_800C7398(actor_address) < 0) {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800E5D84(void)
{
    FUNCTION_MARKER(0x800E5D84, "s18a");
    uint32 result;
    w_u16(0x800C6452, 226);
    w_u16(0x800C645A, 196);
    for (uint32 strip = 0; strip < 15; ++strip) {
        DrawSync(0);
        PSX_RECT *source = xport_guest_ptr(0x800C6458, sizeof(PSX_RECT));
        if (!source) {
            abort();
        }
        size_t bytes = 1024;
        if (source->w >= 0 && source->h >= 0) {
            size_t transfer_bytes = (size_t)source->w * source->h * 2;
            if (bytes < transfer_bytes) {
                bytes = transfer_bytes;
            }
        }
        uint32 *pixels = xport_guest_ptr(0x800B5F98, bytes);
        if (!pixels) {
            abort();
        }
        StoreImage(source, pixels);
        DrawSync(0);
        for (uint32 index = 0; index < 512; ++index) {
            uint32 pixel = r_u16(0x800B5F98 + index * 2);
            w_u16(0x800B5F98 + index * 2, sub_800CA114(pixel));
        }
        PSX_RECT *destination = xport_guest_ptr(0x800C6450, sizeof(PSX_RECT));
        if (!destination) {
            abort();
        }
        bytes = 1024;
        if (destination->w >= 0 && destination->h >= 0) {
            size_t transfer_bytes = (size_t)destination->w * destination->h * 2;
            if (bytes < transfer_bytes) {
                bytes = transfer_bytes;
            }
        }
        pixels = xport_guest_ptr(0x800B5F98, bytes);
        if (!pixels) {
            abort();
        }
        LoadImagePSX(destination, pixels);
        result = r_u16(0x800C645A) + 2;
        uint32 destination_y = r_u16(0x800C6452) + 2;
        w_u16(0x800C645A, result);
        w_u16(0x800C6452, destination_y);
    }
    return result;
}

uint32 sub_800E5E84(void)
{
    FUNCTION_MARKER(0x800E5E84, "s18a");
    sub_8007BB34(0x800E5D84, 0x800E5D0C);
    return 0;
}

uint32 sub_800E5EB4(void)
{
    FUNCTION_MARKER(0x800E5EB4, "s18a");
    uint32 actor_address = actor_new(7, 0x24);
    if (!actor_address) {
        return 0;
    }
    actor_set_named(actor_address, 0x800E5E7C, 0x800E5AEC, 0x800E72A8);
    if ((sint32)sub_800E5E84() < 0) {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800E594C(void)
{
    FUNCTION_MARKER(0x800E594C, "s18a");
    uint32 result;
    w_u16(0x800C6442, 226);
    w_u16(0x800C644A, 196);
    for (uint32 strip = 0; strip < 15; ++strip) {
        DrawSync(0);
        PSX_RECT *source = xport_guest_ptr(0x800C6448, sizeof(PSX_RECT));
        if (!source) {
            abort();
        }
        size_t bytes = 1024;
        if (source->w >= 0 && source->h >= 0) {
            size_t transfer_bytes = (size_t)source->w * source->h * 2;
            if (bytes < transfer_bytes) {
                bytes = transfer_bytes;
            }
        }
        uint32 *pixels = xport_guest_ptr(0x800B5F98, bytes);
        if (!pixels) {
            abort();
        }
        StoreImage(source, pixels);
        DrawSync(0);
        for (uint32 index = 0; index < 512; ++index) {
            uint32 pixel = r_u16(0x800B5F98 + index * 2);
            w_u16(0x800B5F98 + index * 2, sub_800C9CEC(pixel));
        }
        PSX_RECT *destination = xport_guest_ptr(0x800C6440, sizeof(PSX_RECT));
        if (!destination) {
            abort();
        }
        bytes = 1024;
        if (destination->w >= 0 && destination->h >= 0) {
            size_t transfer_bytes = (size_t)destination->w * destination->h * 2;
            if (bytes < transfer_bytes) {
                bytes = transfer_bytes;
            }
        }
        pixels = xport_guest_ptr(0x800B5F98, bytes);
        if (!pixels) {
            abort();
        }
        LoadImagePSX(destination, pixels);
        result = r_u16(0x800C644A) + 2;
        uint32 destination_y = r_u16(0x800C6442) + 2;
        w_u16(0x800C644A, result);
        w_u16(0x800C6442, destination_y);
    }
    return result;
}

uint32 sub_800E5B2C(uint32 actor_address, uint32 red, uint32 green, uint32 blue)
{
    FUNCTION_MARKER(0x800E5B2C, "s18a");
    sub_8007BB34(0x800E594C, 0x800E58E4);
    uint32 packets = allocate_heap2_block(0x30);
    w_u32(actor_address + 0x20, packets);
    if (!packets) {
        report_assertion(0x800E72A8, 0xA1);
    }
    w_u8(packets + 3, 1);
    w_u8(packets + 0xB, 1);
    w_u8(packets + 0x13, 3);
    w_u8(packets + 0x17, 0x62);
    w_u16(packets + 0x18, 0xFF80);
    w_u16(packets + 0x1A, 0xFFF1);
    w_u16(packets + 0x1C, 256);
    w_u32(packets + 4, 0xE1000220);
    w_u32(packets + 0xC, 0xE1000220);
    w_u16(packets + 0x1E, 30);
    uint32 first = r_u32(packets + 0x10);
    uint32 second = r_u32(packets + 0x14);
    uint32 third = r_u32(packets + 0x18);
    uint32 fourth = r_u32(packets + 0x1C);
    w_u32(packets + 0x20, first);
    w_u32(packets + 0x24, second);
    w_u32(packets + 0x28, third);
    w_u32(packets + 0x2C, fourth);
    w_u8(packets + 0x14, red);
    w_u8(packets + 0x15, green);
    w_u8(packets + 0x16, blue);
    w_u8(packets + 0x24, red);
    w_u8(packets + 0x25, green);
    w_u8(packets + 0x26, blue);
    return 0;
}

uint32 sub_800E5C34(uint32 red, uint32 green, uint32 blue)
{
    FUNCTION_MARKER(0x800E5C34, "s18a");
    uint32 actor_address = actor_new(7, 0x24);
    if (!actor_address) {
        return 0;
    }
    actor_set_named(actor_address, 0x800E5A44, 0x800E5AEC, 0x800E72A8);
    uint32 red_component = (red & 0x7FFF) - (red & 0x8000);
    uint32 green_component = (green & 0x7FFF) - (green & 0x8000);
    uint32 blue_component = (blue & 0x7FFF) - (blue & 0x8000);
    if ((sint32)sub_800E5B2C(actor_address, red_component, green_component, blue_component) < 0) {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800E5CE4(void)
{
    FUNCTION_MARKER(0x800E5CE4, "s18a");
    return sub_800E5C34(0x40, 0x20, 0);
}

uint32 sub_800D7EF8(uint32 actor_address)
{
    FUNCTION_MARKER(0x800D7EF8, "s18a");
    uint32 state = r_u32(actor_address + 0xC18);
    if (state == 3) {
        return sub_800CE4C0(actor_address);
    }
    if (state == 4) {
        return sub_800CE4D4(actor_address);
    }
    return 4;
}

uint32 sub_800D733C(uint32 actor_address)
{
    FUNCTION_MARKER(0x800D733C, "s18a");
    sub_800CDB04(actor_address);
    sub_800D7F98(actor_address);
    return sub_800D71A4(actor_address);
}

uint32 sub_800D7F98(uint32 actor_address)
{
    FUNCTION_MARKER(0x800D7F98, "s18a");
    uint32 state = r_u32(actor_address + 0xC10);
    w_u16(actor_address + 0xC0A, 0xFFFFFFFF);
    w_u32(actor_address + 0xBFC, 0);
    if (state == 0) {
        sub_800D7F48(actor_address);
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

uint32 sub_800D7F48(uint32 actor_address)
{
    FUNCTION_MARKER(0x800D7F48, "s18a");
    uint32 state = r_u32(actor_address + 0xC14);
    if (state == 0) {
        return sub_800D7D2C(actor_address);
    }
    if (state == 1) {
        return sub_800D7EF8(actor_address);
    }
    return 1;
}

uint32 sub_800D7D2C(uint32 actor_address)
{
    FUNCTION_MARKER(0x800D7D2C, "s18a");
    uint32 state = r_u32(actor_address + 0xC18);
    uint32 result;
    if (state == 0) {
        result = sub_800D7C10(actor_address);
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
        result = state == 1 ? sub_800D7C64(actor_address) : sub_800D7AE8(actor_address);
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
    result = sub_800D7928(actor_address);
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

uint32 sub_800D7C10(uint32 actor_address)
{
    FUNCTION_MARKER(0x800D7C10, "s18a");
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

uint32 sub_800D7C64(uint32 actor_address)
{
    FUNCTION_MARKER(0x800D7C64, "s18a");
    uint32 result = sub_800D7638(actor_address);
    if (result != 0) {
        return 1;
    }
    uint32 count = r_u32(actor_address + 0xC1C);
    w_u32(actor_address + 0xC1C, count + 1);
    return 0;
}

uint32 sub_800D7638(uint32 actor_address)
{
    FUNCTION_MARKER(0x800D7638, "s18a");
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

uint32 sub_800D78BC(uint32 actor_address)
{
    FUNCTION_MARKER(0x800D78BC, "s18a");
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

uint32 sub_800D7928(uint32 actor_address)
{
    FUNCTION_MARKER(0x800D7928, "s18a");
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
            sub_800D77F8(actor_address, command);
        } else if (command == 30) {
            uint32 incoming_result = preserve_result(command << 2);
            sub_800CE0A0(actor_address, parameter, incoming_result);
        } else {
            uint32 action = r_u32(0x800C5E28 + (command << 2));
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

uint32 sub_800D7AE8(uint32 actor_address)
{
    FUNCTION_MARKER(0x800D7AE8, "s18a");
    sint32 state = r_s16(actor_address + 0xC08);
    if (state == 32001) {
        if (sub_800D78BC(actor_address) != 0) {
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

uint32 sub_800D77F8(uint32 actor_address, uint32 voice_command)
{
    FUNCTION_MARKER(0x800D77F8, "s18a");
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

uint32 sub_800D3AC4(uint32 unused_argument, uint32 script_address)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D3AC4, "s18a");
    actor_address = actor_new(5, 76);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800D38F8, 0x800D399C, 0x800E6710);
    if ((sint32)sub_800D3A08(actor_address, script_address) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D72CC(uint32 actor_address)
{
    FUNCTION_MARKER(0x800D72CC, "s18a");
    w_u32(actor_address + 0xBD0, 0x800D6F28);
    w_u32(actor_address + 0xBD8, 0);
    w_u16(actor_address + 0x70, 0);
    w_u16(actor_address + 0x6C, 0);
    return 0x800D6F28;
}

uint32 sub_800C8B7C(uint32 unused_argument, uint32 output_address)
{
    uint32 count, parameter_address, value;

    FUNCTION_MARKER(0x800C8B7C, "s18a");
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

uint32 sub_800D4FEC(uint32 unused_argument, uint32 output_address)
{
    uint32 count, parameter_address, value;

    FUNCTION_MARKER(0x800D4FEC, "s18a");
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

uint32 sub_800C8AA8(uint32 unused_argument, uint32 output_address)
{
    uint32 count, parameter_address, value;

    FUNCTION_MARKER(0x800C8AA8, "s18a");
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

uint32 sub_800D50A4(uint32 unused_argument, uint32 output_address)
{
    uint32 count, parameter_address, value;

    FUNCTION_MARKER(0x800D50A4, "s18a");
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

static uint32 sub_800D451C(uint32 argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D451C, "s18a");
    actor_address = actor_new(5, 0x58);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D4344, 0x800D437C, 0x800E6C78);
    if ((sint32)sub_800D4384(actor_address, argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D6284(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue)
{
    uint32 blend_enabled, code, u, v, width, height, right, bottom;
    uint32 page, clut, result;

    FUNCTION_MARKER(0x800D6284, "s18a");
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

uint32 sub_800D5E7C(uint32 actor_address)
{
    uint32 destination, source, first, second, third, fourth, state, flags;

    FUNCTION_MARKER(0x800D5E7C, "s18a");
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

uint32 sub_800D6E7C(uint32 flags)
{
    uint32 index;

    FUNCTION_MARKER(0x800D6E7C, "s18a");
    for (index = 0; index < 13; ++index)
    {
        if (flags & (1U << index))
        {
            return index + 2;
        }
    }
    return 0xFFFFFFFF;
}

uint32 sub_800D1DC4(uint32 actor_address)
{
    uint32 saved_value, counter;

    FUNCTION_MARKER(0x800D1DC4, "s18a");
    if (r_u32(actor_address + 0x940))
    {
        w_u32(actor_address + 0x960, 0x00000003);
        w_u32(actor_address + 0x964, 0x0000000D);
        w_u32(actor_address + 0x97C, 0);
        w_u32(actor_address + 0x968, 0);
        return 0x0000000D;
    }
    saved_value = r_u32(actor_address + 0x9AC);
    counter = r_u32(actor_address + 0x968);
    w_u32(actor_address + 0x950, 0x00000016);
    w_u32(actor_address + 0x954, saved_value);
    w_u32(actor_address + 0x968, counter + 1);
    return 0x00000016;
}

uint32 sub_800D253C(uint32 actor_address)
{
    uint32 saved_value, counter;

    FUNCTION_MARKER(0x800D253C, "s18a");
    if (r_u32(actor_address + 0x940))
    {
        w_u32(actor_address + 0x960, 0x00000003);
        w_u32(actor_address + 0x964, 0x0000000E);
        w_u32(actor_address + 0x97C, 0);
        w_u32(actor_address + 0x968, 0);
        return 0x0000000E;
    }
    saved_value = r_u32(actor_address + 0x9AC);
    counter = r_u32(actor_address + 0x968);
    w_u32(actor_address + 0x950, 0x00000015);
    w_u32(actor_address + 0x954, saved_value);
    w_u32(actor_address + 0x968, counter + 1);
    return 0x00000015;
}

uint32 sub_800D20A0(uint32 actor_address)
{
    uint32 saved_value, counter;

    FUNCTION_MARKER(0x800D20A0, "s18a");
    if (r_u32(actor_address + 0x940))
    {
        w_u32(actor_address + 0x960, 0x00000003);
        w_u32(actor_address + 0x964, 0x0000000F);
        w_u32(actor_address + 0x97C, 0);
        w_u32(actor_address + 0x968, 0);
        return 0x0000000F;
    }
    saved_value = r_u32(actor_address + 0x9AC);
    counter = r_u32(actor_address + 0x968);
    w_u32(actor_address + 0x950, 0x00000018);
    w_u32(actor_address + 0x954, saved_value);
    w_u32(actor_address + 0x968, counter + 1);
    return 0x00000018;
}

uint32 sub_800D25D4(uint32 actor_address)
{
    uint32 saved_value, counter;

    FUNCTION_MARKER(0x800D25D4, "s18a");
    if (r_u32(actor_address + 0x940))
    {
        w_u32(actor_address + 0x960, 0x00000001);
        w_u32(actor_address + 0x964, 0x00000002);
        w_u32(actor_address + 0x97C, 0);
        w_u32(actor_address + 0x968, 0);
        return 0x00000002;
    }
    saved_value = r_u32(actor_address + 0x9AC);
    counter = r_u32(actor_address + 0x968);
    w_u32(actor_address + 0x950, 0x00000015);
    w_u32(actor_address + 0x954, saved_value);
    w_u32(actor_address + 0x968, counter + 1);
    return 0x00000015;
}

static uint32 sub_800D1E14(uint32 actor_address)
{
    uint32 saved_value, counter;

    FUNCTION_MARKER(0x800D1E14, "s18a");
    if (r_u32(actor_address + 0x940))
    {
        w_u32(actor_address + 0x960, 0x00000003);
        w_u32(actor_address + 0x964, 0x0000000E);
        w_u32(actor_address + 0x97C, 0);
        w_u32(actor_address + 0x968, 0);
        return 0x0000000E;
    }
    saved_value = r_u32(actor_address + 0x9AC);
    counter = r_u32(actor_address + 0x968);
    w_u32(actor_address + 0x950, 0x00000017);
    w_u32(actor_address + 0x954, saved_value);
    w_u32(actor_address + 0x968, counter + 1);
    return 0x00000017;
}

uint32 sub_800D6AE0(uint32 actor_address)
{
    uint32 active;

    FUNCTION_MARKER(0x800D6AE0, "s18a");
    active = r_u32(actor_address + 0xBFC) & 0x1FFF;
    if (!active)
    {
        return 0;
    }
    w_u32(actor_address + 0xBD0, 0x800D6F28);
    w_u32(actor_address + 0xBD8, 0);
    w_u16(actor_address + 0x70, 0);
    w_u16(actor_address + 0x6C, 0);
    return 1;
}

uint32 sub_800D66CC(uint32 actor_address, uint32 identifier)
{
    uint32 object_address, item_address, index;
    sint32 count;

    FUNCTION_MARKER(0x800D66CC, "s18a");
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

uint32 sub_800D1A70(uint32 actor_address)
{
    uint32 saved_value, counter;

    FUNCTION_MARKER(0x800D1A70, "s18a");
    if (r_u32(actor_address + 0x940))
    {
        w_u32(actor_address + 0x960, 0x00000001);
        w_u32(actor_address + 0x964, 0x00000003);
        w_u32(actor_address + 0x97C, 0);
        w_u32(actor_address + 0x968, 0);
        return 0x00000003;
    }
    saved_value = r_u32(actor_address + 0x9AC);
    counter = r_u32(actor_address + 0x968);
    w_u32(actor_address + 0x950, 0x0000000D);
    w_u32(actor_address + 0x954, saved_value);
    w_u32(actor_address + 0x968, counter + 1);
    return 0x0000000D;
}

static uint32 sub_800D1A20_s18a(uint32 actor_address)
{
    uint32 saved_value, counter;

    FUNCTION_MARKER(0x800D1A20, "s18a");
    if (r_u32(actor_address + 0x940))
    {
        w_u32(actor_address + 0x960, 0x00000005);
        w_u32(actor_address + 0x964, 0x00000014);
        w_u32(actor_address + 0x97C, 0);
        w_u32(actor_address + 0x968, 0);
        return 0x00000014;
    }
    saved_value = r_u32(actor_address + 0x9AC);
    counter = r_u32(actor_address + 0x968);
    w_u32(actor_address + 0x950, 0x0000000D);
    w_u32(actor_address + 0x954, saved_value);
    w_u32(actor_address + 0x968, counter + 1);
    return 0x0000000D;
}

static uint32 sub_800D21B8(uint32 actor_address)
{
    uint32 saved_value, counter;

    FUNCTION_MARKER(0x800D21B8, "s18a");
    if (r_u32(actor_address + 0x940))
    {
        w_u32(actor_address + 0x960, 0x00000001);
        w_u32(actor_address + 0x964, 0x00000003);
        w_u32(actor_address + 0x97C, 0);
        w_u32(actor_address + 0x968, 0);
        return 0x00000003;
    }
    saved_value = r_u32(actor_address + 0x9AC);
    counter = r_u32(actor_address + 0x968);
    w_u32(actor_address + 0x950, 0x00000014);
    w_u32(actor_address + 0x954, saved_value);
    w_u32(actor_address + 0x968, counter + 1);
    return 0x00000014;
}

uint32 sub_800D1E64(uint32 actor_address)
{
    uint32 saved_value, counter;

    FUNCTION_MARKER(0x800D1E64, "s18a");
    if (r_u32(actor_address + 0x940))
    {
        w_u32(actor_address + 0x960, 0x00000003);
        w_u32(actor_address + 0x964, 0x0000000E);
        w_u32(actor_address + 0x97C, 0);
        w_u32(actor_address + 0x968, 0);
        return 0x0000000E;
    }
    saved_value = r_u32(actor_address + 0x9AC);
    counter = r_u32(actor_address + 0x968);
    w_u32(actor_address + 0x950, 0x00000017);
    w_u32(actor_address + 0x954, saved_value);
    w_u32(actor_address + 0x968, counter + 1);
    return 0x00000017;
}

uint32 sub_800D1F40(uint32 actor_address)
{
    uint32 saved_value, counter;

    FUNCTION_MARKER(0x800D1F40, "s18a");
    if (r_u32(actor_address + 0x940))
    {
        w_u32(actor_address + 0x960, 0x00000003);
        w_u32(actor_address + 0x964, 0x0000000E);
        w_u32(actor_address + 0x97C, 0);
        w_u32(actor_address + 0x968, 0);
        return 0x0000000E;
    }
    saved_value = r_u32(actor_address + 0x9AC);
    counter = r_u32(actor_address + 0x968);
    w_u32(actor_address + 0x950, 0x00000017);
    w_u32(actor_address + 0x954, saved_value);
    w_u32(actor_address + 0x968, counter + 1);
    return 0x00000017;
}

uint32 sub_800D2328(uint32 actor_address)
{
    uint32 saved_value, counter;

    FUNCTION_MARKER(0x800D2328, "s18a");
    if (r_u32(actor_address + 0x940))
    {
        w_u32(actor_address + 0x960, 0x00000003);
        w_u32(actor_address + 0x964, 0x0000000E);
        w_u32(actor_address + 0x97C, 0);
        w_u32(actor_address + 0x968, 0);
        return 0x0000000E;
    }
    saved_value = r_u32(actor_address + 0x9AC);
    counter = r_u32(actor_address + 0x968);
    w_u32(actor_address + 0x950, 0x00000012);
    w_u32(actor_address + 0x954, saved_value);
    w_u32(actor_address + 0x968, counter + 1);
    return 0x00000012;
}

uint32 sub_800D22D8(uint32 actor_address)
{
    uint32 saved_value, counter;

    FUNCTION_MARKER(0x800D22D8, "s18a");
    if (r_u32(actor_address + 0x940))
    {
        w_u32(actor_address + 0x960, 0x00000001);
        w_u32(actor_address + 0x964, 0x00000003);
        w_u32(actor_address + 0x97C, 0);
        w_u32(actor_address + 0x968, 0);
        return 0x00000003;
    }
    saved_value = r_u32(actor_address + 0x9AC);
    counter = r_u32(actor_address + 0x968);
    w_u32(actor_address + 0x950, 0x00000013);
    w_u32(actor_address + 0x954, saved_value);
    w_u32(actor_address + 0x968, counter + 1);
    return 0x00000013;
}

uint32 sub_800D2050(uint32 actor_address)
{
    uint32 saved_value, counter;

    FUNCTION_MARKER(0x800D2050, "s18a");
    if (r_u32(actor_address + 0x940))
    {
        w_u32(actor_address + 0x960, 0x00000003);
        w_u32(actor_address + 0x964, 0x0000000E);
        w_u32(actor_address + 0x97C, 0);
        w_u32(actor_address + 0x968, 0);
        return 0x0000000E;
    }
    saved_value = r_u32(actor_address + 0x9AC);
    counter = r_u32(actor_address + 0x968);
    w_u32(actor_address + 0x950, 0x0000001A);
    w_u32(actor_address + 0x954, saved_value);
    w_u32(actor_address + 0x968, counter + 1);
    return 0x0000001A;
}

static uint32 sub_800D4F48_s18a(uint32 actor_address)
{
    uint32 control_address, object_address, table_address, selector;
    uint32 record_address, source_address, destination_address, index;
    sint32 selector_offset, count;

    FUNCTION_MARKER(0x800D4F48, "s18a");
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

uint32 sub_800D24EC(uint32 actor_address)
{
    uint32 saved_value, counter;

    FUNCTION_MARKER(0x800D24EC, "s18a");
    if (r_u32(actor_address + 0x940))
    {
        w_u32(actor_address + 0x960, 0x00000003);
        w_u32(actor_address + 0x964, 0x0000000E);
        w_u32(actor_address + 0x97C, 0);
        w_u32(actor_address + 0x968, 0);
        return 0x0000000E;
    }
    saved_value = r_u32(actor_address + 0x9AC);
    counter = r_u32(actor_address + 0x968);
    w_u32(actor_address + 0x950, 0x0000001B);
    w_u32(actor_address + 0x954, saved_value);
    w_u32(actor_address + 0x968, counter + 1);
    return 0x0000001B;
}

uint32 sub_800E28AC(uint32 first_argument, uint32 second_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800E28AC, "s18a");
    actor_address = actor_new(4, 0x940);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800E1D1C, 0x800E2094, 0x800E7134);
    if ((sint32)sub_800E2650(actor_address, first_argument, second_argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D5FE0(uint32 actor_address, uint32 controller, uint32 output_address)
{
    uint32 primitive_address, state, code, texture_address, packets_address;

    FUNCTION_MARKER(0x800D5FE0, "s18a");
    w_u32(actor_address + 0x24, controller);
    primitive_address = sub_8001C50C(0x412, 1, 0, 0x800C5DC8, 0x800C5DC0);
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
    code = string_code(0x800E6DE4);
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

uint32 sub_800E406C(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument)
{
    uint32 allocation, mode, packets_address, value;

    FUNCTION_MARKER(0x800E406C, "s18a");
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
    sub_800E3918(packets_address, actor_address, 1, 0, mode, 1);
    packets_address = r_u32(actor_address + 0x34);
    sub_800E3918(packets_address, actor_address, 1, 1, mode, 1);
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

static uint32 sub_800E4188(uint32 first_argument, uint32 second_argument, uint32 third_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800E4188, "s18a");
    actor_address = actor_new(7, 0x80);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800E3ED0, 0x800E403C, 0x800E7288);
    if ((sint32)sub_800E406C(actor_address, first_argument, second_argument, third_argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, 0xFFFFFFFF);
    return actor_address;
}

uint32 sub_800E4238(uint32 saved_argument)
{
    uint32 actor_address, option_address, first_argument, second_argument, third_argument;

    FUNCTION_MARKER(0x800E4238, "s18a");
    first_argument = 0;
    second_argument = 0;
    third_argument = 0;
    actor_address = actor_new(7, 0x80);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800E3ED0, 0x800E403C, 0x800E7288);
    option_address = gcl_get_option(100);
    if (option_address)
    {
        first_argument = sub_800219DC(option_address);
        second_argument = sub_800219DC(option_address);
        third_argument = sub_800219DC(option_address);
    }
    if ((sint32)sub_800E406C(actor_address, first_argument, second_argument, third_argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, saved_argument);
    return actor_address;
}

uint32 sub_800E3ED0(uint32 actor_address)
{
    uint32 message_id, value, buffer_index, packet_address, ordering_table;
    uint32 first_mode, second_mode, index, packet_tag, head_tag;
    sint32 mode;

    FUNCTION_MARKER(0x800E3ED0, "s18a");
    message_id = r_u32(actor_address + 0x20);
    if (message_id != 0xFFFFFFFF && sub_80027864(actor_address, message_id, 0x3223))
    {
        return request_actor_destruction(actor_address);
    }
    value = r_u32(actor_address + 0x5C) + 1;
    w_u32(actor_address + 0x5C, value);
    sub_800E3778();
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
    sub_800E3918(packet_address, actor_address, 0, buffer_index, first_mode, second_mode);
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

uint32 sub_800E3778(void)
{
    uint32 buffer_index, first_packet, second_packet, third_packet, ordering_table;
    uint32 secondary_table, packet_tag, head_tag, code, result;

    FUNCTION_MARKER(0x800E3778, "s18a");
    buffer_index = r_u32(0x800AE0A0);
    first_packet = 0x800E7550 + (buffer_index << 4);
    ordering_table = r_u32(0x800B416C + (buffer_index << 2));
    sub_800E5F28(first_packet);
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
    second_packet = 0x800E7570 + (((buffer_index << 1) + buffer_index) << 2);
    w_u32(ordering_table + 0x3FC, (head_tag & 0xFF000000) | (first_packet & 0xFFFFFF));
    sub_800931A4(second_packet, 1);
    packet_tag = r_u32(second_packet);
    head_tag = r_u32(ordering_table + 0x3FC);
    buffer_index = r_u32(0x800AE0A0);
    third_packet = 0x800E7590 + (((buffer_index << 1) + buffer_index) << 2);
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
