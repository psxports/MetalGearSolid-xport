#include "batch.h"
#include "psx.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

uint32 font_character_metrics(sint32 code)
{
    uint32 index = (uint32)code;
    uint32 table_address;

    FUNCTION_MARKER(0x80047730, "SLUS_005.94");
    if (code > 0)
    {
        if (code >= 129)
            index -= 34;
        index -= 32;
    }
    table_address = r_u32(0x800ADE28);
    return r_u32(table_address + (index << 2));
}

uint32 font_blit_character(uint32 pixels_address, sint32 x, sint32 y, uint32 row_bytes, uint32 code)
{
    uint32 destination;
    uint32 metrics;
    uint32 width;
    uint32 glyph_address;
    uint32 color;
    uint32 packed_color;
    uint32 top;
    uint32 shadow_address;
    uint32 row_address;
    uint32 glyph_bits;
    uint32 remaining;
    uint32 initial_phase;
    uint32 phase;
    uint32 value;
    uint32 row;
    uint32 column;
    sint32 remainder;

    FUNCTION_MARKER(0x80047A84, "SLUS_005.94");
    destination = pixels_address + (uint32)(x / 2) + (uint32)y * row_bytes;
    code &= 0xFF;
    if (!code)
    {
        remaining = 18;
        remainder = x % 2;
        color = r_u32(0x800ADE3C);
        destination += row_bytes * 5;
        packed_color = (color << 6) | 0x33 | (color << 2);
        if (remainder > 0)
        {
            remaining = (uint32)remainder + 16;
            value = r_u8(destination);
            value |= (packed_color & 0xFF) >> (((uint32)remainder << 2) & 31);
            w_u8(destination, value);
            ++destination;
        }
        while (remaining >= 2)
        {
            value = r_u8(destination);
            remaining -= 2;
            w_u8(destination, value | packed_color);
            ++destination;
        }
        if (remaining)
        {
            phase = (2u - remaining) << 2;
            value = (packed_color & 0xFF) << ((4u - phase) & 31);
            value |= r_u8(destination);
            w_u8(destination, value);
        }
        return 18;
    }
    if (code == 0xFF)
        return 0;
    metrics = font_character_metrics((sint32)code);
    width = (metrics >> 24) & 0xF;
    glyph_address = r_u32(0x800ADE2C) + (metrics & 0xFFFFFF);
    if (r_u32(0x800ADE38))
    {
        top = (uint32)y - (r_u32(0x800ADE30) ? 4u : 2u);
        color = r_u32(0x800ADE3C);
        packed_color = (color << 2) | (color << 6) | 0x33;
        phase = (uint32)x + ((width + 1) >> 1) - 1;
        shadow_address = pixels_address + (uint32)((sint32)phase / 2);
        row_address = shadow_address + (top - 1) * row_bytes;
        value = r_u8(row_address);
        w_u8(row_address, value | packed_color);
        row_address = shadow_address + top * row_bytes;
        value = r_u8(row_address);
        w_u8(row_address, value | packed_color);
    }
    glyph_bits = r_u8(glyph_address);
    ++glyph_address;
    color = r_u32(0x800ADE3C) << 2;
    remaining = 4;
    destination += row_bytes * (metrics >> 28);
    initial_phase = (1u - (uint32)(x % 2)) << 2;
    for (row = 0; row < 12; ++row)
    {
        phase = initial_phase;
        row_address = destination;
        for (column = 0; column < width; ++column)
        {
            value = (glyph_bits & 0xFF) >> 6;
            --remaining;
            if (!remaining)
            {
                glyph_bits = r_u8(glyph_address);
                ++glyph_address;
                remaining = 4;
            }
            else
                glyph_bits <<= 2;
            value = ((color | value) & 0xFF) << ((4u - phase) & 31);
            value |= r_u8(row_address);
            w_u8(row_address, value);
            if (!phase)
            {
                ++row_address;
                phase = 4;
            }
            else
                phase = 0;
        }
        destination += row_bytes;
    }
    return width;
}

uint32 font_glyph_index(uint32 code)
{
    uint32 index;
    uint32 bank;
    uint32 cell;

    FUNCTION_MARKER(0x80047634, "SLUS_005.94");
    code &= 0xFFFF9FFF;
    if ((sint32)code <= 0x81FF)
        index = code - 0x8101;
    else if ((sint32)code <= 0x82FF)
        index = code - 0x8201;
    else if ((sint32)code <= 0x95FF)
        index = code - ((uint32)((sint32)code / 256) + 0x8F71);
    else if ((sint32)code <= 0x99FF)
        index = (code - ((uint32)((sint32)code / 256) + 0x956B)) | 0x1000;
    else
    {
        bank = (uint32)((sint32)(code - 0x9A00) / 512);
        cell = code - ((bank << 9) + 0x9A00);
        index = (cell - ((uint32)((sint32)cell / 256) + 1)) | ((bank + 2) << 12);
    }
    return index + 1;
}

uint32 font_blit_glyph(uint32 pixels_address, sint32 x, sint32 y, uint32 row_bytes, uint32 glyph_address)
{
    uint32 color;
    uint32 packed_color;
    uint32 destination;
    uint32 row_address;
    uint32 top;
    uint32 shadow_address;
    uint32 row;
    uint32 column;
    uint32 value;
    uint32 glyph_bits;
    uint32 remaining;
    uint32 phase;
    uint32 initial_phase;

    FUNCTION_MARKER(0x80047760, "SLUS_005.94");
    color = r_u32(0x800ADE3C);
    packed_color = (color << 6) | (color << 2);
    if (r_u32(0x800ADE38))
    {
        top = (uint32)y - (r_u32(0x800ADE30) ? 4u : 2u);
        shadow_address = pixels_address + (uint32)((sint32)((uint32)x + 5) / 2);
        row_address = shadow_address + (top - 1) * row_bytes;
        value = r_u8(row_address);
        w_u8(row_address, value | packed_color | 0x33);
        row_address = shadow_address + top * row_bytes;
        value = r_u8(row_address);
        w_u8(row_address, value | packed_color | 0x33);
    }
    destination = pixels_address + (uint32)(x / 2) + (uint32)y * row_bytes;
    if (!((uint32)x & 1))
    {
        if (!glyph_address)
        {
            for (row = 0; row < 12; ++row)
            {
                for (column = 0; column < 6; ++column)
                    w_u8(destination + column, packed_color);
                destination += row_bytes;
            }
        }
        else
        {
            for (row = 0; row < 12; ++row)
            {
                row_address = destination;
                for (column = 0; column < 3; ++column)
                {
                    value = r_u8(glyph_address);
                    w_u8(row_address, packed_color | (value >> 6) | (value & 0x30));
                    value = r_u8(glyph_address);
                    ++glyph_address;
                    w_u8(row_address + 1, packed_color | ((value & 0xC) >> 2) | ((value & 3) << 4));
                    row_address += 2;
                }
                destination += row_bytes;
            }
        }
    }
    else if (!glyph_address)
    {
        for (row = 0; row < 12; ++row)
        {
            value = r_u8(destination);
            w_u8(destination, (value & 0xF) | (packed_color & 0xF0));
            for (column = 1; column < 6; ++column)
                w_u8(destination + column, packed_color);
            value = r_u8(destination + 6);
            w_u8(destination + 6, (value & 0xF0) | (packed_color & 0xF));
            destination += row_bytes;
        }
    }
    else
    {
        initial_phase = (1u - ((uint32)x - ((uint32)(x / 2) << 1))) << 2;
        color = r_u32(0x800ADE3C) << 2;
        glyph_bits = r_u8(glyph_address);
        remaining = 4;
        for (row = 0; row < 12; ++row)
        {
            row_address = destination;
            phase = initial_phase;
            for (column = 0; column < 12; ++column)
            {
                value = color | ((glyph_bits & 0xFF) >> 6);
                --remaining;
                if (!remaining)
                {
                    ++glyph_address;
                    glyph_bits = r_u8(glyph_address);
                    remaining = 4;
                }
                else
                    glyph_bits <<= 2;
                value = (value & 0xFF) << ((4u - phase) & 31);
                value |= r_u8(row_address);
                w_u8(row_address, value);
                if (!phase)
                {
                    ++row_address;
                    phase = 4;
                }
                else
                    phase = 0;
            }
            destination += row_bytes;
        }
    }
    return 0;
}

uint32 read_controller_report(uint32 port, uint8 *report)
{
    sint32 status;
    uint32 first_buttons;
    uint32 offset;
    uint32 type;
    uint32 buttons;
    uint32 analog;

    FUNCTION_MARKER(0x8008EC04, "SLUS_005.94");
    if (!port)
    {
        status = r_s16(0x800C3C48);
        port = 1;
        if (status <= 0)
            port = 2;
        else if (status == 1)
        {
            first_buttons = r_u16(0x800C3C4A);
            if (first_buttons == 0xFFFF && r_s16(0x800C3C50) != 0)
            {
                if (r_u16(0x800C3C52) != first_buttons)
                    port = 2;
            }
        }
    }
    offset = (port - 1) << 3;
    if (r_s16(0x800C3C48 + offset) <= 0)
    {
        report[0] = 0xFF;
        return 0;
    }
    report[0] = (uint8)port;
    buttons = r_u16(0x800C3C4A + offset);
    xport_store_le16(report + 2, (uint16)~buttons);
    type = r_u8(0x800C3C48 + offset);
    report[1] = (uint8)type;
    if (type >= 2)
    {
        analog = r_u32(0x800C3C44 + (port << 3));
        xport_store_le32(report + 4, analog);
    }
    return 1;
}

uint32 read_controller_buttons(uint32 unused_argument)
{
    uint32 buttons = 0;

    FUNCTION_MARKER(0x8008EDB8, "SLUS_005.94");
    (void)unused_argument;
    if (r_s16(0x800C3C48) != 0)
        buttons = ~(uint32)r_u16(0x800C3C4A) & 0xFFFF;
    if (r_s16(0x800C3C50) != 0)
        buttons |= ~(uint32)r_u16(0x800C3C52) << 16;
    return buttons;
}

uint32 function_80016e7c(void)
{
    uint32 raw_buttons;
    uint32 mapped_buttons;
    uint32 combined = 0;
    uint32 flags;
    uint32 record = 0x800B2D48;
    uint32 port_index;
    uint32 direction_bits;
    uint32 direction;
    uint32 valid;
    uint32 digital;
    uint32 old_raw;
    uint32 old_mapped;
    uint32 pressed;
    uint32 released;
    uint32 raw_pressed;
    uint32 raw_released;
    uint32 repeat = 0;
    uint32 index;
    uint32 first;
    uint32 second;
    uint32 third;
    uint32 fourth;
    uint32 x;
    uint32 z;
    uint8 report[8];
    uint8 vector[8];
    sint32 type;
    sint32 history_index;

    FUNCTION_MARKER(0x80016E7C, "SLUS_005.94");
    raw_buttons = read_controller_buttons(0);
    mapped_buttons = remap_controller_buttons(raw_buttons);
    if (r_s32(0x800ADAB8) > 0)
        raw_buttons = mapped_buttons = 0;
    else
    {
        flags = r_u32(0x800ADB44);
        if ((sint32)flags >= 0)
        {
            if (flags & 0x40000000)
                raw_buttons = mapped_buttons = r_u32(0x800AE0D8);
            else if (flags & 0x10000000)
                raw_buttons = mapped_buttons = 0;
            else if (flags & 0x08000000)
            {
                flags = r_u32(0x800ADAAC);
                raw_buttons &= flags;
                mapped_buttons &= flags;
            }
        }
    }
    for (port_index = 2; port_index > 0; --port_index)
    {
        valid = read_controller_report(port_index % 2 + 1, report);
        digital = 0;
        if (!valid && (r_u32(0x800ADB44) & 0x40000000) && port_index == 2)
        {
            /* Both stale-type branches converge before any call or observation */
            valid = 1;
            digital = 1;
        }
        if (!valid)
        {
            w_u16(record + 2, 0);
            w_u16(record, 0xFFFF);
        }
        else
        {
            if (!digital)
            {
                type = (sint32)report[1] - 1;
                w_u16(record + 2, (uint16)type);
                digital = type <= 0;
                if (!digital)
                    digital = (r_u32(0x800ADB44) & 0xD0000000) != 0;
            }
            direction_bits = mapped_buttons & 0xF000;
            if (digital)
            {
                w_u16(record + 2, 0);
                direction = 0xFFFFFFFF;
                if (direction_bits)
                {
                    direction = (uint32)r_s16(0x8009FA80 + (direction_bits >> 12) * 2);
                    direction = (direction + r_u32(0x800ADAB0)) & 0xFFF;
                }
                w_u16(record, (uint16)direction);
            }
            else
            {
                if (direction_bits)
                {
                    direction = (uint32)r_s16(0x8009FA80 + (direction_bits >> 11));
                    direction = (direction + r_u32(0x800ADAB0)) & 0xFFF;
                    w_u16(record, (uint16)direction);
                }
                else
                {
                    x = (uint32)(((sint32)report[6] - 128) / 8) << 8;
                    z = (uint32)(((sint32)report[7] - 128) / 8) << 8;
                    xport_store_le16(vector, (uint16)x);
                    xport_store_le16(vector + 4, (uint16)z);
                    direction = 0xFFFFFFFF;
                    if (x + 2047 >= 4095 || z + 2047 >= 4095)
                    {
                        direction = vector_direction(xport_host_ref(vector));
                        direction += r_u32(0x800ADAB0);
                    }
                    w_u16(record, (uint16)direction);
                    map_analog_buttons(&mapped_buttons, report);
                }
                w_u32(record + 4, xport_load_le32(report + 4));
                if ((r_u32(0x800ADB44) & 0x08000000) && !(r_u32(0x800ADAAC) & 0xF000))
                {
                    w_u16(record + 2, 0);
                    w_u16(record, 0xFFFF);
                }
            }
            flags = r_u32(0x800ADAB4);
            w_u32(0x800ADAB4, flags | (1u << port_index));
        }
        record += 16;
        combined |= mapped_buttons << ((2 - port_index) * 16);
        mapped_buttons >>= 16;
    }
    raw_buttons |= combined & 0xF000F000;
    /* The aligned copy reads four words before each group of four stores */
    for (index = 0; index < 32; index += 16)
    {
        first = r_u32(0x800B2D40 + index);
        second = r_u32(0x800B2D44 + index);
        third = r_u32(0x800B2D48 + index);
        fourth = r_u32(0x800B2D4C + index);
        w_u32(0x800B2D60 + index, first);
        w_u32(0x800B2D64 + index, second);
        w_u32(0x800B2D68 + index, third);
        w_u32(0x800B2D6C + index, fourth);
    }
    old_raw = r_u32(0x800AE0D4);
    old_mapped = r_u32(0x800AE0D0);
    w_u32(0x800AE0D4, raw_buttons);
    pressed = combined & ~old_mapped;
    released = ~combined & old_mapped;
    raw_pressed = raw_buttons & ~old_raw;
    raw_released = ~raw_buttons & old_raw;
    w_u32(0x800AE0D0, combined);
    if (pressed)
    {
        for (index = 0; index < 6; ++index)
            repeat |= r_u32(0x800B2D28 + index * 4);
        repeat &= pressed;
    }
    history_index = r_s32(0x800ADA50) % 6;
    w_u32(0x800B2D28 + (uint32)history_index * 4, pressed);
    mapped_buttons = combined;
    record = 0x800B2D40;
    for (index = 4; index > 0; --index)
    {
        if (index == 2)
        {
            mapped_buttons = raw_buttons;
            pressed = raw_pressed;
            released = raw_released;
        }
        w_u16(record, (uint16)mapped_buttons);
        w_u16(record + 2, (uint16)pressed);
        pressed >>= 16;
        w_u16(record + 4, (uint16)released);
        released >>= 16;
        w_u16(record + 6, (uint16)repeat);
        repeat >>= 16;
        record += 16;
        mapped_buttons >>= 16;
    }
    return mapped_buttons;
}

uint32 allocate_resident_block(uint32 bytes)
{
    uint32 top;
    uint32 limit;

    FUNCTION_MARKER(0x80016A04, "SLUS_005.94");
    bytes = (bytes + 3) & 0xFFFFFFFC;
    top = r_u32(0x800AE0C0);
    limit = r_u32(0x800AE148);
    top -= bytes;
    w_u32(0x800AE0C0, top);
    if (top < limit)
    {
        diagnostic_print(0x80010278);
        /* The original deliberately faults with an unaligned store at address 1 */
        abort();
    }
    return r_u32(0x800AE0C0);
}

uint32 begin_resource_read(uint32 destination_address, uint32 sector, uint32 bytes, uint32 callback_address)
{
    uint32 words;

    FUNCTION_MARKER(0x800239C0, "SLUS_005.94");
    w_u32(0x800B75E0, destination_address);
    words = ((bytes ? bytes : 0x7FFF0000) + 3) >> 2;
    w_u32(0x800B75F4, words);
    w_u32(0x800B75F0, words);
    w_u32(0x800B75DC, sector);
    w_u32(0x800B75F8, callback_address);
    w_u32(0x800B75EC, 0);
    w_u32(0x8009FC38, 0);
    w_u32(0x8009FC34, 1);
    return 1;
}

uint32 resource_read_remaining(void)
{
    FUNCTION_MARKER(0x80023A20, "SLUS_005.94");
    return r_u32(0x800B75F4) << 2;
}

uint32 update_stage_index_read(uint32 request_address)
{
    uint32 data_address;
    uint32 bytes;
    uint32 words;

    FUNCTION_MARKER(0x80023E88, "SLUS_005.94");
    if (!r_u32(request_address + 0x14))
    {
        data_address = r_u32(request_address + 8);
        bytes = r_u32(data_address);
        words = (bytes + 3) >> 2;
        w_u32(request_address + 0x18, words);
        w_u32(request_address + 0x1C, words - 512);
        w_u32(0x8009FC40, bytes);
    }
    return 1;
}

uint32 update_stage_header_read(uint32 request_address)
{
    uint32 processed;
    uint32 loader_address;
    uint32 header_address;
    uint32 value;
    uint32 records_address;
    uint32 record_address;
    uint32 words;

    FUNCTION_MARKER(0x800244C4, "SLUS_005.94");
    processed = r_u32(request_address + 0x14);
    loader_address = r_u32(0x800B7A08);
    if (!processed)
    {
        header_address = r_u32(loader_address + 8);
        value = r_u32(loader_address + 8);
        w_u32(loader_address + 4, request_address);
        w_u32(loader_address + 0x0C, header_address);
        w_u32(loader_address + 0x10, value + 4);
        words = (uint32)r_s16(header_address + 2) << 9;
        w_u32(request_address + 0x18, words);
        w_u32(request_address + 0x1C, words - 512);
    }
    header_address = r_u32(loader_address + 0x0C);
    value = r_u8(header_address) - 1;
    w_u8(header_address, value);
    if (value & 0xFF)
        return 1;
    records_address = r_u32(loader_address + 0x10);
    while (r_u8(records_address + 2))
        records_address += 8;
    records_address += 8;
    w_u32(loader_address + 0x18, records_address);
    w_u32(loader_address + 0x20, records_address);
    w_u32(request_address + 0x20, 0x800243E4);
    value = r_u32(loader_address + 0x10);
    w_u32(loader_address + 0x14, value);
    record_address = r_u32(loader_address + 0x14);
    w_u32(loader_address + 0x2C, value);
    process_stage_resource_record(record_address, request_address);
    value = r_u32(loader_address + 0x14);
    w_u32(loader_address + 0x14, value + 8);
    return 2;
}

uint32 update_stage_resource_read(uint32 request_address)
{
    uint32 loader_address;
    uint32 bytes_left;
    uint32 record_address;
    uint32 callback_address;
    uint32 words;
    uint32 data_address;
    uint32 result;
    sint32 words_left;

    FUNCTION_MARKER(0x800243E4, "SLUS_005.94");
    loader_address = r_u32(0x800B7A08);
    bytes_left = r_u32(loader_address + 0x24) - 2048;
    w_u32(loader_address + 0x24, bytes_left);
    if ((sint32)bytes_left > 0)
    {
        callback_address = r_u32(0x8009FC4C);
        words = r_u32(request_address + 0x0C);
        data_address = r_u32(request_address + 8);
        data_address += words << 2;
        if (!callback_address)
        {
            w_u32(loader_address + 0x20, data_address);
            return 1;
        }
        /* The reviewed wave resource branch selects the resident wave loader */
        if (callback_address != 0x80086CEC)
            abort();
        result = update_wave_load_stream(data_address);
        w_u32(request_address + 8, result);
        return 2;
    }
    record_address = r_u32(loader_address + 0x14);
    result = process_stage_resource_record(record_address, request_address);
    if (result)
        result = 2;
    else
    {
        words_left = r_s32(request_address + 0x1C);
        if (words_left > 0)
            diagnostic_print(0x80010788, words_left);
        result = 0;
    }
    record_address = r_u32(loader_address + 0x14);
    w_u32(loader_address + 0x14, record_address + 8);
    return result;
}

uint32 process_stage_resource_record(uint32 record_address, uint32 request_address)
{
    uint32 finalizer;
    uint32 loader_address;
    uint32 mode;
    uint32 extension;
    uint32 value;
    uint32 hash;
    uint32 index;
    uint32 scan_address;
    uint32 diagnostic_record;
    uint32 diagnostic_word;
    uint32 last_record;
    uint32 diagnostic_hash;
    uint32 diagnostic_mode;
    uint32 diagnostic_extension;
    uint32 diagnostic_size;

    FUNCTION_MARKER(0x80024058, "SLUS_005.94");
    finalizer = r_u32(0x8009FC50);
    loader_address = r_u32(0x800B7A08);
    if (finalizer)
    {
        switch (finalizer)
        {
        case 0x800869EC:
            finish_sound_resource_load();
            break;
        case 0x80086ED4:
            finish_wave_resource_load();
            break;
        default:
            abort();
        }
        w_u32(0x8009FC50, 0);
    }
    w_u32(0x8009FC4C, 0);
    mode = r_u8(record_address + 2);
    switch (mode)
    {
    case 0:
        return 0;
    case 's':
        extension = r_u8(record_address + 3);
        switch (extension)
        {
        case 'b':
            value = r_u32(0x800AE148);
            w_u32(request_address + 8, value);
            break;
        case 'w':
            index = r_u16(0x8009FC58);
            hash = r_u16(record_address);
            value = r_u16(0x8009FC54 + index * 2);
            if (value != hash)
            {
                value = begin_wave_resource_load();
                w_u32(request_address + 8, value);
                w_u32(0x8009FC50, 0x80086ED4);
                index = r_u16(0x8009FC58);
                w_u32(0x8009FC4C, 0x80086CEC);
                hash = r_u16(record_address);
                w_u16(0x8009FC54 + index * 2, hash);
            }
            else
                w_u32(request_address + 8, 0);
            index = r_u16(0x8009FC58);
            w_u16(0x8009FC58, index + 1);
            break;
        case 'm':
            value = r_u16(0x8009FC5A);
            hash = r_u16(record_address);
            if (value != hash)
            {
                value = begin_song_resource_load();
                w_u32(request_address + 8, value);
                hash = r_u16(record_address);
                w_u32(0x8009FC50, 0x800869EC);
                w_u16(0x8009FC5A, hash);
            }
            else
                w_u32(request_address + 8, 0);
            break;
        case 'e':
            value = r_u16(0x8009FC5C);
            hash = r_u16(record_address);
            if (value != hash)
            {
                value = get_effect_resource_buffer();
                w_u32(request_address + 8, value);
                hash = r_u16(record_address);
                w_u32(0x8009FC50, 0x800869EC);
                w_u16(0x8009FC5C, hash);
            }
            else
                w_u32(request_address + 8, 0);
            break;
        default:
            break;
        }
        value = r_u32(record_address + 4);
        w_u32(loader_address + 0x24, value);
        mode = r_u8(record_address + 2);
        w_u32(loader_address, mode);
        return 1;
    case 'r':
        w_u32(0x800B7A14, 1);
        /* Resident and normal records share the original buffer selection */
    case 'n':
        value = r_s32(record_address + 4) > 81919 ? 0 : 102400;
        value += r_u32(loader_address + 0x18);
        w_u32(loader_address + 0x1C, value);
        value = r_u32(loader_address + 0x1C);
        w_u32(request_address + 8, value);
        w_u32(loader_address + 0x20, value);
        value = r_u32(record_address + 4);
        w_u32(loader_address + 0x24, value);
        return 1;
    case 'c':
        if (r_u32(loader_address) == mode)
            return 1;
        scan_address = r_u32(loader_address + 0x14);
        while (r_u8(scan_address + 2) == 'c')
            scan_address += 8;
        if (r_u8(scan_address - 5) != 255)
        {
            diagnostic_record = r_u32(loader_address + 0x10);
            last_record = scan_address - 8;
            diagnostic_word = diagnostic_record + 4;
            for (;;)
            {
                diagnostic_hash = r_u16(diagnostic_record);
                diagnostic_mode = r_u8(diagnostic_word - 2);
                diagnostic_extension = r_u8(diagnostic_word - 1);
                diagnostic_size = r_u32(diagnostic_word);
                diagnostic_print(0x80010754, diagnostic_hash, diagnostic_mode,
                    diagnostic_extension, diagnostic_size);
                if (diagnostic_record == last_record)
                    diagnostic_print(0x80010764);
                diagnostic_word += 8;
                diagnostic_record += 8;
            }
        }
        value = r_u32(loader_address + 0x18);
        w_u32(request_address + 8, value);
        w_u32(loader_address + 0x20, value);
        value = r_u32(scan_address - 4);
        w_u32(loader_address + 0x14, scan_address - 8);
        w_u32(loader_address + 0x24, value);
        return 1;
    default:
        mode = r_u8(record_address + 2);
        diagnostic_print(0x80010770, mode, mode);
        return 1;
    }
}

uint32 swap_controller_buttons(uint32 buttons, uint32 first, uint32 second)
{
    uint32 result;
    uint32 port;

    FUNCTION_MARKER(0x80016D00, "SLUS_005.94");
    result = buttons;
    for (port = 0; port < 2; ++port)
    {
        result &= ~(first | second);
        if (buttons & first)
            result |= second;
        if (buttons & second)
            result |= first;
        first <<= 16;
        second <<= 16;
    }
    return result;
}

uint32 remap_controller_buttons(uint32 buttons)
{
    uint32 mode;

    FUNCTION_MARKER(0x80016D48, "SLUS_005.94");
    mode = r_u16(0x800B751C) & 7;
    if (mode == 1)
        return swap_controller_buttons(buttons, 0x20, 0x40);
    if (mode == 2)
        return swap_controller_buttons(buttons, 0x20, 0x80);
    return buttons;
}

uint32 map_analog_buttons(uint32 *buttons, const uint8 *report)
{
    uint32 horizontal;
    uint32 vertical;
    uint32 directions;
    uint32 result;

    FUNCTION_MARKER(0x80016DA4, "SLUS_005.94");
    *buttons &= 0xFFFF0FFF;
    horizontal = report[6];
    vertical = report[7];
    directions = 0;
    if (horizontal < 0x40)
        directions = 0x8000;
    else if (horizontal >= 0xC1)
        directions = 0x2000;
    if (vertical < 0x40)
        directions |= 0x1000;
    else if (vertical >= 0xC1)
        directions |= 0x4000;
    result = *buttons | directions;
    *buttons = result;
    return result;
}

uint32 update_demo_resource_read(uint32 request_address)
{
    uint32 words;
    uint32 buffer_address;
    uint32 stop;
    uint32 result;
    uint32 record_address;
    uint32 header;
    uint32 record_bytes;
    uint32 next_address;
    uint32 data_end;
    uint32 limit;
    uint32 base;
    uint32 capacity;
    uint32 needed;
    uint32 available;
    uint32 source_address;
    uint32 destination_address;
    uint32 value;
    uint32 ring_end;
    uint32 sector;

    FUNCTION_MARKER(0x80024CB0, "SLUS_005.94");
    words = r_u32(request_address + 0xC);
    buffer_address = r_u32(request_address + 8);
    stop = r_u32(0x8009FC6C);
    w_u32(0x800B7A38, buffer_address + (words << 2));
    result = 1;
    if (stop || r_u32(0x8009FC70))
        goto stop_read;
    record_address = r_u32(0x800B7A3C);
    for (;;)
    {
        header = r_u32(record_address);
        data_end = r_u32(0x800B7A38);
        record_bytes = (uint32)((sint32)header >> 8);
        next_address = record_address + record_bytes;
        if (data_end - 4 < next_address)
            break;
        record_address = next_address;
        if (r_u8(record_address) == 0xF0)
        {
            w_u32(0x8009FC70, 1);
            w_u32(0x800B7A3C, record_address);
            goto stop_read;
        }
        w_u32(0x800B7A3C, record_address);
    }
    limit = r_u32(0x800B7A28);
    if (limit < next_address || limit < data_end + 0x800)
    {
        base = r_u32(0x800B7A24);
        needed = base + record_bytes - record_address;
        if ((sint32)needed < 0)
            needed += r_u32(0x800B7A2C);
        available = r_u32(0x800B7A34) - record_address;
        if ((sint32)available < 0)
            available += r_u32(0x800B7A2C);
        if ((sint32)available < (sint32)needed)
        {
            w_u32(0x8009FC74, record_address);
            goto stop_read;
        }
        destination_address = base;
        source_address = record_address;
        if (source_address < data_end)
        {
            do
            {
                value = r_u32(source_address);
                source_address += 4;
                w_u32(destination_address, value);
                data_end = r_u32(0x800B7A38);
                destination_address += 4;
            } while (source_address < data_end);
        }
        base = r_u32(0x800B7A24);
        w_u32(request_address + 8, destination_address);
        w_u32(record_address, 0xFFFFFFFF);
        capacity = r_u32(0x800B7A2C);
        w_u32(0x800B7A38, destination_address);
        limit = destination_address + ((capacity - (destination_address - base)) & 0xFFFFF800);
        w_u32(0x800B7A28, limit);
        w_u32(0x800B7A3C, base);
        result = 2;
        data_end = r_u32(0x800B7A38);
    }
    else
    {
        data_end = r_u32(0x800B7A38);
        limit = r_u32(0x800B7A28);
        if (data_end >= limit)
        {
            base = r_u32(0x800B7A24);
            capacity = r_u32(0x800B7A2C);
            ring_end = base + capacity;
            if (data_end < ring_end)
                w_u32(data_end, 0xFFFFFFFF);
            base = r_u32(0x800B7A24);
            result = 2;
            w_u32(0x800B7A28, ring_end);
            w_u32(request_address + 8, base);
            w_u32(0x800B7A3C, base);
            w_u32(0x800B7A38, base);
            data_end = r_u32(0x800B7A38);
        }
    }
    available = r_u32(0x800B7A34) - data_end;
    if ((sint32)available < 0)
        available += r_u32(0x800B7A2C);
    if ((sint32)available < 2049)
        goto stop_read;
    limit = r_u32(0x800B7A28);
    if (limit < data_end)
        report_assertion(0x80010878, 204);
    return result;

stop_read:
    sector = r_u32(request_address + 4);
    data_end = r_u32(0x800B7A38);
    limit = r_u32(0x800B7A28);
    w_u32(0x800B7A1C, 0);
    w_u32(0x800B7A20, sector + 1);
    if (limit < data_end)
        report_assertion(0x80010878, 212);
    return 0;
}

uint32 font_configure(XportMemoryRef font, sint32 columns, sint32 rows, sint32 horizontal_gap, sint32 vertical_gap, sint32 spacing, sint32 flags)
{
    uint8 *local_font;
    const uint8 *native_rectangle;
    sint32 guest;
    uint32 rectangle_address;
    uint32 gap;
    uint32 current;
    sint32 width;
    sint32 height;
    sint32 maximum_columns;
    sint32 maximum_rows;

    FUNCTION_MARKER(0x800472C8, "SLUS_005.94");
    local_font = (uint8 *)font.host_pointer;
    guest = font.kind == XPORT_MEMORY_REF_GUEST;
    if (flags >= 0)
    {
        if (guest)
            w_u8(font.guest_address + 6, flags);
        else
            local_font[6] = (uint8)flags;
    }
    if (spacing >= 0)
    {
        if (guest)
            w_u8(font.guest_address + 4, spacing);
        else
            local_font[4] = (uint8)spacing;
    }
    if (horizontal_gap >= 0)
    {
        if (guest)
            w_u8(font.guest_address + 2, horizontal_gap);
        else
            local_font[2] = (uint8)horizontal_gap;
    }
    if (vertical_gap >= 0)
    {
        if (guest)
            w_u8(font.guest_address + 3, vertical_gap);
        else
            local_font[3] = (uint8)vertical_gap;
    }
    rectangle_address = guest ? r_u32(font.guest_address + 8) : xport_load_le32(local_font + 8);
    native_rectangle = find_native_font_rectangle(rectangle_address);
    gap = guest ? r_u8(font.guest_address + 2) : local_font[2];
    width = native_rectangle ? (sint16)xport_load_le16(native_rectangle + 4) : r_s16(rectangle_address + 4);
    maximum_columns = (width * 4) / (sint32)(gap + 12);
    gap = guest ? r_u8(font.guest_address + 3) : local_font[3];
    height = native_rectangle ? (sint16)xport_load_le16(native_rectangle + 6) : r_s16(rectangle_address + 6);
    maximum_rows = height / (sint32)(gap + 12);
    if ((uint32)flags & 2)
        ++maximum_columns;
    if (columns > 0 && maximum_columns >= columns)
    {
        if (guest)
            w_u8(font.guest_address, columns);
        else
            local_font[0] = (uint8)columns;
    }
    else
    {
        current = guest ? r_u8(font.guest_address) : local_font[0];
        if (!current || maximum_columns < (sint32)current)
        {
            if (guest)
                w_u8(font.guest_address, maximum_columns);
            else
                local_font[0] = (uint8)maximum_columns;
        }
    }
    if (rows > 0 && maximum_rows >= rows)
    {
        if (guest)
            w_u8(font.guest_address + 1, rows);
        else
            local_font[1] = (uint8)rows;
    }
    else
    {
        current = guest ? r_u8(font.guest_address + 1) : local_font[1];
        if (!current || maximum_rows < (sint32)current)
        {
            if (guest)
                w_u8(font.guest_address + 1, maximum_rows);
            else
                local_font[1] = (uint8)maximum_rows;
        }
    }
    return 0;
}

uint32 font_buffer_size(XportMemoryRef font)
{
    uint8 *local_font;
    sint32 guest;
    uint32 gap;
    uint32 count;
    uint32 width;
    sint32 aligned_width;
    uint32 height;
    uint32 row_bytes;
    sint32 signed_row_bytes;
    sint32 signed_height;
    sint32 bytes;
    sint32 upload_width;

    FUNCTION_MARKER(0x80047578, "SLUS_005.94");
    local_font = (uint8 *)font.host_pointer;
    guest = font.kind == XPORT_MEMORY_REF_GUEST;
    gap = guest ? r_u8(font.guest_address + 2) : local_font[2];
    count = guest ? r_u8(font.guest_address) : local_font[0];
    width = (gap + 12) * count - gap;
    aligned_width = (sint16)width + 7;
    if (guest)
        w_u16(font.guest_address + 0x1A, width);
    else
        xport_store_le16(local_font + 0x1A, (uint16)width);
    if (aligned_width < 0)
        aligned_width = (sint16)width + 14;
    gap = guest ? r_u8(font.guest_address + 3) : local_font[3];
    count = guest ? r_u8(font.guest_address + 1) : local_font[1];
    height = (gap + 12) * count;
    row_bytes = (uint32)(aligned_width >> 3) << 2;
    if (guest)
        w_u16(font.guest_address + 0x18, row_bytes);
    else
        xport_store_le16(local_font + 0x18, (uint16)row_bytes);
    signed_row_bytes = guest ? r_s16(font.guest_address + 0x18) : (sint16)xport_load_le16(local_font + 0x18);
    if (guest)
        w_u16(font.guest_address + 0x1C, height + 2);
    else
        xport_store_le16(local_font + 0x1C, (uint16)(height + 2));
    signed_height = guest ? r_s16(font.guest_address + 0x1C) : (sint16)xport_load_le16(local_font + 0x1C);
    bytes = signed_row_bytes * signed_height;
    row_bytes = guest ? r_u16(font.guest_address + 0x18) : xport_load_le16(local_font + 0x18);
    upload_width = (sint16)row_bytes / 2;
    height = guest ? r_u16(font.guest_address + 0x1C) : xport_load_le16(local_font + 0x1C);
    if (guest)
    {
        w_u16(font.guest_address + 0x10, upload_width);
        w_u16(font.guest_address + 0x12, height);
    }
    else
    {
        xport_store_le16(local_font + 0x10, (uint16)upload_width);
        xport_store_le16(local_font + 0x12, (uint16)height);
    }
    return (uint32)bytes + 32;
}

void font_bind_buffer(XportMemoryRef font, uint32 buffer_address)
{
    uint8 *local_font;

    FUNCTION_MARKER(0x80047618, "SLUS_005.94");
    if (font.kind == XPORT_MEMORY_REF_GUEST)
    {
        w_u32(font.guest_address + 0x28, buffer_address);
        w_u32(font.guest_address + 0x14, buffer_address + 32);
    }
    else
    {
        local_font = (uint8 *)font.host_pointer;
        xport_store_le32(local_font + 0x28, buffer_address);
        xport_store_le32(local_font + 0x14, buffer_address + 32);
    }
}

uint32 font_initialize(XportMemoryRef font, uint32 rectangle_address, uint32 palette_x, uint32 palette_y)
{
    uint8 *local_font;
    const uint8 *native_rectangle;
    sint32 guest;
    uint32 words[4];
    uint32 group;
    uint32 offset;
    uint32 count;
    uint32 index;
    uint32 address;
    uint32 alignment;
    uint32 value;
    uint32 incoming;

    FUNCTION_MARKER(0x800471F4, "SLUS_005.94");
    local_font = (uint8 *)font.host_pointer;
    guest = font.kind == XPORT_MEMORY_REF_GUEST;
    for (group = 0; group < 3; ++group)
    {
        offset = group << 4;
        count = group == 2 ? 3 : 4;
        for (index = 0; index < count; ++index)
            words[index] = r_u32(0x80011DBC + offset + (index << 2));
        for (index = 0; index < count; ++index)
        {
            if (guest)
                w_u32(font.guest_address + offset + (index << 2), words[index]);
            else
                xport_store_le32(local_font + offset + (index << 2), words[index]);
        }
    }
    if (guest)
        w_u32(font.guest_address + 8, rectangle_address);
    else
        xport_store_le32(local_font + 8, rectangle_address);
    native_rectangle = find_native_font_rectangle(rectangle_address);
    alignment = rectangle_address & 3;
    for (index = 0; index < 2; ++index)
    {
        if (native_rectangle)
        {
            words[index] = xport_load_le32(native_rectangle + (index << 2));
            continue;
        }
        address = rectangle_address + (index << 2);
        value = r_u32((address + 3) & 0xFFFFFFFC);
        if (alignment)
            value = (value << ((4 - alignment) << 3)) | (words[index] & (0xFFFFFFFF >> (alignment << 3)));
        incoming = r_u32(address & 0xFFFFFFFC);
        words[index] = alignment ? (value & (0xFFFFFFFF << ((4 - alignment) << 3))) | (incoming >> (alignment << 3)) : incoming;
    }
    /* Each aligned SWL/SWR pair performs two complete word stores */
    if (guest)
    {
        w_u32(font.guest_address + 0xC, words[0]);
        w_u32(font.guest_address + 0xC, words[0]);
        w_u32(font.guest_address + 0x10, words[1]);
        w_u32(font.guest_address + 0x10, words[1]);
        w_u16(font.guest_address + 0x24, 16);
        w_u16(font.guest_address + 0x26, 1);
        w_u16(font.guest_address + 0x20, palette_x);
        w_u16(font.guest_address + 0x22, palette_y);
    }
    else
    {
        xport_store_le32(local_font + 0xC, words[0]);
        xport_store_le32(local_font + 0xC, words[0]);
        xport_store_le32(local_font + 0x10, words[1]);
        xport_store_le32(local_font + 0x10, words[1]);
        xport_store_le16(local_font + 0x24, 16);
        xport_store_le16(local_font + 0x26, 1);
        xport_store_le16(local_font + 0x20, (uint16)palette_x);
        xport_store_le16(local_font + 0x22, (uint16)palette_y);
    }
    return font_configure(font, -1, -1, 0, 0, 4, 0);
}

uint32 font_upload_palette(XportMemoryRef font)
{
    uint8 *local_font;
    uint32 pixels_address;
    uint32 *pixels;
    size_t bytes;
    PSX_RECT rectangle;

    FUNCTION_MARKER(0x80048F20, "SLUS_005.94");
    if (font.kind == XPORT_MEMORY_REF_GUEST)
    {
        pixels_address = r_u32(font.guest_address + 0x28);
        rectangle.x = r_s16(font.guest_address + 0x20);
        rectangle.y = r_s16(font.guest_address + 0x22);
        rectangle.w = r_s16(font.guest_address + 0x24);
        rectangle.h = r_s16(font.guest_address + 0x26);
    }
    else
    {
        local_font = (uint8 *)font.host_pointer;
        pixels_address = xport_load_le32(local_font + 0x28);
        rectangle.x = (sint16)xport_load_le16(local_font + 0x20);
        rectangle.y = (sint16)xport_load_le16(local_font + 0x22);
        rectangle.w = (sint16)xport_load_le16(local_font + 0x24);
        rectangle.h = (sint16)xport_load_le16(local_font + 0x26);
    }
    pixels = NULL;
    if (rectangle.w >= 0 && rectangle.h >= 0)
    {
        bytes = (size_t)rectangle.w * (size_t)rectangle.h * 2;
        pixels = (uint32 *)psx_addr(pixels_address, bytes);
    }
    return (uint32)LoadImagePSX(&rectangle, pixels);
}

uint32 font_set_palette(XportMemoryRef font, sint32 palette, uint32 foreground, uint32 background)
{
    uint32 foreground_red;
    uint32 foreground_green;
    uint32 foreground_blue;
    uint32 background_red;
    uint32 background_green;
    uint32 background_blue;
    uint32 buffer_address;
    uint32 palette_address;
    uint32 near_background;
    uint32 near_foreground;
    uint32 index;
    uint32 color;

    FUNCTION_MARKER(0x80047400, "SLUS_005.94");
    if (palette >= 4)
        return 0;
    foreground_red = foreground & 31;
    foreground_green = (foreground >> 5) & 31;
    foreground_blue = (foreground >> 10) & 31;
    background_red = background & 31;
    background_green = (background >> 5) & 31;
    background_blue = (background >> 10) & 31;
    buffer_address = font.kind == XPORT_MEMORY_REF_GUEST ? r_u32(font.guest_address + 0x28) : xport_load_le32((uint8 *)font.host_pointer + 0x28);
    palette_address = buffer_address + ((uint32)palette << 3);
    w_u16(palette_address, background);
    near_background = (foreground_red + background_red * 2) / 3;
    near_background |= ((foreground_green + background_green * 2) / 3) << 5;
    near_background |= ((foreground_blue + background_blue * 2) / 3) << 10;
    w_u16(palette_address + 2, near_background);
    near_foreground = (foreground_red * 2 + background_red) / 3;
    near_foreground |= ((foreground_green * 2 + background_green) / 3) << 5;
    near_foreground |= ((foreground_blue * 2 + background_blue) / 3) << 10;
    w_u16(palette_address + 6, foreground);
    w_u16(palette_address + 4, near_foreground);
    for (index = 0; index < 4; ++index)
    {
        color = r_u16(palette_address);
        if (color)
            w_u16(palette_address, color | 0x8000);
        palette_address += 2;
    }
    return 0;
}

uint32 font_upload_buffer(uint32 font_address)
{
    PSX_RECT rectangle;
    uint32 pixels_address;
    uint32 *pixels;
    size_t bytes;

    FUNCTION_MARKER(0x80048EFC, "SLUS_005.94");
    pixels_address = r_u32(font_address + 0x14);
    rectangle.x = r_s16(font_address + 0xC);
    rectangle.y = r_s16(font_address + 0xE);
    rectangle.w = r_s16(font_address + 0x10);
    rectangle.h = r_s16(font_address + 0x12);
    pixels = NULL;
    if (rectangle.w >= 0 && rectangle.h >= 0)
    {
        bytes = (size_t)rectangle.w * (size_t)rectangle.h * 2;
        pixels = (uint32 *)psx_addr(pixels_address, bytes);
    }
    return (uint32)LoadImagePSX(&rectangle, pixels);
}

uint32 set_channel_draw_environment(uint32 channel, XportMemoryRef environment)
{
    uint32 channel_address;

    FUNCTION_MARKER(0x800187E0, "SLUS_005.94");
    channel_address = 0x800B416C + channel * 492;
    build_channel_draw_environment(channel_address, environment, 0);
    w_u16(channel_address + 0xE, 2);
    return 2;
}

uint32 build_channel_draw_environment(uint32 channel_address, XportMemoryRef environment, uint32 publish_display)
{
    DRAWENV local;
    DR_ENV *packet;
    uint32 index;
    uint32 value;
    uint32 page_offset;
    uint32 last_packet;

    FUNCTION_MARKER(0x8001808C, "SLUS_005.94");
    if (environment.kind == XPORT_MEMORY_REF_GUEST)
    {
        for (index = 0; index < 23; ++index)
        {
            value = r_u32(environment.guest_address + (index << 2));
            xport_store_le32((uint8 *)&local + (index << 2), value);
        }
    }
    else
    {
        /* SetDrawEnv consumes the initialized header and does not read dr_env */
        memcpy(&local, environment.host_pointer, offsetof(DRAWENV, dr_env));
    }
    page_offset = 0;
    if (r_s16(channel_address + 0xC))
        page_offset = r_u32(0x800AE0F8);
    w_u16(channel_address + 0x64, (uint32)(uint16)local.clip.x - (uint32)(uint16)local.ofs[0]);
    w_u16(channel_address + 0x66, (uint32)(uint16)local.clip.y - (uint32)(uint16)local.ofs[1]);
    w_u16(channel_address + 0x68, (uint16)local.clip.w);
    w_u16(channel_address + 0x6A, (uint16)local.clip.h);
    packet = (DR_ENV *)psx_addr(channel_address + 0x16C, sizeof(DR_ENV));
    if (!packet)
        abort();
    SetDrawEnv(packet, &local);
    local.clip.x = (sint16)((uint32)(uint16)local.clip.x + page_offset);
    local.ofs[0] = (sint16)((uint32)(uint16)local.ofs[0] + page_offset);
    last_packet = channel_address + 0x1AC;
    packet = (DR_ENV *)psx_addr(last_packet, sizeof(DR_ENV));
    if (!packet)
        abort();
    SetDrawEnv(packet, &local);
    if (publish_display)
    {
        local.isbg = 0;
        packet = (DR_ENV *)psx_addr(0x800B3B40, sizeof(DR_ENV));
        if (!packet)
            abort();
        SetDrawEnv(packet, &local);
        local.clip.x = (sint16)((uint32)(uint16)local.clip.x - page_offset);
        local.ofs[0] = (sint16)((uint32)(uint16)local.ofs[0] - page_offset);
        last_packet = 0x800B3B00;
        packet = (DR_ENV *)psx_addr(last_packet, sizeof(DR_ENV));
        if (!packet)
            abort();
        SetDrawEnv(packet, &local);
    }
    return r_u8(last_packet + 3);
}

uint32 function_80018bac(void)
{
    uint32 objects_address;
    uint32 object_address;
    uint32 result;
    sint32 count;

    FUNCTION_MARKER(0x80018BAC, "SLUS_005.94");
    objects_address = r_u32(0x800B41C4);
    count = r_s16(0x800B41C2);
    result = 1;
    w_u32(0x800ADAC0, 1);
    while (count > 0)
    {
        object_address = r_u32(objects_address);
        objects_address += 4;
        --count;
        result = release_object_packets(object_address, 0, result);
        result = release_object_packets(object_address, 1, result);
    }
    return result;
}

uint32 function_80018c28(void)
{
    FUNCTION_MARKER(0x80018C28, "SLUS_005.94");
    w_u32(0x800ADAC0, 0);
    w_u32(0x800ADAB8, 1);
    return 1;
}

uint32 release_object_packets(uint32 object_address, uint32 frame, uint32 incoming_result)
{
    uint32 mesh_address;
    uint32 result;
    sint32 count;

    FUNCTION_MARKER(0x8001B5D4, "SLUS_005.94");
    count = r_s16(object_address + 0x2E);
    mesh_address = object_address + 0x48;
    result = incoming_result;
    while (count > 0)
    {
        result = release_mesh_packets(mesh_address, frame);
        --count;
        mesh_address += 92;
    }
    return result;
}

uint32 release_mesh_packets(uint32 mesh_address, uint32 frame)
{
    uint32 owner_address;
    uint32 result;

    FUNCTION_MARKER(0x8001B4F4, "SLUS_005.94");
    owner_address = mesh_address + (frame << 2) + 0x54;
    result = r_u32(owner_address);
    if (result)
    {
        result = free_heap_block_from_owner(frame, owner_address);
        w_u32(owner_address, 0);
    }
    return result;
}

uint32 initialize_heap(uint32 heap_index, uint32 flags, uint32 address, uint32 bytes)
{
    uint32 heap_address;
    uint32 end_address;

    FUNCTION_MARKER(0x80015E54, "SLUS_005.94");
    if (heap_index >= 3)
        report_assertion(0x800100E8, 355);
    bytes &= 0xFFFFFFF0;
    heap_address = 0x800AFA70 + heap_index * 4112;
    end_address = address + bytes;
    w_u32(heap_address, flags != 0);
    w_u32(heap_address + 0xC, 1);
    w_u32(heap_address + 4, address);
    w_u32(heap_address + 8, end_address);
    w_u32(heap_address + 0x10, address);
    w_u32(heap_address + 0x14, 0);
    w_u32(heap_address + 0x18, end_address);
    w_u32(heap_address + 0x1C, 2);
    return heap_address;
}

uint32 function_80014ca8(void)
{
    FUNCTION_MARKER(0x80014CA8, "SLUS_005.94");
    initialize_heap(0, 1, 0x80182000, 0x2F000);
    return initialize_heap(1, 1, 0x801B1000, 0x2F000);
}

uint32 font_clear_buffer(uint32 font_address)
{
    uint32 result;
    uint32 pixels_address;
    uint32 words;
    sint32 row_bytes;
    sint32 height;

    FUNCTION_MARKER(0x80048E9C, "SLUS_005.94");
    result = r_u8(font_address + 6) & 0x10;
    if (result)
        return result;
    row_bytes = r_s16(font_address + 0x18);
    height = r_s16(font_address + 0x1C);
    pixels_address = r_u32(font_address + 0x14);
    words = (uint32)(row_bytes * height) >> 2;
    while (words)
    {
        w_u32(pixels_address, 0);
        --words;
        pixels_address += 4;
    }
    result = r_u8(font_address + 6) | 0x10;
    w_u8(font_address + 6, result);
    return result;
}

uint32 font_draw_text(uint32 font_address, uint32 text_address)
{
    uint32 y;
    uint32 color;

    FUNCTION_MARKER(0x80048F44, "SLUS_005.94");
    font_clear_buffer(font_address);
    y = r_u8(font_address + 3);
    color = r_u8(font_address + 5);
    return font_draw_string(font_address, 0, y, xport_guest_ref(text_address), color);
}

uint32 initialize_radio_font(uint32 actor_address)
{
    uint32 font_address;
    uint32 font_words[11];
    XportMemoryRef font;
    uint32 bytes;
    uint32 index;
    uint32 first;
    uint32 second;
    uint32 third;
    uint32 fourth;

    FUNCTION_MARKER(0x8004345C, "SLUS_005.94");
    font_address = r_u32(actor_address + 0x214);
    if (font_address)
        return font_address;
    for (index = 0; index < 11; ++index)
        font_words[index] = 0;
    font = xport_host_ref(font_words);
    ClearImage((PSX_RECT *)psx_addr(0x800ADDB4, 8), 0, 0, 0);
    font_initialize(font, 0x800ADDB4, 960, 510);
    font_configure(font, -1, -1, 0, 6, 2, 0);
    bytes = font_buffer_size(font);
    font_address = allocate_heap_block(0, bytes + 44);
    if (!font_address)
        report_assertion(0x800ADD9C, 781);
    font_bind_buffer(font, font_address + 44);
    font_set_palette(font, 0, 0x6739, 0);
    font_set_palette(font, 1, 0x3BEF, 0);
    font_set_palette(font, 2, 0x3A4B, 0);
    font_set_palette(font, 3, 0x1094, 0);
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
    w_u32(0x800AE284, 0);
    return first;
}

uint32 vector_direction(XportMemoryRef vector)
{
    const uint8 *local_vector;
    sint32 x;
    sint32 z;

    FUNCTION_MARKER(0x80017508, "SLUS_005.94");
    if (vector.kind == XPORT_MEMORY_REF_GUEST)
    {
        x = r_s16(vector.guest_address);
        z = r_s16(vector.guest_address + 4);
    }
    else
    {
        local_vector = (const uint8 *)vector.host_pointer;
        x = (sint16)xport_load_le16(local_vector);
        z = (sint16)xport_load_le16(local_vector + 4);
    }
    return (uint32)ratan2(x, z) & 0xFFF;
}

uint32 reset_frame_primitive_cursor(void)
{
    uint32 offset;

    FUNCTION_MARKER(0x8001AA58, "SLUS_005.94");
    offset = (r_u32(0x800ADA50) & 1) * 132;
    w_u32(0x800B45C8 + offset, 0);
    return offset;
}

uint32 advance_game_frame(void)
{
    uint32 elapsed;
    uint32 previous;
    uint32 suspended;
    uint32 value;

    FUNCTION_MARKER(0x80014C30, "SLUS_005.94");
    value = r_u32(0x800ADA50);
    w_u32(0x800ADA50, value + 1);
    elapsed = get_frame_clock();
    previous = r_u32(0x800ADA54);
    suspended = r_u32(0x8009FBB4);
    w_u32(0x800ADA54, elapsed);
    w_u32(0x800AE0A4, elapsed - previous);
    if (!suspended)
    {
        value = r_u32(0x800AE0A0);
        w_u32(0x800AE0A0, value ^ 1);
    }
    value = r_u32(0x800AE0A8);
    if (!value)
        return function_80016b00();
    return value;
}

uint32 update_frame_services(void)
{
    uint32 paused;
    uint32 frame;
    uint32 value;
    sint32 previous_frame;

    FUNCTION_MARKER(0x800177DC, "SLUS_005.94");
    paused = r_u32(0x800AE0A8) & 8;
    frame = r_u32(0x800AE0A0);
    if (paused || r_s32(0x800ADAB8) > 0)
    {
        if (r_s32(0x800ADABC) < 0)
            w_u32(0x800ADABC, frame);
        if (!paused)
        {
            value = r_u32(0x800ADAB8);
            w_u32(0x800ADAB8, value - 1);
        }
    }
    else
    {
        previous_frame = r_s32(0x800ADABC);
        if (previous_frame < 0 || frame != (uint32)previous_frame)
        {
            value = r_u32(0x800AE0E0 + (frame << 2));
            w_u16(0x800B2D80, value);
            PutDispEnv((DISPENV *)psx_addr(0x800B2D80, 20));
            if (!r_u32(0x8009FBB8))
                submit_graphics_frame(1 - frame);
            w_u32(0x800ADABC, 0xFFFFFFFF);
        }
    }
    process_heap_deferred_work(frame);
    if (!r_u32(0x8009FBB8))
        process_heap_deferred_work(2);
    prepare_ui_frame();
    prepare_graphics_ordering_tables(frame);
    return reset_frame_primitive_cursor();
}

uint32 wait_and_update_frame_input(void)
{
    uint32 value;
    uint32 flags;
    uint32 now;
    uint32 deadline;
    uint32 first;
    uint32 second;
    uint32 result;

    FUNCTION_MARKER(0x8001FC3C, "SLUS_005.94");
    value = r_u32(0x8009FBB4);
    w_u32(0x8009FBB8, value);
    flags = r_u32(0x800ADB44);
    w_u32(0x800B5F10, 0);
    if (flags & 0x20000000)
    {
        if (r_u32(0x8009FBBC) == 0xFFFFFFFF)
        {
            value = get_frame_clock();
            w_u32(0x8009FBBC, value);
            w_u32(0x8009FBB4, 0);
        }
        if (!r_u32(0x8009FBB4))
            wait_task(r_u32(0x8009FBB0));
        now = get_frame_clock();
        deadline = r_u32(0x8009FBBC) + 2;
        w_u32(0x8009FBB4, (sint32)deadline < (sint32)now);
        deadline = r_u32(0x8009FBBC);
        w_u32(0x8009FBBC, deadline + 2);
    }
    else
    {
        wait_task(r_u32(0x8009FBB0));
        w_u32(0x8009FBBC, 0xFFFFFFFF);
        w_u32(0x8009FBB4, 0);
    }
    update_frame_services();
    function_80016e7c();
    flags = r_u32(0x800AE1D0);
    w_u32(0x800AE09C, 0x800B2D40);
    result = flags & 0x10000000;
    if (result)
    {
        first = r_u16(0x800B2D50);
        second = r_u16(0x800B2D54);
        result = first | second;
        if (result)
            w_u32(0x800AE09C, 0x800B2D50);
    }
    return result;
}

uint32 function_8004396c(uint32 actor_address, uint32 ordering_address)
{
    sint32 ticks;
    uint32 arena_address;
    uint32 packet_address;
    uint32 packet_tag;
    uint32 result;
    uint32 y;
    uint32 left_x;
    uint32 right_x;

    FUNCTION_MARKER(0x8004396C, "SLUS_005.94");
    ticks = r_s32(0x800ADA50);
    result = ticks % 16 < 4;
    if (result)
        return result;
    arena_address = r_u32(actor_address + 0x20);
    packet_address = r_u32(arena_address);
    w_u32(arena_address, packet_address + 20);
    w_u8(packet_address + 3, 4);
    packet_tag = r_u32(packet_address);
    w_u16(packet_address + 12, 288);
    w_u16(packet_address + 14, 210);
    w_u32(packet_address + 4, 0x80808080);
    y = r_u16(packet_address + 14);
    w_u8(packet_address + 7, 0x20);
    left_x = r_u16(packet_address + 12);
    right_x = r_u16(packet_address + 12);
    y -= 4;
    left_x -= 4;
    right_x += 4;
    w_u16(packet_address + 16, right_x);
    w_u16(packet_address + 8, left_x);
    w_u16(packet_address + 18, y);
    w_u16(packet_address + 10, y);
    result = r_u32(ordering_address);
    w_u32(packet_address, (packet_tag & 0xFF000000) | (result & 0xFFFFFF));
    result = r_u32(ordering_address);
    result = (result & 0xFF000000) | (packet_address & 0xFFFFFF);
    w_u32(ordering_address, result);
    return result;
}

static uint32 next_font_code(XportMemoryRef text, uint32 *offset)
{
    const uint8 *native_text = (const uint8 *)text.host_pointer;
    uint32 first;
    uint32 second;

    if (text.kind == XPORT_MEMORY_REF_GUEST)
        first = r_u8(text.guest_address + *offset);
    else
        first = xport_load_u8(native_text + *offset);
    ++*offset;
    if (first < 0x80)
        return first | 0x8000;
    if (text.kind == XPORT_MEMORY_REF_GUEST)
        second = r_u8(text.guest_address + *offset);
    else
        second = xport_load_u8(native_text + *offset);
    ++*offset;
    return (first << 8) | second;
}

uint32 font_ruby_index(sint32 code)
{
    uint32 value = (uint32)code;

    FUNCTION_MARKER(0x80047DF0, "SLUS_005.94");
    if (code <= 0x80FF)
    {
        if (value - 0x8030 < 10)
            return value - 0x7FDF;
        if (value - 0x8041 < 26)
            return value - 0x7FE6;
        if (value - 0x802D < 2)
            return value - 0x7FB8;
        if (code == 0x807F)
            return 118;
        if (code == 0x8020)
            return 0;
    }
    else
    {
        if (value - 0x8201 < 0x4D)
            return value - 0x8200;
        if (code == 0x824F)
            return 78;
        if (code == 0x8252)
            return 79;
        if (code == 0x8253)
            return 80;
        if (code == 0x9006)
            return 117;
        if (code == 0x9001)
            return 0;
    }
    return 0xFFFFFFFF;
}

uint32 font_measure_ruby(XportMemoryRef count, XportMemoryRef text)
{
    uint32 glyphs_address;
    uint32 width = 0;
    uint32 characters = 0;
    uint32 offset = 0;
    uint32 code;
    uint32 index;

    FUNCTION_MARKER(0x80047EE0, "SLUS_005.94");
    glyphs_address = r_u32(0x800ADE34);
    for (;;)
    {
        code = next_font_code(text, &offset) & 0xFFFF9FFF;
        if (code == 0x807D)
            break;
        index = font_ruby_index((sint32)code);
        if ((sint32)index < 0)
        {
            (void)preserve_result(index);
            index = 0;
        }
        if (index)
            width += r_u8(glyphs_address + index * 10 - 10);
        else
            width += 4;
        ++characters;
    }
    if (count.kind == XPORT_MEMORY_REF_GUEST)
        w_u32(count.guest_address, characters);
    else if (!xport_store_le32(count.host_pointer, characters))
        abort();
    return width;
}

uint32 font_blit_ruby(uint32 pixels_address, sint32 x, sint32 y, uint32 row_bytes, uint32 glyph_index)
{
    sint32 half_x = x / 2;
    sint32 remainder = x % 2;
    uint32 initial_phase = (1 - remainder) << 2;
    uint32 destination = pixels_address + (uint32)half_x + (uint32)y * row_bytes;
    uint32 glyph_address;
    uint32 width;
    uint32 row;
    uint32 column;
    uint32 source;
    uint32 output;
    uint32 phase;
    uint32 bits;
    uint32 remaining;
    uint32 sample;
    uint32 previous;

    FUNCTION_MARKER(0x80047FD8, "SLUS_005.94");
    glyph_address = r_u32(0x800ADE34) + glyph_index * 10;
    width = r_u8(glyph_address);
    ++glyph_address;
    for (row = 0; row < 6; ++row)
    {
        source = glyph_address + 3 * (row / 2) + (row & 1);
        bits = r_u8(source);
        ++source;
        remaining = 4;
        if (row & 1)
        {
            bits <<= 4;
            remaining = 2;
        }
        phase = initial_phase;
        output = destination;
        for (column = 0; column < width; ++column)
        {
            sample = (bits & 0xFF) >> 6;
            --remaining;
            if (remaining == 0)
            {
                bits = r_u8(source);
                ++source;
                remaining = 4;
            }
            else
                bits <<= 2;
            previous = r_u8(output);
            w_u8(output, previous | (sample << ((4 - phase) & 31)));
            if (phase == 0)
            {
                ++output;
                phase = 4;
            }
            else
                phase = 0;
        }
        destination += row_bytes;
    }
    return width;
}

void font_draw_ruby(uint32 pixels_address, sint32 x, sint32 y, uint32 row_bytes, XportMemoryRef text)
{
    uint32 characters;
    uint32 width;
    uint32 limit_y;
    uint32 left;
    uint32 right;
    uint32 span;
    uint32 gaps;
    uint32 total;
    uint32 draw_x;
    uint32 offset = 0;
    uint32 code;
    uint32 index;
    sint32 draw_y = y;
    sint32 spacing = 1;
    sint32 centered_offset;

    FUNCTION_MARKER(0x8004810C, "SLUS_005.94");
    if (!pixels_address)
        return;
    width = font_measure_ruby(xport_host_ref(&characters), text);
    limit_y = r_u32(0x800AE2B0);
    if ((sint32)limit_y < y)
    {
        right = r_u32(0x800AE2B4);
        left = r_u32(0x800AE2AC);
        span = right - left;
        draw_y = (sint32)limit_y;
        if (x / 2 >= (sint32)span)
        {
            draw_y = y;
            w_u32(0x800AE2AC, 0);
            span = (uint32)x;
        }
    }
    else
    {
        left = r_u32(0x800AE2AC);
        span = (uint32)x - left;
    }
    gaps = characters - 1;
    if ((sint32)gaps > 0 && (sint32)(width - span) < 0)
    {
        spacing = (sint32)(span - width) / (sint32)gaps;
        if (spacing >= 5)
            spacing = 4;
        if (spacing <= 0)
            spacing = 1;
    }
    total = width + (uint32)spacing * gaps;
    centered_offset = (sint32)(span - total) / 2;
    left = r_u32(0x800AE2AC);
    draw_x = left + (uint32)centered_offset;
    right = r_u32(0x800AE2B4);
    if ((sint32)right < (sint32)(draw_x + total))
        draw_x = right - total;
    if ((sint32)draw_x < 0)
        draw_x = 0;
    for (;;)
    {
        code = next_font_code(text, &offset) & 0xFFFF9FFF;
        if (code == 0x807D)
            return;
        index = font_ruby_index((sint32)code);
        if ((sint32)index < 0)
        {
            (void)preserve_result(index);
            index = 0;
        }
        if (index)
            draw_x += font_blit_ruby(pixels_address, (sint32)draw_x,
                (sint32)((uint32)draw_y - 6), row_bytes, index - 1) + (uint32)spacing;
        else
            draw_x += 4 + (uint32)spacing;
    }
}
