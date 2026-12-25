#include "camera.h"
#include "common.h"
#include "psx.h"
#include <stdlib.h>
#include <string.h>

static sint32 camera_native_album_begin(uint32 actor_address);
static void camera_native_album_destroy(uint32 actor_address);
static void camera_native_album_close_editor(uint32 actor_address);

static sint32 camera_native_photo_title_valid(const uint8 *title, uint32 bytes)
{
    static const uint8 prefix[18] = {
        0x82, 0x6C, 0x82, 0x66, 0x82, 0x72, 0x81, 0x40,
        0x82, 0x6F, 0x82, 0x67, 0x82, 0x6E, 0x82, 0x73, 0x82, 0x6E
    };
    uint32 offset;
    uint32 lead;
    uint32 trail;
    uint32 character;

    if (bytes < 23 || bytes > 57 || ((bytes - 23) & 1) ||
        memcmp(title, prefix, sizeof(prefix)) || title[18] != 0x82 || !title[19] ||
        title[20] != 0x82 || !title[21] ||
        title[bytes - 1] != 0)
        return 0;
    if (bytes == 23)
        return title[19] >= 0x4F && title[19] <= 0x50 &&
            title[21] >= 0x4F && title[21] <= 0x58 &&
            (title[19] - 0x4F) * 10 + title[21] - 0x4F >= 1 &&
            (title[19] - 0x4F) * 10 + title[21] - 0x4F <= 17;
    if (title[22] != 0x81 || title[23] != 0x40)
        return 0;
    for (offset = 24; offset + 1 < bytes; offset += 2)
    {
        lead = title[offset];
        trail = title[offset + 1];
        if (lead == 0x81)
        {
            if (trail != 0x40 && trail != 0x46 && trail != 0x48 && trail != 0x49 &&
                trail != 0x6D && trail != 0x6E)
                return 0;
        }
        else if (lead == 0x82)
        {
            character = (trail + 0xE1) & 0xFF;
            if (character && (character < 'A' || character > 'Z') &&
                (character < '0' || character > '9'))
                return 0;
        }
        else
            return 0;
    }
    return 1;
}

static sint32 camera_native_photo_record_valid(const uint8 *record, sint32 bytes)
{
    uint32 title_bytes;

    if (bytes < 16 || xport_load_le32(record) != 1 || xport_load_le32(record + 12) != 16124)
        return 0;
    title_bytes = xport_load_le32(record + 4);
    return title_bytes <= 57 && (uint32)bytes == 16 + title_bytes + 16124 &&
        camera_native_photo_title_valid(record + 16, title_bytes);
}

sint32 camera_save_native_picture(uint32 actor_address, uint32 picture_index)
{
    uint8 encoded[40];
    char title[64];
    uint8 *record;
    uint32 buffer_address;
    uint32 count = 6;
    uint32 index;
    uint32 character;
    uint32 lead;
    uint32 trail;
    uint32 title_bytes;
    uint32 red;
    uint32 green;
    uint32 blue;
    uint32 packed;
    sint32 length;
    sint32 result;

    buffer_address = r_u32(0x800D3254);
    length = r_s32(actor_address + 0x49E8);
    if (!buffer_address || length > 15)
        return -1;
    encoded[0] = 0x82;
    encoded[1] = r_s32(actor_address + 0x4A14) / 10 + 0x4F;
    encoded[2] = 0x82;
    encoded[3] = r_s32(actor_address + 0x4A14) % 10 + 0x4F;
    encoded[4] = 0x81;
    encoded[5] = 0x40;
    for (index = 0; length >= 0 && index <= (uint32)length; ++index)
    {
        character = r_u8(actor_address + 0x49D0 + index);
        lead = 0x81;
        switch (character)
        {
        case ' ': trail = 0x40; break;
        case ':': trail = 0x46; break;
        case '?': trail = 0x48; break;
        case '!': trail = 0x49; break;
        case '[': trail = 0x6D; break;
        case ']': trail = 0x6E; break;
        default: lead = 0x82; trail = character + 0x1F; break;
        }
        encoded[count++] = lead;
        encoded[count++] = trail;
    }
    encoded[count] = 0;
    if (!encoded[1] || !encoded[3])
        return -1;
    sprintf(title, "%s%s%s%s", (const char *)psx_addr(0x800D2C6C, 7),
        (const char *)psx_addr(0x800D2C5C, 3), (const char *)psx_addr(0x800D2EF8, 11),
        (const char *)encoded);
    title_bytes = strlen(title) + 1;
    if (!camera_native_photo_title_valid((const uint8 *)title, title_bytes))
        return -1;
    red = r_u32(actor_address + 0x4A04);
    green = r_u32(actor_address + 0x4A08);
    blue = r_u32(actor_address + 0x4A0C);
    packed = ((blue - 0x80) << 24) | (((green - 0x80) & 0xFF) << 16) |
        (((red - 0x80) & 0xFF) << 8) | r_u8(actor_address + 0x49B8);
    record = (uint8 *)malloc(16 + title_bytes + 16124);
    if (!record)
        return -1;
    xport_store_le32(record, 1);
    xport_store_le32(record + 4, title_bytes);
    xport_store_le32(record + 8, packed);
    xport_store_le32(record + 12, 16124);
    memcpy(record + 16, title, title_bytes);
    memcpy(record + 16 + title_bytes, psx_addr(buffer_address + 260, 16124), 16124);
    memcpy(psx_addr(buffer_address + 4, title_bytes), title, title_bytes);
    w_u32(buffer_address + 256, packed);
    w_u32(0x800ADB6C, 1);
    result = save_record(0x544F4850, picture_index, record, 16 + title_bytes + 16124);
    w_u32(0x800ADB6C, 0);
    free(record);
    return result;
}

sint32 camera_read_native_picture(uint32 picture_index)
{
    uint8 *record;
    uint32 title_bytes;
    uint32 buffer_address;
    sint32 bytes;
    sint32 result = -1;

    record = (uint8 *)malloc(16197);
    if (!record)
        return -1;
    w_u32(0x800ADB6C, 1);
    bytes = load_record(0x544F4850, picture_index, record, 16197);
    if (bytes == 0)
    {
        result = 0;
        goto finished;
    }
    if (!camera_native_photo_record_valid(record, bytes))
        goto finished;
    title_bytes = xport_load_le32(record + 4);
    buffer_address = allocate_heap_block(2, 16384);
    if (!buffer_address)
        goto finished;
    function_80016768(buffer_address, 16384);
    memcpy(psx_addr(buffer_address + 4, title_bytes), record + 16, title_bytes);
    w_u32(buffer_address + 256, xport_load_le32(record + 8));
    memcpy(psx_addr(buffer_address + 260, 16124), record + 16 + title_bytes, 16124);
    w_u32(0x800D3250, buffer_address);
    w_u32(0x800D3254, buffer_address);
    result = 1;
finished:
    w_u32(0x800ADB6C, 0);
    free(record);
    return result;
}







/* Native directory panel region of the save dialog */


/* Native card panel region of the save dialog */






uint32 camera_expand_picture_stream(uint32 unused_argument, uint32 output_address)
{
    uint32 source_address;
    uint32 header;
    uint32 first;
    uint32 second;
    uint32 input_index;
    uint32 output_count;
    uint32 value;
    sint32 input_limit;
    sint32 padding_count;
    sint32 index;

    FUNCTION_MARKER(0x800C6308, "camera");
    (void)unused_argument;
    source_address = r_u32(0x800D3250);
    first = r_u8(source_address);
    second = r_u8(source_address + 1);
    header = second | (first << 8);
    w_u16(output_address, header);
    output_address += 2;
    w_u16(output_address, 0x3800);
    output_address += 2;
    source_address = r_u32(0x800D3250);
    first = r_u8(source_address + 2);
    second = r_u8(source_address + 3);
    w_u16(output_address, second | (first << 8));
    input_limit = (sint32)(sint16)header * 4;
    input_index = 4;
    output_count = 1;
    for (;;)
    {
        output_address += 2;
        if ((sint32)input_index >= input_limit)
        {
            break;
        }
        source_address = r_u32(0x800D3250);
        first = r_u8(source_address + input_index);
        if (first & 0x80)
        {
            ++input_index;
            ++output_count;
            second = r_u8(source_address + input_index);
            value = (second + ((first & 1) << 8) - 0x100) & 0x3FF;
            w_u16(output_address, (((first >> 1) & 0x3F) << 10) | value);
        }
        else if (first == 0x0F)
        {
            w_u16(output_address, 0xFE00);
            source_address = r_u32(0x800D3250);
            ++input_index;
            second = r_u8(source_address + input_index);
            output_address += 2;
            if (second == 0x0F)
            {
                ++output_count;
                break;
            }
            ++input_index;
            output_count += 2;
            value = r_u8(source_address + input_index);
            w_u16(output_address, value | (second << 8));
        }
        else
        {
            value = ((first & 0x0F) - 8) & 0x3FF;
            w_u16(output_address, value | ((first >> 4) << 10));
            ++output_count;
        }
        ++input_index;
    }
    padding_count = (sint32)(sint16)header * 2 - (sint32)(sint16)output_count;
    for (index = 0; index < padding_count; ++index)
    {
        w_u16(output_address, 0xFE00);
        output_address += 2;
    }
    return diagnostic_print(0x800D26AC, output_address);
}

uint32 camera_initialize_picture_quads(uint32 actor_address)
{
    uint32 texture_page;
    uint32 red;
    uint32 green;
    uint32 blue;

    FUNCTION_MARKER(0x800C64AC, "camera");
    w_u8(actor_address + 0x3F, 9);
    w_u8(actor_address + 0x43, 0x2C);
    w_u8(actor_address + 0x48, 0);
    w_u8(actor_address + 0x49, 0);
    w_u8(actor_address + 0x50, 0x90);
    w_u8(actor_address + 0x51, 0);
    w_u8(actor_address + 0x58, 0);
    w_u8(actor_address + 0x59, 0xB0);
    w_u8(actor_address + 0x60, 0x90);
    w_u8(actor_address + 0x61, 0xB0);
    texture_page = getTPage(2, 0, 0, 0x100);
    w_u16(actor_address + 0x52, texture_page);
    w_u16(actor_address + 0x44, -0x90);
    w_u16(actor_address + 0x54, -0x90);
    red = r_u32(actor_address + 0x49EC);
    green = r_u32(actor_address + 0x49F0);
    blue = r_u32(actor_address + 0x49F4);
    w_u16(actor_address + 0x46, -0x5A);
    w_u16(actor_address + 0x4C, 0);
    w_u16(actor_address + 0x4E, -0x5A);
    w_u16(actor_address + 0x56, 0x56);
    w_u16(actor_address + 0x5C, 0);
    w_u16(actor_address + 0x5E, 0x56);
    w_u8(actor_address + 0x40, red);
    w_u8(actor_address + 0x41, green);
    w_u8(actor_address + 0x42, blue);
    SetSemiTrans(psx_addr(actor_address + 0x3C, 8), 0);
    w_u32(actor_address + 0x6CC, 0x800);
    w_u8(actor_address + 0x67, 9);
    w_u8(actor_address + 0x6B, 0x2C);
    w_u8(actor_address + 0x70, 0x10);
    w_u8(actor_address + 0x71, 0);
    w_u8(actor_address + 0x78, 0xA0);
    w_u8(actor_address + 0x79, 0);
    w_u8(actor_address + 0x80, 0x10);
    w_u8(actor_address + 0x81, 0xB0);
    w_u8(actor_address + 0x88, 0xA0);
    w_u8(actor_address + 0x89, 0xB0);
    texture_page = getTPage(2, 0, 0x80, 0x100);
    red = r_u32(actor_address + 0x49EC);
    green = r_u32(actor_address + 0x49F0);
    blue = r_u32(actor_address + 0x49F4);
    w_u16(actor_address + 0x7A, texture_page);
    w_u16(actor_address + 0x6C, 0);
    w_u16(actor_address + 0x6E, -0x5A);
    w_u16(actor_address + 0x74, 0x90);
    w_u16(actor_address + 0x76, -0x5A);
    w_u16(actor_address + 0x7C, 0);
    w_u16(actor_address + 0x7E, 0x56);
    w_u16(actor_address + 0x84, 0x90);
    w_u16(actor_address + 0x86, 0x56);
    w_u8(actor_address + 0x68, red);
    w_u8(actor_address + 0x69, green);
    w_u8(actor_address + 0x6A, blue);
    SetSemiTrans(psx_addr(actor_address + 0x64, 8), 0);
    w_u32(actor_address + 0x6D0, 0x800);
    return 0x2C;
}

uint32 camera_copy_display_packets(uint32 actor_address)
{
    static const uint32 source_offsets[3] = {0x3C, 0xDC, 0x244};
    static const uint32 depth_offsets[3] = {0x6CC, 0x6DC, 0x700};
    static const uint32 counts[3] = {4, 9, 29};
    uint32 group;
    uint32 packet_index;
    uint32 chunk;
    uint32 buffer_index;
    uint32 primitive_address;
    uint32 source_address;
    uint32 destination_address;
    uint32 word0;
    uint32 word1;
    uint32 word2;
    uint32 word3;
    uint32 depth;

    FUNCTION_MARKER(0x800C664C, "camera");
    for (group = 0; group < 3; ++group)
    {
        source_address = actor_address + source_offsets[group];
        buffer_index = r_u32(0x800AE0A0);
        primitive_address = r_u32(actor_address + 0x30 + group * 4);
        destination_address = r_u32(primitive_address + (buffer_index << 2) + 0x40);
        for (packet_index = 0; packet_index < counts[group]; ++packet_index)
        {
            for (chunk = 0; chunk < 0x20; chunk += 0x10)
            {
                word0 = r_u32(source_address + chunk);
                word1 = r_u32(source_address + chunk + 4);
                word2 = r_u32(source_address + chunk + 8);
                word3 = r_u32(source_address + chunk + 0x0C);
                w_u32(destination_address + chunk, word0);
                w_u32(destination_address + chunk + 4, word1);
                w_u32(destination_address + chunk + 8, word2);
                w_u32(destination_address + chunk + 0x0C, word3);
            }
            word0 = r_u32(source_address + 0x20);
            word1 = r_u32(source_address + 0x24);
            w_u32(destination_address + 0x20, word0);
            w_u32(destination_address + 0x24, word1);
            source_address += 0x28;
            depth = r_u16(actor_address + depth_offsets[group] + packet_index * 4);
            w_u16(destination_address, depth);
            destination_address += 0x28;
        }
    }
    return 0;
}

uint32 camera_load_texture(uint32 unused_argument, uint32 selection)
{
    uint32 record_address;
    uint32 bytes;
    uint32 texture_hash;
    uint32 sector;
    uint32 data_address;
    uint32 texture_address;

    FUNCTION_MARKER(0x800C6808, "camera");
    (void)unused_argument;
    record_address = 0x800C5980 + selection * 12;
    bytes = r_u32(record_address + 8);
    texture_hash = r_u32(record_address);
    sector = r_u32(record_address + 4);
    data_address = allocate_heap2_block(bytes);
    load_briefing_archive_extent(sector, bytes, data_address);
    diagnostic_print(0x800D26B8);
    texture_address = find_texture(texture_hash);
    if (r_u16(texture_address))
    {
        w_u16(texture_address, 0);
        diagnostic_print(0x800D26CC);
    }
    else
    {
        diagnostic_print(0x800D26F4);
    }
    load_texture(data_address, texture_hash);
    diagnostic_print(0x800D270C);
    free_heap2_block(data_address);
    return texture_hash;
}

uint32 camera_initialize_frame_quads(uint32 actor_address)
{
    uint32 red;
    uint32 green;
    uint32 blue;
    uint32 selection;
    uint32 texture_hash;
    uint32 texture_address;
    uint32 left;
    uint32 width;
    uint32 top;
    uint32 height;
    uint32 right;
    uint32 bottom;
    uint32 result;

    FUNCTION_MARKER(0x800C691C, "camera");
    w_u16(actor_address + 0x9C, 0x7F);
    w_u16(actor_address + 0xAC, 0x7F);
    red = r_u32(actor_address + 0x49EC);
    green = r_u32(actor_address + 0x49F0);
    w_u16(actor_address + 0x94, -0x7F);
    w_u16(actor_address + 0xA4, -0x7F);
    selection = r_u32(actor_address + 0x49B8);
    w_u16(actor_address + 0x96, -0x52);
    w_u16(actor_address + 0x9E, -0x52);
    w_u16(actor_address + 0xA6, 0x4E);
    w_u16(actor_address + 0xAE, 0x4E);
    blue = r_u32(actor_address + 0x49F4);
    w_u8(actor_address + 0x8F, 9);
    w_u8(actor_address + 0x93, 0x2C);
    w_u8(actor_address + 0x90, red);
    w_u8(actor_address + 0x91, green);
    w_u8(actor_address + 0x92, blue);
    texture_hash = camera_load_texture(actor_address, selection - 1);
    texture_address = find_texture(texture_hash);
    left = r_u8(texture_address + 8);
    width = r_u8(texture_address + 0x0A);
    top = r_u8(texture_address + 9);
    height = r_u8(texture_address + 0x0B);
    right = left + width + 1;
    w_u8(actor_address + 0x99, top);
    w_u8(actor_address + 0xA1, top);
    bottom = top + height + 1;
    w_u8(actor_address + 0x98, left);
    w_u8(actor_address + 0xA0, right);
    w_u8(actor_address + 0xA8, left);
    w_u8(actor_address + 0xA9, bottom);
    w_u8(actor_address + 0xB0, right);
    w_u8(actor_address + 0xB1, bottom);
    w_u16(actor_address + 0xA2, r_u16(texture_address + 4));
    w_u16(actor_address + 0x9A, r_u16(texture_address + 6));
    SetSemiTrans(psx_addr(actor_address + 0x8C, 8), 1);
    w_u32(actor_address + 0x6D4, 0x600);
    w_u16(actor_address + 0xBE, -0x70);
    w_u16(actor_address + 0xC6, -0x70);
    w_u8(actor_address + 0xB7, 9);
    w_u8(actor_address + 0xBB, 0x2C);
    w_u8(actor_address + 0xB8, 0);
    w_u8(actor_address + 0xB9, 0);
    w_u8(actor_address + 0xBA, 0);
    w_u16(actor_address + 0xBC, -0xA0);
    w_u16(actor_address + 0xC4, 0xA0);
    w_u16(actor_address + 0xCC, -0xA0);
    w_u16(actor_address + 0xCE, 0x70);
    w_u16(actor_address + 0xD4, 0xA0);
    w_u16(actor_address + 0xD6, 0x70);
    texture_hash = string_code(0x800D2728);
    texture_address = find_texture(texture_hash);
    left = r_u8(texture_address + 8);
    width = r_u8(texture_address + 0x0A);
    top = r_u8(texture_address + 9);
    height = r_u8(texture_address + 0x0B);
    right = left + width;
    w_u8(actor_address + 0xC1, top);
    w_u8(actor_address + 0xC9, top);
    bottom = top + height;
    w_u8(actor_address + 0xC0, left);
    w_u8(actor_address + 0xC8, right);
    w_u8(actor_address + 0xD0, left);
    w_u8(actor_address + 0xD1, bottom);
    w_u8(actor_address + 0xD8, right);
    w_u8(actor_address + 0xD9, bottom);
    w_u16(actor_address + 0xCA, r_u16(texture_address + 4));
    w_u16(actor_address + 0xC2, r_u16(texture_address + 6));
    /* Preserve the original code-byte result across the SDK boundary */
    result = r_u8(actor_address + 0xBB) | 2;
    SetSemiTrans(psx_addr(actor_address + 0xB4, 8), 1);
    w_u32(actor_address + 0x6D8, 0);
    return result;
}

uint32 camera_initialize_ghost_frame(uint32 actor_address)
{
    uint32 selection;

    FUNCTION_MARKER(0x800C6AE0, "camera");
    diagnostic_print(0x800D2738);
    selection = r_u32(actor_address + 0x49B8);
    diagnostic_print(0x800D2750, selection);
    return camera_initialize_frame_quads(actor_address);
}













uint32 camera_load_picture(uint32 actor_address)
{
    uint32 stream_address;
    uint32 format;
    uint32 number;
    uint32 number_character;
    uint32 name_length;
    uint32 input_offset;
    uint32 character_address;
    uint32 lead;
    uint32 trail;
    uint32 header;
    uint32 red_numerator;
    uint32 green_numerator;
    uint32 blue_numerator;
    uint32 value;
    uint32 red;
    uint32 green;
    uint32 blue;
    PSX_RECT rectangle;

    FUNCTION_MARKER(0x800C6B30, "camera");
    stream_address = r_u32(0x800D3250);
    format = r_u8(stream_address + 7);
    if (format == 0x64)
    {
        diagnostic_print(0x800D2760);
        stream_address = r_u32(0x800D3250);
        number = r_u8(stream_address + 0x31);
        w_u8(actor_address + 0x4A58, 'P');
        w_u8(actor_address + 0x4A59, 'H');
        w_u8(actor_address + 0x4A5B, 'T');
        w_u8(actor_address + 0x4A5D, ' ');
        w_u8(actor_address + 0x4A5A, 'O');
        w_u8(actor_address + 0x4A5C, 'O');
        w_u8(actor_address + 0x4A5E, '0');
        stream_address = r_u32(0x800D3250);
        w_u32(actor_address + 0x49E4, 0);
        w_u32(actor_address + 0x49E8, 0);
        w_u32(actor_address + 0x4A14, number - 0x4F);
        number_character = r_u8(stream_address + 0x31);
    }
    else if (format == 0x66)
    {
        diagnostic_print(0x800D277C);
        stream_address = r_u32(0x800D3250);
        number = r_u8(stream_address + 0x19);
        w_u32(actor_address + 0x4A14, number - 0x4F);
        name_length = 0;
        if (r_u8(stream_address + 0x1C))
        {
            input_offset = 0;
            for (;;)
            {
                stream_address = r_u32(0x800D3250);
                character_address = stream_address + input_offset;
                lead = r_u8(character_address + 0x1C);
                if (lead == 0x81)
                {
                    trail = r_u8(character_address + 0x1D);
                    switch (trail)
                    {
                    case 0x40:
                        w_u8(actor_address + 0x49D0 + name_length, 0x20);
                        break;
                    case 0x46:
                        w_u8(actor_address + 0x49D0 + name_length, 0x3A);
                        break;
                    case 0x48:
                        w_u8(actor_address + 0x49D0 + name_length, 0x3F);
                        break;
                    case 0x49:
                        w_u8(actor_address + 0x49D0 + name_length, 0x21);
                        break;
                    case 0x6D:
                        w_u8(actor_address + 0x49D0 + name_length, 0x5B);
                        break;
                    case 0x6E:
                        w_u8(actor_address + 0x49D0 + name_length, 0x5D);
                        break;
                    default:
                        break;
                    }
                }
                else if (lead == 0x82)
                {
                    trail = r_u8(character_address + 0x1D);
                    w_u8(actor_address + 0x49D0 + name_length, trail + 0xE1);
                }
                input_offset += 2;
                ++name_length;
                if (name_length >= 0x10)
                {
                    name_length = 0x0F;
                    break;
                }
                stream_address = r_u32(0x800D3250);
                if (!r_u8(stream_address + input_offset + 0x1C))
                {
                    break;
                }
            }
        }
        w_u8(actor_address + 0x4A58, 'P');
        w_u8(actor_address + 0x4A59, 'H');
        w_u8(actor_address + 0x4A5B, 'T');
        w_u8(actor_address + 0x4A5D, ' ');
        w_u8(actor_address + 0x4A5A, 'O');
        w_u8(actor_address + 0x4A5C, 'O');
        w_u8(actor_address + 0x4A5E, '0');
        stream_address = r_u32(0x800D3250);
        w_u32(actor_address + 0x49E4, 0);
        w_u32(actor_address + 0x49E8, name_length);
        number_character = r_u8(stream_address + 0x19);
    }
    else
    {
        goto report_metadata;
    }
    w_u8(actor_address + 0x4A60, 0);
    w_u8(actor_address + 0x4A61, ':');
    w_u8(actor_address + 0x4A62, 0);
    w_u8(actor_address + 0x4A5F, number_character + 0xE1);

report_metadata:
    value = r_u32(actor_address + 0x49E8);
    diagnostic_print(0x800D2798, (sint32)value);
    diagnostic_print(0x800D27AC, actor_address + 0x49D0);
    value = r_u32(actor_address + 0x4A14);
    diagnostic_print(0x800D27C0, (sint32)value);
    stream_address = r_u32(0x800D3250);
    w_u32(0x800D3250, stream_address + 0x100);
    header = r_u32(stream_address + 0x100);
    w_u32(0x800D3250, stream_address + 0x104);
    diagnostic_print(0x800D27D0, header);
    w_u32(actor_address + 0x4A04, (header & 0xFF00) >> 8);
    value = r_u32(actor_address + 0x4A04);
    w_u32(actor_address + 0x4A04, value - 0x80);
    value = r_u32(actor_address + 0x4A04);
    red_numerator = (value + 0x64) * 0xFF;
    w_u32(actor_address + 0x4A08, (header >> 16) & 0xFF);
    value = r_u32(actor_address + 0x4A08);
    w_u32(actor_address + 0x4A08, value - 0x80);
    value = r_u32(actor_address + 0x4A08);
    green_numerator = (value + 0x64) * 0xFF;
    w_u32(actor_address + 0x4A0C, header >> 24);
    value = r_u32(actor_address + 0x4A0C);
    w_u32(actor_address + 0x4A0C, value - 0x80);
    value = r_u32(actor_address + 0x4A0C);
    blue_numerator = (value + 0x64) * 0xFF;
    w_u32(actor_address + 0x49B8, header & 0xFF);
    w_u32(actor_address + 0x49EC, (uint32)((sint32)red_numerator / 200));
    value = r_u32(actor_address + 0x49B8);
    w_u32(actor_address + 0x49F0, (uint32)((sint32)green_numerator / 200));
    w_u32(actor_address + 0x49F4, (uint32)((sint32)blue_numerator / 200));
    diagnostic_print(0x800D27E0, (sint32)value);
    red = r_u32(actor_address + 0x4A04);
    green = r_u32(actor_address + 0x4A08);
    blue = r_u32(actor_address + 0x4A0C);
    diagnostic_print(0x800D27F0, (sint32)red, (sint32)green, (sint32)blue);
    red = r_u32(actor_address + 0x49EC);
    green = r_u32(actor_address + 0x49F0);
    blue = r_u32(actor_address + 0x49F4);
    diagnostic_print(0x800D2808, (sint32)red, (sint32)green, (sint32)blue);
    diagnostic_print(0x800D2824, 0x801B1000);
    camera_expand_picture_stream(actor_address, 0x801B1000);
    rectangle.y = 0x100;
    rectangle.w = 0x120;
    rectangle.x = 0;
    rectangle.h = 0xB0;
    camera_decode_picture(0x801B1000, &rectangle);
    camera_initialize_picture_quads(actor_address);
    value = r_u32(actor_address + 0x49B8);
    if (value)
    {
        return camera_initialize_ghost_frame(actor_address);
    }
    return value;
}

uint32 camera_decode_picture(uint32 input_address, PSX_RECT *rectangle)
{
    sint32 width;
    sint32 height;
    sint32 start_x;
    sint32 start_y;
    sint32 end_x;
    sint32 end_y;
    sint32 current_x;
    sint32 current_y;
    uint32 next_coordinate;
    uint32 input_words;
    uint32 *input;
    uint32 *pixels;

    FUNCTION_MARKER(0x800C61E4, "camera");
    ResetCallback();
    DecDCTReset(0);
    width = (sint16)xport_load_le16(&rectangle->w);
    height = (sint16)xport_load_le16(&rectangle->h);
    start_x = (sint16)xport_load_le16(&rectangle->x);
    start_y = (sint16)xport_load_le16(&rectangle->y);
    xport_store_le16(&rectangle->w, 0x10);
    xport_store_le16(&rectangle->h, 0x10);
    end_x = start_x + width;
    end_y = start_y + height;
    input_words = r_u32(input_address) & 0xFFFF;
    input = (uint32 *)psx_addr(input_address, 4 + input_words * 4);
    DecDCTin(input, 0);
    current_x = (sint16)xport_load_le16(&rectangle->x);
    while (current_x < end_x)
    {
        xport_store_le16(&rectangle->y, (uint32)start_y);
        if (start_y < end_y)
        {
            do
            {
                pixels = (uint32 *)psx_addr(0x80182000, 0x200);
                DecDCTout(pixels, 0x80);
                DecDCToutSync(0);
                LoadImagePSX(rectangle, pixels);
                next_coordinate = xport_load_le16(&rectangle->y) + 0x10;
                xport_store_le16(&rectangle->y, next_coordinate);
                current_y = (sint16)next_coordinate;
            } while (current_y < end_y);
        }
        next_coordinate = xport_load_le16(&rectangle->x) + 0x10;
        xport_store_le16(&rectangle->x, next_coordinate);
        current_x = (sint16)next_coordinate;
    }
    xport_store_le16(&rectangle->x, (uint32)start_x);
    xport_store_le16(&rectangle->y, (uint32)start_y);
    return 0;
}











uint32 camera_create_actor(uint32 unused_argument, uint32 context)
{
    uint32 flags;
    uint32 actor_address;

    FUNCTION_MARKER(0x800D1F7C, "camera");
    (void)unused_argument;
    flags = r_u32(0x800ADB44);
    w_u32(0x800ADB44, flags | 0x004A6000);
    actor_address = actor_new(1, 0x4A6C);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D0F34, 0x800D0FA0, 0x800D2FA0);
    if (camera_load_actor(actor_address, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 camera_write_save_payload(uint32 destination_address)
{
    uint32 counter;
    uint32 used_bytes;
    uint32 bytes;

    FUNCTION_MARKER(0x800CABB8, "camera");
    used_bytes = 0x100;
    counter = r_u16(0x800B75C8);
    w_u16(0x800B75C8, counter + 1);
    for (;;)
    {
        bytes = serialize_game_state(destination_address);
        used_bytes += bytes;
        if ((sint32)(used_bytes + bytes) >= 0x2001)
        {
            return 0;
        }
        destination_address += bytes;
        diagnostic_print(0x800D2C80);
    }
}























void camera_set_label_layout(uint32 layout_address, uint32 x, uint32 y, uint32 texture_page)
{
    FUNCTION_MARKER(0x800CAED0, "camera");
    w_u32(layout_address, x);
    w_u32(layout_address + 4, y);
    w_u32(layout_address + 8, texture_page);
}

uint32 camera_set_label_color(uint32 layout_address, uint32 red, uint32 green, uint32 blue)
{
    FUNCTION_MARKER(0x800CAF38, "camera");
    w_u32(layout_address + 0x0C, red | (green << 8) | (blue << 16) | 0x64000000);
    return 0x64000000;
}

uint32 camera_clear_actor_word_arrays(uint32 actor_address)
{
    sint32 index;
    uint32 address;

    FUNCTION_MARKER(0x800CAFE8, "camera");
    address = actor_address + 0x6D8;
    for (index = 3; index >= 0; --index)
    {
        w_u32(address, 0);
        address -= 4;
    }
    address = actor_address + 0x6FC;
    for (index = 8; index >= 0; --index)
    {
        w_u32(address, 0);
        address -= 4;
    }
    address = actor_address + 0x770;
    for (index = 28; index >= 0; --index)
    {
        w_u32(address, 0);
        address -= 4;
    }
    return (uint32)index;
}

uint32 camera_clear_actor_middle_array(uint32 actor_address)
{
    sint32 index;
    uint32 address;

    FUNCTION_MARKER(0x800CB038, "camera");
    address = actor_address + 0x6FC;
    for (index = 8; index >= 0; --index)
    {
        w_u32(address, 0);
        address -= 4;
    }
    return (uint32)index;
}

uint32 camera_draw_formatted_label(uint32 output_address, uint32 layout_address, uint32 format_address, uint32 second_format_argument)
{
    char text[64];

    FUNCTION_MARKER(0x800CAEE0, "camera");
    /* Validated photo names consume no formatting arguments */
    (void)second_format_argument;
    psx_format_arguments(xport_host_ref(text), xport_guest_ref(format_address),
        xport_guest_ref(0x800A68B0), NULL, NULL);
    camera_emit_label_glyphs(output_address, layout_address, (const uint8 *)text);
    return camera_link_label_draw_mode(output_address, layout_address);
}

uint32 camera_link_label_draw_mode(uint32 output_address, uint32 layout_address)
{
    uint32 packet_address;
    uint32 texture_page;
    uint32 packet_tag;
    uint32 ordering_address;
    uint32 ordering_tag;
    uint32 result;

    FUNCTION_MARKER(0x800CAC9C, "camera");
    packet_address = r_u32(output_address);
    w_u32(output_address, packet_address + 8);
    w_u8(packet_address + 3, 1);
    texture_page = r_u32(layout_address + 8);
    packet_tag = r_u32(packet_address);
    w_u32(packet_address + 4, ((texture_page >> 3) & 0x60) | 0xE100061F);
    ordering_address = r_u32(output_address + 4);
    ordering_tag = r_u32(ordering_address);
    w_u32(packet_address, (packet_tag & 0xFF000000) | (ordering_tag & 0x00FFFFFF));
    ordering_address = r_u32(output_address + 4);
    ordering_tag = r_u32(ordering_address);
    result = (ordering_tag & 0xFF000000) | (packet_address & 0x00FFFFFF);
    w_u32(ordering_address, result);
    return result;
}

uint32 camera_emit_label_glyphs(uint32 output_address, uint32 layout_address, const uint8 *text)
{
    uint32 x;
    uint32 character;
    uint32 ordering_address;
    uint32 color;
    uint32 code;
    uint32 glyph_u;
    uint32 glyph_v;
    uint32 advance;
    uint32 table_address;
    uint32 table_offset;
    uint32 packet_address;
    uint32 first_word;
    uint32 second_word;
    uint32 third_word;
    uint32 packet_tag;
    uint32 y;
    uint32 ordering_tag;

    FUNCTION_MARKER(0x800CAD14, "camera");
    x = r_u32(layout_address);
    character = xport_load_u8(text);
    ordering_address = r_u32(output_address + 4);
    color = r_u32(layout_address + 0x0C);
    while (character)
    {
        code = character | 0x20;
        if (code == 0x20)
        {
            x += 9;
        }
        else
        {
            if (code - 0x30 < 10)
            {
                glyph_u = (code - 0x30) << 3;
                glyph_v = 0xF8;
                advance = 9;
            }
            else if (code - 0x61 < 26)
            {
                glyph_u = (code - 0x61) << 3;
                glyph_v = 0xF2;
                advance = 9;
                if (code == 0x69)
                {
                    x += 3;
                    glyph_u = 0x40;
                    advance = 6;
                }
            }
            else
            {
                table_address = 0x800C605C;
                table_offset = 0;
                while (r_u8(table_address) != code)
                {
                    table_address += 2;
                    table_offset += 8;
                }
                glyph_u = table_offset + 0x50;
                glyph_v = 0xF8;
                advance = 9;
                if (code == 0x21 || code == 0x3A || code == 0x5B || code == 0x5D)
                {
                    x += 3;
                    advance = 6;
                }
            }
            packet_address = r_u32(output_address);
            w_u32(output_address, packet_address + 20);
            first_word = r_u32(0x800D32D0);
            second_word = r_u32(0x800D32D4);
            third_word = r_u32(0x800D32D8);
            w_u32(packet_address, first_word);
            w_u32(packet_address + 4, second_word);
            w_u32(packet_address + 8, third_word);
            first_word = r_u32(0x800D32DC);
            second_word = r_u32(0x800D32E0);
            w_u32(packet_address + 0x0C, first_word);
            w_u32(packet_address + 0x10, second_word);
            packet_tag = r_u32(packet_address);
            w_u32(packet_address + 4, color);
            w_u16(packet_address + 8, x);
            y = r_u32(layout_address + 4);
            x += advance;
            w_u8(packet_address + 0x0C, glyph_u);
            w_u8(packet_address + 0x0D, glyph_v);
            w_u16(packet_address + 0x0A, y);
            ordering_tag = r_u32(ordering_address);
            w_u32(packet_address, (packet_tag & 0xFF000000) | (ordering_tag & 0x00FFFFFF));
            ordering_tag = r_u32(ordering_address);
            w_u32(ordering_address, (ordering_tag & 0xFF000000) | (packet_address & 0x00FFFFFF));
        }
        ++text;
        character = xport_load_u8(text);
    }
    return 0;
}

uint32 camera_set_panel_quads_400(uint32 actor_address, uint32 x, uint32 y, uint32 width, uint32 height, uint32 shade)
{
    uint32 index;
    uint32 packet_address;
    uint32 left[9] = { x - 6, x + width - 2, x - 6, x + width - 2, x + 2, x + 2, x - 6, x + width - 2, x + 2 };
    uint32 right[9] = { x + 2, x + width + 6, x + 2, x + width + 6, x + width - 2, x + width - 2, x + 2, x + width + 6, x + width - 2 };
    uint32 top[9] = { y - 6, y - 6, y + height - 2, y + height - 2, y - 6, y + height - 2, y + 2, y + 2, y + 2 };
    uint32 bottom[9] = { y + 2, y + 2, y + height + 6, y + height + 6, y + 2, y + height + 6, y + height - 2, y + height - 2, y + height - 2 };

    FUNCTION_MARKER(0x800CB058, "camera");
    packet_address = actor_address + 0xDC;
    for (index = 0; index < 9; ++index)
    {
        w_u32(actor_address + 0x6DC + index * 4, 0x400);
        w_u8(packet_address + 4, shade);
        w_u8(packet_address + 5, shade);
        w_u8(packet_address + 6, shade);
        packet_address += 40;
    }
    packet_address = actor_address + 0xDC;
    for (index = 0; index < 9; ++index)
    {
        w_u16(packet_address + 8, left[index]);
        w_u16(packet_address + 0x0A, top[index]);
        w_u16(packet_address + 0x10, right[index]);
        w_u16(packet_address + 0x12, top[index]);
        w_u16(packet_address + 0x18, left[index]);
        w_u16(packet_address + 0x1A, bottom[index]);
        w_u16(packet_address + 0x20, right[index]);
        w_u16(packet_address + 0x22, bottom[index]);
        packet_address += 40;
    }
    return y + height + 6;
}

uint32 camera_set_panel_quads_200(uint32 actor_address, uint32 x, uint32 y, uint32 width, uint32 height, uint32 shade)
{
    uint32 index;
    uint32 packet_address;
    uint32 left[9] = { x - 6, x + width - 2, x - 6, x + width - 2, x + 2, x + 2, x - 6, x + width - 2, x + 2 };
    uint32 right[9] = { x + 2, x + width + 6, x + 2, x + width + 6, x + width - 2, x + width - 2, x + 2, x + width + 6, x + width - 2 };
    uint32 top[9] = { y - 6, y - 6, y + height - 2, y + height - 2, y - 6, y + height - 2, y + 2, y + 2, y + 2 };
    uint32 bottom[9] = { y + 2, y + 2, y + height + 6, y + height + 6, y + 2, y + height + 6, y + height - 2, y + height - 2, y + height - 2 };

    FUNCTION_MARKER(0x800CB1E8, "camera");
    packet_address = actor_address + 0xDC;
    for (index = 0; index < 9; ++index)
    {
        w_u32(actor_address + 0x6DC + index * 4, 0x200);
        w_u8(packet_address + 4, shade);
        w_u8(packet_address + 5, shade);
        w_u8(packet_address + 6, shade);
        packet_address += 40;
    }
    packet_address = actor_address + 0xDC;
    for (index = 0; index < 9; ++index)
    {
        w_u16(packet_address + 8, left[index]);
        w_u16(packet_address + 0x0A, top[index]);
        w_u16(packet_address + 0x10, right[index]);
        w_u16(packet_address + 0x12, top[index]);
        w_u16(packet_address + 0x18, left[index]);
        w_u16(packet_address + 0x1A, bottom[index]);
        w_u16(packet_address + 0x20, right[index]);
        w_u16(packet_address + 0x22, bottom[index]);
        packet_address += 40;
    }
    return y + height + 6;
}

uint32 camera_update_panel_transition(uint32 actor_address)
{
    sint32 phase;
    uint32 shade;

    FUNCTION_MARKER(0x800CB378, "camera");
    phase = r_s32(actor_address + 0x49BC);
    if (phase < 31)
    {
        return 1;
    }
    if (phase < 47)
    {
        w_u32(actor_address + 0x6D8, 0x100);
        shade = (uint32)(255 * (phase - 30) / 16);
        w_u8(actor_address + 0xB8, shade);
        w_u8(actor_address + 0xB9, shade);
        w_u8(actor_address + 0xBA, shade);
        return shade;
    }
    if (phase < 75)
    {
        w_u32(actor_address + 0x6D4, 0);
        w_u32(actor_address + 0x49B8, 0);
        w_u32(actor_address + 0x708, 0x200);
        w_u32(actor_address + 0x70C, 0x200);
        w_u32(actor_address + 0x710, 0x200);
        w_u32(actor_address + 0x764, 0);
        w_u32(actor_address + 0x76C, 0);
        w_u32(actor_address + 0x770, 0);
        return 0x200;
    }
    if (phase < 91)
    {
        shade = 255 - (uint32)(255 * (phase - 74) / 16);
        w_u8(actor_address + 0xB8, shade);
        w_u8(actor_address + 0xB9, shade);
        w_u8(actor_address + 0xBA, shade);
        return shade;
    }
    w_u32(actor_address + 0x28, 3);
    w_u32(actor_address + 0x2C, 0);
    w_u32(actor_address + 0x49BC, 0);
    return camera_set_panel_quads_400(actor_address, (uint32)-144, 90, 112, 12, 255);
}

uint32 camera_act(uint32 actor_address)
{
    uint32 buffer_offset;
    uint32 packet_address;
    uint32 ordering_address;
    uint32 phase;

    FUNCTION_MARKER(0x800D0F34, "camera");
    buffer_offset = r_u32(0x800AE0A0) << 2;
    packet_address = r_u32(actor_address + buffer_offset + 0x9B0);
    w_u32(actor_address + 0x9A4, packet_address);
    ordering_address = r_u32(0x800B4358 + buffer_offset);
    w_u32(actor_address + 0x9A8, ordering_address);
    camera_update_browser(actor_address);
    camera_copy_display_packets(actor_address);
    phase = r_u32(actor_address + 0x49BC) + 1;
    w_u32(actor_address + 0x49BC, phase);
    return phase;
}



uint32 camera_initialize_textured_quad(uint32 unused_actor, uint32 texture_hash, uint32 packet_address, uint32 x0, uint32 y0, uint32 x1, uint32 y1, uint32 semi_transparent, uint32 uv_mode)
{
    uint32 texture_address;
    uint32 u;
    uint32 width;
    uint32 v;
    uint32 height;
    uint32 right;
    uint32 bottom;
    uint32 palette;
    uint32 texture_page;

    FUNCTION_MARKER(0x800D109C, "camera");
    initialize_quad(unused_actor, packet_address, x0, y0, x1, y1, semi_transparent);
    texture_address = find_texture(texture_hash);
    if (uv_mode > 3)
    {
        return 3;
    }
    u = r_u8(texture_address + 8);
    width = r_u8(texture_address + 0x0A);
    v = r_u8(texture_address + 9);
    height = r_u8(texture_address + 0x0B);
    right = u + width;
    if (uv_mode == 0 || uv_mode == 1)
    {
        ++right;
    }
    w_u8(packet_address + 0x0D, v);
    w_u8(packet_address + 0x15, v);
    bottom = v + height;
    if (uv_mode == 0 || uv_mode == 2)
    {
        ++bottom;
    }
    w_u8(packet_address + 0x0C, u);
    w_u8(packet_address + 0x14, right);
    w_u8(packet_address + 0x1C, u);
    w_u8(packet_address + 0x1D, bottom);
    w_u8(packet_address + 0x24, right);
    w_u8(packet_address + 0x25, bottom);
    texture_page = r_u16(texture_address + 4);
    w_u16(packet_address + 0x16, texture_page);
    palette = r_u16(texture_address + 6);
    w_u16(packet_address + 0x0E, palette);
    return palette;
}

uint32 camera_initialize_label_template(void)
{
    FUNCTION_MARKER(0x800CAF58, "camera");
    w_u8(0x800D32DD, 0xF2);
    w_u16(0x800D32E0, 8);
    w_u16(0x800D32E2, 6);
    w_u8(0x800D32D3, 4);
    w_u32(0x800D32D4, 0x80808080);
    w_u8(0x800D32D7, 0x64);
    w_u8(0x800D32DC, 0);
    w_u16(0x800D32DE, 0x7FFD);
    return 0x7FFD;
}

typedef struct CAMERA_QUAD_SETUP
{
    uint32 texture_name;
    sint32 x0;
    sint32 y0;
    sint32 x1;
    sint32 y1;
    uint32 semi_transparent;
    uint32 uv_mode;
    uint32 color;
} CAMERA_QUAD_SETUP;

sint32 camera_load_actor(uint32 actor_address, uint32 context)
{
    static const uint32 primitive_counts[3] = { 4, 9, 29 };
    static const CAMERA_QUAD_SETUP quads[38] = {
        { 0x800D3034, 0, 0, 0, 0, 1, 0, 0x000000 },
        { 0x800D303C, 0, 0, 0, 0, 1, 0, 0x000000 },
        { 0x800D3044, 0, 0, 0, 0, 1, 0, 0x000000 },
        { 0x800D304C, 0, 0, 0, 0, 1, 0, 0x000000 },
        { 0x800D3054, 0, 0, 0, 0, 1, 2, 0x000000 },
        { 0x800D305C, 0, 0, 0, 0, 1, 2, 0x000000 },
        { 0x800D3064, 0, 0, 0, 0, 1, 1, 0x000000 },
        { 0x800D306C, 0, 0, 0, 0, 1, 1, 0x000000 },
        { 0x800D3074, 0, 0, 0, 0, 1, 3, 0x000000 },
        { 0x800D307C, 60, -102, 144, -90, 0, 0, 0x748956 },
        { 0x800D3088, -144, -102, 60, -90, 0, 0, 0x748956 },
        { 0x800D3094, -144, 90, -32, 102, 1, 0, 0x748956 },
        { 0x800D30A0, -5, 90, 63, 102, 1, 0, 0x748956 },
        { 0x800D30AC, 90, 90, 144, 102, 1, 0, 0x748956 },
        { 0x800D30B8, -144, 84, 144, 86, 0, 2, 0x748956 },
        { 0x800D30C4, 142, -90, 146, 86, 0, 1, 0x748956 },
        { 0x800D30D0, -146, -90, -142, 86, 0, 1, 0x748956 },
        { 0x800D30DC, -146, -90, -142, 86, 0, 0, 0x748956 },
        { 0x800D30E8, -146, -90, -142, 86, 0, 0, 0x748956 },
        { 0x800D30FC, -146, -90, -142, 86, 0, 0, 0x748956 },
        { 0x800D3110, -146, -90, -142, 86, 0, 0, 0x748956 },
        { 0x800D311C, -146, -90, -142, 86, 0, 0, 0x748956 },
        { 0x800D312C, -146, -90, -142, 86, 0, 0, 0x748956 },
        { 0x800D312C, -146, -90, -142, 86, 0, 0, 0x748956 },
        { 0x800D312C, -146, -90, -142, 86, 0, 0, 0x748956 },
        { 0x800D313C, -144, 90, -40, 102, 1, 0, 0x748956 },
        { 0x800D3148, -42, 90, 18, 102, 1, 0, 0x748956 },
        { 0x800D3158, 17, 90, 101, 102, 1, 0, 0x748956 },
        { 0x800D3164, 100, 90, 144, 102, 1, 0, 0x748956 },
        { 0x800D3170, -160, 85, 0, 112, 1, 0, 0xC0C0C0 },
        { 0x800D3180, 0, 85, 160, 112, 1, 0, 0xC0C0C0 },
        { 0x800D3190, -160, 85, 0, 112, 1, 0, 0xC0C0C0 },
        { 0x800D31A0, -146, -90, -142, 86, 0, 0, 0x748956 },
        { 0x800D31B0, -146, -90, -142, 86, 0, 0, 0x748956 },
        { 0x800D31C0, -146, -90, -142, 86, 0, 0, 0x748956 },
        { 0x800D31D0, 0, 85, 160, 112, 1, 0, 0xC0C0C0 },
        { 0x800D31E0, -160, 85, 0, 112, 1, 0, 0xC0C0C0 },
        { 0x800D31F0, 0, 85, 160, 112, 1, 0, 0xC0C0C0 },
    };
    uint32 index;
    uint32 primitive_address;
    uint32 packet_address;
    uint32 texture_hash;
    uint32 color;
    uint32 parameter_address;
    uint32 address;
    sint32 word_index;

    FUNCTION_MARKER(0x800D1224, "camera");
    w_u32(0x800AE130, context);
    for (index = 0; index < 3; ++index)
    {
        primitive_address = graphics_new_primitive(0x812, primitive_counts[index], 0, 0, 0);
        if (primitive_address)
        {
            graphics_queue_primitive(primitive_address);
            w_u16(primitive_address + 0x28, r_u32(0x800AE130));
        }
        w_u32(actor_address + 0x30 + index * 4, primitive_address);
    }
    address = actor_address + 0x6D8;
    for (word_index = 3; word_index >= 0; --word_index)
    {
        w_u32(address, 0);
        address -= 4;
    }
    for (index = 0; index < 38; ++index)
    {
        packet_address = actor_address + 0xDC + index * 40;
        texture_hash = string_code(quads[index].texture_name);
        camera_initialize_textured_quad(actor_address, texture_hash, packet_address, (uint32)quads[index].x0, (uint32)quads[index].y0, (uint32)quads[index].x1, (uint32)quads[index].y1, quads[index].semi_transparent, quads[index].uv_mode);
        color = quads[index].color;
        if (color)
        {
            w_u8(packet_address + 4, color);
            w_u8(packet_address + 5, color >> 8);
            w_u8(packet_address + 6, color >> 16);
        }
        w_u32(actor_address + 0x6DC + index * 4, 0);
    }
    if (gcl_get_option(0x65))
    {
        parameter_address = gcl_next_parameter();
        w_u32(actor_address + 0x20, gcl_parameter_to_int(parameter_address));
    }
    else
    {
        w_u32(actor_address + 0x20, 0xFFFFFFFF);
    }
    parameter_address = gcl_next_parameter();
    w_u32(actor_address + 0x4A68, gcl_parameter_to_string(parameter_address));
    w_u32(actor_address + 0x24, 0x800B2D60);
    w_u32(actor_address + 0x7A4, actor_address + 0x9A4);
    w_u32(actor_address + 0x9B0, actor_address + 0x9B8);
    w_u32(actor_address + 0x28, 0);
    w_u32(actor_address + 0x49BC, 0);
    w_u32(actor_address + 0x9B4, actor_address + 0x29B8);
    camera_initialize_label_template();
    if (camera_native_album_begin(actor_address) < 0)
        return -1;
    w_u32(actor_address + 0x4A64, 0);
    return 0;
}

void camera_destroy_actor(uint32 actor_address)
{
    uint32 index;
    uint32 primitive_address;

    FUNCTION_MARKER(0x800D0FA0, "camera");
    for (index = 0; index < 3; ++index)
    {
        primitive_address = r_u32(actor_address + 0x30 + index * 4);
        if (primitive_address)
        {
            graphics_dequeue_primitive(primitive_address);
            graphics_free_primitive(primitive_address);
        }
    }
    camera_native_album_destroy(actor_address);
}









uint32 camera_handle_action_input(uint32 actor_address)
{
    uint32 input_address;
    uint32 buttons;
    uint32 selection;
    uint32 index;
    uint32 byte;
    uint32 color;
    uint32 red_scaled;
    uint32 green_scaled;
    uint32 blue_scaled;
    uint32 green_backup;
    uint32 blue_backup;
    uint32 red_backup;
    uint32 next_selection;
    uint32 panel_x;
    uint32 panel_width;
    uint32 result;

    FUNCTION_MARKER(0x800CF680, "camera");
    input_address = r_u32(actor_address + 0x24);
    buttons = r_u16(input_address + 2);
    if (buttons & 0x40)
    {
        goto cancel;
    }
    if (buttons & 0x20)
    {
        selection = r_u32(actor_address + 0x2C);
        switch (selection)
        {
        case 0:
        case 3:
            function_8003483c(0, 63, 32);
            w_u32(actor_address + 0x28, 4);
            w_u32(actor_address + 0x49C0, selection == 0 ? 0 : 3);
            w_u32(actor_address + 0x49BC, 0);
            w_u32(actor_address + 0x49E4, 0);
            for (index = 0; index < 16; ++index)
            {
                byte = r_u8(actor_address + 0x49D0 + index);
                w_u8(actor_address + 0x4A18 + index, byte);
            }
            camera_clear_actor_middle_array(actor_address);
            w_u32(actor_address + 0x4A64, 1);
            return 1;
        case 1:
        case 4:
            function_8003483c(0, 63, 32);
            w_u32(actor_address + 0x28, 5);
            w_u32(actor_address + 0x49C8, selection == 1 ? 0 : 3);
            w_u32(actor_address + 0x49BC, 0);
            camera_clear_actor_middle_array(actor_address);
            color = r_u32(actor_address + 0x4A04) + 100;
            red_scaled = (color << 8) - color;
            color = r_u32(actor_address + 0x4A08) + 100;
            green_scaled = (color << 8) - color;
            green_backup = r_u32(actor_address + 0x4A08);
            blue_backup = r_u32(actor_address + 0x4A0C);
            w_u32(actor_address + 0x4A64, 1);
            color = r_u32(actor_address + 0x4A0C) + 100;
            blue_scaled = (color << 8) - color;
            red_backup = r_u32(actor_address + 0x4A04);
            w_u32(actor_address + 0x49FC, green_backup);
            w_u32(actor_address + 0x4A00, blue_backup);
            w_u32(actor_address + 0x49F8, red_backup);
            w_u32(actor_address + 0x49EC, (uint32)((sint32)red_scaled / 200));
            w_u32(actor_address + 0x49F0, (uint32)((sint32)green_scaled / 200));
            result = (uint32)((sint32)blue_scaled / 200);
            w_u32(actor_address + 0x49F4, result);
            return result;
        case 2:
        case 6:
            goto cancel;
        case 5:
            function_8003483c(0, 63, 32);
            w_u32(actor_address + 0x28, 6);
            w_u32(actor_address + 0x4A3C, 0);
            w_u32(actor_address + 0x49BC, 0);
            camera_clear_actor_middle_array(actor_address);
            w_u32(actor_address + 0x4A64, 1);
            return 1;
        default:
            return selection << 2;
        }
    }
    if (buttons & 0x8000)
    {
        selection = r_u32(actor_address + 0x2C);
        switch (selection)
        {
        case 1: next_selection = 0; panel_x = (uint32)-144; panel_width = 112; break;
        case 2: next_selection = 1; panel_x = (uint32)-5; panel_width = 68; break;
        case 3: return 0x800CFB54;
        case 4: next_selection = 3; panel_x = (uint32)-144; panel_width = 104; break;
        case 5: next_selection = 4; panel_x = (uint32)-42; panel_width = 60; break;
        case 6: next_selection = 5; panel_x = 17; panel_width = 84; break;
        default: return (selection - 1) << 2;
        }
    }
    else if (buttons & 0x2000)
    {
        selection = r_u32(actor_address + 0x2C);
        switch (selection)
        {
        case 0: next_selection = 1; panel_x = (uint32)-5; panel_width = 68; break;
        case 1: next_selection = 2; panel_x = 90; panel_width = 54; break;
        case 2: return 0x800CFB54;
        case 3: next_selection = 4; panel_x = (uint32)-42; panel_width = 60; break;
        case 4: next_selection = 5; panel_x = 17; panel_width = 84; break;
        case 5: next_selection = 6; panel_x = 100; panel_width = 44; break;
        default: return selection << 2;
        }
    }
    else
    {
        return 0;
    }
    function_8003483c(0, 63, 31);
    w_u32(actor_address + 0x2C, next_selection);
    return camera_set_panel_quads_400(actor_address, panel_x, 90, panel_width, 12, 255);

cancel:
    function_8003483c(0, 63, 33);
    camera_native_album_close_editor(actor_address);
    return 0;
}









uint32 camera_handle_photo_confirmation(uint32 actor_address)
{
    uint32 input_address;
    uint32 selection;
    uint32 buttons;

    FUNCTION_MARKER(0x800CE6AC, "camera");
    input_address = r_u32(actor_address + 0x24);
    selection = r_u32(actor_address + 0x4A40);
    buttons = r_u16(input_address + 2);
    if (selection == 0)
    {
        if (buttons & 0x2000)
        {
            w_u32(actor_address + 0x4A40, 1);
            camera_set_panel_quads_200(actor_address, 123, 92, 20, 12, 255);
            return function_8003483c(0, 63, 31);
        }
        if (buttons & 0x20)
        {
            w_u32(actor_address + 0x4A3C, 2);
            w_u32(actor_address + 0x49BC, 0);
            camera_clear_actor_middle_array(actor_address);
            return function_8003483c(0, 63, 177);
        }
    }
    else if (selection == 1)
    {
        if (buttons & 0x8000)
        {
            w_u32(actor_address + 0x4A40, 0);
            camera_set_panel_quads_200(actor_address, 78, 92, 28, 12, 255);
            return function_8003483c(0, 63, 31);
        }
        if (buttons & 0x20)
        {
            goto cancel;
        }
    }
    else
    {
        return buttons & 0x8000;
    }
    if (!(buttons & 0x40))
    {
        return 3;
    }
cancel:
    w_u32(actor_address + 0x4A3C, 3);
    w_u32(actor_address + 0x49BC, 0);
    camera_clear_actor_middle_array(actor_address);
    return function_8003483c(0, 63, 33);
}

uint32 camera_draw_color_adjustments(uint32 actor_address)
{
    uint32 red;
    uint32 green;
    uint32 blue;
    uint32 value;
    uint32 scaled;
    uint32 index;
    uint32 packet_address;
    uint32 left;
    uint32 right;
    uint32 top;

    FUNCTION_MARKER(0x800CE26C, "camera");
    value = r_u32(actor_address + 0x4A04) + 100;
    red = (value << 8) - value;
    value = r_u32(actor_address + 0x4A08) + 100;
    green = (value << 8) - value;
    value = r_u32(actor_address + 0x4A0C) + 100;
    blue = (value << 8) - value;
    w_u32(actor_address + 0x49EC, (uint32)((sint32)red / 200));
    w_u32(actor_address + 0x49F0, (uint32)((sint32)green / 200));
    w_u32(actor_address + 0x49F4, (uint32)((sint32)blue / 200));
    for (index = 0; index < 3; ++index)
    {
        set_ui_text_position(41, 166 + index * 12, 0);
        set_ui_text_color(86, 137, 116);
        value = r_u32(actor_address + 0x4A04 + index * 4);
        if (value)
        {
            draw_ui_text((sint32)value > 0 ? 0x800D2E54 : 0x800D2E1C, NULL, 0);
        }
    }
    for (index = 0; index < 3; ++index)
    {
        set_ui_text_position(46, 166 + index * 12, 0);
        set_ui_text_color(86, 137, 116);
        value = r_u32(actor_address + 0x4A04 + index * 4);
        if ((sint32)value < 0)
        {
            value = 0 - value;
        }
        {
            uint32 text_arguments[1];
            text_arguments[0] = (sint32)value;
            draw_ui_text(0x800D2E58, text_arguments, 1);
        }
    }
    for (index = 0; index < 3; ++index)
    {
        packet_address = actor_address + 0x40 + index * 40;
        value = r_u32(actor_address + 0x49EC);
        w_u8(packet_address, value);
        value = r_u32(actor_address + 0x49F0);
        w_u8(packet_address + 1, value);
        value = r_u32(actor_address + 0x49F4);
        w_u8(packet_address + 2, value);
    }
    for (index = 0; index < 3; ++index)
    {
        value = r_u32(actor_address + 0x4A04 + index * 4) + 100;
        scaled = ((((value << 1) + value) << 2) - value) << 3;
        left = (uint32)((sint32)scaled / 200) - 72;
        right = (uint32)((sint32)scaled / 200) - 68;
        packet_address = actor_address + 0x454 + index * 40;
        top = 52 + index * 12;
        w_u16(packet_address + 2, top);
        w_u16(packet_address + 10, top);
        if (index != 1)
        {
            w_u16(packet_address + 18, top + 10);
            w_u16(packet_address + 26, top + 10);
        }
        w_u16(packet_address, left);
        w_u16(packet_address + 8, right);
        w_u16(packet_address + 16, left);
        if (index == 1)
        {
            w_u16(packet_address + 18, top + 10);
        }
        w_u16(packet_address + 24, right);
        if (index == 1)
        {
            w_u16(packet_address + 26, top + 10);
        }
    }
    return right;
}

void camera_update_color_menu(uint32 actor_address)
{
    uint32 mode;
    sint32 phase;
    uint32 distance;
    uint32 quarter;
    uint32 left;
    uint32 right;
    uint32 top;
    uint32 bottom;
    uint32 packet_address;
    uint32 value;
    uint32 index;

    FUNCTION_MARKER(0x800CEEA0, "camera");
    mode = r_u32(actor_address + 0x49C8);
    phase = r_s32(actor_address + 0x49BC);
    switch (mode)
    {
    case 0:
        if (phase < 5)
        {
            distance = (uint32)phase * 145;
            quarter = (uint32)((sint32)distance / 4);
            left = (uint32)-144 - quarter;
            w_u16(actor_address + 0x29C, left);
            w_u16(actor_address + 0x29E, 90);
            w_u16(actor_address + 0x2A4, left + 112);
            w_u16(actor_address + 0x2A6, 90);
            w_u16(actor_address + 0x2AC, left);
            w_u16(actor_address + 0x2AE, 102);
            w_u16(actor_address + 0x2B4, left + 112);
            w_u16(actor_address + 0x2B6, 102);
            left = (uint32)-5 - quarter;
            w_u16(actor_address + 0x2C4, left);
            w_u16(actor_address + 0x2C6, 90);
            w_u16(actor_address + 0x2CC, left + 68);
            w_u16(actor_address + 0x2CE, 90);
            w_u16(actor_address + 0x2D4, left);
            w_u16(actor_address + 0x2D6, 102);
            w_u16(actor_address + 0x2DC, left + 68);
            w_u16(actor_address + 0x2DE, 102);
            return;
        }
        if (phase < 9)
        {
            distance = ((uint32)phase - 4) * 70;
            w_u32(actor_address + 0x708, 0);
            w_u32(actor_address + 0x70C, 0);
            w_u32(actor_address + 0x72C, 0x400);
            w_u32(actor_address + 0x730, 0x400);
            quarter = (uint32)((sint32)distance / 4);
            top = 90 - quarter;
            w_u16(actor_address + 0x404, (uint32)-150);
            w_u16(actor_address + 0x406, top);
            w_u16(actor_address + 0x40C, (uint32)-82);
            w_u16(actor_address + 0x40E, top);
            w_u16(actor_address + 0x414, (uint32)-150);
            w_u16(actor_address + 0x416, top + 12);
            w_u16(actor_address + 0x41C, (uint32)-82);
            w_u16(actor_address + 0x41E, top + 12);
            top = 106 - quarter;
            w_u16(actor_address + 0x42C, (uint32)-150);
            w_u16(actor_address + 0x42E, top);
            w_u16(actor_address + 0x434, 38);
            w_u16(actor_address + 0x436, top);
            w_u16(actor_address + 0x43C, (uint32)-150);
            w_u16(actor_address + 0x43E, top + 66);
            w_u16(actor_address + 0x444, 38);
            w_u16(actor_address + 0x446, top + 66);
            top = quarter + 90;
            bottom = quarter + 102;
            w_u16(actor_address + 0x2EC, 90);
            w_u16(actor_address + 0x2FC, 90);
            goto move_right_option;
        }
        value = r_u32(actor_address + 0x4A04);
        w_u32(actor_address + 0x710, 0);
        goto initialize_sliders;
    case 1:
        camera_handle_color_input(actor_address);
        camera_draw_color_adjustments(actor_address);
        return;
    case 2:
        if (phase < 5)
        {
            distance = (uint32)phase * 70;
            w_u32(actor_address + 0x710, 0x200);
            w_u32(actor_address + 0x734, 0);
            w_u32(actor_address + 0x738, 0);
            w_u32(actor_address + 0x73C, 0);
            quarter = (uint32)((sint32)distance / 4);
            top = quarter + 20;
            w_u16(actor_address + 0x404, (uint32)-150);
            w_u16(actor_address + 0x406, top);
            w_u16(actor_address + 0x40C, (uint32)-82);
            w_u16(actor_address + 0x40E, top);
            w_u16(actor_address + 0x414, (uint32)-150);
            w_u16(actor_address + 0x416, quarter + 32);
            w_u16(actor_address + 0x41C, (uint32)-82);
            w_u16(actor_address + 0x41E, quarter + 32);
            top = quarter + 36;
            w_u16(actor_address + 0x42C, (uint32)-150);
            w_u16(actor_address + 0x42E, top);
            w_u16(actor_address + 0x434, 38);
            w_u16(actor_address + 0x436, top);
            w_u16(actor_address + 0x43C, (uint32)-150);
            w_u16(actor_address + 0x43E, quarter + 102);
            w_u16(actor_address + 0x444, 38);
            w_u16(actor_address + 0x446, quarter + 102);
            top = 160 - quarter;
            bottom = top + 12;
            w_u16(actor_address + 0x2EC, 90);
            w_u16(actor_address + 0x2FC, 90);
            goto move_right_option;
        }
        if (phase < 9)
        {
            distance = ((uint32)phase - 4) * 145;
            w_u32(actor_address + 0x708, 0x200);
            w_u32(actor_address + 0x70C, 0x200);
            w_u32(actor_address + 0x72C, 0);
            w_u32(actor_address + 0x730, 0);
            quarter = (uint32)((sint32)distance / 4);
            left = quarter - 289;
            w_u16(actor_address + 0x29C, left);
            w_u16(actor_address + 0x29E, 90);
            w_u16(actor_address + 0x2A4, quarter - 177);
            w_u16(actor_address + 0x2A6, 90);
            w_u16(actor_address + 0x2AC, left);
            w_u16(actor_address + 0x2AE, 102);
            w_u16(actor_address + 0x2B4, quarter - 177);
            w_u16(actor_address + 0x2B6, 102);
            left = quarter - 150;
            w_u16(actor_address + 0x2C4, left);
            w_u16(actor_address + 0x2C6, 90);
            w_u16(actor_address + 0x2CC, quarter - 82);
            w_u16(actor_address + 0x2CE, 90);
            w_u16(actor_address + 0x2D4, left);
            w_u16(actor_address + 0x2D6, 102);
            w_u16(actor_address + 0x2DC, quarter - 82);
            w_u16(actor_address + 0x2DE, 102);
            return;
        }
        w_u32(actor_address + 0x28, 3);
        w_u32(actor_address + 0x2C, 1);
        w_u32(actor_address + 0x49BC, 0);
        camera_set_panel_quads_400(actor_address, (uint32)-5, 90, 68, 12, 255);
        return;
    case 3:
        if (phase < 5)
        {
            distance = (uint32)phase * 27;
            left = (uint32)-144 - distance;
            right = left + 104;
            w_u16(actor_address + 0x4CC, left);
            w_u16(actor_address + 0x4DC, left);
            w_u16(actor_address + 0x4D4, right);
            w_u16(actor_address + 0x4E4, right);
            w_u16(actor_address + 0x4CE, 90);
            w_u16(actor_address + 0x4D6, 90);
            w_u16(actor_address + 0x4DE, 102);
            w_u16(actor_address + 0x4E6, 102);
            left = (uint32)-42 - distance;
            w_u16(actor_address + 0x4F4, left);
            w_u16(actor_address + 0x4F6, 90);
            w_u16(actor_address + 0x4FC, left + 60);
            w_u16(actor_address + 0x4FE, 90);
            w_u16(actor_address + 0x504, left);
            w_u16(actor_address + 0x506, 102);
            w_u16(actor_address + 0x50C, left + 60);
            w_u16(actor_address + 0x50E, 102);
            return;
        }
        if (phase < 9)
        {
            distance = ((uint32)phase - 4) * 70;
            w_u32(actor_address + 0x740, 0);
            w_u32(actor_address + 0x744, 0);
            w_u32(actor_address + 0x760, 0x400);
            w_u32(actor_address + 0x730, 0x400);
            quarter = (uint32)((sint32)distance / 4);
            top = 90 - quarter;
            w_u16(actor_address + 0x60C, (uint32)-150);
            w_u16(actor_address + 0x60E, top);
            w_u16(actor_address + 0x614, (uint32)-90);
            w_u16(actor_address + 0x616, top);
            w_u16(actor_address + 0x61C, (uint32)-150);
            w_u16(actor_address + 0x61E, top + 12);
            w_u16(actor_address + 0x624, (uint32)-90);
            w_u16(actor_address + 0x626, top + 12);
            top = 106 - quarter;
            w_u16(actor_address + 0x42C, (uint32)-150);
            w_u16(actor_address + 0x42E, top);
            w_u16(actor_address + 0x434, 38);
            w_u16(actor_address + 0x436, top);
            w_u16(actor_address + 0x43C, (uint32)-150);
            w_u16(actor_address + 0x43E, top + 66);
            w_u16(actor_address + 0x444, 38);
            w_u16(actor_address + 0x446, top + 66);
            top = quarter + 90;
            bottom = quarter + 102;
            goto move_alternate_options;
        }
        value = r_u32(actor_address + 0x4A04);
        w_u32(actor_address + 0x748, 0);
        w_u32(actor_address + 0x74C, 0);
        goto initialize_sliders;
    case 4:
        if (phase < 5)
        {
            distance = (uint32)phase * 70;
            w_u32(actor_address + 0x748, 0x200);
            w_u32(actor_address + 0x74C, 0x200);
            w_u32(actor_address + 0x734, 0);
            w_u32(actor_address + 0x738, 0);
            w_u32(actor_address + 0x73C, 0);
            quarter = (uint32)((sint32)distance / 4);
            top = quarter + 20;
            w_u16(actor_address + 0x60C, (uint32)-150);
            w_u16(actor_address + 0x60E, top);
            w_u16(actor_address + 0x614, (uint32)-90);
            w_u16(actor_address + 0x616, top);
            w_u16(actor_address + 0x61C, (uint32)-150);
            w_u16(actor_address + 0x61E, quarter + 32);
            w_u16(actor_address + 0x624, (uint32)-90);
            w_u16(actor_address + 0x626, quarter + 32);
            top = quarter + 36;
            w_u16(actor_address + 0x42C, (uint32)-150);
            w_u16(actor_address + 0x42E, top);
            w_u16(actor_address + 0x434, 38);
            w_u16(actor_address + 0x436, top);
            w_u16(actor_address + 0x43C, (uint32)-150);
            w_u16(actor_address + 0x43E, quarter + 102);
            w_u16(actor_address + 0x444, 38);
            w_u16(actor_address + 0x446, quarter + 102);
            top = 160 - quarter;
            bottom = top + 12;
            goto move_alternate_options;
        }
        if (phase < 9)
        {
            distance = ((uint32)phase - 4) * 27;
            left = distance - 252;
            w_u32(actor_address + 0x740, 0x200);
            w_u32(actor_address + 0x744, 0x200);
            w_u32(actor_address + 0x760, 0);
            w_u32(actor_address + 0x730, 0);
            w_u16(actor_address + 0x4CC, left);
            w_u16(actor_address + 0x4DC, left);
            left = distance - 150;
            right = distance - 148;
            w_u16(actor_address + 0x4CE, 90);
            w_u16(actor_address + 0x4D4, right);
            w_u16(actor_address + 0x4D6, 90);
            w_u16(actor_address + 0x4DE, 102);
            w_u16(actor_address + 0x4E4, right);
            w_u16(actor_address + 0x4E6, 102);
            w_u16(actor_address + 0x4F4, left);
            w_u16(actor_address + 0x4F6, 90);
            w_u16(actor_address + 0x4FC, distance - 90);
            w_u16(actor_address + 0x4FE, 90);
            w_u16(actor_address + 0x504, left);
            w_u16(actor_address + 0x506, 102);
            w_u16(actor_address + 0x50C, distance - 90);
            w_u16(actor_address + 0x50E, 102);
            return;
        }
        w_u32(actor_address + 0x28, 3);
        w_u32(actor_address + 0x2C, 4);
        w_u32(actor_address + 0x49BC, 0);
        camera_set_panel_quads_400(actor_address, (uint32)-42, 90, 60, 12, 255);
        return;
    default:
        return;
    }
move_right_option:
    w_u16(actor_address + 0x2EE, top);
    w_u16(actor_address + 0x2F4, 144);
    w_u16(actor_address + 0x2F6, top);
    w_u16(actor_address + 0x2FE, bottom);
    w_u16(actor_address + 0x304, 144);
    w_u16(actor_address + 0x306, bottom);
    return;
move_alternate_options:
    w_u16(actor_address + 0x51C, 17);
    w_u16(actor_address + 0x51E, top);
    w_u16(actor_address + 0x524, 101);
    w_u16(actor_address + 0x526, top);
    w_u16(actor_address + 0x52C, 17);
    w_u16(actor_address + 0x52E, bottom);
    w_u16(actor_address + 0x534, 101);
    w_u16(actor_address + 0x536, bottom);
    w_u16(actor_address + 0x544, 100);
    w_u16(actor_address + 0x546, top);
    w_u16(actor_address + 0x54C, 144);
    w_u16(actor_address + 0x54E, top);
    w_u16(actor_address + 0x554, 100);
    w_u16(actor_address + 0x556, bottom);
    w_u16(actor_address + 0x55C, 144);
    w_u16(actor_address + 0x55E, bottom);
    return;
initialize_sliders:
    value += 100;
    distance = ((((value << 1) + value) << 2) - value) << 3;
    w_u32(actor_address + 0x734, 0x200);
    w_u32(actor_address + 0x738, 0x200);
    w_u32(actor_address + 0x73C, 0x200);
    for (index = 0; index < 3; ++index)
    {
        if (index)
        {
            value = r_u32(actor_address + 0x4A04 + index * 4) + 100;
            distance = ((((value << 1) + value) << 2) - value) << 3;
        }
        packet_address = actor_address + 0x454 + index * 40;
        top = 52 + index * 12;
        w_u16(packet_address + 2, top);
        w_u16(packet_address + 10, top);
        w_u16(packet_address + 18, top + 10);
        w_u16(packet_address + 26, top + 10);
        left = (uint32)((sint32)distance / 200) - 72;
        right = (uint32)((sint32)distance / 200) - 68;
        if (index == 2)
        {
            w_u16(packet_address + 8, right);
            w_u16(packet_address + 24, right);
            w_u16(packet_address, left);
            w_u16(packet_address + 16, left);
        }
        else
        {
            w_u16(packet_address, left);
            w_u16(packet_address + 8, right);
            w_u16(packet_address + 16, left);
            w_u16(packet_address + 24, right);
        }
    }
    camera_set_panel_quads_200(actor_address, (uint32)-143, 53, 10, 8, 255);
    w_u32(actor_address + 0x49C8, 1);
    w_u32(actor_address + 0x49CC, 0);
}

uint32 camera_handle_color_input(uint32 actor_address)
{
    uint32 selection;
    uint32 input_address;
    uint32 pressed;
    uint32 held;
    uint32 next_selection;
    uint32 panel_x;
    uint32 panel_y;
    uint32 panel_width;
    uint32 color_address;
    uint32 value;
    uint32 menu_state;
    uint32 restore_values;
    uint32 index;
    uint32 scaled[3];

    FUNCTION_MARKER(0x800CD9BC, "camera");
    selection = r_u32(actor_address + 0x49CC);
    input_address = r_u32(actor_address + 0x24);
    pressed = r_u16(input_address + 2);
    held = r_u16(input_address);
    if (selection < 3)
    {
        if (pressed & 0x4000)
        {
            next_selection = selection + 1;
            goto move_selection;
        }
        if (selection && (pressed & 0x1000))
        {
            next_selection = selection - 1;
            goto move_selection;
        }
        color_address = actor_address + 0x4A04 + selection * 4;
        if (held & 0x2000)
        {
            if (r_s32(color_address) < 100)
            {
                function_8003483c(0, 63, 103);
                value = r_u32(color_address);
                w_u32(color_address, value + 1);
            }
        }
        else if (held & 0x8000)
        {
            if (r_s32(color_address) >= -99)
            {
                function_8003483c(0, 63, 103);
                value = r_u32(color_address);
                w_u32(color_address, value - 1);
            }
        }
        else if (held & 8)
        {
            value = r_u32(color_address);
            if ((sint32)value < 91)
            {
                function_8003483c(0, 63, 103);
                value = r_u32(color_address);
                w_u32(color_address, value + 10);
            }
            else if ((sint32)value < 100)
            {
                function_8003483c(0, 63, 103);
                w_u32(color_address, 100);
            }
        }
        else if (held & 4)
        {
            value = r_u32(color_address);
            if ((sint32)value >= -90)
            {
                function_8003483c(0, 63, 103);
                value = r_u32(color_address);
                w_u32(color_address, value - 10);
            }
            else if ((sint32)value >= -99)
            {
                function_8003483c(0, 63, 103);
                w_u32(color_address, (uint32)-100);
            }
        }
    }
    else if (selection < 6)
    {
        if (pressed & 0x1000)
        {
            next_selection = 2;
            goto move_selection;
        }
        if (selection == 3)
        {
            if (pressed & 0x2000)
            {
                next_selection = 4;
                goto move_selection;
            }
        }
        else if (selection == 4)
        {
            if (pressed & 0x2000)
            {
                next_selection = 5;
                goto move_selection;
            }
            if (pressed & 0x8000)
            {
                next_selection = 3;
                goto move_selection;
            }
        }
        else if (pressed & 0x8000)
        {
            next_selection = 4;
            goto move_selection;
        }
    }
    goto finish_input;

move_selection:
    w_u32(actor_address + 0x49CC, next_selection);
    function_8003483c(0, 63, 31);
    if (next_selection < 3)
    {
        panel_x = (uint32)-143;
        panel_y = 53 + next_selection * 12;
        panel_width = 10;
    }
    else
    {
        panel_y = 92;
        if (next_selection == 3)
        {
            panel_x = (uint32)-129;
            panel_width = 28;
        }
        else if (next_selection == 4)
        {
            panel_x = (uint32)-81;
            panel_width = 48;
        }
        else
        {
            panel_x = (uint32)-25;
            panel_width = 56;
        }
    }
    camera_set_panel_quads_200(actor_address, panel_x, panel_y, panel_width, 8, 255);
finish_input:
    if (pressed & 0x40)
    {
        goto cancel;
    }
    if (!(pressed & 0x20))
    {
        return 3;
    }
    selection = r_u32(actor_address + 0x49CC);
    if (selection == 3)
    {
        menu_state = r_u32(actor_address + 0x49B8) ? 4 : 2;
        w_u32(actor_address + 0x49C8, menu_state);
        w_u32(actor_address + 0x49BC, 0);
        camera_clear_actor_middle_array(actor_address);
        return function_8003483c(0, 63, 32);
    }
    if (selection == 5)
    {
        goto cancel;
    }
    if (selection != 4)
    {
        return 4;
    }
    restore_values = 0;
    goto update_colors;
cancel:
    menu_state = r_u32(actor_address + 0x49B8) ? 4 : 2;
    w_u32(actor_address + 0x49C8, menu_state);
    w_u32(actor_address + 0x49BC, 0);
    camera_clear_actor_middle_array(actor_address);
    restore_values = 1;
update_colors:
    for (index = 0; index < 3; ++index)
    {
        value = restore_values ? r_u32(actor_address + 0x49F8 + index * 4) : 0;
        w_u32(actor_address + 0x4A04 + index * 4, value);
        value = r_u32(actor_address + 0x4A04 + index * 4) + 100;
        scaled[index] = (value << 8) - value;
    }
    w_u32(actor_address + 0x49EC, (uint32)((sint32)scaled[0] / 200));
    w_u32(actor_address + 0x49F0, (uint32)((sint32)scaled[1] / 200));
    w_u32(actor_address + 0x49F4, (uint32)((sint32)scaled[2] / 200));
    return function_8003483c(0, 63, restore_values ? 33 : 32);
}

uint32 camera_handle_name_input(uint32 actor_address)
{
    static const uint8 navigation[46][4] = {
        { 26, 13, 1, 42 },
        { 27, 14, 2, 0 },
        { 28, 15, 3, 1 },
        { 29, 16, 4, 2 },
        { 30, 17, 5, 3 },
        { 31, 18, 6, 4 },
        { 32, 19, 7, 5 },
        { 33, 20, 8, 6 },
        { 34, 21, 9, 7 },
        { 35, 22, 10, 8 },
        { 36, 23, 11, 9 },
        { 38, 24, 12, 10 },
        { 37, 25, 39, 11 },
        { 0, 26, 14, 44 },
        { 1, 27, 15, 13 },
        { 2, 28, 16, 14 },
        { 3, 29, 17, 15 },
        { 4, 30, 18, 16 },
        { 5, 31, 19, 17 },
        { 6, 32, 20, 18 },
        { 7, 33, 21, 19 },
        { 8, 34, 22, 20 },
        { 9, 35, 23, 21 },
        { 10, 36, 24, 22 },
        { 11, 38, 25, 23 },
        { 12, 37, 40, 24 },
        { 13, 0, 27, 45 },
        { 14, 1, 28, 26 },
        { 15, 2, 29, 27 },
        { 16, 3, 30, 28 },
        { 17, 4, 31, 29 },
        { 18, 5, 32, 30 },
        { 19, 6, 33, 31 },
        { 20, 7, 34, 32 },
        { 21, 8, 35, 33 },
        { 22, 9, 36, 34 },
        { 23, 10, 38, 35 },
        { 25, 12, 45, 38 },
        { 24, 11, 37, 36 },
        { 37, 40, 41, 12 },
        { 39, 37, 44, 25 },
        { 45, 44, 43, 39 },
        { 45, 44, 0, 43 },
        { 45, 44, 42, 41 },
        { 42, 45, 13, 40 },
        { 44, 42, 26, 37 },
    };
    static const sint16 geometry[46][3] = {
        { -98, 65, 10 },
        { -84, 65, 10 },
        { -70, 65, 10 },
        { -56, 65, 10 },
        { -42, 65, 10 },
        { -28, 65, 10 },
        { -14, 65, 10 },
        { 0, 65, 10 },
        { 14, 65, 10 },
        { 28, 65, 10 },
        { 42, 65, 10 },
        { 56, 65, 10 },
        { 70, 65, 10 },
        { -98, 76, 10 },
        { -84, 76, 10 },
        { -70, 76, 10 },
        { -56, 76, 10 },
        { -42, 76, 10 },
        { -28, 76, 10 },
        { -14, 76, 10 },
        { 0, 76, 10 },
        { 14, 76, 10 },
        { 28, 76, 10 },
        { 42, 76, 10 },
        { 56, 76, 10 },
        { 70, 76, 10 },
        { -98, 87, 10 },
        { -84, 87, 10 },
        { -70, 87, 10 },
        { -56, 87, 10 },
        { -42, 87, 10 },
        { -28, 87, 10 },
        { -14, 87, 10 },
        { 0, 87, 10 },
        { 14, 87, 10 },
        { 28, 87, 10 },
        { 42, 87, 10 },
        { 70, 87, 10 },
        { 56, 87, 10 },
        { 84, 65, 10 },
        { 84, 76, 10 },
        { 98, 65, 10 },
        { 135, 65, 9 },
        { 121, 65, 9 },
        { 98, 76, 46 },
        { 88, 87, 56 },
    };
    static const uint8 punctuation[6] = { ':', ']', '[', '!', '?', ' ' };
    uint32 input_address;
    uint32 held;
    uint32 pressed;
    uint32 repeat;
    uint32 action;
    uint32 key;
    uint32 next_key;
    uint32 cursor;
    uint32 length;
    uint32 character;
    uint32 value;
    uint32 index;

    FUNCTION_MARKER(0x800CB470, "camera");
    input_address = r_u32(actor_address + 0x24);
    held = r_u16(input_address);
    pressed = r_u16(input_address + 2);
    if (!held)
    {
        goto stop_repeat;
    }
    repeat = r_u32(actor_address + 0x4A44);
    if (!repeat)
    {
        if (pressed & 0x20) { action = 4; goto immediate_action; }
        if (pressed & 0x40) { action = 5; goto immediate_action; }
        if (pressed & 0x2000) { action = 2; goto immediate_action; }
        if (pressed & 0x8000) { action = 3; goto immediate_action; }
        if (pressed & 0x1000)
        {
            w_u32(actor_address + 0x4A48, 0);
            w_u32(actor_address + 0x4A44, 6);
            goto check_repeat;
        }
        if (pressed & 0x4000) { action = 1; goto immediate_action; }
        if (held & 0x2000) { action = 2; goto start_direction; }
        if (held & 0x8000) { action = 3; goto start_direction; }
        if (held & 0x1000) { goto start_up; }
        if (held & 0x4000) { goto start_down; }
        goto check_repeat;
    }
    action = r_u32(actor_address + 0x4A48);
    switch (action)
    {
    case 0:
        if (held & 0x1000) { goto increment_repeat; }
        if (held & 0x2000) { action = 2; goto start_direction; }
        if (held & 0x8000) { action = 3; goto start_direction; }
        if (held & 0x4000) { goto start_down; }
        goto stop_repeat;
    case 1:
        if (held & 0x4000) { goto increment_repeat; }
        if (held & 0x2000) { action = 2; goto start_direction; }
        if (held & 0x8000) { action = 3; goto start_direction; }
        if (held & 0x1000) { goto start_up; }
        goto stop_repeat;
    case 2:
        if (held & 0x2000) { goto increment_repeat; }
        if (held & 0x8000) { action = 3; goto start_direction; }
        if (held & 0x1000) { goto start_up; }
        if (held & 0x4000) { goto start_down; }
        goto stop_repeat;
    case 3:
        if (held & 0x8000) { goto increment_repeat; }
        goto held_direction;
    case 4:
        goto held_direction;
    case 5:
        if (held & 0x2000) { action = 2; goto start_direction; }
        if (held & 0x8000) { action = 3; goto start_direction; }
        if (held & 0x1000) { goto start_up; }
        if (held & 0x4000) { goto start_down; }
        goto stop_repeat;
    default:
        goto check_repeat;
    }
held_direction:
    if (held & 0x2000) { action = 2; goto start_direction; }
    if (held & 0x8000) { action = 3; goto start_direction; }
    if (held & 0x1000) { goto start_up; }
    if (held & 0x4000) { goto start_down; }
    goto stop_repeat;
increment_repeat:
    value = r_u32(actor_address + 0x4A44);
    w_u32(actor_address + 0x4A44, value + 1);
    goto check_repeat;
immediate_action:
    w_u32(actor_address + 0x4A48, action);
    w_u32(actor_address + 0x4A44, 6);
    goto check_repeat;
start_direction:
    w_u32(actor_address + 0x4A48, action);
    w_u32(actor_address + 0x4A44, 1);
    goto check_repeat;
start_up:
    w_u32(actor_address + 0x4A48, 0);
    w_u32(actor_address + 0x4A44, 1);
    goto check_repeat;
start_down:
    w_u32(actor_address + 0x4A48, 1);
    w_u32(actor_address + 0x4A44, 1);
    goto check_repeat;
stop_repeat:
    w_u32(actor_address + 0x4A44, 0);
check_repeat:
    if (r_s32(actor_address + 0x4A44) < 6)
    {
        return 1;
    }
    w_u32(actor_address + 0x4A44, 1);
    action = r_u32(actor_address + 0x4A48);
    if (action < 4)
    {
        function_8003483c(0, 63, 103);
    }
    key = r_u32(actor_address + 0x49C4);
    if (key < 46 && action < 4)
    {
        next_key = navigation[key][action];
        w_u32(actor_address + 0x49C4, next_key);
        camera_set_panel_quads_200(actor_address, (uint32)geometry[next_key][0], (uint32)geometry[next_key][1], (uint32)geometry[next_key][2], 8, 255);
    }
    if (action == 5)
    {
        goto move_cursor_left;
    }
    if (action != 4)
    {
        return 4;
    }
    key = r_u32(actor_address + 0x49C4);
    if (key >= 46)
    {
        return key << 2;
    }
    if (key == 42)
    {
        length = r_u32(actor_address + 0x49E8);
        cursor = r_u32(actor_address + 0x49E4);
        value = cursor + 1;
        if ((sint32)cursor < (sint32)length)
        {
            w_u32(actor_address + 0x49E4, value);
        }
        return value;
    }
    if (key == 43)
    {
        goto move_cursor_left;
    }
    if (key >= 44)
    {
        function_8003483c(0, 63, key == 44 ? 32 : 33);
        value = r_u32(actor_address + 0x49B8) ? 4 : 2;
        w_u32(actor_address + 0x49C0, value);
        w_u32(actor_address + 0x49BC, 0);
        if (key == 44)
        {
            for (index = 0; index < 16; ++index)
            {
                value = r_u8(actor_address + 0x4A18 + index);
                w_u8(actor_address + 0x49D0 + index, value);
            }
        }
        return camera_clear_actor_middle_array(actor_address);
    }
    cursor = r_u32(actor_address + 0x49E4);
    if ((sint32)cursor > 15)
    {
        return 15;
    }
    function_8003483c(0, 63, 178);
    value = r_u32(actor_address + 0x49E4);
    if (key < 36)
    {
        character = r_u32(actor_address + 0x49C4) + (key < 26 ? 65 : 22);
    }
    else
    {
        character = punctuation[key - 36];
    }
    w_u8(actor_address + 0x4A18 + value, character);
    if ((sint32)cursor < 15)
    {
        value = r_u32(actor_address + 0x49E4);
        length = r_u32(actor_address + 0x49E8);
        if (value == length)
        {
            w_u32(actor_address + 0x49E8, value + 1);
        }
        value = r_u32(actor_address + 0x49E4) + 1;
        w_u32(actor_address + 0x49E4, value);
        return value;
    }
    w_u32(actor_address + 0x49C4, 44);
    return camera_set_panel_quads_200(actor_address, 98, 76, 46, 8, 255);
move_cursor_left:
    cursor = r_u32(actor_address + 0x49E4);
    value = cursor - 1;
    if ((sint32)cursor > 0)
    {
        w_u32(actor_address + 0x49E4, value);
    }
    return value;
}



static void camera_position_name_label(uint32 address, uint32 left, uint32 right)
{
    w_u16(address, left);
    w_u16(address + 2, 90);
    w_u16(address + 8, right);
    w_u16(address + 10, 90);
    w_u16(address + 16, left);
    w_u16(address + 18, 102);
    w_u16(address + 24, right);
    w_u16(address + 26, 102);
}

static void camera_position_name_field(uint32 actor_address, uint32 offset, uint32 left, uint32 right, uint32 top)
{
    uint32 address = actor_address + offset;

    w_u16(address, left);
    w_u16(address + 16, left);
    w_u16(address + 2, top);
    w_u16(address + 8, right);
    w_u16(address + 10, top);
    w_u16(address + 18, top + 12);
    w_u16(address + 24, right);
    w_u16(address + 26, top + 12);
}

static void camera_position_name_keyboard(uint32 actor_address, uint32 top, uint32 bottom)
{
    w_u16(actor_address + 0x3B4, (uint32)-104);
    w_u16(actor_address + 0x3C4, (uint32)-104);
    w_u16(actor_address + 0x3B6, top);
    w_u16(actor_address + 0x3BE, top);
    w_u16(actor_address + 0x3BC, 24);
    w_u16(actor_address + 0x3C6, bottom);
    w_u16(actor_address + 0x3CC, 24);
    w_u16(actor_address + 0x3CE, bottom);
    w_u16(actor_address + 0x3DC, 24);
    w_u16(actor_address + 0x3DE, top);
    w_u16(actor_address + 0x3E4, 152);
    w_u16(actor_address + 0x3E6, top);
    w_u16(actor_address + 0x3EC, 24);
    w_u16(actor_address + 0x3EE, bottom);
    w_u16(actor_address + 0x3F4, 152);
    w_u16(actor_address + 0x3F6, bottom);
}

void camera_update_name_menu(uint32 actor_address)
{
    uint32 state;
    uint32 phase;
    uint32 displacement;
    uint32 cursor;

    FUNCTION_MARKER(0x800CD2A8, "camera");
    state = r_u32(actor_address + 0x49C0);
    phase = r_u32(actor_address + 0x49BC);
    switch (state)
    {
    case 0:
    case 3:
        if ((sint32)phase < 5)
        {
            displacement = (uint32)((sint32)(phase * (state == 0 ? 183u : 193u)) / 4);
            if (state == 0)
            {
                camera_position_name_label(actor_address + 0x29C, displacement - 144, displacement - 32);
                camera_position_name_label(actor_address + 0x2C4, displacement - 5, displacement + 63);
                camera_position_name_label(actor_address + 0x2EC, displacement + 90, displacement + 144);
            }
            else
            {
                camera_position_name_label(actor_address + 0x4CC, displacement - 144, displacement - 40);
                camera_position_name_label(actor_address + 0x4F4, displacement - 42, displacement + 18);
                camera_position_name_label(actor_address + 0x51C, displacement + 17, displacement + 101);
                camera_position_name_label(actor_address + 0x544, displacement + 100, displacement + 144);
            }
        }
        else if ((sint32)phase < 9)
        {
            displacement = (uint32)((sint32)((phase - 4) * 58) / 4);
            if (state == 0)
            {
                w_u32(actor_address + 0x708, 0);
                w_u32(actor_address + 0x70C, 0);
                w_u32(actor_address + 0x710, 0);
                w_u32(actor_address + 0x720, 1024);
                w_u32(actor_address + 0x724, 1024);
                w_u32(actor_address + 0x728, 1024);
                camera_position_name_field(actor_address, 0x38C, 39, 151, 89 - displacement);
            }
            else
            {
                w_u32(actor_address + 0x740, 0);
                w_u32(actor_address + 0x744, 0);
                w_u32(actor_address + 0x748, 0);
                w_u32(actor_address + 0x74C, 0);
                w_u32(actor_address + 0x75C, 1024);
                w_u32(actor_address + 0x724, 1024);
                w_u32(actor_address + 0x728, 1024);
                camera_position_name_field(actor_address, 0x5E4, 49, 153, 89 - displacement);
            }
            camera_position_name_keyboard(actor_address, 105 - displacement, 159 - displacement);
        }
        else
        {
            camera_set_panel_quads_200(actor_address, (uint32)-98, 65, 10, 8, 255);
            w_u32(actor_address + 0x49C0, 1);
            w_u32(actor_address + 0x49C4, 0);
        }
        break;
    case 1:
        camera_set_label_layout(actor_address + 0x4A2C, 68, 162, 16);
        camera_set_label_color(actor_address + 0x4A2C, 112, 192, 128);
        /* CAF38 leaves the shifted blue component in A3 */
        camera_draw_formatted_label(actor_address + 0x9A4, actor_address + 0x4A2C, actor_address + 0x4A18, 0x00800000);
        cursor = r_u32(actor_address + 0x49E4);
        set_ui_text_position(cursor * 9 + 68, 167, 16);
        set_ui_text_color(112, 192, 128);
        draw_ui_text(0x800D2E1C, NULL, 0);
        camera_handle_name_input(actor_address);
        break;
    case 2:
    case 4:
        if ((sint32)phase < 5)
        {
            displacement = (uint32)((sint32)(phase * 58) / 4);
            if (state == 2)
                camera_position_name_field(actor_address, 0x38C, 39, 151, displacement + 31);
            else
                camera_position_name_field(actor_address, 0x5E4, 49, 153, displacement + 31);
            camera_position_name_keyboard(actor_address, displacement + 47, displacement + 101);
        }
        else if ((sint32)phase < 9)
        {
            displacement = (uint32)((sint32)((phase - 4) * (state == 2 ? 183u : 193u)) / 4);
            if (state == 2)
            {
                w_u32(actor_address + 0x708, 512);
                w_u32(actor_address + 0x70C, 512);
                w_u32(actor_address + 0x710, 512);
                w_u32(actor_address + 0x720, 0);
                w_u32(actor_address + 0x724, 0);
                w_u32(actor_address + 0x728, 0);
                camera_position_name_label(actor_address + 0x29C, 39 - displacement, 151 - displacement);
                camera_position_name_label(actor_address + 0x2C4, 178 - displacement, 246 - displacement);
                camera_position_name_label(actor_address + 0x2EC, 273 - displacement, 327 - displacement);
            }
            else
            {
                w_u32(actor_address + 0x740, 512);
                w_u32(actor_address + 0x744, 512);
                w_u32(actor_address + 0x748, 512);
                w_u32(actor_address + 0x74C, 512);
                w_u32(actor_address + 0x75C, 0);
                w_u32(actor_address + 0x724, 0);
                w_u32(actor_address + 0x728, 0);
                camera_position_name_label(actor_address + 0x4CC, 49 - displacement, 153 - displacement);
                camera_position_name_label(actor_address + 0x4F4, 151 - displacement, 211 - displacement);
                camera_position_name_label(actor_address + 0x51C, 210 - displacement, 294 - displacement);
                camera_position_name_label(actor_address + 0x544, 293 - displacement, 337 - displacement);
            }
        }
        else
        {
            w_u32(actor_address + 0x28, 3);
            w_u32(actor_address + 0x2C, state == 2 ? 0 : 3);
            w_u32(actor_address + 0x49BC, 0);
            camera_set_panel_quads_400(actor_address, (uint32)-144, 90, state == 2 ? 112 : 104, 12, 255);
        }
        break;
    default:
        break;
    }
}

static uint32 camera_draw_photo_heading(uint32 actor_address)
{
    set_ui_text_position(26, 14, 0);
    set_ui_text_color(58, 92, 78);
    draw_ui_text(actor_address + 0x4A58, NULL, 0);
    set_ui_text_position(75, 14, 0);
    set_ui_text_color(58, 92, 78);
    draw_ui_text(actor_address + 0x4A61, NULL, 0);
    camera_set_label_layout(actor_address + 0x4A2C, 83, 13, 16);
    camera_set_label_color(actor_address + 0x4A2C, 86, 137, 116);
    return camera_draw_formatted_label(actor_address + 0x9A4, actor_address + 0x4A2C, actor_address + 0x49D0, 0x00740000);
}

uint32 camera_update_photo_confirmation(uint32 actor_address)
{
    uint32 input_address;
    uint32 state;
    uint32 phase;
    uint32 pressed;
    uint32 displacement;
    uint32 step;
    uint32 top;
    uint32 bottom;
    uint32 panel_top;
    uint32 panel_bottom;
    uint32 label_top;

    FUNCTION_MARKER(0x800CE7C8, "camera");
    input_address = r_u32(actor_address + 0x24);
    state = r_u32(actor_address + 0x4A3C);
    phase = r_u32(actor_address + 0x49BC);
    pressed = r_u16(input_address + 2);
    if (state == 1)
    {
        camera_draw_photo_heading(actor_address);
        return camera_handle_photo_confirmation(actor_address);
    }
    if ((sint32)state < 2)
    {
        if (state)
            return (sint32)phase < 5;
        if ((sint32)phase < 5)
        {
            displacement = (uint32)((sint32)(phase * 167) / 4);
            camera_position_name_label(actor_address + 0x4CC, -144u - displacement, -40u - displacement);
            camera_position_name_label(actor_address + 0x4F4, -42u - displacement, 18 - displacement);
            camera_position_name_label(actor_address + 0x51C, 17 - displacement, 101 - displacement);
        }
        else if ((sint32)phase < 7)
        {
            step = phase - 4;
            top = 90 - step * 15;
            bottom = top + 12;
            panel_top = 140 - (uint32)((sint32)(step * 55) / 2);
            panel_bottom = panel_top + 27;
            label_top = step * 16 + 90;
            w_u16(actor_address + 0x636, top);
            w_u16(actor_address + 0x63E, top);
            w_u16(actor_address + 0x56E, panel_top);
            w_u16(actor_address + 0x576, panel_top);
            w_u16(actor_address + 0x596, panel_top);
            w_u16(actor_address + 0x59E, panel_top);
            w_u32(actor_address + 0x764, 1024);
            w_u32(actor_address + 0x750, 1024);
            w_u32(actor_address + 0x754, 1024);
            w_u16(actor_address + 0x634, (uint32)-150);
            w_u16(actor_address + 0x644, (uint32)-150);
            w_u16(actor_address + 0x56C, (uint32)-160);
            w_u16(actor_address + 0x57C, (uint32)-160);
            w_u16(actor_address + 0x59C, 160);
            w_u16(actor_address + 0x5AC, 160);
            w_u16(actor_address + 0x63C, (uint32)-66);
            w_u16(actor_address + 0x64C, (uint32)-66);
            w_u32(actor_address + 0x740, 0);
            w_u32(actor_address + 0x744, 0);
            w_u32(actor_address + 0x748, 0);
            w_u16(actor_address + 0x646, bottom);
            w_u16(actor_address + 0x64E, bottom);
            w_u16(actor_address + 0x574, 0);
            w_u16(actor_address + 0x57E, panel_bottom);
            w_u16(actor_address + 0x584, 0);
            w_u16(actor_address + 0x586, panel_bottom);
            w_u16(actor_address + 0x594, 0);
            w_u16(actor_address + 0x5A4, 0);
            w_u16(actor_address + 0x5A6, panel_bottom);
            w_u16(actor_address + 0x5AE, panel_bottom);
            w_u16(actor_address + 0x544, 100);
            w_u16(actor_address + 0x546, label_top);
            w_u16(actor_address + 0x54C, 144);
            w_u16(actor_address + 0x54E, label_top);
            w_u16(actor_address + 0x554, 100);
            w_u16(actor_address + 0x556, label_top + 12);
            w_u16(actor_address + 0x55C, 144);
            w_u16(actor_address + 0x55E, label_top + 12);
        }
        else if (phase == 7)
        {
            w_u32(actor_address + 0x74C, 0);
        }
        else if (phase == 8 || phase == 9)
        {
            if (r_s32(0x800ADA50) % 32 >= 11)
                draw_flat_triangle(actor_address + 0x9A4, 0x800C5B84);
            if (!(pressed & 0x60))
            {
                w_u32(actor_address + 0x49BC, r_u32(actor_address + 0x49BC) - 1);
            }
            else if (phase == 8)
            {
                w_u32(actor_address + 0x750, 0);
                w_u32(actor_address + 0x754, 0);
                w_u32(actor_address + 0x758, 1024);
                w_u32(actor_address + 0x768, 1024);
            }
        }
        else if (phase == 10)
        {
            w_u32(actor_address + 0x76C, 1024);
            w_u32(actor_address + 0x770, 1024);
            w_u16(actor_address + 0x684, (uint32)-160);
            w_u16(actor_address + 0x694, (uint32)-160);
            w_u16(actor_address + 0x696, 112);
            w_u16(actor_address + 0x69E, 112);
            w_u16(actor_address + 0x6BE, 112);
            w_u16(actor_address + 0x6C6, 112);
            w_u32(actor_address + 0x758, 0);
            w_u32(actor_address + 0x768, 0);
            w_u16(actor_address + 0x686, 85);
            w_u16(actor_address + 0x68C, 0);
            w_u16(actor_address + 0x68E, 85);
            w_u16(actor_address + 0x69C, 0);
            w_u16(actor_address + 0x6AC, 0);
            w_u16(actor_address + 0x6AE, 85);
            w_u16(actor_address + 0x6B4, 160);
            w_u16(actor_address + 0x6B6, 85);
            w_u16(actor_address + 0x6BC, 0);
            w_u16(actor_address + 0x6C4, 160);
            w_u32(actor_address + 0x4A3C, 1);
            w_u32(actor_address + 0x4A40, 0);
            camera_set_panel_quads_200(actor_address, 78, 92, 28, 12, 255);
        }
        return camera_draw_photo_heading(actor_address);
    }
    if (state == 2)
        return camera_update_panel_transition(actor_address);
    if (state != 3)
        return (sint32)phase < 3;
    if ((sint32)phase < 3)
    {
        top = phase * 15 + 60;
        bottom = phase * 15 + 72;
        displacement = (uint32)((sint32)(phase * 55) / 2);
        label_top = 122 - phase * 16;
        w_u16(actor_address + 0x636, top);
        w_u16(actor_address + 0x63E, top);
        w_u16(actor_address + 0x686, displacement + 85);
        w_u16(actor_address + 0x68E, displacement + 85);
        w_u16(actor_address + 0x6AE, displacement + 85);
        w_u16(actor_address + 0x6B6, displacement + 85);
        w_u32(actor_address + 0x74C, 512);
        w_u16(actor_address + 0x634, (uint32)-150);
        w_u16(actor_address + 0x644, (uint32)-150);
        w_u16(actor_address + 0x684, (uint32)-160);
        w_u16(actor_address + 0x694, (uint32)-160);
        w_u16(actor_address + 0x6B4, 160);
        w_u16(actor_address + 0x6C4, 160);
        w_u16(actor_address + 0x696, displacement + 112);
        w_u16(actor_address + 0x69E, displacement + 112);
        w_u16(actor_address + 0x6BE, displacement + 112);
        w_u16(actor_address + 0x6C6, displacement + 112);
        w_u16(actor_address + 0x544, 100);
        w_u16(actor_address + 0x554, 100);
        w_u16(actor_address + 0x63C, (uint32)-66);
        w_u16(actor_address + 0x646, bottom);
        w_u16(actor_address + 0x64C, (uint32)-66);
        w_u16(actor_address + 0x64E, bottom);
        w_u16(actor_address + 0x68C, 0);
        w_u16(actor_address + 0x69C, 0);
        w_u16(actor_address + 0x6AC, 0);
        w_u16(actor_address + 0x6BC, 0);
        w_u16(actor_address + 0x546, label_top);
        w_u16(actor_address + 0x54C, 144);
        w_u16(actor_address + 0x54E, label_top);
        w_u16(actor_address + 0x556, label_top + 12);
        w_u16(actor_address + 0x55C, 144);
        w_u16(actor_address + 0x55E, label_top + 12);
    }
    else if ((sint32)phase < 7)
    {
        displacement = (uint32)((sint32)((phase - 2) * 167) / 4);
        w_u32(actor_address + 0x740, 512);
        w_u32(actor_address + 0x744, 512);
        w_u32(actor_address + 0x748, 512);
        w_u32(actor_address + 0x76C, 0);
        w_u32(actor_address + 0x770, 0);
        w_u32(actor_address + 0x764, 0);
        camera_position_name_label(actor_address + 0x4CC, displacement - 311, displacement - 207);
        camera_position_name_label(actor_address + 0x4F4, displacement - 209, displacement - 149);
        camera_position_name_label(actor_address + 0x51C, displacement - 150, displacement - 66);
    }
    else
    {
        w_u32(actor_address + 0x2C, 5);
        w_u32(actor_address + 0x28, state);
        camera_set_panel_quads_400(actor_address, 17, 90, 84, 12, 255);
        w_u32(actor_address + 0x49BC, 0);
    }
    return camera_draw_photo_heading(actor_address);
}

static void camera_update_picture_editor(uint32 actor_address)
{
    uint32 state;
    uint32 result;
    uint32 procedure;

    state = r_u32(actor_address + 0x28);
    switch (state)
    {
    case 1:
        camera_load_picture(actor_address);
        result = r_u32(actor_address + 0x49B8);
        w_u32(actor_address + 0x28, 3);
        if (!result)
        {
            w_u32(actor_address + 0x708, 512);
            w_u32(actor_address + 0x70C, 512);
            w_u32(actor_address + 0x710, 512);
            w_u32(actor_address + 0x2C, 0);
            w_u32(actor_address + 0x49BC, 0);
            w_u32(actor_address + 0x700, 1536);
            w_u32(actor_address + 0x704, 1536);
            w_u32(actor_address + 0x714, 1536);
            w_u32(actor_address + 0x718, 1536);
            w_u32(actor_address + 0x71C, 1536);
            camera_set_panel_quads_400(actor_address, (uint32)-144, 90, 112, 12, 255);
        }
        else
        {
            w_u32(actor_address + 0x2C, 3);
            w_u32(actor_address + 0x740, 512);
            w_u32(actor_address + 0x744, 512);
            w_u32(actor_address + 0x748, 512);
            w_u32(actor_address + 0x74C, 512);
            w_u32(actor_address + 0x49BC, 0);
            w_u32(actor_address + 0x700, 1536);
            w_u32(actor_address + 0x704, 1536);
            w_u32(actor_address + 0x714, 1536);
            w_u32(actor_address + 0x718, 1536);
            w_u32(actor_address + 0x71C, 1536);
            camera_set_panel_quads_400(actor_address, (uint32)-144, 90, 104, 12, 255);
            w_u16(actor_address + 0x4CC, (uint32)-144);
            w_u16(actor_address + 0x4DC, (uint32)-144);
            w_u16(actor_address + 0x4D4, (uint32)-40);
            w_u16(actor_address + 0x4E4, (uint32)-40);
            w_u16(actor_address + 0x4F4, (uint32)-42);
            w_u16(actor_address + 0x504, (uint32)-42);
            w_u16(actor_address + 0x4FC, 18);
            w_u16(actor_address + 0x50C, 18);
            w_u16(actor_address + 0x51C, 17);
            w_u16(actor_address + 0x52C, 17);
            w_u16(actor_address + 0x524, 101);
            w_u16(actor_address + 0x534, 101);
            w_u16(actor_address + 0x4CE, 90);
            w_u16(actor_address + 0x4D6, 90);
            w_u16(actor_address + 0x4DE, 102);
            w_u16(actor_address + 0x4E6, 102);
            w_u16(actor_address + 0x4F6, 90);
            w_u16(actor_address + 0x4FE, 90);
            w_u16(actor_address + 0x506, 102);
            w_u16(actor_address + 0x50E, 102);
            w_u16(actor_address + 0x51E, 90);
            w_u16(actor_address + 0x526, 90);
            w_u16(actor_address + 0x52E, 102);
            w_u16(actor_address + 0x536, 102);
            w_u16(actor_address + 0x544, 100);
            w_u16(actor_address + 0x546, 90);
            w_u16(actor_address + 0x54C, 144);
            w_u16(actor_address + 0x54E, 90);
            w_u16(actor_address + 0x554, 100);
            w_u16(actor_address + 0x556, 102);
            w_u16(actor_address + 0x55C, 144);
            w_u16(actor_address + 0x55E, 102);
        }
        break;
    case 4:
        camera_draw_photo_heading(actor_address);
        camera_update_name_menu(actor_address);
        break;
    case 5:
        camera_draw_photo_heading(actor_address);
        camera_update_color_menu(actor_address);
        break;
    case 6:
        camera_update_photo_confirmation(actor_address);
        break;
    case 9:
        procedure = r_u32(actor_address + 0x20);
        gcl_exec_procedure(procedure, 0, NULL);
        request_actor_destruction(actor_address);
        break;
    default:
        break;
    }
}

typedef struct CAMERA_ALBUM_ITEM
{
    uint32 index;
    char label[48];
} CAMERA_ALBUM_ITEM;

typedef struct CAMERA_NATIVE_ALBUM
{
    uint32 actor_address;
    CAMERA_ALBUM_ITEM *items;
    uint32 count;
    uint32 selection;
    uint32 picture_address;
    sint32 error;
} CAMERA_NATIVE_ALBUM;

static CAMERA_NATIVE_ALBUM native_album;

static void camera_native_album_release_picture(void)
{
    uint32 address = native_album.picture_address;

    if (!address)
        return;
    free_heap_block(2, address);
    if (r_u32(0x800D3254) == address)
    {
        w_u32(0x800D3254, 0);
        w_u32(0x800D3250, 0);
    }
    native_album.picture_address = 0;
}

static void camera_native_album_destroy(uint32 actor_address)
{
    if (native_album.actor_address != actor_address)
        return;
    camera_native_album_release_picture();
    free(native_album.items);
    memset(&native_album, 0, sizeof(native_album));
}

static sint32 camera_native_album_reload(void)
{
    CAMERA_ALBUM_ITEM *items = NULL;
    uint32 *indices = NULL;
    uint8 *record = NULL;
    uint32 index;
    uint32 offset;
    uint32 title_bytes;
    uint32 name_bytes;
    uint32 character;
    uint32 lead;
    uint32 trail;
    sint32 number;
    sint32 count;
    sint32 loaded;
    char name[17];

    count = list_save_records(0x544F4850, NULL, 0);
    if (count < 0 || count > 64)
        goto failed;
    if (count)
    {
        indices = (uint32 *)malloc(count * sizeof(*indices));
        items = (CAMERA_ALBUM_ITEM *)malloc(count * sizeof(*items));
        record = (uint8 *)malloc(16197);
        if (!indices || !items || !record)
            goto failed;
        loaded = list_save_records(0x544F4850, indices, count);
        if (loaded < 0)
            goto failed;
        count = loaded;
        for (index = 0; index < (uint32)count; ++index)
        {
            loaded = load_record(0x544F4850, indices[index], record, 16197);
            if (!camera_native_photo_record_valid(record, loaded))
                goto failed;
            title_bytes = xport_load_le32(record + 4);
            number = (record[16 + 19] - 0x4F) * 10 + record[16 + 21] - 0x4F;
            name_bytes = 0;
            for (offset = 24; offset + 1 < title_bytes; offset += 2)
            {
                lead = record[16 + offset];
                trail = record[16 + offset + 1];
                character = (trail + 0xE1) & 0xFF;
                if (lead == 0x81)
                {
                    switch (trail)
                    {
                    case 0x40: character = ' '; break;
                    case 0x46: character = ':'; break;
                    case 0x48: character = '?'; break;
                    case 0x49: character = '!'; break;
                    case 0x6D: character = '['; break;
                    case 0x6E: character = ']'; break;
                    default: goto failed;
                    }
                }
                if (!character)
                    break;
                name[name_bytes++] = character;
            }
            name[name_bytes] = 0;
            items[index].index = indices[index];
            format_string(items[index].label, "PHOTO %02d %s", number, name);
        }
    }
    free(record);
    free(indices);
    free(native_album.items);
    native_album.items = items;
    native_album.count = count;
    if (!count || native_album.selection >= (uint32)count)
        native_album.selection = 0;
    native_album.error = 0;
    return 1;
failed:
    free(record);
    free(indices);
    free(items);
    native_album.error = 1;
    return -1;
}

static sint32 camera_native_album_begin(uint32 actor_address)
{
    if (native_album.actor_address && native_album.actor_address != actor_address)
        return -1;
    native_album.actor_address = actor_address;
    camera_native_album_reload();
    return 0;
}

static void camera_draw_native_album_text(uint32 actor_address, uint32 x, uint32 y, uint32 color, const char *text)
{
    uint32 layout[4];

    layout[0] = x;
    layout[1] = y;
    layout[2] = 0;
    layout[3] = color;
    draw_small_text(actor_address + 0x9A4, xport_host_ref(layout), xport_host_ref((void *)text));
}

static void camera_native_album_close_editor(uint32 actor_address)
{
    uint32 dirty = r_u32(actor_address + 0x4A64);
    sint32 result;

    if (dirty)
    {
        if (!native_album.picture_address || native_album.selection >= native_album.count)
        {
            native_album.error = 3;
            return;
        }
        result = camera_save_native_picture(actor_address, native_album.items[native_album.selection].index);
        if (result != 1)
        {
            native_album.error = 3;
            return;
        }
    }
    w_u32(actor_address + 0x4A64, 0);
    w_u32(actor_address + 0x28, 0);
    camera_clear_actor_word_arrays(actor_address);
    w_u32(actor_address + 0x49BC, 0);
    camera_native_album_release_picture();
    native_album.error = 0;
    if (dirty)
        camera_native_album_reload();
}

static void camera_handle_native_photo_actions(uint32 actor_address)
{
    uint32 input_address = r_u32(actor_address + 0x24);
    uint32 pressed = r_u16(input_address + 2);
    uint32 selection = r_u32(actor_address + 0x2C);

    if ((pressed & 0x40) || ((pressed & 0x20) && (selection == 2 || selection == 6)))
    {
        function_8003483c(0, 63, 33);
        camera_native_album_close_editor(actor_address);
        return;
    }
    camera_handle_action_input(actor_address);
}

static void camera_update_native_album_list(uint32 actor_address)
{
    uint32 input_address = r_u32(actor_address + 0x24);
    uint32 pressed = r_u16(input_address + 2);
    uint32 first;
    uint32 index;
    uint32 color;
    sint32 result;

    if (pressed & 0x40)
    {
        function_8003483c(0, 63, 33);
        w_u32(actor_address + 0x28, 9);
        return;
    }
    if (native_album.error == 1)
    {
        if (pressed & 0x20)
            camera_native_album_reload();
    }
    else if (native_album.count)
    {
        if ((pressed & 0x1000) && native_album.selection)
        {
            --native_album.selection;
            function_8003483c(0, 63, 31);
        }
        else if ((pressed & 0x4000) && native_album.selection + 1 < native_album.count)
        {
            ++native_album.selection;
            function_8003483c(0, 63, 31);
        }
        if (pressed & 0x20)
        {
            result = camera_read_native_picture(native_album.items[native_album.selection].index);
            if (result == 1)
            {
                native_album.picture_address = r_u32(0x800D3254);
                native_album.error = 0;
                function_8003483c(0, 63, 32);
                w_u32(actor_address + 0x28, 1);
                w_u32(actor_address + 0x4A64, 0);
                for (index = 0; index < 16; ++index)
                {
                    w_u8(actor_address + 0x49D0 + index, ' ');
                    w_u8(actor_address + 0x4A18 + index, ' ');
                }
                w_u8(actor_address + 0x49E0, 0);
                w_u8(actor_address + 0x4A28, 0);
                return;
            }
            if (!result)
                camera_native_album_reload();
            else
                native_album.error = 2;
        }
    }
    camera_draw_native_album_text(actor_address, 32, 24, 0x66748956, "PHOTO");
    if (native_album.error == 1)
        camera_draw_native_album_text(actor_address, 32, 48, 0x66C0C0C0, "UNABLE TO LOAD PHOTOS");
    else if (!native_album.count)
        camera_draw_native_album_text(actor_address, 32, 48, 0x66C0C0C0, "NO PHOTO DATA");
    else
    {
        first = native_album.selection < 6 ? 0 : native_album.selection - 5;
        for (index = first; index < native_album.count && index < first + 6; ++index)
        {
            color = index == native_album.selection ? 0x66C0C0C0 : 0x66748956;
            camera_draw_native_album_text(actor_address, 32, 52 + (index - first) * 20, color, native_album.items[index].label);
        }
        if (native_album.error == 2)
            camera_draw_native_album_text(actor_address, 32, 192, 0x66C0C0C0, "UNABLE TO LOAD PHOTO");
    }
}

void camera_update_browser(uint32 actor_address)
{
    uint32 state;

    FUNCTION_MARKER(0x800D0A48, "camera");
    state = r_u32(actor_address + 0x28);

    switch (state)
    {
    case 0:
        camera_update_native_album_list(actor_address);
        break;
    case 1:
    case 4:
    case 5:
    case 6:
    case 9:
        camera_update_picture_editor(actor_address);
        break;
    case 3:
        camera_draw_photo_heading(actor_address);
        camera_handle_native_photo_actions(actor_address);
        if (native_album.error == 3)
            camera_draw_native_album_text(actor_address, 32, 192, 0x66C0C0C0, "UNABLE TO SAVE PHOTO");
        break;
    case 7:
    case 8:
        camera_native_album_close_editor(actor_address);
        break;
    default:
        break;
    }
}
