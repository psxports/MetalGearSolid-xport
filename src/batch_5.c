#include "batch.h"
#include "psx.h"
#include <stdlib.h>

uint32 coalesce_heap_free_records(uint32 heap_address)
{
    uint32 source_record = heap_address + 16;
    uint32 destination_record = source_record;
    uint32 in_free_run = 0;
    uint32 owner;
    uint32 address;
    uint32 limit;
    uint32 count;
    sint32 remaining;

    FUNCTION_MARKER(0x80015C60, "SLUS_005.94");
    remaining = r_s32(heap_address + 12);
    while (remaining > 0)
    {
        owner = r_u32(source_record + 4);
        if (owner && owner != 1)
        {
            address = r_u32(source_record);
            owner = r_u32(source_record + 4);
            w_u32(destination_record, address);
            w_u32(destination_record + 4, owner);
            destination_record += 8;
            in_free_run = 0;
        }
        else if (!in_free_run)
        {
            address = r_u32(source_record);
            in_free_run = 1;
            w_u32(destination_record + 4, 0);
            w_u32(destination_record, address);
            destination_record += 8;
        }
        --remaining;
        source_record += 8;
    }
    limit = r_u32(heap_address + 8);
    w_u32(destination_record + 4, 2);
    count = (uint32)((sint32)(destination_record - heap_address - 16) >> 3);
    w_u32(destination_record, limit);
    w_u32(heap_address + 12, count);
    return count;
}

uint32 compact_heap_blocks(uint32 heap_address)
{
    uint32 destination_record = heap_address + 16;
    uint32 source_record = destination_record;
    uint32 destination_address;
    uint32 source_address;
    uint32 next_address;
    uint32 owner;
    uint32 bytes;
    uint32 limit;
    uint32 count;
    sint32 remaining;

    FUNCTION_MARKER(0x80015D00, "SLUS_005.94");
    remaining = r_s32(heap_address + 12);
    destination_address = r_u32(heap_address + 4);
    while (remaining > 0)
    {
        owner = r_u32(source_record + 4);
        if (owner && owner != 1)
        {
            source_address = r_u32(source_record);
            next_address = r_u32(source_record + 8);
            bytes = next_address - source_address;
            if (source_address != destination_address)
            {
                w_u32(destination_record, destination_address);
                w_u32(destination_record + 4, owner);
                w_u32(owner, destination_address);
                copy_guest_memory_forward(source_address, destination_address, bytes);
            }
            destination_address += bytes;
            destination_record += 8;
        }
        --remaining;
        source_record += 8;
    }
    if (destination_address != r_u32(heap_address + 8))
    {
        w_u32(destination_record, destination_address);
        w_u32(destination_record + 4, 0);
        destination_record += 8;
    }
    limit = r_u32(heap_address + 8);
    w_u32(destination_record + 4, 2);
    count = (uint32)((sint32)(destination_record - heap_address - 16) >> 3);
    w_u32(destination_record, limit);
    w_u32(heap_address + 12, count);
    return count;
}

uint32 process_heap_deferred_work(uint32 heap_index)
{
    uint32 heap_address;
    uint32 flags;
    uint32 value;

    FUNCTION_MARKER(0x80015F04, "SLUS_005.94");
    if (heap_index >= 3)
        report_assertion(0x800100E8, 379);
    heap_address = 0x800AFA70 + heap_index * 0x1010;
    flags = r_u32(heap_address);
    if (flags & 6)
    {
        if ((flags & 4) && (flags & 1))
        {
            compact_heap_blocks(heap_address);
            value = r_u32(heap_address) & 0xFFFFFFF9;
            w_u32(heap_address, value);
        }
        if (flags & 2)
        {
            coalesce_heap_free_records(heap_address);
            value = r_u32(heap_address) & 0xFFFFFFFD;
            w_u32(heap_address, value);
        }
    }
    value = r_u32(heap_address) & 0xFFFFFFF9;
    w_u32(heap_address, value);
    return value;
}

void submit_graphics_frame(uint32 frame)
{
    uint32 counter;
    uint32 ordering_address;

    FUNCTION_MARKER(0x800184EC, "SLUS_005.94");
    counter = r_u16(0x800AE104);
    w_u16(0x800B4548, counter);
    counter = (uint32)GetRCnt(0xF2000001);
    ordering_address = 0x800B3FEC + (frame << 6);
    w_u16(0x800AE104, counter);
    DrawOTag((uint32 *)psx_addr(ordering_address, 4));
}

uint32 copy_guest_memory_forward(uint32 source_address, uint32 destination_address, uint32 bytes)
{
    uint32 alignment;
    uint32 result;
    uint32 remaining;
    uint32 groups;
    uint32 second;
    uint32 third;
    uint32 fourth;

    FUNCTION_MARKER(0x8001669C, "SLUS_005.94");
    alignment = source_address & 3;
    result = destination_address & 3;
    if (alignment != result)
    {
        remaining = bytes;
        while ((sint32)remaining > 0)
        {
            result = r_u8(source_address);
            if (xport_memory_error() != XPORT_MEMORY_ERROR_NONE)
                abort();
            ++source_address;
            --remaining;
            if (!w_u8(destination_address, result))
                abort();
            ++destination_address;
        }
        return result;
    }
    remaining = bytes - alignment;
    while (alignment)
    {
        result = r_u8(source_address);
        if (xport_memory_error() != XPORT_MEMORY_ERROR_NONE)
            abort();
        ++source_address;
        --alignment;
        if (!w_u8(destination_address, result))
            abort();
        ++destination_address;
    }
    groups = remaining >> 4;
    while (groups)
    {
        if ((source_address | destination_address) & 3)
            abort();
        result = r_u32(source_address);
        if (xport_memory_error() != XPORT_MEMORY_ERROR_NONE)
            abort();
        second = r_u32(source_address + 4);
        if (xport_memory_error() != XPORT_MEMORY_ERROR_NONE)
            abort();
        third = r_u32(source_address + 8);
        if (xport_memory_error() != XPORT_MEMORY_ERROR_NONE)
            abort();
        fourth = r_u32(source_address + 12);
        if (xport_memory_error() != XPORT_MEMORY_ERROR_NONE)
            abort();
        if (!w_u32(destination_address, result) ||
            !w_u32(destination_address + 4, second) ||
            !w_u32(destination_address + 8, third) ||
            !w_u32(destination_address + 12, fourth))
            abort();
        source_address += 16;
        --groups;
        destination_address += 16;
    }
    remaining &= 15;
    while (remaining)
    {
        result = r_u8(source_address);
        if (xport_memory_error() != XPORT_MEMORY_ERROR_NONE)
            abort();
        ++source_address;
        --remaining;
        if (!w_u8(destination_address, result))
            abort();
        ++destination_address;
    }
    return result;
}

uint32 initialize_graphics_channel(uint32 channel_address, uint32 ordering_address, uint32 rank, uint32 queue_address, uint32 limit, sint32 slot_index, uint32 page_mode)
{
    uint32 bytes;

    FUNCTION_MARKER(0x80018040, "SLUS_005.94");
    bytes = ((1U << (rank & 31)) + 1) << 2;
    w_u32(channel_address, ordering_address);
    w_u32(channel_address + 4, ordering_address + bytes);
    w_u16(channel_address + 0x56, 0);
    w_u32(channel_address + 0x58, queue_address);
    w_u16(channel_address + 8, rank);
    w_u16(channel_address + 14, 0);
    w_u16(channel_address + 0x54, limit);
    w_u16(channel_address + 0x52, limit);
    w_u16(channel_address + 10, slot_index);
    w_u16(channel_address + 12, page_mode);
    return bytes;
}

uint32 initialize_draw_environment(XportMemoryRef environment, sint32 x, sint32 y, sint32 width, sint32 height)
{
    uint32 address;
    uint8 *data;

    FUNCTION_MARKER(0x80018B5C, "SLUS_005.94");
    if (environment.kind == XPORT_MEMORY_REF_GUEST)
    {
        address = environment.guest_address;
        w_u16(address, x);
        w_u16(address + 2, y);
        w_u16(address + 4, width);
        w_u16(address + 8, x);
        w_u16(address + 10, y);
        w_u8(address + 22, 1);
        w_u8(address + 23, 0);
        w_u16(address + 12, 0);
        w_u16(address + 14, 0);
        w_u16(address + 16, 0);
        w_u16(address + 18, 0);
        w_u8(address + 25, 0);
        w_u8(address + 26, 0);
        w_u8(address + 27, 0);
        w_u16(address + 20, 0);
        w_u8(address + 24, 0);
        w_u16(address + 6, height);
    }
    else
    {
        data = (uint8 *)environment.host_pointer;
        xport_store_le16(data, x);
        xport_store_le16(data + 2, y);
        xport_store_le16(data + 4, width);
        xport_store_le16(data + 8, x);
        xport_store_le16(data + 10, y);
        xport_store_u8(data + 22, 1);
        xport_store_u8(data + 23, 0);
        xport_store_le16(data + 12, 0);
        xport_store_le16(data + 14, 0);
        xport_store_le16(data + 16, 0);
        xport_store_le16(data + 18, 0);
        xport_store_u8(data + 25, 0);
        xport_store_u8(data + 26, 0);
        xport_store_u8(data + 27, 0);
        xport_store_le16(data + 20, 0);
        xport_store_u8(data + 24, 0);
        xport_store_le16(data + 6, height);
    }
    return 1;
}

uint32 register_ui_actor(void)
{
    uint32 list_address;

    FUNCTION_MARKER(0x8003AD00, "SLUS_005.94");
    list_address = initialize_actor(1, 0x800BFAD0, 0);
    actor_set_named(0x800BFAD0, 0, 0, 0x8001111C);
    return list_address;
}

uint32 clear_ui_text_slots(void)
{
    uint32 offset;

    FUNCTION_MARKER(0x8004BE54, "SLUS_005.94");
    for (offset = 0; offset < 64; offset += 8)
    {
        w_u32(0x800C0228 + offset, 0);
        w_u32(0x800C0268 + offset, 0);
    }
    return 0;
}

uint32 reset_ui_font_state(void)
{
    FUNCTION_MARKER(0x80047084, "SLUS_005.94");
    w_u32(0x800AE2A4, 0x800B46D0);
    w_u8(0x800AE2A0, 0);
    w_u16(0x800AE2A2, 0xFFFF);
    return 0xFFFFFFFF;
}

uint32 activate_ui_actor(void)
{
    FUNCTION_MARKER(0x8003AC1C, "SLUS_005.94");
    actor_set_named(0x800BFAD0, 0x8003A94C, 0x8003AA98, 0x8001111C);
    initialize_ui_actor(0x800BFAD0);
    return clear_ui_text_slots();
}

uint32 initialize_ui_component_4(uint32 actor_address)
{
    uint32 flags;

    FUNCTION_MARKER(0x80044C30, "SLUS_005.94");
    flags = r_u8(actor_address + 0x28);
    w_u32(actor_address + 0x3C, 0x800446C4);
    flags |= 16;
    w_u8(actor_address + 0x28, flags);
    return flags;
}

uint32 initialize_ui_component_0(uint32 actor_address)
{
    uint32 flags;
    uint32 value;

    FUNCTION_MARKER(0x80041C5C, "SLUS_005.94");
    flags = r_u8(actor_address + 0x28);
    w_u32(actor_address + 0x2C, 0x800419A0);
    w_u8(actor_address + 0x28, flags | 1);
    value = r_u16(0x800B752E);
    w_u16(actor_address + 0x20E, 10);
    w_u16(actor_address + 0x206, 16);
    w_u16(actor_address + 0x208, 0xFFD0);
    w_u8(actor_address + 0x204, 0);
    w_u8(actor_address + 0x205, 0);
    w_u32(0x800AE270, 0xFFFFFFD0);
    w_u16(actor_address + 0x20A, value);
    return 0xFFFFFFD0;
}

uint32 initialize_ui_actor(uint32 actor_address)
{
    DRAWENV environment;
    DR_ENV *packet;
    uint32 table_address;
    uint32 callback_address;

    FUNCTION_MARKER(0x8003AB04, "SLUS_005.94");
    w_u32(actor_address + 0x20, 0x800A0A24);
    w_u8(actor_address + 0x2A, 0);
    w_u8(actor_address + 0x29, 0);
    w_u8(actor_address + 0x28, 0);
    w_u32(0x800A0A30, 0x800BBAD0);
    w_u32(0x800A0A34, 0x800BDAD0);
    initialize_draw_environment(xport_host_ref(&environment), 0, 0, 320, 224);
    environment.isbg = 0;
    environment.tpage = 31;
    packet = (DR_ENV *)psx_addr(actor_address + 0x4C, sizeof(DR_ENV));
    if (!packet)
        abort();
    SetDrawEnv(packet, &environment);
    initialize_draw_environment(xport_host_ref(&environment), 320, 0, 320, 224);
    environment.isbg = 0;
    environment.tpage = 31;
    packet = (DR_ENV *)psx_addr(actor_address + 0x8C, sizeof(DR_ENV));
    if (!packet)
        abort();
    SetDrawEnv(packet, &environment);
    load_sprite_resource_table(0x800ADBF8);
    table_address = 0x800A09E4;
    if (r_u32(table_address))
    {
        do
        {
            callback_address = r_u32(table_address);
            table_address += 4;
            psx_dispatch_guest_call(callback_address, 1, actor_address, 0, 0);
        }
        while (r_u32(table_address));
    }
    return reset_ui_font_state();
}

uint32 initialize_ui_sprite_records(void)
{
    uint32 row;
    uint32 column;
    uint32 index = 0;
    uint32 address = 0x800BFEB8;
    uint32 palette_x;
    uint32 palette_y;

    FUNCTION_MARKER(0x8003F0AC, "SLUS_005.94");
    for (row = 0; row < 3; ++row)
    {
        for (column = 0; column < 3; ++column)
        {
            w_u8(address, 64 + column * 64);
            w_u8(address + 1, 384 + row * 24);
            palette_y = (index + 4) % 8 + 480;
            palette_x = ((index + 4) / 8) * 16 + 960;
            w_u16(address + 2, (palette_y << 6) | ((palette_x >> 4) & 63));
            w_u16(address + 14, 24);
            w_u16(address + 12, 16);
            w_u16(address + 8, (index % 3) * 16 + 976);
            w_u16(address + 10, (index / 3) * 24 + 384);
            w_u16(address + 16, palette_x);
            w_u16(address + 18, palette_y);
            w_u16(address + 20, 16);
            w_u16(address + 22, 1);
            w_u32(address + 4, 0);
            ++index;
            address += 24;
        }
    }
    w_u32(0x800AE258, 0);
    w_u32(0x800AE25C, 0);
    address = 0x800BFF98;
    for (index = 0; index < 4; ++index)
    {
        w_u8(address, 0);
        w_u8(address + 1, 384 + index * 24);
        palette_y = index % 8 + 480;
        palette_x = (index / 8) * 16 + 960;
        w_u16(address + 2, (palette_y << 6) | ((palette_x >> 4) & 63));
        w_u16(address + 8, 960);
        w_u16(address + 10, 384 + index * 24);
        w_u16(address + 12, 16);
        w_u16(address + 14, 24);
        w_u16(address + 16, palette_x);
        w_u16(address + 18, palette_y);
        w_u16(address + 20, 16);
        w_u16(address + 22, 1);
        w_u32(address + 4, 0);
        address += 24;
    }
    return 0;
}

uint32 initialize_ui_selector(uint32 selector_address, uint32 index, uint32 callback_address)
{
    uint32 table_address;

    FUNCTION_MARKER(0x8003FAF8, "SLUS_005.94");
    table_address = 0x800A0C9C + index * 28;
    w_u32(selector_address + 8, table_address);
    w_u32(table_address + 24, callback_address);
    return table_address;
}

uint32 prepare_ui_radar_environment(uint32 actor_address, uint32 frame)
{
    DRAWENV environment;
    DR_ENV *packet;
    uint32 first;
    uint32 second;
    uint32 packet_address;
    sint32 x;
    sint32 y;

    FUNCTION_MARKER(0x8003D130, "SLUS_005.94");
    x = r_s16(actor_address + 0x1D4);
    y = r_s16(actor_address + 0x1D6);
    x += frame ? 555 : 235;
    y += 16;
    initialize_draw_environment(xport_host_ref(&environment), x, y, 69, 52);
    environment.ofs[0] = (sint16)(r_u16(actor_address + 0x1D4) + (frame ? 589 : 269));
    environment.ofs[1] = (sint16)(r_u16(actor_address + 0x1D6) + 42);
    first = xport_load_le32((const uint8 *)&environment);
    second = xport_load_le32((const uint8 *)&environment + 4);
    w_u32(actor_address + 0x14C, first);
    w_u32(actor_address + 0x150, second);
    environment.isbg = 0;
    packet_address = actor_address + 0xCC + (frame << 6);
    packet = (DR_ENV *)psx_addr(packet_address, sizeof(DR_ENV));
    if (!packet)
        abort();
    SetDrawEnv(packet, &environment);
    return r_u8(packet_address + 3);
}

uint32 initialize_ui_component_3(uint32 actor_address)
{
    uint32 flags;
    uint32 frame;
    uint32 offset;
    uint32 source;
    uint32 destination;
    uint32 first;
    uint32 second;
    uint32 third;
    uint32 fourth;

    FUNCTION_MARKER(0x8003D7D4, "SLUS_005.94");
    flags = r_u8(actor_address + 0x28);
    w_u32(actor_address + 0x38, 0x8003D6AC);
    w_u8(actor_address + 0x1D8, 1);
    w_u16(actor_address + 0x1D4, 0);
    w_u16(actor_address + 0x1D6, 0);
    w_u8(actor_address + 0x28, flags | 8);
    prepare_ui_radar_environment(actor_address, 0);
    prepare_ui_radar_environment(actor_address, 1);
    for (frame = 0; frame < 2; ++frame)
    {
        source = actor_address + 0x4C + (frame << 6);
        destination = actor_address + 0x154 + (frame << 6);
        for (offset = 0; offset < 64; offset += 16)
        {
            first = r_u32(source + offset);
            second = r_u32(source + offset + 4);
            third = r_u32(source + offset + 8);
            fourth = r_u32(source + offset + 12);
            w_u32(destination + offset, first);
            w_u32(destination + offset + 4, second);
            w_u32(destination + offset + 8, third);
            w_u32(destination + offset + 12, fourth);
        }
    }
    initialize_ui_radar_resources();
    w_u32(0x800ADC0C, 0);
    return set_ui_radar_scale(4096);
}

uint32 initialize_ui_component_2(uint32 actor_address)
{
    uint32 flags;

    FUNCTION_MARKER(0x8003F000, "SLUS_005.94");
    w_u32(actor_address + 0x34, 0x8003ED5C);
    w_u16(actor_address + 0x1DC, 0xFFFF);
    w_u16(actor_address + 0x1E2, 1);
    flags = r_u8(actor_address + 0x28);
    w_u8(actor_address + 0x1EC, 0);
    w_u16(actor_address + 0x1E0, 0);
    w_u8(actor_address + 0x1ED, 0xFF);
    w_u8(actor_address + 0x28, flags | 4);
    w_u32(0x800AE250, 0);
    initialize_ui_selector(actor_address + 0x1DC, 0, 0x8003DC54);
    initialize_ui_selection_0_records();
    refresh_ui_selection_0(actor_address);
    return initialize_ui_selection_0_indicator();
}

uint32 initialize_ui_component_1(uint32 actor_address)
{
    uint32 flags;

    FUNCTION_MARKER(0x8004107C, "SLUS_005.94");
    w_u32(actor_address + 0x30, 0x80040DD4);
    w_u16(actor_address + 0x1F0, 0xFFFF);
    w_u16(actor_address + 0x1F6, 1);
    flags = r_u8(actor_address + 0x28);
    w_u8(actor_address + 0x200, 0);
    w_u16(actor_address + 0x202, 0);
    w_u16(actor_address + 0x1F4, 0);
    w_u8(actor_address + 0x201, 0xFF);
    w_u8(actor_address + 0x28, flags | 2);
    w_u32(0x800AE268, 0);
    initialize_ui_selector(actor_address + 0x1F0, 1, 0x80040524);
    initialize_ui_selection_1_records();
    return refresh_ui_selection_1(actor_address);
}

uint32 initialize_ui_textures(void)
{
    PSX_RECT image_rectangle;
    PSX_RECT palette_rectangle;
    uint32 rectangle_word;
    uint32 resource_address;
    uint32 pixels_address;
    uint32 *pixels;
    size_t bytes;

    FUNCTION_MARKER(0x80044D9C, "SLUS_005.94");
    rectangle_word = r_u32(0x800ADDCC);
    image_rectangle.x = (sint16)rectangle_word;
    image_rectangle.y = (sint16)(rectangle_word >> 16);
    rectangle_word = r_u32(0x800ADDD0);
    image_rectangle.w = (sint16)rectangle_word;
    image_rectangle.h = (sint16)(rectangle_word >> 16);
    resource_address = find_resource_buffer(resource_key_from_name(0x800ADDD4, 'r'));
    w_u16(resource_address + 20, 0);
    palette_rectangle.x = 960;
    palette_rectangle.y = 511;
    palette_rectangle.w = 16;
    palette_rectangle.h = 1;
    pixels = (uint32 *)psx_addr(resource_address + 20, 32);
    if (!pixels)
        abort();
    LoadImagePSX(&palette_rectangle, pixels);
    pixels_address = resource_address + (r_u32(resource_address + 8) & 0xFFFFFFFE) + 20;
    pixels = NULL;
    if (image_rectangle.w >= 0 && image_rectangle.h >= 0)
    {
        bytes = (size_t)image_rectangle.w * (size_t)image_rectangle.h * 2;
        pixels = (uint32 *)psx_addr(pixels_address, bytes);
        if (!pixels)
            abort();
    }
    LoadImagePSX(&image_rectangle, pixels);
    w_u8(0x800C012C, 0x9C);
    w_u8(0x800C012D, 0xE8);
    w_u16(0x800C0132, 7);
    w_u8(0x800C014D, 0xED);
    w_u8(0x800C0123, 4);
    w_u8(0x800C0127, 0x64);
    w_u8(0x800C0124, 0x80);
    w_u8(0x800C0125, 0x80);
    w_u8(0x800C0126, 0x80);
    w_u16(0x800C0130, 6);
    w_u16(0x800C012E, 0x7FFC);
    w_u8(0x800C0143, 4);
    w_u8(0x800C0147, 0x64);
    w_u8(0x800C0144, 0x80);
    w_u8(0x800C0145, 0x80);
    w_u8(0x800C0146, 0x80);
    w_u8(0x800C014C, 0);
    w_u16(0x800C0150, 6);
    w_u16(0x800C0152, 5);
    w_u16(0x800C014E, 0x7FFC);
    return initialize_small_font();
}

uint32 upload_ui_radar_texture(void)
{
    PSX_RECT rectangle;
    uint32 resource_address;
    uint32 *pixels;
    size_t bytes;

    FUNCTION_MARKER(0x8003D0BC, "SLUS_005.94");
    resource_address = r_u32(0x800AE248);
    rectangle.x = 992;
    rectangle.y = 336;
    rectangle.w = r_u8(resource_address + 2);
    rectangle.h = r_u8(resource_address + 3);
    bytes = (size_t)rectangle.w * (size_t)rectangle.h * 2;
    pixels = (uint32 *)psx_addr(resource_address + 4, bytes);
    if (!pixels)
        abort();
    return (uint32)LoadImagePSX(&rectangle, pixels);
}

uint32 initialize_ui_radar_resources(void)
{
    uint32 resource_address;

    FUNCTION_MARKER(0x8003D104, "SLUS_005.94");
    resource_address = get_sprite_resource(41);
    w_u32(0x800AE248, resource_address);
    return upload_ui_radar_texture();
}

uint32 set_ui_radar_scale(sint32 scale)
{
    uint32 wrapped_product;
    sint32 radius;
    sint32 inverse_scale;
    uint32 offset;
    uint32 first;
    uint32 second;
    uint32 third;
    VECTOR factors;
    MATRIX *matrix;

    FUNCTION_MARKER(0x8003B158, "SLUS_005.94");
    wrapped_product = (uint32)scale * 13;
    radius = (sint32)wrapped_product / 4096;
    w_u32(0x800ADC00, radius);
    if (radius <= 0)
        report_assertion(0x800ADC10, 107);
    inverse_scale = 851968 / r_s32(0x800ADC00);
    w_u32(0x800ADC04, inverse_scale / 3);
    for (offset = 0; offset < 24; offset += 12)
    {
        first = r_u32(0x8009FB84 + offset);
        second = r_u32(0x8009FB88 + offset);
        third = r_u32(0x8009FB8C + offset);
        w_u32(0x800BFCF0 + offset, first);
        w_u32(0x800BFCF4 + offset, second);
        w_u32(0x800BFCF8 + offset, third);
    }
    first = r_u32(0x8009FB9C);
    second = r_u32(0x8009FBA0);
    w_u32(0x800BFD08, first);
    w_u32(0x800BFD0C, second);
    radius = r_s32(0x800ADC00);
    w_u32(0x800ADC08, inverse_scale / 4);
    factors.vz = radius;
    factors.vy = radius;
    factors.vx = radius;
    matrix = (MATRIX *)psx_addr(0x800BFCF0, sizeof(MATRIX));
    if (!matrix)
        abort();
    ScaleMatrix(matrix, &factors);
    return 0x800BFCF0;
}

uint32 initialize_ui_selection_1_records(void)
{
    uint32 index;

    FUNCTION_MARKER(0x800402AC, "SLUS_005.94");
    for (index = 0; index < 11; ++index)
        load_sprite_resources(xport_guest_ref(0x800BFFF8 + index * 20), index + 1, 0);
    return 0;
}

uint32 initialize_subtitle_font(void)
{
    FUNCTION_MARKER(0x8004BCB8, "SLUS_005.94");
    return initialize_subtitle_font_record(0x800C01EC);
}

uint32 initialize_subtitle_font_record(uint32 font_address)
{
    uint32 rectangle_words[2];
    uint32 rectangle_reference;
    uint32 bytes;
    uint32 buffer_address;
    uint32 result;

    FUNCTION_MARKER(0x8004BBE8, "SLUS_005.94");
    rectangle_words[0] = 0x010003C0;
    rectangle_words[1] = 0x00260040;
    rectangle_reference = retain_font_rectangle(rectangle_words);
    font_initialize(xport_guest_ref(font_address), rectangle_reference, 960, 510);
    font_configure(xport_guest_ref(font_address), -1, -1, 0, 4, 2, 0);
    bytes = font_buffer_size(xport_guest_ref(font_address));
    (void)preserve_result(bytes);
    bytes = font_buffer_size(xport_guest_ref(font_address));
    buffer_address = allocate_resident_block(bytes);
    w_u32(0x800AE2C0, buffer_address);
    font_bind_buffer(xport_guest_ref(font_address), buffer_address);
    font_set_palette(xport_guest_ref(font_address), 0, 0x6739, 0);
    result = font_upload_palette(xport_guest_ref(font_address));
    release_font_rectangle(rectangle_reference);
    return result;
}

uint32 upload_ui_sprite_resource(uint32 descriptor_address, uint32 slot)
{
    uint32 slot_address = 0x800BFF98 + slot * 24;
    uint32 value;
    sint32 width;
    uint32 index;
    uint32 pixels_address;
    PSX_RECT *rectangle;
    uint32 *pixels;
    size_t bytes;
    uint32 result;

    FUNCTION_MARKER(0x8003F414, "SLUS_005.94");
    w_u8(descriptor_address + 8, 31 - slot);
    value = r_u32(slot_address);
    width = r_s16(descriptor_address + 16);
    w_u32(descriptor_address + 12, value);
    w_u16(slot_address + 12, width / 4);
    value = r_u16(descriptor_address + 18);
    w_u16(slot_address + 14, value);
    for (index = 0; index < 2; ++index)
    {
        pixels_address = r_u32(descriptor_address + index * 4);
        rectangle = (PSX_RECT *)psx_addr(slot_address + 8 + index * 8, sizeof(PSX_RECT));
        if (!rectangle)
            abort();
        pixels = NULL;
        if (rectangle->w >= 0 && rectangle->h >= 0)
        {
            bytes = (size_t)rectangle->w * (size_t)rectangle->h * 2;
            pixels = (uint32 *)psx_addr(pixels_address, bytes);
            if (!pixels)
                abort();
        }
        result = (uint32)LoadImagePSX(rectangle, pixels);
    }
    return result;
}

uint32 find_ui_selection_1_record(sint32 selection)
{
    uint32 image_index = 2;

    FUNCTION_MARKER(0x80040338, "SLUS_005.94");
    if (selection || r_s16(0x800B7590))
        image_index = r_u32(0x800A0CD8 + ((uint32)selection << 3));
    return 0x800BFFF8 + (image_index - 1) * 20;
}

uint32 refresh_ui_selection_1(uint32 actor_address)
{
    sint32 selection;

    FUNCTION_MARKER(0x8004102C, "SLUS_005.94");
    selection = r_s16(actor_address + 0x1F0);
    if (selection == -1)
    {
        selection = r_s8(actor_address + 0x201);
        if (selection == -1)
            return actor_address;
    }
    return upload_ui_sprite_resource(find_ui_selection_1_record(selection), 1);
}

uint32 refresh_ui_selection_0_indicator(void)
{
    FUNCTION_MARKER(0x80045A48, "SLUS_005.94");
    upload_ui_sprite_resource(0x800C0180, 2);
    return upload_ui_sprite_resource(0x800C01A0, 3);
}

uint32 initialize_ui_selection_0_indicator(void)
{
    FUNCTION_MARKER(0x80045A80, "SLUS_005.94");
    w_u8(0x800C0188, 0);
    load_sprite_resources(xport_guest_ref(0x800C0180), 40, 39);
    load_sprite_resources(xport_guest_ref(0x800C01A0), 48, 39);
    return refresh_ui_selection_0_indicator();
}

uint32 initialize_ui_selection_0_records(void)
{
    uint32 index;
    uint32 image;
    uint32 palette;

    FUNCTION_MARKER(0x8003D8CC, "SLUS_005.94");
    for (index = 0; index < 21; ++index)
    {
        image = index + 12;
        palette = image == 22 ? 46 : (image == 27 ? 47 : 0);
        load_sprite_resources(xport_guest_ref(0x800BFD10 + index * 20), image, palette);
    }
    return 0;
}

uint32 find_ui_selection_0_record(sint32 selection)
{
    uint32 image_index;

    FUNCTION_MARKER(0x8003D944, "SLUS_005.94");
    image_index = r_u32(0x800A0BE0 + ((uint32)selection << 3));
    return 0x800BFC20 + image_index * 20;
}

uint32 refresh_ui_selection_0(uint32 actor_address)
{
    sint32 selection;

    FUNCTION_MARKER(0x8003EFA4, "SLUS_005.94");
    refresh_ui_selection_0_indicator();
    selection = r_s16(actor_address + 0x1DC);
    if (selection == -1)
    {
        selection = r_s8(actor_address + 0x1ED);
        if (selection == -1)
            return 0xFFFFFFFF;
    }
    return upload_ui_sprite_resource(find_ui_selection_0_record(selection), 0);
}

uint32 record_draw_completion_tick(void)
{
    uint32 counter;

    FUNCTION_MARKER(0x80018018, "SLUS_005.94");
    counter = (uint32)GetRCnt(0xF2000001);
    w_u16(0x800AE102, counter);
    return counter;
}

static void graphics_draw_sync_callback(void)
{
    (void)record_draw_completion_tick();
}

uint32 initialize_graphics_channels(uint32 page_offset)
{
    DRAWENV environment;
    uint32 channel;
    uint32 channel_address;
    uint32 frame;
    uint32 offset;
    uint32 source;
    uint32 destination;
    uint32 first = 0;
    uint32 second;
    uint32 third;
    uint32 fourth;

    FUNCTION_MARKER(0x80018238, "SLUS_005.94");
    DrawSyncCallback(graphics_draw_sync_callback);
    w_u32(0x800AE0F8, page_offset);
    for (channel = 0; channel < 3; ++channel)
    {
        channel_address = 0x800B3F80 + channel * 492;
        if (channel == 0)
            initialize_graphics_channel(channel_address, 0x800B2DB0, 5, 0x800B36E0, 8, -1, 1);
        else if (channel == 1)
            initialize_graphics_channel(channel_address, 0x800B2EC0, 8, 0x800B3700, 256, 16, 1);
        else
            initialize_graphics_channel(channel_address, 0x800B36D0, 0, 0, 0, 8, 1);
        initialize_draw_environment(xport_host_ref(&environment), 0, 0, 320, 224);
        if (channel == 0)
            environment.isbg = 1;
        else if (channel == 1)
        {
            environment.ofs[0] = 160;
            environment.ofs[1] = 112;
        }
        build_channel_draw_environment(channel_address, xport_host_ref(&environment), channel == 0);
        restore_graphics_channel_packets(channel_address, 0);
        restore_graphics_channel_packets(channel_address, 1);
        if (channel)
        {
            for (frame = 0; frame < 2; ++frame)
            {
                source = 0x800B3B00 + frame * 64;
                destination = channel_address + 0xEC + frame * 64;
                for (offset = 0; offset < 64; offset += 16)
                {
                    first = r_u32(source + offset);
                    second = r_u32(source + offset + 4);
                    third = r_u32(source + offset + 8);
                    fourth = r_u32(source + offset + 12);
                    w_u32(destination + offset, first);
                    w_u32(destination + offset + 4, second);
                    w_u32(destination + offset + 8, third);
                    w_u32(destination + offset + 12, fourth);
                }
            }
        }
    }
    return first;
}

uint32 update_ui_actor(uint32 actor_address)
{
    uint32 ordering_address;
    uint32 input_address;
    uint32 enabled;
    uint32 index;
    uint32 callback_address;
    uint32 frame;
    uint32 packet_address;
    uint32 head;
    uint32 tag;
    uint32 result;

    FUNCTION_MARKER(0x8003A94C, "SLUS_005.94");
    ordering_address = r_u32(0x800A0A28);
    input_address = r_u32(0x800AE09C);
    w_u32(actor_address + 0x24, input_address + 32);
    update_subtitle_packets(actor_address, ordering_address);
    if (!(r_u32(0x800AE0A8) & 2) && r_s32(0x800AE1B8) > 0 &&
        !r_u32(0x800ADB48) && r_s32(0x800ADB44) >= 0)
    {
        enabled = r_u8(actor_address + 0x28);
        for (index = 0; index < 8; ++index)
        {
            if (enabled & (1U << index))
            {
                callback_address = r_u32(actor_address + 0x2C + index * 4);
                psx_dispatch_guest_call(callback_address, 2, actor_address, ordering_address, 0);
            }
        }
    }
    frame = r_u32(0x800AE0A0);
    head = r_u32(ordering_address);
    packet_address = actor_address + (frame << 6) + 0x4C;
    tag = r_u32(packet_address);
    w_u32(packet_address, (tag & 0xFF000000) | (head & 0x00FFFFFF));
    head = r_u32(ordering_address);
    result = (head & 0xFF000000) | (packet_address & 0x00FFFFFF);
    w_u32(ordering_address, result);
    return result;
}

uint32 update_ui_radar(uint32 actor_address, uint32 ordering_address)
{
    uint32 flags;
    sint32 y;
    uint32 frame;

    FUNCTION_MARKER(0x8003D6AC, "SLUS_005.94");
    if (!r_u8(actor_address + 0x1D8))
        return 0;
    if (r_u8(actor_address + 0x2A))
        return 0x00200000;
    flags = r_u32(0x800ADB44);
    if (flags & 0x00200000)
    {
        y = r_s16(actor_address + 0x1D6) - 16;
        if (y < -63)
        {
            flags = (flags | 0x00400000) & 0xFFDFFFFF;
            w_u32(0x800ADB44, flags);
            y = -64;
        }
    }
    else if (flags & 0x00100000)
    {
        y = r_s16(actor_address + 0x1D6);
        flags &= 0xFFBFFFFF;
        w_u32(0x800ADB44, flags);
        y += 16;
        if (y >= 0)
        {
            w_u32(0x800ADB44, flags & 0xFFEFFFFF);
            y = 0;
        }
    }
    else
        y = 0;
    if (r_u32(0x800ADB44) & 0x00400800)
    {
        w_u16(actor_address + 0x1D6, 0xFFC0);
        return 0xFFFFFFC0;
    }
    frame = r_u32(0x800AE0A0);
    w_u16(actor_address + 0x1D6, y);
    prepare_ui_radar_environment(actor_address, frame);
    return draw_ui_radar(actor_address, ordering_address);
}

uint32 disable_ui_component_3(uint32 actor_address)
{
    uint32 flags;

    FUNCTION_MARKER(0x8003D8B8, "SLUS_005.94");
    flags = r_u8(actor_address + 0x28) & 0xF7;
    w_u8(actor_address + 0x28, flags);
    return flags;
}

uint32 disable_ui_component_4(uint32 actor_address)
{
    uint32 flags;

    FUNCTION_MARKER(0x80044C4C, "SLUS_005.94");
    flags = r_u8(actor_address + 0x28) & 0xEF;
    w_u8(actor_address + 0x28, flags);
    return flags;
}

uint32 disable_ui_component_2(uint32 actor_address)
{
    uint32 flags;

    FUNCTION_MARKER(0x8003F08C, "SLUS_005.94");
    flags = r_u8(actor_address + 0x28) & 0xFB;
    w_u8(actor_address + 0x28, flags);
    return flags;
}

uint32 disable_ui_component_1(uint32 actor_address)
{
    uint32 flags;

    FUNCTION_MARKER(0x80041104, "SLUS_005.94");
    flags = r_u8(actor_address + 0x28) & 0xFD;
    w_u8(actor_address + 0x28, flags);
    return flags;
}

uint32 disable_ui_component_0(uint32 actor_address)
{
    uint32 flags;

    FUNCTION_MARKER(0x80041CAC, "SLUS_005.94");
    flags = r_u8(actor_address + 0x28) & 0xFE;
    w_u8(actor_address + 0x28, flags);
    return flags;
}

uint32 clear_ui_font_activity(uint32 incoming_result)
{
    FUNCTION_MARKER(0x800470A4, "SLUS_005.94");
    w_u8(0x800AE2A0, 0);
    return incoming_result;
}

uint32 destroy_ui_actor(uint32 actor_address)
{
    uint32 table_address = 0x800A0A08;
    uint32 callback_address;

    FUNCTION_MARKER(0x8003AA98, "SLUS_005.94");
    callback_address = r_u32(table_address);
    if (callback_address)
    {
        callback_address = r_u32(table_address);
        do
        {
            table_address += 4;
            psx_dispatch_guest_call(callback_address, 1, actor_address, 0, 0);
            callback_address = r_u32(table_address);
        }
        while (callback_address);
    }
    return clear_ui_font_activity(0);
}

uint32 draw_ui_radar_border(uint32 actor_address)
{
    sint32 x;
    sint32 y;

    FUNCTION_MARKER(0x8003B450, "SLUS_005.94");
    x = r_s16(actor_address + 0x1D4);
    y = r_s16(actor_address + 0x1D6);
    emit_filled_rectangle(r_u32(actor_address + 0x20), x + 234, y + 15, 1, 53, 0);
    emit_filled_rectangle(r_u32(actor_address + 0x20), x + 234, y + 15, 70, 1, 0);
    emit_filled_rectangle(r_u32(actor_address + 0x20), x + 304, y + 15, 1, 54, 0);
    return emit_filled_rectangle(r_u32(actor_address + 0x20), x + 234, y + 68, 70, 1, 0);
}

uint32 draw_ui_radar(uint32 actor_address, uint32 ordering_address)
{
    sint32 mode;
    uint32 mode_parameter;
    uint32 result;
    uint32 frame;
    uint32 packet_address;
    uint32 cursor_address;
    uint32 head;
    uint32 tag;
    uint32 callback_address;
    sint32 countdown;
    sint32 animation_offset;
    uint32 rectangle_word;
    PSX_RECT rectangle;
    DR_AREA *draw_area;

    FUNCTION_MARKER(0x8003D210, "SLUS_005.94");
    mode = r_s32(0x800AE180);
    mode_parameter = r_u32(0x800AE198);
    if (mode >= 4)
        mode = 0;
    if (!mode && !r_u32(0x800ADC0C))
    {
        result = r_u32(0x800AE1D0) & 2;
        if (result)
            return result;
        result = r_u16(0x800B751C) & 0x800;
        if (result)
            return result;
    }
    draw_ui_radar_border(actor_address);
    frame = r_u32(0x800AE0A0);
    head = r_u32(ordering_address);
    packet_address = actor_address + (frame << 6) + 0x154;
    tag = r_u32(packet_address);
    w_u32(packet_address, (tag & 0xFF000000) | (head & 0x00FFFFFF));
    head = r_u32(ordering_address);
    callback_address = r_u32(0x800ADC0C);
    result = (head & 0xFF000000) | (packet_address & 0x00FFFFFF);
    w_u32(ordering_address, result);
    if (callback_address)
    {
        psx_dispatch_guest_call(callback_address, 2, actor_address, ordering_address, 0);
        goto finish;
    }
    if (!mode && (r_u32(0x800ADB44) & 0x00800001))
        mode = 1;
    if (mode)
    {
        if (mode >= 0 && mode < 4)
        {
            w_u16(actor_address + 0x1DA, 93);
            if (mode == 1 && !r_u8(actor_address + 0x1D9))
                play_ui_sound(0, 63, 120);
            draw_ui_radar_mode(actor_address, ordering_address, mode, mode_parameter);
        }
        w_u8(actor_address + 0x1D9, mode);
        goto finish;
    }
    countdown = r_s16(actor_address + 0x1DA);
    animation_offset = countdown - 24;
    if (countdown <= 0)
    {
        sub_8003B528(actor_address, ordering_address, 0);
        w_u32(0x800ADC38, 0);
        w_u32(0x800ADC3C, 0);
        w_u8(actor_address + 0x1D9, 0);
        goto finish;
    }
    if (animation_offset == 69)
        play_ui_sound(0, 63, 14);
    rectangle_word = r_u32(actor_address + 0x14C);
    rectangle.x = (sint16)rectangle_word;
    rectangle.y = (sint16)(rectangle_word >> 16);
    rectangle_word = r_u32(actor_address + 0x150);
    rectangle.w = (sint16)rectangle_word;
    rectangle.h = (sint16)(rectangle_word >> 16);
    if (animation_offset >= 0)
    {
        draw_ui_radar_mode(actor_address, ordering_address, 0, 0);
        rectangle.w = (sint16)animation_offset;
        rectangle.x = (sint16)((uint16)rectangle.x + 69 - animation_offset);
        cursor_address = r_u32(actor_address + 0x20);
        packet_address = r_u32(cursor_address);
        w_u32(cursor_address, packet_address + 12);
        draw_area = (DR_AREA *)psx_addr(packet_address, sizeof(DR_AREA));
        if (!draw_area)
            abort();
        SetDrawArea(draw_area, &rectangle);
        tag = r_u32(packet_address);
        head = r_u32(ordering_address);
        w_u32(packet_address, (tag & 0xFF000000) | (head & 0x00FFFFFF));
        head = r_u32(ordering_address);
        w_u32(ordering_address, (head & 0xFF000000) | (packet_address & 0x00FFFFFF));
    }
    cursor_address = r_u32(actor_address + 0x20);
    packet_address = r_u32(cursor_address);
    w_u32(cursor_address, packet_address + 36);
    w_u16(packet_address + 8, 11 - animation_offset);
    w_u16(packet_address + 10, 0xFFE6);
    w_u16(packet_address + 16, 35 - animation_offset);
    w_u16(packet_address + 18, 0xFFE6);
    w_u16(packet_address + 24, 11 - animation_offset);
    w_u16(packet_address + 32, 35 - animation_offset);
    w_u16(packet_address + 26, (uint16)rectangle.h - 26);
    w_u8(packet_address + 3, 8);
    w_u32(packet_address + 12, 0x0048A000);
    w_u32(packet_address + 28, 0x0048A000);
    tag = r_u32(packet_address);
    w_u32(packet_address + 4, 0);
    w_u32(packet_address + 20, 0);
    w_u8(packet_address + 7, 0x3A);
    w_u16(packet_address + 34, (uint16)rectangle.h - 26);
    head = r_u32(ordering_address);
    w_u32(packet_address, (tag & 0xFF000000) | (head & 0x00FFFFFF));
    head = r_u32(ordering_address);
    w_u32(ordering_address, (head & 0xFF000000) | (packet_address & 0x00FFFFFF));
    cursor_address = r_u32(actor_address + 0x20);
    packet_address = r_u32(cursor_address);
    w_u32(cursor_address, packet_address + 8);
    w_u32(packet_address + 4, 0xE100043F);
    w_u8(packet_address + 3, 1);
    tag = r_u32(packet_address);
    head = r_u32(ordering_address);
    w_u32(packet_address, (tag & 0xFF000000) | (head & 0x00FFFFFF));
    head = r_u32(ordering_address);
    w_u32(ordering_address, (head & 0xFF000000) | (packet_address & 0x00FFFFFF));
    sub_8003B528(actor_address, ordering_address, 0);
    rectangle_word = r_u32(actor_address + 0x14C);
    rectangle.x = (sint16)rectangle_word;
    rectangle.y = (sint16)(rectangle_word >> 16);
    rectangle_word = r_u32(actor_address + 0x150);
    rectangle.w = (sint16)rectangle_word;
    rectangle.h = (sint16)(rectangle_word >> 16);
    if (animation_offset >= 0)
        rectangle.w = (sint16)(69 - animation_offset);
    cursor_address = r_u32(actor_address + 0x20);
    packet_address = r_u32(cursor_address);
    w_u32(cursor_address, packet_address + 12);
    draw_area = (DR_AREA *)psx_addr(packet_address, sizeof(DR_AREA));
    if (!draw_area)
        abort();
    SetDrawArea(draw_area, &rectangle);
    tag = r_u32(packet_address);
    head = r_u32(ordering_address);
    w_u32(packet_address, (tag & 0xFF000000) | (head & 0x00FFFFFF));
    head = r_u32(ordering_address);
    w_u32(ordering_address, (head & 0xFF000000) | (packet_address & 0x00FFFFFF));
    w_u16(actor_address + 0x1DA, r_u16(actor_address + 0x1DA) - 2);
    w_u8(actor_address + 0x1D9, 0);
finish:
    frame = r_u32(0x800AE0A0);
    head = r_u32(ordering_address);
    packet_address = actor_address + (frame << 6) + 0xCC;
    tag = r_u32(packet_address);
    w_u32(packet_address, (tag & 0xFF000000) | (head & 0x00FFFFFF));
    head = r_u32(ordering_address);
    result = (head & 0xFF000000) | (packet_address & 0x00FFFFFF);
    w_u32(ordering_address, result);
    return result;
}

uint32 play_ui_sound(uint32 position, uint32 volume, uint32 effect)
{
    uint32 flags;
    uint32 command;

    FUNCTION_MARKER(0x8003483C, "SLUS_005.94");
    flags = r_u32(0x800ADB44) & 0x84000000;
    if (flags)
        return flags;
    volume &= 0xFF;
    if (volume >= 64)
        volume = 63;
    command = ((position & 0xFF) << 16) | (volume << 8) | (effect & 0xFF);
    return submit_sound_effect(command, 0);
}

uint32 draw_ui_radar_mode(uint32 actor_address, uint32 ordering_address, sint32 mode, uint32 parameter)
{
    uint32 style;
    uint32 cursor_address;
    uint32 packet_address;
    uint32 tag;
    uint32 head;
    uint32 first_random;
    uint32 random;
    uint32 line_y;
    uint32 left;
    uint32 right;
    uint32 color_address;
    uint32 color;
    uint32 result;
    PSX_RECT *rectangle;
    uint32 *pixels;
    size_t bytes;

    FUNCTION_MARKER(0x8003CD88, "SLUS_005.94");
    if (mode)
    {
        if (mode == 1)
        {
            rectangle = (PSX_RECT *)psx_addr(0x800ADC18, sizeof(PSX_RECT));
            if (!rectangle)
                abort();
            pixels = NULL;
            if (rectangle->w >= 0 && rectangle->h >= 0)
            {
                bytes = (size_t)rectangle->w * (size_t)rectangle->h * 2;
                pixels = (uint32 *)psx_addr(0x800A0A8C, bytes);
                if (!pixels)
                    abort();
            }
            LoadImagePSX(rectangle, pixels);
            sub_8003CCD4(r_u32(actor_address + 0x20), 6, 3);
            sub_8003C630(r_u32(actor_address + 0x20), 3);
            style = 3;
        }
        else
        {
            style = 3U - (uint32)mode;
            sub_8003C9C4(r_u32(actor_address + 0x20), parameter, style);
            sub_8003CCD4(r_u32(actor_address + 0x20), 9, style);
        }
        sub_8003C228(r_u32(actor_address + 0x20), -25, style);
    }
    else
        mode = 4;
    cursor_address = r_u32(actor_address + 0x20);
    packet_address = r_u32(cursor_address);
    w_u32(cursor_address, packet_address + 8);
    w_u32(packet_address + 4, 0xE100045F);
    w_u8(packet_address + 3, 1);
    tag = r_u32(packet_address);
    head = r_u32(ordering_address);
    w_u32(packet_address, (tag & 0xFF000000) | (head & 0x00FFFFFF));
    head = r_u32(ordering_address);
    w_u32(ordering_address, (head & 0xFF000000) | (packet_address & 0x00FFFFFF));
    first_random = sub_8009114C();
    random = (first_random << 16) | sub_8009114C();
    line_y = 0;
    color_address = 0x800A0B24 + ((uint32)mode << 2);
    do
    {
        cursor_address = r_u32(actor_address + 0x20);
        packet_address = r_u32(cursor_address);
        w_u32(cursor_address, packet_address + 16);
        w_u16(packet_address + 10, line_y - 26);
        w_u16(packet_address + 14, line_y - 26);
        left = random % 138 - 69;
        w_u16(packet_address + 8, left);
        right = left + ((random >> 8) % 69) + 8;
        line_y += 4 + ((random >> 24) & 7);
        w_u16(packet_address + 12, right);
        color = r_u32(color_address);
        w_u8(packet_address + 3, 3);
        tag = r_u32(packet_address);
        w_u32(packet_address + 4, color);
        w_u8(packet_address + 7, 0x42);
        head = r_u32(ordering_address);
        random = (random << 25) | (random >> 7);
        w_u32(packet_address, (tag & 0xFF000000) | (head & 0x00FFFFFF));
        head = r_u32(ordering_address);
        w_u32(ordering_address, (head & 0xFF000000) | (packet_address & 0x00FFFFFF));
    }
    while (line_y < 52);
    cursor_address = r_u32(actor_address + 0x20);
    packet_address = r_u32(cursor_address);
    w_u32(cursor_address, packet_address + 16);
    w_u16(packet_address + 8, 0xFFDE);
    w_u16(packet_address + 12, 69);
    w_u16(packet_address + 10, 0xFFE6);
    w_u16(packet_address + 14, 52);
    color = r_u32(color_address);
    w_u8(packet_address + 3, 3);
    tag = r_u32(packet_address);
    w_u32(packet_address + 4, color);
    w_u8(packet_address + 7, 0x62);
    head = r_u32(ordering_address);
    w_u32(packet_address, (tag & 0xFF000000) | (head & 0x00FFFFFF));
    head = r_u32(ordering_address);
    w_u32(ordering_address, (head & 0xFF000000) | (packet_address & 0x00FFFFFF));
    cursor_address = r_u32(actor_address + 0x20);
    packet_address = r_u32(cursor_address);
    w_u32(cursor_address, packet_address + 8);
    w_u8(packet_address + 3, 1);
    tag = r_u32(packet_address);
    w_u32(packet_address + 4, 0xE100041F);
    head = r_u32(ordering_address);
    w_u32(packet_address, (tag & 0xFF000000) | (head & 0x00FFFFFF));
    head = r_u32(ordering_address);
    result = (head & 0xFF000000) | (packet_address & 0x00FFFFFF);
    w_u32(ordering_address, result);
    return result;
}
