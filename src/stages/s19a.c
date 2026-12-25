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
        if (divisor == 0 || (divisor == 0xFFFFFFFF && product == 0x80000000))
            abort();
        brightness = (uint32)((sint32)product / (sint32)divisor);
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
