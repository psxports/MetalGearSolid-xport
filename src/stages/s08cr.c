#include "s08cr.h"
#include "../batch.h"
#include <stdlib.h>
#include <string.h>

uint32 sub_800D0D30(uint32 option)
{
    FUNCTION_MARKER(0x800D0D30, "s08cr");
    return gcl_option_integer_or(option & 0xFF, 0);
}

uint32 sub_800D0D54(uint32 option, uint32 default_value)
{
    uint32 parameter_address;

    FUNCTION_MARKER(0x800D0D54, "s08cr");
    parameter_address = gcl_get_option(option & 0xFF);
    if (parameter_address)
        return gcl_parameter_to_int(parameter_address) & 0xFFFF;
    return default_value & 0xFFFF;
}

uint32 sub_800D0D9C(uint32 option)
{
    FUNCTION_MARKER(0x800D0D9C, "s08cr");
    return sub_800D0D54(option & 0xFF, 0) & 0xFFFF;
}

uint32 sub_800D0DC0(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address)
{
    uint32 parameter_address;

    FUNCTION_MARKER(0x800D0DC0, "s08cr");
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

uint32 sub_800D0E40(uint32 option, uint32 vector_address)
{
    FUNCTION_MARKER(0x800D0E40, "s08cr");
    return sub_800D0DC0(option & 0xFF, 0, 0, 0, vector_address);
}

uint32 sub_800D0E70(uint32 message_id, uint32 candidate_count, uint32 codes_address)
{
    uint32 message_storage;
    uint32 message_address;
    uint32 remaining;
    uint32 code;
    uint32 index;
    uint32 result;

    FUNCTION_MARKER(0x800D0E70, "s08cr");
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
                w_u32(0x800D4020, r_u16(message_address + 6));
            }
        }
        --remaining;
        message_address += 20;
    }
    return result;
}

uint32 sub_800D0F20(void)
{
    FUNCTION_MARKER(0x800D0F20, "s08cr");
    return r_u32(0x800D4020);
}

uint32 sub_800D0F60(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address)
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

    FUNCTION_MARKER(0x800D0F60, "s08cr");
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

uint32 sub_800D1220(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result)
{
    uint32 entry_address;
    uint32 index;
    uint32 resource_address;
    uint32 result;

    FUNCTION_MARKER(0x800D1220, "s08cr");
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

sint32 sub_800D1834(uint32 actor_address, uint32 flags, uint32 duration)
{
    uint32 packets_address;
    uint32 draw_mode;
    uint32 first_word;
    uint32 second_word;
    uint32 third_word;
    uint32 fourth_word;
    uint32 brightness;

    FUNCTION_MARKER(0x800D1834, "s08cr");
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

uint32 sub_800D15A8(uint32 actor_address)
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

    FUNCTION_MARKER(0x800D15A8, "s08cr");
    if (r_u32(0x800AE0A8) == 0)
    {
        message = sub_800D0E70(r_u16(actor_address + 0x20), 2, 0x800C5CF0);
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

uint32 sub_800D1960(uint32 flags, uint32 duration)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D1960, "s08cr");
    actor_address = actor_new(3, 60);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800D15A8, 0x800D1804, 0x800D3D70);
    if (sub_800D1834(actor_address, flags, duration) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, 0x62FE);
    return actor_address;
}

uint32 sub_800D1A00(uint32 message_id)
{
    uint32 actor_address;
    uint32 flags;
    uint32 duration;

    FUNCTION_MARKER(0x800D1A00, "s08cr");
    actor_address = actor_new(3, 60);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800D15A8, 0x800D1804, 0x800D3D70);
    flags = sub_800D0D30(109);
    duration = sub_800D0D30(115);
    if (sub_800D1834(actor_address, flags, duration) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, message_id);
    return actor_address;
}

sint32 sub_800D1E7C(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 packets_address;
    uint32 source_address;
    uint32 destination_address;
    uint32 first_word, second_word, third_word, fourth_word;
    uint32 color;

    FUNCTION_MARKER(0x800D1E7C, "s08cr");
    packets_address = allocate_heap2_block(224);
    w_u32(actor_address + 0x30, packets_address);
    if (packets_address == 0)
        report_assertion(0x800D3D7C, 195);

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

uint32 sub_800D2148(uint32 time_value, uint32 enable_value)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D2148, "s08cr");
    actor_address = actor_new(3, 84);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800D1AAC, 0x800D1E4C, 0x800D3D7C);
    if (sub_800D1E7C(actor_address, time_value, enable_value) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, 0x7A05);
    return actor_address;
}

uint32 sub_800D21F4(uint32 message_id)
{
    uint32 actor_address;
    uint32 time_value;
    uint32 enable_value;

    FUNCTION_MARKER(0x800D21F4, "s08cr");
    actor_address = actor_new(3, 84);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800D1AAC, 0x800D1E4C, 0x800D3D7C);
    time_value = sub_800D0D30(116);
    enable_value = sub_800D0D30(101);
    if (sub_800D1E7C(actor_address, time_value, enable_value) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, message_id);
    return actor_address;
}

uint32 sub_800D1AAC(uint32 actor_address)
{
    uint32 message, state, ordering_address, frame, packets_address;
    uint32 field_address, threshold, progress, product, divisor, brightness;
    uint32 colors[2];
    uint32 index, packet_address, packet_tag, head, linked, color, frame_offset;
    uint32 result, remaining;

    FUNCTION_MARKER(0x800D1AAC, "s08cr");
    if (r_u32(0x800AE0A8) == 0)
    {
        message = sub_800D0E70(r_u16(actor_address + 0x20), 2, 0x800C5CF4);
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

uint32 sub_800CC360(uint32 unused_parameter, uint32 vector_address)
{
    uint32 count;
    uint32 parameter_address;

    FUNCTION_MARKER(0x800CC360, "s08cr");
    count = 0;
    while ((parameter_address = gcl_next_parameter()) != 0)
    {
        gcl_parameter_to_vector(parameter_address, vector_address);
        vector_address += 8;
        ++count;
    }
    return count;
}

uint32 sub_800CD400(uint32 unused_parameter, uint32 vector_address)
{
    uint32 count;
    uint32 parameter_address;

    FUNCTION_MARKER(0x800CD400, "s08cr");
    count = 0;
    while ((parameter_address = gcl_next_parameter()) != 0)
    {
        gcl_parameter_to_vector(parameter_address, vector_address);
        vector_address += 8;
        ++count;
    }
    return count;
}

uint32 sub_800CE000(uint32 unused_parameter, uint32 vector_address)
{
    uint32 count;
    uint32 parameter_address;

    FUNCTION_MARKER(0x800CE000, "s08cr");
    count = 0;
    while ((parameter_address = gcl_next_parameter()) != 0)
    {
        gcl_parameter_to_vector(parameter_address, vector_address);
        vector_address += 8;
        ++count;
    }
    return count;
}

uint32 sub_800CF7F4(uint32 unused_parameter, uint32 vector_address)
{
    uint32 count;
    uint32 parameter_address;

    FUNCTION_MARKER(0x800CF7F4, "s08cr");
    count = 0;
    while ((parameter_address = gcl_next_parameter()) != 0)
    {
        gcl_parameter_to_vector(parameter_address, vector_address);
        vector_address += 8;
        ++count;
    }
    return count;
}

uint32 sub_800C8F10(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800C8F10, "s08cr");
    actor_address = actor_new(4, 0xE84);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800C7FE0, 0x800C8A74, 0x800D368C);
    if ((sint32)sub_800C8C30(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800C9210(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800C9210, "s08cr");
    actor_address = actor_new(5, 0x2C);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800C8FA4, 0x800C9040, 0x800D369C);
    if ((sint32)sub_800C9108(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D2940(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D2940, "s08cr");
    actor_address = actor_new(5, 0x3C);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800D27B0, 0x800D2808, 0x800D3D94);
    if ((sint32)sub_800D2830(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D2F70(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D2F70, "s08cr");
    actor_address = actor_new(7, 0x40);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800D29D4, 0x800D2CDC, 0x800D3DAC);
    if ((sint32)sub_800D2D0C(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D3388(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D3388, "s08cr");
    actor_address = actor_new(5, 0x34);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800D318C, 0x800D3204, 0x800D3DB4);
    if ((sint32)sub_800D32B8(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D3108(uint32 actor_address)
{
    uint32 parameter, value;

    FUNCTION_MARKER(0x800D3108, "s08cr");
    parameter = gcl_get_option(0x63);
    if (parameter == 0)
        return 0xFFFFFFFF;
    parameter = gcl_next_parameter();
    gcl_parameter_to_vector(parameter, actor_address + 0x20);
    parameter = gcl_next_parameter();
    gcl_parameter_to_vector(parameter, actor_address + 0x28);
    value = gcl_option_integer_or(0x61, 0x140);
    w_u32(actor_address + 0x30, value);
    value = sub_800D0D30(0x6D);
    w_u32(actor_address + 0x34, value);
    return 0;
}

uint32 sub_800D32B8(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 value, child;

    FUNCTION_MARKER(0x800D32B8, "s08cr");
    (void)context;
    w_u32(actor_address + 0x20, argument);
    w_u32(actor_address + 0x28, 1);
    value = sub_800D0D30(0x74);
    w_u32(actor_address + 0x2C, value);
    value = sub_800D0D30(0x65);
    w_u32(actor_address + 0x30, value);
    child = actor_new(2, 0x40);
    w_u32(actor_address + 0x24, child);
    if (child == 0)
        return 0xFFFFFFFF;
    actor_set_named(child, 0x800D3004, 0x800D30F8, 0x800D3DB4);
    sub_800D3108(child);
    w_u32(child + 0x38, actor_address + 0x2C);
    w_u32(child + 0x3C, actor_address + 0x28);
    w_u32(actor_address + 0x28, 0);
    return 0;
}

uint32 sub_800D3204(uint32 actor_address)
{
    uint32 owned, child, flags, state, holder, object_address, value, result;

    FUNCTION_MARKER(0x800D3204, "s08cr");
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

uint32 sub_800D318C(uint32 actor_address)
{
    uint32 message_id, selection, result, procedure;

    FUNCTION_MARKER(0x800D318C, "s08cr");
    message_id = r_u16(actor_address + 0x20);
    selection = sub_800D0E70(message_id, 1, 0x800C5CFC);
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

uint32 sub_800CF534(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800CF534, "s08cr");
    actor_address = actor_new(4, 0x3C0);
    if (!actor_address)
        return 0;
    actor_set_named(actor_address, 0x800CEA80, 0x800CF07C, 0x800D3D28);
    if ((sint32)sub_800CF18C(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800CF18C(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 parameter_address, value;

    FUNCTION_MARKER(0x800CF18C, "s08cr");
    w_u32(actor_address + 0x3B0, 0);
    w_u32(actor_address + 0x48, 0);
    w_u32(actor_address + 0x3AC, 0xFF);
    w_u32(actor_address + 0x24, argument);
    w_u32(actor_address + 0x20, context);
    w_u32(0x800AE130, context);
    parameter_address = gcl_get_option(0x62);
    if (!parameter_address)
        return 0xFFFFFFFF;
    sub_800CE000(parameter_address, actor_address + 0x34);
    parameter_address = gcl_get_option(0x68);
    if (parameter_address)
        value = sub_800219DC(parameter_address);
    else
        value = 0;
    w_u32(actor_address + 0x44, value);
    value = sub_800CF0BC(actor_address);
    return (sint32)value < 0 ? 0xFFFFFFFF : 0;
}

uint32 sub_800CE104(uint32 actor_address, uint32 packet_address, uint32 count, uint32 texture_address, uint32 incoming_result)
{
    uint32 remaining, x, width, y, height, right, bottom, clut, result;

    FUNCTION_MARKER(0x800CE104, "s08cr");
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

uint32 sub_800CF0BC(uint32 actor_address)
{
    uint32 texture_address, primitive_address, packet_address, result;

    FUNCTION_MARKER(0x800CF0BC, "s08cr");
    texture_address = sub_8001E310(string_code(0x800D3D20));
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
    result = sub_800CE104(actor_address, packet_address, 17, texture_address, 200);
    packet_address = r_u32(primitive_address + 0x44);
    sub_800CE104(actor_address, packet_address, 17, texture_address, result);
    return 0;
}

uint32 sub_800CE1C4(uint32 actor_address, uint32 first_address, uint32 second_address)
{
    uint32 mode, index, value, group, word;
    uint32 source_address, destination_address, address, left_address;
    uint32 lane, right, mask, values[2];
    sint32 upper, lower;

    FUNCTION_MARKER(0x800CE1C4, "s08cr");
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

uint32 sub_800CE3A4(uint32 actor_address)
{
    uint32 endpoint, random_fraction, height_fraction, product, z_product;
    uint32 output_address, group, word, source_address, destination_address;
    uint32 address, left_address, lane, value, right, mask, values[2];
    sint32 upper, lower, lower_z, upper_z, delta;

    FUNCTION_MARKER(0x800CE3A4, "s08cr");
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
    return sub_800CE1C4(actor_address, actor_address + 0x304, actor_address + 0x30C);
}

uint32 sub_800CB6E8(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800CB6E8, "s08cr");
    actor_address = actor_new(5, 0x2AC);
    if (!actor_address)
        return 0;
    actor_set_named(actor_address, 0x800CB510, 0x800CB59C, 0x800D3794);
    if ((sint32)sub_800CB5DC(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800C72E8(uint32 actor_address)
{
    FUNCTION_MARKER(0x800C72E8, "s08cr");
    return sub_800CB064(actor_address);
}

uint32 sub_800CD7B4(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 parameter_address, value;

    FUNCTION_MARKER(0x800CD7B4, "s08cr");
    w_u32(actor_address + 0x3C, 0);
    w_u32(actor_address + 0x24, argument);
    w_u32(actor_address + 0x20, context);
    w_u32(0x800AE130, context);
    parameter_address = gcl_get_option(0x62);
    if (!parameter_address)
        return 0xFFFFFFFF;
    sub_800CD400(parameter_address, actor_address + 0x28);
    parameter_address = gcl_get_option(0x68);
    if (parameter_address)
        value = sub_800219DC(parameter_address);
    else
        value = 0;
    w_u32(actor_address + 0x38, value);
    return 0;
}

uint32 sub_800CD834(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800CD834, "s08cr");
    actor_address = actor_new(4, 0x40);
    if (!actor_address)
        return 0;
    actor_set_named(actor_address, 0x800CD684, 0x800CD7AC, 0x800D3808);
    if ((sint32)sub_800CD7B4(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800CF69C(uint32 position_address, uint32 direction_address, uint32 parameter)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800CF69C, "s08cr");
    actor_address = actor_new(4, 0x3C0);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800CEA80, 0x800CF07C, 0x800D3D28);
    if ((sint32)sub_800CF394(actor_address, position_address, direction_address, parameter) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

sint32 sub_800C7328(void)
{
    FUNCTION_MARKER(0x800C7328, "s08cr");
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

uint32 sub_800C73A8(uint32 actor_address)
{
    FUNCTION_MARKER(0x800C73A8, "s08cr");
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
    sint32 mode = sub_800C7328();
    if (mode < 0) {
        return mode;
    }
    uint32 mode_offset = mode * 4;
    sint32 index = sub_800C72E8(actor_address);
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

uint32 sub_800C7564(uint32 actor_address)
{
    FUNCTION_MARKER(0x800C7564, "s08cr");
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

uint32 sub_800C77DC(void)
{
    FUNCTION_MARKER(0x800C77DC, "s08cr");
    uint32 actor_address = actor_new(4, 0xA4);
    if (!actor_address) {
        return 0;
    }
    actor_set_named(actor_address, 0x800C73A8, 0x800C755C, 0x800D3548);
    if ((sint32)sub_800C7564(actor_address) < 0) {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800CB020(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CB020, "s08cr");
    uint32 state = r_u32(actor_address + 0xC18);
    if (state == 3) {
        return sub_800CE4C0(actor_address);
    }
    if (state == 4) {
        return sub_800CE4D4(actor_address);
    }
    return 4;
}

uint32 sub_800CA464(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CA464, "s08cr");
    sub_800CDB04(actor_address);
    sub_800CB0C0(actor_address);
    return sub_800CA2CC(actor_address);
}

uint32 sub_800CB0C0(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CB0C0, "s08cr");
    uint32 state = r_u32(actor_address + 0xC10);
    w_u16(actor_address + 0xC0A, 0xFFFFFFFF);
    w_u32(actor_address + 0xBFC, 0);
    if (state == 0) {
        sub_800CB070(actor_address);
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

uint32 sub_800CB070(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CB070, "s08cr");
    uint32 state = r_u32(actor_address + 0xC14);
    if (state == 0) {
        return sub_800CAE54(actor_address);
    }
    if (state == 1) {
        return sub_800CB020(actor_address);
    }
    return 1;
}

uint32 sub_800CAE54(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CAE54, "s08cr");
    uint32 state = r_u32(actor_address + 0xC18);
    uint32 result;
    if (state == 0) {
        result = sub_800CAD38(actor_address);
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
        result = state == 1 ? sub_800CAD8C(actor_address) : sub_800CAC10(actor_address);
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
    result = sub_800CAA50(actor_address);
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

uint32 sub_800CAD38(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CAD38, "s08cr");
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

uint32 sub_800CAD8C(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CAD8C, "s08cr");
    uint32 result = sub_800CA760(actor_address);
    if (result != 0) {
        return 1;
    }
    uint32 count = r_u32(actor_address + 0xC1C);
    w_u32(actor_address + 0xC1C, count + 1);
    return 0;
}

uint32 sub_800CA760(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CA760, "s08cr");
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

uint32 sub_800CA9E4(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CA9E4, "s08cr");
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

uint32 sub_800CAA50(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CAA50, "s08cr");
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
            sub_800CA920(actor_address, command);
        } else if (command == 30) {
            uint32 incoming_result = preserve_result(command << 2);
            sub_800CE0A0(actor_address, parameter, incoming_result);
        } else {
            uint32 action = r_u32(0x800C5AF8 + (command << 2));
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

uint32 sub_800CAC10(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CAC10, "s08cr");
    sint32 state = r_s16(actor_address + 0xC08);
    if (state == 32001) {
        if (sub_800CA9E4(actor_address) != 0) {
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

uint32 sub_800CA920(uint32 actor_address, uint32 voice_command)
{
    FUNCTION_MARKER(0x800CA920, "s08cr");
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

uint32 sub_800CC7C4(uint32 unused_argument, uint32 script_address)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800CC7C4, "s08cr");
    actor_address = actor_new(4, 552);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800CC440, 0x800CC400, 0x800D37E4);
    if ((sint32)sub_800CC448(actor_address, script_address) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800CFC0C(uint32 unused_argument, uint32 script_address)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800CFC0C, "s08cr");
    actor_address = actor_new(4, 100);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800CF88C, 0x800CF84C, 0x800D3D44);
    if ((sint32)sub_800CF960(actor_address, script_address) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800CA3F4(uint32 actor_address)
{
    FUNCTION_MARKER(0x800CA3F4, "s08cr");
    w_u32(actor_address + 0xBD0, 0x800CA050);
    w_u32(actor_address + 0xBD8, 0);
    w_u16(actor_address + 0x70, 0);
    w_u16(actor_address + 0x6C, 0);
    return 0x800CA050;
}

uint32 sub_800C8114(uint32 unused_argument, uint32 output_address)
{
    uint32 count, parameter_address, value;

    FUNCTION_MARKER(0x800C8114, "s08cr");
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

uint32 sub_800C8170(uint32 unused_argument, uint32 output_address)
{
    uint32 count, parameter_address, value;

    FUNCTION_MARKER(0x800C8170, "s08cr");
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

uint32 sub_800C81CC(uint32 unused_argument, uint32 output_address)
{
    uint32 count, parameter_address, value;

    FUNCTION_MARKER(0x800C81CC, "s08cr");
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

uint32 sub_800D02D4(uint32 argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D02D4, "s08cr");
    actor_address = actor_new(5, 0x39C);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800CFFDC, 0x800D00DC, 0x800D3D58);
    if ((sint32)sub_800D011C(actor_address, argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D0820(uint32 first_argument, uint32 second_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D0820, "s08cr");
    actor_address = actor_new(3, 0x88);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D0574, 0x800D0724, 0x800D3D64);
    if ((sint32)sub_800D0758_s08cr(actor_address, first_argument, second_argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, second_argument);
    w_u32(actor_address + 0x24, first_argument);
    return actor_address;
}

uint32 sub_800D2710(uint32 first_argument, uint32 second_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D2710, "s08cr");
    actor_address = actor_new(5, 0x58);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D22D8, 0x800D2638, 0x800D3D88);
    if ((sint32)sub_800D2640(actor_address, first_argument, second_argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, second_argument);
    w_u32(actor_address + 0x24, first_argument);
    return actor_address;
}

static uint32 sub_800C93AC(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue)
{
    uint32 blend_enabled, code, u, v, width, height, right, bottom;
    uint32 page, clut, result;

    FUNCTION_MARKER(0x800C93AC, "s08cr");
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

uint32 sub_800C8FA4(uint32 actor_address)
{
    uint32 destination, source, first, second, third, fourth, state, flags;

    FUNCTION_MARKER(0x800C8FA4, "s08cr");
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

uint32 sub_800C9FA4(uint32 flags)
{
    uint32 index;

    FUNCTION_MARKER(0x800C9FA4, "s08cr");
    for (index = 0; index < 13; ++index)
    {
        if (flags & (1U << index))
        {
            return index + 2;
        }
    }
    return 0xFFFFFFFF;
}

static uint32 sub_800C97F4(uint32 actor_address, uint32 identifier)
{
    uint32 object_address, item_address, index;
    sint32 count;

    FUNCTION_MARKER(0x800C97F4, "s08cr");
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

uint32 sub_800C9C08(uint32 actor_address)
{
    uint32 active;

    FUNCTION_MARKER(0x800C9C08, "s08cr");
    active = r_u32(actor_address + 0xBFC) & 0x1FFF;
    if (!active)
    {
        return 0;
    }
    w_u32(actor_address + 0xBD0, 0x800CA050);
    w_u32(actor_address + 0xBD8, 0);
    w_u16(actor_address + 0x70, 0);
    w_u16(actor_address + 0x6C, 0);
    return 1;
}

uint32 sub_800C8070(uint32 actor_address)
{
    uint32 control_address, object_address, table_address, selector;
    uint32 record_address, source_address, destination_address, index;
    sint32 selector_offset, count;

    FUNCTION_MARKER(0x800C8070, "s08cr");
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

static uint32 sub_800CBF18(uint32 first_packet, uint32 second_packet, uint32 count, uint32 texture_address, uint32 mode)
{
    uint32 remaining, result, blue_mode;
    uint32 u, width, v, height, right, bottom, page;

    FUNCTION_MARKER(0x800CBF18, "s08cr");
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

uint32 sub_800D27B0(uint32 actor_address)
{
    uint32 message_id, state, result;

    FUNCTION_MARKER(0x800D27B0, "s08cr");
    message_id = r_u16(actor_address + 0x24);
    state = r_u32(actor_address + 0x20);
    w_u32(0x800AE130, state);
    result = sub_800D0E70(message_id, 2, 0x800C5CF8);
    if (result == 1)
    {
        return request_actor_destruction(actor_address);
    }
    return result;
}

uint32 sub_800C6868(uint32 first_argument, uint32 second_argument)
{
    uint32 actor_address, saved_context, columns, rows;

    FUNCTION_MARKER(0x800C6868, "s08cr");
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
    actor_set_named(actor_address, 0x800C64A8, 0x800C64F8, 0x800D34A4);
    if (!sub_800C6628(actor_address, second_argument, first_argument, columns, rows))
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800C6184(uint32 actor_address, uint32 identifier)
{
    uint32 record_address, next_address, tag, length;

    FUNCTION_MARKER(0x800C6184, "s08cr");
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
        report_assertion(0x800D34A4, 0x59);
    }
    return 0;
}

static uint32 sub_800C6208(uint32 actor_address, uint32 identifier)
{
    uint32 record_address;

    FUNCTION_MARKER(0x800C6208, "s08cr");
    record_address = sub_800C6184(actor_address, identifier);
    w_u32(actor_address + 0x38, record_address);
    w_u32(actor_address + 0x3C, record_address);
    w_u32(actor_address + 0x30, 0);
    w_u16(actor_address + 0x2A, 0xFFFF);
    return 0xFFFFFFFF;
}

uint32 sub_800C64A8(uint32 actor_address)
{
    uint32 result;

    FUNCTION_MARKER(0x800C64A8, "s08cr");
    sub_800C6244(actor_address);
    result = r_u32(actor_address + 0x30);
    if ((sint32)result < 0)
    {
        return result;
    }
    if (!result)
    {
        return sub_800C6314(actor_address);
    }
    result -= 1;
    w_u32(actor_address + 0x30, result);
    return result;
}

uint32 sub_800C7914(uint32 actor_address)
{
    uint32 buffer_index, object_address, owner_address, mode, packet_base;
    uint32 iteration, ring_index, packet_address;
    sint32 base_red, base_green, base_blue, red, green, blue;

    FUNCTION_MARKER(0x800C7914, "s08cr");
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

uint32 sub_800C9108(uint32 actor_address, uint32 controller, uint32 output_address)
{
    uint32 primitive_address, state, code, texture_address, packets_address;

    FUNCTION_MARKER(0x800C9108, "s08cr");
    w_u32(actor_address + 0x24, controller);
    primitive_address = sub_8001C50C(0x412, 1, 0, 0x800C5A98, 0x800C5A90);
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
    code = string_code(0x800D3694);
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

uint32 sub_800C6244(uint32 actor_address)
{
    uint32 message_words[2];
    uint32 result, count, message_address, opcode;

    FUNCTION_MARKER(0x800C6244, "s08cr");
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
            sub_800C6208(actor_address, r_u16(message_address + 6));
        }
        else if (opcode == 0x0E4E)
        {
            sub_800C5F2C(actor_address, r_u16(message_address + 6));
            w_u32(actor_address + 0x3C, 0);
        }
        else if (opcode == 0xC927)
        {
            sub_800C5F2C(actor_address, 0);
            w_u32(actor_address + 0x3C, 0);
        }
        result = message_words[0] + 0x14;
        count -= 1;
        message_words[0] = result;
    } while ((sint32)count > 0);
    return result;
}

static uint32 sub_800C6E50(uint32 actor_address)
{
    uint32 object_address, mesh_address, flags;

    FUNCTION_MARKER(0x800C6E50, "s08cr");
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
    sub_800C6B68(actor_address);
    return sub_800C6D98_s08cr(actor_address);
}

uint32 sub_800CD13C(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument)
{
    uint32 allocation, mode, packets_address, value;

    FUNCTION_MARKER(0x800CD13C, "s08cr");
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
    sub_800CC9E8(packets_address, actor_address, 1, 0, mode, 1);
    packets_address = r_u32(actor_address + 0x34);
    sub_800CC9E8(packets_address, actor_address, 1, 1, mode, 1);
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

uint32 sub_800CD258(uint32 first_argument, uint32 second_argument, uint32 third_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800CD258, "s08cr");
    actor_address = actor_new(7, 0x80);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800CCFA0, 0x800CD10C, 0x800D37F0);
    if ((sint32)sub_800CD13C(actor_address, first_argument, second_argument, third_argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, 0xFFFFFFFF);
    return actor_address;
}

uint32 sub_800CD308(uint32 saved_argument)
{
    uint32 actor_address, option_address, first_argument, second_argument, third_argument;

    FUNCTION_MARKER(0x800CD308, "s08cr");
    first_argument = 0;
    second_argument = 0;
    third_argument = 0;
    actor_address = actor_new(7, 0x80);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800CCFA0, 0x800CD10C, 0x800D37F0);
    option_address = gcl_get_option(100);
    if (option_address)
    {
        first_argument = sub_800219DC(option_address);
        second_argument = sub_800219DC(option_address);
        third_argument = sub_800219DC(option_address);
    }
    if ((sint32)sub_800CD13C(actor_address, first_argument, second_argument, third_argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, saved_argument);
    return actor_address;
}

static uint32 sub_800CC2AC(uint32 first_argument, uint32 second_argument, uint32 third_argument, uint32 fourth_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800CC2AC, "s08cr");
    actor_address = actor_new(7, 0x98);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800CB7BC, 0x800CB77C, 0x800D37C8);
    if ((sint32)sub_800CC240(actor_address, first_argument, second_argument, third_argument, fourth_argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

static uint32 sub_800CF740(uint32 first_argument, uint32 second_argument, uint32 third_argument, uint32 fourth_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800CF740, "s08cr");
    actor_address = actor_new(4, 0x3C0);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800CEA80, 0x800CF07C, 0x800D3D28);
    if ((sint32)sub_800CF460(actor_address, first_argument, second_argument, third_argument, fourth_argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800C6F18(uint32 actor_address, uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue)
{
    uint32 primitive_address, state, code, texture_address, slot_address, packet_address;
    uint32 index, u, width, v, height, right, bottom, attribute, vertex_address;
    uint32 address, left_address, lane, left_word, right_word, mask, first_word, second_word;

    FUNCTION_MARKER(0x800C6F18, "s08cr");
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
    code = string_code(0x800D34EC);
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

static uint32 sub_800C715C(uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue, uint32 unused_argument)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800C715C, "s08cr");
    (void)unused_argument;
    actor_address = actor_new(5, 0x58);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800C6E50, 0x800C6ED8, 0x800D34F4);
    if ((sint32)sub_800C6F18(actor_address, reference_address, packed_first, packed_second, first_value_address, second_value_address, red, green, blue) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D09CC(uint32 actor_address)
{
    uint32 allocation_address, mode;

    FUNCTION_MARKER(0x800D09CC, "s08cr");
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
    sub_800D0358(actor_address, allocation_address + 0x10);
    return sub_800D0358(actor_address, allocation_address + 0x250);
}

uint32 sub_800D08C0(uint32 source_address, uint32 value, uint32 mode)
{
    uint32 actor_address, context_value;
    uint32 address, left_address, lane, left_word, right_word, mask;
    uint32 first_word, second_word;

    FUNCTION_MARKER(0x800D08C0, "s08cr");
    actor_address = actor_new(3, 0x88);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D0574, 0x800D0724, 0x800D3D64);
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

static uint32 sub_800D0758_s08cr(uint32 actor_address, uint32 unused_first, uint32 unused_second)
{
    uint32 parameter_address, value;

    FUNCTION_MARKER(0x800D0758, "s08cr");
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
    value = sub_800D0D30(0x72);
    w_u32(actor_address + 0x5C, value);
    value = gcl_option_integer_or(0x61, 0xC85);
    w_u32(actor_address + 0x64, value);
    w_u32(actor_address + 0x40, 0);
    w_u32(actor_address + 0x44, 0);
    w_u32(actor_address + 0x3C, 0);
    return 0;
}

uint32 sub_800CCFA0(uint32 actor_address)
{
    uint32 message_id, value, buffer_index, packet_address, ordering_table;
    uint32 first_mode, second_mode, index, packet_tag, head_tag;
    sint32 mode;

    FUNCTION_MARKER(0x800CCFA0, "s08cr");
    message_id = r_u32(actor_address + 0x20);
    if (message_id != 0xFFFFFFFF && sub_80027864(actor_address, message_id, 0x3223))
    {
        return request_actor_destruction(actor_address);
    }
    value = r_u32(actor_address + 0x5C) + 1;
    w_u32(actor_address + 0x5C, value);
    sub_800CC848();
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
    sub_800CC9E8(packet_address, actor_address, 0, buffer_index, first_mode, second_mode);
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

uint32 sub_800CC848(void)
{
    uint32 buffer_index, first_packet, second_packet, third_packet, ordering_table;
    uint32 secondary_table, packet_tag, head_tag, code, result;

    FUNCTION_MARKER(0x800CC848, "s08cr");
    buffer_index = r_u32(0x800AE0A0);
    first_packet = 0x800D3FC8 + (buffer_index << 4);
    ordering_table = r_u32(0x800B416C + (buffer_index << 2));
    sub_800D341C(first_packet);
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
    second_packet = 0x800D3FE8 + (((buffer_index << 1) + buffer_index) << 2);
    w_u32(ordering_table + 0x3FC, (head_tag & 0xFF000000) | (first_packet & 0xFFFFFF));
    sub_800931A4(second_packet, 1);
    packet_tag = r_u32(second_packet);
    head_tag = r_u32(ordering_table + 0x3FC);
    buffer_index = r_u32(0x800AE0A0);
    third_packet = 0x800D4008 + (((buffer_index << 1) + buffer_index) << 2);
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

uint32 sub_800CF5C8(uint32 first_word, uint32 second_word, uint32 third_word, uint32 fourth_word, uint32 fifth_word, uint32 sixth_word)
{
    uint32 actor_address, result;

    FUNCTION_MARKER(0x800CF5C8, "s08cr");
    actor_address = actor_new(4, 0x3C0);
    if (actor_address == 0)
    {
        return actor_address;
    }
    actor_set_named(actor_address, 0x800CEA80, 0x800CF07C, 0x800D3D28);
    result = sub_800CF220(actor_address, first_word, second_word, third_word, fourth_word, fifth_word, sixth_word);
    if ((sint32)result < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}
