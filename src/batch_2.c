#include "batch.h"
#include "psx.h"
#include <stdlib.h>
#include <string.h>


uint32 queue_demo_request(uint32 request_id, uint32 script_address, uint32 mode)
{
    FUNCTION_MARKER(0x80044D30, "SLUS_005.94");
    w_u16(0x800A0E62, 0xFFFF);
    w_u16(0x800A0E60, mode);
    w_u32(0x800A0E64, script_address);
    w_u32(0x800AE288, request_id);
    w_u16(0x800AE28C, 1);
    return 1;
}

uint32 reset_demo_request(void)
{
    FUNCTION_MARKER(0x80044D60, "SLUS_005.94");
    w_u16(0x800A0E60, 0);
    w_u32(0x800A0E64, 0);
    w_u16(0x800A0E62, 0);
    w_u32(0x800A0E68, 0);
    w_u32(0x800AE288, 0xFFFFFFFF);
    return 0xFFFFFFFF;
}

uint32 find_heap_block(uint32 heap_address, uint32 block_address)
{
    uint32 first_address;
    uint32 end_address;
    uint32 records_address;
    uint32 middle_address;
    uint32 stored_address;
    sint32 count;

    FUNCTION_MARKER(0x80015A88, "SLUS_005.94");
    first_address = r_u32(heap_address + 4);
    if (block_address < first_address)
        return 0;
    end_address = r_u32(heap_address + 8);
    if (block_address >= end_address)
        return 0;
    count = r_s32(heap_address + 12);
    records_address = heap_address + 16;
    while (count >= 2)
    {
        middle_address = records_address + (uint32)(count / 2) * 8;
        stored_address = r_u32(middle_address);
        if (block_address == stored_address)
            return middle_address;
        if (stored_address < block_address)
        {
            --count;
            records_address = middle_address + 8;
        }
        count /= 2;
    }
    if (count > 0 && r_u32(records_address) == block_address)
        return records_address;
    return 0;
}

uint32 report_memory_error(uint32 format_address, uint32 heap_index, uint32 incoming_result)
{
    FUNCTION_MARKER(0x80015A44, "SLUS_005.94");
    (void)format_address;
    (void)heap_index;
    return preserve_result(incoming_result);
}

uint32 free_heap_block_from_owner(uint32 heap_index, uint32 owner_address)
{
    uint32 block_address;

    FUNCTION_MARKER(0x800165F8, "SLUS_005.94");
    if (heap_index >= 3)
        report_assertion(0x800100E8, 609);
    block_address = r_u32(owner_address);
    return mark_heap_block_for_deferred_free(heap_index, block_address);
}

uint32 string_code(uint32 string_address)
{
    uint32 hash = 0;
    uint32 character;

    FUNCTION_MARKER(0x800172DC, "SLUS_005.94");
    for (;;)
    {
        character = r_u8(string_address);
        ++string_address;
        if (!character)
            return hash & 0xFFFF;
        hash = character + (((hash & 0xFFFF) >> 11) | (hash << 5));
    }
}

uint32 resource_key_from_name(uint32 name_address, uint32 extension)
{
    uint32 hash;

    FUNCTION_MARKER(0x800155C0, "SLUS_005.94");
    hash = string_code(name_address);
    return resource_key(hash, extension);
}

uint32 load_sprite_resource_table(uint32 name_address)
{
    uint32 key;
    uint32 resource_address;
    uint32 entry_address;
    uint32 first_count;
    uint32 second_count;
    uint32 count;
    uint32 data_address;
    uint32 index;
    uint32 offset;

    FUNCTION_MARKER(0x80040170, "SLUS_005.94");
    key = resource_key_from_name(name_address, 'r');
    resource_address = find_resource_buffer(key);
    if (!resource_address)
        return 0;
    entry_address = resource_address + 4;
    first_count = r_u8(resource_address);
    second_count = r_u8(resource_address + 1);
    w_u32(0x800AE264, entry_address);
    count = first_count + second_count;
    data_address = resource_address + (count << 2) + 4;
    index = 0;
    while (index < count)
    {
        offset = r_u32(entry_address);
        ++index;
        w_u32(entry_address, data_address + offset);
        entry_address += 4;
    }
    return r_u32(0x800AE264);
}

uint32 font_character_width(sint32 code)
{
    uint32 value = (uint32)code;

    FUNCTION_MARKER(0x80047D54, "SLUS_005.94");
    if (code == 0x8000)
        return 0;
    if (code > 0x80FF || code == 0x8023 || value - 0x8010 < 0x10)
        return 12;
    return (font_character_metrics(value & 0xFF) >> 24) & 15;
}

void font_set_ruby_bounds(sint32 right, sint32 left, sint32 y)
{
    FUNCTION_MARKER(0x80047DD0, "SLUS_005.94");
    w_u32(0x800AE2AC, left);
    w_u32(0x800AE2B0, y);
    w_u32(0x800AE2B4, right);
}

void font_set_ruby_right(sint32 right)
{
    FUNCTION_MARKER(0x80047DE4, "SLUS_005.94");
    w_u32(0x800AE2B4, right);
}

uint32 resource_key(uint32 hash, uint32 extension)
{
    uint32 index = extension - 97;

    FUNCTION_MARKER(0x80015560, "SLUS_005.94");
    if ((sint32)index >= 26)
        index += 32;
    if (index >= 26)
        report_assertion(0x800ADA6C, 227);
    return hash + (index << 16);
}

uint32 find_cached_resource(uint32 key)
{
    sint32 index = (sint32)key % 128;
    uint32 record_address = 0x800AF670 + (uint32)index * 8;
    sint32 until_end = 128 - index;
    uint32 remaining = 128;
    uint32 stored_key;
    uint32 empty_address = 0;

    FUNCTION_MARKER(0x800154C4, "SLUS_005.94");
    do
    {
        stored_key = r_u32(record_address) & 0xFFFFFF;
        if (!stored_key)
        {
            empty_address = record_address;
            break;
        }
        if (stored_key == key)
            return record_address;
        --until_end;
        record_address += 8;
        if (!until_end)
            record_address = 0x800AF670;
        --remaining;
    } while (remaining);
    w_u32(0x800AE0B0, empty_address);
    return 0;
}

uint32 find_resource_buffer(uint32 key)
{
    uint32 record_address;

    FUNCTION_MARKER(0x8001565C, "SLUS_005.94");
    record_address = find_cached_resource(key);
    if (!record_address)
        return 0;
    return r_u32(record_address + 4);
}

sint32 cache_resource_buffer(uint32 key, uint32 buffer_address)
{
    uint32 record_address;

    FUNCTION_MARKER(0x80015690, "SLUS_005.94");
    if (find_cached_resource(key))
        return -1;
    record_address = r_u32(0x800AE0B0);
    if (!record_address)
        return -1;
    w_u32(record_address, key);
    w_u32(record_address + 4, buffer_address);
    return 0;
}

uint32 enable_cd_audio(void)
{
    SpuCommonAttr attributes;

    FUNCTION_MARKER(0x8008B2FC, "SLUS_005.94");
    attributes.mask = SPU_COMMON_CDVOLL | SPU_COMMON_CDVOLR | SPU_COMMON_CDMIX;
    attributes.cd.volume.left = 0x7FFF;
    attributes.cd.volume.right = 0x7FFF;
    attributes.cd.mix = 1;
    SpuSetCommonAttr(&attributes);
    return 0;
}

uint32 disable_cd_audio(void)
{
    SpuCommonAttr attributes;

    FUNCTION_MARKER(0x8008B348, "SLUS_005.94");
    attributes.mask = SPU_COMMON_CDVOLL | SPU_COMMON_CDVOLR | SPU_COMMON_CDMIX;
    attributes.cd.volume.left = 0;
    attributes.cd.volume.right = 0;
    attributes.cd.mix = 0;
    SpuSetCommonAttr(&attributes);
    return 0;
}

uint32 emit_filled_rectangle(uint32 output_address, uint32 x, uint32 y, uint32 width, uint32 height, uint32 color)
{
    uint32 packet_address;
    uint32 ordering_address;
    uint32 tag;
    uint32 head;

    FUNCTION_MARKER(0x8003FF80, "SLUS_005.94");
    packet_address = r_u32(output_address);
    w_u32(output_address, packet_address + 16);
    w_u8(packet_address + 3, 3);
    w_u16(packet_address + 8, x);
    w_u16(packet_address + 10, y);
    w_u16(packet_address + 12, width);
    w_u32(packet_address + 4, color);
    w_u16(packet_address + 14, height);
    w_u8(packet_address + 7, 0x60);
    ordering_address = r_u32(output_address + 4);
    tag = r_u32(packet_address);
    head = r_u32(ordering_address);
    w_u32(packet_address, (tag & 0xFF000000) | (head & 0xFFFFFF));
    ordering_address = r_u32(output_address + 4);
    head = r_u32(ordering_address);
    w_u32(ordering_address, (head & 0xFF000000) | (packet_address & 0xFFFFFF));
    return packet_address;
}

uint32 update_subtitle_packets(uint32 ui_actor_address, uint32 ordering_address)
{
    uint32 result;
    uint32 cursor_address;
    uint32 sprite_address;
    uint32 packet_address;
    uint32 position;
    uint32 size;
    uint32 tag;
    uint32 head;
    uint32 words[4];
    uint32 value;
    uint32 offset;
    uint32 coordinate;
    uint32 delta;
    uint32 mode;
    uint32 script_address;
    uint32 procedure;
    uint32 text_address;
    uint32 layout[4];
    uint32 width;
    uint32 height;
    sint32 timer;
    sint32 center_y;
    sint32 draw_y;

    FUNCTION_MARKER(0x8004B774, "SLUS_005.94");
    result = r_u8(ui_actor_address + 0x2B) & 0xFE;
    if (result)
    {
        w_u32(0x800C0218, 0);
        w_u8(0x800C01E0, 0);
        return result;
    }
    if (r_u8(0x800C01E0) == 1)
    {
        mode = r_u8(0x800C01E1);
        if (mode || !(r_u16(0x800B751C) & 0x4000))
        {
            cursor_address = r_u32(ui_actor_address + 0x20);
            sprite_address = r_u32(cursor_address);
            w_u32(cursor_address, sprite_address + 20);
            w_u32(sprite_address + 4, 0x00808080);
            position = r_u32(0x800C01E4);
            w_u32(sprite_address + 8, position);
            size = r_u32(0x800C01E8);
            w_u8(sprite_address + 3, 4);
            tag = r_u32(sprite_address);
            w_u16(sprite_address + 14, 0x7FBC);
            w_u8(sprite_address + 12, 0);
            w_u8(sprite_address + 13, 0);
            w_u8(sprite_address + 7, 0x64);
            w_u32(sprite_address + 16, size);
            head = r_u32(ordering_address);
            w_u32(sprite_address, (tag & 0xFF000000) | (head & 0xFFFFFF));
            head = r_u32(ordering_address);
            w_u32(ordering_address, (head & 0xFF000000) | (sprite_address & 0xFFFFFF));
            for (offset = 0; offset < 8; offset += 2)
            {
                cursor_address = r_u32(ui_actor_address + 0x20);
                packet_address = r_u32(cursor_address);
                w_u32(cursor_address, packet_address + 20);
                words[0] = r_u32(sprite_address);
                words[1] = r_u32(sprite_address + 4);
                words[2] = r_u32(sprite_address + 8);
                words[3] = r_u32(sprite_address + 12);
                w_u32(packet_address, words[0]);
                w_u32(packet_address + 4, words[1]);
                w_u32(packet_address + 8, words[2]);
                w_u32(packet_address + 12, words[3]);
                value = r_u32(sprite_address + 16);
                w_u32(packet_address + 16, value);
                w_u32(packet_address + 4, 0x64000000);
                delta = (uint32)r_s8(0x800A0EC4 + offset);
                coordinate = r_u16(packet_address + 8);
                tag = r_u32(packet_address);
                w_u16(packet_address + 8, coordinate + delta);
                delta = (uint32)r_s8(0x800A0EC5 + offset);
                coordinate = r_u16(packet_address + 10);
                w_u16(packet_address + 10, coordinate + delta);
                head = r_u32(ordering_address);
                w_u32(packet_address, (tag & 0xFF000000) | (head & 0xFFFFFF));
                head = r_u32(ordering_address);
                w_u32(ordering_address, (head & 0xFF000000) | (packet_address & 0xFFFFFF));
            }
        }
        if (r_u8(0x800C01E1) == 1)
        {
            layout[3] = 0x64C8C8C8;
            layout[2] = 18;
            layout[0] = 160;
            layout[1] = 80;
            draw_small_text(r_u32(ui_actor_address + 0x20), xport_host_ref(layout), xport_guest_ref(0x800ADE64));
            packet_address = emit_filled_rectangle(r_u32(ui_actor_address + 0x20), 0, 0, 320, 224, 0);
            value = r_u8(packet_address + 7) | 2;
            w_u8(packet_address + 7, value);
        }
        cursor_address = r_u32(ui_actor_address + 0x20);
        packet_address = r_u32(cursor_address);
        w_u32(cursor_address, packet_address + 8);
        w_u32(packet_address + 4, 0xE100041F);
        w_u8(packet_address + 3, 1);
        tag = r_u32(packet_address);
        head = r_u32(ordering_address);
        w_u32(packet_address, (tag & 0xFF000000) | (head & 0xFFFFFF));
        head = r_u32(ordering_address);
        w_u32(ordering_address, (head & 0xFF000000) | (packet_address & 0xFFFFFF));
        timer = r_s16(0x800C01E2);
        if (timer == -1)
        {
            if (r_u16(0x800B2D42) & 0x20)
            {
                script_address = r_u32(0x800C0220);
                w_u8(0x800C01E0, 0);
                if (script_address)
                {
                    text_address = gcl_parameter_to_string(script_address);
                    w_u32(0x800C0218, text_address);
                    result = gcl_next_parameter();
                    w_u32(0x800C0220, result);
                    return result;
                }
                value = r_u32(0x800AE0A8) & 0xFFFFFFFE;
                w_u32(0x800AE0A8, value);
                function_80018c28();
                procedure = r_u32(0x800C021C);
                w_u16(0x800C01E2, 1);
                if (procedure != 0xFFFFFFFF)
                    gcl_exec_procedure_ref(procedure, xport_guest_ref(0));
            }
        }
        else if (timer > 0)
        {
            --timer;
            w_u16(0x800C01E2, timer);
            if (!timer)
                w_u8(0x800C01E0, 0);
        }
    }
    text_address = r_u32(0x800C0218);
    if (!text_address)
        return 1;
    center_y = r_u8(0x800C01E1) == 1 ? 112 : 204;
    font_draw_text(0x800C01EC, text_address);
    font_upload_buffer(0x800C01EC);
    font_upload_palette(xport_guest_ref(0x800C01EC));
    w_u16(0x800C01E8, 256);
    w_u32(0x800C0218, 0);
    width = r_u8(0x800C01F3);
    w_u8(0x800C01E0, 1);
    coordinate = (320 - width) / 2;
    height = r_u16(0x800C020A);
    w_u16(0x800C01E4, coordinate);
    w_u16(0x800C01EA, height);
    draw_y = center_y - (sint16)height / 2;
    result = (uint32)draw_y;
    w_u16(0x800C01E6, result);
    return result;
}

uint32 load_sprite_resources(XportMemoryRef descriptor, uint32 image_index, uint32 palette_index)
{
    uint32 palette_address;
    uint32 image_address;
    uint32 value;
    uint32 height;

    FUNCTION_MARKER(0x80040224, "SLUS_005.94");
    palette_address = get_sprite_resource(palette_index);
    image_address = get_sprite_resource(image_index);
    value = r_u8(image_address) - 2;
    if (descriptor.kind == XPORT_MEMORY_REF_GUEST)
        w_u8(descriptor.guest_address + 9, value);
    else if (!xport_store_u8((uint8 *)descriptor.host_pointer + 9, value))
        abort();
    value = r_u8(image_address + 1) - 2;
    if (descriptor.kind == XPORT_MEMORY_REF_GUEST)
        w_u8(descriptor.guest_address + 10, value);
    else if (!xport_store_u8((uint8 *)descriptor.host_pointer + 10, value))
        abort();
    value = r_u8(image_address + 2) << 2;
    palette_address += 4;
    if (descriptor.kind == XPORT_MEMORY_REF_GUEST)
        w_u16(descriptor.guest_address + 16, value);
    else if (!xport_store_le16((uint8 *)descriptor.host_pointer + 16, value))
        abort();
    height = r_u8(image_address + 3);
    image_address += 4;
    if (descriptor.kind == XPORT_MEMORY_REF_GUEST)
        w_u32(descriptor.guest_address, image_address);
    else if (!xport_store_le32(descriptor.host_pointer, image_address))
        abort();
    if (descriptor.kind == XPORT_MEMORY_REF_GUEST)
        w_u32(descriptor.guest_address + 4, palette_address);
    else if (!xport_store_le32((uint8 *)descriptor.host_pointer + 4, palette_address))
        abort();
    if (descriptor.kind == XPORT_MEMORY_REF_GUEST)
        w_u16(descriptor.guest_address + 18, height);
    else if (!xport_store_le16((uint8 *)descriptor.host_pointer + 18, height))
        abort();
    return image_address;
}

uint32 initialize_small_font(void)
{
    uint8 descriptor[20];
    PSX_RECT palette_rectangle;
    PSX_RECT *image_rectangle;
    uint32 *pixels;
    uint32 pixels_address;
    uint32 width;
    uint32 height;
    uint32 palette_y;
    uint32 result;

    FUNCTION_MARKER(0x800456EC, "SLUS_005.94");
    load_sprite_resources(xport_host_ref(descriptor), 0x2D, 0x2C);
    width = xport_load_le16(descriptor + 16);
    pixels_address = xport_load_le32(descriptor);
    height = xport_load_le16(descriptor + 18);
    w_u16(0x800ADDDC, width / 4);
    w_u16(0x800ADDDE, height);
    image_rectangle = (PSX_RECT *)psx_addr(0x800ADDD8, 8);
    pixels = (uint32 *)psx_addr(pixels_address, (width / 4) * height * 2);
    if (!image_rectangle || !pixels)
        abort();
    LoadImagePSX(image_rectangle, pixels);
    pixels_address = xport_load_le32(descriptor + 4);
    palette_rectangle.x = 976;
    palette_rectangle.y = 511;
    palette_rectangle.w = 16;
    palette_rectangle.h = 1;
    pixels = (uint32 *)psx_addr(pixels_address, 32);
    if (!pixels)
        abort();
    LoadImagePSX(&palette_rectangle, pixels);
    palette_y = (uint16)palette_rectangle.y;
    w_u32(0x800C0164, 0x80808080);
    w_u8(0x800C016D, 0xF2);
    w_u16(0x800C0170, 8);
    w_u16(0x800C0172, 6);
    w_u8(0x800C0163, 4);
    w_u8(0x800C0167, 0x64);
    result = ((uint16)palette_rectangle.x >> 4) & 0x3F;
    w_u8(0x800C016C, 0);
    w_u16(0x800C016E, (palette_y << 6) | result);
    return result;
}

uint32 align_text_sprites(uint32 first_address, uint32 end_address, uint32 x, uint32 width, uint32 flags)
{
    uint32 offset;
    uint32 coordinate;

    FUNCTION_MARKER(0x80045104, "SLUS_005.94");
    if (!first_address || first_address >= end_address)
        return x;
    switch (flags & 15)
    {
    case 1:
        x -= width;
        offset = x;
        break;
    case 2:
        offset = x - (uint32)((sint32)width / 2);
        x = width;
        break;
    default:
        offset = x;
        x += width;
        break;
    }
    first_address += 8;
    end_address += 8;
    do
    {
        coordinate = r_u16(first_address);
        w_u16(first_address, coordinate + offset);
        first_address += 20;
    } while (first_address < end_address);
    return x;
}

uint32 draw_small_text(uint32 output_address, XportMemoryRef layout, XportMemoryRef text)
{
    uint8 *local_layout = (uint8 *)layout.host_pointer;
    uint32 text_offset = 0;
    uint32 line_address = 0;
    uint32 width = 0;
    uint32 code;
    uint32 folded;
    uint32 ordering_address;
    uint32 color;
    uint32 table_address;
    uint32 table_offset;
    uint32 entry;
    uint32 u;
    uint32 v;
    uint32 advance;
    uint32 packet_address;
    uint32 words[3];
    uint32 tag;
    uint32 head;
    uint32 y;
    uint32 flags;
    uint32 end_address;
    uint32 x;
    uint32 result;

    FUNCTION_MARKER(0x800457E8, "SLUS_005.94");
    if (text.kind == XPORT_MEMORY_REF_GUEST)
        code = r_u8(text.guest_address + text_offset);
    else
        code = xport_load_u8((const uint8 *)text.host_pointer + text_offset);
    ordering_address = r_u32(output_address + 4);
    color = layout.kind == XPORT_MEMORY_REF_GUEST ? r_u32(layout.guest_address + 12) : xport_load_le32(local_layout + 12);
    while (code)
    {
        if (code == 10)
        {
            flags = layout.kind == XPORT_MEMORY_REF_GUEST ? r_u32(layout.guest_address + 8) : xport_load_le32(local_layout + 8);
            end_address = r_u32(output_address);
            x = layout.kind == XPORT_MEMORY_REF_GUEST ? r_u32(layout.guest_address) : xport_load_le32(local_layout);
            align_text_sprites(line_address, end_address, x, width, flags);
            y = layout.kind == XPORT_MEMORY_REF_GUEST ? r_u32(layout.guest_address + 4) : xport_load_le32(local_layout + 4);
            if (layout.kind == XPORT_MEMORY_REF_GUEST)
                w_u32(layout.guest_address + 4, y + 8);
            else
                xport_store_le32(local_layout + 4, y + 8);
            line_address = r_u32(output_address);
            width = 0;
        }
        else
        {
            folded = code | 0x20;
            if (folded - 0x30 < 10)
            {
                u = (folded - 0x30) << 3;
                v = 0xF8;
                advance = 9;
            }
            else if (folded - 0x61 < 26)
            {
                u = (folded - 0x61) << 3;
                v = 0xF2;
                advance = 9;
                if (folded == 0x69)
                {
                    advance = 4;
                    ++width;
                }
            }
            else if (folded == 0x20)
            {
                width += 4;
                goto next_character;
            }
            else if (folded == 0x23)
            {
                ++text_offset;
                if (text.kind == XPORT_MEMORY_REF_GUEST)
                    entry = r_u8(text.guest_address + text_offset);
                else
                    entry = xport_load_u8((const uint8 *)text.host_pointer + text_offset);
                width = width - 0x30 + entry;
                goto next_character;
            }
            else
            {
                table_address = 0x800A0E6C;
                table_offset = 0;
                for (;;)
                {
                    entry = r_u8(table_address);
                    if (!entry)
                        goto next_character;
                    u = table_offset + 0x50;
                    if (entry == folded)
                    {
                        advance = r_u8(table_address + 1);
                        v = 0xF8;
                        if (advance < 3)
                        {
                            ++width;
                            ++advance;
                        }
                        else if (advance == 6)
                            advance = 9;
                        break;
                    }
                    table_address += 2;
                    table_offset += 8;
                }
            }
            packet_address = r_u32(output_address);
            w_u32(output_address, packet_address + 20);
            if (!line_address)
                line_address = packet_address;
            words[0] = r_u32(0x800C0160);
            words[1] = r_u32(0x800C0164);
            words[2] = r_u32(0x800C0168);
            w_u32(packet_address, words[0]);
            w_u32(packet_address + 4, words[1]);
            w_u32(packet_address + 8, words[2]);
            words[0] = r_u32(0x800C016C);
            words[1] = r_u32(0x800C0170);
            w_u32(packet_address + 12, words[0]);
            w_u32(packet_address + 16, words[1]);
            tag = r_u32(packet_address);
            w_u32(packet_address + 4, color);
            w_u16(packet_address + 8, width);
            y = layout.kind == XPORT_MEMORY_REF_GUEST ? r_u32(layout.guest_address + 4) : xport_load_le32(local_layout + 4);
            width += advance;
            w_u8(packet_address + 12, u);
            w_u8(packet_address + 13, v);
            w_u16(packet_address + 10, y);
            head = r_u32(ordering_address);
            w_u32(packet_address, (tag & 0xFF000000) | (head & 0xFFFFFF));
            head = r_u32(ordering_address);
            w_u32(ordering_address, (head & 0xFF000000) | (packet_address & 0xFFFFFF));
        }
    next_character:
        ++text_offset;
        if (text.kind == XPORT_MEMORY_REF_GUEST)
            code = r_u8(text.guest_address + text_offset);
        else
            code = xport_load_u8((const uint8 *)text.host_pointer + text_offset);
    }
    flags = layout.kind == XPORT_MEMORY_REF_GUEST ? r_u32(layout.guest_address + 8) : xport_load_le32(local_layout + 8);
    end_address = r_u32(output_address);
    x = layout.kind == XPORT_MEMORY_REF_GUEST ? r_u32(layout.guest_address) : xport_load_le32(local_layout);
    result = align_text_sprites(line_address, end_address, x, width, flags);
    if (layout.kind == XPORT_MEMORY_REF_GUEST)
        w_u32(layout.guest_address, result);
    else
        xport_store_le32(local_layout, result);
    return result;
}

void set_frame_input_callback(uint32 callback_address)
{
    FUNCTION_MARKER(0x8008BE6C, "SLUS_005.94");
    w_u32(0x800A64A4, callback_address);
}

void initialize_controller_io(void)
{
    uint8 *commands;
    uint8 *first_packet;
    uint8 *second_packet;

    FUNCTION_MARKER(0x8008EB2C, "SLUS_005.94");
    if (r_u32(0x800A64EC))
        return;
    first_packet = (uint8 *)psx_addr(0x800C3BE8, 36);
    second_packet = (uint8 *)psx_addr(0x800C3C0C, 36);
    if (!first_packet || !second_packet)
        abort();
    PadInitDirect(first_packet, second_packet);
    commands = (uint8 *)psx_addr(0x800C3C38, 8);
    if (!commands)
        abort();
    PadSetAct(0, commands, 8);
    commands = (uint8 *)psx_addr(0x800C3C40, 8);
    if (!commands)
        abort();
    PadSetAct(0x10, commands, 8);
    PadStartCom();
    w_u32(0x800C3C5C, 1);
    w_u32(0x800C3C58, 1);
    set_frame_input_callback(0x8008E880);
    w_u32(0x800A64EC, 1);
}

uint32 configure_controller_actuators(uint32 port)
{
    uint32 device;
    uint32 alignment_address;
    uint32 count;
    uint32 index;
    sint32 function;
    sint32 subfunction;
    sint32 size;
    uint8 *alignment;

    FUNCTION_MARKER(0x8008E720, "SLUS_005.94");
    device = port << 4;
    count = (uint32)PadInfoAct((sint32)device, -1, 0);
    alignment_address = 0x800C3BD8 + port * 6;
    for (index = 6; index;)
    {
        --index;
        w_u8(alignment_address + index, 0xFF);
    }
    index = count - 1;
    while ((sint32)index >= 0)
    {
        function = PadInfoAct((sint32)device, (sint32)index, 1);
        subfunction = PadInfoAct((sint32)device, (sint32)index, 2);
        size = PadInfoAct((sint32)device, (sint32)index, 3);
        if (function == 1)
        {
            if (subfunction == 1 && size == 1)
                w_u8(alignment_address + 1, index);
            else if (subfunction == 2 && !size)
                w_u8(alignment_address, index);
        }
        --index;
    }
    alignment = (uint8 *)psx_addr(alignment_address, 6);
    if (!alignment)
        abort();
    return (uint32)PadSetActAlign((sint32)device, alignment);
}

uint32 update_controller_reports(void)
{
    uint32 port;
    uint32 phase_address;
    uint32 status_address;
    uint32 command_address;
    uint32 packet_address;
    uint32 countdown_address;
    uint32 status;
    uint32 type;
    uint32 analog;
    uint32 first;
    uint32 second;
    uint32 countdown;
    sint32 state;

    FUNCTION_MARKER(0x8008E880, "SLUS_005.94");
    for (port = 0; port < 2; ++port)
    {
        phase_address = 0x800C3C58 + port * 4;
        status_address = 0x800C3C48 + port * 8;
        command_address = 0x800C3C38 + port * 8;
        packet_address = 0x800C3BE8 + port * 36;
        countdown_address = 0x800A64F0 + port * 4;
        state = PadGetState((sint32)(port << 4));
        if (state == 1)
        {
            w_u32(phase_address, 1);
            w_u16(status_address, 0);
            continue;
        }
        if (state != 2 && state != 6)
        {
            w_u16(status_address, 0);
            continue;
        }
        if (state == 2)
            w_u32(phase_address, 2);
        else if (r_u32(phase_address) == 1)
        {
            w_u8(command_address, 0);
            w_u8(command_address + 1, 0);
            configure_controller_actuators(port);
            w_u32(phase_address, 3);
            w_u16(status_address, 0);
            continue;
        }
        status = 0;
        if (!r_u8(packet_address))
        {
            type = r_u8(packet_address + 1) >> 4;
            if (type == 5 || type == 7)
            {
                status = type == 7 ? 3 : 2;
                analog = r_u32(packet_address + 4);
                w_u32(status_address + 4, analog);
            }
            else if (type == 4)
                status = 1;
            if (status)
            {
                first = r_u8(packet_address + 2);
                second = r_u8(packet_address + 3);
                w_u16(status_address + 2, (first << 8) | second);
            }
        }
        w_u16(status_address, status);
        countdown = r_u32(countdown_address);
        if (countdown)
        {
            if (r_u32(phase_address) == 2)
            {
                w_u8(command_address, 0x40);
                w_u8(command_address + 1, 1);
            }
            else
                w_u8(command_address, 1);
            countdown = r_u32(countdown_address);
            if ((sint32)countdown > 0)
                w_u32(countdown_address, countdown - 1);
        }
        else
        {
            if (r_u32(phase_address) == 2)
            {
                w_u8(command_address, 0);
                w_u8(command_address + 1, 0);
            }
            else
                w_u8(command_address, 0);
        }
    }
    return 0;
}

uint32 find_current_message(uint32 message_id, XportMemoryRef message_address)
{
    uint32 frame;
    uint32 queue_address;
    uint32 record_address;
    uint32 remaining;
    uint32 code;

    FUNCTION_MARKER(0x80016C6C, "SLUS_005.94");
    if (r_u32(0x800AE0A8))
        return 0;
    frame = r_u32(0x800AE0C8);
    queue_address = 0x800B2AA0 + frame * 324;
    remaining = r_u32(queue_address);
    if (!remaining)
        return 0;
    --remaining;
    record_address = queue_address + 4;
    while ((sint32)remaining >= 0)
    {
        code = r_u16(record_address);
        --remaining;
        if (code == message_id)
        {
            if (message_address.kind == XPORT_MEMORY_REF_GUEST)
                w_u32(message_address.guest_address, record_address);
            else if (!xport_store_le32(message_address.host_pointer, record_address))
                abort();
            return r_u16(record_address + 2);
        }
        record_address += 20;
    }
    return 0;
}

uint32 gcl_next_parameter(void)
{
    uint32 parameter_address;
    uint32 type;

    FUNCTION_MARKER(0x80021B0C, "SLUS_005.94");
    parameter_address = r_u32(0x800AE120);
    type = r_u8(parameter_address);
    if (type == 0 || type == 0x50)
        return 0;
    return parameter_address;
}

uint32 gcl_next_integer(void)
{
    uint32 parameter_address;

    FUNCTION_MARKER(0x80021B38, "SLUS_005.94");
    parameter_address = gcl_next_parameter();
    return gcl_parameter_to_int(parameter_address);
}

uint32 gcl_get_option(uint32 option)
{
    uint32 stack_address;
    uint32 parameter_address;
    uint32 type_storage;
    uint32 value_storage;
    uint32 type;
    uint32 value;

    FUNCTION_MARKER(0x80021958, "SLUS_005.94");
    stack_address = r_u32(0x800AE11C);
    option &= 0xFF;
    parameter_address = r_u32(stack_address - 4);
    for (;;)
    {
        parameter_address = gcl_decode_parameter(parameter_address,
            xport_host_ref(&type_storage), xport_host_ref(&value_storage));
        type = xport_load_le32(&type_storage);
        if (!type)
            return 0;
        if ((type & 0xFF) == 0x50 && ((sint32)type >> 16) == option)
        {
            value = xport_load_le32(&value_storage);
            w_u32(0x800AE120, value);
            return value;
        }
    }
}

uint32 gcl_read_variable(uint32 definition_address, XportMemoryRef type, XportMemoryRef value)
{
    uint32 first;
    uint32 second;
    uint32 third;
    uint32 fourth;
    uint32 definition;
    uint32 code;
    uint32 address;
    uint32 decoded;

    FUNCTION_MARKER(0x800227B8, "SLUS_005.94");
    first = r_u8(definition_address);
    second = r_u8(definition_address + 1);
    third = r_u8(definition_address + 2);
    fourth = r_u8(definition_address + 3);
    definition = (first << 24) | (second << 16) | (third << 8) | fourth;
    code = (definition >> 24) & 15;
    if (type.kind == XPORT_MEMORY_REF_GUEST)
        w_u32(type.guest_address, code);
    else if (!xport_store_le32(type.host_pointer, code))
        abort();
    address = (definition & 0xF00000) == 0x800000 ? 0x800B7518 : 0x800B6448;
    address += definition & 0xFFFF;
    switch (code)
    {
    case 1:
        decoded = (uint32)r_s16(address);
        break;
    case 6:
    case 8:
        decoded = r_u16(address);
        break;
    case 2:
    case 3:
        decoded = r_u8(address);
        break;
    case 4:
        decoded = (r_u8(address) & (1 << ((definition >> 16) & 15))) != 0;
        break;
    default:
        return definition_address + 4;
    }
    if (value.kind == XPORT_MEMORY_REF_GUEST)
        w_u32(value.guest_address, decoded);
    else if (!xport_store_le32(value.host_pointer, decoded))
        abort();
    return definition_address + 4;
}

uint32 gcl_argument_value(sint32 index)
{
    uint32 stack_address;
    sint32 count;

    FUNCTION_MARKER(0x80021824, "SLUS_005.94");
    stack_address = r_u32(0x800AE118);
    if (stack_address <= 0x800B63A8)
        report_assertion(0x800ADB34, 136);
    stack_address = r_u32(0x800AE118);
    count = r_s32(stack_address - 4);
    if (count < index)
        report_assertion(0x800ADB34, 137);
    stack_address = r_u32(0x800AE118);
    return r_u32(stack_address + (~(uint32)index << 2));
}

uint32 gcl_decode_parameter(uint32 parameter_address, XportMemoryRef type, XportMemoryRef value)
{
    uint32 code;
    uint32 cursor;
    uint32 decoded;
    uint32 first;
    uint32 second;
    uint32 third;
    uint32 fourth;
    uint32 original_type;

    FUNCTION_MARKER(0x80021578, "SLUS_005.94");
    code = r_u8(parameter_address);
    cursor = parameter_address + 1;
    if ((code & 0xF0) == 0x10)
        return gcl_read_variable(parameter_address, type, value);
    if (type.kind == XPORT_MEMORY_REF_GUEST)
        w_u32(type.guest_address, code);
    else if (!xport_store_le32(type.host_pointer, code))
        abort();
    switch (code)
    {
    case 0:
        cursor = 0;
        goto publish_cursor;
    case 1:
        first = r_u8(cursor);
        second = r_u8(cursor + 1);
        cursor += 2;
        decoded = (uint32)(sint32)(sint16)((first << 8) | second);
        break;
    case 2:
    case 3:
    case 4:
        decoded = r_u8(cursor);
        ++cursor;
        break;
    case 6:
    case 8:
        first = r_u8(cursor);
        second = r_u8(cursor + 1);
        cursor += 2;
        decoded = (first << 8) | second;
        break;
    case 7:
        decoded = parameter_address + 2;
        break;
    case 9:
    case 10:
        first = r_u8(cursor);
        second = r_u8(cursor + 1);
        third = r_u8(cursor + 2);
        fourth = r_u8(cursor + 3);
        cursor += 4;
        decoded = (first << 24) | (second << 16) | (third << 8) | fourth;
        break;
    case 0x20:
        first = r_u8(cursor);
        ++cursor;
        decoded = gcl_argument_value(first);
        break;
    case 0x30:
        decoded = gcl_evaluate_expression(parameter_address + 2, value);
        break;
    case 0x40:
        decoded = parameter_address + 3;
        break;
    case 0x50:
        first = r_u8(cursor);
        if (type.kind == XPORT_MEMORY_REF_GUEST)
            original_type = r_u32(type.guest_address);
        else
            original_type = xport_load_le32(type.host_pointer);
        original_type |= first << 16;
        if (type.kind == XPORT_MEMORY_REF_GUEST)
            w_u32(type.guest_address, original_type);
        else if (!xport_store_le32(type.host_pointer, original_type))
            abort();
        decoded = parameter_address + 3;
        break;
    default:
        (void)preserve_result(code < 0x51 ? 0x80021714 : 0);
        w_u32(1, 0);
        goto publish_cursor;
    }
    if (value.kind == XPORT_MEMORY_REF_GUEST)
        w_u32(value.guest_address, decoded);
    else if (!xport_store_le32(value.host_pointer, decoded))
        abort();
    switch (code)
    {
    case 7:
        cursor += r_u8(cursor) + 1;
        break;
    case 0x20:
        if (type.kind == XPORT_MEMORY_REF_GUEST)
            w_u32(type.guest_address, 1);
        else if (!xport_store_le32(type.host_pointer, 1))
            abort();
        break;
    case 0x30:
        cursor += r_u8(cursor);
        break;
    case 0x40:
        first = r_u8(cursor);
        second = r_u8(cursor + 1);
        cursor += (uint32)(sint32)(sint16)((first << 8) | second);
        break;
    case 0x50:
        cursor += r_u8(cursor + 1) + 1;
        break;
    }
publish_cursor:
    w_u32(0x800AE120, cursor);
    return cursor;
}

uint32 gcl_apply_operator(uint32 operation, uint32 left, uint32 right)
{
    FUNCTION_MARKER(0x800212EC, "SLUS_005.94");
    switch (operation)
    {
    case 1:
        return 0 - right;
    case 2:
        return right == 0;
    case 3:
        return ~right;
    case 4:
        return left + right;
    case 5:
        return left - right;
    case 6:
        return left * right;
    case 7:
    case 8:
        if (!right)
        {
            trap(7);
            if (operation == 8)
                return left;
            return (sint32)left < 0 ? 1 : 0xFFFFFFFF;
        }
        if (left == 0x80000000 && right == 0xFFFFFFFF)
        {
            trap(6);
            return operation == 7 ? 0x80000000 : 0;
        }
        if (operation == 7)
            return (uint32)((sint32)left / (sint32)right);
        return (uint32)((sint32)left % (sint32)right);
    case 9:
        return left == right;
    case 10:
        return left != right;
    case 11:
        return (sint32)left < (sint32)right;
    case 12:
        return (sint32)left <= (sint32)right;
    case 13:
        return (sint32)left > (sint32)right;
    case 14:
        return (sint32)left >= (sint32)right;
    case 15:
        return left | right;
    case 16:
        return left & right;
    case 17:
        return left ^ right;
    case 18:
        return left != 0 || right != 0;
    case 19:
        return left != 0 && right != 0;
    default:
        return 0;
    }
}

uint32 gcl_assign_variable(uint32 definition_address, uint32 value)
{
    uint32 first;
    uint32 second;
    uint32 third;
    uint32 fourth;
    uint32 definition;
    uint32 address;
    uint32 mask;
    uint32 previous;

    FUNCTION_MARKER(0x8002289C, "SLUS_005.94");
    first = r_u8(definition_address);
    second = r_u8(definition_address + 1);
    third = r_u8(definition_address + 2);
    fourth = r_u8(definition_address + 3);
    definition = (first << 24) | (second << 16) | (third << 8) | fourth;
    address = (definition & 0xF00000) == 0x800000 ? 0x800B7518 : 0x800B6448;
    address += definition & 0xFFFF;
    switch ((definition >> 24) & 15)
    {
    case 1:
    case 6:
    case 8:
        w_u16(address, value);
        break;
    case 2:
    case 3:
        w_u8(address, value);
        break;
    case 4:
        mask = 1 << ((definition >> 16) & 15);
        previous = r_u8(address);
        if (value)
            previous |= mask;
        else
            previous &= ~mask;
        w_u8(address, previous);
        break;
    }
    return definition_address + 4;
}

uint32 register_resource_loader(uint32 extension, uint32 callback_address)
{
    uint32 index = extension - 'a';
    uint32 offset;

    FUNCTION_MARKER(0x800156EC, "SLUS_005.94");
    if (index >= 26)
        report_assertion(0x800ADA6C, 288);
    offset = index << 2;
    w_u32(0x800AF600 + offset, callback_address);
    return offset;
}

uint32 gcl_load_selected_script(uint32 data_address, uint32 key)
{
    FUNCTION_MARKER(0x80020A04, "SLUS_005.94");
    if (key == r_u32(0x800AE110))
        gcl_load_script(data_address);
    return 1;
}

uint32 gcl_select_scenario(uint32 demo)
{
    uint32 key;

    FUNCTION_MARKER(0x80020A2C, "SLUS_005.94");
    key = demo == 1 ? 0x6A242 : 0x6EA54;
    w_u32(0x800AE110, key);
    return key;
}

uint32 gcl_start(void)
{
    FUNCTION_MARKER(0x80020A50, "SLUS_005.94");
    gcl_initialize_parser();
    gcl_initialize_variables();
    gcl_initialize_basic_commands();
    register_resource_loader('g', 0x80020A04);
    return gcl_select_scenario(0);
}

uint32 gcl_convert_procedure_index(uint32 records_address)
{
    uint32 cursor = records_address;
    uint32 entry;
    uint32 first;
    uint32 second;

    FUNCTION_MARKER(0x80020BA8, "SLUS_005.94");
    entry = r_u32(cursor);
    while (entry)
    {
        first = r_u8(cursor);
        second = r_u8(cursor + 1);
        w_u16(cursor, (first << 8) | second);
        first = r_u8(cursor + 2);
        second = r_u8(cursor + 3);
        w_u16(cursor + 2, (first << 8) | second);
        cursor += 4;
        entry = r_u32(cursor);
    }
    return cursor + 4;
}

void font_set_bank(uint32 bank, uint32 glyphs_address)
{
    FUNCTION_MARKER(0x800471D4, "SLUS_005.94");
    w_u32(0x800A0EB4 + (bank << 2), glyphs_address);
}

uint32 gcl_load_script(uint32 data_address)
{
    uint32 first;
    uint32 second;
    uint32 third;
    uint32 fourth;
    uint32 script_offset;
    uint32 procedure_base;
    uint32 block_address;
    uint32 script_address;
    uint32 font_offset;

    FUNCTION_MARKER(0x80020E00, "SLUS_005.94");
    first = r_u8(data_address);
    second = r_u8(data_address + 1);
    third = r_u8(data_address + 2);
    fourth = r_u8(data_address + 3);
    w_u32(0x800B6398, data_address + 4);
    script_offset = (first << 24) | (second << 16) | (third << 8) | fourth;
    procedure_base = gcl_convert_procedure_index(data_address + 4);
    block_address = r_u32(0x800B6398);
    w_u32(0x800B639C, procedure_base);
    block_address += script_offset;
    script_address = block_address + 4;
    w_u32(0x800B63A0, script_address);
    first = r_u8(block_address);
    second = r_u8(block_address + 1);
    third = r_u8(block_address + 2);
    fourth = r_u8(block_address + 3);
    font_offset = (first << 24) | (second << 16) | (third << 8) | fourth;
    font_set_bank(2, script_address + font_offset + 4);
    return 0;
}

uint32 gcl_reset_argument_stack(void)
{
    FUNCTION_MARKER(0x8002174C, "SLUS_005.94");
    w_u32(0x800AE118, 0x800B63A8);
    return 0x800B63A8;
}

uint32 gcl_reset_parameter_stack(void)
{
    FUNCTION_MARKER(0x800218AC, "SLUS_005.94");
    w_u32(0x800AE11C, 0x800B6428);
    return 0x800B6428;
}

uint32 gcl_initialize_parser(void)
{
    FUNCTION_MARKER(0x80021BD0, "SLUS_005.94");
    gcl_reset_argument_stack();
    return gcl_reset_parameter_stack();
}

uint32 gcl_register_command_list(uint32 list_address)
{
    uint32 previous;

    FUNCTION_MARKER(0x80020AA0, "SLUS_005.94");
    previous = r_u32(0x800ADB18);
    w_u32(0x800ADB18, list_address);
    w_u32(list_address, previous);
    return 0;
}

uint32 gcl_initialize_basic_commands(void)
{
    FUNCTION_MARKER(0x800212C4, "SLUS_005.94");
    return gcl_register_command_list(0x8009FBE4);
}

uint32 gcl_initialize_variables(void)
{
    sint32 saved_flags;
    sint32 saved_mode;
    void *variables;

    FUNCTION_MARKER(0x800223A0, "SLUS_005.94");
    saved_flags = r_s16(0x800B751C);
    saved_mode = r_s16(0x800B751A);
    variables = psx_addr(0x800B6448, 2048);
    if (!variables)
        abort();
    memset(variables, 0, 2048);
    variables = psx_addr(0x800B7518, 190);
    if (!variables)
        abort();
    memset(variables, 0, 190);
    w_u16(0x800B751A, saved_mode);
    w_u16(0x800B751C, saved_flags);
    return 0x800B7518;
}

uint32 gcl_push_arguments(XportMemoryRef arguments)
{
    GCL_ARGUMENTS *native_arguments = (GCL_ARGUMENTS *)arguments.host_pointer;
    XportMemoryRef values;
    uint32 count;
    uint32 remaining;
    uint32 offset;
    uint32 previous_stack;
    uint32 slot;
    uint32 value;

    FUNCTION_MARKER(0x80021760, "SLUS_005.94");
    if (arguments.kind == XPORT_MEMORY_REF_GUEST)
    {
        if (!arguments.guest_address)
            return 0;
        count = r_u16(arguments.guest_address);
        values = xport_guest_ref(r_u32(arguments.guest_address + 4));
    }
    else
    {
        if (!native_arguments)
            return 0;
        count = native_arguments->count;
        values = native_arguments->values;
    }
    previous_stack = r_u32(0x800AE118);
    remaining = count;
    offset = (count << 2) - 4;
    while (remaining)
    {
        slot = r_u32(0x800AE118);
        --remaining;
        w_u32(0x800AE118, slot + 4);
        if (values.kind == XPORT_MEMORY_REF_GUEST)
            value = r_u32(values.guest_address + offset);
        else
        {
            if (!values.host_pointer)
                abort();
            value = xport_load_le32((const uint8 *)values.host_pointer + offset);
        }
        offset -= 4;
        w_u32(slot, value);
    }
    slot = r_u32(0x800AE118);
    if (arguments.kind == XPORT_MEMORY_REF_GUEST)
        count = r_u16(arguments.guest_address);
    else
        count = native_arguments->count;
    w_u32(0x800AE118, slot + 4);
    w_u32(slot, count);
    if (r_u32(0x800AE118) > 0x800B6428)
        report_assertion(0x800ADB34, 121);
    return previous_stack;
}

void gcl_restore_argument_stack(uint32 stack_address)
{
    FUNCTION_MARKER(0x80021810, "SLUS_005.94");
    if (stack_address)
        w_u32(0x800AE118, stack_address);
}

uint32 gcl_find_procedure(uint32 procedure)
{
    uint32 record_address;
    uint32 entry;
    uint32 offset;
    uint32 base;

    FUNCTION_MARKER(0x80020C04, "SLUS_005.94");
    record_address = r_u32(0x800B6398);
    entry = r_u32(record_address);
    while (entry)
    {
        if (r_u16(record_address) == procedure)
        {
            offset = r_u16(record_address + 2);
            base = r_u32(0x800B639C);
            return base + offset;
        }
        record_address += 4;
        entry = r_u32(record_address);
    }
    (void)preserve_result(0);
    w_u32(1, 0);
    return 0;
}

uint32 gcl_exec_procedure_unconditionally(uint32 procedure, XportMemoryRef arguments)
{
    uint32 code_address;

    FUNCTION_MARKER(0x80020C8C, "SLUS_005.94");
    code_address = gcl_find_procedure(procedure) + 3;
    return gcl_execute_block(code_address, arguments);
}

uint32 gcl_execute_main(void)
{
    uint32 code_address;

    FUNCTION_MARKER(0x80020FE8, "SLUS_005.94");
    code_address = r_u32(0x800B63A0);
    if (r_u8(code_address) != 0x40)
    {
        (void)preserve_result(0x40);
        w_u32(1, 0);
    }
    return gcl_execute_block(code_address + 3, xport_guest_ref(0x800ADB1C));
}

uint32 release_character_control(uint32 control_address)
{
    uint32 enabled;

    FUNCTION_MARKER(0x80027600, "SLUS_005.94");
    enabled = r_u16(control_address + 0x30);
    if (enabled)
        return dequeue_control(control_address, enabled);
    return enabled;
}

uint32 release_character_object(uint32 objects_address, uint32 incoming_result)
{
    uint32 object_address;
    uint32 result;

    FUNCTION_MARKER(0x80036BE0, "SLUS_005.94");
    object_address = r_u32(objects_address);
    if (!object_address)
        return incoming_result;
    result = graphics_dequeue_object(object_address);
    return graphics_destroy_object(object_address, result);
}

uint32 character_destroy(uint32 actor_address)
{
    uint32 result;
    uint32 primitive_address;
    uint32 code;

    FUNCTION_MARKER(0x80035EB0, "SLUS_005.94");
    result = release_character_control(actor_address + 0x20);
    release_character_object(actor_address + 0x9C, result);
    primitive_address = r_u32(actor_address + 0x15C);
    if (primitive_address)
    {
        graphics_dequeue_primitive(primitive_address);
        graphics_free_primitive(primitive_address);
    }
    if (r_u8(actor_address + 0x112) != 2)
        return 2;
    code = r_u32(actor_address + 0x120);
    if (!code)
        return 2;
    if ((sint32)code < 0)
        return gcl_execute_block(code, xport_guest_ref(0));
    return gcl_exec_procedure_ref(code, xport_guest_ref(0));
}

uint32 gcl_dispatch_trigger(uint32 trigger_address, uint32 event_address, uint32 argument, uint32 second_argument)
{
    uint32 event_value;
    uint32 event_identifier;
    sint32 x;
    sint32 y;
    sint32 z;
    sint32 delay;
    uint32 flags;
    uint32 code;
    uint8 values[28];
    GCL_ARGUMENTS arguments;

    FUNCTION_MARKER(0x8002B0B8, "SLUS_005.94");
    event_value = r_u16(event_address + 4);
    event_identifier = r_u16(event_address);
    x = r_s16(event_address + 0x14);
    y = r_s16(event_address + 0x16);
    z = r_s16(event_address + 0x18);
    arguments.count = 7;
    arguments.values = xport_host_ref(values);
    delay = r_s32(trigger_address + 0x10);
    xport_store_le32(values + 8, argument);
    xport_store_le32(values + 24, second_argument);
    xport_store_le32(values, event_value);
    xport_store_le32(values + 4, event_identifier);
    xport_store_le32(values + 12, x);
    xport_store_le32(values + 16, y);
    xport_store_le32(values + 20, z);
    if (delay)
    {
        code = r_u32(trigger_address + 0x14);
        return gcl_schedule_code(code, xport_host_ref(&arguments), delay);
    }
    flags = r_u8(trigger_address + 0xB);
    code = r_u32(trigger_address + 0x14);
    if (flags & 0x80)
        return gcl_exec_procedure_ref(code, xport_host_ref(&arguments));
    return gcl_execute_block(code, xport_host_ref(&arguments));
}

uint32 gcl_update_delayed_code(uint32 actor_address)
{
    uint32 remaining;
    uint32 code;

    FUNCTION_MARKER(0x8003509C, "SLUS_005.94");
    if (!r_u32(actor_address + 0x30) && r_u32(0x800ADB4C))
        return request_actor_destruction(actor_address);
    remaining = r_u32(actor_address + 0x2C) - 1;
    w_u32(actor_address + 0x2C, remaining);
    if ((sint32)remaining > 0)
        return remaining;
    code = r_u32(actor_address + 0x20);
    if ((sint32)code < 0)
        gcl_execute_block(code, xport_guest_ref(actor_address + 0x24));
    else
        gcl_exec_procedure_ref(code, xport_guest_ref(actor_address + 0x24));
    return request_actor_destruction(actor_address);
}

uint32 gcl_schedule_code(uint32 code, XportMemoryRef arguments, sint32 delay)
{
    const GCL_ARGUMENTS *native_arguments = arguments.host_pointer;
    XportMemoryRef values;
    uint32 actor_address;
    uint32 destination_address;
    uint32 count;
    uint32 offset;
    uint32 value;
    uint32 remaining = (uint32)delay;

    FUNCTION_MARKER(0x8003512C, "SLUS_005.94");
    actor_address = actor_new(6, 0x54);
    if (!actor_address)
        return 0;
    destination_address = actor_address + 0x34;
    if ((arguments.kind == XPORT_MEMORY_REF_GUEST && !arguments.guest_address) ||
        (arguments.kind != XPORT_MEMORY_REF_GUEST && !native_arguments))
    {
        w_u16(actor_address + 0x24, 0);
    }
    else
    {
        if (arguments.kind == XPORT_MEMORY_REF_GUEST)
            values = xport_guest_ref(r_u32(arguments.guest_address + 4));
        else
            values = native_arguments->values;
        w_u32(actor_address + 0x28, destination_address);
        if (arguments.kind == XPORT_MEMORY_REF_GUEST)
            count = r_u16(arguments.guest_address);
        else
            count = native_arguments->count;
        w_u16(actor_address + 0x24, count);
        offset = 0;
        while (count)
        {
            if (values.kind == XPORT_MEMORY_REF_GUEST)
                value = r_u32(values.guest_address + offset);
            else
            {
                if (!values.host_pointer)
                    abort();
                value = xport_load_le32((const uint8 *)values.host_pointer + offset);
            }
            --count;
            w_u32(destination_address + offset, value);
            offset += 4;
        }
    }
    if (delay < 0)
    {
        w_u32(actor_address + 0x30, 1);
        remaining = 0 - remaining;
    }
    else
    {
        w_u32(actor_address + 0x30, 0);
    }
    w_u32(actor_address + 0x2C, remaining);
    w_u32(actor_address + 0x20, code);
    actor_set_named(actor_address, 0x8003509C, 0, 0x800ADBD4);
    return actor_address;
}

uint32 gcl_execute_block(uint32 code_address, XportMemoryRef arguments)
{
    uint32 previous_stack;
    uint32 opcode;
    uint32 result;
    uint32 first;
    uint32 second;
    uint32 ignored_value;

    FUNCTION_MARKER(0x80020EC0, "SLUS_005.94");
    previous_stack = gcl_push_arguments(arguments);
    result = previous_stack;
    while (code_address)
    {
        opcode = r_u8(code_address);
        switch (opcode)
        {
        case 0:
            gcl_restore_argument_stack(previous_stack);
            return 0;
        case 0x30:
            gcl_evaluate_expression(code_address + 2, xport_host_ref(&ignored_value));
            ++code_address;
            result = r_u8(code_address);
            code_address += result;
            break;
        case 0x60:
            result = gcl_execute_command(code_address + 3);
            if (result == 1)
                return 1;
            ++code_address;
            first = r_u8(code_address);
            second = r_u8(code_address + 1);
            result = (uint32)(sint32)(sint16)((first << 8) | second);
            code_address += result;
            break;
        case 0x70:
            gcl_call_procedure(code_address + 2);
            ++code_address;
            result = r_u8(code_address);
            code_address += result;
            break;
        default:
            r_u8(code_address);
            result = opcode < 0x61 ? 0x30 : 0x70;
            (void)preserve_result(result);
            w_u32(1, 0);
            break;
        }
    }
    (void)preserve_result(result);
    w_u32(1, 0);
    return 1;
}

uint32 gcl_exec_procedure_ref(uint32 procedure, XportMemoryRef arguments)
{
    uint32 cancel;
    uint32 code_address;

    FUNCTION_MARKER(0x80020CC0, "SLUS_005.94");
    cancel = r_u32(0x800ADB48);
    if (!cancel)
        cancel = r_u32(0x800AE1D0) & 0x2000;
    if (cancel)
    {
        (void)preserve_result(cancel);
        return 0;
    }
    code_address = gcl_find_procedure(procedure) + 3;
    return gcl_execute_block(code_address, arguments);
}

uint32 gcl_exec_procedure(uint32 procedure, uint32 count, const uint32 *values)
{
    GCL_ARGUMENTS arguments;

    if (!count && !values)
        return gcl_exec_procedure_ref(procedure, xport_host_ref(NULL));
    arguments.count = (uint16)count;
    arguments.values = xport_host_ref((void *)values);
    return gcl_exec_procedure_ref(procedure, xport_host_ref(&arguments));
}

uint32 report_assertion(uint32 file_name_address, uint32 line)
{
    FUNCTION_MARKER(0x80015A10, "SLUS_005.94");
    (void)line;
    (void)preserve_result(file_name_address);
    abort();
}

uint32 gcl_push_parameter_end(uint32 end_address)
{
    uint32 slot;

    FUNCTION_MARKER(0x800218C0, "SLUS_005.94");
    slot = r_u32(0x800AE11C);
    w_u32(0x800AE11C, slot + 4);
    w_u32(slot, end_address);
    if (r_u32(0x800AE11C) > 0x800B6448)
        return report_assertion(0x800ADB34, 155);
    return 0;
}

uint32 gcl_pop_parameter_end(void)
{
    uint32 stack_address;

    FUNCTION_MARKER(0x80021910, "SLUS_005.94");
    stack_address = r_u32(0x800AE11C) - 4;
    w_u32(0x800AE11C, stack_address);
    if (stack_address < 0x800B6428)
        return report_assertion(0x800ADB34, 161);
    return 0;
}

void gcl_set_context(uint32 context_address)
{
    FUNCTION_MARKER(0x8002156C, "SLUS_005.94");
    w_u32(0x800AE120, context_address);
}

uint32 gcl_find_command(uint32 command)
{
    uint32 list_address;
    uint32 record_address;
    uint32 code;
    sint32 remaining;

    FUNCTION_MARKER(0x80020AB4, "SLUS_005.94");
    list_address = r_u32(0x800ADB18);
    while (list_address)
    {
        remaining = r_s32(list_address + 4);
        record_address = r_u32(list_address + 8);
        while (remaining > 0)
        {
            code = r_u16(record_address);
            --remaining;
            if (code == command)
                return record_address;
            record_address += 8;
        }
        list_address = r_u32(list_address);
    }
    (void)preserve_result(0);
    w_u32(1, 0);
    return 0;
}

uint32 reset_ui_text(void)
{
    FUNCTION_MARKER(0x8003AE9C, "SLUS_005.94");
    w_u32(0x800A0A44, 0x64808080);
    w_u32(0x800A0A40, 0);
    return 0x64808080;
}

uint32 font_load_tables(void)
{
    uint32 key;
    uint32 font_address;
    uint32 ruby_address;
    uint32 metrics_address;
    uint32 bitmap_address;
    uint32 source_tail;
    uint32 first;
    uint32 second;
    uint32 third;
    uint32 fourth;
    uint32 value;
    uint32 result;

    FUNCTION_MARKER(0x800470B0, "SLUS_005.94");
    key = resource_key(0xCA68, 'r');
    font_address = find_resource_buffer(key);
    w_u32(0x800AE2A8, font_address);
    if (!font_address)
        return 0;
    key = resource_key(0xE0E3, 'r');
    ruby_address = find_resource_buffer(key);
    font_address = r_u32(0x800AE2A8);
    w_u32(0x800ADE34, ruby_address);
    first = r_u8(font_address);
    second = r_u8(font_address + 1);
    third = r_u8(font_address + 2);
    fourth = r_u8(font_address + 3);
    value = (first << 24) | (second << 16) | (third << 8) | fourth;
    w_u32(font_address, value);
    font_address = r_u32(0x800AE2A8);
    first = r_u8(font_address + 4);
    second = r_u8(font_address + 5);
    third = r_u8(font_address + 6);
    fourth = r_u8(font_address + 7);
    metrics_address = font_address + 8;
    value = (first << 24) | (second << 16) | (third << 8) | fourth;
    w_u32(font_address + 4, value);
    w_u32(0x800ADE28, metrics_address);
    bitmap_address = font_address + r_u32(font_address);
    w_u32(0x800ADE2C, bitmap_address);
    result = font_address + r_u32(font_address + 4);
    w_u32(0x800A0EB4, result);
    if (metrics_address >= bitmap_address)
        return result;
    source_tail = font_address + 11;
    do
    {
        first = r_u8(metrics_address);
        second = r_u8(source_tail - 2);
        third = r_u8(source_tail - 1);
        fourth = r_u8(source_tail);
        value = (first << 24) | (second << 16) | (third << 8) | fourth;
        w_u32(metrics_address, value);
        bitmap_address = r_u32(0x800ADE2C);
        metrics_address += 4;
        result = metrics_address < bitmap_address;
        source_tail += 4;
    } while (result);
    return result;
}

uint32 free_heap2_block(uint32 block_address)
{
    FUNCTION_MARKER(0x800167FC, "SLUS_005.94");
    return free_heap_block(2, block_address);
}

uint32 free_heap_block(uint32 heap_index, uint32 block_address)
{
    uint32 heap_address;
    uint32 record_address;
    uint32 merge_address;
    uint32 merge_count = 0;
    uint32 next_flags;

    FUNCTION_MARKER(0x800164DC, "SLUS_005.94");
    if (heap_index >= 3)
        report_assertion(0x800100E8, 574);
    heap_address = 0x800AFA70 + heap_index * 0x1010;
    if (r_u32(heap_address) & 1)
        report_assertion(0x800100E8, 576);
    record_address = find_heap_block(heap_address, block_address);
    if (!record_address || !r_u32(record_address + 4))
        return report_memory_error(0x800101F8, heap_index, 0);
    w_u32(record_address + 4, 0);
    merge_address = record_address;
    if (record_address == heap_address + 16 || r_u32(record_address - 4))
        merge_address += 8;
    else
        merge_count = 1;
    next_flags = r_u32(record_address + 12);
    if (!next_flags)
        ++merge_count;
    if (merge_count)
        return remove_heap_records(heap_address, merge_address, merge_count);
    return next_flags;
}

uint32 remove_heap_records(uint32 heap_address, uint32 record_address, uint32 count)
{
    uint32 source_address = record_address + (count << 3);
    uint32 displacement = record_address - 16 - heap_address;
    uint32 remaining;
    uint32 first;
    uint32 second;
    uint32 result;

    FUNCTION_MARKER(0x80015BFC, "SLUS_005.94");
    remaining = r_u32(heap_address + 12) - (uint32)((sint32)displacement >> 3) - count;
    while ((sint32)remaining >= 0)
    {
        first = r_u32(source_address);
        second = r_u32(source_address + 4);
        w_u32(record_address, first);
        w_u32(record_address + 4, second);
        record_address += 8;
        --remaining;
        source_address += 8;
    }
    result = r_u32(heap_address + 12) - count;
    w_u32(heap_address + 12, result);
    return result;
}
