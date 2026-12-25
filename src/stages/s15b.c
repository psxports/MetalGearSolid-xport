#include "s15b.h"
#include "../batch.h"
#include <stdlib.h>
#include <string.h>

uint32 sub_800CC6B8(uint32 option)
{
    FUNCTION_MARKER(0x800CC6B8, "s15b");
    return gcl_option_integer_or(option & 0xFF, 0);
}

uint32 sub_800CC6DC(uint32 option, uint32 default_value)
{
    uint32 parameter_address;

    FUNCTION_MARKER(0x800CC6DC, "s15b");
    parameter_address = gcl_get_option(option & 0xFF);
    if (parameter_address)
        return gcl_parameter_to_int(parameter_address) & 0xFFFF;
    return default_value & 0xFFFF;
}

uint32 sub_800CC724(uint32 option)
{
    FUNCTION_MARKER(0x800CC724, "s15b");
    return sub_800CC6DC(option & 0xFF, 0) & 0xFFFF;
}

uint32 sub_800CC748(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address)
{
    uint32 parameter_address;

    FUNCTION_MARKER(0x800CC748, "s15b");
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

uint32 sub_800CC7C8(uint32 option, uint32 vector_address)
{
    FUNCTION_MARKER(0x800CC7C8, "s15b");
    return sub_800CC748(option & 0xFF, 0, 0, 0, vector_address);
}

uint32 sub_800CC7F8(uint32 message_id, uint32 candidate_count, uint32 codes_address)
{
    uint32 message_storage;
    uint32 message_address;
    uint32 remaining;
    uint32 code;
    uint32 index;
    uint32 result;

    FUNCTION_MARKER(0x800CC7F8, "s15b");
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
                w_u32(0x800CF434, r_u16(message_address + 6));
            }
        }
        --remaining;
        message_address += 20;
    }
    return result;
}

uint32 sub_800CC8A8(void)
{
    FUNCTION_MARKER(0x800CC8A8, "s15b");
    return r_u32(0x800CF434);
}

uint32 sub_800CC8E8(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address)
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

    FUNCTION_MARKER(0x800CC8E8, "s15b");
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

sint32 sub_800CD3D4(uint32 actor_address, uint32 flags, uint32 duration)
{
    uint32 packets_address;
    uint32 draw_mode;
    uint32 first_word;
    uint32 second_word;
    uint32 third_word;
    uint32 fourth_word;
    uint32 brightness;

    FUNCTION_MARKER(0x800CD3D4, "s15b");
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

uint32 sub_800CD148(uint32 actor_address)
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

    FUNCTION_MARKER(0x800CD148, "s15b");
    if (r_u32(0x800AE0A8) == 0)
    {
        message = sub_800CC7F8(r_u16(actor_address + 0x20), 2, 0x800C5B00);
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

uint32 sub_800CD500(uint32 flags, uint32 duration)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800CD500, "s15b");
    actor_address = actor_new(3, 60);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800CD148, 0x800CD3A4, 0x800CF3E0);
    if (sub_800CD3D4(actor_address, flags, duration) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, 0x62FE);
    return actor_address;
}

uint32 sub_800CD5A0(uint32 message_id)
{
    uint32 actor_address;
    uint32 flags;
    uint32 duration;

    FUNCTION_MARKER(0x800CD5A0, "s15b");
    actor_address = actor_new(3, 60);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800CD148, 0x800CD3A4, 0x800CF3E0);
    flags = sub_800CC6B8(109);
    duration = sub_800CC6B8(115);
    if (sub_800CD3D4(actor_address, flags, duration) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, message_id);
    return actor_address;
}

uint32 sub_800C7394(uint32 unused_parameter, uint32 vector_address)
{
    uint32 count;
    uint32 parameter_address;

    FUNCTION_MARKER(0x800C7394, "s15b");
    count = 0;
    while ((parameter_address = gcl_next_parameter()) != 0)
    {
        gcl_parameter_to_vector(parameter_address, vector_address);
        vector_address += 8;
        ++count;
    }
    return count;
}

uint32 sub_800CA338(uint32 unused_parameter, uint32 vector_address)
{
    uint32 count;
    uint32 parameter_address;

    FUNCTION_MARKER(0x800CA338, "s15b");
    count = 0;
    while ((parameter_address = gcl_next_parameter()) != 0)
    {
        gcl_parameter_to_vector(parameter_address, vector_address);
        vector_address += 8;
        ++count;
    }
    return count;
}

uint32 sub_800CD7DC(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800CD7DC, "s15b");
    actor_address = actor_new(5, 0x3C);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800CD64C, 0x800CD6A4, 0x800CF3EC);
    if ((sint32)sub_800CD6CC(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800CE628(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800CE628, "s15b");
    actor_address = actor_new(5, 0x48);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800CE3F8, 0x800CE59C, 0x800CF418);
    if ((sint32)sub_800CE5A4(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800CE5A4(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 value;

    FUNCTION_MARKER(0x800CE5A4, "s15b");
    w_u32(actor_address + 0x24, argument);
    w_u32(actor_address + 0x20, context);
    sub_800CC7C8(0x70, actor_address + 0x2C);
    value = sub_800CC6B8(0x72);
    w_u16(actor_address + 0x34, value);
    value = sub_800CC6B8(0x6E);
    w_u16(actor_address + 0x36, value);
    value = sub_800CC6B8(0x74);
    w_u16(actor_address + 0x38, value);
    value = sub_800CC6B8(0x69);
    w_u16(actor_address + 0x3A, value);
    value = sub_800CC6B8(0x63);
    w_u16(actor_address + 0x3C, value);
    value = sub_800CC6B8(0x73);
    w_u32(actor_address + 0x28, value);
    return 0;
}

uint32 sub_800CE3F8(uint32 actor_address)
{
    uint32 message_id, context, delta, selection, value, countdown, result, mode;
    sint32 effect, range;

    FUNCTION_MARKER(0x800CE3F8, "s15b");
    message_id = r_u16(actor_address + 0x24);
    context = r_u32(actor_address + 0x20);
    delta = r_u32(0x800AE0A4);
    w_u32(0x800AE130, context);
    selection = sub_800CC7F8(message_id, 4, 0x800C5B08);
    sub_800CC8A8();
    if (selection == 0)
        w_u32(actor_address + 0x28, 0);
    else if (selection == 1)
    {
        value = r_u16(actor_address + 0x3C);
        w_u32(actor_address + 0x28, 1);
        w_u32(actor_address + 0x40, 0);
        w_u16(actor_address + 0x3E, value);
    }
    value = r_u32(actor_address + 0x28);
    if (value == 0)
        return value;
    countdown = r_u32(actor_address + 0x40);
    result = countdown - delta;
    if ((sint32)countdown <= 0)
    {
        mode = r_s16(actor_address + 0x38);
        switch (mode)
        {
        case 1:
            effect = r_s16(actor_address + 0x36);
            sub_80034898(actor_address + 0x2C, effect, 0);
            break;
        case 2:
            effect = r_s16(actor_address + 0x36);
            sub_80034898(actor_address + 0x2C, effect, 3);
            break;
        case 3:
            effect = r_s16(actor_address + 0x36);
            sub_80034898(actor_address + 0x2C, effect, 2);
            break;
        case 4:
            effect = r_s16(actor_address + 0x36);
            sub_80034898(actor_address + 0x2C, effect, 1);
            break;
        default:
            effect = r_s16(actor_address + 0x36);
            range = r_s16(actor_address + 0x34);
            sub_80034AA0(actor_address + 0x2C, effect, range);
            break;
        }
        value = r_s16(actor_address + 0x3C);
        if ((sint32)value >= 0)
        {
            value = r_u16(actor_address + 0x3E);
            --value;
            w_u16(actor_address + 0x3E, value);
            result = value << 16;
            if (result == 0)
            {
                w_u32(actor_address + 0x28, 0);
                return result;
            }
        }
        value = r_s16(actor_address + 0x3A);
        value <<= 1;
        w_u32(actor_address + 0x40, value);
        value = r_u32(actor_address + 0x40);
        result = value - delta;
    }
    w_u32(actor_address + 0x40, result);
    return result;
}

uint32 sub_800CEA40(uint32 argument, uint32 context)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800CEA40, "s15b");
    actor_address = actor_new(5, 0x34);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800CE844, 0x800CE8BC, 0x800CF424);
    if ((sint32)sub_800CE970(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800CE7C0(uint32 actor_address)
{
    uint32 parameter, value;

    FUNCTION_MARKER(0x800CE7C0, "s15b");
    parameter = gcl_get_option(0x63);
    if (parameter == 0)
        return 0xFFFFFFFF;
    parameter = gcl_next_parameter();
    gcl_parameter_to_vector(parameter, actor_address + 0x20);
    parameter = gcl_next_parameter();
    gcl_parameter_to_vector(parameter, actor_address + 0x28);
    value = gcl_option_integer_or(0x61, 0x140);
    w_u32(actor_address + 0x30, value);
    value = sub_800CC6B8(0x6D);
    w_u32(actor_address + 0x34, value);
    return 0;
}

uint32 sub_800CE970(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 value, child;

    FUNCTION_MARKER(0x800CE970, "s15b");
    (void)context;
    w_u32(actor_address + 0x20, argument);
    w_u32(actor_address + 0x28, 1);
    value = sub_800CC6B8(0x74);
    w_u32(actor_address + 0x2C, value);
    value = sub_800CC6B8(0x65);
    w_u32(actor_address + 0x30, value);
    child = actor_new(2, 0x40);
    w_u32(actor_address + 0x24, child);
    if (child == 0)
        return 0xFFFFFFFF;
    actor_set_named(child, 0x800CE6BC, 0x800CE7B0, 0x800CF424);
    sub_800CE7C0(child);
    w_u32(child + 0x38, actor_address + 0x2C);
    w_u32(child + 0x3C, actor_address + 0x28);
    w_u32(actor_address + 0x28, 0);
    return 0;
}

uint32 sub_800CE8BC(uint32 actor_address)
{
    uint32 owned, child, flags, state, holder, object_address, value, result;

    FUNCTION_MARKER(0x800CE8BC, "s15b");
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

uint32 sub_800CE844(uint32 actor_address)
{
    uint32 message_id, selection, result, procedure;

    FUNCTION_MARKER(0x800CE844, "s15b");
    message_id = r_u16(actor_address + 0x20);
    selection = sub_800CC7F8(message_id, 1, 0x800C5B0C);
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

uint32 sub_800CCF30(uint32 resource, uint32 model_context, uint32 flags)
{
    uint32 key, resource_address, object_address;

    FUNCTION_MARKER(0x800CCF30, "s15b");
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

uint32 sub_800CCFCC(uint32 resource, uint32 model_context)
{
    FUNCTION_MARKER(0x800CCFCC, "s15b");
    return sub_800CCF30(resource, model_context, 0x57);
}

uint32 sub_800C6C2C(uint32 actor_address)
{
    FUNCTION_MARKER(0x800C6C2C, "s15b");
    return sub_800CB064(actor_address);
}
