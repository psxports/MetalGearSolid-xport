#include "s13a.h"
#include "../batch.h"
#include <stdlib.h>
#include <string.h>

uint32 sub_800E11C0(uint32 option)
{
    FUNCTION_MARKER(0x800E11C0, "s13a");
    return gcl_option_integer_or(option & 0xFF, 0);
}

uint32 sub_800E11E4(uint32 option, uint32 default_value)
{
    uint32 parameter_address;

    FUNCTION_MARKER(0x800E11E4, "s13a");
    parameter_address = gcl_get_option(option & 0xFF);
    if (parameter_address)
        return gcl_parameter_to_int(parameter_address) & 0xFFFF;
    return default_value & 0xFFFF;
}

uint32 sub_800E122C(uint32 option)
{
    FUNCTION_MARKER(0x800E122C, "s13a");
    return sub_800E11E4(option & 0xFF, 0) & 0xFFFF;
}

uint32 sub_800E1250(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address)
{
    uint32 parameter_address;

    FUNCTION_MARKER(0x800E1250, "s13a");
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

uint32 sub_800E12D0(uint32 option, uint32 vector_address)
{
    FUNCTION_MARKER(0x800E12D0, "s13a");
    return sub_800E1250(option & 0xFF, 0, 0, 0, vector_address);
}

uint32 sub_800D4440(void)
{
    FUNCTION_MARKER(0x800D4440, "s13a");
    return r_u32(0x800E7080);
}

uint32 sub_800E1300(uint32 message_id, uint32 candidate_count, uint32 codes_address)
{
    uint32 message_storage;
    uint32 message_address;
    uint32 remaining;
    uint32 code;
    uint32 index;
    uint32 result;

    FUNCTION_MARKER(0x800E1300, "s13a");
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
                w_u32(0x800E7218, r_u16(message_address + 6));
            }
        }
        --remaining;
        message_address += 20;
    }
    return result;
}

uint32 sub_800E13F0(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address)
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

    FUNCTION_MARKER(0x800E13F0, "s13a");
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

uint32 sub_800E16B0(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result)
{
    uint32 entry_address;
    uint32 index;
    uint32 resource_address;
    uint32 result;

    FUNCTION_MARKER(0x800E16B0, "s13a");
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

sint32 sub_800E3104(uint32 actor_address, uint32 flags, uint32 duration)
{
    uint32 packets_address;
    uint32 draw_mode;
    uint32 first_word;
    uint32 second_word;
    uint32 third_word;
    uint32 fourth_word;
    uint32 brightness;

    FUNCTION_MARKER(0x800E3104, "s13a");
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

uint32 sub_800E2E78(uint32 actor_address)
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

    FUNCTION_MARKER(0x800E2E78, "s13a");
    if (r_u32(0x800AE0A8) == 0)
    {
        message = sub_800E1300(r_u16(actor_address + 0x20), 2, 0x800C5F00);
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

uint32 sub_800E3230(uint32 flags, uint32 duration)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800E3230, "s13a");
    actor_address = actor_new(3, 60);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E2E78, 0x800E30D4, 0x800E6D10);
    if (sub_800E3104(actor_address, flags, duration) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, 0x62FE);
    return actor_address;
}

uint32 sub_800E32D0(uint32 message_id)
{
    uint32 actor_address;
    uint32 flags;
    uint32 duration;

    FUNCTION_MARKER(0x800E32D0, "s13a");
    actor_address = actor_new(3, 60);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E2E78, 0x800E30D4, 0x800E6D10);
    flags = sub_800E11C0(109);
    duration = sub_800E11C0(115);
    if (sub_800E3104(actor_address, flags, duration) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, message_id);
    return actor_address;
}

uint32 sub_800D6D58(uint32 unused_parameter, uint32 vector_address)
{
    uint32 count;
    uint32 parameter_address;

    FUNCTION_MARKER(0x800D6D58, "s13a");
    count = 0;
    while ((parameter_address = gcl_next_parameter()) != 0)
    {
        gcl_parameter_to_vector(parameter_address, vector_address);
        vector_address += 8;
        ++count;
    }
    return count;
}

uint32 sub_800D8854(uint32 unused_parameter, uint32 vector_address)
{
    uint32 count;
    uint32 parameter_address;

    FUNCTION_MARKER(0x800D8854, "s13a");
    count = 0;
    while ((parameter_address = gcl_next_parameter()) != 0)
    {
        gcl_parameter_to_vector(parameter_address, vector_address);
        vector_address += 8;
        ++count;
    }
    return count;
}

uint32 sub_800DA004(uint32 unused_parameter, uint32 vector_address)
{
    uint32 count;
    uint32 parameter_address;

    FUNCTION_MARKER(0x800DA004, "s13a");
    count = 0;
    while ((parameter_address = gcl_next_parameter()) != 0)
    {
        gcl_parameter_to_vector(parameter_address, vector_address);
        vector_address += 8;
        ++count;
    }
    return count;
}

uint32 sub_800DBE14(uint32 unused_parameter, uint32 vector_address)
{
    uint32 count;
    uint32 parameter_address;

    FUNCTION_MARKER(0x800DBE14, "s13a");
    count = 0;
    while ((parameter_address = gcl_next_parameter()) != 0)
    {
        gcl_parameter_to_vector(parameter_address, vector_address);
        vector_address += 8;
        ++count;
    }
    return count;
}

uint32 sub_800DEB18(uint32 unused_parameter, uint32 vector_address)
{
    uint32 count;
    uint32 parameter_address;

    FUNCTION_MARKER(0x800DEB18, "s13a");
    count = 0;
    while ((parameter_address = gcl_next_parameter()) != 0)
    {
        gcl_parameter_to_vector(parameter_address, vector_address);
        vector_address += 8;
        ++count;
    }
    return count;
}

uint32 sub_800D190C(uint32 value, uint32 incoming_result)
{
    FUNCTION_MARKER(0x800D190C, "s13a");
    w_u32(0x800E7014, value);
    return incoming_result;
}

uint32 sub_800D66A0(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D66A0, "s13a");
    actor_address = actor_new(5, 0x2C);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800D6434, 0x800D64D0, 0x800E6828);
    if ((sint32)sub_800D6598(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800E350C(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800E350C, "s13a");
    actor_address = actor_new(5, 0x3C);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E337C, 0x800E33D4, 0x800E6D1C);
    if ((sint32)sub_800E33FC(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D574C(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800D574C, "s13a");
    actor_address = actor_new(4, 0xBC);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800D52E0, 0x800D5518, 0x800E6794);
    if ((sint32)sub_800D55C0(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800E3CCC(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 value, previous;

    FUNCTION_MARKER(0x800E3CCC, "s13a");
    w_u32(actor_address + 0x24, argument);
    w_u32(actor_address + 0x20, context);
    sub_800E12D0(0x70, actor_address + 0x28);
    value = sub_800E11C0(0x72);
    w_u32(actor_address + 0x30, value);
    value = sub_800E11C0(0x73);
    w_u32(actor_address + 0x34, value);
    value = sub_800E11C0(0x6C);
    w_u32(actor_address + 0x38, value);
    value = sub_800E11C0(0x74);
    previous = r_u32(actor_address + 0x38);
    w_u32(actor_address + 0x3C, value);
    w_u32(actor_address + 0x40, previous);
    return 0;
}

uint32 sub_800E3D40(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800E3D40, "s13a");
    actor_address = actor_new(5, 0x48);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E3B3C, 0x800E3CC4, 0x800E6D34);
    if ((sint32)sub_800E3CCC(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800E3B3C(uint32 actor_address)
{
    uint32 timer, context, squared, distance, radius, amplitude, duration;
    uint32 product, quotient, random_value, result;
    sint32 x, y, z;

    FUNCTION_MARKER(0x800E3B3C, "s13a");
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

uint32 sub_800DBB80(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800DBB80, "s13a");
    actor_address = actor_new(4, 0x1968);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800DA7F0, 0x800DADA8, 0x800E6940);
    if ((sint32)sub_800DAF94(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800E4158(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800E4158, "s13a");
    actor_address = actor_new(5, 0x34);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E3F5C, 0x800E3FD4, 0x800E6D40);
    if ((sint32)sub_800E4088(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800E3ED8(uint32 actor_address)
{
    uint32 parameter, value;

    FUNCTION_MARKER(0x800E3ED8, "s13a");
    parameter = gcl_get_option(0x63);
    if (parameter == 0)
        return 0xFFFFFFFF;
    parameter = gcl_next_parameter();
    gcl_parameter_to_vector(parameter, actor_address + 0x20);
    parameter = gcl_next_parameter();
    gcl_parameter_to_vector(parameter, actor_address + 0x28);
    value = gcl_option_integer_or(0x61, 0x140);
    w_u32(actor_address + 0x30, value);
    value = sub_800E11C0(0x6D);
    w_u32(actor_address + 0x34, value);
    return 0;
}

uint32 sub_800E4088(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 value, child;

    FUNCTION_MARKER(0x800E4088, "s13a");
    (void)context;
    w_u32(actor_address + 0x20, argument);
    w_u32(actor_address + 0x28, 1);
    value = sub_800E11C0(0x74);
    w_u32(actor_address + 0x2C, value);
    value = sub_800E11C0(0x65);
    w_u32(actor_address + 0x30, value);
    child = actor_new(2, 0x40);
    w_u32(actor_address + 0x24, child);
    if (child == 0)
        return 0xFFFFFFFF;
    actor_set_named(child, 0x800E3DD4, 0x800E3EC8, 0x800E6D40);
    sub_800E3ED8(child);
    w_u32(child + 0x38, actor_address + 0x2C);
    w_u32(child + 0x3C, actor_address + 0x28);
    w_u32(actor_address + 0x28, 0);
    return 0;
}

uint32 sub_800E3FD4(uint32 actor_address)
{
    uint32 owned, child, flags, state, holder, object_address, value, result;

    FUNCTION_MARKER(0x800E3FD4, "s13a");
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

uint32 sub_800E3F5C(uint32 actor_address)
{
    uint32 message_id, selection, result, procedure;

    FUNCTION_MARKER(0x800E3F5C, "s13a");
    message_id = r_u16(actor_address + 0x20);
    selection = sub_800E1300(message_id, 1, 0x800C5F08);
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

uint32 sub_800D5ECC(uint32 actor_address)
{
    FUNCTION_MARKER(0x800D5ECC, "s13a");
    return sub_800CB064(actor_address);
}

uint32 sub_800C72EC(uint32 actor_address, uint32 incoming_result)
{
    FUNCTION_MARKER(0x800C72EC, "s13a");
    return sub_800C6B5C(actor_address, incoming_result);
}

uint32 sub_800C693C(uint32 actor_address)
{
    uint32 count_word, message_address, code, pointer, offset, result;
    sint32 remaining;
    sint16 position[3];

    FUNCTION_MARKER(0x800C693C, "s13a");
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
            if (r_u32(0x800E6F54 + offset) == 2)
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

uint32 sub_800E48B8(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800E48B8, "s13a");
    actor_address = actor_new(5, 0x54);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800E4724, 0x800E48B0, 0x800E6D58);
    if ((sint32)sub_800E4844(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800E4844(uint32 actor_address, uint32 position_address, uint32 duration)
{
    uint32 context;
    uint32 shift;
    uint32 left_mask;
    uint32 right_mask;
    uint32 left;
    uint32 right;
    uint32 first;
    uint32 second;
    uint32 coordinate;

    FUNCTION_MARKER(0x800E4844, "s13a");
    context = r_u32(0x800AE130);
    w_u32(actor_address + 0x20, context);
    shift = (position_address & 3) * 8;
    left_mask = (1U << (((position_address + 3) & 3) + 1)) - 1;
    right_mask = (15U << (position_address & 3)) & 15;
    left = r_masked_u32((position_address + 3) & 0xFFFFFFFC, left_mask);
    right = r_masked_u32(position_address & 0xFFFFFFFC, right_mask);
    first = right >> shift;
    if (shift)
    {
        first |= left << (32 - shift);
    }
    left = r_masked_u32((position_address + 7) & 0xFFFFFFFC, left_mask);
    right = r_masked_u32((position_address + 4) & 0xFFFFFFFC, right_mask);
    second = right >> shift;
    if (shift)
    {
        second |= left << (32 - shift);
    }
    w_u32(actor_address + 0x2C, first);
    w_u32(actor_address + 0x2C, first);
    w_u32(actor_address + 0x30, second);
    w_u32(actor_address + 0x30, second);
    coordinate = (uint32)r_s16(position_address);
    w_u32(actor_address + 0x48, coordinate);
    coordinate = (uint32)r_s16(position_address + 2);
    w_u32(actor_address + 0x4C, coordinate);
    coordinate = (uint32)r_s16(position_address + 4);
    w_u32(actor_address + 0x24, duration);
    w_u32(actor_address + 0x50, coordinate);
    w_u32(actor_address + 0x28, (uint32)((sint32)duration / 4));
    return 0;
}
