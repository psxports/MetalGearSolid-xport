#include "s05a.h"
#include "../batch.h"
#include <stdlib.h>
#include <string.h>

uint32 sub_800D0EF8(uint32 option)
{
    FUNCTION_MARKER(0x800D0EF8, "s05a");
    return gcl_option_integer_or(option & 0xFF, 0);
}

uint32 sub_800D0F1C(uint32 option, uint32 default_value)
{
    uint32 parameter_address;

    FUNCTION_MARKER(0x800D0F1C, "s05a");
    parameter_address = gcl_get_option(option & 0xFF);
    if (parameter_address)
        return gcl_parameter_to_int(parameter_address) & 0xFFFF;
    return default_value & 0xFFFF;
}

uint32 sub_800D0F64(uint32 option)
{
    FUNCTION_MARKER(0x800D0F64, "s05a");
    return sub_800D0F1C(option & 0xFF, 0) & 0xFFFF;
}

uint32 sub_800D0F88(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address)
{
    uint32 parameter_address;

    FUNCTION_MARKER(0x800D0F88, "s05a");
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

uint32 sub_800D1008(uint32 option, uint32 vector_address)
{
    FUNCTION_MARKER(0x800D1008, "s05a");
    return sub_800D0F88(option & 0xFF, 0, 0, 0, vector_address);
}

uint32 sub_800D1038(uint32 message_id, uint32 candidate_count, uint32 codes_address)
{
    uint32 message_storage;
    uint32 message_address;
    uint32 remaining;
    uint32 code;
    uint32 index;
    uint32 result;

    FUNCTION_MARKER(0x800D1038, "s05a");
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
                w_u32(0x800E6BA0, r_u16(message_address + 6));
            }
        }
        --remaining;
        message_address += 20;
    }
    return result;
}

uint32 sub_800D10E8(void)
{
    FUNCTION_MARKER(0x800D10E8, "s05a");
    return r_u32(0x800E6BA0);
}

uint32 sub_800D1128(uint32 destination_address, XportMemoryRef matrix, XportMemoryRef first_input, XportMemoryRef second_input)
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

    FUNCTION_MARKER(0x800D1128, "s05a");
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

uint32 sub_800D13E8(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result)
{
    uint32 entry_address;
    uint32 index;
    uint32 resource_address;
    uint32 result;

    FUNCTION_MARKER(0x800D13E8, "s05a");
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

sint32 sub_800D2770(uint32 actor_address, uint32 flags, uint32 duration)
{
    uint32 packets_address;
    uint32 draw_mode;
    uint32 first_word;
    uint32 second_word;
    uint32 third_word;
    uint32 fourth_word;
    uint32 brightness;

    FUNCTION_MARKER(0x800D2770, "s05a");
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

uint32 sub_800D24E4(uint32 actor_address)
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

    FUNCTION_MARKER(0x800D24E4, "s05a");
    if (r_u32(0x800AE0A8) == 0)
    {
        message = sub_800D1038(r_u16(actor_address + 0x20), 2, 0x800C5D50);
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

uint32 sub_800D289C(uint32 flags, uint32 duration)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D289C, "s05a");
    actor_address = actor_new(3, 60);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800D24E4, 0x800D2740, 0x800E66D8);
    if (sub_800D2770(actor_address, flags, duration) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, 0x62FE);
    return actor_address;
}

uint32 sub_800D293C(uint32 message_id)
{
    uint32 actor_address;
    uint32 flags;
    uint32 duration;

    FUNCTION_MARKER(0x800D293C, "s05a");
    actor_address = actor_new(3, 60);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800D24E4, 0x800D2740, 0x800E66D8);
    flags = sub_800D0EF8(109);
    duration = sub_800D0EF8(115);
    if (sub_800D2770(actor_address, flags, duration) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, message_id);
    return actor_address;
}

sint32 sub_800D3614(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 packets_address;
    uint32 source_address;
    uint32 destination_address;
    uint32 first_word, second_word, third_word, fourth_word;
    uint32 color;

    FUNCTION_MARKER(0x800D3614, "s05a");
    packets_address = allocate_heap2_block(224);
    w_u32(actor_address + 0x30, packets_address);
    if (packets_address == 0)
        report_assertion(0x800E6700, 195);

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

uint32 sub_800D38E0(uint32 time_value, uint32 enable_value)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D38E0, "s05a");
    actor_address = actor_new(3, 84);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800D3244, 0x800D35E4, 0x800E6700);
    if (sub_800D3614(actor_address, time_value, enable_value) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, 0x7A05);
    return actor_address;
}

uint32 sub_800D398C(uint32 message_id)
{
    uint32 actor_address;
    uint32 time_value;
    uint32 enable_value;

    FUNCTION_MARKER(0x800D398C, "s05a");
    actor_address = actor_new(3, 84);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800D3244, 0x800D35E4, 0x800E6700);
    time_value = sub_800D0EF8(116);
    enable_value = sub_800D0EF8(101);
    if (sub_800D3614(actor_address, time_value, enable_value) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, message_id);
    return actor_address;
}

uint32 sub_800D3244(uint32 actor_address)
{
    uint32 message, state, ordering_address, frame, packets_address;
    uint32 field_address, threshold, progress, product, divisor, brightness;
    uint32 colors[2];
    uint32 index, packet_address, packet_tag, head, linked, color, frame_offset;
    uint32 result, remaining;

    FUNCTION_MARKER(0x800D3244, "s05a");
    if (r_u32(0x800AE0A8) == 0)
    {
        message = sub_800D1038(r_u16(actor_address + 0x20), 2, 0x800C5D54);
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

uint32 sub_800CB3EC(uint32 unused_parameter, uint32 vector_address)
{
    uint32 count;
    uint32 parameter_address;

    FUNCTION_MARKER(0x800CB3EC, "s05a");
    count = 0;
    while ((parameter_address = gcl_next_parameter()) != 0)
    {
        gcl_parameter_to_vector(parameter_address, vector_address);
        vector_address += 8;
        ++count;
    }
    return count;
}

uint32 sub_800D3BC8(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D3BC8, "s05a");
    actor_address = actor_new(5, 0x3C);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800D3A38, 0x800D3A90, 0x800E670C);
    if ((sint32)sub_800D3AB8(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D41F8(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D41F8, "s05a");
    actor_address = actor_new(7, 0x40);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800D3C5C, 0x800D3F64, 0x800E6724);
    if ((sint32)sub_800D3F94(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D441C(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 value, previous;

    FUNCTION_MARKER(0x800D441C, "s05a");
    w_u32(actor_address + 0x24, argument);
    w_u32(actor_address + 0x20, context);
    sub_800D1008(0x70, actor_address + 0x28);
    value = sub_800D0EF8(0x72);
    w_u32(actor_address + 0x30, value);
    value = sub_800D0EF8(0x73);
    w_u32(actor_address + 0x34, value);
    value = sub_800D0EF8(0x6C);
    w_u32(actor_address + 0x38, value);
    value = sub_800D0EF8(0x74);
    previous = r_u32(actor_address + 0x38);
    w_u32(actor_address + 0x3C, value);
    w_u32(actor_address + 0x40, previous);
    return 0;
}

uint32 sub_800D4490(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D4490, "s05a");
    actor_address = actor_new(5, 0x48);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800D428C, 0x800D4414, 0x800E672C);
    if ((sint32)sub_800D441C(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D428C(uint32 actor_address)
{
    uint32 timer, context, squared, distance, radius, amplitude, duration;
    uint32 product, quotient, random_value, result;
    sint32 x, y, z;

    FUNCTION_MARKER(0x800D428C, "s05a");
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

uint32 sub_800D2EA8(uint32 actor_address, uint32 unused_argument, uint32 unused_context)
{
    uint32 count, allocation_size, records, cursor, remaining, parameter;
    uint32 x, y, value, texture;

    FUNCTION_MARKER(0x800D2EA8, "s05a");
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
        sub_800D29E8(records, x, y, texture, texture);
        cursor += 0x84;
        records += 0x84;
    } while ((sint32)remaining > 0);
    return 0;
}

uint32 sub_800D2FCC(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D2FCC, "s05a");
    actor_address = actor_new(3, 0x28);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800D2DBC, 0x800D2E78, 0x800E66F8);
    if ((sint32)sub_800D2EA8(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D29E8(uint32 record_address, uint32 x, uint32 y, uint32 first_texture, uint32 second_texture)
{
    uint32 a, b, c, d, texture_page, offset;

    FUNCTION_MARKER(0x800D29E8, "s05a");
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

uint32 sub_800D2DBC(uint32 actor_address)
{
    uint32 records, index, remaining, ordering_table, finished, state, count;

    FUNCTION_MARKER(0x800D2DBC, "s05a");
    records = r_u32(actor_address + 0x20);
    index = r_u32(0x800AE0A0);
    remaining = r_u32(actor_address + 0x24);
    ordering_table = r_u32(0x800B4358 + (index << 2));
    finished = 0;
    while ((sint32)remaining > 0)
    {
        sub_800D2BCC(ordering_table, records);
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

uint32 sub_800D2BCC(uint32 ordering_table, uint32 record_address)
{
    uint32 color, intensity, state, timer, delta, duration;
    uint32 index, packet, packet_color, tag, table_tag, result;

    FUNCTION_MARKER(0x800D2BCC, "s05a");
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

uint32 sub_800D3060(uint32 actor_address)
{
    uint32 index, record_address, ordering_table, state;

    FUNCTION_MARKER(0x800D3060, "s05a");
    index = r_u32(0x800AE0A0);
    record_address = r_u32(actor_address + 0x20);
    ordering_table = r_u32(0x800B4358 + (index << 2));
    sub_800D2BCC(ordering_table, record_address);
    state = r_u32(record_address + 0x70);
    if (state == 4)
        return request_actor_destruction(actor_address);
    return 4;
}

uint32 sub_800D30F8(uint32 x, uint32 y, uint32 delay, uint32 duration, uint32 first_texture, uint32 second_texture)
{
    uint32 actor_address, record_address;

    FUNCTION_MARKER(0x800D30F8, "s05a");
    actor_address = actor_new(3, 0x24);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800D3060, 0x800D30C8, 0x800E66F8);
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
    sub_800D29E8(record_address, x, y, first_texture, second_texture);
    return actor_address;
}

uint32 sub_800D321C(uint32 x, uint32 y, uint32 delay, uint32 duration, uint32 texture)
{
    FUNCTION_MARKER(0x800D321C, "s05a");
    return sub_800D30F8(x, y, delay, duration, texture, texture);
}

uint32 sub_800E01C0(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800E01C0, "s05a");
    actor_address = actor_new(5, 0x14C);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800DFFB0, 0x800E0064, 0x800E68A0);
    if ((sint32)sub_800E00A4(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800E00A4(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 value, primitive_address, hash, texture, first_packet, second_packet;
    uint32 a, b, c, d;

    FUNCTION_MARKER(0x800E00A4, "s05a");
    value = r_u32(0x800AE130);
    w_u32(actor_address + 0x20, value);
    sub_800DFD38(actor_address + 0x28, 8, context);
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
    hash = string_code(0x800E6898);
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

uint32 sub_800D1E60(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D1E60, "s05a");
    actor_address = actor_new(5, 0x1C8);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800D1770, 0x800D1A68, 0x800E66CC);
    if ((sint32)sub_800D1B10(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D1A68(uint32 actor_address, uint32 incoming_result)
{
    uint32 result;

    FUNCTION_MARKER(0x800D1A68, "s05a");
    sub_800E2AA0(actor_address, incoming_result);
    result = sub_800E28F8(actor_address);
    sub_8002ECBC(r_u32(actor_address + 0x178), result);
    return sub_800E0E00(r_u32(actor_address + 0x28));
}

uint32 sub_800D2264(uint32 object_address, uint32 resource, uint32 flags)
{
    uint32 context, map, object;

    FUNCTION_MARKER(0x800D2264, "s05a");
    function_80016768(object_address, 0xE4);
    context = r_u32(0x800AE130);
    w_u32(object_address + 4, flags);
    w_u16(object_address + 0xC, context);
    map = sub_80033364(context);
    object = sub_800D2368(resource, r_u32(map + 0xC));
    w_u32(object_address, object);
    return object;
}

uint32 sub_800D1B10(uint32 actor_address, uint32 argument, uint32 context)
{
    MATRIX matrix;
    uint16 first_point[4], second_point[4];
    uint32 map, value, parameter, hash, object, bounds, first, second, index, flag;
    sint32 half;

    FUNCTION_MARKER(0x800D1B10, "s05a");
    w_u32(0x800AE130, context);
    w_u32(actor_address + 0x20, context);
    w_u32(actor_address + 0x24, argument);
    w_u32(actor_address + 0x198, 0);
    map = sub_80033364(context);
    value = r_u32(map + 8);
    w_u32(actor_address + 0x10C, value);
    sub_800D1008(0x70, actor_address + 0x160);
    sub_800D1008(0x64, actor_address + 0x170);
    value = sub_800D0EF8(0x61);
    w_u32(actor_address + 0x1AC, value);
    value = sub_800D0EF8(0x72);
    w_u32(actor_address + 0x1A0, value);
    value = gcl_option_integer_or(0x73, 20);
    w_u32(actor_address + 0x194, value);
    value = sub_800D0EF8(0x68);
    w_u32(actor_address + 0x190, value);
    value = sub_800D0EF8(0x6F);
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
    hash = sub_800D0F64(0x6D) & 0xFFFF;
    if (hash == 0)
        return 0xFFFFFFFF;
    sub_800D2264(actor_address + 0x28, hash, 0x57);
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
    sub_800D1128(actor_address + 0x140, xport_host_ref(&matrix), xport_host_ref(first_point), xport_host_ref(second_point));
    value = r_u16(bounds + 0x30);
    second_point[2] = (uint16)value;
    first_point[2] = (uint16)value;
    sub_800D1128(actor_address + 0x150, xport_host_ref(&matrix), xport_host_ref(first_point), xport_host_ref(second_point));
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
    sub_800D1AB0(actor_address);
    object = r_u32(actor_address + 0x28);
    value = r_u32(actor_address + 0x1A0);
    w_u16(object + 0x98, value);
    return 0;
}

uint32 sub_800D2150(uint32 actor_address)
{
    uint32 position[2];
    uint16 delta[4];
    uint32 first, second, shift, value, result;

    FUNCTION_MARKER(0x800D2150, "s05a");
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

uint32 sub_800D1770(uint32 actor_address)
{
    uint32 message, context, state, flag, value, result, target, step, timer;
    uint32 automatic_closed, reached, in_progress, procedure, span, offset;
    sint32 half;

    FUNCTION_MARKER(0x800D1770, "s05a");
    automatic_closed = 0;
    reached = 0;
    in_progress = 0;
    value = r_u16(actor_address + 0x24);
    context = r_u32(actor_address + 0x20);
    w_u32(0x800AE130, context);
    message = sub_800D1038(value, 2, 0x800C5D4C);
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
    sub_800D2150(actor_address);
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

uint32 sub_800D1AB0(uint32 actor_address)
{
    uint32 target_address;

    FUNCTION_MARKER(0x800D1AB0, "s05a");
    target_address = sub_8002EBF4();
    w_u32(actor_address + 0x178, target_address);
    if (!target_address)
        report_assertion(0x800E66CC, 253);
    return sub_8002F564(target_address, 8, 0, actor_address + 0x17C);
}

uint32 sub_800D22CC(uint32 resource, uint32 model_context, uint32 flags)
{
    uint32 key, resource_address, object_address;

    FUNCTION_MARKER(0x800D22CC, "s05a");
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

uint32 sub_800D2368(uint32 resource, uint32 model_context)
{
    FUNCTION_MARKER(0x800D2368, "s05a");
    return sub_800D22CC(resource, model_context, 0x57);
}

uint32 sub_800CAC84(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CAC84, "s05a");
    return sub_800CB064(actor_address);
}

uint32 sub_800D48E4(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D48E4, "s05a");
    actor_address = actor_new(5, 0x5C);
    if (!actor_address)
        return 0;
    actor_set_named(actor_address, 0x800D476C, 0x800D47C4, 0x800E6738);
    if ((sint32)sub_800D47EC(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800CD11C(uint32 actor_address)
{
    uint32 primitive_address;
    uint32 texture_address;
    uint32 packet_address;
    uint32 value;

    FUNCTION_MARKER(0x800CD11C, "s05a");
    w_u16(actor_address + 0x318, -90);
    w_u16(actor_address + 0x31A, 300);
    w_u16(actor_address + 0x31C, 350);
    primitive_address = sub_8001C50C(0x412, 1, 0, actor_address + 0x318, 0x800C5C50);
    if (primitive_address != 0)
    {
        sub_800189C0(primitive_address);
        value = r_u32(0x800AE130);
        w_u16(primitive_address + 0x28, value);
    }
    w_u32(actor_address + 0x328, primitive_address);
    if (primitive_address == 0)
    {
        return 0xFFFFFFFF;
    }
    w_u16(primitive_address + 0x2E, 500);
    value = string_code(0x800E60AC);
    texture_address = sub_8001E310(value);
    w_u32(actor_address + 0x32C, texture_address);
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

uint32 sub_800CD208(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 control_address;
    uint32 first_word;
    uint32 second_word;
    uint32 target_address;
    uint32 value;

    FUNCTION_MARKER(0x800CD208, "s05a");
    control_address = actor_address + 0x20;
    w_u32(actor_address + 0x404, 1);
    w_u32(actor_address + 0x408, 1);
    w_u32(actor_address + 0x3DC, argument);
    value = sub_80026EC0(control_address, argument, context);
    if ((sint32)value < 0)
    {
        return 0xFFFFFFFF;
    }
    value = sub_8002777C(control_address, 7, value);
    value = sub_8002776C(control_address, 0xFFFFFFFF, 0xFFFFFFFE, 0xFFFFFFFF, value);
    sub_80027784(control_address, 4, value);
    /* retain both accesses of each aligned original packed pair */
    (void)r_u32(0x800ADAF4);
    first_word = r_u32(0x800ADAF4);
    (void)r_u32(0x800ADAF8);
    second_word = r_u32(0x800ADAF8);
    w_u32(actor_address + 0x64, first_word);
    w_u32(actor_address + 0x64, first_word);
    w_u32(actor_address + 0x68, second_word);
    w_u32(actor_address + 0x68, second_word);
    value = string_code(0x800E60B8);
    value = sub_800369B8(actor_address + 0x9C, value, 0x26D, 0);
    set_character_object_context(actor_address + 0x9C, actor_address + 0x180, value);
    value = string_code(0x800E60C0);
    value = sub_800369B8(actor_address + 0x1F4, value, 0x26D, 0);
    set_character_object_context(actor_address + 0x1F4, actor_address + 0x2D8, value);
    value = sub_800CD11C(actor_address);
    if (value == 0xFFFFFFFF)
    {
        return 0xFFFFFFFF;
    }
    target_address = sub_8002EBF4();
    w_u32(actor_address + 0x1E0, target_address);
    if (target_address == 0)
    {
        return 0xFFFFFFFF;
    }
    sub_8002F564(target_address, 21, 2, 0x800C5C58);
    sub_800CCC3C(actor_address);
    sub_8001AD44(control_address, actor_address + 0x180);
    sub_8001AD44(control_address, actor_address + 0x2D8);
    value = r_u32(0x800C5C44);
    w_u32(0x800E6B40, 0);
    w_u32(actor_address + 0x40C, 0);
    w_u32(actor_address + 0x410, 0);
    w_u32(actor_address + 0x414, value);
    return 0;
}

uint32 sub_800CD43C(uint32 argument, uint32 context)
{
    uint32 actor_address;
    uint32 value;

    FUNCTION_MARKER(0x800CD43C, "s05a");
    actor_address = actor_new(4, 0x418);
    if (actor_address == 0)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800CC3A0, 0x800CD3C4, 0x800E60C8);
    value = sub_800CD208(actor_address, argument, context);
    if ((sint32)value < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    value = r_u32(0x800C5C44);
    w_u32(actor_address + 0x378, context);
    w_u32(0x800C5C44, value + 1);
    return actor_address;
}

static uint32 sub_800D2388(uint32 resource, uint32 model_context)
{
    FUNCTION_MARKER(0x800D2388, "s05a");
    set_transform_matrix(xport_guest_ref(0x8009FB84));
    return sub_800D2368(resource, model_context);
}

uint32 sub_800C9E20(uint32 actor_address)
{
    FUNCTION_MARKER(0x800C9E20, "s05a");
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

uint32 sub_800C9F54(uint32 actor_address)
{
    FUNCTION_MARKER(0x800C9F54, "s05a");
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

uint32 sub_800CA018(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CA018, "s05a");
    sub_800C9E20(actor_address);
    sub_800D55D4(actor_address);
    sub_800C9F54(actor_address);
    if (sub_80027864(actor_address, r_u32(actor_address + 0x14C), 0x3223)) {
        return request_actor_destruction(actor_address);
    }
    return 0;
}

uint32 sub_800CA070(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CA070, "s05a");
    preserve_result(0);
    w_u32(r_u32(actor_address + 0x20) + 0x28, 0x57);
    return release_character_object(actor_address + 0x20, 0x57);
}

uint32 sub_800CA0B8(uint32 actor_address, XportMemoryRef position_ref, XportMemoryRef rotation_ref, sint32 mode, uint32 context)
{
    FUNCTION_MARKER(0x800CA0B8, "s05a");
    uint8 position[8];
    VECTOR scale;
    uint32 resource_hash = mode;
    if (!xport_guest_copy(xport_host_ref(position), position_ref, sizeof(position))) {
        abort();
    }
    if (mode == 0) {
        resource_hash = string_code(0x800E5FA8);
        uint16 y;
        memcpy(&y, position + 2, sizeof(y));
        y += 200;
        memcpy(position + 2, &y, sizeof(y));
        scale.vx = 0x2000;
        scale.vy = 0x4000;
        scale.vz = 0x2000;
    } else {
        if (mode == 1) {
            resource_hash = string_code(0x800E5FB0);
        } else if (mode == 2) {
            resource_hash = string_code(0x800E5FB8);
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

sint32 sub_800CACC4(void)
{
    FUNCTION_MARKER(0x800CACC4, "s05a");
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

uint32 sub_800CAD44(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CAD44, "s05a");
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
    sint32 mode = sub_800CACC4();
    if (mode < 0) {
        return mode;
    }
    uint32 mode_offset = mode * 4;
    sint32 index = sub_800CAC84(actor_address);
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

uint32 sub_800CAF00(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CAF00, "s05a");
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

uint32 sub_800CB178(void)
{
    FUNCTION_MARKER(0x800CB178, "s05a");
    uint32 actor_address = actor_new(4, 0xA4);
    if (!actor_address) {
        return 0;
    }
    actor_set_named(actor_address, 0x800CAD44, 0x800CAEF8, 0x800E6024);
    if ((sint32)sub_800CAF00(actor_address) < 0) {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D049C(uint32 argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D049C, "s05a");
    actor_address = actor_new(5, 0x39C);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D01A4, 0x800D02A4, 0x800E66A4);
    if ((sint32)sub_800D02E4_s05a(actor_address, argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D09E8(uint32 first_argument, uint32 second_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D09E8, "s05a");
    actor_address = actor_new(3, 0x88);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D073C, 0x800D08EC, 0x800E66B0);
    if ((sint32)sub_800D0920(actor_address, first_argument, second_argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, second_argument);
    w_u32(actor_address + 0x24, first_argument);
    return actor_address;
}

uint32 sub_800C9120(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue)
{
    uint32 blend_enabled, code, u, v, width, height, right, bottom;
    uint32 page, clut, result;

    FUNCTION_MARKER(0x800C9120, "s05a");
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

uint32 sub_800C97F4(uint32 container_address, uint32 point_address, uint32 identifier)
{
    uint32 header_address, records_address, record_address, count, index, code;
    sint32 signed_count, coordinate, boundary;

    FUNCTION_MARKER(0x800C97F4, "s05a");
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

uint32 sub_800C98D8(uint32 container_address, uint32 point_address)
{
    uint32 header_address, records_address, record_address, count, index, code;
    sint32 signed_count, coordinate, boundary;

    FUNCTION_MARKER(0x800C98D8, "s05a");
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

uint32 sub_800CB2FC(uint32 actor_address)
{
    uint32 first, second, index, address, left_address, lane, value, alternate;

    FUNCTION_MARKER(0x800CB2FC, "s05a");
    w_u32(actor_address + 0x3A0, 1);
    first = r_masked_u32(0x800AE190, 0xF);
    first = r_masked_u32(0x800AE190, 0xF);
    second = r_masked_u32(0x800AE194, 0xF);
    second = r_masked_u32(0x800AE194, 0xF);
    for (index = 0; index < 2; ++index)
    {
        address = actor_address + 0x3AC + index * 4;
        value = index ? second : first;
        left_address = address + 3;
        lane = left_address & 3;
        w_masked_u32(left_address & 0xFFFFFFFC, value >> ((3 - lane) * 8), (1U << (lane + 1)) - 1);
        lane = address & 3;
        w_masked_u32(address & 0xFFFFFFFC, value << (lane * 8), (0xF << lane) & 0xF);
    }
    alternate = r_u32(0x800A1BBC) == 1;
    if (alternate)
    {
        w_u32(actor_address + 0x3A4, 1);
        first = r_masked_u32(0x800A1BC8, 0xF);
        first = r_masked_u32(0x800A1BC8, 0xF);
        second = r_masked_u32(0x800A1BCC, 0xF);
        second = r_masked_u32(0x800A1BCC, 0xF);
    }
    else
    {
        first = r_masked_u32(0x800AE190, 0xF);
        first = r_masked_u32(0x800AE190, 0xF);
        second = r_masked_u32(0x800AE194, 0xF);
        second = r_masked_u32(0x800AE194, 0xF);
    }
    for (index = 0; index < 2; ++index)
    {
        address = actor_address + 0x3B4 + index * 4;
        value = index ? second : first;
        left_address = address + 3;
        lane = left_address & 3;
        w_masked_u32(left_address & 0xFFFFFFFC, value >> ((3 - lane) * 8), (1U << (lane + 1)) - 1);
        lane = address & 3;
        w_masked_u32(address & 0xFFFFFFFC, value << (lane * 8), (0xF << lane) & 0xF);
    }
    if (!alternate)
    {
        w_u32(actor_address + 0x3A4, 0);
        w_u32(0x800A1BD0, 0);
        w_u32(actor_address + 0x3C4, 0);
    }
    return first;
}

uint32 sub_800D476C(uint32 actor_address)
{
    uint32 message_id, state, result;

    FUNCTION_MARKER(0x800D476C, "s05a");
    message_id = r_u16(actor_address + 0x24);
    state = r_u32(actor_address + 0x20);
    w_u32(0x800AE130, state);
    result = sub_800D1038(message_id, 2, 0x800C5D5C);
    if (result == 1)
    {
        return request_actor_destruction(actor_address);
    }
    return result;
}

uint32 sub_800D3A38(uint32 actor_address)
{
    uint32 message_id, state, result;

    FUNCTION_MARKER(0x800D3A38, "s05a");
    message_id = r_u16(actor_address + 0x24);
    state = r_u32(actor_address + 0x20);
    w_u32(0x800AE130, state);
    result = sub_800D1038(message_id, 2, 0x800C5D58);
    if (result == 1)
    {
        return request_actor_destruction(actor_address);
    }
    return result;
}

uint32 sub_800C6B84(uint32 first_argument, uint32 second_argument)
{
    uint32 actor_address, saved_context, columns, rows;

    FUNCTION_MARKER(0x800C6B84, "s05a");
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
    actor_set_named(actor_address, 0x800C67C4, 0x800C6814, 0x800E59A0);
    if (!sub_800C6944(actor_address, second_argument, first_argument, columns, rows))
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800C7544(uint32 first_argument, uint32 second_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800C7544, "s05a");
    actor_address = actor_new(5, 0x28);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800C73B0, 0x800C74D0, 0x800E5EB8);
    if ((sint32)sub_800C74D8(actor_address, first_argument, second_argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

static uint32 sub_800C64A0(uint32 actor_address, uint32 identifier)
{
    uint32 record_address, next_address, tag, length;

    FUNCTION_MARKER(0x800C64A0, "s05a");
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
        report_assertion(0x800E59A0, 0x59);
    }
    return 0;
}

uint32 sub_800C6524(uint32 actor_address, uint32 identifier)
{
    uint32 record_address;

    FUNCTION_MARKER(0x800C6524, "s05a");
    record_address = sub_800C64A0(actor_address, identifier);
    w_u32(actor_address + 0x38, record_address);
    w_u32(actor_address + 0x3C, record_address);
    w_u32(actor_address + 0x30, 0);
    w_u16(actor_address + 0x2A, 0xFFFF);
    return 0xFFFFFFFF;
}

static uint32 sub_800C67C4(uint32 actor_address)
{
    uint32 result;

    FUNCTION_MARKER(0x800C67C4, "s05a");
    sub_800C6560(actor_address);
    result = r_u32(actor_address + 0x30);
    if ((sint32)result < 0)
    {
        return result;
    }
    if (!result)
    {
        return sub_800C6630(actor_address);
    }
    result -= 1;
    w_u32(actor_address + 0x30, result);
    return result;
}

uint32 sub_800C9A04(uint32 actor_address, uint32 first_argument, uint32 second_argument)
{
    uint32 result, count, next, value;

    FUNCTION_MARKER(0x800C9A04, "s05a");
    w_u32(actor_address + 0x20, 0);
    result = sub_800C97F4(first_argument, second_argument, 0xCA85);
    if (result)
    {
        w_u32(actor_address + 0x24, 60);
        return 0;
    }
    count = r_u32(actor_address + 0x24);
    if ((sint32)count <= 0)
    {
        return sub_800C97F4(first_argument, second_argument, 0xDC55);
    }
    next = r_u32(actor_address + 0x24);
    value = 360 - (count << 1);
    w_u32(actor_address + 0x20, value);
    w_u32(actor_address + 0x24, next - 1);
    return 1;
}

uint32 sub_800C6560(uint32 actor_address)
{
    uint32 message_words[2];
    uint32 result, count, message_address, opcode;

    FUNCTION_MARKER(0x800C6560, "s05a");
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
            sub_800C6524(actor_address, r_u16(message_address + 6));
        }
        else if (opcode == 0x0E4E)
        {
            sub_800C6248_s05a(actor_address, r_u16(message_address + 6));
            w_u32(actor_address + 0x3C, 0);
        }
        else if (opcode == 0xC927)
        {
            sub_800C6248_s05a(actor_address, 0);
            w_u32(actor_address + 0x3C, 0);
        }
        result = message_words[0] + 0x14;
        count -= 1;
        message_words[0] = result;
    } while ((sint32)count > 0);
    return result;
}

uint32 sub_800C9BF4(uint32 actor_address)
{
    uint32 selector, pose_address, root_address, state_address, state, resource_address;
    sint32 identifier, index;

    FUNCTION_MARKER(0x800C9BF4, "s05a");
    selector = sub_800C9ACC(actor_address);
    if (!selector)
    {
        return 0;
    }
    if (r_s16(0x800E6B3A) >= 0x30)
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
    sub_800C9B5C();
    root_address = r_u32(0x800B7E50);
    index = r_s16(0x800E6B38);
    state_address = r_u32(root_address + 0x2C);
    identifier = r_s16(root_address + 0x78);
    state = r_u32(state_address);
    resource_address = r_u32(actor_address + 0x20);
    index -= 1;
    w_u32(0x800AE130, state);
    return sub_800C9478(pose_address, selector, identifier, index, resource_address);
}

uint32 sub_800C9ACC(uint32 actor_address)
{
    uint32 root_address, link_address, resource_address, result, mode;

    FUNCTION_MARKER(0x800C9ACC, "s05a");
    root_address = r_u32(0x800B7E50);
    link_address = r_u32(root_address + 0x2C);
    resource_address = r_u32(link_address + 8);
    result = sub_800D3FF8();
    if (!result)
    {
        return 0;
    }
    result = sub_800C9A04(actor_address, resource_address, 0x800AE190);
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

uint32 sub_800C9478(uint32 pose_address, uint32 selector, sint32 identifier, sint32 index, uint32 resource_address)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800C9478, "s05a");
    actor_address = actor_new(4, 0x54);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800C9090, 0x800C9400, 0x800E5F90);
    w_u32(actor_address + 0x4C, index);
    if ((sint32)sub_800C9220(actor_address, pose_address, selector, identifier) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x48, resource_address);
    return actor_address;
}

uint32 sub_800C9090(uint32 actor_address)
{
    uint32 count, next, scaled, value, primitive_address;
    sint32 quotient;

    FUNCTION_MARKER(0x800C9090, "s05a");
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

static uint32 sub_800CA7EC(uint32 actor_address)
{
    uint32 object_address, mesh_address, flags;

    FUNCTION_MARKER(0x800CA7EC, "s05a");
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
    sub_800CA504(actor_address);
    return sub_800CA734_s05a(actor_address);
}

static uint32 sub_800CF648(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument)
{
    uint32 allocation, mode, packets_address, value;

    FUNCTION_MARKER(0x800CF648, "s05a");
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
    sub_800CEEF4(packets_address, actor_address, 1, 0, mode, 1);
    packets_address = r_u32(actor_address + 0x34);
    sub_800CEEF4(packets_address, actor_address, 1, 1, mode, 1);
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

uint32 sub_800CF764(uint32 first_argument, uint32 second_argument, uint32 third_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800CF764, "s05a");
    actor_address = actor_new(7, 0x80);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800CF4AC, 0x800CF618, 0x800E6658);
    if ((sint32)sub_800CF648(actor_address, first_argument, second_argument, third_argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, 0xFFFFFFFF);
    return actor_address;
}

uint32 sub_800CF814(uint32 saved_argument)
{
    uint32 actor_address, option_address, first_argument, second_argument, third_argument;

    FUNCTION_MARKER(0x800CF814, "s05a");
    first_argument = 0;
    second_argument = 0;
    third_argument = 0;
    actor_address = actor_new(7, 0x80);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800CF4AC, 0x800CF618, 0x800E6658);
    option_address = gcl_get_option(100);
    if (option_address)
    {
        first_argument = sub_800219DC(option_address);
        second_argument = sub_800219DC(option_address);
        third_argument = sub_800219DC(option_address);
    }
    if ((sint32)sub_800CF648(actor_address, first_argument, second_argument, third_argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, saved_argument);
    return actor_address;
}

uint32 sub_800CA8B4(uint32 actor_address, uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue)
{
    uint32 primitive_address, state, code, texture_address, slot_address, packet_address;
    uint32 index, u, width, v, height, right, bottom, attribute, vertex_address;
    uint32 address, left_address, lane, left_word, right_word, mask, first_word, second_word;

    FUNCTION_MARKER(0x800CA8B4, "s05a");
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
    code = string_code(0x800E5FC8);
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

uint32 sub_800CAAF8(uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue, uint32 unused_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800CAAF8, "s05a");
    (void)unused_argument;
    actor_address = actor_new(5, 0x58);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800CA7EC, 0x800CA874, 0x800E5FD0);
    if ((sint32)sub_800CA8B4(actor_address, reference_address, packed_first, packed_second, first_value_address, second_value_address, red, green, blue) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D0B94(uint32 actor_address)
{
    uint32 allocation_address, mode;

    FUNCTION_MARKER(0x800D0B94, "s05a");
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
    sub_800D0520(actor_address, allocation_address + 0x10);
    return sub_800D0520(actor_address, allocation_address + 0x250);
}

static uint32 sub_800D0A88(uint32 source_address, uint32 value, uint32 mode)
{
    uint32 actor_address, context_value;
    uint32 address, left_address, lane, left_word, right_word, mask;
    uint32 first_word, second_word;

    FUNCTION_MARKER(0x800D0A88, "s05a");
    actor_address = actor_new(3, 0x88);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D073C, 0x800D08EC, 0x800E66B0);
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

uint32 sub_800D0920(uint32 actor_address, uint32 unused_first, uint32 unused_second)
{
    uint32 parameter_address, value;

    FUNCTION_MARKER(0x800D0920, "s05a");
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
    value = sub_800D0EF8(0x72);
    w_u32(actor_address + 0x5C, value);
    value = gcl_option_integer_or(0x61, 0xC85);
    w_u32(actor_address + 0x64, value);
    w_u32(actor_address + 0x40, 0);
    w_u32(actor_address + 0x44, 0);
    w_u32(actor_address + 0x3C, 0);
    return 0;
}

uint32 sub_800CF4AC(uint32 actor_address)
{
    uint32 message_id, value, buffer_index, packet_address, ordering_table;
    uint32 first_mode, second_mode, index, packet_tag, head_tag;
    sint32 mode;

    FUNCTION_MARKER(0x800CF4AC, "s05a");
    message_id = r_u32(actor_address + 0x20);
    if (message_id != 0xFFFFFFFF && sub_80027864(actor_address, message_id, 0x3223))
    {
        return request_actor_destruction(actor_address);
    }
    value = r_u32(actor_address + 0x5C) + 1;
    w_u32(actor_address + 0x5C, value);
    sub_800CED54();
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
    sub_800CEEF4(packet_address, actor_address, 0, buffer_index, first_mode, second_mode);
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

uint32 sub_800CED54(void)
{
    uint32 buffer_index, first_packet, second_packet, third_packet, ordering_table;
    uint32 secondary_table, packet_tag, head_tag, code, result;

    FUNCTION_MARKER(0x800CED54, "s05a");
    buffer_index = r_u32(0x800AE0A0);
    first_packet = 0x800E6B48 + (buffer_index << 4);
    ordering_table = r_u32(0x800B416C + (buffer_index << 2));
    sub_800E58D8(first_packet);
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
    second_packet = 0x800E6B68 + (((buffer_index << 1) + buffer_index) << 2);
    w_u32(ordering_table + 0x3FC, (head_tag & 0xFF000000) | (first_packet & 0xFFFFFF));
    sub_800931A4(second_packet, 1);
    packet_tag = r_u32(second_packet);
    head_tag = r_u32(ordering_table + 0x3FC);
    buffer_index = r_u32(0x800AE0A0);
    third_packet = 0x800E6B88 + (((buffer_index << 1) + buffer_index) << 2);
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

uint32 sub_800D2408(uint32 object_address, uint32 record_address)
{
    uint32 light_count, result;

    FUNCTION_MARKER(0x800D2408, "s05a");
    light_count = r_u32(record_address);
    result = sub_80033DE8(object_address, record_address + 4, light_count);
    return sub_800D5620(object_address, result);
}
