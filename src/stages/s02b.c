#include "s02b.h"
#include "../batch.h"
#include <stdlib.h>
#include <string.h>

uint32 sub_800DE28C(uint32 option)
{
    FUNCTION_MARKER(0x800DE28C, "s02b");
    return gcl_option_integer_or(option & 0xFF, 0);
}

uint32 sub_800DE2B0(uint32 option, uint32 default_value)
{
    uint32 parameter_address;

    FUNCTION_MARKER(0x800DE2B0, "s02b");
    parameter_address = gcl_get_option(option & 0xFF);
    if (parameter_address)
        return gcl_parameter_to_int(parameter_address) & 0xFFFF;
    return default_value & 0xFFFF;
}

uint32 sub_800DE2F8(uint32 option)
{
    FUNCTION_MARKER(0x800DE2F8, "s02b");
    return sub_800DE2B0(option & 0xFF, 0) & 0xFFFF;
}

uint32 sub_800DE31C(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address)
{
    uint32 parameter_address;

    FUNCTION_MARKER(0x800DE31C, "s02b");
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

uint32 sub_800DE39C(uint32 option, uint32 vector_address)
{
    FUNCTION_MARKER(0x800DE39C, "s02b");
    return sub_800DE31C(option & 0xFF, 0, 0, 0, vector_address);
}

uint32 sub_800D634C(void)
{
    FUNCTION_MARKER(0x800D634C, "s02b");
    return r_u32(0x800E6FA8);
}

uint32 sub_800DE3CC(uint32 message_id, uint32 candidate_count, uint32 codes_address)
{
    uint32 message_storage;
    uint32 message_address;
    uint32 remaining;
    uint32 code;
    uint32 index;
    uint32 result;

    FUNCTION_MARKER(0x800DE3CC, "s02b");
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
                w_u32(0x800E7138, r_u16(message_address + 6));
            }
        }
        --remaining;
        message_address += 20;
    }
    return result;
}

uint32 sub_800DE4BC(uint32 destination_address, XportMemoryRef matrix, XportMemoryRef first_input, XportMemoryRef second_input)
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

    FUNCTION_MARKER(0x800DE4BC, "s02b");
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

uint32 sub_800DE77C(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result)
{
    uint32 entry_address;
    uint32 index;
    uint32 resource_address;
    uint32 result;

    FUNCTION_MARKER(0x800DE77C, "s02b");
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

sint32 sub_800E3118(uint32 actor_address, uint32 flags, uint32 duration)
{
    uint32 packets_address;
    uint32 draw_mode;
    uint32 first_word;
    uint32 second_word;
    uint32 third_word;
    uint32 fourth_word;
    uint32 brightness;

    FUNCTION_MARKER(0x800E3118, "s02b");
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

uint32 sub_800E2E8C(uint32 actor_address)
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

    FUNCTION_MARKER(0x800E2E8C, "s02b");
    if (r_u32(0x800AE0A8) == 0)
    {
        message = sub_800DE3CC(r_u16(actor_address + 0x20), 2, 0x800C5E98);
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

uint32 sub_800E3244(uint32 flags, uint32 duration)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800E3244, "s02b");
    actor_address = actor_new(3, 60);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E2E8C, 0x800E30E8, 0x800E6C20);
    if (sub_800E3118(actor_address, flags, duration) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, 0x62FE);
    return actor_address;
}

uint32 sub_800E32E4(uint32 message_id)
{
    uint32 actor_address;
    uint32 flags;
    uint32 duration;

    FUNCTION_MARKER(0x800E32E4, "s02b");
    actor_address = actor_new(3, 60);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E2E8C, 0x800E30E8, 0x800E6C20);
    flags = sub_800DE28C(109);
    duration = sub_800DE28C(115);
    if (sub_800E3118(actor_address, flags, duration) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, message_id);
    return actor_address;
}

sint32 sub_800E3760(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 packets_address;
    uint32 source_address;
    uint32 destination_address;
    uint32 first_word, second_word, third_word, fourth_word;
    uint32 color;

    FUNCTION_MARKER(0x800E3760, "s02b");
    packets_address = allocate_heap2_block(224);
    w_u32(actor_address + 0x30, packets_address);
    if (packets_address == 0)
        report_assertion(0x800E6C2C, 195);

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

uint32 sub_800E3A2C(uint32 time_value, uint32 enable_value)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800E3A2C, "s02b");
    actor_address = actor_new(3, 84);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E3390, 0x800E3730, 0x800E6C2C);
    if (sub_800E3760(actor_address, time_value, enable_value) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, 0x7A05);
    return actor_address;
}

uint32 sub_800E3AD8(uint32 message_id)
{
    uint32 actor_address;
    uint32 time_value;
    uint32 enable_value;

    FUNCTION_MARKER(0x800E3AD8, "s02b");
    actor_address = actor_new(3, 84);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E3390, 0x800E3730, 0x800E6C2C);
    time_value = sub_800DE28C(116);
    enable_value = sub_800DE28C(101);
    if (sub_800E3760(actor_address, time_value, enable_value) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, message_id);
    return actor_address;
}

uint32 sub_800E3390(uint32 actor_address)
{
    uint32 message, state, ordering_address, frame, packets_address;
    uint32 field_address, threshold, progress, product, divisor, brightness;
    uint32 colors[2];
    uint32 index, packet_address, packet_tag, head, linked, color, frame_offset;
    uint32 result, remaining;

    FUNCTION_MARKER(0x800E3390, "s02b");
    if (r_u32(0x800AE0A8) == 0)
    {
        message = sub_800DE3CC(r_u16(actor_address + 0x20), 2, 0x800C5E9C);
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

uint32 sub_800D7218(uint32 unused_parameter, uint32 vector_address)
{
    uint32 count;
    uint32 parameter_address;

    FUNCTION_MARKER(0x800D7218, "s02b");
    count = 0;
    while ((parameter_address = gcl_next_parameter()) != 0)
    {
        gcl_parameter_to_vector(parameter_address, vector_address);
        vector_address += 8;
        ++count;
    }
    return count;
}

uint32 sub_800DB4A0(uint32 unused_parameter, uint32 vector_address)
{
    uint32 count;
    uint32 parameter_address;

    FUNCTION_MARKER(0x800DB4A0, "s02b");
    count = 0;
    while ((parameter_address = gcl_next_parameter()) != 0)
    {
        gcl_parameter_to_vector(parameter_address, vector_address);
        vector_address += 8;
        ++count;
    }
    return count;
}

uint32 sub_800D3818(uint32 value, uint32 incoming_result)
{
    FUNCTION_MARKER(0x800D3818, "s02b");
    w_u32(0x800E6F3C, value);
    return incoming_result;
}

uint32 sub_800DB3FC(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800DB3FC, "s02b");
    actor_address = actor_new(5, 0x2C);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800DB190, 0x800DB22C, 0x800E6B08);
    if ((sint32)sub_800DB2F4(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800E4630(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800E4630, "s02b");
    actor_address = actor_new(7, 0x40);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E4094, 0x800E439C, 0x800E6C50);
    if ((sint32)sub_800E43CC(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D9D30(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D9D30, "s02b");
    actor_address = actor_new(4, 0xBC);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800D98C4, 0x800D9AFC, 0x800E6A60);
    if ((sint32)sub_800D9BA4(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800DDBC4(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800DDBC4, "s02b");
    actor_address = actor_new(5, 0x14C);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800DD9B4, 0x800DDA68, 0x800E6B84);
    if ((sint32)sub_800DDAA8(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800DDAA8(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 value, primitive_address, hash, texture, first_packet, second_packet;
    uint32 a, b, c, d;

    FUNCTION_MARKER(0x800DDAA8, "s02b");
    value = r_u32(0x800AE130);
    w_u32(actor_address + 0x20, value);
    sub_800DD73C(actor_address + 0x28, 8, context);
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
    hash = string_code(0x800E6B7C);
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

uint32 sub_800DBF18(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800DBF18, "s02b");
    actor_address = actor_new(4, 0xC8);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800DB918, 0x800DBC84, 0x800E6B34);
    if ((sint32)sub_800DBE08(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800DBE08(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 parameter, first, second, result;

    FUNCTION_MARKER(0x800DBE08, "s02b");
    w_u32(actor_address + 0xC4, 0);
    w_u32(actor_address + 0x24, argument);
    w_u32(actor_address + 0x20, context);
    w_u32(0x800AE130, context);
    parameter = gcl_get_option(0x62);
    if (parameter != 0)
    {
        w_u32(actor_address + 0xB0, 1);
        sub_800DB4A0(parameter, actor_address + 0xB4);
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
        sub_800DB4A0(parameter, actor_address + 0x78);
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
    result = sub_800DBCEC(actor_address);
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

uint32 sub_800DBCEC(uint32 actor_address)
{
    uint32 hash, texture, index, primitive, value, packet, result;

    FUNCTION_MARKER(0x800DBCEC, "s02b");
    hash = string_code(0x800E6B2C);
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

uint32 sub_800E4FE4(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800E4FE4, "s02b");
    actor_address = actor_new(5, 0x34);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E4DE8, 0x800E4E60, 0x800E6C64);
    if ((sint32)sub_800E4F14(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800E4D64(uint32 actor_address)
{
    uint32 parameter, value;

    FUNCTION_MARKER(0x800E4D64, "s02b");
    parameter = gcl_get_option(0x63);
    if (parameter == 0)
        return 0xFFFFFFFF;
    parameter = gcl_next_parameter();
    gcl_parameter_to_vector(parameter, actor_address + 0x20);
    parameter = gcl_next_parameter();
    gcl_parameter_to_vector(parameter, actor_address + 0x28);
    value = gcl_option_integer_or(0x61, 0x140);
    w_u32(actor_address + 0x30, value);
    value = sub_800DE28C(0x6D);
    w_u32(actor_address + 0x34, value);
    return 0;
}

uint32 sub_800E4F14(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 value, child;

    FUNCTION_MARKER(0x800E4F14, "s02b");
    (void)context;
    w_u32(actor_address + 0x20, argument);
    w_u32(actor_address + 0x28, 1);
    value = sub_800DE28C(0x74);
    w_u32(actor_address + 0x2C, value);
    value = sub_800DE28C(0x65);
    w_u32(actor_address + 0x30, value);
    child = actor_new(2, 0x40);
    w_u32(actor_address + 0x24, child);
    if (child == 0)
        return 0xFFFFFFFF;
    actor_set_named(child, 0x800E4C60, 0x800E4D54, 0x800E6C64);
    sub_800E4D64(child);
    w_u32(child + 0x38, actor_address + 0x2C);
    w_u32(child + 0x3C, actor_address + 0x28);
    w_u32(actor_address + 0x28, 0);
    return 0;
}

uint32 sub_800E4E60(uint32 actor_address)
{
    uint32 owned, child, flags, state, holder, object_address, value, result;

    FUNCTION_MARKER(0x800E4E60, "s02b");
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

uint32 sub_800E4DE8(uint32 actor_address)
{
    uint32 message_id, selection, result, procedure;

    FUNCTION_MARKER(0x800E4DE8, "s02b");
    message_id = r_u16(actor_address + 0x20);
    selection = sub_800DE3CC(message_id, 1, 0x800C5EA0);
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

uint32 sub_800DCFE0(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800DCFE0, "s02b");
    actor_address = actor_new(5, 0x2D8);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800DCC7C, 0x800DCCDC, 0x800E6B5C);
    if ((sint32)sub_800DCD28(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800DCC7C(uint32 actor_address)
{
    uint32 context;

    FUNCTION_MARKER(0x800DCC7C, "s02b");
    context = r_u32(actor_address + 0x158);
    w_u32(0x800AE130, context);
    sub_800DC8BC(actor_address);
    sub_8001C6F0(actor_address + 0x148, actor_address + 0x150);
    sub_80036B50(actor_address + 0x20);
    return sub_8001AF5C(actor_address + 0x148, actor_address + 0x104);
}

uint32 sub_800DCD28(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 map, parameter, index, header, route, count, points, destination;
    uint32 value, first, second, hash, object, primitive, texture, packet;
    sint32 route_count;

    FUNCTION_MARKER(0x800DCD28, "s02b");
    (void)argument;
    w_u32(actor_address + 0x158, context);
    map = sub_80033364(context);
    parameter = gcl_get_option(0x72);
    index = 0;
    if (parameter != 0)
        index = gcl_parameter_to_int(parameter);
    header = r_u32(map + 8);
    header = r_u32(header);
    route_count = r_s16(header + 0xE);
    if (route_count < (sint32)(index + 1))
        index = 0;
    route = r_u32(header + 0x18) + (index << 3);
    count = r_s16(route);
    w_u32(actor_address + 0x190, count);
    if ((sint32)count <= 0 || (sint32)count >= 0x20)
        return 0xFFFFFFFF;
    points = r_u32(route + 4);
    index = 0;
    destination = actor_address + 0x194;
    do
    {
        value = r_u16(points);
        w_u16(destination, value);
        value = r_u16(points + 4);
        w_u16(destination + 2, value);
        value = r_u16(points + 2);
        w_u16(destination + 4, value);
        points += 8;
        ++index;
        count = r_u32(actor_address + 0x190);
        destination += 8;
    } while ((sint32)index < (sint32)count);
    (void)r_u32(actor_address + 0x194);
    first = r_u32(actor_address + 0x194);
    (void)r_u32(actor_address + 0x198);
    second = r_u32(actor_address + 0x198);
    w_u32(actor_address + 0x148, first);
    w_u32(actor_address + 0x148, first);
    w_u32(actor_address + 0x14C, second);
    w_u32(actor_address + 0x14C, second);
    hash = string_code(0x800E6B4C);
    sub_800369B8(actor_address + 0x20, hash, 0x36D, 0);
    value = sub_80036DD0(actor_address + 0x20);
    set_character_object_context(actor_address + 0x20, actor_address + 0x104, value);
    object = r_u32(actor_address + 0x20);
    w_u16(object + 0x98, 0xC8);
    primitive = graphics_new_primitive(0x12, 1, 0, actor_address + 0x298, 0);
    if (primitive != 0)
    {
        graphics_queue_primitive(primitive);
        value = r_u32(0x800AE130);
        w_u16(primitive + 0x28, value);
    }
    w_u32(actor_address + 0x144, primitive);
    if (primitive != 0)
        w_u16(primitive + 0x2E, 0x1F4);
    hash = string_code(0x800E6B54);
    texture = find_texture(hash);
    if (texture == 0)
        return 0;
    primitive = r_u32(actor_address + 0x144);
    packet = r_u32(primitive + 0x40);
    sub_800355A8(packet, texture);
    primitive = r_u32(actor_address + 0x144);
    packet = r_u32(primitive + 0x44);
    sub_800355A8(packet, texture);
    primitive = r_u32(actor_address + 0x144);
    packet = r_u32(primitive + 0x40);
    w_u8(packet + 4, 0x50);
    primitive = r_u32(actor_address + 0x144);
    packet = r_u32(primitive + 0x40);
    w_u8(packet + 5, 0x50);
    primitive = r_u32(actor_address + 0x144);
    packet = r_u32(primitive + 0x40);
    w_u8(packet + 6, 0x50);
    primitive = r_u32(actor_address + 0x144);
    packet = r_u32(primitive + 0x44);
    w_u8(packet + 4, 0x50);
    primitive = r_u32(actor_address + 0x144);
    packet = r_u32(primitive + 0x44);
    w_u8(packet + 5, 0x50);
    primitive = r_u32(actor_address + 0x144);
    packet = r_u32(primitive + 0x44);
    w_u8(packet + 6, 0x50);
    w_u32(actor_address + 0x294, 1);
    w_u32(actor_address + 0x164, 1);
    w_u32(actor_address + 0x16C, 1);
    w_u32(actor_address + 0x168, 2);
    w_u32(actor_address + 0x180, 0);
    w_u32(actor_address + 0x160, 0);
    w_u32(actor_address + 0x170, 0);
    w_u32(actor_address + 0x174, 0xFFFFFFFF);
    w_u32(actor_address + 0x178, 0xFFFFFFFE);
    w_u32(actor_address + 0x17C, 0xFFFFFFFF);
    value = sub_800176AC(0x100);
    w_u32(actor_address + 0x180, value + 0x80);
    return 0;
}

uint32 sub_800E2808(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800E2808, "s02b");
    actor_address = actor_new(5, 0x1C8);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E2118, 0x800E2410, 0x800E6C14);
    if ((sint32)sub_800E24B8(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800E2410(uint32 actor_address)
{
    uint32 result;

    FUNCTION_MARKER(0x800E2410, "s02b");
    sub_800E2AA0(actor_address);
    result = sub_800E28F8(actor_address);
    sub_8002ECBC(r_u32(actor_address + 0x178), result);
    return sub_800E0E00(r_u32(actor_address + 0x28));
}

uint32 sub_800E2C0C(uint32 object_address, uint32 resource, uint32 flags)
{
    uint32 context, map, object;

    FUNCTION_MARKER(0x800E2C0C, "s02b");
    function_80016768(object_address, 0xE4);
    context = r_u32(0x800AE130);
    w_u32(object_address + 4, flags);
    w_u16(object_address + 0xC, context);
    map = sub_80033364(context);
    object = sub_800E2D10(resource, r_u32(map + 0xC));
    w_u32(object_address, object);
    return object;
}

uint32 sub_800E24B8(uint32 actor_address, uint32 argument, uint32 context)
{
    MATRIX matrix;
    uint16 first_point[4], second_point[4];
    uint32 map, value, parameter, hash, object, bounds, first, second, index, flag;
    sint32 half;

    FUNCTION_MARKER(0x800E24B8, "s02b");
    w_u32(0x800AE130, context);
    w_u32(actor_address + 0x20, context);
    w_u32(actor_address + 0x24, argument);
    w_u32(actor_address + 0x198, 0);
    map = sub_80033364(context);
    value = r_u32(map + 8);
    w_u32(actor_address + 0x10C, value);
    sub_800DE39C(0x70, actor_address + 0x160);
    sub_800DE39C(0x64, actor_address + 0x170);
    value = sub_800DE28C(0x61);
    w_u32(actor_address + 0x1AC, value);
    value = sub_800DE28C(0x72);
    w_u32(actor_address + 0x1A0, value);
    value = gcl_option_integer_or(0x73, 20);
    w_u32(actor_address + 0x194, value);
    value = sub_800DE28C(0x68);
    w_u32(actor_address + 0x190, value);
    value = sub_800DE28C(0x6F);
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
    sub_8001C6F0(actor_address + 0x160, actor_address + 0x170);
    hash = sub_800DE2F8(0x6D) & 0xFFFF;
    if (hash == 0)
        return 0xFFFFFFFF;
    sub_800E2C0C(actor_address + 0x28, hash, 0x57);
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
    sub_8001C6F0(actor_address + 0x160, actor_address + 0x170);
    ReadRotMatrix(&matrix);
    value = (uint32)(sint32)matrix.m[2][2];
    memcpy((uint8 *)&matrix + 16, &value, sizeof(value));
    first_point[3] = 0;
    second_point[3] = 0;
    value = r_u16(bounds + 0x3C);
    second_point[2] = (uint16)value;
    first_point[2] = (uint16)value;
    sub_800DE4BC(actor_address + 0x140, xport_host_ref(&matrix), xport_host_ref(first_point), xport_host_ref(second_point));
    value = r_u16(bounds + 0x30);
    second_point[2] = (uint16)value;
    first_point[2] = (uint16)value;
    sub_800DE4BC(actor_address + 0x150, xport_host_ref(&matrix), xport_host_ref(first_point), xport_host_ref(second_point));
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
    sub_800E2458(actor_address);
    object = r_u32(actor_address + 0x28);
    value = r_u32(actor_address + 0x1A0);
    w_u16(object + 0x98, value);
    return 0;
}

uint32 sub_800E2AF8(uint32 actor_address)
{
    uint32 position[2];
    uint16 delta[4];
    uint32 first, second, shift, value, result;

    FUNCTION_MARKER(0x800E2AF8, "s02b");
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

uint32 sub_800E2118(uint32 actor_address)
{
    uint32 message, context, state, flag, value, result, target, step, timer;
    uint32 automatic_closed, reached, in_progress, procedure, span, offset;
    sint32 half;

    FUNCTION_MARKER(0x800E2118, "s02b");
    automatic_closed = 0;
    reached = 0;
    in_progress = 0;
    value = r_u16(actor_address + 0x24);
    context = r_u32(actor_address + 0x20);
    w_u32(0x800AE130, context);
    message = sub_800DE3CC(value, 2, 0x800C5E94);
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
    sub_800E2AF8(actor_address);
    sub_8001C6F0(actor_address + 0x168, actor_address + 0x170);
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

uint32 sub_800E2458(uint32 actor_address)
{
    uint32 target_address;

    FUNCTION_MARKER(0x800E2458, "s02b");
    target_address = sub_8002EBF4();
    w_u32(actor_address + 0x178, target_address);
    if (!target_address)
        report_assertion(0x800E6C14, 253);
    return sub_8002F564(target_address, 8, 0, actor_address + 0x17C);
}

uint32 sub_800E2C74(uint32 resource, uint32 model_context, uint32 flags)
{
    uint32 key, resource_address, object_address;

    FUNCTION_MARKER(0x800E2C74, "s02b");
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

uint32 sub_800E2D10(uint32 resource, uint32 model_context)
{
    FUNCTION_MARKER(0x800E2D10, "s02b");
    return sub_800E2C74(resource, model_context, 0x57);
}

uint32 sub_800DAC28(uint32 actor_address)
{
    FUNCTION_MARKER(0x800DAC28, "s02b");
    return sub_800CB064(actor_address);
}

uint32 sub_800C91F8(uint32 actor_address, uint32 incoming_result)
{
    FUNCTION_MARKER(0x800C91F8, "s02b");
    return sub_800C6B5C(actor_address, incoming_result);
}

uint32 sub_800C8848(uint32 actor_address)
{
    uint32 count_word, message_address, code, pointer, offset, result;
    sint32 remaining;
    sint16 position[3];

    FUNCTION_MARKER(0x800C8848, "s02b");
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
            if (r_u32(0x800E6E7C + offset) == 2)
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

uint32 sub_800C8A68(uint32 actor_address)
{
    FUNCTION_MARKER(0x800C8A68, "s02b");
    sub_800C8848(actor_address);
    return sub_800C63C4(actor_address);
}
