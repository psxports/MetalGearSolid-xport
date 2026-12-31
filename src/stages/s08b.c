#include "s08b.h"
#include "../batch.h"
#include <stdlib.h>
#include <string.h>

uint32 sub_800E0564(uint32 option)
{
    FUNCTION_MARKER(0x800E0564, "s08b");
    return gcl_option_integer_or(option & 0xFF, 0);
}

uint32 sub_800E0588(uint32 option, uint32 default_value)
{
    uint32 parameter_address;

    FUNCTION_MARKER(0x800E0588, "s08b");
    parameter_address = gcl_get_option(option & 0xFF);
    if (parameter_address)
        return gcl_parameter_to_int(parameter_address) & 0xFFFF;
    return default_value & 0xFFFF;
}

uint32 sub_800E05D0(uint32 option)
{
    FUNCTION_MARKER(0x800E05D0, "s08b");
    return sub_800E0588(option & 0xFF, 0) & 0xFFFF;
}

uint32 sub_800E05F4(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address)
{
    uint32 parameter_address;

    FUNCTION_MARKER(0x800E05F4, "s08b");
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

uint32 sub_800E0674(uint32 option, uint32 vector_address)
{
    FUNCTION_MARKER(0x800E0674, "s08b");
    return sub_800E05F4(option & 0xFF, 0, 0, 0, vector_address);
}

uint32 sub_800E06A4(uint32 message_id, uint32 candidate_count, uint32 codes_address)
{
    uint32 message_storage;
    uint32 message_address;
    uint32 remaining;
    uint32 code;
    uint32 index;
    uint32 result;

    FUNCTION_MARKER(0x800E06A4, "s08b");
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
                w_u32(0x800E7634, r_u16(message_address + 6));
            }
        }
        --remaining;
        message_address += 20;
    }
    return result;
}

uint32 sub_800E0754(void)
{
    FUNCTION_MARKER(0x800E0754, "s08b");
    return r_u32(0x800E7634);
}

uint32 sub_800E0794(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address)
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

    FUNCTION_MARKER(0x800E0794, "s08b");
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

uint32 sub_800E0A54(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result)
{
    uint32 entry_address;
    uint32 index;
    uint32 resource_address;
    uint32 result;

    FUNCTION_MARKER(0x800E0A54, "s08b");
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

sint32 sub_800E19FC(uint32 actor_address, uint32 flags, uint32 duration)
{
    uint32 packets_address;
    uint32 draw_mode;
    uint32 first_word;
    uint32 second_word;
    uint32 third_word;
    uint32 fourth_word;
    uint32 brightness;

    FUNCTION_MARKER(0x800E19FC, "s08b");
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

uint32 sub_800E1770(uint32 actor_address)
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

    FUNCTION_MARKER(0x800E1770, "s08b");
    if (r_u32(0x800AE0A8) == 0)
    {
        message = sub_800E06A4(r_u16(actor_address + 0x20), 2, 0x800C5D8C);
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

uint32 sub_800E1B28(uint32 flags, uint32 duration)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800E1B28, "s08b");
    actor_address = actor_new(3, 60);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E1770, 0x800E19CC, 0x800E743C);
    if (sub_800E19FC(actor_address, flags, duration) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, 0x62FE);
    return actor_address;
}

uint32 sub_800E1BC8(uint32 message_id)
{
    uint32 actor_address;
    uint32 flags;
    uint32 duration;

    FUNCTION_MARKER(0x800E1BC8, "s08b");
    actor_address = actor_new(3, 60);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E1770, 0x800E19CC, 0x800E743C);
    flags = sub_800E0564(109);
    duration = sub_800E0564(115);
    if (sub_800E19FC(actor_address, flags, duration) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, message_id);
    return actor_address;
}

sint32 sub_800E2BCC(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 packets_address;
    uint32 source_address;
    uint32 destination_address;
    uint32 first_word, second_word, third_word, fourth_word;
    uint32 color;

    FUNCTION_MARKER(0x800E2BCC, "s08b");
    packets_address = allocate_heap2_block(224);
    w_u32(actor_address + 0x30, packets_address);
    if (packets_address == 0)
        report_assertion(0x800E7470, 195);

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

uint32 sub_800E2E98(uint32 time_value, uint32 enable_value)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800E2E98, "s08b");
    actor_address = actor_new(3, 84);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E27FC, 0x800E2B9C, 0x800E7470);
    if (sub_800E2BCC(actor_address, time_value, enable_value) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, 0x7A05);
    return actor_address;
}

uint32 sub_800E2F44(uint32 message_id)
{
    uint32 actor_address;
    uint32 time_value;
    uint32 enable_value;

    FUNCTION_MARKER(0x800E2F44, "s08b");
    actor_address = actor_new(3, 84);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E27FC, 0x800E2B9C, 0x800E7470);
    time_value = sub_800E0564(116);
    enable_value = sub_800E0564(101);
    if (sub_800E2BCC(actor_address, time_value, enable_value) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, message_id);
    return actor_address;
}

uint32 sub_800E27FC(uint32 actor_address)
{
    uint32 message, state, ordering_address, frame, packets_address;
    uint32 field_address, threshold, progress, product, divisor, brightness;
    uint32 colors[2];
    uint32 index, packet_address, packet_tag, head, linked, color, frame_offset;
    uint32 result, remaining;

    FUNCTION_MARKER(0x800E27FC, "s08b");
    if (r_u32(0x800AE0A8) == 0)
    {
        message = sub_800E06A4(r_u16(actor_address + 0x20), 2, 0x800C5D90);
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

uint32 sub_800D997C(uint32 unused_parameter, uint32 vector_address)
{
    uint32 count;
    uint32 parameter_address;

    FUNCTION_MARKER(0x800D997C, "s08b");
    count = 0;
    while ((parameter_address = gcl_next_parameter()) != 0)
    {
        gcl_parameter_to_vector(parameter_address, vector_address);
        vector_address += 8;
        ++count;
    }
    return count;
}

uint32 sub_800E3180(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800E3180, "s08b");
    actor_address = actor_new(5, 0x3C);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E2FF0, 0x800E3048, 0x800E747C);
    if ((sint32)sub_800E3070(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800E37B0(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800E37B0, "s08b");
    actor_address = actor_new(7, 0x40);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E3214, 0x800E351C, 0x800E7494);
    if ((sint32)sub_800E354C(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800E1E0C(uint32 actor_address)
{
    uint32 parameter, value, flags, count;

    FUNCTION_MARKER(0x800E1E0C, "s08b");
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

uint32 sub_800E1F0C(uint32 unused_argument, uint32 unused_context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800E1F0C, "s08b");
    actor_address = actor_new(2, 0x3C);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E1C74, 0x800E1DE8, 0x800E7448);
    if ((sint32)sub_800E1E0C(actor_address) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800E2460(uint32 actor_address, uint32 unused_argument, uint32 unused_context)
{
    uint32 count, allocation_size, records, cursor, remaining, parameter;
    uint32 x, y, value, texture;

    FUNCTION_MARKER(0x800E2460, "s08b");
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
        sub_800E1FA0(records, x, y, texture, texture);
        cursor += 0x84;
        records += 0x84;
    } while ((sint32)remaining > 0);
    return 0;
}

uint32 sub_800E2584(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800E2584, "s08b");
    actor_address = actor_new(3, 0x28);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E2374, 0x800E2430, 0x800E7468);
    if ((sint32)sub_800E2460(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800E1FA0(uint32 record_address, uint32 x, uint32 y, uint32 first_texture, uint32 second_texture)
{
    uint32 a, b, c, d, texture_page, offset;

    FUNCTION_MARKER(0x800E1FA0, "s08b");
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

uint32 sub_800E2374(uint32 actor_address)
{
    uint32 records, index, remaining, ordering_table, finished, state, count;

    FUNCTION_MARKER(0x800E2374, "s08b");
    records = r_u32(actor_address + 0x20);
    index = r_u32(0x800AE0A0);
    remaining = r_u32(actor_address + 0x24);
    ordering_table = r_u32(0x800B4358 + (index << 2));
    finished = 0;
    while ((sint32)remaining > 0)
    {
        sub_800E2184(ordering_table, records);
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

uint32 sub_800E2184(uint32 ordering_table, uint32 record_address)
{
    uint32 color, intensity, state, timer, delta, duration;
    uint32 index, packet, packet_color, tag, table_tag, result;

    FUNCTION_MARKER(0x800E2184, "s08b");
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

uint32 sub_800E2618(uint32 actor_address)
{
    uint32 index, record_address, ordering_table, state;

    FUNCTION_MARKER(0x800E2618, "s08b");
    index = r_u32(0x800AE0A0);
    record_address = r_u32(actor_address + 0x20);
    ordering_table = r_u32(0x800B4358 + (index << 2));
    sub_800E2184(ordering_table, record_address);
    state = r_u32(record_address + 0x70);
    if (state == 4)
        return request_actor_destruction(actor_address);
    return 4;
}

uint32 sub_800E26B0(uint32 x, uint32 y, uint32 delay, uint32 duration, uint32 first_texture, uint32 second_texture)
{
    uint32 actor_address, record_address;

    FUNCTION_MARKER(0x800E26B0, "s08b");
    actor_address = actor_new(3, 0x24);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E2618, 0x800E2680, 0x800E7468);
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
    sub_800E1FA0(record_address, x, y, first_texture, second_texture);
    return actor_address;
}

uint32 sub_800E27D4(uint32 x, uint32 y, uint32 delay, uint32 duration, uint32 texture)
{
    FUNCTION_MARKER(0x800E27D4, "s08b");
    return sub_800E26B0(x, y, delay, duration, texture, texture);
}

uint32 sub_800E43B4(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800E43B4, "s08b");
    actor_address = actor_new(5, 0x34);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E41B8, 0x800E4230, 0x800E74B4);
    if ((sint32)sub_800E42E4(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800E4134(uint32 actor_address)
{
    uint32 parameter, value;

    FUNCTION_MARKER(0x800E4134, "s08b");
    parameter = gcl_get_option(0x63);
    if (parameter == 0)
        return 0xFFFFFFFF;
    parameter = gcl_next_parameter();
    gcl_parameter_to_vector(parameter, actor_address + 0x20);
    parameter = gcl_next_parameter();
    gcl_parameter_to_vector(parameter, actor_address + 0x28);
    value = gcl_option_integer_or(0x61, 0x140);
    w_u32(actor_address + 0x30, value);
    value = sub_800E0564(0x6D);
    w_u32(actor_address + 0x34, value);
    return 0;
}

uint32 sub_800E42E4(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 value, child;

    FUNCTION_MARKER(0x800E42E4, "s08b");
    (void)context;
    w_u32(actor_address + 0x20, argument);
    w_u32(actor_address + 0x28, 1);
    value = sub_800E0564(0x74);
    w_u32(actor_address + 0x2C, value);
    value = sub_800E0564(0x65);
    w_u32(actor_address + 0x30, value);
    child = actor_new(2, 0x40);
    w_u32(actor_address + 0x24, child);
    if (child == 0)
        return 0xFFFFFFFF;
    actor_set_named(child, 0x800E4030, 0x800E4124, 0x800E74B4);
    sub_800E4134(child);
    w_u32(child + 0x38, actor_address + 0x2C);
    w_u32(child + 0x3C, actor_address + 0x28);
    w_u32(actor_address + 0x28, 0);
    return 0;
}

uint32 sub_800E4230(uint32 actor_address)
{
    uint32 owned, child, flags, state, holder, object_address, value, result;

    FUNCTION_MARKER(0x800E4230, "s08b");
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

uint32 sub_800E41B8(uint32 actor_address)
{
    uint32 message_id, selection, result, procedure;

    FUNCTION_MARKER(0x800E41B8, "s08b");
    message_id = r_u16(actor_address + 0x20);
    selection = sub_800E06A4(message_id, 1, 0x800C5D98);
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

uint32 sub_800E4A0C(uint32 resource, uint32 model_context, uint32 flags)
{
    uint32 key, resource_address, object_address;

    FUNCTION_MARKER(0x800E4A0C, "s08b");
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

uint32 sub_800E4AA8(uint32 resource, uint32 model_context)
{
    FUNCTION_MARKER(0x800E4AA8, "s08b");
    return sub_800E4A0C(resource, model_context, 0x57);
}

uint32 sub_800DAEB0(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800DAEB0, "s08b");
    actor_address = actor_new(4, 0x3C0);
    if (!actor_address)
        return 0;
    actor_set_named(actor_address, 0x800DA3FC, 0x800DA9F8, 0x800E7338);
    if ((sint32)sub_800DAB08(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800DAB08(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 parameter_address, value;

    FUNCTION_MARKER(0x800DAB08, "s08b");
    w_u32(actor_address + 0x3B0, 0);
    w_u32(actor_address + 0x48, 0);
    w_u32(actor_address + 0x3AC, 0xFF);
    w_u32(actor_address + 0x24, argument);
    w_u32(actor_address + 0x20, context);
    w_u32(0x800AE130, context);
    parameter_address = gcl_get_option(0x62);
    if (!parameter_address)
        return 0xFFFFFFFF;
    sub_800D997C(parameter_address, actor_address + 0x34);
    parameter_address = gcl_get_option(0x68);
    if (parameter_address)
        value = sub_800219DC(parameter_address);
    else
        value = 0;
    w_u32(actor_address + 0x44, value);
    value = sub_800DAA38(actor_address);
    return (sint32)value < 0 ? 0xFFFFFFFF : 0;
}

uint32 sub_800D9A80(uint32 actor_address, uint32 packet_address, uint32 count, uint32 texture_address, uint32 incoming_result)
{
    uint32 remaining, x, width, y, height, right, bottom, clut, result;

    FUNCTION_MARKER(0x800D9A80, "s08b");
    remaining = count - 1;
    if ((sint32)remaining < 0)
        return incoming_result;
    do
    {
        w_u8(packet_address + 3, 9);
        w_u8(packet_address + 7, 0x2E);
        if (r_u32(actor_address + 0x3BC) == 1)
        {
            w_u8(packet_address + 4, 150);
            w_u8(packet_address + 5, 150);
            w_u8(packet_address + 6, 250);
        }
        else
        {
            w_u8(packet_address + 4, 80);
            w_u8(packet_address + 5, 80);
            w_u8(packet_address + 6, 80);
        }
        x = r_u8(texture_address + 8);
        width = r_u8(texture_address + 10);
        y = r_u8(texture_address + 9);
        height = r_u8(texture_address + 11);
        right = x + width;
        w_u8(packet_address + 13, y);
        w_u8(packet_address + 21, y);
        bottom = y + height;
        w_u8(packet_address + 12, x);
        w_u8(packet_address + 20, right);
        w_u8(packet_address + 28, x);
        w_u8(packet_address + 29, bottom);
        w_u8(packet_address + 36, right);
        w_u8(packet_address + 37, bottom);
        result = r_u16(texture_address + 4);
        --remaining;
        w_u16(packet_address + 22, result);
        result = r_u16(packet_address + 22);
        clut = r_u16(texture_address + 6);
        result |= 0x20;
        w_u16(packet_address + 14, clut);
        w_u16(packet_address + 22, result);
        packet_address += 0x28;
    } while ((sint32)remaining >= 0);
    return result;
}

uint32 sub_800DAA38(uint32 actor_address)
{
    uint32 texture_address, primitive_address, packet_address, result;

    FUNCTION_MARKER(0x800DAA38, "s08b");
    texture_address = sub_8001E310(string_code(0x800E7330));
    if (!texture_address)
        return 0xFFFFFFFF;
    primitive_address = sub_8001C50C(18, 17, 0, actor_address + 0xD4, 0);
    if (primitive_address)
    {
        sub_800189C0(primitive_address);
        w_u16(primitive_address + 0x28, r_u32(0x800AE130));
    }
    w_u32(actor_address + 0x30, primitive_address);
    if (!primitive_address)
        return 0xFFFFFFFF;
    packet_address = r_u32(primitive_address + 0x40);
    w_u16(primitive_address + 0x2E, 200);
    result = sub_800D9A80(actor_address, packet_address, 17, texture_address, 200);
    packet_address = r_u32(primitive_address + 0x44);
    sub_800D9A80(actor_address, packet_address, 17, texture_address, result);
    return 0;
}

uint32 sub_800D9B40(uint32 actor_address, uint32 first_address, uint32 second_address)
{
    uint32 mode, index, value, group, word;
    uint32 source_address, destination_address, address, left_address;
    uint32 lane, right, mask, values[2];
    sint32 upper, lower;

    FUNCTION_MARKER(0x800D9B40, "s08b");
    mode = r_u32(actor_address + 0x3BC);
    for (index = 0; index < 5; ++index)
    {
        if (mode == 1)
        {
            value = sub_800176DC(32);
            value += r_u32(actor_address + 0x3B8);
        }
        else
            value = sub_800176AC(4096);
        w_u16(actor_address + 0x31C + index * 8, value);
        value = sub_800176AC(4096);
        w_u16(actor_address + 0x33E + index * 8, value);
        value = sub_800176AC(4096);
        w_u32(actor_address + 0x360 + index * 16, value);
    }
    upper = r_s16(actor_address + 0x34E);
    lower = r_s16(actor_address + 0x346);
    if (upper < lower)
        w_u16(actor_address + 0x346, upper);
    upper = r_s16(actor_address + 0x356);
    lower = r_s16(actor_address + 0x346);
    if (upper < lower)
        w_u16(actor_address + 0x346, upper);
    upper = r_s16(actor_address + 0x356);
    lower = r_s16(actor_address + 0x34E);
    if (upper < lower)
        w_u16(actor_address + 0x34E, upper);
    for (group = 0; group < 4; ++group)
    {
        if (group == 0)
        {
            source_address = first_address;
            destination_address = actor_address + 0x2F4;
        }
        else if (group == 1)
        {
            source_address = second_address;
            destination_address = actor_address + 0x2FC;
        }
        else if (group == 2)
        {
            source_address = actor_address + 0x2F4;
            destination_address = actor_address + 0x4C;
        }
        else
        {
            source_address = actor_address + 0x2FC;
            destination_address = actor_address + 0xCC;
        }
        for (word = 0; word < 2; ++word)
        {
            address = source_address + word * 4;
            left_address = address + 3;
            lane = left_address & 3;
            value = r_masked_u32(left_address & 0xFFFFFFFC, (1 << (lane + 1)) - 1);
            value <<= (3 - lane) * 8;
            lane = address & 3;
            right = r_masked_u32(address & 0xFFFFFFFC, (0xF << lane) & 0xF);
            mask = 0xFFFFFFFF >> (lane * 8);
            values[word] = (value & ~mask) | (right >> (lane * 8));
        }
        for (word = 0; word < 2; ++word)
        {
            address = destination_address + word * 4;
            left_address = address + 3;
            lane = left_address & 3;
            w_masked_u32(left_address & 0xFFFFFFFC, values[word] >> ((3 - lane) * 8), (1 << (lane + 1)) - 1);
            lane = address & 3;
            w_masked_u32(address & 0xFFFFFFFC, values[word] << (lane * 8), (0xF << lane) & 0xF);
        }
    }
    w_u16(actor_address + 0x33E, 0);
    w_u16(actor_address + 0x35E, 0x1000);
    w_u32(actor_address + 0x360, 0);
    w_u32(actor_address + 0x3A0, 0);
    return 0x1000;
}

uint32 sub_800D9D20(uint32 actor_address)
{
    uint32 endpoint, random_fraction, height_fraction, product, z_product;
    uint32 output_address, group, word, source_address, destination_address;
    uint32 address, left_address, lane, value, right, mask, values[2];
    sint32 upper, lower, lower_z, upper_z, delta;

    FUNCTION_MARKER(0x800D9D20, "s08b");
    for (endpoint = 0; endpoint < 2; ++endpoint)
    {
        output_address = actor_address + 0x2F4 + endpoint * 8;
        random_fraction = sub_800176AC(256);
        upper = r_s16(actor_address + 0x3C);
        lower = r_s16(actor_address + 0x34);
        product = (uint32)(upper - lower) * random_fraction;
        delta = (sint32)product >> 8;
        w_u16(output_address, lower + delta);
        height_fraction = sub_800176AC(256);
        product = r_u32(actor_address + 0x44) * height_fraction;
        lower_z = r_s16(actor_address + 0x38);
        upper_z = r_s16(actor_address + 0x40);
        z_product = (uint32)(upper_z - lower_z) * random_fraction;
        value = r_u16(actor_address + 0x36);
        delta = (sint32)product >> 8;
        w_u16(output_address + 2, value + delta);
        delta = (sint32)z_product >> 8;
        w_u16(output_address + 4, lower_z + delta);
    }
    for (group = 0; group < 2; ++group)
    {
        source_address = actor_address + 0x2F4 + group * 8;
        destination_address = actor_address + 0x304 + group * 8;
        for (word = 0; word < 2; ++word)
        {
            address = source_address + word * 4;
            left_address = address + 3;
            lane = left_address & 3;
            value = r_masked_u32(left_address & 0xFFFFFFFC, (1 << (lane + 1)) - 1);
            value <<= (3 - lane) * 8;
            lane = address & 3;
            right = r_masked_u32(address & 0xFFFFFFFC, (0xF << lane) & 0xF);
            mask = 0xFFFFFFFF >> (lane * 8);
            values[word] = (value & ~mask) | (right >> (lane * 8));
        }
        for (word = 0; word < 2; ++word)
        {
            address = destination_address + word * 4;
            left_address = address + 3;
            lane = left_address & 3;
            w_masked_u32(left_address & 0xFFFFFFFC, values[word] >> ((3 - lane) * 8), (1 << (lane + 1)) - 1);
            lane = address & 3;
            w_masked_u32(address & 0xFFFFFFFC, values[word] << (lane * 8), (0xF << lane) & 0xF);
        }
    }
    return sub_800D9B40(actor_address, actor_address + 0x304, actor_address + 0x30C);
}

uint32 sub_800C94DC(uint32 actor_address)
{
    FUNCTION_MARKER(0x800C94DC, "s08b");
    return sub_800CB064(actor_address);
}

uint32 sub_800D8D04(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D8D04, "s08b");
    actor_address = actor_new(5, 0x54);
    if (!actor_address)
        return 0;
    actor_set_named(actor_address, 0x800D8A88, 0x800D8AD0, 0x800E72E0);
    if ((sint32)sub_800D8B9C(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800E4978(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800E4978, "s08b");
    actor_address = actor_new(5, 0xB0);
    if (!actor_address)
        return 0;
    actor_set_named(actor_address, 0x800E44BC, 0x800E45C0, 0x800E74C0);
    if ((sint32)sub_800E468C(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D8B9C(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 word0, word1, word2, word3, primitive_address, texture_address, packet_address;

    FUNCTION_MARKER(0x800D8B9C, "s08b");
    /* preserve the aligned lwl/lwr pairs before writing the actor */
    word0 = r_u32(0x800E72C8);
    word0 = r_u32(0x800E72C8);
    word1 = r_u32(0x800E72CC);
    word1 = r_u32(0x800E72CC);
    word2 = r_u32(0x800E72D0);
    word2 = r_u32(0x800E72D0);
    word3 = r_u32(0x800E72D4);
    word3 = r_u32(0x800E72D4);
    w_u32(actor_address + 0x24, argument);
    w_u32(actor_address + 0x44, context);
    /* each aligned swl/swr pair writes the complete word twice */
    w_u32(actor_address + 0x28, word0);
    w_u32(actor_address + 0x28, word0);
    w_u32(actor_address + 0x2C, word1);
    w_u32(actor_address + 0x2C, word1);
    w_u32(actor_address + 0x30, word2);
    w_u32(actor_address + 0x30, word2);
    w_u32(actor_address + 0x34, word3);
    w_u32(actor_address + 0x34, word3);
    primitive_address = graphics_new_primitive(0x412, 1, 0, actor_address + 0x30, actor_address + 0x28);
    if (primitive_address) {
        sub_800189C0(primitive_address);
        word0 = r_u32(0x800AE130);
        w_u16(primitive_address + 0x28, word0);
    }
    w_u32(actor_address + 0x20, primitive_address);
    if (!primitive_address) {
        return 0xFFFFFFFF;
    }
    w_u16(primitive_address + 0x2E, 0xFA);
    w_u32(primitive_address + 0x20, argument);
    texture_address = string_code(0x800E72D8);
    texture_address = sub_8001E310(texture_address);
    w_u32(actor_address + 0x50, texture_address);
    if (!texture_address) {
        return 0xFFFFFFFF;
    }
    packet_address = r_u32(primitive_address + 0x40);
    sub_800D8B10(packet_address, texture_address);
    packet_address = r_u32(primitive_address + 0x44);
    sub_800D8B10(packet_address, texture_address);
    return 0;
}

uint32 sub_800D86E8(uint32 first_parameter, uint32 second_parameter, uint32 third_parameter)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D86E8, "s08b");
    actor_address = actor_new(5, 0x1580);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D8584, 0x800D85C8, 0x800E72BC);
    if ((sint32)sub_800D85E8(actor_address, first_parameter, second_parameter, third_parameter) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800DB018(uint32 position_address, uint32 direction_address, uint32 parameter)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800DB018, "s08b");
    actor_address = actor_new(4, 0x3C0);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800DA3FC, 0x800DA9F8, 0x800E7338);
    if ((sint32)sub_800DAD10(actor_address, position_address, direction_address, parameter) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800DD254(uint32 position_address, uint32 direction_address, uint32 parameter)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800DD254, "s08b");
    actor_address = actor_new(4, 0x3C4);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800DCDF4, 0x800DD0D0, 0x800E7374);
    if ((sint32)sub_800DD1E0(actor_address, position_address, direction_address, parameter) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800E4AC8(uint32 resource, uint32 model_context)
{
    FUNCTION_MARKER(0x800E4AC8, "s08b");
    set_transform_matrix(xport_guest_ref(0x8009FB84));
    return sub_800E4AA8(resource, model_context);
}

uint32 sub_800C8678(uint32 actor_address)
{
    FUNCTION_MARKER(0x800C8678, "s08b");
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

uint32 sub_800C87AC(uint32 actor_address)
{
    FUNCTION_MARKER(0x800C87AC, "s08b");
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

uint32 sub_800C8870(uint32 actor_address)
{
    FUNCTION_MARKER(0x800C8870, "s08b");
    sub_800C8678(actor_address);
    sub_800D55D4(actor_address);
    sub_800C87AC(actor_address);
    if (sub_80027864(actor_address, r_u32(actor_address + 0x14C), 0x3223)) {
        return request_actor_destruction(actor_address);
    }
    return 0;
}

uint32 sub_800C88C8(uint32 actor_address)
{
    FUNCTION_MARKER(0x800C88C8, "s08b");
    preserve_result(0);
    w_u32(r_u32(actor_address + 0x20) + 0x28, 0x57);
    return release_character_object(actor_address + 0x20, 0x57);
}

static uint32 sub_800C8910(uint32 actor_address, XportMemoryRef position_ref, XportMemoryRef rotation_ref, sint32 mode, uint32 context)
{
    FUNCTION_MARKER(0x800C8910, "s08b");
    uint8 position[8];
    VECTOR scale;
    uint32 resource_hash = mode;
    if (!xport_guest_copy(xport_host_ref(position), position_ref, sizeof(position))) {
        abort();
    }
    if (mode == 0) {
        resource_hash = string_code(0x800E68FC);
        uint16 y;
        memcpy(&y, position + 2, sizeof(y));
        y += 200;
        memcpy(position + 2, &y, sizeof(y));
        scale.vx = 0x2000;
        scale.vy = 0x4000;
        scale.vz = 0x2000;
    } else {
        if (mode == 1) {
            resource_hash = string_code(0x800E6904);
        } else if (mode == 2) {
            resource_hash = string_code(0x800E690C);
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

sint32 sub_800C951C(void)
{
    FUNCTION_MARKER(0x800C951C, "s08b");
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

uint32 sub_800C959C(uint32 actor_address)
{
    FUNCTION_MARKER(0x800C959C, "s08b");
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
    sint32 mode = sub_800C951C();
    if (mode < 0) {
        return mode;
    }
    uint32 mode_offset = mode * 4;
    sint32 index = sub_800C94DC(actor_address);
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

uint32 sub_800C9758(uint32 actor_address)
{
    FUNCTION_MARKER(0x800C9758, "s08b");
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

uint32 sub_800C99D0(void)
{
    FUNCTION_MARKER(0x800C99D0, "s08b");
    uint32 actor_address = actor_new(4, 0xA4);
    if (!actor_address) {
        return 0;
    }
    actor_set_named(actor_address, 0x800C959C, 0x800C9750, 0x800E6978);
    if ((sint32)sub_800C9758(actor_address) < 0) {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800CB414(uint32 unused_argument, uint32 output_address)
{
    uint32 count, parameter_address, value;

    FUNCTION_MARKER(0x800CB414, "s08b");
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

uint32 sub_800CB354(uint32 unused_argument, uint32 output_address)
{
    uint32 count, parameter_address, value;

    FUNCTION_MARKER(0x800CB354, "s08b");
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

static uint32 sub_800DF724(uint32 argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800DF724, "s08b");
    actor_address = actor_new(5, 0x1AC);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800DF540, 0x800DF5F0, 0x800E73C0);
    if ((sint32)sub_800DF630(actor_address, argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800E049C(uint32 argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800E049C, "s08b");
    actor_address = actor_new(5, 0x39C);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800E01A4, 0x800E02A4, 0x800E7424);
    if ((sint32)sub_800E02E4(actor_address, argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800E12A4(uint32 first_argument, uint32 second_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800E12A4, "s08b");
    actor_address = actor_new(3, 0x88);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800E0FF8, 0x800E11A8, 0x800E7430);
    if ((sint32)sub_800E11DC(actor_address, first_argument, second_argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, second_argument);
    w_u32(actor_address + 0x24, first_argument);
    return actor_address;
}

static uint32 sub_800D9534(uint32 first_packet, uint32 second_packet, uint32 count, uint32 texture_address, uint32 mode)
{
    uint32 remaining, result, blue_mode;
    uint32 u, width, v, height, right, bottom, page;

    FUNCTION_MARKER(0x800D9534, "s08b");
    remaining = count - 1;
    result = mode - 2;
    if ((sint32)remaining < 0)
    {
        return result;
    }
    blue_mode = result < 2 || mode - 4 < 2;
    do
    {
        w_u8(first_packet + 3, 9);
        w_u8(first_packet + 7, 0x2E);
        w_u8(second_packet + 3, 9);
        w_u8(second_packet + 7, 0x2E);
        u = r_u8(texture_address + 8);
        width = r_u8(texture_address + 0xA);
        v = r_u8(texture_address + 9);
        height = r_u8(texture_address + 0xB);
        right = u + width;
        w_u8(first_packet + 0xD, v);
        w_u8(first_packet + 0x15, v);
        bottom = v + height;
        w_u8(first_packet + 0xC, u);
        w_u8(first_packet + 0x14, right);
        w_u8(first_packet + 0x1C, u);
        w_u8(first_packet + 0x1D, bottom);
        w_u8(first_packet + 0x24, right);
        w_u8(first_packet + 0x25, bottom);
        page = r_u16(texture_address + 4);
        w_u16(first_packet + 0x16, page);
        result = r_u16(texture_address + 6);
        w_u16(first_packet + 0xE, result);
        u = r_u8(texture_address + 8);
        width = r_u8(texture_address + 0xA);
        v = r_u8(texture_address + 9);
        height = r_u8(texture_address + 0xB);
        right = u + width;
        w_u8(second_packet + 0xD, v);
        w_u8(second_packet + 0x15, v);
        bottom = v + height;
        w_u8(second_packet + 0xC, u);
        w_u8(second_packet + 0x14, right);
        w_u8(second_packet + 0x1C, u);
        w_u8(second_packet + 0x1D, bottom);
        w_u8(second_packet + 0x24, right);
        w_u8(second_packet + 0x25, bottom);
        page = r_u16(texture_address + 4);
        w_u16(second_packet + 0x16, page);
        result = r_u16(texture_address + 6);
        w_u16(second_packet + 0xE, result);
        if (blue_mode)
        {
            w_u8(first_packet + 4, 0);
            w_u8(first_packet + 5, 0);
            w_u8(first_packet + 6, 0x20);
            w_u8(second_packet + 4, 0);
            w_u8(second_packet + 5, 0);
            w_u8(second_packet + 6, 0x20);
        }
        else
        {
            w_u8(first_packet + 4, 0x5A);
            w_u8(first_packet + 5, 0x80);
            w_u8(first_packet + 6, 0x80);
            w_u8(second_packet + 4, 0x5A);
            w_u8(second_packet + 5, 0x80);
            w_u8(second_packet + 6, 0x80);
        }
        first_packet += 0x28;
        remaining -= 1;
        second_packet += 0x28;
    } while ((sint32)remaining >= 0);
    return result;
}

uint32 sub_800E2FF0(uint32 actor_address)
{
    uint32 message_id, state, result;

    FUNCTION_MARKER(0x800E2FF0, "s08b");
    message_id = r_u16(actor_address + 0x24);
    state = r_u32(actor_address + 0x20);
    w_u32(0x800AE130, state);
    result = sub_800E06A4(message_id, 2, 0x800C5D94);
    if (result == 1)
    {
        return request_actor_destruction(actor_address);
    }
    return result;
}

static uint32 sub_800C8294_s08b(uint32 first_argument, uint32 second_argument)
{
    uint32 actor_address, saved_context, columns, rows;

    FUNCTION_MARKER(0x800C8294, "s08b");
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
    actor_set_named(actor_address, 0x800C7ED4, 0x800C7F24, 0x800E6824);
    if (!sub_800C8054(actor_address, second_argument, first_argument, columns, rows))
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800C7BB0(uint32 actor_address, uint32 identifier)
{
    uint32 record_address, next_address, tag, length;

    FUNCTION_MARKER(0x800C7BB0, "s08b");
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
        report_assertion(0x800E6824, 0x59);
    }
    return 0;
}

uint32 sub_800C7C34(uint32 actor_address, uint32 identifier)
{
    uint32 record_address;

    FUNCTION_MARKER(0x800C7C34, "s08b");
    record_address = sub_800C7BB0(actor_address, identifier);
    w_u32(actor_address + 0x38, record_address);
    w_u32(actor_address + 0x3C, record_address);
    w_u32(actor_address + 0x30, 0);
    w_u16(actor_address + 0x2A, 0xFFFF);
    return 0xFFFFFFFF;
}

uint32 sub_800C7ED4(uint32 actor_address)
{
    uint32 result;

    FUNCTION_MARKER(0x800C7ED4, "s08b");
    sub_800C7C70(actor_address);
    result = r_u32(actor_address + 0x30);
    if ((sint32)result < 0)
    {
        return result;
    }
    if (!result)
    {
        return sub_800C7D40(actor_address);
    }
    result -= 1;
    w_u32(actor_address + 0x30, result);
    return result;
}

uint32 sub_800C9B08(uint32 actor_address)
{
    uint32 buffer_index, object_address, owner_address, mode, packet_base;
    uint32 iteration, ring_index, packet_address;
    sint32 base_red, base_green, base_blue, red, green, blue;

    FUNCTION_MARKER(0x800C9B08, "s08b");
    buffer_index = r_u32(0x800AE0A0);
    object_address = r_u32(actor_address + 0x24);
    owner_address = r_u32(actor_address + 0x40);
    mode = r_u32(owner_address);
    packet_base = r_u32(object_address + (buffer_index << 2) + 0x40);
    if (mode == 2)
    {
        base_red = 0x37;
        base_green = 0xC0;
        base_blue = 0x9B;
    }
    else
    {
        base_red = 0x1C;
        base_green = 0x60;
        base_blue = 0x4E;
    }
    for (iteration = 0; iteration < 8; ++iteration)
    {
        ring_index = r_u32(actor_address + 0x148) - iteration;
        if ((sint32)ring_index < 0)
        {
            ring_index += 8;
        }
        packet_address = packet_base + ring_index * 0x34;
        red = base_red - (sint32)(iteration * 0x20);
        green = base_green - (sint32)(iteration * 0x20);
        blue = base_blue - (sint32)(iteration * 0x20);
        if (red < 0)
        {
            red = 0;
        }
        if (green < 0)
        {
            green = 0;
        }
        if (blue < 0)
        {
            blue = 0;
        }
        w_u8(packet_address + 4, (uint32)red);
        w_u8(packet_address + 5, (uint32)green);
        w_u8(packet_address + 6, (uint32)blue);
        w_u8(packet_address + 0x10, 0);
        w_u8(packet_address + 0x11, 0);
        w_u8(packet_address + 0x12, 0);
        red = base_red - (sint32)((iteration + 1) * 0x20);
        green = base_green - (sint32)((iteration + 1) * 0x20);
        blue = base_blue - (sint32)((iteration + 1) * 0x20);
        if (red < 0)
        {
            red = 0;
        }
        if (green < 0)
        {
            green = 0;
        }
        if (blue < 0)
        {
            blue = 0;
        }
        w_u8(packet_address + 0x1C, (uint32)red);
        w_u8(packet_address + 0x1D, (uint32)green);
        w_u8(packet_address + 0x1E, (uint32)blue);
        w_u8(packet_address + 0x28, 0);
        w_u8(packet_address + 0x29, 0);
        w_u8(packet_address + 0x2A, 0);
    }
    return 0;
}

static uint32 sub_800D3FFC(uint32 actor_address)
{
    uint32 next;

    FUNCTION_MARKER(0x800D3FFC, "s08b");
    next = r_u32(actor_address + 0x19D0);
    w_u32(actor_address + 0x19B0, 0x00000014);
    next += 1;
    w_u32(actor_address + 0x19D0, next);
    if (next == 1)
    {
        return 0;
    }
    if ((sint32)next >= 0x12D)
    {
        return 1;
    }
    return r_u32(actor_address + 0x19A8);
}

uint32 sub_800D3EE0(uint32 actor_address)
{
    uint32 next;

    FUNCTION_MARKER(0x800D3EE0, "s08b");
    next = r_u32(actor_address + 0x19D0);
    w_u32(actor_address + 0x19B0, 0x00000010);
    next += 1;
    w_u32(actor_address + 0x19D0, next);
    if (next == 1)
    {
        return 0;
    }
    if ((sint32)next >= 0x12D)
    {
        return 1;
    }
    return r_u32(actor_address + 0x19A8);
}

uint32 sub_800D3F1C(uint32 actor_address)
{
    uint32 next;

    FUNCTION_MARKER(0x800D3F1C, "s08b");
    next = r_u32(actor_address + 0x19D0);
    w_u32(actor_address + 0x19B0, 0x00000011);
    next += 1;
    w_u32(actor_address + 0x19D0, next);
    if (next == 1)
    {
        return 0;
    }
    if ((sint32)next >= 0x12D)
    {
        return 1;
    }
    return r_u32(actor_address + 0x19A8);
}

uint32 sub_800C7C70(uint32 actor_address)
{
    uint32 message_words[2];
    uint32 result, count, message_address, opcode;

    FUNCTION_MARKER(0x800C7C70, "s08b");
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
            sub_800C7C34(actor_address, r_u16(message_address + 6));
        }
        else if (opcode == 0x0E4E)
        {
            sub_800C7958(actor_address, r_u16(message_address + 6));
            w_u32(actor_address + 0x3C, 0);
        }
        else if (opcode == 0xC927)
        {
            sub_800C7958(actor_address, 0);
            w_u32(actor_address + 0x3C, 0);
        }
        result = message_words[0] + 0x14;
        count -= 1;
        message_words[0] = result;
    } while ((sint32)count > 0);
    return result;
}

uint32 sub_800C9044(uint32 actor_address)
{
    uint32 object_address, mesh_address, flags;

    FUNCTION_MARKER(0x800C9044, "s08b");
    object_address = r_u32(actor_address + 0x20);
    mesh_address = r_u32(object_address);
    flags = r_u32(mesh_address + 0x28);
    if (flags & 0x80)
    {
        object_address = r_u32(actor_address + 0x24);
        flags = r_u32(object_address + 0x24) | 0x100;
        w_u32(object_address + 0x24, flags);
        return flags;
    }
    object_address = r_u32(actor_address + 0x24);
    flags = r_u32(object_address + 0x24) & 0xFFFFFEFF;
    w_u32(object_address + 0x24, flags);
    sub_800C8D5C(actor_address);
    return sub_800C8F8C(actor_address);
}

uint32 sub_800DBA64(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument)
{
    uint32 allocation, mode, packets_address, value;

    FUNCTION_MARKER(0x800DBA64, "s08b");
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
    sub_800DB310_s08b(packets_address, actor_address, 1, 0, mode, 1);
    packets_address = r_u32(actor_address + 0x34);
    sub_800DB310_s08b(packets_address, actor_address, 1, 1, mode, 1);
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

static uint32 sub_800DBB80(uint32 first_argument, uint32 second_argument, uint32 third_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800DBB80, "s08b");
    actor_address = actor_new(7, 0x80);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800DB8C8, 0x800DBA34, 0x800E7344);
    if ((sint32)sub_800DBA64(actor_address, first_argument, second_argument, third_argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, 0xFFFFFFFF);
    return actor_address;
}

static uint32 sub_800DBC30_s08b(uint32 saved_argument)
{
    uint32 actor_address, option_address, first_argument, second_argument, third_argument;

    FUNCTION_MARKER(0x800DBC30, "s08b");
    first_argument = 0;
    second_argument = 0;
    third_argument = 0;
    actor_address = actor_new(7, 0x80);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800DB8C8, 0x800DBA34, 0x800E7344);
    option_address = gcl_get_option(100);
    if (option_address)
    {
        first_argument = sub_800219DC(option_address);
        second_argument = sub_800219DC(option_address);
        third_argument = sub_800219DC(option_address);
    }
    if ((sint32)sub_800DBA64(actor_address, first_argument, second_argument, third_argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, saved_argument);
    return actor_address;
}

uint32 sub_800D98C8(uint32 first_argument, uint32 second_argument, uint32 third_argument, uint32 fourth_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D98C8, "s08b");
    actor_address = actor_new(7, 0x98);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D8DD8, 0x800D8D98, 0x800E7314);
    if ((sint32)sub_800D985C(actor_address, first_argument, second_argument, third_argument, fourth_argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800DB0BC(uint32 first_argument, uint32 second_argument, uint32 third_argument, uint32 fourth_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800DB0BC, "s08b");
    actor_address = actor_new(4, 0x3C0);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800DA3FC, 0x800DA9F8, 0x800E7338);
    if ((sint32)sub_800DADDC(actor_address, first_argument, second_argument, third_argument, fourth_argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

static uint32 sub_800C910C_s08b(uint32 actor_address, uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue)
{
    uint32 primitive_address, state, code, texture_address, slot_address, packet_address;
    uint32 index, u, width, v, height, right, bottom, attribute, vertex_address;
    uint32 address, left_address, lane, left_word, right_word, mask, first_word, second_word;

    FUNCTION_MARKER(0x800C910C, "s08b");
    primitive_address = sub_8001C50C(0x12, 1, 0, actor_address + 0x28, 0);
    if (primitive_address)
    {
        sub_800189C0(primitive_address);
        state = r_u32(0x800AE130);
        w_u16(primitive_address + 0x28, state);
    }
    w_u32(actor_address + 0x24, primitive_address);
    if (!primitive_address)
    {
        return 0xFFFFFFFF;
    }
    w_u16(primitive_address + 0x28, 0);
    code = string_code(0x800E691C);
    texture_address = sub_8001E310(code);
    if (!texture_address)
    {
        return 0xFFFFFFFF;
    }
    slot_address = primitive_address;
    for (index = 0; index < 2; ++index)
    {
        packet_address = r_u32(slot_address + 0x40);
        w_u8(packet_address + 3, 9);
        w_u8(packet_address + 7, 0x2E);
        w_u8(packet_address + 4, red);
        w_u8(packet_address + 5, green);
        w_u8(packet_address + 6, blue);
        u = r_u8(texture_address + 8);
        width = r_u8(texture_address + 10);
        v = r_u8(texture_address + 9);
        height = r_u8(texture_address + 11);
        right = u + width;
        w_u8(packet_address + 0xD, v);
        w_u8(packet_address + 0x15, v);
        bottom = v + height;
        w_u8(packet_address + 0xC, u);
        w_u8(packet_address + 0x14, right);
        w_u8(packet_address + 0x1C, u);
        w_u8(packet_address + 0x1D, bottom);
        w_u8(packet_address + 0x24, right);
        w_u8(packet_address + 0x25, bottom);
        attribute = r_u16(texture_address + 4);
        w_u16(packet_address + 0x16, attribute);
        attribute = r_u16(texture_address + 6);
        w_u16(packet_address + 0xE, attribute);
        slot_address += 4;
    }
    vertex_address = actor_address + 0x28;
    for (index = 0; index < 4; ++index)
    {
        address = 0x800ADAF4;
        left_address = address + 3;
        lane = left_address & 3;
        left_word = r_masked_u32(left_address & 0xFFFFFFFC, (1 << (lane + 1)) - 1);
        left_word <<= (3 - lane) * 8;
        lane = address & 3;
        right_word = r_masked_u32(address & 0xFFFFFFFC, (0xF << lane) & 0xF);
        mask = 0xFFFFFFFF >> (lane * 8);
        first_word = (left_word & ~mask) | (right_word >> (lane * 8));
        address = 0x800ADAF4 + 4;
        left_address = address + 3;
        lane = left_address & 3;
        left_word = r_masked_u32(left_address & 0xFFFFFFFC, (1 << (lane + 1)) - 1);
        left_word <<= (3 - lane) * 8;
        lane = address & 3;
        right_word = r_masked_u32(address & 0xFFFFFFFC, (0xF << lane) & 0xF);
        mask = 0xFFFFFFFF >> (lane * 8);
        second_word = (left_word & ~mask) | (right_word >> (lane * 8));
        address = vertex_address;
        left_address = address + 3;
        lane = left_address & 3;
        w_masked_u32(left_address & 0xFFFFFFFC, first_word >> ((3 - lane) * 8), (1 << (lane + 1)) - 1);
        lane = address & 3;
        w_masked_u32(address & 0xFFFFFFFC, first_word << (lane * 8), (0xF << lane) & 0xF);
        address = vertex_address + 4;
        left_address = address + 3;
        lane = left_address & 3;
        w_masked_u32(left_address & 0xFFFFFFFC, second_word >> ((3 - lane) * 8), (1 << (lane + 1)) - 1);
        lane = address & 3;
        w_masked_u32(address & 0xFFFFFFFC, second_word << (lane * 8), (0xF << lane) & 0xF);
        w_u16(vertex_address, index & 1 ? 0x190 : 0xFE70);
        w_u16(vertex_address + 4, index & 2 ? 0x190 : 0xFE70);
        vertex_address += 8;
    }
    primitive_address = r_u32(actor_address + 0x24);
    w_u32(primitive_address + 0x14, 0);
    primitive_address = r_u32(actor_address + 0x24);
    w_u32(primitive_address + 0x18, 0xFFFF86E8);
    primitive_address = r_u32(actor_address + 0x24);
    w_u32(primitive_address + 0x1C, 0);
    w_u32(actor_address + 0x20, reference_address);
    address = actor_address + 0x48;
    left_address = address + 3;
    lane = left_address & 3;
    w_masked_u32(left_address & 0xFFFFFFFC, packed_first >> ((3 - lane) * 8), (1 << (lane + 1)) - 1);
    lane = address & 3;
    w_masked_u32(address & 0xFFFFFFFC, packed_first << (lane * 8), (0xF << lane) & 0xF);
    address = actor_address + 0x4C;
    left_address = address + 3;
    lane = left_address & 3;
    w_masked_u32(left_address & 0xFFFFFFFC, packed_second >> ((3 - lane) * 8), (1 << (lane + 1)) - 1);
    lane = address & 3;
    w_masked_u32(address & 0xFFFFFFFC, packed_second << (lane * 8), (0xF << lane) & 0xF);
    w_u32(actor_address + 0x50, first_value_address);
    w_u32(actor_address + 0x54, second_value_address);
    return 0;
}

static uint32 sub_800C9350(uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue, uint32 unused_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800C9350, "s08b");
    (void)unused_argument;
    actor_address = actor_new(5, 0x58);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800C9044, 0x800C90CC, 0x800E6924);
    if ((sint32)sub_800C910C_s08b(actor_address, reference_address, packed_first, packed_second, first_value_address, second_value_address, red, green, blue) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800E1450(uint32 actor_address)
{
    uint32 allocation_address, mode;

    FUNCTION_MARKER(0x800E1450, "s08b");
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
    sub_800E0DDC(actor_address, allocation_address + 0x10);
    return sub_800E0DDC(actor_address, allocation_address + 0x250);
}

uint32 sub_800E1344(uint32 source_address, uint32 value, uint32 mode)
{
    uint32 actor_address, context_value;
    uint32 address, left_address, lane, left_word, right_word, mask;
    uint32 first_word, second_word;

    FUNCTION_MARKER(0x800E1344, "s08b");
    actor_address = actor_new(3, 0x88);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800E0FF8, 0x800E11A8, 0x800E7430);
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

uint32 sub_800E11DC(uint32 actor_address, uint32 unused_first, uint32 unused_second)
{
    uint32 parameter_address, value;

    FUNCTION_MARKER(0x800E11DC, "s08b");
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
    value = sub_800E0564(0x72);
    w_u32(actor_address + 0x5C, value);
    value = gcl_option_integer_or(0x61, 0xC85);
    w_u32(actor_address + 0x64, value);
    w_u32(actor_address + 0x40, 0);
    w_u32(actor_address + 0x44, 0);
    w_u32(actor_address + 0x3C, 0);
    return 0;
}

uint32 sub_800DB8C8(uint32 actor_address)
{
    uint32 message_id, value, buffer_index, packet_address, ordering_table;
    uint32 first_mode, second_mode, index, packet_tag, head_tag;
    sint32 mode;

    FUNCTION_MARKER(0x800DB8C8, "s08b");
    message_id = r_u32(actor_address + 0x20);
    if (message_id != 0xFFFFFFFF && sub_80027864(actor_address, message_id, 0x3223))
    {
        return request_actor_destruction(actor_address);
    }
    value = r_u32(actor_address + 0x5C) + 1;
    w_u32(actor_address + 0x5C, value);
    sub_800DB170();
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
    sub_800DB310_s08b(packet_address, actor_address, 0, buffer_index, first_mode, second_mode);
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

uint32 sub_800DB170(void)
{
    uint32 buffer_index, first_packet, second_packet, third_packet, ordering_table;
    uint32 secondary_table, packet_tag, head_tag, code, result;

    FUNCTION_MARKER(0x800DB170, "s08b");
    buffer_index = r_u32(0x800AE0A0);
    first_packet = 0x800E75DC + (buffer_index << 4);
    ordering_table = r_u32(0x800B416C + (buffer_index << 2));
    sub_800E5C44(first_packet);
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
    second_packet = 0x800E75FC + (((buffer_index << 1) + buffer_index) << 2);
    w_u32(ordering_table + 0x3FC, (head_tag & 0xFF000000) | (first_packet & 0xFFFFFF));
    sub_800931A4(second_packet, 1);
    packet_tag = r_u32(second_packet);
    head_tag = r_u32(ordering_table + 0x3FC);
    buffer_index = r_u32(0x800AE0A0);
    third_packet = 0x800E761C + (((buffer_index << 1) + buffer_index) << 2);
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

uint32 sub_800E4B48(uint32 object_address, uint32 record_address)
{
    uint32 light_count, result;

    FUNCTION_MARKER(0x800E4B48, "s08b");
    light_count = r_u32(record_address);
    result = sub_80033DE8(object_address, record_address + 4, light_count);
    return sub_800D5620(object_address, result);
}

uint32 sub_800DAF44(uint32 first_word, uint32 second_word, uint32 third_word, uint32 fourth_word, uint32 fifth_word, uint32 sixth_word)
{
    uint32 actor_address, result;

    FUNCTION_MARKER(0x800DAF44, "s08b");
    actor_address = actor_new(4, 0x3C0);
    if (actor_address == 0)
    {
        return actor_address;
    }
    actor_set_named(actor_address, 0x800DA3FC, 0x800DA9F8, 0x800E7338);
    result = sub_800DAB9C(actor_address, first_word, second_word, third_word, fourth_word, fifth_word, sixth_word);
    if ((sint32)result < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}
