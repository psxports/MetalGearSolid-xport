#include "selectvr.h"
#include <stdlib.h>
#include <string.h>

static uint32 selectvr_update_native_menu_input(uint32 actor_address);

sint32 selectvr_save_native_progress(void)
{
    uint32 buffer_address;
    sint32 result;

    w_u32(0x800ADB6C, 1);
    buffer_address = allocate_heap_block(2, 8192);
    if (!buffer_address)
    {
        w_u32(0x800ADB6C, 0);
        return -1;
    }
    function_80016768(buffer_address, 8192);
    selectvr_serialize_progress(buffer_address + 256);
    result = save_record(0x47505256, 0, psx_addr(buffer_address + 256, 7888), 7888);
    free_heap_block(2, buffer_address);
    w_u32(0x800ADB6C, 0);
    return result;
}

sint32 selectvr_load_native_progress(void)
{
    uint8 *payload;
    uint32 buffer_address = 0;
    uint32 checksum;
    uint32 saved_flags;
    uint32 flags;
    uint32 command;
    sint32 result = -1;
    sint32 bytes;

    w_u32(0x800ADB6C, 1);
    payload = (uint8 *)malloc(7888);
    if (!payload)
        goto finished;
    bytes = load_record(0x47505256, 0, payload, 7888);
    if (!bytes)
    {
        result = 0;
        goto finished;
    }
    if (bytes != 7888 || xport_load_le32(payload) != 272)
        goto finished;
    checksum = saved_game_checksum(264, xport_host_ref(payload + 8));
    if (xport_load_le32(payload + 4) != checksum)
        goto finished;
    buffer_address = allocate_heap_block(2, 8192);
    if (!buffer_address)
        goto finished;
    memcpy(psx_addr(buffer_address + 256, 7888), payload, 7888);
    saved_flags = r_u16(0x800B751C) & 0xF7FF;
    if (!selectvr_import_progress(buffer_address + 256))
        goto finished;
    if (saved_flags & 0x10)
    {
        flags = r_u16(0x800B751C);
        w_u16(0x800B751C, (flags & 0x1FFF) | (saved_flags & 0xE000));
    }
    if (saved_flags & 8)
    {
        flags = r_u16(0x800B751C);
        w_u16(0x800B751C, (flags & 0xEFF8) | (saved_flags & 0x1007));
    }
    flags = r_u16(0x800B751C);
    w_u16(0x800B751C, flags & 0xFFE7);
    commit_backup_state_halfword(0x800B751C);
    command = (r_s16(0x800B751C) & 0x8000) ? 0xFF000005 : 0xFF000006;
    function_80034b24(command, 0);
    result = 1;
finished:
    if (buffer_address)
        free_heap_block(2, buffer_address);
    free(payload);
    w_u32(0x800ADB6C, 0);
    return result;
}

uint32 selectvr_draw_menu_record(uint32 record_address)
{
    uint32 state;
    uint32 timer;
    uint32 coordinate;
    uint32 frame;
    uint32 packet_address;
    uint32 slot_address;
    uint32 head_address;
    uint32 packet_tag;
    uint32 head_tag;
    uint32 result;
    sint32 dimension;
    sint32 step;
    sint32 scaled;
    sint32 center;
    uint16 rectangle[4];

    FUNCTION_MARKER(0x800CD694, "selectvr");
    state = r_u8(record_address + 0x22);
    switch (state)
    {
    case 0:
        update_menu_quad_rectangle(record_address, xport_guest_ref(record_address));
        break;
    case 1:
        dimension = r_s16(record_address + 4);
        step = r_s16(record_address + 0x20);
        rectangle[3] = 1;
        rectangle[2] = (uint16)(dimension * step / 5);
        dimension = r_s16(record_address + 4);
        center = (dimension - (sint16)rectangle[2]) / 2;
        coordinate = r_u16(record_address);
        rectangle[0] = (uint16)(coordinate + (uint32)center);
        dimension = (sint16)r_u16(record_address + 6);
        center = dimension / 2;
        coordinate = r_u16(record_address + 2);
        rectangle[1] = (uint16)(coordinate + (uint32)center);
        timer = r_u16(record_address + 0x20) + 1;
        w_u16(record_address + 0x20, timer);
        if ((sint16)timer == 5)
        {
            w_u8(record_address + 0x22, 2);
            w_u16(record_address + 0x20, 0);
        }
        update_menu_quad_rectangle(record_address, xport_host_ref(rectangle));
        break;
    case 2:
        rectangle[2] = (uint16)r_u16(record_address + 4);
        dimension = r_s16(record_address + 6);
        step = r_s16(record_address + 0x20);
        rectangle[3] = (uint16)(dimension * step / 4);
        rectangle[0] = (uint16)r_u16(record_address);
        dimension = r_s16(record_address + 6);
        center = (dimension - (sint16)rectangle[3]) / 2;
        coordinate = r_u16(record_address + 2);
        rectangle[1] = (uint16)(coordinate + (uint32)center);
        timer = r_u16(record_address + 0x20) + 1;
        w_u16(record_address + 0x20, timer);
        if ((sint16)timer == 5)
        {
            w_u8(record_address + 0x22, 0);
            w_u16(record_address + 0x20, 0);
        }
        update_menu_quad_rectangle(record_address, xport_host_ref(rectangle));
        break;
    case 3:
        rectangle[2] = (uint16)r_u16(record_address + 4);
        step = r_s16(record_address + 0x20);
        dimension = r_s16(record_address + 6);
        scaled = dimension * (4 - step);
        rectangle[3] = (uint16)(scaled / 4);
        rectangle[0] = (uint16)r_u16(record_address);
        dimension = r_s16(record_address + 6);
        center = (dimension - (sint16)rectangle[3]) / 2;
        coordinate = r_u16(record_address + 2);
        rectangle[1] = (uint16)(coordinate + (uint32)center);
        timer = r_u16(record_address + 0x20) + 1;
        w_u16(record_address + 0x20, timer);
        if ((sint16)timer == 5)
        {
            w_u8(record_address + 0x22, 4);
            w_u16(record_address + 0x20, 0);
        }
        update_menu_quad_rectangle(record_address, xport_host_ref(rectangle));
        break;
    case 4:
        step = r_s16(record_address + 0x20);
        dimension = r_s16(record_address + 4);
        scaled = dimension * (4 - step);
        rectangle[2] = (uint16)(scaled / 4);
        rectangle[3] = 1;
        dimension = r_s16(record_address + 4);
        center = (dimension - (sint16)rectangle[2]) / 2;
        coordinate = r_u16(record_address);
        rectangle[0] = (uint16)(coordinate + (uint32)center);
        dimension = (sint16)r_u16(record_address + 6);
        center = dimension / 2;
        coordinate = r_u16(record_address + 2);
        rectangle[1] = (uint16)(coordinate + (uint32)center);
        timer = r_u16(record_address + 0x20) + 1;
        w_u16(record_address + 0x20, timer);
        if ((sint16)timer == 5)
            w_u8(record_address + 0x22, 5);
        update_menu_quad_rectangle(record_address, xport_host_ref(rectangle));
        break;
    case 5:
        return 0x800CD9E0;
    default:
        /* Invalid state outside the reviewed pause record writers */
        abort();
    }
    frame = r_u32(0x800AE0A0);
    packet_address = record_address + frame * 40 + 40;
    slot_address = 0x800B4358 + frame * 4;
    head_address = r_u32(slot_address);
    packet_tag = r_u32(packet_address);
    head_tag = r_u32(head_address);
    w_u32(packet_address, (packet_tag & 0xFF000000) | (head_tag & 0xFFFFFF));
    head_address = r_u32(slot_address);
    head_tag = r_u32(head_address);
    result = (head_tag & 0xFF000000) | (packet_address & 0xFFFFFF);
    w_u32(head_address, result);
    return result;
}

uint32 selectvr_save_progress(uint32 directory_address)
{
    uint32 descriptor_address;
    uint32 buffer_address;
    uint32 bytes;
    uint32 source_address;
    uint32 destination_address;
    uint32 words[4];
    uint32 offset;
    uint32 index;
    uint32 address;
    uint32 lane;
    uint32 value;
    uint32 target;
    uint32 candidate;
    uint32 count;
    uint32 collision;
    uint32 entry_address;
    uint32 attempts;
    uint32 success;
    uint32 card_index;

    FUNCTION_MARKER(0x800CF130, "selectvr");
    descriptor_address = r_u32(0x800D4FA0);
    w_u32(0x800ADB6C, 1);
    bytes = r_u8(descriptor_address + 3) << 13;
    buffer_address = allocate_heap_block(2, bytes);
    if (!buffer_address)
    {
        diagnostic_print(0x800D48F8);
        w_u32(1, 0);
    }
    function_80016768(buffer_address, bytes);
    w_u8(buffer_address, 0x53);
    w_u8(buffer_address + 1, 0x43);
    w_u8(buffer_address + 2, 0x11);
    descriptor_address = r_u32(0x800D4FA0);
    value = r_u8(descriptor_address + 3);
    destination_address = buffer_address + 0x60;
    w_u8(buffer_address + 3, value);
    descriptor_address = r_u32(0x800D4FA0);
    value = r_u8(descriptor_address + 1);
    source_address = 0x800CA7BC + value * 160;
    if ((source_address | destination_address) & 3)
    {
        for (offset = 0; offset < 160; offset += 16)
        {
            for (index = 0; index < 4; ++index)
            {
                words[index] = r_masked_u32(source_address + offset + index * 4, 0xF);
                words[index] = r_masked_u32(source_address + offset + index * 4, 0xF);
            }
            for (index = 0; index < 4; ++index)
            {
                address = destination_address + offset + index * 4 + 3;
                lane = address & 3;
                w_masked_u32(address & 0xFFFFFFFC, words[index] >> ((3 - lane) * 8), (1 << (lane + 1)) - 1);
                address = destination_address + offset + index * 4;
                lane = address & 3;
                w_masked_u32(address & 0xFFFFFFFC, words[index] << (lane * 8), (0xF << lane) & 0xF);
            }
        }
    }
    else
    {
        for (offset = 0; offset < 160; offset += 16)
        {
            for (index = 0; index < 4; ++index)
                words[index] = r_u32(source_address + offset + index * 4);
            for (index = 0; index < 4; ++index)
                w_u32(destination_address + offset + index * 4, words[index]);
        }
    }
    value = r_u16(0x800B75D0);
    (void)((sint16)value / 60);
    (void)r_s16(0x800B75CE);
    descriptor_address = r_u32(0x800D4FA0);
    target = r_u32(descriptor_address + 8);
    if (target != 0x800D225C)
    {
        /* Invalid title callback outside the reviewed descriptor producers */
        abort();
    }
    selectvr_format_save_title(buffer_address + 4);
    descriptor_address = r_u32(0x800D4FA0);
    value = r_u8(descriptor_address);
    w_u8(0x800CAB89, '0');
    w_u8(0x800CAB8A, '0');
    w_u8(0x800CAB8B, '0');
    w_u8(0x800CAB8C, '0');
    w_u8(0x800CAB8D, '0');
    w_u8(0x800CAB88, value);
    value = r_u8(descriptor_address + 2);
    w_u8(0x800CAB8E, value + 0x40);
    for (candidate = 0; candidate < 16; ++candidate)
    {
        w_u8(0x800CAB8F, candidate + 'A');
        count = r_u8(directory_address + 2);
        collision = 0;
        index = 0;
        entry_address = directory_address + 4;
        while (index < count)
        {
            if (!strcmp((const char *)psx_addr(entry_address, 28), (const char *)psx_addr(0x800CAB7C, 21)))
                collision = 1;
            count = r_u8(directory_address + 2);
            ++index;
            entry_address += 28;
        }
        if (!collision)
            break;
    }
    descriptor_address = r_u32(0x800D4FA0);
    target = r_u32(descriptor_address + 16);
    if (target != 0x800D233C)
    {
        /* Invalid payload callback outside the reviewed descriptor producers */
        abort();
    }
    selectvr_serialize_progress(buffer_address + 0x100);
    success = 0;
    attempts = 4;
    do
    {
        card_index = r_u8(directory_address);
        card_write_file(card_index, 0x800CAB7C, 0, buffer_address, bytes);
        while (card_operation_status() > 0)
            wait_task(2);
        value = (uint32)card_operation_status();
        --attempts;
        if (!value)
        {
            success = 1;
            break;
        }
    } while (attempts);
    free_heap_block(2, buffer_address);
    w_u32(0x800ADB6C, 0);
    return success;
}

uint32 selectvr_update_card_objects(uint32 output_address)
{
    uint32 control_address;
    uint32 index;
    uint32 timer;
    uint32 target;

    FUNCTION_MARKER(0x800D07C8, "selectvr");
    control_address = r_u32(0x800D4FD4);
    for (index = 0; index < 12; ++index)
    {
        if (r_u32(control_address))
        {
            timer = r_u32(control_address + 4);
            if ((sint32)timer < 0)
                w_u32(control_address + 4, timer + 1);
            else
            {
                target = r_u32(control_address + 8);
                switch (target)
                {
                case 0x800CFF08:
                    draw_animated_text(output_address, control_address);
                    break;
                case 0x800CFF94:
                    draw_animated_line(output_address, control_address);
                    break;
                case 0x800D0098:
                    draw_animated_panel(output_address, control_address);
                    break;
                case 0x800D01E4:
                    selectvr_draw_animated_choices(output_address, control_address);
                    break;
                default:
                    /* Invalid target outside the reviewed control producers */
                    abort();
                }
                if (r_u32(control_address) == 1)
                {
                    timer = r_u32(control_address + 4) - 1;
                    w_u32(control_address + 4, timer);
                    if (!timer)
                        w_u32(control_address, 2);
                }
            }
        }
        control_address += 16;
    }
    return 0;
}

uint32 selectvr_initialize_pause_actor(uint32 actor_address, uint32 script_address)
{
    uint32 values[4];
    uint32 option_address;
    uint32 parameter_address;
    uint32 remaining;
    uint32 value_index;
    uint32 record_address;
    uint32 index;
    uint32 clut;
    uint32 draw_address;
    uint32 tile_address;
    uint32 code;

    FUNCTION_MARKER(0x800CCDE8, "selectvr");
    w_u32(0x800AE130, script_address);
    option_address = gcl_get_option('p');
    if (option_address)
    {
        remaining = gcl_parameter_to_int(option_address);
        value_index = 0;
        while (remaining)
        {
            --remaining;
            parameter_address = gcl_next_parameter();
            values[value_index++] = gcl_parameter_to_int(parameter_address);
        }
    }
    value_index = 0;
    record_address = 0x800C5A74;
    for (index = 0; index < 4; ++index)
    {
        if (initialize_menu_texture_pair(record_address, &values[value_index], 0))
            ++value_index;
        record_address += 120;
    }
    selectvr_initialize_menu(actor_address);
    clut = sub_800C9224();
    initialize_menu_frame_packets(actor_address + 0x40, actor_address + 0x2C0, clut);
    w_u16(actor_address + 0x38, 160);
    w_u16(actor_address + 0x3A, 112);
    w_u16(actor_address + 0x3C, 0);
    w_u16(actor_address + 0x3E, 0);
    draw_address = actor_address;
    tile_address = actor_address;
    for (index = 0; index < 2; ++index)
    {
        w_u8(draw_address + 0x307, 1);
        w_u32(draw_address + 0x308, 0xE1000240);
        draw_address += 8;
        w_u8(tile_address + 0x2EB, 0x60);
        code = r_u8(tile_address + 0x2EB);
        w_u8(tile_address + 0x2E7, 3);
        w_u16(tile_address + 0x2EC, 0);
        w_u16(tile_address + 0x2EE, 0);
        w_u16(tile_address + 0x2F0, 320);
        w_u16(tile_address + 0x2F2, 224);
        w_u8(tile_address + 0x2E8, 32);
        w_u8(tile_address + 0x2E9, 32);
        w_u8(tile_address + 0x2EA, 32);
        w_u8(tile_address + 0x2EB, code | 2);
        tile_address += 16;
    }
    w_u16(actor_address + 0x2E0, 0);
    return 0;
}

static sint32 selectvr_initialize_native_menu_actor(uint32 actor_address, uint32 script_address)
{
    uint32 values[120];
    uint32 option_address;
    uint32 parameter_address;
    uint32 remaining;
    uint32 value_index;
    uint32 record_address;
    uint32 index;
    uint32 value;
    sint32 load_result;
    uint32 clut;

    w_u32(0x800AE130, script_address);
    selectvr_register_menu_texture_slices();
    w_u32(0x800D4F94, 0);
    option_address = gcl_get_option('p');
    if (option_address)
    {
        remaining = gcl_parameter_to_int(option_address);
        value_index = 0;
        while (remaining)
        {
            --remaining;
            parameter_address = gcl_next_parameter();
            values[value_index++] = gcl_parameter_to_int(parameter_address);
        }
    }
    option_address = gcl_get_option('r');
    w_u32(actor_address + 0x2E0, option_address);
    if (option_address)
    {
        parameter_address = gcl_next_parameter();
        value = gcl_parameter_to_int(parameter_address);
        w_u32(0x800D4F98, value);
        for (index = 0; index < 63; ++index)
        {
            parameter_address = gcl_next_parameter();
            value = gcl_parameter_to_int(parameter_address);
            w_u32(0x800D4E98 + index * 4, value);
        }
    }
    value_index = 0;
    record_address = 0x800C5C5C;
    for (index = 0; index < 120; ++index)
    {
        if (selectvr_initialize_menu_item(record_address, &values[value_index]))
            ++value_index;
        record_address += 160;
    }
    value = r_u32(0x800ADA0C);
    if (value)
        strcpy((char *)psx_addr(0x800CAB7C, 13), (const char *)psx_addr(value, 13));
    value = r_u8(0x800CAC58);
    w_u8(0x800CAB88, value);
    option_address = gcl_get_option('l');
    if (option_address || r_u32(0x800D4F98) == 0)
    {
        w_u32(0x800D4F98, 1);
        load_result = selectvr_load_native_progress();
        if (load_result < 0)
            return -1;
    }
    selectvr_reset_menu_mode(actor_address);
    clut = selectvr_upload_selection_texture();
    initialize_embedded_menu_packets(actor_address, clut);
    return 0;
}

uint32 selectvr_register_menu_texture_slices(void)
{
    uint32 texture_address;
    uint32 index;
    uint16 rectangle[4];
    uint16 slice[4];
    uint16 palette_rectangle[4];

    FUNCTION_MARKER(0x800D3F7C, "selectvr");
    texture_address = find_texture(0x957B);
    texture_get_rectangle(texture_address, xport_host_ref(rectangle));
    texture_get_palette_rectangle(texture_address, xport_host_ref(palette_rectangle));
    slice[3] = 8;
    slice[2] = 2;
    slice[1] = rectangle[1];
    for (index = 0; index < 11; ++index)
    {
        slice[0] = (uint16)(rectangle[0] + index * 2);
        register_texture(index + 100, 0, 1, xport_host_ref(slice), xport_host_ref(palette_rectangle), 16);
    }
    return 0;
}

uint32 selectvr_match_messages(uint32 message_id, sint32 candidate_count, uint32 codes_address)
{
    uint32 message_storage;
    uint32 message_address;
    uint32 record_address;
    uint32 candidate_address;
    uint32 code;
    uint32 value;
    uint32 result;
    sint32 remaining;
    sint32 index;

    FUNCTION_MARKER(0x800CB2FC, "selectvr");
    remaining = (sint32)find_current_message(message_id & 0xFFFF, xport_host_ref(&message_storage));
    if (remaining > 0)
        message_address = xport_load_le32(&message_storage);
    result = 0xFFFFFFFF;
    while (remaining > 0)
    {
        record_address = message_address;
        code = r_u16(record_address + 4);
        candidate_address = codes_address;
        for (index = 0; index < candidate_count; ++index)
        {
            value = r_u16(candidate_address);
            if (code == value)
            {
                value = r_u16(record_address + 6);
                result = (uint32)index;
                w_u32(0x800D4C90, value);
            }
            candidate_address += 2;
        }
        --remaining;
        message_address += 20;
    }
    return result;
}

uint32 selectvr_create_pause_actor(uint32 owner_address, uint32 script_address)
{
    uint32 actor_address;
    uint32 flags;

    FUNCTION_MARKER(0x800CCF5C, "selectvr");
    flags = r_u32(0x800ADB44);
    w_u32(0x800ADB44, flags | 0x4000);
    actor_address = actor_new(3, 788);
    if (!actor_address)
        return 0;
    actor_set_named(actor_address, 0x800CC968, 0x800CCDE0, 0x800D48B4);
    if ((sint32)selectvr_initialize_pause_actor(actor_address, script_address) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 40, owner_address);
    return actor_address;
}

uint32 selectvr_create_menu_actor(uint32 unused_argument, uint32 script_address)
{
    uint32 actor_address;
    uint32 flags;

    FUNCTION_MARKER(0x800D475C, "selectvr");
    flags = r_u32(0x800ADB44);
    w_u32(0x800ADB44, flags | 0x4A2000);
    actor_address = actor_new(7, 760);
    if (!actor_address)
        return 0;
    actor_set_named(actor_address, 0x800D3654, 0x800D3BA4, 0x800D4C84);
    if (selectvr_initialize_native_menu_actor(actor_address, script_address) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}



uint32 selectvr_update_texture_quads(uint32 actor_address)
{
    uint32 step;
    uint32 first_texture;
    uint32 first_v_texture;
    uint32 second_u_texture;
    uint32 texture;
    uint32 red;
    uint32 green;
    uint32 blue;
    uint32 u;
    uint32 v;
    uint32 final_v;
    uint32 frame;

    FUNCTION_MARKER(0x800CC0DC, "selectvr");
    step = (uint32)(r_s32(actor_address + 0xCC) / 2);
    sub_800CBF0C(actor_address);
    first_texture = r_u32(actor_address + 0xC4);
    first_v_texture = r_u32(actor_address + 0xC4);
    red = r_u32(actor_address + 0xD8);
    green = r_u32(actor_address + 0xDC);
    blue = r_u32(actor_address + 0xE0);
    u = r_u8(first_texture + 8);
    second_u_texture = r_u32(actor_address + 0xC4);
    w_u8(actor_address + 0x40, u + step);
    w_u8(actor_address + 0x30, u + step);
    v = r_u8(first_v_texture + 9);
    texture = r_u32(actor_address + 0xC4);
    w_u8(actor_address + 0x39, v + step);
    w_u8(actor_address + 0x31, v + step);
    u = r_u8(texture + 8);
    v = r_u8(texture + 9);
    w_u8(actor_address + 0x28, red);
    w_u8(actor_address + 0x29, green);
    w_u8(actor_address + 0x2A, blue);
    w_u8(actor_address + 0x48, u - 97);
    w_u8(actor_address + 0x38, u - 97);
    w_u8(actor_address + 0x49, v + 111);
    w_u8(actor_address + 0x41, v + 111);
    u = r_u8(second_u_texture + 8);
    w_u8(actor_address + 0x61, 112);
    w_u8(actor_address + 0x59, 112);
    texture = r_u32(actor_address + 0xC4);
    w_u8(actor_address + 0x68, u + step);
    w_u8(actor_address + 0x58, u + step);
    u = r_u8(texture + 8);
    w_u8(actor_address + 0x71, 223 - step);
    w_u8(actor_address + 0x69, 223 - step);
    w_u8(actor_address + 0x70, u - 97);
    w_u8(actor_address + 0x60, u - 97);
    w_u8(actor_address + 0x50, red);
    texture = r_u32(actor_address + 0xC8);
    w_u8(actor_address + 0x51, green);
    w_u8(actor_address + 0x52, blue);
    w_u8(actor_address + 0x90, 0);
    w_u8(actor_address + 0x80, 0);
    v = r_u8(texture + 9);
    w_u8(actor_address + 0x89, v + step);
    w_u8(actor_address + 0x81, v + step);
    texture = r_u32(actor_address + 0xC8);
    final_v = r_u8(texture + 9);
    w_u8(actor_address + 0x98, 159 - step);
    w_u8(actor_address + 0x88, 159 - step);
    w_u8(actor_address + 0xC0, 159 - step);
    w_u8(actor_address + 0xB0, 159 - step);
    frame = r_u32(actor_address + 0xCC);
    w_u8(actor_address + 0x78, red);
    w_u8(actor_address + 0x79, green);
    w_u8(actor_address + 0x7A, blue);
    w_u8(actor_address + 0xB8, 0);
    w_u8(actor_address + 0xA8, 0);
    w_u8(actor_address + 0xB1, 0);
    w_u8(actor_address + 0xA9, 0);
    w_u8(actor_address + 0xC1, 111 - step);
    w_u8(actor_address + 0xB9, 111 - step);
    w_u8(actor_address + 0xA0, red);
    w_u8(actor_address + 0xA1, green);
    w_u8(actor_address + 0xA2, blue);
    w_u8(actor_address + 0x99, final_v + 111);
    w_u8(actor_address + 0x91, final_v + 111);
    if (frame == 177)
        w_u32(actor_address + 0xCC, 0);
    return 177;
}

uint32 selectvr_upload_texture_quads(uint32 actor_address)
{
    uint32 frame;
    uint32 primitive_address;
    uint32 source_address;
    uint32 destination_address;
    uint32 quad;
    uint32 group;
    uint32 offset;
    uint32 word0;
    uint32 word1;
    uint32 word2;
    uint32 word3;
    uint32 result;

    FUNCTION_MARKER(0x800CC268, "selectvr");
    selectvr_update_texture_quads(actor_address);
    frame = r_u32(0x800AE0A0);
    primitive_address = r_u32(actor_address + 0x20);
    destination_address = r_u32(primitive_address + (frame << 2) + 0x40);
    source_address = actor_address + 0x24;
    for (quad = 0; quad < 4; ++quad)
    {
        for (group = 0; group < 2; ++group)
        {
            offset = group * 16;
            word0 = r_u32(source_address + offset);
            word1 = r_u32(source_address + offset + 4);
            word2 = r_u32(source_address + offset + 8);
            word3 = r_u32(source_address + offset + 12);
            w_u32(destination_address + offset, word0);
            w_u32(destination_address + offset + 4, word1);
            w_u32(destination_address + offset + 8, word2);
            w_u32(destination_address + offset + 12, word3);
        }
        word0 = r_u32(source_address + 32);
        word1 = r_u32(source_address + 36);
        w_u32(destination_address + 32, word0);
        w_u32(destination_address + 36, word1);
        w_u16(destination_address, 0xE7FF);
        destination_address += 40;
        source_address += 40;
    }
    result = r_u32(actor_address + 0xCC) + 1;
    w_u32(actor_address + 0xCC, result);
    return result;
}

uint32 selectvr_scroll_background(uint32 actor_address)
{
    uint32 index;
    uint32 coordinate_address;
    uint32 coordinate;
    uint32 packet_address;
    uint32 name_address;
    uint32 texture_hash;
    uint32 next;
    uint32 side;
    uint32 quotient;
    uint32 product;

    FUNCTION_MARKER(0x800CBB5C, "selectvr");
    coordinate_address = actor_address + 0x30;
    for (index = 0; index < 3; ++index)
    {
        coordinate = r_u16(coordinate_address);
        w_u16(coordinate_address, coordinate - 1);
        coordinate_address += 24;
    }
    if (r_u32(actor_address + 0x6C) != 160)
        return 160;
    index = r_u32(actor_address + 0x74);
    side = r_u32(actor_address + 0x70);
    packet_address = actor_address + index * 24 + 0x24;
    name_address = side ? 0x800D4868 : 0x800D4874;
    texture_hash = string_code(name_address);
    build_background_sprite(actor_address, texture_hash, packet_address, 160, 0xFFFFFF90);
    next = r_u32(actor_address + 0x74) + 1;
    w_u32(actor_address + 0x6C, 0);
    side = r_u32(actor_address + 0x70);
    w_u32(actor_address + 0x70, (side + 1) & 1);
    quotient = (uint32)((sint32)next / 3);
    product = quotient * 3;
    w_u32(actor_address + 0x74, next - product);
    return product;
}

uint32 selectvr_upload_background(uint32 actor_address)
{
    uint32 result;
    uint32 frame;
    uint32 primitive_address;
    uint32 source_address;
    uint32 destination_address;
    uint32 index;
    uint32 word0;
    uint32 word1;
    uint32 word2;
    uint32 word3;

    FUNCTION_MARKER(0x800CBC58, "selectvr");
    selectvr_scroll_background(actor_address);
    result = r_u32(actor_address + 0x7C);
    if (result != 0)
        return result;
    frame = r_u32(0x800AE0A0);
    primitive_address = r_u32(actor_address + 0x20);
    destination_address = r_u32(primitive_address + (frame << 2) + 0x40);
    source_address = actor_address + 0x24;
    for (index = 0; index < 3; ++index)
    {
        word0 = r_u32(source_address);
        word1 = r_u32(source_address + 4);
        word2 = r_u32(source_address + 8);
        word3 = r_u32(source_address + 12);
        w_u32(destination_address, word0);
        w_u32(destination_address + 4, word1);
        w_u32(destination_address + 8, word2);
        w_u32(destination_address + 12, word3);
        word0 = r_u32(source_address + 16);
        word1 = r_u32(source_address + 20);
        w_u32(destination_address + 16, word0);
        w_u32(destination_address + 20, word1);
        w_u16(destination_address, 0xE800);
        destination_address += 24;
        source_address += 24;
    }
    result = r_u32(actor_address + 0x6C) + 1;
    w_u32(actor_address + 0x6C, result);
    return result;
}

uint32 selectvr_initialize_background(uint32 actor_address, uint32 script_address)
{
    uint32 primitive_address;
    uint32 parameter_address;
    uint32 texture_hash;
    uint32 script;

    FUNCTION_MARKER(0x800CBD48, "selectvr");
    w_u32(0x800AE130, script_address);
    configure_custom_primitive(24, 2, 12, 0);
    primitive_address = graphics_new_primitive(0x817, 3, 0, 0, 0);
    if (primitive_address != 0)
    {
        graphics_queue_primitive(primitive_address);
        script = r_u32(0x800AE130);
        w_u16(primitive_address + 0x28, script);
    }
    w_u32(actor_address + 0x20, primitive_address);
    w_u32(actor_address + 0x7C, 0);
    parameter_address = gcl_get_option(116);
    if (parameter_address != 0)
        w_u32(actor_address + 0x80, gcl_parameter_to_int(parameter_address));
    else
        w_u32(actor_address + 0x80, 0);
    texture_hash = string_code(0x800D4874);
    build_background_sprite(actor_address, texture_hash, actor_address + 0x24, 0xFFFFFF60, 0xFFFFFF90);
    texture_hash = string_code(0x800D4868);
    build_background_sprite(actor_address, texture_hash, actor_address + 0x3C, 0, 0xFFFFFF90);
    texture_hash = string_code(0x800D4874);
    build_background_sprite(actor_address, texture_hash, actor_address + 0x54, 160, 0xFFFFFF90);
    return 0;
}

uint32 selectvr_create_background(uint32 unused_argument, uint32 script_address)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800CBE88, "selectvr");
    actor_address = actor_new(3, 152);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800CBC58, 0x800CBD08, 0x800D4880);
    if ((sint32)selectvr_initialize_background(actor_address, script_address) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 selectvr_update_fade(uint32 actor_address)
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

    FUNCTION_MARKER(0x800CAC74, "selectvr");
    if (r_u32(0x800AE0A8) == 0)
    {
        message = selectvr_match_message_codes(r_u16(actor_address + 0x20), 2, 0x800C59A0);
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

sint32 selectvr_initialize_fade(uint32 actor_address, uint32 flags, uint32 duration)
{
    uint32 packets_address;
    uint32 draw_mode;
    uint32 first_word;
    uint32 second_word;
    uint32 third_word;
    uint32 fourth_word;
    uint32 brightness;

    FUNCTION_MARKER(0x800CAF00, "selectvr");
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

uint32 selectvr_create_fade(uint32 flags, uint32 duration)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800CB02C, "selectvr");
    actor_address = actor_new(3, 60);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800CAC74, 0x800CAED0, 0x800D485C);
    if (selectvr_initialize_fade(actor_address, flags, duration) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, 0x62FE);
    return actor_address;
}

uint32 selectvr_initialize_texture_quads(uint32 actor_address, uint32 script_address)
{
    uint32 parameter_address;
    uint32 primitive_address;
    uint32 texture_hash;
    uint32 texture_address;
    uint32 frame;
    uint32 source_address;
    uint32 packet_address;
    uint32 packet;
    uint32 group;
    uint32 offset;
    uint32 first;
    uint32 second;
    uint32 third;
    uint32 fourth;

    FUNCTION_MARKER(0x800CC43C, "selectvr");
    w_u32(0x800AE130, script_address);
    parameter_address = gcl_get_option(116);
    if (parameter_address)
        w_u32(actor_address + 0xD4, gcl_parameter_to_int(parameter_address));
    else
        w_u32(actor_address + 0xD4, 0);
    primitive_address = graphics_new_primitive(0x812, 4, 0, 0, 0);
    if (primitive_address)
    {
        graphics_queue_primitive(primitive_address);
        w_u16(primitive_address + 0x28, r_u32(0x800AE130));
    }
    w_u32(actor_address + 0x20, primitive_address);
    texture_hash = string_code(0x800D488C);
    texture_address = find_texture(texture_hash);
    w_u32(actor_address + 0xC4, texture_address);
    texture_hash = string_code(0x800D4898);
    texture_address = find_texture(texture_hash);
    w_u32(actor_address + 0xC8, texture_address);
    texture_address = r_u32(actor_address + 0xC4);
    build_texture_quad(actor_address, texture_address, actor_address + 0x24, 0, 0, 159, 111, 0xFFFFFF60, 0xFFFFFF90);
    texture_address = r_u32(actor_address + 0xC4);
    build_texture_quad(actor_address, texture_address, actor_address + 0x4C, 0, 112, 159, 111, 0xFFFFFF60, 0);
    texture_address = r_u32(actor_address + 0xC8);
    build_texture_quad(actor_address, texture_address, actor_address + 0x74, 0, 0, 159, 111, 0, 0xFFFFFF90);
    texture_address = r_u32(actor_address + 0xC8);
    build_texture_quad(actor_address, texture_address, actor_address + 0x9C, 0, 112, 159, 111, 0, 0);
    frame = r_u32(0x800AE0A0);
    primitive_address = r_u32(actor_address + 0x20);
    w_u32(actor_address + 0xCC, 0);
    packet_address = r_u32(primitive_address + 0x40 + (frame << 2));
    source_address = actor_address + 0x24;
    for (packet = 0; packet < 4; ++packet)
    {
        for (group = 0; group < 2; ++group)
        {
            offset = group * 16;
            first = r_u32(source_address + offset);
            second = r_u32(source_address + offset + 4);
            third = r_u32(source_address + offset + 8);
            fourth = r_u32(source_address + offset + 12);
            w_u32(packet_address + offset, first);
            w_u32(packet_address + offset + 4, second);
            w_u32(packet_address + offset + 8, third);
            w_u32(packet_address + offset + 12, fourth);
        }
        first = r_u32(source_address + 32);
        second = r_u32(source_address + 36);
        w_u32(packet_address + 32, first);
        w_u32(packet_address + 36, second);
        w_u16(packet_address, 0xE7FF);
        packet_address += 40;
        source_address += 40;
    }
    return 0;
}

uint32 selectvr_create_texture_background(uint32 unused_argument, uint32 script_address)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800CC674, "selectvr");
    (void)unused_argument;
    actor_address = actor_new(3, 232);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800CC268, 0x800CC328, 0x800D48A4);
    if ((sint32)selectvr_initialize_texture_quads(actor_address, script_address) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 selectvr_update_menu_navigation(uint32 actor_address)
{
    uint32 saved_clock;
    uint32 flags;
    uint32 direction;
    uint32 timer;
    uint32 delay;
    uint32 table_address;
    uint32 candidate_bits;
    sint32 current;
    sint32 candidate;

    FUNCTION_MARKER(0x800CC6F8, "selectvr");
    if (r_u16(0x800B2D62) & 0x20)
    {
        if (r_s16(actor_address + 0x22) == 0)
        {
            saved_clock = r_u32(actor_address + 0x30);
            flags = r_u32(0x800AE0A8);
            w_u16(actor_address + 0x2E0, 0);
            w_u16(0x800B2D42, 0);
            w_u16(0x800B2D40, 0);
            w_u32(0x800AE0A8, flags & 0xFFFFFFFB);
            w_u32(0x800ADB44, saved_clock);
        }
        else
        {
            current = r_s16(actor_address + 0x22);
            w_u16(actor_address + 0x20, 30);
            if (current == 1)
                function_80034b24(0x01FFFF0A, 0);
            else
            {
                function_80034b24(0x01FFFF0B, 0);
                function_8003483c(0, 63, 33);
            }
        }
    }
    direction = r_u16(0x800B2D60);
    flags = r_u32(actor_address + 0x34);
    direction &= 0x5000;
    delay = 10;
    if (direction == flags)
    {
        timer = r_u16(actor_address + 0x2C);
        w_u16(actor_address + 0x2C, timer - 1);
        if ((sint32)(timer << 16) > 0)
            return 0;
        delay = 1;
    }
    else
        w_u32(actor_address + 0x34, direction);
    w_u16(actor_address + 0x2C, delay);
    if (direction == 0)
        return 0;
    current = r_s16(actor_address + 0x22);
    direction = (direction >> 12) & 4;
    table_address = 0x800C5A7C + (uint32)current * 120 + direction;
    candidate_bits = r_u16(table_address);
    candidate = r_s16(table_address);
    if (candidate == -1)
        return 0;
    while (r_s32(0x800C5A84 + (uint32)candidate * 120) <= 0)
    {
        current = (sint16)candidate_bits;
        table_address = 0x800C5A7C + (uint32)current * 120 + direction;
        candidate = r_s16(table_address);
        candidate_bits = r_u16(table_address);
        if (candidate == -1)
            return 0;
    }
    w_u16(actor_address + 0x24, candidate_bits);
    function_8003483c(0, 63, 31);
    return 0;
}

uint64 selectvr_initialize_menu(uint32 actor_address)
{
    uint32 index;
    uint32 first;
    uint32 second;
    uint32 address;
    uint32 lane;

    FUNCTION_MARKER(0x800CC8D0, "selectvr");
    for (index = 0; index < 4; ++index)
        initialize_menu_texture_pair(0x800C5A74 + index * 120, 0, 0);
    w_u16(actor_address + 0x24, 0);
    w_u16(actor_address + 0x22, 3);
    w_u16(actor_address + 0x20, 0);
    first = r_masked_u32(0x800C5A8C, 0xF);
    first = r_masked_u32(0x800C5A8C, 0xF);
    second = r_masked_u32(0x800C5A90, 0xF);
    second = r_masked_u32(0x800C5A90, 0xF);
    address = actor_address + 0x3B;
    lane = address & 3;
    w_masked_u32(address & 0xFFFFFFFC, first >> ((3 - lane) * 8), (1 << (lane + 1)) - 1);
    address = actor_address + 0x38;
    lane = address & 3;
    w_masked_u32(address & 0xFFFFFFFC, first << (lane * 8), (0xF << lane) & 0xF);
    address = actor_address + 0x3F;
    lane = address & 3;
    w_masked_u32(address & 0xFFFFFFFC, second >> ((3 - lane) * 8), (1 << (lane + 1)) - 1);
    address = actor_address + 0x3C;
    lane = address & 3;
    w_masked_u32(address & 0xFFFFFFFC, second << (lane * 8), (0xF << lane) & 0xF);
    return ((uint64)second << 32) | first;
}

uint32 selectvr_update_pause_menu(uint32 actor_address)
{
    sint32 fade_timer;
    sint32 selected;
    sint32 color;
    uint32 timer;
    uint32 flags;
    uint32 saved_clock;
    uint32 pad;
    uint32 result;
    uint32 index;
    uint32 frame;
    uint32 slot_address;
    uint32 ordering_address;
    uint32 ordering_tag;
    uint32 first_packet;
    uint32 second_packet;
    uint32 packet_tag;
    uint32 closing;

    FUNCTION_MARKER(0x800CC968, "selectvr");
    fade_timer = r_s16(actor_address + 0x20);
    closing = fade_timer != 0;
    if (closing)
    {
        if (r_s16(actor_address + 0x22) == 1)
            w_u16(actor_address + 0x20, (uint32)fade_timer - 1);
        timer = r_u16(actor_address + 0x20) - 1;
        color = (29 - (sint16)timer) * 223 / 28 + 32;
        w_u16(actor_address + 0x20, timer);
        if (color >= 256)
            color = 255;
        frame = r_u32(0x800AE0A0);
        w_u8(actor_address + (frame << 4) + 0x2E8, (uint32)color);
        frame = r_u32(0x800AE0A0);
        w_u8(actor_address + (frame << 4) + 0x2E9, (uint32)color);
        frame = r_u32(0x800AE0A0);
        w_u8(actor_address + (frame << 4) + 0x2EA, (uint32)color);
        goto link_menu_packets;
    }
    if (r_u16(0x800B2D62) & 0x800)
    {
        if (r_s16(actor_address + 0x2E0) == 0)
        {
            result = r_u32(0x800ADB44) & 0x10000000;
            if (result)
                return result;
            result = r_u32(0x800AE0A8) & 4;
            if (result)
                return result;
            selectvr_initialize_menu(actor_address);
            saved_clock = r_u32(0x800ADB44);
            w_u16(actor_address + 0x2E0, 1);
            w_u32(actor_address + 0x30, saved_clock);
            pad = r_u16(0x800B2D60);
            w_u32(0x800ADB44, saved_clock | 0x4A0000);
            w_u16(actor_address + 0x2C, 10);
            w_u32(actor_address + 0x34, pad & 0x5000);
        }
        else
        {
            flags = r_u32(0x800AE0A8);
            saved_clock = r_u32(actor_address + 0x30);
            w_u16(actor_address + 0x2E0, 0);
            w_u32(0x800AE0A8, flags & 0xFFFFFFFB);
            w_u32(0x800ADB44, saved_clock);
        }
    }
    result = (uint32)r_s16(actor_address + 0x2E0);
    if (result == 0)
        return result;
    if (r_u32(0x800ADB44) & 0x10000000)
    {
        flags = r_u32(0x800AE0A8);
        saved_clock = r_u32(actor_address + 0x30);
        w_u16(actor_address + 0x2E0, 0);
        w_u32(0x800AE0A8, flags & 0xFFFFFFFB);
        w_u32(0x800ADB44, saved_clock);
        return 0xFFFFFFFB;
    }
    flags = r_u32(0x800AE0A8);
    w_u32(0x800AE0A8, flags | 4);
    set_ui_text_position(160, 80, 18);
    draw_ui_text(0x800D48AC, NULL, 0);
    selected = r_u16(actor_address + 0x24);
    w_u16(actor_address + 0x22, (uint32)selected);
    for (index = 0; index < 3; ++index)
        selectvr_draw_menu_record(0x800C5A74 + index * 120);
    selectvr_update_menu_navigation(actor_address);
    selected = r_s16(actor_address + 0x24);
    frame = r_u32(0x800AE0A0);
    selectvr_draw_menu_geometry(actor_address + 0x38, 0x800C5A8C + (uint32)selected * 120, actor_address + frame * 320 + 0x40, actor_address + (frame << 4) + 0x2C0);

link_menu_packets:
    frame = r_u32(0x800AE0A0);
    slot_address = 0x800B4358 + (frame << 2);
    first_packet = actor_address + (frame << 4) + 0x2E4;
    second_packet = actor_address + (frame << 3) + 0x304;
    ordering_address = r_u32(slot_address);
    packet_tag = r_u32(first_packet);
    ordering_tag = r_u32(ordering_address);
    w_u32(first_packet, (packet_tag & 0xFF000000) | (ordering_tag & 0xFFFFFF));
    ordering_address = r_u32(slot_address);
    ordering_tag = r_u32(ordering_address);
    w_u32(ordering_address, (ordering_tag & 0xFF000000) | (first_packet & 0xFFFFFF));
    ordering_address = r_u32(slot_address);
    packet_tag = r_u32(second_packet);
    ordering_tag = r_u32(ordering_address);
    w_u32(second_packet, (packet_tag & 0xFF000000) | (ordering_tag & 0xFFFFFF));
    ordering_address = r_u32(slot_address);
    ordering_tag = r_u32(ordering_address);
    result = (ordering_tag & 0xFF000000) | (second_packet & 0xFFFFFF);
    w_u32(ordering_address, result);
    if (closing)
    {
        result = (uint32)r_s16(actor_address + 0x20);
        if (result == 0)
        {
            w_u16(0x800B2D42, 0);
            w_u16(0x800B2D40, 0);
            selected = r_s16(actor_address + 0x22);
            flags = r_u32(0x800AE0A8) & 0xFFFFFFFB;
            w_u32(0x800AE0A8, flags);
            result = execute_menu_record(0x800C5A74 + (uint32)selected * 120, flags);
            w_u16(actor_address + 0x2E0, 0);
        }
    }
    return result;
}

uint32 selectvr_draw_menu_geometry(uint32 current_address, uint32 target_address, uint32 packets_address, uint32 panel_address)
{
    uint32 x;
    uint32 y;
    uint32 width;
    uint32 height;

    FUNCTION_MARKER(0x800CD548, "selectvr");
    advance_menu_rectangle(current_address, current_address, target_address);
    x = (uint32)r_s16(current_address);
    y = (uint32)r_s16(current_address + 2);
    width = (uint32)r_s16(current_address + 4);
    height = (uint32)r_s16(current_address + 6);
    return draw_menu_frame(packets_address, panel_address, x, y, width, height);
}



uint32 selectvr_initialize_menu_item(uint32 record_address, const uint32 *procedure_override)
{
    uint32 texture_hash;
    uint32 texture_address;
    uint32 clut_texture;
    uint32 flags;
    uint32 u;
    uint32 v;
    uint32 width;
    uint32 height;
    uint32 right;
    uint32 bottom;
    uint32 page;
    uint32 clut;
    uint32 blue;
    uint32 code;
    uint32 procedure;
    uint32 override_value;

    FUNCTION_MARKER(0x800CE5C0, "selectvr");
    texture_hash = r_u32(record_address + 0x18);
    w_u16(record_address + 0x48, 0);
    if ((sint32)texture_hash > 0)
    {
        texture_address = find_texture(texture_hash);
        w_u32(record_address + 0x4C, texture_address);
    }
    else
    {
        texture_hash = r_u32(record_address + 0x3C);
        texture_address = find_texture(texture_hash);
        w_u32(record_address + 0x4C, texture_address);
        w_u32(record_address + 0x20, 1);
    }
    flags = r_u32(record_address + 0x20);
    w_u8(record_address + 0x53, 9);
    w_u8(record_address + 0x57, 0x2C);
    w_u8(record_address + 0x7B, 9);
    w_u8(record_address + 0x7F, 0x2C);
    if (flags)
    {
        w_u8(record_address + 0x54, 74);
        w_u8(record_address + 0x55, 118);
        w_u8(record_address + 0x56, 100);
        w_u8(record_address + 0x7C, 74);
        w_u8(record_address + 0x7D, 118);
        blue = 100;
    }
    else
    {
        w_u8(record_address + 0x54, 128);
        w_u8(record_address + 0x55, 128);
        w_u8(record_address + 0x56, 128);
        w_u8(record_address + 0x7C, 128);
        w_u8(record_address + 0x7D, 128);
        blue = 128;
    }
    w_u8(record_address + 0x7E, blue);
    texture_hash = r_u32(record_address + 0x18);
    if (texture_hash == 0x93D8 || texture_hash == 0x7FE5)
    {
        w_u8(record_address + 0x54, 128);
        w_u8(record_address + 0x55, 128);
        w_u8(record_address + 0x56, 64);
        w_u8(record_address + 0x7C, 128);
        w_u8(record_address + 0x7D, 128);
        w_u8(record_address + 0x7E, 64);
    }
    texture_address = r_u32(record_address + 0x4C);
    u = r_u8(texture_address + 8);
    width = r_u8(texture_address + 10);
    v = r_u8(texture_address + 9);
    height = r_u8(texture_address + 11);
    texture_address = r_u32(record_address + 0x4C);
    right = u + width;
    w_u8(record_address + 0x5D, v);
    w_u8(record_address + 0x65, v);
    bottom = v + height;
    w_u8(record_address + 0x5C, u);
    w_u8(record_address + 0x64, right);
    w_u8(record_address + 0x6C, u);
    w_u8(record_address + 0x6D, bottom);
    w_u8(record_address + 0x74, right);
    w_u8(record_address + 0x75, bottom);
    page = r_u16(texture_address + 4);
    clut_texture = r_u32(record_address + 0x4C);
    w_u16(record_address + 0x66, page);
    clut = r_u16(clut_texture + 6);
    texture_address = r_u32(record_address + 0x4C);
    w_u16(record_address + 0x5E, clut);
    u = r_u8(texture_address + 8);
    width = r_u8(texture_address + 10);
    v = r_u8(texture_address + 9);
    height = r_u8(texture_address + 11);
    texture_address = r_u32(record_address + 0x4C);
    right = u + width;
    w_u8(record_address + 0x85, v);
    w_u8(record_address + 0x8D, v);
    bottom = v + height;
    w_u8(record_address + 0x84, u);
    w_u8(record_address + 0x8C, right);
    w_u8(record_address + 0x94, u);
    w_u8(record_address + 0x95, bottom);
    w_u8(record_address + 0x9C, right);
    w_u8(record_address + 0x9D, bottom);
    page = r_u16(texture_address + 4);
    w_u16(record_address + 0x8E, page);
    texture_address = r_u32(record_address + 0x4C);
    flags = r_u32(record_address + 0x20);
    clut = r_u16(texture_address + 6);
    w_u16(record_address + 0x86, clut);
    code = r_u8(record_address + 0x57);
    w_u8(record_address + 0x57, flags ? code | 2 : code & 0xFD);
    flags = r_u32(record_address + 0x20);
    code = r_u8(record_address + 0x7F);
    w_u8(record_address + 0x7F, flags ? code | 2 : code & 0xFD);
    procedure = r_u32(record_address + 0x2C);
    if ((sint32)procedure > 0 && procedure_override != 0)
    {
        override_value = *procedure_override;
        if (override_value != 0)
        {
            w_u32(record_address + 0x2C, override_value);
            procedure = r_u32(record_address + 0x2C);
        }
    }
    return (sint32)procedure > 0;
}

uint32 selectvr_set_menu_item_states(uint32 category, uint32 selection)
{
    uint32 index;
    uint32 state;

    FUNCTION_MARKER(0x800CE7EC, "selectvr");
    function_8003483c(0, 63, category ? 102 : 33);
    if (category == 1)
    {
        for (index = 9; index < 14; ++index)
            w_u8(0x800C5CA6 + index * 160, 0);
        w_u8(0x800C71E6, 0);
        w_u8(0x800C7286, 0);
        return 0;
    }
    if (category == 2)
    {
        for (index = 36; index < 41; ++index)
            w_u8(0x800C5CA6 + index * 160, 0);
        w_u8(0x800C82C6, 0);
        w_u8(0x800C8366, 0);
    }
    if (category == 3)
    {
        for (index = 65; index < 70; ++index)
            w_u8(0x800C5CA6 + index * 160, 0);
        w_u8(0x800C94E6, 0);
        w_u8(0x800C9586, 0);
    }
    state = category == 0 || selection == 93 ? 8 : 5;
    for (index = 95; index < 120; ++index)
    {
        w_u8(0x800C5CA6 + index * 160, state);
        w_u16(0x800C5CA4 + index * 160, 0);
    }
    return 0;
}

uint32 selectvr_initialize_item_grid(uint32 category, uint32 selection)
{
    uint32 offset;
    uint32 group;
    uint32 index;
    uint32 color;
    uint32 texture_hash;
    uint32 record_address;
    uint32 table_index;

    FUNCTION_MARKER(0x800CE984, "selectvr");
    if (category == 2)
        offset = (selection - 51) * 24;
    else if (category == 3)
    {
        offset = (selection - 80) * 24 + 240;
        if (selection - 91 < 2 || selection == 93)
            offset = 480;
    }
    else
    {
        for (index = 0; index < 24; ++index)
        {
            w_u8(0x800C9806 + index * 160, 8);
            w_u16(0x800C9804 + index * 160, 0);
        }
        return 0;
    }
    record_address = 0x800C97BC;
    for (group = 0; group < 3; ++group)
    {
        table_index = (uint32)((sint32)offset / 8) + group;
        color = r_s32(0x800D4E98 + table_index * 4) > 0 ? 128 : 64;
        for (index = 0; index < 8; ++index)
        {
            texture_hash = r_u8(0x800D4C98 + offset + group * 8 + index);
            w_u32(record_address + 0x18, texture_hash);
            selectvr_initialize_menu_item(record_address, 0);
            w_u8(record_address + 0x54, color);
            w_u8(record_address + 0x55, color);
            w_u8(record_address + 0x56, color);
            w_u8(record_address + 0x7C, color);
            w_u8(record_address + 0x7D, color);
            w_u8(record_address + 0x7E, color);
            w_u8(record_address + 0x4A, 4);
            w_u16(record_address + 0x48, 0);
            record_address += 160;
        }
    }
    return 0;
}

uint32 selectvr_update_item_grid(uint32 category, uint32 selection)
{
    uint32 offset;
    uint32 index;
    uint32 record_address;
    uint32 state;
    uint32 frame;
    uint32 packet_address;
    uint32 slot_address;
    uint32 ordering_address;
    uint32 ordering_tag;
    uint32 packet_tag;
    uint32 x;
    uint32 y;
    uint32 width;
    uint32 height;
    uint32 timer;
    uint32 table_index;
    uint32 color;
    uint32 texture_hash;
    sint32 signed_height;
    sint32 signed_timer;
    sint32 scaled_height;

    FUNCTION_MARKER(0x800CEB2C, "selectvr");
    offset = 0xFFFFFFFF;
    if (category == 2)
        offset = (selection - 51) * 24;
    if (category == 3)
    {
        offset = (selection - 80) * 24 + 240;
        if (selection - 91 < 2 || selection == 93)
            offset = 480;
    }
    if (offset == 0xFFFFFFFF)
    {
        for (index = 0; index < 24; ++index)
        {
            record_address = 0x800C97BC + index * 160;
            w_u8(record_address + 0x4A, 8);
            w_u16(record_address + 0x48, 0);
        }
        return 0;
    }
    for (index = 0; index < 24; ++index)
    {
        record_address = 0x800C97BC + index * 160;
        state = r_u8(record_address + 0x4A);
        if (state == 4 || state == 5)
        {
            width = r_u16(record_address + 4);
            if (state == 5)
            {
                signed_timer = r_s16(record_address + 0x48);
                signed_height = r_s16(record_address + 6);
                scaled_height = signed_height * (4 - signed_timer) / 4;
            }
            else
            {
                signed_height = r_s16(record_address + 6);
                signed_timer = r_s16(record_address + 0x48);
                scaled_height = signed_height * signed_timer / 4;
            }
            height = (uint16)scaled_height;
            frame = r_u32(0x800AE0A0);
            x = r_u16(record_address);
            signed_height = r_s16(record_address + 6);
            y = r_u16(record_address + 2);
            y = (uint16)(y + (uint32)((signed_height - (sint16)height) / 2));
            packet_address = record_address + frame * 40 + 0x50;
            w_u16(packet_address + 8, x);
            w_u16(packet_address + 10, y);
            w_u16(packet_address + 16, x + width - 1);
            w_u16(packet_address + 18, y);
            w_u16(packet_address + 24, x);
            w_u16(packet_address + 26, y + height - 1);
            w_u16(packet_address + 32, x + width - 1);
            w_u16(packet_address + 34, y + height - 1);
        }
        else if (state == 0)
        {
            frame = r_u32(0x800AE0A0);
            packet_address = record_address + frame * 40 + 0x50;
            x = r_u16(record_address);
            w_u16(packet_address + 8, x);
            y = r_u16(record_address + 2);
            w_u16(packet_address + 10, y);
            x = r_u16(record_address);
            width = r_u16(record_address + 4);
            w_u16(packet_address + 16, x + width - 1);
            y = r_u16(record_address + 2);
            w_u16(packet_address + 18, y);
            x = r_u16(record_address);
            w_u16(packet_address + 24, x);
            y = r_u16(record_address + 2);
            height = r_u16(record_address + 6);
            w_u16(packet_address + 26, y + height - 1);
            x = r_u16(record_address);
            width = r_u16(record_address + 4);
            w_u16(packet_address + 32, x + width - 1);
            y = r_u16(record_address + 2);
            height = r_u16(record_address + 6);
            w_u16(packet_address + 34, y + height - 1);
        }
        else
            continue;
        slot_address = 0x800B4358 + (frame << 2);
        ordering_address = r_u32(slot_address);
        packet_tag = r_u32(packet_address);
        ordering_tag = r_u32(ordering_address);
        w_u32(packet_address, (packet_tag & 0xFF000000) | (ordering_tag & 0xFFFFFF));
        ordering_address = r_u32(slot_address);
        ordering_tag = r_u32(ordering_address);
        w_u32(ordering_address, (ordering_tag & 0xFF000000) | (packet_address & 0xFFFFFF));
        if (state == 5)
        {
            table_index = offset + index;
            color = r_s32(0x800D4E98 + ((uint32)((sint32)table_index / 8) << 2)) > 0 ? 128 : 64;
            timer = r_u16(record_address + 0x48) + 1;
            w_u16(record_address + 0x48, timer);
            if ((sint16)timer == 5)
            {
                if ((sint32)offset < 0)
                {
                    w_u8(record_address + 0x4A, 8);
                    w_u16(record_address + 0x48, 0);
                    return 8;
                }
                texture_hash = r_u8(0x800D4C98 + table_index);
                w_u32(record_address + 0x18, texture_hash);
                selectvr_initialize_menu_item(record_address, 0);
                w_u8(record_address + 0x54, color);
                w_u8(record_address + 0x55, color);
                w_u8(record_address + 0x56, color);
                w_u8(record_address + 0x7C, color);
                w_u8(record_address + 0x7D, color);
                w_u8(record_address + 0x7E, color);
                w_u8(record_address + 0x4A, 4);
                w_u16(record_address + 0x48, 0);
            }
        }
        else if (state == 4)
        {
            timer = r_u16(record_address + 0x48) + 1;
            w_u16(record_address + 0x48, timer);
            if ((sint16)timer == 5)
            {
                w_u8(record_address + 0x4A, 0);
                w_u16(record_address + 0x48, 0);
            }
        }
    }
    return 96;
}

uint32 selectvr_close_item_grid(void)
{
    uint32 state;
    uint32 delay;
    uint32 index;
    sint32 remaining;

    FUNCTION_MARKER(0x800CF0A8, "selectvr");
    state = r_u8(0x800C9806);
    if (state == 5)
        return 4;
    delay = 0;
    if (state == 4)
    {
        remaining = 3 - r_s16(0x800C9804);
        if (remaining <= 0)
            delay = 1;
        else if (remaining < 3)
            delay = (uint32)remaining;
        else
            delay = 2;
    }
    for (index = 0; index < 24; ++index)
    {
        w_u8(0x800C9806 + index * 160, 5);
        w_u16(0x800C9804 + index * 160, delay);
    }
    return 0;
}

uint32 selectvr_crc32(uint32 bytes, uint32 data_address)
{
    uint32 crc;
    uint32 bit;

    FUNCTION_MARKER(0x800CF484, "selectvr");
    crc = 0xFFFFFFFF;
    while (bytes != 0)
    {
        crc ^= r_u8(data_address);
        ++data_address;
        for (bit = 0; bit < 8; ++bit)
        {
            if (crc & 1)
                crc = (crc >> 1) ^ 0xEDB88320;
            else
                crc >>= 1;
        }
        --bytes;
    }
    return ~crc;
}

uint32 selectvr_import_progress(uint32 data_address)
{
    uint32 crc;
    uint32 source_address;
    uint32 index;
    uint32 value;

    FUNCTION_MARKER(0x800CF4DC, "selectvr");
    source_address = data_address + 8;
    crc = selectvr_crc32(264, source_address);
    if (r_u32(data_address + 4) != crc)
    {
        diagnostic_print(0x800D4914);
        return 0;
    }
    for (index = 0; index < 63; ++index)
    {
        value = r_u32(source_address);
        source_address += 4;
        w_u32(0x800D4E98 + index * 4, value);
    }
    value = r_u32(source_address);
    source_address += 4;
    w_u32(0x800D4F94, value);
    value = r_u32(source_address);
    w_u32(0x800D4F98, value);
    value = r_u32(source_address + 4);
    w_u16(0x800B751C, value);
    return 1;
}

uint32 selectvr_allocate_card_objects(void)
{
    uint32 objects_address;
    uint32 index;

    FUNCTION_MARKER(0x800D0258, "selectvr");
    objects_address = allocate_heap_block(2, 608);
    w_u32(0x800D4FD4, objects_address);
    if (objects_address == 0)
    {
        diagnostic_print(0x800D4AB0);
        w_u32(1, 0);
    }
    objects_address = r_u32(0x800D4FD4) + 176;
    for (index = 0; index < 12; ++index)
    {
        w_u32(objects_address, 0);
        objects_address -= 16;
    }
    return objects_address;
}

uint32 selectvr_start_card_task(uint32 mode)
{
    uint32 stack_address;

    FUNCTION_MARKER(0x800CFE78, "selectvr");
    stack_address = allocate_heap_block(2, 2048);
    w_u32(0x800D4FA4, stack_address);
    if (stack_address == 0)
    {
        diagnostic_print(0x800D4A84);
        w_u32(1, 0);
    }
    stack_address = r_u32(0x800D4FA4);
    w_u32(0x800D4F9C, mode);
    configure_task_stack(7, stack_address + 2048, 2048);
    stack_address = r_u32(0x800D4FA4);
    return start_task(7, 0x800CF7F0, stack_address + 2048);
}

uint32 selectvr_update_menu_item(uint32 record_address)
{
    uint32 state;
    uint32 timer;
    uint32 delay;
    uint32 value;
    uint32 frame;
    uint32 packet_address;
    uint32 slot_address;
    uint32 ordering_address;
    uint32 ordering_tag;
    uint32 packet_tag;
    uint32 result;
    uint32 x;
    uint32 y;
    uint32 width;
    uint32 height;
    uint32 index;
    uint32 target_address;
    uint32 sum;
    uint16 rectangle[4];
    sint32 current;
    sint32 target;
    sint32 signed_timer;
    sint32 scaled;

    FUNCTION_MARKER(0x800CDB88, "selectvr");
    state = r_u8(record_address + 0x4A);
    if (state >= 8)
        return state << 2;
    if (state == 1)
    {
        timer = r_u16(record_address + 0x48);
        w_u16(record_address + 0x48, timer + 1);
        delay = r_u32(record_address + 0x1C);
        if ((uint32)(sint32)(sint16)timer != delay)
            return 3;
        w_u16(record_address + 0x48, 0);
        w_u8(record_address + 0x4A, 3);
        if (delay == 0)
            return 3;
        value = r_u32(record_address + 0x18);
        if ((sint32)value <= 0)
            return value;
        return function_8003483c(0, 63, 191);
    }
    if (state == 2)
    {
        timer = r_u16(record_address + 0x48);
        w_u16(record_address + 0x48, timer + 1);
        delay = r_u32(record_address + 0x1C);
        if ((uint32)(sint32)(sint16)timer == delay)
        {
            w_u16(record_address + 0x48, 0);
            w_u8(record_address + 0x4A, 5);
        }
        frame = r_u32(0x800AE0A0);
        packet_address = record_address + frame * 40 + 0x50;
        goto link_item_packet;
    }
    if (state == 0)
    {
        frame = r_u32(0x800AE0A0);
        packet_address = record_address + frame * 40 + 0x50;
        x = r_u16(record_address);
        w_u16(packet_address + 8, x);
        y = r_u16(record_address + 2);
        w_u16(packet_address + 10, y);
        x = r_u16(record_address);
        width = r_u16(record_address + 4);
        w_u16(packet_address + 16, x + width - 1);
        y = r_u16(record_address + 2);
        w_u16(packet_address + 18, y);
        x = r_u16(record_address);
        w_u16(packet_address + 24, x);
        y = r_u16(record_address + 2);
        height = r_u16(record_address + 6);
        w_u16(packet_address + 26, y + height - 1);
        x = r_u16(record_address);
        width = r_u16(record_address + 4);
        w_u16(packet_address + 32, x + width - 1);
        y = r_u16(record_address + 2);
        height = r_u16(record_address + 6);
        w_u16(packet_address + 34, y + height - 1);
        goto link_item_packet;
    }
    if (state == 3)
    {
        current = r_s16(record_address + 4);
        signed_timer = r_s16(record_address + 0x48);
        scaled = current * signed_timer / 5;
        frame = r_u32(0x800AE0A0);
        width = (uint16)scaled;
        current = r_s16(record_address + 4);
        x = r_u16(record_address);
        x = (uint16)(x + (uint32)((current - (sint16)width) / 2));
        height = r_u16(record_address + 6);
        y = r_u16(record_address + 2);
        y = (uint16)(y + (uint32)((sint16)height / 2));
        height = 1;
    }
    else if (state == 6)
    {
        signed_timer = r_s16(record_address + 0x48);
        current = r_s16(record_address + 4);
        scaled = current * (4 - signed_timer) / 4;
        width = (uint16)scaled;
        current = r_s16(record_address + 4);
        x = r_u16(record_address);
        frame = r_u32(0x800AE0A0);
        x = (uint16)(x + (uint32)((current - (sint16)width) / 2));
        height = r_u16(record_address + 6);
        y = r_u16(record_address + 2);
        y = (uint16)(y + (uint32)((sint16)height / 2));
        height = 1;
    }
    else if (state == 4 || state == 5)
    {
        width = r_u16(record_address + 4);
        if (state == 4)
        {
            current = r_s16(record_address + 6);
            signed_timer = r_s16(record_address + 0x48);
            scaled = current * signed_timer / 4;
        }
        else
        {
            signed_timer = r_s16(record_address + 0x48);
            current = r_s16(record_address + 6);
            scaled = current * (4 - signed_timer) / 4;
        }
        height = (uint16)scaled;
        frame = r_u32(0x800AE0A0);
        x = r_u16(record_address);
        current = r_s16(record_address + 6);
        y = r_u16(record_address + 2);
        y = (uint16)(y + (uint32)((current - (sint16)height) / 2));
    }
    else
    {
        for (index = 0; index < 4; ++index)
        {
            signed_timer = r_s16(record_address + 0x48);
            current = r_s16(record_address + index * 2);
            sum = (7 - (uint32)signed_timer) * (uint32)current;
            target_address = r_u32(record_address + 0x44);
            target = r_s16(target_address + index * 2);
            sum += (uint32)signed_timer * (uint32)target;
            rectangle[index] = (uint16)((sint32)sum / 7);
        }
        frame = r_u32(0x800AE0A0);
        x = rectangle[0];
        y = rectangle[1];
        width = rectangle[2];
        height = rectangle[3];
    }
    packet_address = record_address + frame * 40 + 0x50;
    w_u16(packet_address + 8, x);
    w_u16(packet_address + 10, y);
    w_u16(packet_address + 16, x + width - 1);
    w_u16(packet_address + 18, y);
    w_u16(packet_address + 24, x);
    w_u16(packet_address + 26, y + height - 1);
    w_u16(packet_address + 32, x + width - 1);
    w_u16(packet_address + 34, y + height - 1);
    if (state == 7)
    {
        timer = r_u16(record_address + 0x48) + 1;
        w_u16(record_address + 0x48, timer);
        if ((sint16)timer == 8)
            w_u8(record_address + 0x4A, 8);
        frame = r_u32(0x800AE0A0);
        packet_address = record_address + frame * 40 + 0x50;
    }

link_item_packet:
    slot_address = 0x800B4358 + (frame << 2);
    ordering_address = r_u32(slot_address);
    packet_tag = r_u32(packet_address);
    ordering_tag = r_u32(ordering_address);
    w_u32(packet_address, (packet_tag & 0xFF000000) | (ordering_tag & 0xFFFFFF));
    ordering_address = r_u32(slot_address);
    ordering_tag = r_u32(ordering_address);
    result = (ordering_tag & 0xFF000000) | (packet_address & 0xFFFFFF);
    w_u32(ordering_address, result);
    if (state == 0 || state == 2 || state == 7)
        return result;
    timer = r_u16(record_address + 0x48) + 1;
    w_u16(record_address + 0x48, timer);
    if (state == 3)
    {
        if ((sint16)timer == 5)
        {
            w_u8(record_address + 0x4A, 4);
            w_u16(record_address + 0x48, 0);
        }
        return 4;
    }
    if (state == 4)
    {
        if ((sint16)timer == 5)
        {
            w_u8(record_address + 0x4A, 0);
            w_u16(record_address + 0x48, 0);
        }
        return (uint32)(sint32)(sint16)timer;
    }
    if (state == 5)
    {
        if ((sint16)timer == 5)
        {
            w_u8(record_address + 0x4A, 6);
            w_u16(record_address + 0x48, 0);
        }
        return 6;
    }
    if ((sint16)timer == 5)
        w_u8(record_address + 0x4A, 8);
    return 8;
}

uint32 selectvr_load_progress(uint32 directory_address, uint32 selection)
{
    uint32 buffer_address;
    uint32 name_address;
    uint32 card_index;
    uint32 attempts;
    uint32 candidate_address;
    uint32 position;
    uint32 saved_flags;
    uint32 flags;
    uint32 command;
    uint32 result;
    uint32 imported;

    FUNCTION_MARKER(0x800CF590, "selectvr");
    w_u32(0x800ADB6C, 1);
    buffer_address = allocate_heap_block(2, 8192);
    result = 0;
    if (buffer_address == 0)
    {
        diagnostic_print(0x800D48F8);
        w_u32(1, 0);
    }
    name_address = directory_address + selection * 28 + 4;
    for (attempts = 4; attempts != 0; --attempts)
    {
        card_index = r_u8(directory_address);
        card_read_file(card_index, name_address, 0, buffer_address, 8192);
        while (card_operation_status() > 0)
            wait_task(2);
        if (card_operation_status() != 0)
            continue;
        candidate_address = buffer_address;
        saved_flags = (uint32)(sint32)(sint16)(r_u16(0x800B751C) & 0xF7FF);
        position = 256;
        for (;;)
        {
            imported = selectvr_import_progress(candidate_address + 256);
            position += 272;
            if (imported)
                break;
            candidate_address += 0x11000;
            if (position + 272 >= 0x2001)
                break;
        }
        if (imported == 0)
            continue;
        result = 1;
        if (saved_flags & 0x10)
        {
            flags = r_u16(0x800B751C);
            w_u16(0x800B751C, (flags & 0x1FFF) | (saved_flags & 0xFFFFE000));
        }
        if (saved_flags & 8)
        {
            flags = r_u16(0x800B751C);
            w_u16(0x800B751C, (flags & 0xEFF8) | (saved_flags & 0x1007));
        }
        flags = r_u16(0x800B751C);
        w_u16(0x800B751C, flags & 0xFFE7);
        commit_backup_state_halfword(0x800B751C);
        flags = (uint32)r_s16(0x800B751C);
        command = flags & 0x8000 ? 0xFF000005 : 0xFF000006;
        function_80034b24(command, 0);
        break;
    }
    free_heap_block(2, buffer_address);
    w_u32(0x800ADB6C, 0);
    return result;
}

uint32 selectvr_card_request(uint32 request)
{
    uint32 response;

    FUNCTION_MARKER(0x800CF794, "selectvr");
    w_u32(0x800D4FAC, request);
    diagnostic_print(0x800D4A60, request);
    suspend_current_task();
    response = r_u32(0x800D4FB0);
    diagnostic_print(0x800D4A6C, response);
    return r_u32(0x800D4FB0);
}

uint32 selectvr_card_worker(void)
{
    uint32 selected;
    uint32 slot;
    uint32 status;
    uint32 old_status;
    uint32 present;
    uint32 mask;
    uint32 response;
    uint32 directory_address;
    uint32 count;
    uint32 index;
    uint32 match;
    uint32 entry_address;
    uint32 first_digit;
    uint32 second_digit;
    uint32 third_digit;
    uint32 sequence;
    uint32 failure_command;
    uint32 final_state;

    FUNCTION_MARKER(0x800CF7F0, "selectvr");
    ensure_task_vblank_control();

restart_card_scan:
    w_u32(0x800D4FA8, 1);

ask_card_selection:
    selectvr_card_request(0x0100000A);
    selected = r_u32(0x800CAC04);
    if (selected != 0xFFFFFFFF)
    {
        status = card_poll_state(selected) & 0xFF;
        selected = r_u32(0x800CAC04);
        w_u32(0x800D4FB8 + selected * 4, status);
        if (status == 3)
        {
            w_u32(0x800CAC04, 0xFFFFFFFF);
            goto ask_card_selection;
        }
        goto process_selected_card;
    }
    present = 0;
    w_u32(0x800CAC08, 0);
    for (slot = 0; slot < 2; ++slot)
    {
        status = card_poll_state(slot) & 0xFF;
        w_u32(0x800D4FB8 + slot * 4, status);
        if (status != 3)
        {
            ++present;
            mask = r_u32(0x800CAC08);
            w_u32(0x800CAC08, mask | (1 << slot));
        }
    }
    if (present == 0)
    {
        selectvr_card_request(0x41000008);
        if (r_u32(0x800D4F9C) == 0)
        {
            for (slot = 0; slot < 2; ++slot)
            {
                if ((card_poll_state(slot) & 0xFF) != 3)
                    goto restart_card_scan;
            }
        }
        final_state = 2;
        goto finish_card_error;
    }
    w_u32(0x800D4FB0, 0xFFFFFFFE);
    mask = r_u32(0x800CAC08);
    w_u32(0x800D4FAC, 0x20000001);
    w_u32(0x800CAC08, mask & 0xFFFFFF7F);

monitor_card_selection:
    for (slot = 0; slot < 2; ++slot)
    {
        status = card_poll_state(slot) & 0xFF;
        old_status = r_u32(0x800D4FB8 + slot * 4);
        if (status != old_status)
        {
            w_u32(0x800D4FB8 + slot * 4, status);
            if (status == 3)
            {
                mask = r_u32(0x800CAC08);
                w_u32(0x800CAC08, mask & ~(1 << slot));
            }
            else if (status != 0x80000000)
            {
                mask = r_u32(0x800CAC08);
                w_u32(0x800CAC08, mask | (1 << slot));
            }
            mask = r_u32(0x800CAC08);
            w_u32(0x800D4FA8, 1);
            w_u32(0x800CAC08, mask | 0x80);
        }
    }
    response = r_u32(0x800D4FB0);
    if ((sint32)response < 0)
    {
        if (response == 0xFFFFFFFF)
            return selectvr_card_request(0x80000000);
    }
    else
    {
        if (response == 2)
        {
            w_u32(0x800D4FA8, 0);
            return selectvr_card_request(0x80000000);
        }
        mask = r_u32(0x800CAC08);
        if (mask == 0 || (mask & ((uint32)1 << (response & 31))) == 0)
        {
            w_u32(0x800CAC04, 0xFFFFFFFF);
            goto restart_card_scan;
        }
        w_u32(0x800CAC04, response);
    }
    response = r_u32(0x800D4FB0);
    if (response == 0xFFFFFFFE)
        goto monitor_card_selection;

process_selected_card:
    selected = r_u32(0x800CAC04);
    status = r_u32(0x800D4FB8 + selected * 4);
    if (status == 0x80000000)
        goto card_operation_failed;
    if (status == 1)
    {
        selectvr_card_request(0x43000005);
        if (r_u32(0x800D4F9C) != 0)
        {
            w_u32(0x800D4FA8, 4);
            goto clear_card_selection;
        }
        if (selectvr_card_request(0x10000001) != 0)
        {
            w_u32(0x800D4FA8, 4);
            goto clear_card_selection;
        }
        selected = r_u32(0x800CAC04);
        if ((card_poll_state(selected) & 0xFF) != 1)
        {
            failure_command = 0x45000003;
            goto report_card_failure;
        }
        selectvr_card_request(0x0100000B);
        selected = r_u32(0x800CAC04);
        if (card_format(selected) == 0)
        {
            w_u32(0x800CAC04, 0xFFFFFFFF);
            selectvr_card_request(0x45000007);
            final_state = 5;
            goto finish_card_error;
        }
        selected = r_u32(0x800CAC04);
        status = card_poll_state(selected) & 0xFF;
        selected = r_u32(0x800CAC04);
        w_u32(0x800D4FB8 + selected * 4, status);
        if (status != 0)
            goto card_operation_failed;
    }
    selected = r_u32(0x800CAC04);
    directory_address = card_get_directory(selected);
    selected = r_u32(0x800CAC04);
    w_u32(0x800D4FC0 + selected * 4, directory_address);
    match = 16;
    if (directory_address == 0)
        goto card_operation_failed;
    count = r_u8(directory_address + 2);
    for (index = 0; index < count; ++index)
    {
        entry_address = directory_address + 4 + index * 28;
        if (strncmp((const char *)psx_addr(entry_address, 13), (const char *)psx_addr(0x800CAB7C, 13), 13) == 0)
            match = index;
        count = r_u8(directory_address + 2);
    }
    selected = r_u32(0x800CAC04);
    if (card_poll_state(selected) != 0)
    {
        failure_command = 0x45000003;
        goto report_card_failure;
    }
    if (r_u32(0x800D4F9C) != 0)
    {
        if ((sint32)match >= 16)
        {
            selectvr_card_request(0x43200004);
            goto clear_card_selection;
        }
        selectvr_card_request(0x01000009);
        if (selectvr_load_progress(directory_address, match) == 0)
            goto card_operation_failed;
        w_u32(0x800D4F9C, 2);
        goto finish_card_success;
    }
    if ((sint32)match < 16)
    {
        if (selectvr_card_request(0x10000000) != 0)
            goto clear_card_selection;
        selected = r_u32(0x800CAC04);
        if (card_poll_state(selected) != 0)
        {
            failure_command = 0x45000003;
            goto report_card_failure;
        }
        entry_address = directory_address + match * 28 + 4;
        first_digit = r_u8(entry_address + 14);
        selected = r_u32(0x800CAC04);
        second_digit = r_u8(entry_address + 15);
        third_digit = r_u8(entry_address + 16);
        sequence = (first_digit - 48) * 100 + (second_digit - 48) * 10 + third_digit - 48;
        if (card_delete_file(selected, entry_address) == 0)
            goto card_operation_failed;
        ++sequence;
        w_u32(0x800D4F94, sequence);
        if (sequence >= 1000)
            w_u32(0x800D4F94, 0);
        selected = r_u32(0x800CAC04);
        directory_address = card_get_directory(selected);
        selected = r_u32(0x800CAC04);
        w_u32(0x800D4FC0 + selected * 4, directory_address);
        if (directory_address == 0)
            report_assertion(0x800D4A78, 650);
    }
    if (r_u8(directory_address + 3) == 0)
    {
        failure_command = 0x43200004;
        goto report_card_failure;
    }
    selectvr_card_request(0x01000009);
    if (selectvr_save_progress(directory_address) == 0)
        goto card_operation_failed;

finish_card_success:
    w_u32(0x800D4FA8, 0);
    return selectvr_card_request(0xC1000001);

clear_card_selection:
    w_u32(0x800CAC04, 0xFFFFFFFF);
    goto ask_card_selection;

report_card_failure:
    selectvr_card_request(failure_command);
    w_u32(0x800CAC04, 0xFFFFFFFF);
    final_state = 5;
    goto finish_card_error;

card_operation_failed:
    selectvr_card_request(0x45000003);
    final_state = 5;

finish_card_error:
    w_u32(0x800D4FA8, final_state);
    return selectvr_card_request(0xC5000002);
}

uint32 selectvr_format_save_title(uint32 destination_address)
{
    FUNCTION_MARKER(0x800D225C, "selectvr");
    (void)r_u32(0x800D4F94);
    return format_string((char *)psx_addr(destination_address, 41), (const char *)psx_addr(0x800D4C1C, 7), (const char *)psx_addr(0x800D4C24, 7), (const char *)psx_addr(0x800D4C2C, 3), (const char *)psx_addr(0x800D4C30, 33));
}

uint32 selectvr_serialize_progress(uint32 destination_address)
{
    uint32 block_address;
    uint32 payload_address;
    uint32 output_address;
    uint32 position;
    uint32 index;
    uint32 value;
    uint32 crc;

    FUNCTION_MARKER(0x800D233C, "selectvr");
    block_address = destination_address;
    payload_address = destination_address + 8;
    position = 256;
    for (;;)
    {
        output_address = block_address + 8;
        for (index = 0; index < 63; ++index)
        {
            value = r_u32(0x800D4E98 + index * 4);
            w_u32(output_address, value);
            output_address += 4;
        }
        position += 272;
        value = r_u32(0x800D4F94);
        w_u32(output_address, value);
        output_address += 4;
        value = r_u32(0x800D4F98);
        w_u32(output_address, value);
        output_address += 4;
        value = (uint32)r_s16(0x800B751C);
        w_u32(output_address, value);
        output_address += 4;
        w_u32(block_address, output_address - block_address);
        crc = selectvr_crc32(264, payload_address);
        w_u32(payload_address - 4, crc);
        payload_address += 272;
        block_address += 272;
        if ((sint32)(position + 272) >= 0x2001)
            return 0;
        diagnostic_print(0x800D4C54);
    }
}

uint32 selectvr_create_fade_from_script(uint32 message_id)
{
    uint32 actor_address;
    uint32 flags;
    uint32 duration;

    FUNCTION_MARKER(0x800CB0CC, "selectvr");
    actor_address = actor_new(3, 60);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800CAC74, 0x800CAED0, 0x800D485C);
    flags = selectvr_option_integer(109);
    duration = selectvr_option_integer(115);
    if (selectvr_initialize_fade(actor_address, flags, duration) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, message_id);
    return actor_address;
}

uint32 selectvr_option_integer(uint32 option)
{
    FUNCTION_MARKER(0x800CB1BC, "selectvr");
    return gcl_option_integer_or(option & 0xFF, 0);
}

uint32 selectvr_option_u16_or(uint32 option, uint32 default_value)
{
    uint32 parameter_address;

    FUNCTION_MARKER(0x800CB1E0, "selectvr");
    parameter_address = gcl_get_option(option & 0xFF);
    if (parameter_address != 0)
        return gcl_parameter_to_int(parameter_address) & 0xFFFF;
    return default_value & 0xFFFF;
}

uint32 selectvr_option_u16(uint32 option)
{
    FUNCTION_MARKER(0x800CB228, "selectvr");
    return selectvr_option_u16_or(option & 0xFF, 0) & 0xFFFF;
}

uint32 selectvr_option_vector_or(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address)
{
    uint32 parameter_address;

    FUNCTION_MARKER(0x800CB24C, "selectvr");
    parameter_address = gcl_get_option(option & 0xFF);
    if (parameter_address != 0)
    {
        parameter_address = gcl_next_parameter();
        return gcl_parameter_to_vector(parameter_address, vector_address);
    }
    w_u16(vector_address, default_x);
    w_u16(vector_address + 2, default_y);
    w_u16(vector_address + 4, default_z);
    return 0;
}

uint32 selectvr_option_vector(uint32 option, uint32 vector_address)
{
    FUNCTION_MARKER(0x800CB2CC, "selectvr");
    return selectvr_option_vector_or(option & 0xFF, 0, 0, 0, vector_address);
}

uint32 selectvr_build_dynamic_segment(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address)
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

    FUNCTION_MARKER(0x800CB3EC, "selectvr");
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

uint32 selectvr_draw_animated_choices(uint32 output_address, uint32 control_address)
{
    uint32 phase;
    uint32 data_address;
    uint32 descriptor_address;
    uint32 value;

    FUNCTION_MARKER(0x800D01E4, "selectvr");
    phase = r_u32(control_address);
    data_address = r_u32(control_address + 12);
    if (phase == 1)
        advance_value_delta_pairs(data_address + 4, 2);
    descriptor_address = r_u32(data_address + 20);
    value = (uint32)r_s16(data_address + 6);
    w_u16(descriptor_address, value);
    descriptor_address = r_u32(data_address + 20);
    value = (uint32)r_s16(data_address + 14);
    w_u16(descriptor_address + 2, value);
    descriptor_address = r_u32(data_address + 20);
    return selectvr_draw_choice_list(output_address, descriptor_address);
}

uint32 selectvr_set_animated_text(uint32 index, uint32 x, uint32 y, sint32 duration, sint32 text_index)
{
    uint32 objects_address;
    uint32 control_address;
    uint32 data_address;
    uint32 text_address;
    uint32 phase;
    sint32 x_delta;
    sint32 y_delta;

    FUNCTION_MARKER(0x800D02E8, "selectvr");
    objects_address = r_u32(0x800D4FD4);
    data_address = objects_address + index * 28 + 192;
    control_address = objects_address + index * 16;
    text_address = r_u32(0x800CAC0C + (uint32)text_index * 4);
    w_u32(data_address + 4, text_address);
    w_u32(control_address + 8, 0x800CFF08);
    w_u32(control_address + 12, data_address);
    if (text_index < 0)
    {
        w_u32(control_address, 0);
        return 0x800CFF08;
    }
    if (duration <= 0)
    {
        w_u32(data_address + 8, x << 16);
        w_u32(data_address + 16, y << 16);
        phase = 2;
    }
    else
    {
        x_delta = (sint32)((x << 16) - r_u32(data_address + 8));
        x_delta /= duration;
        y_delta = (sint32)((y << 16) - r_u32(data_address + 16));
        y_delta /= duration;
        w_u32(data_address + 20, (uint32)y_delta);
        w_u32(data_address + 12, (uint32)x_delta);
        phase = 1;
    }
    w_u32(control_address, phase);
    w_u32(data_address + 24, 0x00748956);
    w_u32(control_address + 4, (uint32)duration);
    return 0x00748956;
}

uint32 selectvr_set_animated_choices(uint32 index, uint32 x, uint32 y, sint32 duration, uint32 descriptor_address)
{
    uint32 objects_address;
    uint32 control_address;
    uint32 data_address;
    uint32 phase;
    sint32 x_delta;
    sint32 y_delta;

    FUNCTION_MARKER(0x800D0404, "selectvr");
    objects_address = r_u32(0x800D4FD4);
    control_address = objects_address + index * 16;
    data_address = objects_address + 0x220;
    w_u32(control_address + 8, 0x800D01E4);
    w_u32(control_address + 12, data_address);
    if (duration <= 0)
    {
        w_u32(objects_address + 0x224, x << 16);
        w_u32(objects_address + 0x22C, y << 16);
        phase = 2;
    }
    else
    {
        x_delta = (sint32)((x << 16) - r_u32(objects_address + 0x224));
        x_delta /= duration;
        y_delta = (sint32)((y << 16) - r_u32(objects_address + 0x22C));
        y_delta /= duration;
        w_u32(objects_address + 0x230, (uint32)y_delta);
        w_u32(objects_address + 0x228, (uint32)x_delta);
        phase = 1;
    }
    w_u32(control_address, phase);
    w_u32(data_address + 20, descriptor_address);
    w_u32(control_address + 4, (uint32)duration);
    return phase;
}

uint32 selectvr_set_animated_line(uint32 index, uint32 first_x, uint32 first_y, uint32 second_x, uint32 second_y, sint32 duration)
{
    uint32 objects_address;
    uint32 control_address;
    uint32 data_address;
    uint32 phase;
    sint32 first_x_delta;
    sint32 first_y_delta;
    sint32 second_x_delta;
    sint32 second_y_delta;

    FUNCTION_MARKER(0x800D04DC, "selectvr");
    objects_address = r_u32(0x800D4FD4);
    control_address = objects_address + index * 16;
    w_u32(control_address + 8, 0x800CFF94);
    data_address = objects_address + index * 40 + 104;
    w_u32(control_address + 12, data_address);
    if (duration <= 0)
    {
        w_u32(data_address + 4, first_x << 16);
        w_u32(data_address + 12, first_y << 16);
        w_u32(data_address + 20, second_x << 16);
        w_u32(data_address + 28, second_y << 16);
        phase = 2;
    }
    else
    {
        first_x_delta = (sint32)((first_x << 16) - r_u32(data_address + 4));
        first_x_delta /= duration;
        first_y_delta = (sint32)((first_y << 16) - r_u32(data_address + 12));
        first_y_delta /= duration;
        second_x_delta = (sint32)((second_x << 16) - r_u32(data_address + 20));
        second_x_delta /= duration;
        second_y_delta = (sint32)((second_y << 16) - r_u32(data_address + 28));
        second_y_delta /= duration;
        w_u32(data_address + 8, (uint32)first_x_delta);
        w_u32(data_address + 16, (uint32)first_y_delta);
        w_u32(data_address + 32, (uint32)second_y_delta);
        w_u32(data_address + 24, (uint32)second_x_delta);
        phase = 1;
    }
    w_u32(control_address, phase);
    w_u32(data_address + 36, 0x003D482E);
    w_u32(control_address + 4, (uint32)duration);
    return 0x003D482E;
}

uint32 selectvr_set_animated_panel(uint32 x, uint32 y, uint32 width, uint32 height, sint32 duration)
{
    uint32 objects_address;
    uint32 phase;
    sint32 x_delta;
    sint32 y_delta;
    sint32 width_delta;
    sint32 height_delta;

    FUNCTION_MARKER(0x800D066C, "selectvr");
    objects_address = r_u32(0x800D4FD4);
    w_u32(objects_address + 0xB8, 0x800D0098);
    w_u32(objects_address + 0xBC, objects_address + 0x238);
    if (duration <= 0)
    {
        w_u32(objects_address + 0x23C, x << 16);
        w_u32(objects_address + 0x244, y << 16);
        w_u32(objects_address + 0x24C, width << 16);
        w_u32(objects_address + 0x254, height << 16);
        phase = 2;
        w_u32(objects_address + 0xB0, phase);
    }
    else
    {
        x_delta = (sint32)((x << 16) - r_u32(objects_address + 0x23C));
        x_delta /= duration;
        y_delta = (sint32)((y << 16) - r_u32(objects_address + 0x244));
        y_delta /= duration;
        width_delta = (sint32)((width << 16) - r_u32(objects_address + 0x24C));
        width_delta /= duration;
        height_delta = (sint32)((height << 16) - r_u32(objects_address + 0x254));
        height_delta /= duration;
        phase = 1;
        w_u32(objects_address + 0xB0, phase);
        w_u32(objects_address + 0x240, (uint32)x_delta);
        w_u32(objects_address + 0x248, (uint32)y_delta);
        w_u32(objects_address + 0x250, (uint32)width_delta);
        w_u32(objects_address + 0x258, (uint32)height_delta);
    }
    w_u32(objects_address + 0xB4, (uint32)duration);
    return phase;
}

uint32 selectvr_draw_actor_sprite(uint32 actor_address, uint32 ordering_address)
{
    uint32 arena_address;
    uint32 packet_address;
    uint32 font_address;
    uint32 packet_tag;
    uint32 width;
    uint32 ordering_tag;
    uint32 result;

    FUNCTION_MARKER(0x800D093C, "selectvr");
    arena_address = r_u32(actor_address + 0x20);
    packet_address = r_u32(arena_address);
    font_address = r_u32(actor_address + 0x214);
    w_u32(arena_address, packet_address + 20);
    initialize_sprite(packet_address);
    packet_tag = r_u32(packet_address);
    width = r_u8(font_address + 7);
    w_u16(packet_address + 10, 200);
    w_u8(packet_address + 13, 4);
    w_u16(packet_address + 16, 252);
    w_u16(packet_address + 18, 14);
    w_u8(packet_address + 12, 0);
    w_u16(packet_address + 8, 160 - (width >> 1));
    ordering_tag = r_u32(ordering_address);
    w_u32(packet_address, (packet_tag & 0xFF000000) | (ordering_tag & 0xFFFFFF));
    ordering_tag = r_u32(ordering_address);
    result = (ordering_tag & 0xFF000000) | (packet_address & 0xFFFFFF);
    w_u32(ordering_address, result);
    return result;
}

uint32 selectvr_close_card_info(uint32 info_address)
{
    uint32 result;

    FUNCTION_MARKER(0x800D1138, "selectvr");
    result = diagnostic_print(0x800D4B08);
    if (info_address)
        return free_heap_block(2, info_address);
    return result;
}

uint32 selectvr_allocate_card_info(uint32 pointer_address, uint32 count)
{
    uint32 info_address;

    FUNCTION_MARKER(0x800D117C, "selectvr");
    info_address = r_u32(pointer_address);
    if (info_address)
        return info_address;
    info_address = allocate_heap_block(2, count * 40 + 40);
    w_u32(pointer_address, info_address);
    if (!info_address)
    {
        diagnostic_print(0x800D4B14);
        w_u32(1, 0);
    }
    info_address = r_u32(pointer_address);
    return diagnostic_print(0x800D4B28, info_address);
}

uint32 selectvr_initialize_card_choices(uint32 actor_address, uint32 title_address, uint32 info_address)
{
    uint32 entry_address;
    uint32 entry_count;
    uint32 slot;
    uint32 mask;
    uint32 source_address;
    uint32 selected_slot;
    uint32 first_word;
    uint32 second_word;
    uint32 mode;
    uint32 font_address;
    sint32 selected;

    FUNCTION_MARKER(0x800D11F8, "selectvr");
    entry_address = info_address + 40;
    entry_count = 0;
    selected = -1;
    for (slot = 0; slot < 2; ++slot)
    {
        mask = r_u32(0x800CAC08);
        if (mask & (1u << slot))
        {
            source_address = r_u32(0x800CAC40 + slot * 4);
            if (entry_address && source_address)
                strcpy((char *)psx_addr(entry_address, 14), (const char *)psx_addr(source_address, 14));
            selected_slot = r_u32(0x800CAC04);
            w_u32(entry_address + 32, slot);
            w_u32(entry_address + 36, 32);
            if (slot == selected_slot)
                selected = (sint32)slot;
            entry_address += 40;
            ++entry_count;
        }
    }
    if (!entry_count)
    {
        first_word = r_u32(0x800D4B68);
        second_word = r_u32(0x800D4B6C);
        w_u32(info_address + 40, first_word);
        w_u32(info_address + 44, second_word);
        entry_address = info_address + 80;
        w_u32(info_address + 72, 0xFFFFFFFF);
        mode = r_u32(0x800D4F9C);
        w_u32(info_address + 76, 32);
        selected = mode == 1;
        entry_count = 1;
    }
    w_u8(info_address + 36, entry_count);
    mode = r_u32(0x800D4F9C);
    if (mode == 1)
    {
        source_address = r_u32(0x800CAC48);
        if (entry_address && source_address)
            strcpy((char *)psx_addr(entry_address, 7), (const char *)psx_addr(source_address, 7));
        w_u32(entry_address + 32, 0xFFFFFFFF);
        w_u32(entry_address + 36, 33);
        ++entry_count;
    }
    font_address = r_u32(actor_address + 0x214);
    w_u8(info_address + 8, entry_count);
    w_u32(info_address + 28, font_address);
    if (selected < 0)
        selected = 0;
    w_u16(info_address + 4, (uint32)selected);
    w_u16(info_address + 6, 0);
    w_u32(info_address + 32, title_address);
    w_u16(info_address, 160);
    w_u16(info_address + 2, 100);
    w_u16(info_address + 22, 4);
    w_u16(info_address + 14, 0xFFFF);
    w_u16(info_address + 16, 128);
    w_u16(info_address + 24, 0xFFFF);
    w_u16(info_address + 18, 128);
    w_u16(info_address + 20, 1);
    w_u16(info_address + 10, 0);
    return 1;
}

uint32 selectvr_initialize_confirmation(uint32 actor_address, uint32 strings_address, sint32 count, uint32 selected, uint32 title_address, uint32 info_address)
{
    uint32 index;
    uint32 entry_address;
    uint32 source_address;
    uint32 font_address;

    FUNCTION_MARKER(0x800D1420, "selectvr");
    index = 0;
    entry_address = info_address + 40;
    while ((sint32)index < count)
    {
        source_address = r_u32(strings_address);
        if (entry_address && source_address)
            strcpy((char *)psx_addr(entry_address, 32), (const char *)psx_addr(source_address, 4));
        w_u32(entry_address + 32, index);
        w_u32(entry_address + 36, index == 1 ? 33 : 32);
        entry_address += 40;
        ++index;
        strings_address += 4;
    }
    font_address = r_u32(actor_address + 0x214);
    w_u8(info_address + 8, index);
    w_u16(info_address + 6, 0);
    w_u16(info_address + 4, selected);
    w_u32(info_address + 32, title_address);
    w_u16(info_address, 160);
    w_u16(info_address + 2, 140);
    w_u16(info_address + 16, 64);
    w_u16(info_address + 14, 1);
    w_u16(info_address + 10, 0);
    w_u16(info_address + 18, 32);
    w_u16(info_address + 20, 1);
    w_u32(info_address + 28, font_address);
    return 32;
}

uint32 selectvr_update_choice_input(uint32 input_address, uint32 *result_address, uint32 info_address)
{
    uint32 columns;
    uint32 count;
    uint32 held;
    uint32 pressed;
    uint32 value;
    uint32 sound;
    sint32 selected;

    FUNCTION_MARKER(0x800D1734, "selectvr");
    columns = r_u8(info_address + 36);
    selected = r_s16(info_address + 4);
    held = r_u16(input_address);
    if (selected < (sint32)columns)
    {
        if (columns >= 2)
        {
            if (held & 0x8000)
            {
                if (selected)
                {
                    function_8003483c(0, 63, 31);
                    w_u16(info_address + 4, 0);
                }
            }
            else if ((held & 0x2000) && !selected)
            {
                function_8003483c(0, 63, 31);
                w_u16(info_address + 4, 1);
            }
        }
    }
    else
    {
        count = r_u8(info_address + 8);
        if ((sint32)(count - columns) >= 2)
        {
            if (held & 0x8000)
            {
                if (selected != (sint32)columns)
                {
                    function_8003483c(0, 63, 31);
                    value = r_u8(info_address + 36);
                    w_u16(info_address + 4, value);
                }
            }
            else if ((held & 0x2000) && selected == (sint32)columns)
            {
                function_8003483c(0, 63, 31);
                value = r_u8(info_address + 36);
                w_u16(info_address + 4, value + 1);
            }
        }
    }
    count = r_u8(info_address + 8);
    columns = r_u8(info_address + 36);
    if (columns < count && (r_u32(0x800CAC08) & 3))
    {
        if (held & 0x1000)
        {
            selected = r_s16(info_address + 4);
            if (selected >= (sint32)columns)
            {
                function_8003483c(0, 63, 31);
                value = r_u16(info_address + 4) - 2;
                w_u16(info_address + 4, value);
                if ((sint16)value < 0)
                    w_u16(info_address + 4, 0);
            }
        }
        else if (held & 0x4000)
        {
            selected = r_s16(info_address + 4);
            if (selected < (sint32)columns)
            {
                function_8003483c(0, 63, 31);
                columns = r_u8(info_address + 36);
                value = r_u16(info_address + 4);
                count = r_u8(info_address + 8);
                value += columns;
                w_u16(info_address + 4, value);
                if ((sint32)count - 1 < (sint16)value)
                    w_u16(info_address + 4, count - 1);
            }
        }
    }
    pressed = r_u16(input_address + 2);
    if (pressed & 0x20)
    {
        selected = r_s16(info_address + 4);
        value = r_u32(info_address + (uint32)selected * 40 + 72);
        *result_address = value;
        selected = r_s16(info_address + 4);
        sound = r_u32(info_address + (uint32)selected * 40 + 76);
        function_8003483c(0, 63, sound);
        return 1;
    }
    if (pressed & 0x40)
    {
        function_8003483c(0, 63, 33);
        value = (uint32)r_s16(info_address + 14);
        *result_address = value;
        return 1;
    }
    return 0;
}

uint32 selectvr_initialize_card_font(uint32 actor_address)
{
    uint32 rectangle_words[2];
    PSX_RECT rectangle;
    uint32 rectangle_reference;
    uint32 font_words[11];
    XportMemoryRef font;
    uint32 font_address;
    uint32 bytes;
    uint32 index;
    uint32 first;
    uint32 second;
    uint32 third;
    uint32 fourth;

    FUNCTION_MARKER(0x800D2438, "selectvr");
    (void)r_u32(0x800D4C58);
    rectangle_words[0] = r_u32(0x800D4C58);
    (void)r_u32(0x800D4C5C);
    rectangle_words[1] = r_u32(0x800D4C5C);
    font_address = r_u32(actor_address + 0x214);
    if (font_address)
        return font_address;
    for (index = 0; index < 11; ++index)
        font_words[index] = 0;
    rectangle.x = (sint16)rectangle_words[0];
    rectangle.y = (sint16)(rectangle_words[0] >> 16);
    rectangle.w = (sint16)rectangle_words[1];
    rectangle.h = (sint16)(rectangle_words[1] >> 16);
    ClearImage(&rectangle, 0, 0, 0);
    rectangle_words[0] = (uint16)rectangle.x | ((uint32)(uint16)rectangle.y << 16);
    rectangle_words[1] = (uint16)rectangle.w | ((uint32)(uint16)rectangle.h << 16);
    rectangle_reference = retain_font_rectangle(rectangle_words);
    font = xport_host_ref(font_words);
    font_initialize(font, rectangle_reference, 960, 510);
    font_configure(font, -1, -1, 0, 0, 2, 0);
    bytes = font_buffer_size(font);
    font_address = allocate_heap_block(2, bytes + 44);
    if (!font_address)
        report_assertion(0x800D4A78, 2074);
    font_bind_buffer(font, font_address + 44);
    font_set_palette(font, 0, 0x6739, 0);
    font_set_palette(font, 1, 0x3BEF, 0);
    font_set_palette(font, 2, 0x3A4B, 0);
    font_upload_palette(font);
    w_u32(actor_address + 0x214, font_address);
    for (index = 0; index < 8; index += 4)
    {
        first = font_words[index];
        second = font_words[index + 1];
        third = font_words[index + 2];
        fourth = font_words[index + 3];
        w_u32(font_address + index * 4, first);
        w_u32(font_address + index * 4 + 4, second);
        w_u32(font_address + index * 4 + 8, third);
        w_u32(font_address + index * 4 + 12, fourth);
    }
    first = font_words[8];
    second = font_words[9];
    third = font_words[10];
    w_u32(font_address + 32, first);
    w_u32(font_address + 36, second);
    w_u32(font_address + 40, third);
    return first;
}

uint32 selectvr_free_card_font(uint32 actor_address)
{
    uint32 font_address;
    uint32 rectangle_reference;
    uint32 result;

    FUNCTION_MARKER(0x800D25D4, "selectvr");
    font_address = r_u32(actor_address + 0x214);
    rectangle_reference = font_address ? r_u32(font_address + 8) : 0;
    result = free_heap_block(2, font_address);
    release_font_rectangle(rectangle_reference);
    w_u32(actor_address + 0x214, 0);
    return result;
}

uint32 selectvr_initialize_card_menu(uint32 descriptor_address, uint32 mode)
{
    uint32 prefix_address;
    uint32 marker;

    FUNCTION_MARKER(0x800D2608, "selectvr");
    w_u32(0x800D4FD8, 0);
    w_u32(0x800D4FA0, descriptor_address);
    selectvr_allocate_card_objects();
    prefix_address = r_u32(0x800ADA0C);
    w_u32(0x800CAC04, 0xFFFFFFFF);
    if (prefix_address)
        strcpy((char *)psx_addr(0x800CAB7C, 24), (const char *)psx_addr(prefix_address, 13));
    marker = r_u8(descriptor_address);
    w_u8(0x800CAB88, marker);
    return selectvr_start_card_task(mode);
}

uint32 selectvr_begin_progress_save(uint32 context, uint32 slot)
{
    FUNCTION_MARKER(0x800D2684, "selectvr");
    w_u8(0x800CAC59, 0);
    w_u32(0x800D4FE4, context);
    w_u8(0x800CAC5A, slot);
    w_u32(0x800D4FE8, slot);
    return selectvr_initialize_card_menu(0x800CAC58, 0);
}

uint32 selectvr_begin_progress_load(uint32 context)
{
    FUNCTION_MARKER(0x800D26CC, "selectvr");
    w_u32(0x800D4FE4, context);
    return selectvr_initialize_card_menu(0x800CAC58, 1);
}

uint32 selectvr_open_save_menu(uint32 descriptor_address)
{
    FUNCTION_MARKER(0x800D26FC, "selectvr");
    selectvr_initialize_card_font(0x800BFAD0);
    return selectvr_initialize_card_menu(descriptor_address, 0);
}

uint32 selectvr_update_save_menu(uint32 input_address)
{
    FUNCTION_MARKER(0x800D273C, "selectvr");
    return selectvr_update_card_menu(0x800BFAD0, input_address);
}

uint32 selectvr_close_save_menu(void)
{
    FUNCTION_MARKER(0x800D2768, "selectvr");
    return selectvr_free_card_font(0x800BFAD0);
}

uint32 selectvr_shift_extra_items_down(uint32 actor_address)
{
    uint32 progress;
    uint32 state;
    uint32 index;
    uint32 record_address;
    uint32 value;
    uint32 first_y;
    uint32 second_y;

    FUNCTION_MARKER(0x800D2790, "selectvr");
    progress = r_u32(0x800D4F98);
    if (progress < 32)
        return 1;
    state = r_u32(actor_address + 0x2F4);
    if (state)
        return state;
    record_address = 0x800C971C;
    for (index = 94; index < 119; ++index)
    {
        value = r_u16(record_address + 2);
        w_u16(record_address + 2, value + 8);
        selectvr_initialize_menu_item(record_address, 0);
        record_address += 160;
    }
    first_y = r_u16(0x800C953E);
    second_y = r_u16(0x800C956E);
    w_u16(0x800C953E, first_y + 8);
    w_u16(0x800C956E, second_y + 8);
    selectvr_initialize_menu_item(0x800C5C5C + 119 * 160, 0);
    w_u32(actor_address + 0x2F4, 1);
    return 1;
}

uint32 selectvr_restore_extra_items(uint32 actor_address)
{
    uint32 progress;
    uint32 state;
    uint32 index;
    uint32 record_address;
    uint32 value;
    uint32 first_y;
    uint32 second_y;
    uint32 result;

    FUNCTION_MARKER(0x800D2874, "selectvr");
    progress = r_u32(0x800D4F98);
    if (progress < 32)
        return 1;
    state = r_u32(actor_address + 0x2F4);
    if (!state)
        return state;
    record_address = 0x800C971C;
    for (index = 94; index < 119; ++index)
    {
        value = r_u16(record_address + 2);
        w_u16(record_address + 2, value - 8);
        selectvr_initialize_menu_item(record_address, 0);
        record_address += 160;
    }
    first_y = r_u16(0x800C953E);
    second_y = r_u16(0x800C956E);
    w_u16(0x800C953E, first_y - 8);
    w_u16(0x800C956E, second_y - 8);
    result = selectvr_initialize_menu_item(0x800C5C5C + 119 * 160, 0);
    w_u32(actor_address + 0x2F4, 0);
    return result;
}

uint32 selectvr_upload_selection_texture(void)
{
    uint32 descriptor[6];
    uint32 pixels_address;
    uint32 first;
    uint32 second;
    uint32 bytes;
    uint32 *pixels;
    sint32 width;
    sint32 height;
    PSX_RECT *texture_rectangle;
    PSX_RECT palette_rectangle;

    FUNCTION_MARKER(0x800D312C, "selectvr");
    lookup_texture_resource(descriptor, 43, 42);
    pixels_address = descriptor[0];
    width = r_s16(0x800CAC70);
    height = r_s16(0x800CAC72);
    bytes = width > 0 && height > 0 ? (uint32)width * (uint32)height * 2 : 0;
    texture_rectangle = (PSX_RECT *)psx_addr(0x800CAC6C, 8);
    pixels = (uint32 *)psx_addr(pixels_address, bytes);
    LoadImagePSX(texture_rectangle, pixels);
    first = r_masked_u32(0x800CAC6C, 0xF);
    first = r_masked_u32(0x800CAC6C, 0xF);
    second = r_masked_u32(0x800CAC70, 0xF);
    second = r_masked_u32(0x800CAC70, 0xF);
    palette_rectangle.x = (sint16)first;
    palette_rectangle.y = (sint16)(first >> 16);
    palette_rectangle.w = (sint16)second;
    palette_rectangle.h = (sint16)(second >> 16);
    pixels_address = descriptor[1];
    height = r_u16(0x800CAC72);
    palette_rectangle.w = 16;
    palette_rectangle.h = 1;
    palette_rectangle.y = (sint16)((uint16)palette_rectangle.y + (uint32)height);
    pixels = (uint32 *)psx_addr(pixels_address, 32);
    LoadImagePSX(&palette_rectangle, pixels);
    return ((uint32)(sint32)palette_rectangle.y << 6) | (((uint16)palette_rectangle.x >> 4) & 0x3F);
}

uint32 selectvr_begin_category_transition(uint32 actor_address)
{
    uint32 category;
    uint32 first;
    uint32 count;
    uint32 record_address;
    uint32 linked_address;
    uint32 destination;
    uint32 selection;
    sint32 match;
    sint32 source_category;

    FUNCTION_MARKER(0x800D2954, "selectvr");
    category = r_u32(actor_address + 0x2D0);
    w_u32(actor_address + 0x2D4, 1);
    first = r_u32(0x800CA760 + category * 24);
    count = r_u32(0x800CA75C + category * 24);
    record_address = 0x800C5C5C + first * 160;
    while (count)
    {
        --count;
        w_u8(record_address + 74, 3);
        w_u16(record_address + 72, 0);
        record_address += 160;
    }
    category = r_u32(actor_address + 0x2C8);
    first = r_u32(0x800CA760 + category * 24);
    count = r_u32(0x800CA75C + category * 24);
    record_address = 0x800C5C5C + first * 160;
    while (count)
    {
        match = r_s32(record_address + 40);
        if (match >= 0)
        {
            source_category = r_s32(record_address + 36);
            category = r_u32(actor_address + 0x2D0);
            if ((uint32)source_category == category || source_category < 0)
            {
                first = r_u32(0x800CA760 + category * 24);
                linked_address = 0x800C5C5C + (first + (uint32)match) * 160;
                w_u32(record_address + 68, linked_address);
                category = r_u32(actor_address + 0x2D0);
                first = r_u32(0x800CA760 + category * 24);
                destination = r_u32(record_address + 40);
                linked_address = 0x800C5C5C + (first + destination) * 160;
                w_u8(linked_address + 74, 8);
                w_u16(record_address + 72, 0);
                w_u8(record_address + 74, 7);
            }
            else
            {
                w_u16(record_address + 72, 0);
                w_u8(record_address + 74, 5);
            }
        }
        else
        {
            w_u16(record_address + 72, 0);
            w_u8(record_address + 74, 5);
        }
        --count;
        record_address += 160;
    }
    selection = r_u32(actor_address + 0x2C4);
    match = r_s32(0x800C5C94 + selection * 160);
    if (match >= 0)
        selectvr_close_item_grid();
    category = r_u32(actor_address + 0x2D0);
    selection = r_u32(0x800CA764 + category * 24);
    w_u32(actor_address + 0x2D8, 7);
    w_u32(actor_address + 0x2CC, selection);
    category = r_u32(actor_address + 0x2D0);
    w_u16(actor_address + 32, 0);
    if (category == 3)
        selectvr_shift_extra_items_down(actor_address);
    category = r_u32(actor_address + 0x2D0);
    if (category == 2)
        return selectvr_restore_extra_items(actor_address);
    return 2;
}

uint32 selectvr_update_selection_panel(uint32 actor_address)
{
    uint32 selection;
    uint32 target_address;
    uint32 height;
    uint32 x;
    uint32 y;
    uint32 width;

    FUNCTION_MARKER(0x800D35EC, "selectvr");
    selection = r_u32(actor_address + 0x2CC);
    target_address = 0x800C5C8C + selection * 160;
    advance_menu_rectangle(actor_address + 0x2EC, actor_address + 0x2EC, target_address);
    height = (uint32)r_s16(actor_address + 0x2F2);
    x = (uint32)r_s16(actor_address + 0x2EC);
    y = (uint32)r_s16(actor_address + 0x2EE);
    width = (uint32)r_s16(actor_address + 0x2F0);
    return draw_selection_panel(actor_address, x, y, width, height);
}


uint32 selectvr_disable_item_range(uint32 category, uint32 first_index, uint32 last_index)
{
    uint32 remaining;
    uint32 first;
    uint32 record_address;
    uint32 value;
    uint32 linked_address;
    uint32 result;

    FUNCTION_MARKER(0x800D40F0, "selectvr");
    remaining = last_index - first_index + 1;
    first = r_u32(0x800CA764 + category * 24);
    result = 0x800C5C5C + first_index * 160 + first * 160;
    record_address = result - 160;
    while ((sint32)remaining > 0)
    {
        value = r_u32(record_address + 24);
        if ((sint32)value < 0)
            value = 0u - value;
        value = 0u - value;
        w_u32(record_address + 24, value);
        selectvr_initialize_menu_item(record_address, 0);
        result = r_u32(record_address + 64);
        if (result)
        {
            linked_address = 0x800C5C74 + result * 160;
            value = r_u32(linked_address);
            if ((sint32)value < 0)
                value = 0u - value;
            value = 0u - value;
            w_u32(linked_address, value);
            value = r_u32(record_address + 64);
            result = selectvr_initialize_menu_item(0x800C5C5C + value * 160, 0);
        }
        --remaining;
        record_address += 160;
    }
    return result;
}

uint32 selectvr_enable_all_items(void)
{
    uint32 index;
    uint32 record_address;
    uint32 value;

    FUNCTION_MARKER(0x800D4214, "selectvr");
    record_address = 0x800C5C5C;
    for (index = 0; index < 120; ++index)
    {
        value = r_u32(record_address + 24);
        if ((sint32)value < 0)
            value = 0u - value;
        w_u32(record_address + 24, value);
        selectvr_initialize_menu_item(record_address, 0);
        record_address += 160;
    }
    return 0;
}

uint32 selectvr_update_menu_mode(uint32 actor_address)
{
    uint32 mode;
    uint32 category;
    uint32 selection;
    uint32 first;
    uint32 count;
    uint32 record_address;
    uint32 linked_address;
    uint32 state;
    uint32 busy;
    uint32 index;
    uint32 result;
    sint32 match;

    FUNCTION_MARKER(0x800D3654, "selectvr");
    mode = r_u32(actor_address + 0x2D4);
    switch (mode)
    {
    case 0:
        selection = r_u32(actor_address + 0x2CC);
        w_u32(actor_address + 0x2C4, selection);
        result = selectvr_update_native_menu_input(actor_address);
        if (result == 0xFFFFFFFE)
            return 0xFFFFFFFF;
        category = r_u32(actor_address + 0x2C8);
        first = r_u32(0x800CA760 + category * 24);
        count = r_u32(0x800CA75C + category * 24);
        record_address = 0x800C5C5C + first * 160;
        while (count)
        {
            selectvr_update_menu_item(record_address);
            --count;
            record_address += 160;
        }
        selection = r_u32(actor_address + 0x2C4);
        match = r_s32(0x800C5C94 + selection * 160);
        if (match >= 0 || (r_u8(0x800C9806) == 5 && r_s16(0x800C9804) < 4))
        {
            category = r_u32(actor_address + 0x2C8);
            selection = r_u32(actor_address + 0x2CC);
            selectvr_update_item_grid(category, selection);
        }
        break;
    case 1:
        selection = r_u32(actor_address + 0x2C4);
        match = r_s32(0x800C5C94 + selection * 160);
        busy = 0;
        if (match >= 0)
        {
            record_address = 0x800C97BC;
            for (index = 0; index < 24; ++index)
            {
                selectvr_update_menu_item(record_address);
                record_address += 160;
            }
        }
        category = r_u32(actor_address + 0x2D0);
        first = r_u32(0x800CA760 + category * 24);
        count = r_u32(0x800CA75C + category * 24);
        record_address = 0x800C5C5C + first * 160;
        while (count)
        {
            selectvr_update_menu_item(record_address);
            --count;
            state = r_u8(record_address + 74);
            record_address += 160;
            busy |= state != 0;
        }
        category = r_u32(actor_address + 0x2C8);
        first = r_u32(0x800CA760 + category * 24);
        count = r_u32(0x800CA75C + category * 24);
        record_address = 0x800C5C5C + first * 160;
        while (count)
        {
            selectvr_update_menu_item(record_address);
            state = r_u8(record_address + 74);
            match = r_s32(record_address + 40);
            busy |= state != 8;
            if (match >= 0 && state == 8)
            {
                category = r_u32(actor_address + 0x2D0);
                first = r_u32(0x800CA760 + category * 24);
                linked_address = 0x800C5C5C + (first + (uint32)match) * 160;
                w_u8(linked_address + 74, 0);
                category = r_u32(actor_address + 0x2D0);
                first = r_u32(0x800CA760 + category * 24);
                selection = r_u32(record_address + 40);
                linked_address = 0x800C5C5C + (first + selection) * 160;
                w_u16(linked_address + 72, 0);
            }
            --count;
            record_address += 160;
        }
        if (!busy)
        {
            category = r_u32(actor_address + 0x2D0);
            w_u16(actor_address + 32, 0);
            w_u32(actor_address + 0x2C8, category);
            selection = r_u32(0x800CA764 + category * 24);
            w_u32(actor_address + 0x2C4, selection);
            selection = r_u32(actor_address + 0x2C4);
            w_u32(actor_address + 0x2D4, 0);
            match = r_s32(0x800C5C94 + selection * 160);
            if (match >= 0)
            {
                category = r_u32(actor_address + 0x2C8);
                selectvr_initialize_item_grid(category, selection);
            }
        }
        break;
    case 2:
    case 4:
        category = r_u32(actor_address + 0x2C8);
        busy = 0;
        first = r_u32(0x800CA760 + category * 24);
        count = r_u32(0x800CA75C + category * 24);
        record_address = 0x800C5C5C + first * 160;
        while (count)
        {
            selectvr_update_menu_item(record_address);
            selection = r_u32(actor_address + 0x2C4);
            if (record_address != 0x800C5C5C + selection * 160)
            {
                state = r_u8(record_address + 74);
                busy |= state != 8 && state != 0;
            }
            --count;
            record_address += 160;
        }
        selection = r_u32(actor_address + 0x2C4);
        match = r_s32(0x800C5C94 + selection * 160);
        if (match >= 0)
        {
            record_address = 0x800C97BC;
            for (index = 0; index < 24; ++index)
            {
                selectvr_update_menu_item(record_address);
                record_address += 160;
            }
        }
        if (!busy && r_u32(actor_address + 0x2D4) == 2)
        {
            selection = r_u32(actor_address + 0x2C4);
            execute_menu_item(0x800C5C5C + selection * 160, 0x800C5C5C);
            w_u32(actor_address + 0x2D4, 4);
        }
        break;
    case 3:
        category = r_u32(actor_address + 0x2C8);
        first = r_u32(0x800CA760 + category * 24);
        count = r_u32(0x800CA75C + category * 24);
        record_address = 0x800C5C5C + first * 160;
        while (count)
        {
            selectvr_update_menu_item(record_address);
            --count;
            record_address += 160;
        }
        result = selectvr_update_save_menu(0x800B2D60);
        if (result)
        {
            selectvr_close_save_menu();
            return selectvr_reset_menu_mode(actor_address);
        }
        return result;
    default:
        return mode << 2;
    }
    return selectvr_update_selection_panel(actor_address);
}

uint32 selectvr_reset_menu_mode(uint32 actor_address)
{
    uint32 selection;
    uint32 buttons;
    uint32 first;
    uint32 count;
    uint32 result;

    FUNCTION_MARKER(0x800D3BAC, "selectvr");
    w_u32(actor_address + 0x2C8, 0);
    selection = r_u32(0x800CA764);
    w_u32(actor_address + 0x2CC, selection);
    selection = r_u32(0x800CA764);
    w_u32(actor_address + 0x2D8, 7);
    w_u32(actor_address + 0x2D4, 0);
    w_u16(actor_address + 32, 0);
    w_u32(actor_address + 0x2E4, 10);
    w_u32(actor_address + 0x2C4, selection);
    buttons = r_u16(0x800B2D60);
    w_u16(actor_address + 0x2EC, 160);
    w_u16(actor_address + 0x2EE, 112);
    w_u16(actor_address + 0x2F0, 0);
    w_u16(actor_address + 0x2F2, 0);
    w_u32(actor_address + 0x2E8, buttons & 0xF000);
    selectvr_update_progress_labels(actor_address);
    selectvr_apply_progress_unlocks();
    first = r_u32(0x800CA760);
    count = r_u32(0x800CA75C);
    result = 0x800C5C5C + first * 160;
    if (count)
    {
        result += 72;
        do
        {
            --count;
            w_u8(result + 2, 1);
            w_u16(result, 0);
            result += 160;
        } while (count);
    }
    return preserve_result(result);
}

uint32 selectvr_update_progress_labels(uint32 actor_address)
{
    uint32 definitions;
    uint32 progress;
    uint32 index;
    uint32 value;
    uint32 label_address;
    uint32 digit;
    uint32 noise;
    uint32 byte_index;
    sint32 ticks;
    sint32 seconds;
    sint32 remainder;
    sint32 hundredths;
    sint32 thirds;
    sint32 minutes;
    sint32 tens;

    FUNCTION_MARKER(0x800D3C80, "selectvr");
    definitions = r_u32(actor_address + 0x2E0);
    progress = r_u32(0x800D4F98);
    definitions = gcl_assign_variable(definitions, progress);
    for (index = 0; index < 63; ++index)
    {
        value = r_u32(0x800D4E98 + index * 4);
        definitions = gcl_assign_variable(definitions, value);
        value = r_u32(0x800D4E98 + index * 4);
        if ((sint32)value < 0)
            value = 0u - value;
        ticks = (sint32)value;
        seconds = ticks / 30;
        remainder = ticks % 30;
        hundredths = (remainder * 100) / 30;
        digit = (uint32)(hundredths % 10) & 0xFF;
        thirds = remainder / 3;
        minutes = (seconds / 10) / 6;
        tens = minutes / 10;
        noise = (((uint32)seconds + digit * 29) * (uint32)thirds & 0xFF) >> 1;
        label_address = 0x800D4C98 + index * 8;
        w_u8(label_address + 5, 10);
        w_u8(label_address + 2, 10);
        w_u8(label_address + 7, (uint32)(hundredths % 10));
        w_u8(label_address + 6, (uint32)thirds);
        w_u8(label_address + 4, (uint32)(seconds % 10));
        w_u8(label_address + 3, (uint32)((seconds / 10) % 6));
        w_u8(label_address + 1, (uint32)(minutes % 10));
        w_u8(label_address, (uint32)(tens % 10));
        if (digit == 6)
            noise &= 3;
        else
            noise %= 3;
        value = r_u8(label_address + 7);
        w_u8(label_address + 7, value + noise);
        for (byte_index = 0; byte_index < 8; ++byte_index)
        {
            value = r_u8(label_address + byte_index);
            w_u8(label_address + byte_index, value + 100);
        }
    }
    return 0;
}

uint32 selectvr_apply_progress_unlocks(void)
{
    uint32 progress;
    uint32 category;
    uint32 first;

    FUNCTION_MARKER(0x800D4288, "selectvr");
    selectvr_enable_all_items();
    progress = r_u32(0x800D4F98);
    if (progress < 2)
    {
        w_u16(0x800C60BC, 0);
        w_u16(0x800C60BE, 0);
        w_u16(0x800C60C0, 0);
        w_u16(0x800C60C2, 0);
        selectvr_disable_item_range(0, 5, 5);
    }
    progress = r_u32(0x800D4F98);
    if (progress < 11)
    {
        w_u16(0x800C5E3C, 106);
        w_u16(0x800C5E3E, 112);
        w_u16(0x800C5E40, 108);
        w_u16(0x800C5E42, 8);
        w_u16(0x800C5E6C, 72);
        w_u16(0x800C5E6E, 109);
        w_u16(0x800C5E70, 176);
        w_u16(0x800C5E72, 14);
        w_u16(0x800C5EDC, 0);
        w_u16(0x800C5EDE, 0);
        w_u16(0x800C5EE0, 0);
        w_u16(0x800C5EE2, 0);
        w_u16(0x800C5F7C, 0);
        w_u16(0x800C5F7E, 0);
        w_u16(0x800C5F80, 0);
        w_u16(0x800C5F82, 0);
        selectvr_disable_item_range(0, 2, 3);
        progress = r_u32(0x800D4F98);
        category = 1;
        first = progress + 1;
    }
    else if (progress < 21)
    {
        w_u16(0x800C5E3C, 106);
        w_u16(0x800C5E3E, 103);
        w_u16(0x800C5E40, 108);
        w_u16(0x800C5E6E, 100);
        w_u16(0x800C5EDC, 90);
        w_u16(0x800C5EDE, 121);
        w_u16(0x800C5EE0, 140);
        w_u16(0x800C5E42, 8);
        w_u16(0x800C5E6C, 72);
        w_u16(0x800C5E70, 176);
        w_u16(0x800C5E72, 14);
        w_u16(0x800C5EE2, 8);
        w_u16(0x800C5F0C, 72);
        w_u16(0x800C5F0E, 118);
        w_u16(0x800C5F10, 176);
        w_u16(0x800C5F12, 14);
        w_u16(0x800C5F7C, 0);
        w_u16(0x800C5F7E, 0);
        w_u16(0x800C5F80, 0);
        w_u16(0x800C5F82, 0);
        selectvr_disable_item_range(0, 3, 3);
        progress = r_u32(0x800D4F98);
        category = 2;
        first = progress - 9;
    }
    else
    {
        if (progress >= 31)
            goto final_unlock;
        category = 3;
        first = progress - 19;
    }
    selectvr_disable_item_range(category, first, 10);
    progress = r_u32(0x800D4F98);
    if (progress < 31)
        selectvr_disable_item_range(3, 13, 13);
final_unlock:
    progress = r_u32(0x800D4F98);
    if (progress < 32)
    {
        w_u16(0x800C967C, 0);
        w_u16(0x800C967E, 0);
        w_u16(0x800C9680, 0);
        w_u16(0x800C9682, 0);
        return selectvr_disable_item_range(3, 14, 14);
    }
    return 0;
}

uint32 selectvr_update_menu_input(uint32 actor_address)
{
    uint32 held;
    uint32 previous;
    uint32 timer;
    uint32 direction;
    uint32 selection;
    uint32 next;
    uint32 record_address;
    uint32 category;
    uint32 first;
    uint32 count;
    uint32 pressed;
    uint32 linked;
    uint32 value;
    uint32 x;
    sint32 action;
    sint32 width;

    FUNCTION_MARKER(0x800D2B90, "selectvr");
    held = r_u16(0x800B2D60);
    previous = r_u32(actor_address + 0x2E8);
    if ((held & 0xF000) == previous)
    {
        timer = r_u32(actor_address + 0x2E4);
        w_u32(actor_address + 0x2E4, timer - 1);
        if ((sint32)timer > 0)
            held &= 0xFFF;
        else
            w_u32(actor_address + 0x2E4, 1);
    }
    else
    {
        w_u32(actor_address + 0x2E8, held & 0xF000);
        w_u32(actor_address + 0x2E4, 10);
    }
    if (held & 0xF000)
    {
        if (held & 0x8000)
            direction = 1;
        else if (held & 0x4000)
            direction = 2;
        else
            direction = held & 0x2000 ? 3 : 0;
        selection = r_u32(actor_address + 0x2C4);
        next = r_u32(0x800C5C64 + selection * 160 + direction * 4);
        if (next != 0xFFFFFFFF)
        {
            while (r_s32(0x800C5C74 + next * 160) <= 0)
            {
                next = r_u32(0x800C5C64 + next * 160 + direction * 4);
                if (next == 0xFFFFFFFF)
                    return 0;
            }
            w_u32(actor_address + 0x2CC, next);
            w_u32(actor_address + 0x2D8, 3);
            w_u32(actor_address + 0x2D4, 0);
            function_8003483c(0, 63, 31);
            selection = r_u32(actor_address + 0x2C4);
            if (r_s32(0x800C5C94 + selection * 160) >= 0)
                selectvr_close_item_grid();
            return 0;
        }
    }
    pressed = r_u16(0x800B2D62);
    if (pressed & 0x20)
    {
        selection = r_u32(actor_address + 0x2C4);
        action = r_s32(0x800C5C88 + selection * 160);
        if (action > 0)
        {
            category = r_u32(actor_address + 0x2C8);
            w_u32(actor_address + 0x2D4, 2);
            first = r_u32(0x800CA760 + category * 24);
            count = r_u32(0x800CA75C + category * 24);
            record_address = 0x800C5C5C + first * 160;
            while (count)
            {
                --count;
                w_u8(record_address + 74, 5);
                w_u16(record_address + 72, 0);
                record_address += 160;
            }
            selection = r_u32(actor_address + 0x2C4);
            w_u8(0x800C5CA6 + selection * 160, 0);
            selection = r_u32(actor_address + 0x2C4);
            linked = r_u32(0x800C5C9C + selection * 160);
            if (linked)
                w_u8(0x800C5CA6 + linked * 160, 0);
        }
        else if (action < 0)
        {
            selectvr_open_save_menu(0x800CAC58);
            category = r_u32(actor_address + 0x2C8);
            first = r_u32(0x800CA760 + category * 24);
            count = r_u32(0x800CA75C + category * 24);
            record_address = 0x800C5C5C + first * 160;
            while (count)
            {
                --count;
                w_u8(record_address + 74, 5);
                w_u16(record_address + 72, 0);
                record_address += 160;
            }
            w_u32(actor_address + 0x2D4, 3);
            return 0;
        }
        else
        {
            value = r_u32(0x800C5C74 + selection * 160);
            function_8003483c(0, 63, value == 0x6555 ? 0xB3 : 0xB1);
            selection = r_u32(actor_address + 0x2C4);
            category = r_u32(0x800C5C80 + selection * 160);
            w_u32(actor_address + 0x2D0, category);
            selectvr_begin_category_transition(actor_address);
            return 0;
        }
    }
    else
    {
        if (!(pressed & 0x40))
            return 0;
        category = r_u32(actor_address + 0x2C8);
        value = r_u32(0x800CA768 + category * 24);
        w_u32(actor_address + 0x2D0, value);
        if ((sint32)value >= 0)
        {
            selectvr_begin_category_transition(actor_address);
            function_8003483c(0, 63, 0xB3);
            return 0xFFFFFFFF;
        }
        category = r_u32(actor_address + 0x2C8);
        w_u32(actor_address + 0x2D4, 2);
        w_u32(actor_address + 0x2C4, 8);
        first = r_u32(0x800CA760 + category * 24);
        count = r_u32(0x800CA75C + category * 24);
        record_address = 0x800C5C5C + first * 160;
        while (count)
        {
            --count;
            w_u8(record_address + 74, 5);
            w_u16(record_address + 72, 0);
            record_address += 160;
        }
        selection = r_u32(actor_address + 0x2CC);
        width = (sint16)r_u16(0x800C5C90 + selection * 160);
        x = r_u16(0x800C5C8C + selection * 160);
        w_u16(0x800C5C8C + selection * 160, x + (uint32)(width / 2));
        selection = r_u32(actor_address + 0x2CC);
        w_u16(0x800C5C90 + selection * 160, 0);
    }
    category = r_u32(actor_address + 0x2C8);
    selection = r_u32(actor_address + 0x2C4);
    selectvr_set_menu_item_states(category, selection);
    return 0;
}

static uint32 selectvr_update_native_menu_input(uint32 actor_address)
{
    uint32 held;
    uint32 previous;
    uint32 timer;
    uint32 direction;
    uint32 selection;
    uint32 next;
    uint32 record_address;
    uint32 category;
    uint32 first;
    uint32 count;
    uint32 pressed;
    uint32 linked;
    uint32 value;
    uint32 x;
    sint32 action;
    sint32 width;

    held = r_u16(0x800B2D60);
    previous = r_u32(actor_address + 0x2E8);
    if ((held & 0xF000) == previous)
    {
        timer = r_u32(actor_address + 0x2E4);
        w_u32(actor_address + 0x2E4, timer - 1);
        if ((sint32)timer > 0)
            held &= 0xFFF;
        else
            w_u32(actor_address + 0x2E4, 1);
    }
    else
    {
        w_u32(actor_address + 0x2E8, held & 0xF000);
        w_u32(actor_address + 0x2E4, 10);
    }
    if (held & 0xF000)
    {
        if (held & 0x8000)
            direction = 1;
        else if (held & 0x4000)
            direction = 2;
        else
            direction = held & 0x2000 ? 3 : 0;
        selection = r_u32(actor_address + 0x2C4);
        next = r_u32(0x800C5C64 + selection * 160 + direction * 4);
        if (next != 0xFFFFFFFF)
        {
            while (r_s32(0x800C5C74 + next * 160) <= 0)
            {
                next = r_u32(0x800C5C64 + next * 160 + direction * 4);
                if (next == 0xFFFFFFFF)
                    return 0;
            }
            w_u32(actor_address + 0x2CC, next);
            w_u32(actor_address + 0x2D8, 3);
            w_u32(actor_address + 0x2D4, 0);
            function_8003483c(0, 63, 31);
            selection = r_u32(actor_address + 0x2C4);
            if (r_s32(0x800C5C94 + selection * 160) >= 0)
                selectvr_close_item_grid();
            return 0;
        }
    }
    pressed = r_u16(0x800B2D62);
    if (pressed & 0x20)
    {
        selection = r_u32(actor_address + 0x2C4);
        action = r_s32(0x800C5C88 + selection * 160);
        if (action > 0)
        {
            category = r_u32(actor_address + 0x2C8);
            w_u32(actor_address + 0x2D4, 2);
            first = r_u32(0x800CA760 + category * 24);
            count = r_u32(0x800CA75C + category * 24);
            record_address = 0x800C5C5C + first * 160;
            while (count)
            {
                --count;
                w_u8(record_address + 74, 5);
                w_u16(record_address + 72, 0);
                record_address += 160;
            }
            selection = r_u32(actor_address + 0x2C4);
            w_u8(0x800C5CA6 + selection * 160, 0);
            selection = r_u32(actor_address + 0x2C4);
            linked = r_u32(0x800C5C9C + selection * 160);
            if (linked)
                w_u8(0x800C5CA6 + linked * 160, 0);
        }
        else if (action < 0)
        {
            if (selectvr_save_native_progress() <= 0)
                return 0xFFFFFFFE;
            selectvr_reset_menu_mode(actor_address);
            return 0;
        }
        else
        {
            value = r_u32(0x800C5C74 + selection * 160);
            function_8003483c(0, 63, value == 0x6555 ? 0xB3 : 0xB1);
            selection = r_u32(actor_address + 0x2C4);
            category = r_u32(0x800C5C80 + selection * 160);
            w_u32(actor_address + 0x2D0, category);
            selectvr_begin_category_transition(actor_address);
            return 0;
        }
    }
    else
    {
        if (!(pressed & 0x40))
            return 0;
        category = r_u32(actor_address + 0x2C8);
        value = r_u32(0x800CA768 + category * 24);
        w_u32(actor_address + 0x2D0, value);
        if ((sint32)value >= 0)
        {
            selectvr_begin_category_transition(actor_address);
            function_8003483c(0, 63, 0xB3);
            return 0xFFFFFFFF;
        }
        category = r_u32(actor_address + 0x2C8);
        w_u32(actor_address + 0x2D4, 2);
        w_u32(actor_address + 0x2C4, 8);
        first = r_u32(0x800CA760 + category * 24);
        count = r_u32(0x800CA75C + category * 24);
        record_address = 0x800C5C5C + first * 160;
        while (count)
        {
            --count;
            w_u8(record_address + 74, 5);
            w_u16(record_address + 72, 0);
            record_address += 160;
        }
        selection = r_u32(actor_address + 0x2CC);
        width = (sint16)r_u16(0x800C5C90 + selection * 160);
        x = r_u16(0x800C5C8C + selection * 160);
        w_u16(0x800C5C8C + selection * 160, x + (uint32)(width / 2));
        selection = r_u32(actor_address + 0x2CC);
        w_u16(0x800C5C90 + selection * 160, 0);
    }
    category = r_u32(actor_address + 0x2C8);
    selection = r_u32(actor_address + 0x2C4);
    selectvr_set_menu_item_states(category, selection);
    return 0;
}

uint32 selectvr_update_card_menu(uint32 actor_address, uint32 input_address)
{
    uint32 arena_address;
    uint32 ordering_address;
    uint32 messages_address;
    uint32 mode;
    uint32 state;
    uint32 request;
    uint32 index;
    uint32 value;
    uint32 info_address;
    uint32 text_address;
    uint32 selected;
    uint32 choice;
    uint32 layout[4];
    uint32 packet_address;
    uint32 packet_tag;
    uint32 ordering_tag;
    sint32 duration;

    FUNCTION_MARKER(0x800D19B8, "selectvr");
    arena_address = r_u32(actor_address + 32);
    mode = r_u32(0x800D4F9C);
    ordering_address = r_u32(arena_address + 4);
    if (!mode)
    {
        messages_address = 0x800CAB94;
        info_address = r_u32(0x800D4FA0);
        text_address = r_u32(info_address + 4);
        w_u32(0x800CAC10, 0x800D4B70);
        w_u32(0x800CAC18, 0x800D4B7C);
        w_u32(0x800CAC0C, text_address);
    }
    else
    {
        messages_address = 0x800CABC4;
        w_u32(0x800CAC0C, 0x800D4B88);
        w_u32(0x800CAC10, 0x800D4B94);
        w_u32(0x800CAC18, 0x800D4BA0);
    }
    state = r_u32(0x800D4FD8);
    switch (state)
    {
    case 0:
        function_8004a8ac();
        info_address = r_u32(actor_address + 0x214);
        w_u32(0x800D4FDC, 0);
        font_set_palette(xport_guest_ref(info_address), 1, 0x19F2, 0);
        info_address = r_u32(actor_address + 0x214);
        font_upload_palette(xport_guest_ref(info_address));
        w_u32(0x800D4FD8, 1);
        w_u32(0x800D4FE0, 0);
        w_u32(0x800D4FD0, 0);
        w_u32(0x800D4FCC, 0);
        w_u32(0x800D4FC8, 0);
        selectvr_set_animated_text(0, 160, 100, 0, 0);
        selectvr_set_animated_panel(160, 103, 96, 12, 0);
        function_8003483c(0, 63, 32);
        break;
    case 1:
        selectvr_set_animated_text(3, 160, 128, 0, -1);
        request = r_u32(0x800D4FAC);
        if (!request)
            break;
        if (request == 0xC1000001)
            selectvr_set_animated_text(2, 160, 140, 0, 2);
        if (request == 0x01000009)
        {
            selectvr_set_animated_text(2, 160, 140, 0, 1);
            selectvr_set_animated_panel(160, 143, 96, 12, 4);
        }
        if (request & 0x04000000)
        {
            selectvr_set_animated_text(2, 160, 140, 0, 4);
            selectvr_set_animated_panel(160, 143, 96, 12, 4);
        }
        if (request & 0x01000000)
        {
            index = r_u8(0x800D4FAC);
            text_address = r_u32(messages_address + index * 4);
            draw_actor_text(actor_address, text_address);
            w_u32(0x800D4FDC, 10);
        }
        if (request & 0x40000000)
        {
            w_u32(0x800D4FD8, 2);
            w_u32(0x800D4FDC, 1);
            break;
        }
        if (request & 0x20000000)
        {
            index = r_u8(0x800D4FAC);
            w_u32(0x800D4FDC, 0);
            if (index != 1)
                break;
            info_address = r_u32(0x800D4FCC);
            duration = info_address ? 4 : -4;
            selectvr_allocate_card_info(0x800D4FCC, 5);
            info_address = r_u32(0x800D4FCC);
            w_u32(0x800D4FE0, info_address);
            selectvr_initialize_card_choices(actor_address, 0x800D4BA8, info_address);
            w_u32(0x800D4FD8, 3);
            selectvr_set_animated_text(0, 160, 24, 4, 0);
            info_address = r_u32(0x800D4FCC);
            selectvr_set_animated_choices(4, 160, 100, duration, info_address);
            selectvr_set_animated_line(5, 160, 26, 160, 26, duration);
            selectvr_set_animated_line(6, 160, 32, 160, 96, duration);
            selectvr_disable_card_object(7);
            selectvr_disable_card_object(8);
            break;
        }
        if (request & 0x10000000)
        {
            selected = ((request >> 20) ^ 1) & 1;
            w_u32(0x800D4FD8, 5);
            selectvr_allocate_card_info(0x800D4FD0, 2);
            index = r_u8(0x800D4FAC);
            info_address = r_u32(0x800D4FD0);
            text_address = r_u32(0x800CABFC + index * 4);
            w_u32(0x800D4FE0, info_address);
            selectvr_initialize_confirmation(actor_address, 0x800CAC50, 2, selected, text_address, info_address);
            index = r_u8(0x800D4FAC);
            text_address = r_u32(0x800CABF4 + index * 4);
            draw_actor_text(actor_address, text_address);
            w_u32(0x800D4FDC, 1);
            break;
        }
        w_u32(0x800D4FD8, (sint32)request < 0 ? 6 : 1);
        w_u32(0x800D4FAC, 0);
        function_8008cfd4(7);
        break;
    case 2:
        if (r_u16(input_address + 2) & 0xF0)
        {
            request = r_u32(0x800D4FAC);
            w_u32(0x800D4FDC, 0);
            w_u32(0x800D4FD8, (sint32)request < 0 ? 6 : 1);
            w_u32(0x800D4FAC, 0);
            function_8008cfd4(7);
            selectvr_set_animated_text(3, 160, 128, 0, -1);
            selectvr_set_animated_text(2, 160, 128, 0, -1);
        }
        else
            function_8004396c(actor_address, ordering_address);
        break;
    case 3:
        if (r_u32(0x800CAC08) & 0x80)
        {
            info_address = r_u32(0x800D4FCC);
            selectvr_initialize_card_choices(actor_address, 0x800D4BA8, info_address);
            value = r_u32(0x800CAC08);
            w_u32(0x800CAC08, value & 0xFFFFFF7F);
        }
        layout[0] = 160;
        layout[1] = 200;
        layout[2] = 18;
        layout[3] = 0x66748956;
        arena_address = r_u32(actor_address + 32);
        draw_small_text(arena_address, xport_host_ref(layout), xport_guest_ref(0x800D4BC4));
        info_address = r_u32(0x800D4FCC);
        if (selectvr_update_choice_input(input_address, &choice, info_address))
        {
            diagnostic_print(0x800D4BD8, (sint32)choice);
            info_address = r_u32(0x800D4FCC);
            w_u32(0x800D4FAC, 0);
            w_u32(0x800D4FD8, 1);
            w_u32(0x800D4FDC, 0);
            w_u16(info_address + 20, 0);
            w_u32(0x800D4FB0, choice);
        }
        break;
    case 5:
        info_address = r_u32(0x800D4FD0);
        if (selectvr_update_choice_input(input_address, &choice, info_address))
        {
            diagnostic_print(0x800D4BD8, (sint32)choice);
            info_address = r_u32(0x800D4FD0);
            w_u16(info_address + 20, 0);
            if (choice == 0xFFFFFFFF)
                selectvr_disable_card_object(8);
            w_u32(0x800D4FAC, 0);
            w_u32(0x800D4FB0, choice);
            function_8008cfd4(7);
            w_u32(0x800D4FD8, 1);
            w_u32(0x800D4FDC, 0);
        }
        else
        {
            arena_address = r_u32(actor_address + 32);
            info_address = r_u32(0x800D4FE0);
            selectvr_draw_choice_list(arena_address, info_address);
            if (r_u32(0x800D4FC8))
                selectvr_set_animated_line(8, 160, 110, 160, 122, 0);
        }
        break;
    case 6:
        if (function_8008e0ac(7) == 0)
        {
            diagnostic_print(0x800D4BE0);
            selectvr_close_card_info(r_u32(0x800D4FC8));
            selectvr_close_card_info(r_u32(0x800D4FCC));
            selectvr_close_card_info(r_u32(0x800D4FD0));
            selectvr_free_card_objects();
            free_heap_block(2, r_u32(0x800D4FA4));
            value = r_u32(0x800D4FA8);
            w_u16(0x800B7522, value);
            diagnostic_print(0x800D4BF0, (sint32)(sint16)value);
            mode = r_u32(0x800D4F9C);
            return mode == 2 ? 2 : 1;
        }
        break;
    default:
        break;
    }
    value = r_u32(0x800D4FDC);
    if ((sint32)value >= 2)
        w_u32(0x800D4FDC, value - 1);
    else if ((sint32)value > 0)
    {
        (void)r_u32(0x800D4FE0);
        selectvr_draw_actor_sprite(actor_address, ordering_address);
    }
    arena_address = r_u32(actor_address + 32);
    packet_address = r_u32(arena_address);
    w_u32(arena_address, packet_address + 8);
    w_u32(packet_address + 4, 0xE100023F);
    w_u8(packet_address + 3, 1);
    packet_tag = r_u32(packet_address);
    ordering_tag = r_u32(ordering_address);
    w_u32(packet_address, (packet_tag & 0xFF000000) | (ordering_tag & 0xFFFFFF));
    ordering_tag = r_u32(ordering_address);
    info_address = r_u32(0x800D4FC8);
    w_u32(ordering_address, (ordering_tag & 0xFF000000) | (packet_address & 0xFFFFFF));
    if (info_address)
        selectvr_draw_card_file_list(actor_address, ordering_address, info_address);
    arena_address = r_u32(actor_address + 32);
    selectvr_update_card_objects(arena_address);
    return 0;
}

uint32 selectvr_draw_card_file_list(uint32 actor_address, uint32 ordering_address, uint32 info_address)
{
    uint32 count;
    uint32 arena_address;
    uint32 packet_address;
    uint32 head_address;
    uint32 packet_tag;
    uint32 head_tag;
    uint32 frame;
    uint32 texture_page;
    uint32 index;
    uint32 row_height;
    uint32 height;
    uint32 width;
    uint32 half_width;
    uint32 x;
    uint32 y;
    uint32 right;
    uint32 bottom;
    uint32 sprite_u;
    uint32 sprite_v;
    uint32 entry_address;
    uint32 entry_value;
    uint32 descriptor_address;
    uint32 blocks;
    uint32 suffix_address;
    uint32 slot;
    uint32 choices_address;
    uint32 directory_address;
    uint32 layout[4];
    uint32 value;
    sint32 scroll;
    sint32 row;
    sint32 rows;
    sint32 timer;
    sint32 edge;
    sint32 ticks;
    char time_text[6];
    char new_text[32];
    char free_text[32];

    FUNCTION_MARKER(0x800D09FC, "selectvr");
    count = r_u8(info_address + 8);
    arena_address = r_u32(actor_address + 32);
    if (!count)
        return 0;
    scroll = r_s16(info_address + 6);
    rows = (sint32)count - scroll;
    if (rows >= 7)
        rows = 6;
    sprite_u = 0;
    sprite_v = 274;
    y = 80;
    timer = r_s16(info_address + 22);
    if (timer > 0)
    {
        value = (uint32)timer - 1;
        w_u16(info_address + 22, value);
        timer = (sint16)value;
        if (timer >= 5)
            return 4;
        width = 52 * (uint32)(4 - timer);
    }
    else
        width = 210;
    timer = r_s16(info_address + 24);
    if (timer > 0)
    {
        value = (uint32)timer - 1;
        w_u16(info_address + 24, value);
        row_height = 4 * (uint32)(sint16)value;
    }
    else
        row_height = timer ? 16 : 0;
    half_width = width >> 1;
    row = scroll;
    for (index = 0; (sint32)index < rows; ++index, ++row)
    {
        packet_address = r_u32(arena_address);
        w_u32(arena_address, packet_address + 16);
        w_u16(packet_address + 10, 200);
        w_u16(packet_address + 12, 210);
        w_u8(packet_address + 3, 3);
        w_u32(packet_address + 4, 0);
        w_u16(packet_address + 8, 0);
        w_u16(packet_address + 14, 16);
        w_u8(packet_address + 7, 0x60);
        head_address = r_u32(arena_address + 4);
        packet_tag = r_u32(packet_address);
        head_tag = r_u32(head_address);
        w_u32(packet_address, (packet_tag & 0xFF000000) | (head_tag & 0xFFFFFF));
        head_address = r_u32(arena_address + 4);
        head_tag = r_u32(head_address);
        frame = r_u32(0x800AE0A0);
        w_u32(head_address, (head_tag & 0xFF000000) | (packet_address & 0xFFFFFF));
        texture_page = frame ? 0x125 : 0x120;
        packet_address = r_u32(arena_address);
        w_u32(arena_address, packet_address + 40);
        w_u32(packet_address + 4, 0x80808080);
        value = (uint32)r_s16(info_address + 4);
        height = (sint32)value == row ? 16 : row_height;
        x = 160 - half_width;
        right = width + 160 - half_width;
        bottom = y + height;
        w_u16(packet_address + 10, y);
        w_u16(packet_address + 8, x);
        w_u16(packet_address + 24, x);
        w_u16(packet_address + 26, bottom);
        w_u16(packet_address + 34, bottom);
        w_u16(packet_address + 18, y);
        w_u8(packet_address + 12, 0);
        w_u8(packet_address + 20, 210);
        w_u8(packet_address + 28, 0);
        w_u8(packet_address + 36, 210);
        w_u16(packet_address + 22, texture_page);
        w_u8(packet_address + 13, 200);
        w_u8(packet_address + 21, 200);
        w_u16(packet_address + 16, right);
        w_u16(packet_address + 32, right);
        w_u8(packet_address + 29, 216);
        w_u8(packet_address + 37, 216);
        w_u8(packet_address + 3, 9);
        w_u8(packet_address + 7, 0x2E);
        head_address = r_u32(arena_address + 4);
        packet_tag = r_u32(packet_address);
        head_tag = r_u32(head_address);
        w_u32(packet_address, (packet_tag & 0xFF000000) | (head_tag & 0xFFFFFF));
        head_address = r_u32(arena_address + 4);
        head_tag = r_u32(head_address);
        w_u32(head_address, (head_tag & 0xFF000000) | (packet_address & 0xFFFFFF));
        if (row == r_s16(info_address + 4) && r_s16(info_address + 20))
        {
            value = (uint32)r_s16(info_address + 18);
            selectvr_set_animated_panel(160, y + 9, value, 16, 2);
        }
        layout[3] = 0x66748956;
        layout[2] = 0;
        entry_address = info_address + (uint32)row * 40;
        entry_value = r_u32(entry_address + 72);
        y += height;
        if (entry_value < 16)
        {
            layout[0] = 180;
            layout[1] = 203;
            draw_text(arena_address, layout, xport_guest_ref(0x800D4AC4));
            layout[0] = 180;
            layout[1] = 210;
            time_text[0] = (char)r_u8(entry_address + 41);
            value = r_u8(entry_address + 42);
            time_text[2] = ':';
            time_text[1] = (char)value;
            time_text[3] = (char)r_u8(entry_address + 43);
            value = r_u8(entry_address + 44);
            time_text[5] = 0;
            time_text[4] = (char)value;
            draw_text(arena_address, layout, xport_host_ref(time_text));
        }
        else
        {
            layout[0] = half_width;
            layout[1] = 208;
            layout[2] = 2;
            descriptor_address = r_u32(0x800D4FA0);
            blocks = r_u8(descriptor_address + 3);
            suffix_address = blocks < 2 ? 0x800D4AF0 : 0x800D4AEC;
            format_string(new_text, (const char *)psx_addr(0x800D4ACC, 29), (sint32)blocks, (const char *)psx_addr(suffix_address, 2));
            draw_small_text(arena_address, xport_host_ref(layout), xport_host_ref(new_text));
        }
        if (index == 4)
        {
            sprite_u = 128;
            sprite_v = 274;
        }
        packet_address = r_u32(arena_address);
        w_u32(arena_address, packet_address + 20);
        initialize_sprite(packet_address);
        w_u8(packet_address + 12, sprite_u);
        w_u16(packet_address + 16, 128);
        w_u16(packet_address + 18, 14);
        w_u16(packet_address + 8, 0);
        w_u8(packet_address + 13, sprite_v);
        w_u16(packet_address + 10, 202);
        packet_tag = r_u32(packet_address);
        head_tag = r_u32(ordering_address);
        w_u32(packet_address, (packet_tag & 0xFF000000) | (head_tag & 0xFFFFFF));
        head_tag = r_u32(ordering_address);
        w_u32(ordering_address, (head_tag & 0xFF000000) | (packet_address & 0xFFFFFF));
        packet_address = r_u32(arena_address);
        w_u32(arena_address, packet_address + 8);
        w_u8(packet_address + 3, 1);
        w_u32(packet_address + 4, 0xE100023F);
        head_address = r_u32(arena_address + 4);
        packet_tag = r_u32(packet_address);
        head_tag = r_u32(head_address);
        w_u32(packet_address, (packet_tag & 0xFF000000) | (head_tag & 0xFFFFFF));
        head_address = r_u32(arena_address + 4);
        head_tag = r_u32(head_address);
        sprite_v += 14;
        w_u32(head_address, (head_tag & 0xFF000000) | (packet_address & 0xFFFFFF));
    }
    edge = -((sint32)width + 10) / 2;
    for (index = 0; index < 2; ++index)
    {
        x = (uint32)(edge + 160);
        packet_address = r_u32(arena_address);
        w_u32(arena_address, packet_address + 16);
        w_u16(packet_address + 12, x);
        w_u16(packet_address + 8, x);
        w_u16(packet_address + 10, 78);
        w_u16(packet_address + 14, y + 4);
        w_u32(packet_address + 4, 0x00748956);
        w_u8(packet_address + 3, 3);
        w_u8(packet_address + 7, 0x42);
        head_address = r_u32(arena_address + 4);
        packet_tag = r_u32(packet_address);
        head_tag = r_u32(head_address);
        w_u32(packet_address, (packet_tag & 0xFF000000) | (head_tag & 0xFFFFFF));
        head_address = r_u32(arena_address + 4);
        edge += 10 + (sint32)width;
        head_tag = r_u32(head_address);
        w_u32(head_address, (head_tag & 0xFF000000) | (packet_address & 0xFFFFFF));
    }
    timer = r_s16(info_address + 24);
    if (timer >= 0)
        return (uint32)timer;
    slot = r_u32(0x800CAC04);
    choices_address = r_u32(0x800D4FCC);
    directory_address = r_u32(0x800D4FC0 + slot * 4);
    count = r_u8(choices_address + 8);
    blocks = r_u8(directory_address + 3);
    layout[0] = count == 1 ? 160 : slot ? 224 : 96;
    layout[1] = 68;
    layout[2] = 2;
    layout[3] = 0x66748956;
    suffix_address = blocks < 2 ? 0x800D4AF0 : 0x800D4AEC;
    format_string(free_text, (const char *)psx_addr(0x800D4AF4, 17), (sint32)blocks, (const char *)psx_addr(suffix_address, 2));
    draw_small_text(arena_address, xport_host_ref(layout), xport_host_ref(free_text));
    ticks = r_s32(0x800ADA50);
    if (ticks % 32 < 11)
        return 1;
    if (scroll > 0)
        draw_fixed_textured_quad(r_u32(actor_address + 32), 0x800CAC20);
    count = r_u8(info_address + 8);
    if (scroll + 6 < (sint32)count)
        return draw_fixed_textured_quad(r_u32(actor_address + 32), 0x800CAC30);
    return 0;
}

uint32 selectvr_draw_choice_list(uint32 output_address, uint32 descriptor_address)
{
    uint32 layout[4];
    uint32 text_address;
    uint32 columns;
    uint32 count;
    uint32 index;
    uint32 text_offset;
    sint32 x;
    sint32 y;
    sint32 spacing;
    sint32 selected;
    sint32 highlight;
    sint32 width;

    FUNCTION_MARKER(0x800D156C, "selectvr");
    layout[2] = 18;
    highlight = r_s16(descriptor_address + 20);
    layout[3] = highlight ? 0x66748956 : 0x663D482E;
    layout[0] = (uint32)r_s16(descriptor_address);
    layout[1] = (uint32)r_s16(descriptor_address + 2);
    text_address = r_u32(descriptor_address + 32);
    draw_small_text(output_address, xport_host_ref(layout), xport_guest_ref(text_address));
    columns = r_u8(descriptor_address + 36);
    if (columns == 1)
        x = r_s16(descriptor_address);
    else
    {
        spacing = (sint16)r_u16(descriptor_address + 16);
        x = r_s16(descriptor_address) - spacing / 2;
    }
    y = r_s16(descriptor_address + 2);
    count = r_u8(descriptor_address + 8);
    if (!count)
        return (uint32)y;
    y += 12;
    index = 0;
    text_offset = 40;
    do
    {
        layout[0] = (uint32)x;
        layout[1] = (uint32)y;
        selected = r_s16(descriptor_address + 4);
        if ((sint32)index == selected)
        {
            layout[3] = 0x66748956;
            highlight = r_s16(descriptor_address + 20);
            if (highlight)
            {
                width = r_s16(descriptor_address + 18);
                selectvr_set_animated_panel(layout[0], (uint32)(y + 4), (uint32)width, 12, 2);
            }
        }
        else
            layout[3] = 0x663D482E;
        draw_small_text(output_address, xport_host_ref(layout), xport_guest_ref(descriptor_address + text_offset));
        spacing = (sint16)r_u16(descriptor_address + 16);
        columns = r_u8(descriptor_address + 36);
        x += spacing;
        if ((sint32)index == (sint32)columns - 1)
        {
            count = r_u8(descriptor_address + 8);
            if ((sint32)columns == (sint32)count - 1)
                x = r_s16(descriptor_address);
            else
                x = r_s16(descriptor_address) - spacing / 2;
            y += 12;
        }
        count = r_u8(descriptor_address + 8);
        ++index;
        text_offset += 40;
    } while (index < count);
    return 0;
}

uint32 selectvr_disable_card_object(uint32 index)
{
    uint32 control_address;

    FUNCTION_MARKER(0x800D0654, "selectvr");
    control_address = r_u32(0x800D4FD4) + index * 16;
    w_u32(control_address, 0);
    return control_address;
}

uint32 selectvr_free_card_objects(void)
{
    uint32 objects_address;

    FUNCTION_MARKER(0x800D02C0, "selectvr");
    objects_address = r_u32(0x800D4FD4);
    return free_heap_block(2, objects_address);
}

uint32 selectvr_destroy_actors_for_arrays(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result)
{
    uint32 entry_address;
    uint32 index;
    uint32 resource_address;
    uint32 result;

    FUNCTION_MARKER(0x800CB6AC, "selectvr");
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
