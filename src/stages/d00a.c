#include "d00a.h"
#include "../batch.h"
#include <string.h>
#include <stdlib.h>

uint32 sub_800C6438(uint32 actor_address)
{
    FUNCTION_MARKER(0x800C6438, "d00a");
    sub_800C6218(actor_address);
    return sub_800C63C4(actor_address);
}

uint32 sub_800C6BC8(uint32 actor_address, uint32 incoming_result)
{
    FUNCTION_MARKER(0x800C6BC8, "d00a");
    return sub_800C6B5C(actor_address, incoming_result);
}

void sub_800D108C(uint32 value)
{
    FUNCTION_MARKER(0x800D108C, "d00a");
    w_u32(0x800E4DEC, value);
}

uint32 sub_800D3BC0(void)
{
    FUNCTION_MARKER(0x800D3BC0, "d00a");
    return r_u32(0x800E4E58);
}

uint32 sub_800D5364(uint32 actor_address)
{
    FUNCTION_MARKER(0x800D5364, "d00a");
    return sub_800D5248(actor_address);
}

uint32 sub_800D4ECC(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D4ECC, "d00a");
    actor_address = actor_new(4, 0xBC);
    if (!actor_address)
        return 0;
    actor_set_named(actor_address, 0x800D4A60, 0x800D4C98, 0x800E48E4);
    if ((sint32)sub_800D4D40(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D65C0(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D65C0, "d00a");
    actor_address = actor_new(5, 0x2C);
    if (!actor_address)
        return 0;
    actor_set_named(actor_address, 0x800D6354, 0x800D63F0, 0x800E4948);
    if ((sint32)sub_800D64B8(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800DA630(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800DA630, "d00a");
    actor_address = actor_new(4, 0x1968);
    if (!actor_address)
        return 0;
    actor_set_named(actor_address, 0x800D92A0, 0x800D9858, 0x800E4A0C);
    if ((sint32)sub_800D9A44(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800DB160(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800DB160, "d00a");
    actor_address = actor_new(3, 0x70);
    if (!actor_address)
        return 0;
    actor_set_named(actor_address, 0x800DA938, 0x800DAC2C, 0x800E4A54);
    if (sub_800DACBC(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800DD734(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800DD734, "d00a");
    actor_address = actor_new(5, 0x14C);
    if (!actor_address)
        return 0;
    actor_set_named(actor_address, 0x800DD524, 0x800DD5D8, 0x800E4AB4);
    if ((sint32)sub_800DD618(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800DFD98(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800DFD98, "d00a");
    actor_address = actor_new(5, 0x5D4);
    if (!actor_address)
        return 0;
    actor_set_named(actor_address, 0x800DECEC, 0x800DF638, 0x800E4AF4);
    if ((sint32)sub_800DF70C(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800E24A8(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800E24A8, "d00a");
    actor_address = actor_new(3, 0x28);
    if (!actor_address)
        return 0;
    actor_set_named(actor_address, 0x800E2298, 0x800E2354, 0x800E4B34);
    if ((sint32)sub_800E2384(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800E0484(uint32 option)
{
    FUNCTION_MARKER(0x800E0484, "d00a");
    return gcl_option_integer_or(option & 0xFF, 0);
}

uint32 sub_800E04A8(uint32 option, uint32 default_value)
{
    uint32 parameter_address;

    FUNCTION_MARKER(0x800E04A8, "d00a");
    parameter_address = gcl_get_option(option & 0xFF);
    if (parameter_address)
        return gcl_parameter_to_int(parameter_address) & 0xFFFF;
    return default_value & 0xFFFF;
}

uint32 sub_800E04F0(uint32 option)
{
    FUNCTION_MARKER(0x800E04F0, "d00a");
    return sub_800E04A8(option & 0xFF, 0) & 0xFFFF;
}

uint32 sub_800E0514(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address)
{
    uint32 parameter_address;

    FUNCTION_MARKER(0x800E0514, "d00a");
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

uint32 sub_800E0594(uint32 option, uint32 vector_address)
{
    FUNCTION_MARKER(0x800E0594, "d00a");
    return sub_800E0514(option & 0xFF, 0, 0, 0, vector_address);
}

uint32 sub_800E0674(void)
{
    FUNCTION_MARKER(0x800E0674, "d00a");
    return r_u32(0x800E5088);
}

uint32 sub_800E0974(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result)
{
    uint32 entry_address;
    uint32 index;
    uint32 resource_address;
    uint32 result;

    FUNCTION_MARKER(0x800E0974, "d00a");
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

uint32 sub_800E05C4(uint32 message_id, uint32 candidate_count, uint32 codes_address)
{
    uint32 message_storage;
    uint32 message_address;
    uint32 remaining;
    uint32 code;
    uint32 index;
    uint32 result;

    FUNCTION_MARKER(0x800E05C4, "d00a");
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
                w_u32(0x800E5088, r_u16(message_address + 6));
            }
        }
        --remaining;
        message_address += 20;
    }
    return result;
}

uint32 sub_800E06B4(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address)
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

    FUNCTION_MARKER(0x800E06B4, "d00a");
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

uint32 sub_800E19C0(uint32 actor_address)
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

    FUNCTION_MARKER(0x800E19C0, "d00a");
    if (r_u32(0x800AE0A8) == 0)
    {
        message = sub_800E05C4(r_u16(actor_address + 0x20), 2, 0x800C5DB8);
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

sint32 sub_800E1C4C(uint32 actor_address, uint32 flags, uint32 duration)
{
    uint32 packets_address;
    uint32 draw_mode;
    uint32 first_word;
    uint32 second_word;
    uint32 third_word;
    uint32 fourth_word;
    uint32 brightness;

    FUNCTION_MARKER(0x800E1C4C, "d00a");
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

uint32 sub_800E1D78(uint32 flags, uint32 duration)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800E1D78, "d00a");
    actor_address = actor_new(3, 60);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E19C0, 0x800E1C1C, 0x800E4B14);
    if (sub_800E1C4C(actor_address, flags, duration) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, 0x62FE);
    return actor_address;
}

uint32 sub_800E1E18(uint32 message_id)
{
    uint32 actor_address;
    uint32 flags;
    uint32 duration;

    FUNCTION_MARKER(0x800E1E18, "d00a");
    actor_address = actor_new(3, 60);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E19C0, 0x800E1C1C, 0x800E4B14);
    flags = sub_800E0484(109);
    duration = sub_800E0484(115);
    if (sub_800E1C4C(actor_address, flags, duration) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, message_id);
    return actor_address;
}

uint32 sub_800E2DBC(uint32 time_value, uint32 enable_value)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800E2DBC, "d00a");
    actor_address = actor_new(3, 84);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E2720, 0x800E2AC0, 0x800E4B3C);
    if (sub_800E2AF0(actor_address, time_value, enable_value) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, 0x7A05);
    return actor_address;
}

uint32 sub_800E2E68(uint32 message_id)
{
    uint32 actor_address;
    uint32 time_value;
    uint32 enable_value;

    FUNCTION_MARKER(0x800E2E68, "d00a");
    actor_address = actor_new(3, 84);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E2720, 0x800E2AC0, 0x800E4B3C);
    time_value = sub_800E0484(116);
    enable_value = sub_800E0484(101);
    if (sub_800E2AF0(actor_address, time_value, enable_value) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, message_id);
    return actor_address;
}

sint32 sub_800E2AF0(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 packets_address;
    uint32 source_address;
    uint32 destination_address;
    uint32 first_word, second_word, third_word, fourth_word;
    uint32 color;

    FUNCTION_MARKER(0x800E2AF0, "d00a");
    packets_address = allocate_heap2_block(224);
    w_u32(actor_address + 0x30, packets_address);
    if (packets_address == 0)
        report_assertion(0x800E4B3C, 195);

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

uint32 sub_800E2720(uint32 actor_address)
{
    uint32 message, state, ordering_address, frame, packets_address;
    uint32 field_address, threshold, progress, product, divisor, brightness;
    uint32 colors[2];
    uint32 index, packet_address, packet_tag, head, linked, color, frame_offset;
    uint32 result, remaining;

    FUNCTION_MARKER(0x800E2720, "d00a");
    if (r_u32(0x800AE0A8) == 0)
    {
        message = sub_800E05C4(r_u16(actor_address + 0x20), 2, 0x800C5DBC);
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

uint32 sub_800C6040(uint32 unused_parameter, uint32 vector_address)
{
    uint32 count;
    uint32 parameter_address;

    FUNCTION_MARKER(0x800C6040, "d00a");
    count = 0;
    while ((parameter_address = gcl_next_parameter()) != 0)
    {
        gcl_parameter_to_vector(parameter_address, vector_address);
        vector_address += 8;
        ++count;
    }
    return count;
}

uint32 sub_800D6720(uint32 unused_parameter, uint32 vector_address)
{
    uint32 count;
    uint32 parameter_address;

    FUNCTION_MARKER(0x800D6720, "d00a");
    count = 0;
    while ((parameter_address = gcl_next_parameter()) != 0)
    {
        gcl_parameter_to_vector(parameter_address, vector_address);
        vector_address += 8;
        ++count;
    }
    return count;
}

uint32 sub_800DAC64(uint32 unused_parameter, uint32 vector_address)
{
    uint32 count;
    uint32 parameter_address;

    FUNCTION_MARKER(0x800DAC64, "d00a");
    count = 0;
    while ((parameter_address = gcl_next_parameter()) != 0)
    {
        gcl_parameter_to_vector(parameter_address, vector_address);
        vector_address += 8;
        ++count;
    }
    return count;
}

sint32 sub_800DACBC(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 parameter_address, value, packets_address, mode;
    uint32 first_word, second_word, third_word, fourth_word;

    FUNCTION_MARKER(0x800DACBC, "d00a");
    w_u32(actor_address + 0x6C, 0);
    w_u32(actor_address + 0x58, argument);
    w_u32(actor_address + 0x54, context);
    w_u32(0x800AE130, context);
    parameter_address = gcl_get_option(116);
    if (parameter_address != 0)
    {
        value = gcl_parameter_to_int(parameter_address);
        w_u32(actor_address + 0x60, value);
        if ((sint32)value < 2)
            w_u32(actor_address + 0x60, 1);
    }
    else
        w_u32(actor_address + 0x60, 64);
    parameter_address = gcl_get_option(99);
    if (parameter_address != 0)
        sub_800DAC64(parameter_address, actor_address + 0x44);
    else
    {
        w_u16(actor_address + 0x44, 0);
        w_u16(actor_address + 0x46, 0);
        w_u16(actor_address + 0x48, 0);
        w_u16(actor_address + 0x4C, 255);
        w_u16(actor_address + 0x4E, 0);
        w_u16(actor_address + 0x50, 0);
    }
    parameter_address = gcl_get_option(115);
    mode = parameter_address != 0 ? (uint32)((sint32)gcl_parameter_to_int(parameter_address) % 3) : 1;
    w_u32(actor_address + 0x64, mode);
    if (r_u32(actor_address + 0x64) == 2)
    {
        first_word = r_u16(actor_address + 0x44);
        second_word = r_u16(actor_address + 0x46);
        w_u16(actor_address + 0x44, 255 - first_word);
        first_word = r_u16(actor_address + 0x48);
        w_u16(actor_address + 0x46, 255 - second_word);
        second_word = r_u16(actor_address + 0x4C);
        w_u16(actor_address + 0x48, 255 - first_word);
        first_word = r_u16(actor_address + 0x4E);
        w_u16(actor_address + 0x4C, 255 - second_word);
        second_word = r_u16(actor_address + 0x50);
        w_u16(actor_address + 0x4E, 255 - first_word);
        w_u16(actor_address + 0x50, 255 - second_word);
    }
    packets_address = allocate_heap2_block(48);
    w_u32(actor_address + 0x20, packets_address);
    if (packets_address == 0)
        return -1;

    w_u8(packets_address + 3, 1);
    mode = r_u32(actor_address + 0x64);
    w_u8(packets_address + 11, 1);
    w_u32(packets_address + 4, ((mode << 5) & 0x9FF) | 0xE1000200);
    mode = r_u32(actor_address + 0x64);
    w_u8(packets_address + 0x13, 3);
    w_u8(packets_address + 0x17, 0x62);
    w_u16(packets_address + 0x18, 0xFF60);
    w_u16(packets_address + 0x1A, 0xFF90);
    w_u16(packets_address + 0x1C, 320);
    w_u16(packets_address + 0x1E, 224);
    w_u32(packets_address + 12, ((mode << 5) & 0x9FF) | 0xE1000200);
    first_word = r_u32(packets_address + 0x10);
    second_word = r_u32(packets_address + 0x14);
    third_word = r_u32(packets_address + 0x18);
    fourth_word = r_u32(packets_address + 0x1C);
    w_u32(packets_address + 0x20, first_word);
    w_u32(packets_address + 0x24, second_word);
    w_u32(packets_address + 0x28, third_word);
    w_u32(packets_address + 0x2C, fourth_word);
    w_u8(packets_address + 0x14, 0);
    w_u8(packets_address + 0x15, 0);
    w_u8(packets_address + 0x16, 0);
    w_u8(packets_address + 0x24, 0);
    w_u8(packets_address + 0x25, 0);
    w_u8(packets_address + 0x26, 0);

    /* aligned actor ABI makes each original packed pair two complete accesses */
    (void)r_u32(0x800ADAF4);
    first_word = r_u32(0x800ADAF4);
    (void)r_u32(0x800ADAF8);
    second_word = r_u32(0x800ADAF8);
    w_u32(actor_address + 0x30, first_word);
    w_u32(actor_address + 0x30, first_word);
    w_u32(actor_address + 0x34, second_word);
    w_u32(actor_address + 0x34, second_word);
    value = r_u32(actor_address + 0x60);
    w_u16(actor_address + 0x38, 0);
    w_u16(actor_address + 0x3A, 0);
    w_u16(actor_address + 0x3C, 0);
    w_u32(actor_address + 0x28, 1);
    w_u32(actor_address + 0x40, 0);
    w_u32(actor_address + 0x5C, 0);
    w_u32(actor_address + 0x24, value);
    return 0;
}

uint32 sub_800DAC2C(uint32 actor_address, uint32 incoming_result)
{
    uint32 block_address;
    uint32 result;

    FUNCTION_MARKER(0x800DAC2C, "d00a");
    block_address = r_u32(actor_address + 0x20);
    result = incoming_result;
    if (block_address != 0)
        result = defer_heap2_block_free(block_address);
    w_u32(0x800C5D80, 0);
    return result;
}

uint32 sub_800DA760(uint32 actor_address)
{
    uint32 result, elapsed, duration, index, progress, divisor, product;
    uint32 frame, packets_address;
    sint32 target, start;
    uint16 colors[3];

    FUNCTION_MARKER(0x800DA760, "d00a");
    result = r_u32(0x800AE0A8);
    if (result != 0)
        return result;
    elapsed = r_u32(actor_address + 0x2C);
    duration = r_u32(actor_address + 0x28);
    ++elapsed;
    w_u32(actor_address + 0x2C, elapsed);
    if ((sint32)duration < (sint32)elapsed)
    {
        colors[0] = r_u16(actor_address + 0x38);
        colors[1] = r_u16(actor_address + 0x3A);
        colors[2] = r_u16(actor_address + 0x3C);
    }
    else
    {
        for (index = 0; index < 3; ++index)
        {
            target = r_s16(actor_address + 0x38 + index * 2);
            start = r_s16(actor_address + 0x30 + index * 2);
            progress = index == 0 ? elapsed : r_u32(actor_address + 0x2C);
            product = (uint32)(target - start) * progress;
            divisor = index == 0 ? duration : r_u32(actor_address + 0x28);
            if (divisor == 0 || (divisor == 0xFFFFFFFF && product == 0x80000000))
                abort();
            colors[index] = (uint16)((uint32)start + (uint32)((sint32)product / (sint32)divisor));
        }
    }
    for (index = 0; index < 3; ++index)
    {
        frame = r_u32(0x800AE0A0);
        packets_address = r_u32(actor_address + 0x20);
        result = (frame << 4) + packets_address;
        w_u8(result + 0x14 + index, colors[index]);
    }
    return result;
}

uint32 sub_800E2384(uint32 actor_address, uint32 unused_argument, uint32 unused_context)
{
    uint32 count, allocation_size, records, cursor, remaining, parameter;
    uint32 x, y, value, texture;

    FUNCTION_MARKER(0x800E2384, "d00a");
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
        sub_800E1EC4(records, x, y, texture, texture);
        cursor += 0x84;
        records += 0x84;
    } while ((sint32)remaining > 0);
    return 0;
}

uint32 sub_800E1EC4(uint32 record_address, uint32 x, uint32 y, uint32 first_texture, uint32 second_texture)
{
    uint32 a, b, c, d, texture_page, offset;

    FUNCTION_MARKER(0x800E1EC4, "d00a");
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

uint32 sub_800E2298(uint32 actor_address)
{
    uint32 records, index, remaining, ordering_table, finished, state, count;

    FUNCTION_MARKER(0x800E2298, "d00a");
    records = r_u32(actor_address + 0x20);
    index = r_u32(0x800AE0A0);
    remaining = r_u32(actor_address + 0x24);
    ordering_table = r_u32(0x800B4358 + (index << 2));
    finished = 0;
    while ((sint32)remaining > 0)
    {
        sub_800E20A8(ordering_table, records);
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

uint32 sub_800E20A8(uint32 ordering_table, uint32 record_address)
{
    uint32 color, intensity, state, timer, delta, duration;
    uint32 index, packet, packet_color, tag, table_tag, result;

    FUNCTION_MARKER(0x800E20A8, "d00a");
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

uint32 sub_800E253C(uint32 actor_address)
{
    uint32 index, record_address, ordering_table, state;

    FUNCTION_MARKER(0x800E253C, "d00a");
    index = r_u32(0x800AE0A0);
    record_address = r_u32(actor_address + 0x20);
    ordering_table = r_u32(0x800B4358 + (index << 2));
    sub_800E20A8(ordering_table, record_address);
    state = r_u32(record_address + 0x70);
    if (state == 4)
        return request_actor_destruction(actor_address);
    return 4;
}

uint32 sub_800E25D4(uint32 x, uint32 y, uint32 delay, uint32 duration, uint32 first_texture, uint32 second_texture)
{
    uint32 actor_address, record_address;

    FUNCTION_MARKER(0x800E25D4, "d00a");
    actor_address = actor_new(3, 0x24);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E253C, 0x800E25A4, 0x800E4B34);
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
    sub_800E1EC4(record_address, x, y, first_texture, second_texture);
    return actor_address;
}

uint32 sub_800E26F8(uint32 x, uint32 y, uint32 delay, uint32 duration, uint32 texture)
{
    FUNCTION_MARKER(0x800E26F8, "d00a");
    return sub_800E25D4(x, y, delay, duration, texture, texture);
}

uint32 sub_800DD618(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 value, primitive_address, hash, texture, first_packet, second_packet;
    uint32 a, b, c, d;

    FUNCTION_MARKER(0x800DD618, "d00a");
    value = r_u32(0x800AE130);
    w_u32(actor_address + 0x20, value);
    sub_800DD2AC(actor_address + 0x28, 8, context);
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
    hash = string_code(0x800E4AAC);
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

uint32 sub_800E0CFC(uint32 resource, uint32 model_context, uint32 flags)
{
    uint32 key, resource_address, object_address;

    FUNCTION_MARKER(0x800E0CFC, "d00a");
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

uint32 sub_800E0D98(uint32 resource, uint32 model_context)
{
    FUNCTION_MARKER(0x800E0D98, "d00a");
    return sub_800E0CFC(resource, model_context, 0x57);
}

uint32 sub_800C6218(uint32 actor_address)
{
    uint32 count_word, message_address, code, pointer, offset, result;
    sint32 remaining;
    sint16 position[3];

    FUNCTION_MARKER(0x800C6218, "d00a");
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
            if (r_u32(0x800E4D2C + offset) == 2)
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

uint32 sub_800D4534(uint32 actor_address, uint32 color)
{
    uint32 primitive_address;

    FUNCTION_MARKER(0x800D4534, "d00a");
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

uint32 sub_800D45D4(uint32 first_address, uint32 second_address, uint32 color)
{
    uint32 actor_address, status;

    FUNCTION_MARKER(0x800D45D4, "d00a");
    actor_address = actor_new(5, 0xA8);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D44C0, 0x800D44F4, 0x800E4898);
    status = sub_800D4534(actor_address, color);
    if ((sint32)status < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    sub_800D436C(first_address, second_address, actor_address + 0x24);
    w_u32(actor_address + 0xA4, 8);
    return actor_address;
}

uint32 sub_800D32DC(uint32 actor_address)
{
    uint32 remaining, destination_address, source_address, offset;
    uint32 first, second, third, fourth;

    FUNCTION_MARKER(0x800D32DC, "d00a");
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

uint32 sub_800D33AC(uint32 actor_address)
{
    uint32 output_address = actor_address + 0x30;
    uint32 alignment = output_address & 3;
    uint32 right = alignment << 3;
    uint32 left = (0 - right) & 31;
    uint32 left_mask = (1U << (((alignment + 3) & 3) + 1)) - 1;
    uint32 right_mask = (15U << alignment) & 15;
    uint32 first, second, primitive_address, texture_address, code;

    FUNCTION_MARKER(0x800D33AC, "d00a");
    /* retain both physical reads of each aligned parameter word */
    r_masked_u32(0x800E4870, 15);
    first = r_masked_u32(0x800E4870, 15);
    r_masked_u32(0x800E4874, 15);
    second = r_masked_u32(0x800E4874, 15);
    w_masked_u32((output_address + 3) & 0xFFFFFFFC, first >> left, left_mask);
    w_masked_u32(output_address & 0xFFFFFFFC, first << right, right_mask);
    w_masked_u32((output_address + 7) & 0xFFFFFFFC, second >> left, left_mask);
    w_masked_u32((output_address + 4) & 0xFFFFFFFC, second << right, right_mask);
    primitive_address = sub_8001C50C(0x412, 1, 0, 0x800C5D50, output_address);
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
    code = string_code(0x800E4878);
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

uint32 sub_800D34C0(uint32 packets_address, uint32 position_address, uint32 unused_texture_name_address, uint32 y_offset)
{
    uint32 actor_address, output_address, first, second, low, status, y;
    uint32 source_alignment = position_address & 3;
    uint32 source_right = source_alignment << 3;
    uint32 source_left = (0 - source_right) & 31;
    uint32 source_left_mask = (1U << (((source_alignment + 3) & 3) + 1)) - 1;
    uint32 source_right_mask = (15U << source_alignment) & 15;
    uint32 output_alignment, output_right, output_left, output_left_mask, output_right_mask;

    FUNCTION_MARKER(0x800D34C0, "d00a");
    (void)unused_texture_name_address;
    actor_address = actor_new(5, 0x40);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D32DC, 0x800D336C, 0x800E4880);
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
    status = sub_800D33AC(actor_address);
    if ((sint32)status < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D1214(uint32 vector_address, uint32 flags)
{
    uint32 x, y, z, previous_flags, timer;

    FUNCTION_MARKER(0x800D1214, "d00a");
    x = r_u16(vector_address);
    w_u16(0x800E4C00, x);
    previous_flags = r_u32(0x800E4BF8);
    y = r_u16(vector_address + 2);
    w_u16(0x800E4C02, y);
    z = r_u16(vector_address + 4);
    timer = r_u32(0x800E4B68);
    w_u32(0x800E4BF8, previous_flags | 1 | flags);
    w_u16(0x800E4C04, z);
    if (!timer)
    {
        w_u32(0x800E4B68, 32);
    }
    return 32;
}

uint32 sub_800D12DC(void)
{
    uint32 remaining;

    FUNCTION_MARKER(0x800D12DC, "d00a");
    if (r_u32(0x800E4B68) == 32)
    {
        play_ui_sound(0, 63, 83);
    }
    remaining = r_u32(0x800E4B68) - 1;
    w_u32(0x800E4B68, remaining);
    if (remaining & 0x80000000)
    {
        w_u32(0x800E4B68, 0);
    }
    return remaining;
}

uint32 sub_800D1270(void)
{
    uint32 remaining;

    FUNCTION_MARKER(0x800D1270, "d00a");
    remaining = r_u32(0x800E4E30);
    if (remaining != 0 && !(remaining & 0x80000000))
    {
        sub_8005F5F0(0x800C5D28, 1);
        sub_8005F5F0(0x800C5D2C, 2);
        remaining = r_u32(0x800E4E30) - 1;
        w_u32(0x800E4E30, remaining);
    }
    else
    {
        w_u32(0x800E4E30, 0);
    }
    return remaining;
}

uint32 sub_800D133C(void)
{
    uint32 count, index, entry_address;

    FUNCTION_MARKER(0x800D133C, "d00a");
    count = r_u32(0x800E4C68);
    if (!count || (count & 0x80000000))
    {
        return count;
    }
    index = 0;
    entry_address = 0x800E4DA8;
    do
    {
        w_u32(entry_address, 255);
        count = r_u32(0x800E4C68);
        ++index;
        entry_address += 4;
    } while ((index ^ 0x80000000) < (count ^ 0x80000000));
    return 0;
}

uint32 sub_800D1034(uint32 value)
{
    uint32 count, index, entry_address, entry;

    FUNCTION_MARKER(0x800D1034, "d00a");
    count = r_u32(0x800E4C68);
    if (!count || (count & 0x80000000))
    {
        return 0;
    }
    index = 0;
    entry_address = 0x800E4DA8;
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

uint32 sub_800D10AC(void)
{
    uint32 scalar, flags, first, second;

    FUNCTION_MARKER(0x800D10AC, "d00a");
    scalar = r_u32(0x800E4C58);
    w_u32(0x800E4CA4, scalar);
    flags = r_u32(0x800E4DE4);
    /* retain both physical reads and writes of each aligned vector word */
    r_masked_u32(0x800E4DF8, 15);
    first = r_masked_u32(0x800E4DF8, 15);
    r_masked_u32(0x800E4DFC, 15);
    second = r_masked_u32(0x800E4DFC, 15);
    w_masked_u32(0x800E4CAC, first, 15);
    w_masked_u32(0x800E4CAC, first, 15);
    w_masked_u32(0x800E4CB0, second, 15);
    w_masked_u32(0x800E4CB0, second, 15);
    w_u32(0x800E4CA8, flags);
    w_u32(0x800E4CA0, 1);
    return 1;
}

uint32 sub_800CB7AC(uint32 actor_address, uint32 mode)
{
    uint32 mask_address, flags, packets_address, effect_address;

    FUNCTION_MARKER(0x800CB7AC, "d00a");
    mask_address = r_u32(actor_address + 0x4C);
    flags = r_u32(0x800AE18C);
    if (!(r_u32(mask_address) & flags))
    {
        return 0;
    }
    packets_address = r_u32(actor_address + 0x9C) + 0x270;
    if (!mode)
    {
        sub_800D1214(actor_address + 0x20, 16);
    }
    if (r_u32(actor_address + 0xB6C))
    {
        sub_8001543C(r_u32(actor_address + 0xB60));
    }
    effect_address = sub_800CC690(packets_address, mode);
    w_u32(actor_address + 0xB60, effect_address);
    w_u32(actor_address + 0xB6C, 30);
    return 30;
}

uint32 sub_800CE2C0(uint32 actor_address)
{
    sint32 count;
    uint32 packets_address, flags, next_count;

    FUNCTION_MARKER(0x800CE2C0, "d00a");
    count = r_s32(actor_address + 0xB28);
    if (!count)
    {
        sub_800CB7AC(actor_address, 0);
        packets_address = r_u32(actor_address + 0x9C) + 0x270;
        sub_800D34C0(packets_address, actor_address + 0x20, 0x800E45DC, 0);
        w_u32(0x800E4E30, 10);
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

uint32 sub_800CE358(uint32 actor_address)
{
    uint32 count;

    FUNCTION_MARKER(0x800CE358, "d00a");
    if (!r_u32(actor_address + 0xB28))
    {
        sub_800CB7AC(actor_address, 0);
        sub_800CE6FC(actor_address);
        w_u32(0x800E4E30, 10);
    }
    count = r_u32(actor_address + 0xB28);
    if (count >= 21)
    {
        return 1;
    }
    w_u32(actor_address + 0xB28, count + 1);
    return 0;
}

uint32 sub_800CE544(uint32 actor_address)
{
    uint32 result, count;

    FUNCTION_MARKER(0x800CE544, "d00a");
    if (!(r_u32(actor_address + 0xB28) & 31))
    {
        w_u32(actor_address + 0xC04, 0xFFFFFFFF);
        w_u32(actor_address + 0xBF0, 0xFFFFFFFF);
        sub_800CDCF4(actor_address);
    }
    result = sub_800CDCF4(actor_address);
    w_u16(actor_address + 0xB48, result);
    if (result & 0x8000)
    {
        return 1;
    }
    count = r_u32(actor_address + 0xB28);
    w_u32(actor_address + 0xB28, count + 1);
    return 0;
}

uint32 sub_800CE5B8(uint32 actor_address)
{
    uint32 result, count;

    FUNCTION_MARKER(0x800CE5B8, "d00a");
    if (sub_800CE3CC(actor_address))
    {
        return 1;
    }
    if (!(r_u32(actor_address + 0xB28) & 31))
    {
        w_u32(actor_address + 0xC04, 0xFFFFFFFF);
        w_u32(actor_address + 0xBF0, 0xFFFFFFFF);
        sub_800CDCF4(actor_address);
    }
    result = sub_800CDCF4(actor_address);
    w_u16(actor_address + 0xB48, result);
    if (result & 0x8000)
    {
        return 1;
    }
    count = r_u32(actor_address + 0xB28);
    w_u32(actor_address + 0xB28, count + 1);
    return 0;
}

uint32 sub_800CE6FC(uint32 actor_address)
{
    uint32 direction;

    FUNCTION_MARKER(0x800CE6FC, "d00a");
    direction = sub_800CE6C8(xport_guest_ref(actor_address + 0x20), xport_guest_ref(actor_address + 0xBE0));
    w_u16(actor_address + 0xB48, direction);
    return direction;
}

uint32 sub_800CEA28(uint32 actor_address)
{
    uint32 count;
    uint32 flags;
    uint32 mask;

    FUNCTION_MARKER(0x800CEA28, "d00a");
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

uint32 sub_800CE78C(uint32 actor_address)
{
    uint32 owner_address;
    uint32 object_address;
    sint32 previous_index;
    sint32 selected_index;

    FUNCTION_MARKER(0x800CE78C, "d00a");
    owner_address = r_u32(actor_address + 0x4C);
    previous_index = r_s8(actor_address + 0xBA0);
    object_address = r_u32(owner_address + 8);
    selected_index = sub_800D3AD8(object_address, previous_index, actor_address + 0x20);
    if (selected_index < 0)
    {
        w_u8(actor_address + 0xBA0, 0xFF);
        return 0;
    }
    w_u8(actor_address + 0xBA0, selected_index);
    return 1;
}

uint32 sub_800CE918(uint32 actor_address)
{
    uint32 flags;
    uint32 count;

    FUNCTION_MARKER(0x800CE918, "d00a");
    if (!(r_u32(0x800E4E04) & 0x2000))
    {
        return 1;
    }
    flags = r_u32(actor_address + 0xB38);
    count = r_u32(actor_address + 0xB28);
    w_u32(actor_address + 0xB38, flags | 4);
    w_u32(actor_address + 0xB28, count + 1);
    return 0;
}

uint32 sub_800CE7E4(uint32 actor_address)
{
    sint32 current_index;
    sint32 previous_index;

    FUNCTION_MARKER(0x800CE7E4, "d00a");
    current_index = r_u8(actor_address + 0xB7E);
    previous_index = r_s8(actor_address + 0xB7D);
    if (current_index == previous_index)
    {
        return 0;
    }
    preserve_result(0);
    current_index = r_u8(actor_address + 0xB7E);
    w_u8(actor_address + 0xB7D, current_index);
    sub_800CDF10(actor_address);
    return 1;
}

uint32 sub_800CE840(uint32 actor_address)
{
    uint32 count;
    uint32 global_flags;
    uint32 heading;
    uint32 flags;

    FUNCTION_MARKER(0x800CE840, "d00a");
    count = r_u32(actor_address + 0xB28);
    if (count == 0)
    {
        global_flags = r_u32(0x800E4E04);
        if (global_flags & 0x2000)
        {
            w_u16(actor_address + 0xB24, 13);
            return 0;
        }
        heading = r_u32(actor_address + 0xC28);
        w_u32(0x800E4E04, global_flags | 0x2000);
        w_u16(actor_address + 0xB48, heading);
    }
    count = r_u32(actor_address + 0xB28);
    if (count == 63 && !(r_u8(actor_address + 0xBA1) & 0x10) && !r_u32(0x800E4C78))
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

uint32 sub_800CECC0(uint32 actor_address)
{
    uint16 difference[3];
    uint32 direction;
    uint32 flags;
    uint32 count;

    FUNCTION_MARKER(0x800CECC0, "d00a");
    subtract_short_vectors(xport_guest_ref(0x800AE178), xport_guest_ref(actor_address + 0x20), xport_host_ref(difference));
    direction = vector_direction(xport_host_ref(difference));
    w_u16(actor_address + 0xB48, direction);
    flags = r_u32(actor_address + 0xB38);
    count = r_u32(actor_address + 0xB28);
    w_u32(actor_address + 0xB38, flags | 0x02000000);
    if (count == 0)
    {
        sub_800CB7AC(actor_address, 4);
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

uint32 sub_800CEF50(uint32 actor_address)
{
    uint32 count;
    uint32 speed;

    FUNCTION_MARKER(0x800CEF50, "d00a");
    count = r_u32(actor_address + 0xB28);
    if (count == 20)
    {
        sub_800CB7AC(actor_address, 5);
        speed = r_u32(0x800E4C78) ? 132 : 244;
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

uint32 sub_800CEFC8(uint32 actor_address)
{
    uint32 count;

    FUNCTION_MARKER(0x800CEFC8, "d00a");
    count = r_u32(actor_address + 0xB28);
    if (count == 20)
    {
        sub_800CB7AC(actor_address, 5);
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

uint32 sub_800D1634(uint32 *output)
{
    uint32 value;

    FUNCTION_MARKER(0x800D1634, "d00a");
    value = 128;
    if (r_u32(0x800E4E04) & 1)
    {
        value = 130;
    }
    *output = value;
    return value;
}

uint32 sub_800D1688(uint32 *output)
{
    sint32 selection;

    FUNCTION_MARKER(0x800D1688, "d00a");
    selection = sub_800D15F4(3);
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

uint32 sub_800D16E4(uint32 *output)
{
    sint32 selection;

    FUNCTION_MARKER(0x800D16E4, "d00a");
    selection = sub_800D15F4(2);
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

sint32 sub_800D15F4(sint32 divisor)
{
    sint32 dividend;

    FUNCTION_MARKER(0x800D15F4, "d00a");
    dividend = r_s32(0x800E4C6C);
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

uint32 sub_800D8D98(uint32 actor_address, uint32 row, uint32 phase, uint32 slot)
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

    FUNCTION_MARKER(0x800D8D98, "d00a");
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

uint32 sub_800D9958(uint32 actor_address, uint32 row, uint32 phase, uint32 direction)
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

    FUNCTION_MARKER(0x800D9958, "d00a");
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

uint32 sub_800D92A0(uint32 actor_address)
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

    FUNCTION_MARKER(0x800D92A0, "d00a");
    w_u32(0x800AE130, r_u32(actor_address + 0x1948));
    command_codes[0] = string_code(0x800E4998);
    command_codes[1] = string_code(0x800E49A0);
    command_codes[2] = string_code(0x800E49A8);
    command_codes[3] = string_code(0x800E49B0);
    command_codes[4] = string_code(0x800E49B8);
    command_codes[5] = string_code(0x800E49C0);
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
            sub_800D8D98(actor_address, row, phase, 0);
            sub_800D8D98(actor_address, row, opposite_phase, 1);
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

uint32 sub_800D9A44(uint32 actor_address, uint32 argument, uint32 context)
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

    FUNCTION_MARKER(0x800D9A44, "d00a");
    w_u32(actor_address + 0x1944, 0);
    w_u32(actor_address + 0x194C, argument);
    w_u32(actor_address + 0x1948, context);
    w_u32(0x800AE130, context);
    result = gcl_get_option('l');
    w_u32(actor_address + 0x1954, result != 0);
    parameter = gcl_get_option('p');
    if (parameter != 0)
    {
        count_bits = sub_800D8AB4(parameter, actor_address + 0xFA4);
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
        count_bits = sub_800D8AB4(parameter, actor_address + 0xFC4);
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
                sub_800D9958(actor_address, row, phase, direction);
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
    result = string_code(0x800E49E0);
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
            result = string_code(0x800E49E8);
            object_address = actor_address + 0x24 + row * 0xE4;
            sub_800369B8(object_address, result, 0x6D, 0);
            result = sub_80036DD0(object_address);
            set_character_object_context(object_address, actor_address + 0xE64 + row * 64, result);
            result = string_code(0x800E49F4);
            object_address = actor_address + 0x3B4 + row * 0xE4;
            sub_800369B8(object_address, result, 0x6D, 0);
            sub_80036DD0(object_address);
            result = string_code(0x800E4A00);
            object_address = actor_address + 0x744 + row * 0xE4;
            sub_800369B8(object_address, result, 0x16D, 0);
            result = sub_80036DD0(object_address);
            set_character_object_context(object_address, actor_address + 0xF64, result);
            result = string_code(0x800E4A00);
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

uint32 sub_800CF02C(uint32 actor_address)
{
    uint32 flags;
    uint32 count;

    FUNCTION_MARKER(0x800CF02C, "d00a");
    flags = r_u32(actor_address + 0xB38);
    count = r_u32(actor_address + 0xB28);
    w_u32(actor_address + 0xB38, flags | 4);
    if (count == 20)
    {
        sub_800CB7AC(actor_address, 5);
        if (!r_u32(0x800E4C78))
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

uint32 sub_800E0358(uint32 object_address, uint32 resource, uint32 flags)
{
    uint32 context, map, object;

    FUNCTION_MARKER(0x800E0358, "d00a");
    function_80016768(object_address, 0xE4);
    context = r_u32(0x800AE130);
    w_u32(object_address + 4, flags);
    w_u16(object_address + 0xC, context);
    map = sub_80033364(context);
    object = sub_800E0DB8(resource, r_u32(map + 0xC));
    w_u32(object_address, object);
    return object;
}

uint32 sub_800E0DB8(uint32 resource, uint32 model_context)
{
    FUNCTION_MARKER(0x800E0DB8, "d00a");
    set_transform_matrix(xport_guest_ref(0x8009FB84));
    return sub_800E0D98(resource, model_context);
}

uint32 sub_800D5248(uint32 actor_address)
{
    FUNCTION_MARKER(0x800D5248, "d00a");
    sint32 state = r_s32(actor_address + 0x34);
    switch (state) {
    case 0:
        if (r_s32(actor_address + 0x3C) >= 101) {
            w_u32(actor_address + 0x3C, 0);
            w_u32(actor_address + 0x34, 1);
        }
        w_u32(actor_address + 0x3C, r_u32(actor_address + 0x3C) + 1);
        break;
    case 1:
        if (sub_800D4FAC(actor_address)) {
            w_u32(actor_address + 0x3C, 30);
            w_u32(actor_address + 0x38, 2);
            w_u32(actor_address + 0x34, 5);
        }
        break;
    case 2:
        if (sub_800D4F60(actor_address)) {
            w_u32(actor_address + 0x3C, 0);
            w_u32(actor_address + 0x34, 0);
        }
        break;
    case 5: {
        uint32 remaining = r_u32(actor_address + 0x3C) - 1;
        w_u32(actor_address + 0x3C, remaining);
        if ((sint32)remaining <= 0) {
            uint32 next_state = r_u32(actor_address + 0x38);
            w_u32(actor_address + 0x3C, 0);
            w_u32(actor_address + 0x34, next_state);
        }
        break;
    }
    default:
        break;
    }
    uint32 index = r_u32(0x800AE0A0);
    uint32 objects_address = r_u32(actor_address + 0x20);
    uint32 texture_address = r_u32(actor_address + 0x2C);
    uint32 packet_address = r_u32(objects_address + (index << 2) + 0x40);
    return sub_800D5024(packet_address, texture_address, actor_address);
}

uint32 sub_800D5154(uint32 packet_address, uint8 color)
{
    FUNCTION_MARKER(0x800D5154, "d00a");
    uint32 texture_address = sub_8001E310(string_code(0x800E48F0));
    w_u8(packet_address + 3, 9);
    w_u8(packet_address + 7, 0x2E);
    w_u8(packet_address + 4, color);
    w_u8(packet_address + 5, color);
    w_u8(packet_address + 6, color);
    uint32 width = r_u8(texture_address + 0xA) + 1;
    uint32 u = r_u8(texture_address + 8);
    w_u8(packet_address + 0x1C, u);
    w_u8(packet_address + 0xC, u);
    uint32 right = u + width / 8 - 1;
    w_u8(packet_address + 0x24, right);
    w_u8(packet_address + 0x14, right);
    uint32 height = r_u8(texture_address + 0xB) + 1;
    uint32 v = r_u8(texture_address + 9);
    w_u8(packet_address + 0x15, v);
    w_u8(packet_address + 0xD, v);
    uint32 bottom = v + height / 4 - 1;
    w_u8(packet_address + 0x25, bottom);
    w_u8(packet_address + 0x1D, bottom);
    uint32 clut = r_u16(texture_address + 4);
    w_u16(packet_address + 0x16, clut);
    uint32 flags = r_u16(packet_address + 0x16);
    uint32 page = r_u16(texture_address + 6);
    uint32 result = (flags & 0xFF9F) | 0x20;
    w_u16(packet_address + 0xE, page);
    w_u16(packet_address + 0x16, result);
    return result;
}

sint32 sub_800D53F8(uint32 actor_address, uint32 context)
{
    FUNCTION_MARKER(0x800D53F8, "d00a");
    w_u32(0x800AE130, context);
    uint32 primitive_address = sub_8001C50C(0x412, 1, 0, actor_address + 0x24, 0x800C5D68);
    if (primitive_address) {
        sub_800189C0(primitive_address);
        w_u16(primitive_address + 0x28, r_u32(0x800AE130));
    }
    w_u32(actor_address + 0x20, primitive_address);
    if (!primitive_address) {
        return -1;
    }
    uint32 texture_address = sub_8001E310(string_code(0x800E48F0));
    w_u32(actor_address + 0x2C, texture_address);
    if (!texture_address) {
        return -1;
    }
    sub_800D5154(r_u32(primitive_address + 0x40), 0x80);
    sub_800D5154(r_u32(primitive_address + 0x44), 0x80);
    uint32 start = sub_800176AC(0x1F);
    w_u32(actor_address + 0x30, start);
    w_u32(actor_address + 0x3C, 0);
    w_u32(actor_address + 0x34, 0);
    return 0;
}

uint32 sub_800D54E4(uint32 argument, uint32 context)
{
    FUNCTION_MARKER(0x800D54E4, "d00a");
    (void)argument;
    uint32 actor_address = actor_new(5, 0x40);
    if (!actor_address) {
        return 0;
    }
    actor_set_named(actor_address, 0x800D5364, 0x800D5384, 0x800E48F8);
    sub_80021B60(xport_guest_ref(actor_address + 0x24));
    if (sub_800D53F8(actor_address, context) < 0) {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D5570(uint32 actor_address)
{
    FUNCTION_MARKER(0x800D5570, "d00a");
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

uint32 sub_800D56A4(uint32 actor_address)
{
    FUNCTION_MARKER(0x800D56A4, "d00a");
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

uint32 sub_800D5768(uint32 actor_address)
{
    FUNCTION_MARKER(0x800D5768, "d00a");
    sub_800D5570(actor_address);
    sub_800D55D4(actor_address);
    sub_800D56A4(actor_address);
    if (sub_80027864(actor_address, r_u32(actor_address + 0x14C), 0x3223)) {
        return request_actor_destruction(actor_address);
    }
    return 0;
}

uint32 sub_800D57C0(uint32 actor_address)
{
    FUNCTION_MARKER(0x800D57C0, "d00a");
    preserve_result(0);
    w_u32(r_u32(actor_address + 0x20) + 0x28, 0x57);
    return release_character_object(actor_address + 0x20, 0x57);
}

uint32 sub_800D5808(uint32 actor_address, XportMemoryRef position_ref, XportMemoryRef rotation_ref, sint32 mode, uint32 context)
{
    FUNCTION_MARKER(0x800D5808, "d00a");
    uint8 position[8];
    VECTOR scale;
    uint32 resource_hash = mode;
    if (!xport_guest_copy(xport_host_ref(position), position_ref, sizeof(position))) {
        abort();
    }
    if (mode == 0) {
        resource_hash = string_code(0x800E490C);
        uint16 y;
        memcpy(&y, position + 2, sizeof(y));
        y += 200;
        memcpy(position + 2, &y, sizeof(y));
        scale.vx = 0x2000;
        scale.vy = 0x4000;
        scale.vz = 0x2000;
    } else {
        if (mode == 1) {
            resource_hash = string_code(0x800E4914);
        } else if (mode == 2) {
            resource_hash = string_code(0x800E491C);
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

static uint32 sub_800CED5C(uint32 actor_address)
{
    uint32 count;
    uint32 speed;
    uint32 heading;

    FUNCTION_MARKER(0x800CED5C, "d00a");
    count = r_u32(actor_address + 0xB28);
    if (count)
    {
        w_u16(actor_address + 0xB48, 0xFFFF);
    }
    else
    {
        speed = r_u32(0x800E4C78) ? 150 : 136;
        w_u16(actor_address + 0xB4A, speed);
        sub_800CB7AC(actor_address, 5);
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

static uint32 sub_800CEE2C(uint32 actor_address)
{
    uint32 count;
    uint32 heading;

    FUNCTION_MARKER(0x800CEE2C, "d00a");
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
        sub_800CB7AC(actor_address, 5);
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

static uint32 sub_800CEEC0(uint32 actor_address)
{
    uint32 count;
    uint32 speed;
    uint32 heading;

    FUNCTION_MARKER(0x800CEEC0, "d00a");
    count = r_u32(actor_address + 0xB28);
    if (count)
    {
        w_u16(actor_address + 0xB48, 0xFFFF);
    }
    else
    {
        speed = 136;
        w_u16(actor_address + 0xB4A, speed);
        sub_800CB7AC(actor_address, 4);
        heading = r_u32(actor_address + 0xC28);
        w_u16(actor_address + 0xB48, heading);
    }
    count = r_u32(actor_address + 0xB28);
    if (count >= 16)
    {
        if (!r_u32(0x800E4C78))
        {
            w_u16(actor_address + 0xB4A, 243);
        }
        return 1;
    }
    w_u32(actor_address + 0xB28, count + 1);
    return 0;
}

static uint32 sub_800CEAD0(uint32 actor_address)
{
    uint32 flags;
    uint32 count;
    uint32 heading;
    sint32 state;

    FUNCTION_MARKER(0x800CEAD0, "d00a");
    if (r_u32(actor_address + 0xB70) & 0x80)
    {
        flags = r_u32(actor_address + 0xB38);
        w_u32(actor_address + 0xB38, flags | 0x00800000);
    }
    count = r_u32(actor_address + 0xB28);
    if (count == 0)
    {
        if (!r_u32(0x800E4C78))
        {
            state = r_s8(actor_address + 0xB9C);
            if (state < 2)
            {
                w_u16(actor_address + 0xB4A, 136);
            }
            state = r_s8(actor_address + 0xB9C);
            if (state < 4)
            {
                sub_800CB7AC(actor_address, 4);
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
            sub_800CB7AC(actor_address, 4);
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
            if (r_u32(0x800E4C78))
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

static uint32 sub_800D1110_d00a(void)
{
    uint32 owner_address, object_address, scalar, flags, first, second;

    FUNCTION_MARKER(0x800D1110, "d00a");
    owner_address = r_u32(0x800B7E50);
    object_address = r_u32(r_u32(owner_address + 0x2C) + 8);
    scalar = sub_8005E6E8(object_address, xport_guest_ref(0x800AE178), 0xFFFFFFFF);
    w_u32(0x800E4CA4, scalar);
    flags = r_u32(0x800AE18C);
    /* retain both physical reads and writes of each aligned vector word */
    r_masked_u32(0x800AE178, 15);
    first = r_masked_u32(0x800AE178, 15);
    r_masked_u32(0x800AE17C, 15);
    second = r_masked_u32(0x800AE17C, 15);
    w_masked_u32(0x800E4CAC, first, 15);
    w_masked_u32(0x800E4CAC, first, 15);
    w_masked_u32(0x800E4CB0, second, 15);
    w_masked_u32(0x800E4CB0, second, 15);
    w_u32(0x800E4CA8, flags);
    return flags;
}

void sub_800D101C(uint32 index, uint32 value)
{
    FUNCTION_MARKER(0x800D101C, "d00a");
    w_u32(0x800E4DA8 + (index << 2), value);
}

static uint32 sub_800C6C8C(uint32 unused_argument, uint32 output_address)
{
    uint32 count, parameter_address, value;

    FUNCTION_MARKER(0x800C6C8C, "d00a");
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

uint32 sub_800C6CE8(uint32 unused_argument, uint32 output_address)
{
    uint32 count, parameter_address, value;

    FUNCTION_MARKER(0x800C6CE8, "d00a");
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

uint32 sub_800C6D44(uint32 unused_argument, uint32 output_address)
{
    uint32 count, parameter_address, value;

    FUNCTION_MARKER(0x800C6D44, "d00a");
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

static uint32 sub_800C6BE8(uint32 actor_address)
{
    uint32 control_address, pointer_address, resource_address, table_address;
    uint32 selector, entry_address, points_address, output_address, copied, value;
    sint32 count;

    FUNCTION_MARKER(0x800C6BE8, "d00a");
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

uint32 sub_800C617C(uint32 unused_argument, uint32 argument)
{
    uint32 actor_address, option_address, vector_count;

    FUNCTION_MARKER(0x800C617C, "d00a");
    actor_address = actor_new(5, 0x68);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0, 0x800C6000, 0x800E3B24);
    option_address = gcl_get_option('p');
    vector_count = sub_800C6040(option_address, actor_address + 0x24);
    if ((sint32)sub_800C6098(actor_address, argument, vector_count) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800C73AC(uint32 first_argument, uint32 second_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800C73AC, "d00a");
    actor_address = actor_new(4, 0xC4C);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800C664C, 0x800C6BC8, 0x800E3BA0);
    sub_800C6EEC(actor_address, first_argument, second_argument);
    return actor_address;
}

uint32 sub_800CCCC0(uint32 actor_address, uint32 record_address)
{
    uint32 count, index;
    sint32 identifier;

    FUNCTION_MARKER(0x800CCCC0, "d00a");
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

static uint32 sub_800D2288(uint32 actor_address, uint32 record_address)
{
    uint32 count, index;
    sint32 identifier;

    FUNCTION_MARKER(0x800D2288, "d00a");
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

static uint32 sub_800D30B0(uint32 first_argument, uint32 second_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D30B0, "d00a");
    actor_address = actor_new(4, 0x28);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D291C, 0x800D29B4, 0x800E4864);
    sub_800D2BE0(actor_address, first_argument, second_argument);
    return actor_address;
}

uint32 sub_800DDA50(uint32 first_argument, uint32 second_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800DDA50, "d00a");
    actor_address = actor_new(5, 0x88);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800DD7C8, 0x800DD948, 0x800E4AC0);
    if ((sint32)sub_800DD950(actor_address, first_argument, second_argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, second_argument);
    w_u32(actor_address + 0x24, first_argument);
    return actor_address;
}

uint32 sub_800DE334(uint32 first_argument, uint32 second_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800DE334, "d00a");
    actor_address = actor_new(3, 0x4C);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800DDFA8, 0x800DE1B4, 0x800E4ACC);
    if ((sint32)sub_800DE1E4(actor_address, first_argument, second_argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, second_argument);
    w_u32(actor_address + 0x24, first_argument);
    return actor_address;
}

uint32 sub_800D366C(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue)
{
    uint32 blend_enabled, code, u, v, width, height, right, bottom;
    uint32 page, clut, result;

    FUNCTION_MARKER(0x800D366C, "d00a");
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

static uint32 sub_800CBBE8(uint32 actor_address, uint32 selector)
{
    uint32 entry_address, slot_address, index, callback;

    FUNCTION_MARKER(0x800CBBE8, "d00a");
    entry_address = 0x800C5B68 + (selector << 2);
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

uint32 sub_800CBC34(uint32 actor_address, uint32 callback)
{
    uint32 index, slot_address;

    FUNCTION_MARKER(0x800CBC34, "d00a");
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

uint32 sub_800CDC24(uint32 actor_address)
{
    uint32 counter, rotation, next;

    FUNCTION_MARKER(0x800CDC24, "d00a");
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

uint32 sub_800CDCB4(uint32 actor_address)
{
    uint32 counter;

    FUNCTION_MARKER(0x800CDCB4, "d00a");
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

static uint32 sub_800CF1E8(uint32 actor_address)
{
    uint32 flags, counter, mode, action_flags, value;

    FUNCTION_MARKER(0x800CF1E8, "d00a");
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

uint32 sub_800CF27C(uint32 actor_address)
{
    uint32 flags, counter, value;

    FUNCTION_MARKER(0x800CF27C, "d00a");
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

uint32 sub_800CF2EC(uint32 actor_address)
{
    uint32 flags, counter, value;

    FUNCTION_MARKER(0x800CF2EC, "d00a");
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

uint32 sub_800D6354(uint32 actor_address)
{
    uint32 destination, source, first, second, third, fourth, state, flags;

    FUNCTION_MARKER(0x800D6354, "d00a");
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

static uint32 sub_800D3D40(uint32 container_address, uint32 point_address, uint32 identifier)
{
    uint32 header_address, records_address, record_address, count, index, code;
    sint32 signed_count, coordinate, boundary;

    FUNCTION_MARKER(0x800D3D40, "d00a");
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

uint32 sub_800D3E24(uint32 container_address, uint32 point_address)
{
    uint32 header_address, records_address, record_address, count, index, code;
    sint32 signed_count, coordinate, boundary;

    FUNCTION_MARKER(0x800D3E24, "d00a");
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

uint32 sub_800CBCF4(uint32 actor_address)
{
    uint32 result, object_address, flags;

    FUNCTION_MARKER(0x800CBCF4, "d00a");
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

uint32 sub_800CC1FC(uint32 actor_address)
{
    uint32 value, step, flags, retain;
    sint32 mode;

    FUNCTION_MARKER(0x800CC1FC, "d00a");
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
            step = r_u32(0x800E4E28);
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

uint32 sub_800D28D0(void)
{
    uint32 counter;

    FUNCTION_MARKER(0x800D28D0, "d00a");
    if (!r_s16(0x800E4DE2))
    {
        return 0xFF;
    }
    if (r_u32(0x800AE1A4) != 0xFF)
    {
        return 0xFF;
    }
    counter = r_u16(0x800E4DE0);
    w_u16(0x800E4DE2, 0);
    counter += 1;
    w_u16(0x800E4DE0, counter);
    return counter;
}

uint32 sub_800D2B18(void)
{
    uint32 flags, result, global_flags;

    FUNCTION_MARKER(0x800D2B18, "d00a");
    flags = r_u32(0x800E4E04);
    result = flags | 0x1000;
    if (flags & 0x1000)
    {
        return result;
    }
    w_u32(0x800E4E04, result);
    global_flags = r_u32(0x800ADB44);
    w_u32(0x800E4BF4, 0);
    result = global_flags | 0x10000000;
    w_u32(0x800ADB44, result);
    return result;
}

uint32 sub_800D85D0(uint32 first_packet, uint32 second_packet, uint32 count, uint32 texture_address, uint32 mode)
{
    uint32 remaining, result, blue_mode;
    uint32 u, width, v, height, right, bottom, page;

    FUNCTION_MARKER(0x800D85D0, "d00a");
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

static uint32 sub_800D64B8(uint32 actor_address, uint32 controller, uint32 output_address)
{
    uint32 primitive_address, state, code, texture_address, packets_address;

    FUNCTION_MARKER(0x800D64B8, "d00a");
    w_u32(actor_address + 0x24, controller);
    primitive_address = sub_8001C50C(0x412, 1, 0, 0x800C5D78, 0x800C5D70);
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
    code = string_code(0x800E4940);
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

uint32 sub_800D3F50(uint32 actor_address, uint32 first_argument, uint32 second_argument)
{
    uint32 result, count, next, value;

    FUNCTION_MARKER(0x800D3F50, "d00a");
    w_u32(actor_address + 0x20, 0);
    result = sub_800D3D40(first_argument, second_argument, 0xCA85);
    if (result)
    {
        w_u32(actor_address + 0x24, 60);
        return 0;
    }
    count = r_u32(actor_address + 0x24);
    if ((sint32)count <= 0)
    {
        return sub_800D3D40(first_argument, second_argument, 0xDC55);
    }
    next = r_u32(actor_address + 0x24);
    value = 360 - (count << 1);
    w_u32(actor_address + 0x20, value);
    w_u32(actor_address + 0x24, next - 1);
    return 1;
}

uint32 sub_800D4140(uint32 actor_address)
{
    uint32 selector, pose_address, root_address, state_address, state, resource_address;
    sint32 identifier, index;

    FUNCTION_MARKER(0x800D4140, "d00a");
    selector = sub_800D4018(actor_address);
    if (!selector)
    {
        return 0;
    }
    if (r_s16(0x800E4FE2) >= 0x30)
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
    sub_800D40A8();
    root_address = r_u32(0x800B7E50);
    index = r_s16(0x800E4FE0);
    state_address = r_u32(root_address + 0x2C);
    identifier = r_s16(root_address + 0x78);
    state = r_u32(state_address);
    resource_address = r_u32(actor_address + 0x20);
    index -= 1;
    w_u32(0x800AE130, state);
    return sub_800D39C4(pose_address, selector, identifier, index, resource_address);
}

uint32 sub_800D4018(uint32 actor_address)
{
    uint32 root_address, link_address, resource_address, result, mode;

    FUNCTION_MARKER(0x800D4018, "d00a");
    root_address = r_u32(0x800B7E50);
    link_address = r_u32(root_address + 0x2C);
    resource_address = r_u32(link_address + 8);
    result = sub_800D3FF8();
    if (!result)
    {
        return 0;
    }
    result = sub_800D3F50(actor_address, resource_address, 0x800AE190);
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

uint32 sub_800C7BAC(sint32 first_angle, sint32 second_angle)
{
    uint32 difference;

    FUNCTION_MARKER(0x800C7BAC, "d00a");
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

uint32 sub_800D39C4(uint32 pose_address, uint32 selector, sint32 identifier, sint32 index, uint32 resource_address)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D39C4, "d00a");
    actor_address = actor_new(4, 0x54);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D35DC, 0x800D394C, 0x800E488C);
    w_u32(actor_address + 0x4C, index);
    if ((sint32)sub_800D376C(actor_address, pose_address, selector, identifier) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x48, resource_address);
    return actor_address;
}

static uint32 sub_800D35DC(uint32 actor_address)
{
    uint32 count, next, scaled, value, primitive_address;
    sint32 quotient;

    FUNCTION_MARKER(0x800D35DC, "d00a");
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

static uint32 sub_800D5F3C(uint32 actor_address)
{
    uint32 object_address, mesh_address, flags;

    FUNCTION_MARKER(0x800D5F3C, "d00a");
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
    sub_800D5C54(actor_address);
    return sub_800D5E84(actor_address);
}

uint32 sub_800CC51C(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CC51C, "d00a");
    if (r_s16(actor_address + 0x8E0) < 49)
    {
        sub_800CBCD0(actor_address);
        sub_800CC2FC(actor_address);
        sub_800CC1A4(actor_address);
        sub_800CC1FC(actor_address);
        sub_800D0F1C_d00a(actor_address);
        sub_800CBC6C(actor_address);
    }
    return sub_800CA6A8(actor_address);
}

uint32 sub_800DC220(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument)
{
    uint32 allocation, mode, packets_address, value;

    FUNCTION_MARKER(0x800DC220, "d00a");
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
    sub_800DBACC(packets_address, actor_address, 1, 0, mode, 1);
    packets_address = r_u32(actor_address + 0x34);
    sub_800DBACC(packets_address, actor_address, 1, 1, mode, 1);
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

uint32 sub_800DC33C(uint32 first_argument, uint32 second_argument, uint32 third_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800DC33C, "d00a");
    actor_address = actor_new(7, 0x80);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800DC084, 0x800DC1F0, 0x800E4A6C);
    if ((sint32)sub_800DC220(actor_address, first_argument, second_argument, third_argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, 0xFFFFFFFF);
    return actor_address;
}

uint32 sub_800DC3EC(uint32 saved_argument)
{
    uint32 actor_address, option_address, first_argument, second_argument, third_argument;

    FUNCTION_MARKER(0x800DC3EC, "d00a");
    first_argument = 0;
    second_argument = 0;
    third_argument = 0;
    actor_address = actor_new(7, 0x80);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800DC084, 0x800DC1F0, 0x800E4A6C);
    option_address = gcl_get_option(100);
    if (option_address)
    {
        first_argument = sub_800219DC(option_address);
        second_argument = sub_800219DC(option_address);
        third_argument = sub_800219DC(option_address);
    }
    if ((sint32)sub_800DC220(actor_address, first_argument, second_argument, third_argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, saved_argument);
    return actor_address;
}

static uint32 sub_800D8964(uint32 first_argument, uint32 second_argument, uint32 third_argument, uint32 fourth_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D8964, "d00a");
    actor_address = actor_new(7, 0x98);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D7E74, 0x800D7E34, 0x800E498C);
    if ((sint32)sub_800D88F8(actor_address, first_argument, second_argument, third_argument, fourth_argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

static uint32 sub_800D3F18(uint32 container_address, uint32 point_address)
{
    FUNCTION_MARKER(0x800D3F18, "d00a");
    if (r_s16(0x800E4FE2) <= 0)
    {
        return 0;
    }
    return sub_800D3E24(container_address, point_address);
}

uint32 sub_800D6004(uint32 actor_address, uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue)
{
    uint32 primitive_address, state, code, texture_address, slot_address, packet_address;
    uint32 index, u, width, v, height, right, bottom, attribute, vertex_address;
    uint32 address, left_address, lane, left_word, right_word, mask, first_word, second_word;

    FUNCTION_MARKER(0x800D6004, "d00a");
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
    code = string_code(0x800E492C);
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

uint32 sub_800D6248(uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue, uint32 unused_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D6248, "d00a");
    (void)unused_argument;
    actor_address = actor_new(5, 0x58);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D5F3C, 0x800D5FC4, 0x800E4934);
    if ((sint32)sub_800D6004(actor_address, reference_address, packed_first, packed_second, first_value_address, second_value_address, red, green, blue) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D4880(uint32 actor_address, uint32 parent_address, sint32 joint_index)
{
    uint32 object_address;

    FUNCTION_MARKER(0x800D4880, "d00a");
    object_address = actor_address + 0x28;
    /* the original diagnostic call has no effects and its result is discarded */
    preserve_result(0x800E48A4);
    sub_800369B8(object_address, 0x3B88, 0x36D, 0);
    attach_character_object_joint(object_address, parent_address, joint_index);
    return 0;
}

uint32 sub_800C7430(uint32 actor_address)
{
    uint32 record_address, flags, callback_address, object_address;

    FUNCTION_MARKER(0x800C7430, "d00a");
    record_address = r_u32(actor_address + 0x900);
    flags = r_u16(record_address + 6);
    if (!(flags & 2))
    {
        return 0;
    }
    object_address = actor_address + 0x9C;
    if (r_s16(record_address + 0x3E) == 0x24)
    {
        callback_address = 0x800C8FA8;
    }
    else
    {
        callback_address = 0x800C93A0;
    }
    w_u32(actor_address + 0x8EC, callback_address);
    w_u32(actor_address + 0x8F4, 0);
    w_u16(actor_address + 0x70, 0);
    w_u16(actor_address + 0x6C, 0);
    sub_800371C4(object_address, 0);
    w_u16(record_address + 6, 0);
    return 1;
}

uint32 sub_800D48F4(uint32 reference_value, uint32 parent_address, sint32 joint_index, uint32 mode, uint32 unused_argument, uint32 source_address, uint32 configuration)
{
    uint32 actor_address;
    uint32 address, left_address, lane, left_word, right_word, mask;
    uint32 first_word, second_word;

    FUNCTION_MARKER(0x800D48F4, "d00a");
    (void)unused_argument;
    actor_address = actor_new(5, 0x124);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D468C, 0x800D4860, 0x800E48B8);
    if ((sint32)sub_800D4880(actor_address, parent_address, joint_index) < 0)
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

static void sub_800D1CAC(uint32 target_value, uint32 record_address)
{
    uint32 value, minimum, comparison;

    FUNCTION_MARKER(0x800D1CAC, "d00a");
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
    minimum = r_u32(0x800E4DEC);
    comparison = (sint32)value < (sint32)minimum;
    if (comparison)
    {
        w_u32(record_address + 0x14, minimum);
    }
    sub_800D108C(0);
}

uint32 sub_800D0CF4(uint32 actor_address)
{
    sint32 state;

    FUNCTION_MARKER(0x800D0CF4, "d00a");
    state = r_s16(actor_address + 0xB22);
    if (state == 8)
    {
        sub_800D061C(actor_address);
    }
    else if (state < 9)
    {
        if (state == 7)
        {
            sub_800D0304(actor_address);
        }
    }
    else if (state == 9)
    {
        sub_800D041C(actor_address);
    }
    else if (state == 10)
    {
        sub_800D0740(actor_address);
    }
    if (r_u32(0x800E4C78) == 1)
    {
        return 1;
    }
    return sub_800CD8CC_d00a(actor_address);
}

uint32 sub_800D1A10(uint32 actor_address)
{
    uint32 counter, index, entry_address, child_address, count, sound_code;
    sint32 selected_sound, sound_value, distance, minimum_distance;

    FUNCTION_MARKER(0x800D1A10, "d00a");
    counter = r_u32(0x800E4C7C) - 1;
    w_u32(0x800E4C7C, counter);
    if ((sint32)counter < 0)
    {
        w_u32(0x800E4C7C, 0);
    }
    counter = r_u32(0x800E4C7C);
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
    w_u32(0x800E4C7C, 0x1E);
    sound_code = sub_800D174C(selected_sound);
    return sub_8003472C(0, sound_code);
}

uint32 sub_800D1AF8(uint32 record_address)
{
    uint32 state, value, link_address, mode, count, limit, result;

    FUNCTION_MARKER(0x800D1AF8, "d00a");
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
        value = r_u32(0x800E4CF0) + 1;
        w_u32(0x800E4CF0, value);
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
    mode = r_u32(0x800E4C78);
    if (!mode)
    {
        value = r_u32(0x800E4DC8) & 1;
        if (!value)
        {
            return 0;
        }
        result = sub_800D14A0_d00a();
        w_u32(record_address + 4, state);
        w_u32(record_address + 8, 0);
        return result;
    }
    if (mode != 1)
    {
        return mode;
    }
    limit = r_u32(0x800E4CF4);
    count = r_u32(0x800E4CF0);
    if ((sint32)count >= (sint32)(limit + 1) && limit != 0xFF)
    {
        return 0xFF;
    }
    if ((sint32)count < 0)
    {
        w_u32(0x800E4CF0, 0);
    }
    result = sub_800D14A0_d00a();
    w_u32(record_address + 4, state);
    w_u32(record_address + 8, 0);
    (void)r_u32(0x800E4CF4);
    (void)r_u32(0x800E4CF0);
    return preserve_result(result);
}

uint32 sub_800DC084(uint32 actor_address)
{
    uint32 message_id, value, buffer_index, packet_address, ordering_table;
    uint32 first_mode, second_mode, index, packet_tag, head_tag;
    sint32 mode;

    FUNCTION_MARKER(0x800DC084, "d00a");
    message_id = r_u32(actor_address + 0x20);
    if (message_id != 0xFFFFFFFF && sub_80027864(actor_address, message_id, 0x3223))
    {
        return request_actor_destruction(actor_address);
    }
    value = r_u32(actor_address + 0x5C) + 1;
    w_u32(actor_address + 0x5C, value);
    sub_800DB92C_d00a();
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
    sub_800DBACC(packet_address, actor_address, 0, buffer_index, first_mode, second_mode);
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

static uint32 sub_800DB92C_d00a(void)
{
    uint32 buffer_index, first_packet, second_packet, third_packet, ordering_table;
    uint32 secondary_table, packet_tag, head_tag, code, result;

    FUNCTION_MARKER(0x800DB92C, "d00a");
    buffer_index = r_u32(0x800AE0A0);
    first_packet = 0x800E4FF0 + (buffer_index << 4);
    ordering_table = r_u32(0x800B416C + (buffer_index << 2));
    sub_800E39D4(first_packet);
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
    second_packet = 0x800E5010 + (((buffer_index << 1) + buffer_index) << 2);
    w_u32(ordering_table + 0x3FC, (head_tag & 0xFF000000) | (first_packet & 0xFFFFFF));
    sub_800931A4(second_packet, 1);
    packet_tag = r_u32(second_packet);
    head_tag = r_u32(ordering_table + 0x3FC);
    buffer_index = r_u32(0x800AE0A0);
    third_packet = 0x800E5030 + (((buffer_index << 1) + buffer_index) << 2);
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

uint32 sub_800CBA3C(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CBA3C, "d00a");
    if (r_s16(actor_address + 0xB92) != 2)
    {
        return 2;
    }
    return sub_800D45D4(0x800AE190, actor_address + 0x20, 0x8F);
}

uint32 sub_800D180C(void)
{
    uint32 now, previous;

    FUNCTION_MARKER(0x800D180C, "d00a");
    if (r_s32(0x800E4DD0) >= 6000)
    {
        return 0;
    }
    now = get_frame_clock();
    previous = r_u32(0x800E4DD4);
    if ((sint32)(now - previous) < 0x29)
    {
        return 1;
    }
    if (r_s16(0x800E4DDA))
    {
        sub_80034898(0x800AE190, 10, 2);
    }
    now = get_frame_clock();
    w_u32(0x800E4DD4, now);
    return now;
}

static uint32 sub_800D2848_d00a(uint32 actor_address)
{
    uint32 message_words[2];
    uint32 count, message_address, code;

    FUNCTION_MARKER(0x800D2848, "d00a");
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
            w_u16(0x800E4DDA, 1);
        }
        else if (code == 0xED7F)
        {
            w_u16(0x800E4DDA, 0);
        }
        count -= 1;
        message_address += 0x14;
    } while ((sint32)count > 0);
    return message_address;
}

uint32 sub_800E0E38(uint32 object_address, uint32 record_address)
{
    uint32 light_count, result;

    FUNCTION_MARKER(0x800E0E38, "d00a");
    light_count = r_u32(record_address);
    result = sub_80033DE8(object_address, record_address + 4, light_count);
    return sub_800D5620(object_address, result);
}

uint32 sub_800C77A8(uint32 actor_address)
{
    uint32 record_address;

    FUNCTION_MARKER(0x800C77A8, "d00a");
    if (sub_800C7518() || sub_800C7430(actor_address) || sub_800C76EC(actor_address))
    {
        record_address = r_u32(actor_address + 0x900);
        w_u16(record_address, 1);
        return 1;
    }
    return 0;
}

uint32 sub_800CD654(uint32 actor_address)
{
    uint32 vector_address, hazard_address, hazard_data, zone, mask;
    sint32 selector;

    FUNCTION_MARKER(0x800CD654, "d00a");
    vector_address = actor_address + 0xBE0;
    selector = r_s8(actor_address + 0xBA0);
    sub_800D3A8C(selector, vector_address);
    hazard_address = r_u32(actor_address + 0x4C);
    hazard_data = r_u32(hazard_address + 8);
    zone = sub_8005E6E8(hazard_data, xport_guest_ref(vector_address), 0xFFFFFFFF);
    hazard_address = r_u32(actor_address + 0x4C);
    w_u32(actor_address + 0xBF4, zone);
    mask = r_u32(hazard_address);
    w_u32(actor_address + 0xBF8, mask);
    return mask;
}

uint32 sub_800CDAD0(uint32 actor_address)
{
    uint32 value;

    FUNCTION_MARKER(0x800CDAD0, "d00a");
    w_u16(actor_address + 0xB22, 5);
    w_u16(actor_address + 0xB24, 5);
    value = sub_800D3BC0();
    w_u8(actor_address + 0xBA0, value);
    w_u32(actor_address + 0xB28, 0);
    return value;
}

uint32 sub_800CE22C(uint32 actor_address)
{
    uint32 timer, flags, mask;

    FUNCTION_MARKER(0x800CE22C, "d00a");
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

static uint32 sub_800CF0B0(uint32 actor_address)
{
    uint32 hazard_address, mask, bits, hazard_data, zone, prior_zone;
    sint32 distance;

    FUNCTION_MARKER(0x800CF0B0, "d00a");
    sub_800CCF54();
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

uint32 sub_800CF14C(uint32 actor_address)
{
    uint32 flags, previous, value, frame;

    FUNCTION_MARKER(0x800CF14C, "d00a");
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

uint32 sub_800CF5C4(uint32 actor_address)
{
    sint32 state;
    uint32 value;

    FUNCTION_MARKER(0x800CF5C4, "d00a");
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
            sub_800CD228(actor_address);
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
    sub_800CD228(actor_address);
    w_u32(actor_address + 0xB28, 0);
    return 0;
}

static uint32 sub_800CC0FC(uint32 actor_address)
{
    uint32 hazard_address, hazard_data, position_address, predicate, result, flags;
    sint32 first_value, second_value, third_value;

    FUNCTION_MARKER(0x800CC0FC, "d00a");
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
    predicate = sub_800D3F18(hazard_data, position_address);
    if (!predicate)
    {
        return 0;
    }
    first_value = r_s16(actor_address + 0xB8C);
    second_value = r_s16(actor_address + 0xB8E);
    third_value = r_s16(actor_address + 0xB90);
    result = sub_800D3BD0_d00a(hazard_data, position_address, first_value, second_value, third_value);
    if ((sint32)result < 0)
    {
        return result;
    }
    flags = r_u8(actor_address + 0xBA1) | 0x10;
    w_u8(actor_address + 0xBA1, flags);
    return flags;
}

uint32 sub_800CC58C(uint32 actor_address)
{
    uint32 record_address, record_flags, mode, direction, angle, frame_flag, actor_flag, result;
    sint32 current, target;

    FUNCTION_MARKER(0x800CC58C, "d00a");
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

uint32 sub_800CC1A4(uint32 actor_address)
{
    uint32 result;

    FUNCTION_MARKER(0x800CC1A4, "d00a");
    w_u8(actor_address + 0xBA1, 0);
    sub_800CBD78();
    if (r_u32(0x800E4C78) == 1)
    {
        return 1;
    }
    result = sub_800CBCF4(actor_address);
    result = sub_800CBF38(actor_address);
    return sub_800CC0FC(actor_address);
}

uint32 sub_800CF698(uint32 actor_address)
{
    uint32 predicate, frame, flags;

    FUNCTION_MARKER(0x800CF698, "d00a");
    if (r_s16(actor_address + 0xB24) == 3)
    {
        predicate = sub_800CDCB4(actor_address);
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
        return sub_800CD9A8(actor_address);
    }
    if (r_s32(actor_address + 0xB98) < 2)
    {
        return 1;
    }
    return sub_800CD6D4(actor_address);
}

uint32 sub_800D08C4(uint32 actor_address)
{
    uint32 flags, result;

    FUNCTION_MARKER(0x800D08C4, "d00a");
    if (sub_800CE544(actor_address))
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
        sub_800CD9A8(actor_address);
    }
    flags = r_u8(actor_address + 0xBA1);
    if (flags & 0x10)
    {
        result = sub_800CDAD0(actor_address);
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

void sub_800E0F14(uint32 packet_address, sint32 packet_count)
{
    FUNCTION_MARKER(0x800E0F14, "d00a");
    if (packet_count > 0)
    {
        do
        {
            sub_800E3994(packet_address);
            w_u8(packet_address + 4, 0x80);
            w_u8(packet_address + 5, 0x80);
            w_u8(packet_address + 6, 0x80);
            packet_count -= 1;
            packet_address += 0x28;
        } while (packet_count > 0);
    }
}

static uint32 sub_800C8EFC(uint32 actor_address, sint32 state)
{
    uint32 predicate, record_address, result;

    FUNCTION_MARKER(0x800C8EFC, "d00a");
    w_u16(actor_address + 0xB90, 0);
    if (state == 0)
    {
        w_u16(actor_address + 0x8E0, 0x15);
        sub_80036E78(actor_address + 0x9C, r_s16(0x800C5AEA), 0, 4);
    }
    predicate = sub_800C77A8(actor_address);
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
    w_u32(actor_address + 0x8EC, 0x800C8060);
    w_u32(actor_address + 0x8F4, 0);
    w_u16(actor_address + 0x70, 0);
    w_u16(actor_address + 0x6C, 0);
    return sub_800371C4(actor_address + 0x9C, 0);
}

static uint32 sub_800C9ACC(uint32 actor_address, sint32 state)
{
    uint32 flags, result;
    sint32 motion;

    FUNCTION_MARKER(0x800C9ACC, "d00a");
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
                motion = r_s16(0x800C5B14);
            }
            else
            {
                w_u16(actor_address + 0x8E0, 0x2C);
                motion = r_s16(0x800C5B18);
            }
        }
        else if (r_s16(actor_address + 0xB5A) < 0x5A)
        {
            w_u16(actor_address + 0x8E0, 0x2B);
            motion = r_s16(0x800C5B16);
        }
        else
        {
            w_u16(actor_address + 0x8E0, 0x2D);
            motion = r_s16(0x800C5B1A);
        }
        sub_80036E78(actor_address + 0x9C, motion, 0, 4);
    }
    result = r_s16(actor_address + 0xB6);
    if (result == 0)
    {
        return result;
    }
    w_u32(actor_address + 0x8EC, 0x800C8060);
    w_u32(actor_address + 0x8F4, 0);
    w_u16(actor_address + 0x70, 0);
    w_u16(actor_address + 0x6C, 0);
    return sub_800371C4(actor_address + 0x9C, 0);
}

uint32 sub_800E172C(uint32 actor_address, uint32 owner_value, uint32 source_value, uint32 side_length, uint32 mode)
{
    uint32 square, scaled, block_address, packet_address;
    sint32 packet_count;

    FUNCTION_MARKER(0x800E172C, "d00a");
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
    sub_800E0F14(packet_address, packet_count);
    block_address = r_u32(actor_address + 0x48);
    packet_address = r_u32(block_address + 0x3C);
    sub_800E0F14(packet_address, packet_count);
    return 0;
}

uint32 sub_800E17F8(uint32 owner_value, uint32 source_value, uint32 side_length, uint32 mode)
{
    uint32 actor_address, result;

    FUNCTION_MARKER(0x800E17F8, "d00a");
    actor_address = actor_new(3, 0x6C);
    if (actor_address == 0)
    {
        return actor_address;
    }
    actor_set_named(actor_address, 0x800E1300, 0x800E16FC, 0x800E4B00);
    result = sub_800E172C(actor_address, owner_value, source_value, side_length, mode);
    if ((sint32)result < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x60, 1);
    result = string_code(0x800E4B0C);
    w_u32(actor_address + 0x20, result);
    return actor_address;
}

uint32 sub_800DB1F4(uint32 first_word, uint32 second_word, uint32 third_word, uint32 fourth_word, uint32 fifth_word, uint32 sixth_word)
{
    uint32 actor_address, result;

    FUNCTION_MARKER(0x800DB1F4, "d00a");
    actor_address = actor_new(3, 0x70);
    if (actor_address == 0)
    {
        return actor_address;
    }
    actor_set_named(actor_address, 0x800DA938, 0x800DAC2C, 0x800E4A54);
    result = sub_800DAF18(actor_address, first_word, second_word, third_word, fourth_word, fifth_word, sixth_word);
    if ((sint32)result < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800C9754(uint32 actor_address, sint32 state)
{
    uint32 flags, predicate, record_address, result;

    FUNCTION_MARKER(0x800C9754, "d00a");
    flags = r_u32(actor_address + 0xB70);
    w_u16(actor_address + 0x8E6, 0);
    w_u16(actor_address + 0xB90, 0);
    w_u32(actor_address + 0xB70, flags | 8);
    if (state == 0)
    {
        w_u16(actor_address + 0x8E0, 0x20);
        sub_80036E78(actor_address + 0x9C, r_s16(0x800C5B00), 0, 4);
    }
    predicate = sub_800C77A8(actor_address);
    if (predicate)
    {
        return predicate;
    }
    if (state == 10)
    {
        w_u32(actor_address + 0x8DC, 1);
        w_u16(actor_address + 0x8E0, 0x25);
        sub_80036E78(actor_address + 0x9C, r_s16(0x800C5B0A), 0, 4);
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
    w_u32(actor_address + 0x8EC, 0x800C989C);
    w_u32(actor_address + 0x8F4, 0);
    w_u16(actor_address + 0x70, 0);
    w_u16(actor_address + 0x6C, 0);
    return sub_800371C4(actor_address + 0x9C, 0);
}

uint32 sub_800C6DA0(uint32 actor_address)
{
    uint32 index, value, input_address, slot;
    sint32 count, direction;

    FUNCTION_MARKER(0x800C6DA0, "d00a");
    for (index = 0; index < 8; index += 1)
    {
        value = r_u16(0x800C5AB0 + index * 2);
        w_u32(actor_address + 0xBB0 + index * 4, value);
    }
    input_address = gcl_get_option(0x74);
    if (input_address)
    {
        count = (sint32)sub_800C6D44(input_address, actor_address + 0xBB4);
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
    count = (sint32)sub_800C6CE8(input_address, actor_address + 0xBD0);
    if (count < 5)
    {
        return 0;
    }
    preserve_result(0);
    return 0xFFFFFFFF;
}

static uint32 sub_800CD78C(uint32 actor_address)
{
    uint32 substate;

    FUNCTION_MARKER(0x800CD78C, "d00a");
    if (r_u8(actor_address + 0xB7C) == 0xFF)
    {
        sub_800CD480(actor_address);
        w_u16(actor_address + 0xB20, 1);
        if (r_u32(0x800E4CA0) == 1)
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

uint32 sub_800CDB0C(uint32 actor_address)
{
    uint32 hazard_address, hazard_data, zone, prior_zone;
    sint32 distance;

    FUNCTION_MARKER(0x800CDB0C, "d00a");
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

uint32 sub_800C85FC(uint32 actor_address, sint32 state)
{
    uint32 record_address, record_flags, value, predicate, angle, height;

    FUNCTION_MARKER(0x800C85FC, "d00a");
    record_address = r_u32(actor_address + 0x900);
    record_flags = r_u16(record_address);
    value = r_u32(0x800E4C54);
    w_u16(record_address, record_flags | 0x9F);
    w_u16(actor_address + 0xB90, value);
    if (state == 0)
    {
        w_u16(actor_address + 0x8E0, 0xD);
        sub_80036E78(actor_address + 0x9C, r_s16(0x800C5ADA), 0, 4);
    }
    predicate = sub_800C77A8(actor_address);
    if (predicate)
    {
        return predicate;
    }
    if (!(r_u32(actor_address + 0xB38) & 0x2000000))
    {
        w_u32(actor_address + 0x8EC, 0x800C8060);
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

uint32 sub_800CD6EC(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CD6EC, "d00a");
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

static uint32 sub_800CF538(uint32 actor_address)
{
    sint32 substate;
    uint32 counter;

    FUNCTION_MARKER(0x800CF538, "d00a");
    substate = r_s16(actor_address + 0xB26);
    if (substate == 1)
    {
        if (sub_800CE544(actor_address))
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
            sub_800CCF54_d00a(actor_address);
        }
        counter = r_u32(actor_address + 0xB28);
        w_u32(actor_address + 0xB28, counter + 1);
    }
    return 0;
}

uint32 sub_800CA8FC(uint32 actor_address, sint32 state)
{
    uint32 result, resource_address;

    FUNCTION_MARKER(0x800CA8FC, "d00a");
    if (state == 0)
    {
        w_u16(actor_address + 0x8E2, 10);
        sub_80036ED8(actor_address + 0x9C, r_s16(0x800C5AD4), 0, 4, 0x3FE);
    }
    if (!(r_u32(actor_address + 0xB38) & 2))
    {
        w_u16(actor_address + 0x8E2, 0);
        result = sub_80036ED8(actor_address + 0x9C, r_s16(0x800C5AC0), 0, 4, 0);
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

uint32 sub_800D0AA8(uint32 actor_address)
{
    sint32 substate;
    uint32 flags;

    FUNCTION_MARKER(0x800D0AA8, "d00a");
    substate = r_s16(actor_address + 0xB24);
    if (substate == 0x20)
    {
        sub_800CDC98(actor_address);
    }
    else if (substate == 0x21)
    {
        sub_800CF538(actor_address);
    }
    else if (substate == 0x22)
    {
        sub_800CF5C4(actor_address);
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
        return sub_800CD9A8(actor_address);
    }
    if (flags & 0x10)
    {
        return sub_800CDAD0(actor_address);
    }
    if (flags & 4)
    {
        return sub_800CD890(actor_address);
    }
    return 0;
}

uint32 sub_800C8960(uint32 actor_address, sint32 state)
{
    uint32 record_address, record_flags, value, flags, callback_address, reset_motion, angle, height;
    sint32 motion;

    FUNCTION_MARKER(0x800C8960, "d00a");
    record_address = r_u32(actor_address + 0x900);
    record_flags = r_u16(record_address);
    value = r_u32(0x800E4C54);
    w_u16(record_address, record_flags | 0x9F);
    flags = r_u32(actor_address + 0xB38);
    w_u16(actor_address + 0xB90, value);
    if (state == 0)
    {
        if (flags & 0x10000)
        {
            w_u16(actor_address + 0x8E0, 3);
            motion = r_s16(0x800C5AC6);
        }
        else
        {
            w_u16(actor_address + 0x8E0, 5);
            motion = r_s16(0x800C5ACA);
        }
        sub_80036E78(actor_address + 0x9C, motion, 0, 4);
        sub_800371C4(actor_address + 0x9C, actor_address + 0x724);
    }
    sub_800C7C00(actor_address);
    if (sub_800C77A8(actor_address))
    {
        return 0x30000;
    }
    reset_motion = 0;
    if (!(flags & 0x30000))
    {
        callback_address = 0x800C8060;
        reset_motion = 1;
    }
    else if (flags & 0x40000)
    {
        callback_address = 0x800C8AF0;
    }
    else if (flags & 0x80000)
    {
        callback_address = 0x800C8BBC;
    }
    else if (flags & 0x100000)
    {
        callback_address = 0x800C8BC4;
        reset_motion = 1;
    }
    else if (flags & 0x200000)
    {
        callback_address = 0x800C8E14;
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

uint32 sub_800C6E7C(uint32 actor_address)
{
    uint32 input_address;
    sint32 count;

    FUNCTION_MARKER(0x800C6E7C, "d00a");
    w_u8(actor_address + 0xC34, 0);
    input_address = gcl_get_option(0x6A);
    if (input_address == 0)
    {
        return 0;
    }
    count = (sint32)sub_800C6C8C(input_address, actor_address + 0xC35);
    if (count >= 8)
    {
        preserve_result(0);
        return 0xFFFFFFFF;
    }
    w_u8(actor_address + 0xC34, count);
    return 0;
}

static uint32 sub_800C851C(uint32 actor_address, sint32 state)
{
    uint32 record_address, record_flags, value, predicate, angle, height;

    FUNCTION_MARKER(0x800C851C, "d00a");
    record_address = r_u32(actor_address + 0x900);
    record_flags = r_u16(record_address);
    value = r_u32(0x800E4C54);
    w_u16(record_address, record_flags | 0x9F);
    w_u16(actor_address + 0xB90, value);
    if (state == 0)
    {
        w_u16(actor_address + 0x8E0, 0x10);
        sub_80036E78(actor_address + 0x9C, r_s16(0x800C5AE0), 0, 4);
    }
    predicate = sub_800C77A8(actor_address);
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
    w_u32(actor_address + 0x8EC, 0x800C8060);
    w_u32(actor_address + 0x8F4, 0);
    w_u16(actor_address + 0x70, 0);
    w_u16(actor_address + 0x6C, 0);
    return sub_800371C4(actor_address + 0x9C, 0);
}

static uint32 sub_800CD830(uint32 actor_address)
{
    uint32 sentinel, substate;

    FUNCTION_MARKER(0x800CD830, "d00a");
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

static uint32 sub_800C8AF0(uint32 actor_address, sint32 state)
{
    uint32 record_address, record_flags, value, angle, predicate;

    FUNCTION_MARKER(0x800C8AF0, "d00a");
    record_address = r_u32(actor_address + 0x900);
    record_flags = r_u16(record_address);
    value = r_u32(0x800E4C54);
    w_u16(record_address, record_flags | 0x9F);
    w_u16(actor_address + 0xB90, value);
    if (state == 0)
    {
        w_u16(actor_address + 0x8E0, 4);
        sub_80036E78(actor_address + 0x9C, r_s16(0x800C5AC8), 0, 0);
        sub_800CBBE8(actor_address, 3);
        sub_800371C4(actor_address + 0x9C, actor_address + 0x724);
    }
    sub_800C7C00(actor_address);
    angle = r_u32(actor_address + 0xC28);
    w_u16(actor_address + 0x6E, angle);
    predicate = sub_800C77A8(actor_address);
    if (predicate)
    {
        return predicate;
    }
    w_u32(actor_address + 0x8EC, 0x800C8960);
    w_u32(actor_address + 0x8F4, 0);
    w_u16(actor_address + 0x70, 0);
    w_u16(actor_address + 0x6C, 0);
    w_u16(actor_address + 0x64, 0);
    w_u16(actor_address + 0x68, 0);
    return 0x800C8960;
}

uint32 sub_800CD9A8(uint32 actor_address)
{
    sint32 mode;
    uint32 flags, result;

    FUNCTION_MARKER(0x800CD9A8, "d00a");
    mode = r_s32(0x800AE1A4);
    if (mode == 5)
    {
        w_u16(actor_address + 0xB22, 1);
        result = 8;
        w_u16(actor_address + 0xB24, result);
    }
    else if (mode == 200)
    {
        sub_800CCFDC(actor_address);
        sub_800D1110_d00a();
        flags = r_u32(actor_address + 0xB70);
        w_u16(actor_address + 0xB22, 1);
        result = (flags & 0x10) ? 0xF : 6;
        w_u16(actor_address + 0xB24, result);
    }
    else if (mode == 0xFF)
    {
        sub_800CCFDC(actor_address);
        sub_800D1110_d00a();
        w_u16(actor_address + 0xB22, 7);
        result = 0x10;
        w_u16(actor_address + 0xB24, result);
    }
    else
    {
        sub_800CCFDC(actor_address);
        flags = r_u32(actor_address + 0xB70);
        w_u16(actor_address + 0xB22, 1);
        result = (flags & 0x10) ? 0xE : 5;
        w_u16(actor_address + 0xB24, result);
        w_u8(actor_address + 0xB9C, 0);
    }
    w_u32(actor_address + 0xB28, 0);
    return result;
}

static uint32 sub_800C64E8(uint32 actor_address)
{
    uint32 object_address, selection_address, previous_state, flags, output_address, hazard_address, mask, visible;

    FUNCTION_MARKER(0x800C64E8, "d00a");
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

static uint32 sub_800CDF10_d00a(uint32 actor_address)
{
    uint32 resource_address, data_address, table_address, descriptor_address, selector;
    uint32 source_address, source_tail, destination_address, index, value, zone;
    uint32 address, left_address, lane, left_word, right_word, mask, first_word, second_word;
    sint32 count, limit;

    FUNCTION_MARKER(0x800CDF10, "d00a");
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

uint32 sub_800D061C(uint32 actor_address)
{
    sint32 substate, current_distance, base_distance;
    uint32 phase_result;

    FUNCTION_MARKER(0x800D061C, "d00a");
    substate = r_s16(actor_address + 0xB24);
    if (substate == 0x12)
    {
        sub_800CCF54_d00a(actor_address);
        if (sub_800CE5B8(actor_address))
        {
            w_u16(actor_address + 0xB24, 0x13);
            w_u32(actor_address + 0xB28, 0);
        }
    }
    else if (substate == 0x13)
    {
        sub_800CCF54_d00a(actor_address);
        if (sub_800CE544(actor_address))
        {
            w_u16(actor_address + 0xB24, 0x14);
            w_u32(actor_address + 0xB28, 0);
        }
    }
    else if (substate == 0x14)
    {
        phase_result = sub_800CF0B0(actor_address);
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
            return sub_800D10AC();
        }
        sub_800CD760(actor_address);
    }
    if (r_s16(actor_address + 0xB92) == 2)
    {
        w_u32(actor_address + 0xB98, 0xFF);
    }
    return sub_800D10AC();
}

static uint32 sub_800CD8CC_d00a(uint32 actor_address)
{
    uint32 result, sentinel, hazard_address, hazard_data, predicate, can_move;

    FUNCTION_MARKER(0x800CD8CC, "d00a");
    w_u32(0x800E4CA0, 0);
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

uint32 sub_800D0304(uint32 actor_address)
{
    sint32 substate;
    uint32 predicate, selection;

    FUNCTION_MARKER(0x800D0304, "d00a");
    substate = r_s16(actor_address + 0xB24);
    if (substate == 0xE)
    {
        predicate = sub_800CE2C0(actor_address);
        if (predicate == 0)
        {
            return predicate;
        }
        sub_800CD760(actor_address);
        selection = r_u32(0x800E4C78) ? 0xF6 : 0xF0;
        w_u16(actor_address + 0xB4A, selection);
        w_u32(actor_address + 0xB98, 0xFF);
        return sub_800D10AC();
    }
    if (substate == 0x10)
    {
        predicate = sub_800CE358(actor_address);
        if (predicate == 0)
        {
            return predicate;
        }
        if (r_s16(0x800E4DE0) < 2)
        {
            sub_800CD830(actor_address);
        }
        else
        {
            sub_800D10AC();
            sub_800CD78C(actor_address);
        }
        w_u32(actor_address + 0xB98, 0xFF);
        return 0xFF;
    }
    if (substate == 0x11)
    {
        sub_800D10AC();
        sub_800CD6EC(actor_address);
        w_u16(actor_address + 0xB4A, 0xF6);
        w_u32(actor_address + 0xB98, 0xFF);
        return 0xFF;
    }
    return substate < 0x11 ? 0xE : 0x11;
}
