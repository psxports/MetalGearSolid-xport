#include "batch.h"
#include "psx.h"
#include <string.h>
#include <stdlib.h>

uint32 set_collision_segment_bounds(uint32 first_address, uint32 second_address);
uint32 function_80028888(void);
uint32 function_80028f9c(uint32 record_address, sint32 remaining, uint32 type);

uint32 collision_manhattan_distance(uint32 point_address);
uint32 function_80029428(uint32 record_address);
uint32 subtract_short_vectors(XportMemoryRef first, XportMemoryRef second, XportMemoryRef output);
uint32 short_vector_length(XportMemoryRef vector);
uint32 read_collision_point(XportMemoryRef output);
uint32 function_80028ad0(void);
uint32 function_80028bd0(void);
uint32 function_80028d64(uint32 distance);
uint32 function_80028ea4(uint32 region);
uint32 function_80029174(void);
uint32 function_80029290(uint32 record_address);
uint32 update_sight_packet_coordinates(uint32 actor_address, sint32 frame,
    uint32 packet_address, uint32 animation_index, uint32 indices_address,
    uint32 deltas_address, uint32 packet_offset, uint32 flags);
uint32 request_actor_destruction(uint32 actor_address);
uint32 consume_sight_messages(void);
uint32 reset_sight_packets(uint32 actor_address, uint32 frame);
uint32 offset_sight_packet(uint32 actor_address, uint32 packet_address,
    uint32 offset_address, uint32 packet_offset);
uint32 draw_sight_packet_text(uint32 packet_address);

uint32 trace_camera_segment(uint32 collision_address, XportMemoryRef first,
    XportMemoryRef second, uint32 selection, uint32 excluded_types)
{
    const uint8 *local_first = (const uint8 *)first.host_pointer;
    const uint8 *local_second = (const uint8 *)second.host_pointer;
    uint32 active_groups;
    uint32 value;
    uint32 other;
    uint32 third;
    uint32 header;
    uint32 record_address;
    uint32 records;
    uint32 types;
    uint32 type;
    uint32 group_bit;
    uint32 object_address;
    uint32 target;
    sint32 groups;
    sint32 remaining;
    sint32 span_count;
    sint32 offset;
    sint32 group_flags;

    FUNCTION_MARKER(0x80029974, "SLUS_005.94");
    value = first.kind == XPORT_MEMORY_REF_GUEST
        ? r_u16(first.guest_address) : xport_load_le16(local_first);
    active_groups = r_u32(0x800AE128);
    w_u16(0x1F80000C, value);
    value = first.kind == XPORT_MEMORY_REF_GUEST
        ? r_u16(first.guest_address + 2) : xport_load_le16(local_first + 2);
    w_u16(0x1F800010, value);
    value = first.kind == XPORT_MEMORY_REF_GUEST
        ? r_u16(first.guest_address + 4) : xport_load_le16(local_first + 4);
    w_u16(0x1F80000E, value);
    value = second.kind == XPORT_MEMORY_REF_GUEST
        ? r_u16(second.guest_address) : xport_load_le16(local_second);
    w_u32(0x1F80006C, 0);
    w_u32(0x1F800064, 0);
    w_u16(0x1F800014, value);
    value = second.kind == XPORT_MEMORY_REF_GUEST
        ? r_u16(second.guest_address + 2) : xport_load_le16(local_second + 2);
    w_u16(0x1F800018, value);
    value = second.kind == XPORT_MEMORY_REF_GUEST
        ? r_u16(second.guest_address + 4) : xport_load_le16(local_second + 4);
    w_u16(0x1F800016, value);
    value = r_u32(0x1F800014);
    other = r_u32(0x1F800018);
    w_u32(0x1F800054, value);
    w_u32(0x1F800058, other);
    w_u32(0x1F80008C, 0);
    (void)set_collision_segment_bounds(0x1F80000C, 0x1F800054);
    value = function_80028888();
    w_u32(0x1F80005C, value);
    if (!value)
        return 0;
    if (selection & 4)
    {
        header = r_u32(collision_address);
        groups = r_s16(header + 10);
        record_address = r_u32(header + 16) + 2;
        group_bit = 1;
        while (groups > 0)
        {
            if (active_groups & group_bit)
            {
                records = r_u32(record_address + 6);
                types = r_u32(record_address + 18);
                group_flags = r_s16(record_address + 4);
                span_count = r_s16(record_address);
                w_u16(0x1F80006A, 0);
                w_u32(0x1F800070, types + ((uint32)span_count << 1));
                remaining = r_s16(record_address);
                w_u32(0x1F800060, group_flags);
                while (remaining > 0)
                {
                    type = r_u8(types);
                    if ((type & excluded_types) == 0)
                        (void)function_80028f9c(records, remaining, type);
                    --remaining;
                    records += 16;
                    ++types;
                }
            }
            --groups;
            group_bit <<= 1;
            record_address += 24;
        }
    }
    if (selection & 8)
    {
        object_address = 0;
        for (;;)
        {
            object_address = next_collision_object(object_address);
            if (!object_address)
                break;
            records = r_u32(object_address + 0x20);
            types = r_u32(object_address + 0x24);
            offset = r_s16(object_address + 0x12);
            span_count = r_s16(object_address + 10);
            w_u16(0x1F80006A, 128);
            w_u32(0x1F800070, types + (uint32)offset + (uint32)span_count);
            remaining = r_s16(object_address + 10);
            w_u32(0x1F800060, 0);
            while (remaining > 0)
            {
                type = r_u8(types);
                if ((type & excluded_types) == 0)
                {
                    target = r_u32(records);
                    (void)function_80028f9c(target, remaining, type);
                }
                --remaining;
                records += 4;
                ++types;
            }
        }
    }
    (void)set_collision_segment_bounds(0x1F80000C, 0x1F800054);
    value = collision_manhattan_distance(0x1F800054);
    w_u32(0x1F80005C, value);
    w_u32(0x1F800074, 1000000);
    if (selection & 1)
    {
        header = r_u32(collision_address);
        groups = r_s16(header + 10);
        record_address = r_u32(header + 16) + 4;
        group_bit = 1;
        while (groups > 0)
        {
            if (active_groups & group_bit)
            {
                remaining = r_s16(record_address);
                records = r_u32(record_address + 8);
                while (remaining > 0)
                {
                    (void)function_80029428(records);
                    --remaining;
                    records += 48;
                }
            }
            --groups;
            group_bit <<= 1;
            record_address += 24;
        }
    }
    if (selection & 2)
    {
        object_address = 0;
        for (;;)
        {
            object_address = next_collision_object(object_address);
            if (!object_address)
                break;
            remaining = r_s16(object_address + 12);
            records = r_u32(object_address + 0x1C);
            while (remaining > 0)
            {
                target = r_u32(records);
                --remaining;
                records += 4;
                (void)function_80029428(target);
            }
        }
    }
    if (r_u32(0x1F80008C))
    {
        value = r_u32(0x1F800090);
        other = r_u32(0x1F800094);
        xport_gte_write_control(0, value);
        xport_gte_write_control(1, other);
        value = r_u32(0x1F800098);
        other = r_u32(0x1F80009C);
        third = r_u32(0x1F8000A0);
        xport_gte_write_control(2, value);
        xport_gte_write_control(3, other);
        xport_gte_write_control(4, third);
    }
    if (r_u32(0x1F800064))
        return r_u32(0x1F80006C);
    return 0;
}

uint32 consume_sight_messages(void)
{
    uint8 message_word[4];
    uint32 count, message, code, flags;
    FUNCTION_MARKER(0x800736C8, "SLUS_005.94");
    count = find_current_message(0x30DA, xport_host_ref(message_word));
    if ((sint32)count <= 0)
        return count;
    do
    {
        message = xport_load_le32(message_word);
        if (!r_u16(message + 0x12))
            (void)report_assertion(0x80012F34, 103);
        message = xport_load_le32(message_word);
        code = r_u16(message + 4);
        if (code == 0x0E4E)
        {
            flags = r_u32(0x800A1D58);
            w_u32(0x800A1D58, flags & 0xFFFFFFFE);
        }
        else if (code == 0xC927)
        {
            flags = r_u32(0x800A1D58);
            w_u32(0x800A1D58, flags | 1);
        }
        message = xport_load_le32(message_word) + 20;
        --count;
        xport_store_le32(message_word, message);
    } while ((sint32)count > 0);
    return message;
}

uint32 draw_sight_packet_text(uint32 packet_address)
{
    sint32 x, y;
    uint32 red, green, blue;
    FUNCTION_MARKER(0x80073A88, "SLUS_005.94");
    x = r_s16(packet_address + 8);
    y = r_s16(packet_address + 10);
    set_ui_text_position(x, y, 0);
    red = r_u8(packet_address + 4);
    green = r_u8(packet_address + 5);
    blue = r_u8(packet_address + 6);
    (void)set_ui_text_color(red, green, blue);
    {
        uint32 text_arguments[1];
        text_arguments[0] = packet_address + 12;
        return draw_ui_text(0x80012F3C, text_arguments, 1);
    }
}

uint32 mark_heap_block_for_deferred_free(uint32 heap_index, uint32 block_address)
{
    uint32 heap_address, record_address, flags;
    heap_address = 0x800AFA70 + heap_index * 0x1010;
    record_address = find_heap_block(heap_address, block_address);
    if (!record_address)
        return report_memory_error(0x80010224, heap_index, 1);
    w_u32(record_address + 4, 1);
    flags = r_u32(heap_address) | 2;
    w_u32(heap_address, flags);
    return flags;
}

uint32 defer_heap2_block_free(uint32 block_address)
{
    FUNCTION_MARKER(0x80016820, "SLUS_005.94");
    return mark_heap_block_for_deferred_free(2, block_address);
}

uint32 queue_ui_text_draw_mode(void)
{
    uint32 packet, flags, tag, ordering, head, result;
    FUNCTION_MARKER(0x8003AEBC, "SLUS_005.94");
    packet = r_u32(0x800A0A24);
    w_u32(0x800A0A24, packet + 8);
    w_u8(packet + 3, 1);
    flags = r_u32(0x800A0A40);
    tag = r_u32(packet);
    w_u32(packet + 4, ((flags >> 3) & 0x60) | 0xE100061F);
    ordering = r_u32(0x800A0A28);
    head = r_u32(ordering);
    w_u32(packet, (tag & 0xFF000000) | (head & 0xFFFFFF));
    ordering = r_u32(0x800A0A28);
    head = r_u32(ordering);
    result = (head & 0xFF000000) | (packet & 0xFFFFFF);
    w_u32(ordering, result);
    return result;
}

uint32 draw_ui_glyphs(uint32 output_address, XportMemoryRef layout, XportMemoryRef text)
{
    uint8 *local_layout = (uint8 *)layout.host_pointer;
    uint32 text_offset = 0;
    uint32 line_address = 0;
    uint32 width = 0;
    uint32 code, folded, ordering, color, flags, end, x, y;
    uint32 u, v, advance, table, table_offset, entry;
    uint32 packet, words[3], tag, head, result;
    FUNCTION_MARKER(0x800451A0, "SLUS_005.94");
    code = text.kind == XPORT_MEMORY_REF_GUEST ? r_u8(text.guest_address)
        : xport_load_u8(text.host_pointer);
    ordering = r_u32(output_address + 4);
    color = (layout.kind == XPORT_MEMORY_REF_GUEST ? r_u32(layout.guest_address + 12) : xport_load_le32(local_layout + 12));
    while (code)
    {
        if (code == 10)
        {
            flags = (layout.kind == XPORT_MEMORY_REF_GUEST ? r_u32(layout.guest_address + 8) : xport_load_le32(local_layout + 8));
            end = r_u32(output_address);
            x = (layout.kind == XPORT_MEMORY_REF_GUEST ? r_u32(layout.guest_address) : xport_load_le32(local_layout));
            (void)align_text_sprites(line_address, end, x, width, flags);
            y = (layout.kind == XPORT_MEMORY_REF_GUEST ? r_u32(layout.guest_address + 4) : xport_load_le32(local_layout + 4));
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
                u = (folded - 0x30) * 6;
                v = 0xE8;
                advance = 6;
            }
            else if (folded - 0x61 < 26)
            {
                u = (folded - 0x61) * 6;
                v = 0xED;
                advance = 6;
                if (folded == 0x69)
                {
                    advance = 3;
                    ++width;
                }
            }
            else if (folded == 0x20)
            {
                width += 4;
                goto next_ui_character;
            }
            else if (folded == 0x23)
            {
                width += 6;
                goto next_ui_character;
            }
            else
            {
                table = 0x800A0E6C;
                table_offset = 0;
                for (;;)
                {
                    entry = r_u8(table);
                    if (!entry)
                        goto next_ui_character;
                    u = table_offset + 60;
                    if (entry == folded)
                    {
                        advance = r_u8(table + 1);
                        v = 0xE8;
                        if (advance < 3)
                        {
                            ++width;
                            ++advance;
                        }
                        break;
                    }
                    table += 2;
                    table_offset += 6;
                }
            }
            packet = r_u32(output_address);
            w_u32(output_address, packet + 20);
            if (!line_address)
                line_address = packet;
            words[0] = r_u32(0x800C0140);
            words[1] = r_u32(0x800C0144);
            words[2] = r_u32(0x800C0148);
            w_u32(packet, words[0]);
            w_u32(packet + 4, words[1]);
            w_u32(packet + 8, words[2]);
            words[0] = r_u32(0x800C014C);
            words[1] = r_u32(0x800C0150);
            w_u32(packet + 12, words[0]);
            w_u32(packet + 16, words[1]);
            tag = r_u32(packet);
            w_u32(packet + 4, color);
            w_u16(packet + 8, width);
            y = (layout.kind == XPORT_MEMORY_REF_GUEST ? r_u32(layout.guest_address + 4) : xport_load_le32(local_layout + 4));
            width += advance;
            w_u8(packet + 12, u);
            w_u8(packet + 13, v);
            w_u16(packet + 10, y);
            head = r_u32(ordering);
            w_u32(packet, (tag & 0xFF000000) | (head & 0xFFFFFF));
            head = r_u32(ordering);
            w_u32(ordering, (head & 0xFF000000) | (packet & 0xFFFFFF));
        }
    next_ui_character:
        ++text_offset;
        code = text.kind == XPORT_MEMORY_REF_GUEST
            ? r_u8(text.guest_address + text_offset)
            : xport_load_u8((const uint8 *)text.host_pointer + text_offset);
    }
    flags = (layout.kind == XPORT_MEMORY_REF_GUEST ? r_u32(layout.guest_address + 8) : xport_load_le32(local_layout + 8));
    end = r_u32(output_address);
    x = (layout.kind == XPORT_MEMORY_REF_GUEST ? r_u32(layout.guest_address) : xport_load_le32(local_layout));
    result = align_text_sprites(line_address, end, x, width, flags);
    if (layout.kind == XPORT_MEMORY_REF_GUEST)
        w_u32(layout.guest_address, result);
    else
        xport_store_le32(local_layout, result);
    return result;
}

uint32 shift_message_records(uint32 record_address, uint32 count)
{
    uint32 result, remaining, destination, source, index, words[4];
    FUNCTION_MARKER(0x80016A60, "SLUS_005.94");
    result = count * 20;
    remaining = count - 1;
    destination = record_address + result;
    while ((sint32)remaining >= 0)
    {
        source = destination - 20;
        for (index = 0; index < 4; ++index)
        {
            words[index] = r_u32(source + index * 4);
            words[index] = r_u32(source + index * 4);
        }
        for (index = 0; index < 4; ++index)
        {
            w_u32(destination + index * 4, words[index]);
            w_u32(destination + index * 4, words[index]);
        }
        result = r_u32(destination - 4);
        result = r_u32(destination - 4);
        w_u32(destination + 16, result);
        w_u32(destination + 16, result);
        --remaining;
        destination -= 20;
    }
    return result;
}

uint32 post_message(XportMemoryRef message)
{
    uint32 frame, queue, count, record, identifier, group_count;
    uint32 index, address, alignment, high, low, words[4], last;
    const uint8 *local = (const uint8 *)message.host_pointer;
    FUNCTION_MARKER(0x80016B3C, "SLUS_005.94");
    frame = r_u32(0x800AE0C8);
    queue = 0x800B2AA0 + (1 - frame) * 324;
    count = r_u32(queue);
    if ((sint32)count >= 16)
    {
        (void)report_memory_error(0x80010294, 0, 0);
        return 0xFFFFFFFF;
    }
    record = queue + 4;
    w_u32(queue, count + 1);
    identifier = message.kind == XPORT_MEMORY_REF_GUEST
        ? r_u16(message.guest_address) : xport_load_le16(local);
    group_count = 0;
    while ((sint32)count > 0)
    {
        if (r_u16(record) == identifier)
        {
            group_count = r_u16(record + 2);
            (void)shift_message_records(record, count);
            break;
        }
        --count;
        record += 20;
    }
    for (index = 0; index < 4; ++index)
    {
        if (message.kind == XPORT_MEMORY_REF_GUEST)
        {
            address = message.guest_address + index * 4;
            alignment = address & 3;
            high = r_u32((address + 3) & 0xFFFFFFFC);
            low = r_u32(address & 0xFFFFFFFC);
            words[index] = alignment ? (high << ((4 - alignment) * 8))
                | (low >> (alignment * 8)) : low;
        }
        else
            words[index] = xport_load_le32(local + index * 4);
    }
    for (index = 0; index < 4; ++index)
    {
        w_u32(record + index * 4, words[index]);
        w_u32(record + index * 4, words[index]);
    }
    if (message.kind == XPORT_MEMORY_REF_GUEST)
    {
        address = message.guest_address + 16;
        alignment = address & 3;
        high = r_u32((address + 3) & 0xFFFFFFFC);
        low = r_u32(address & 0xFFFFFFFC);
        last = alignment ? (high << ((4 - alignment) * 8))
            | (low >> (alignment * 8)) : low;
    }
    else
        last = xport_load_le32(local + 16);
    w_u32(record + 16, last);
    w_u32(record + 16, last);
    w_u16(record + 2, group_count + 1);
    return 0;
}

void reset_message_queues(void)
{
    FUNCTION_MARKER(0x80016AE4, "SLUS_005.94");
    w_u32(0x800B2AA0, 0);
    w_u32(0x800B2BE4, 0);
    w_u32(0x800AE0C8, 0);
}

sint32 picture_camera_zoom_limit(uint32 actor_address)
{
    uint8 matrix[32];
    uint8 points[16];
    uint32 owner;
    uint32 source;
    uint32 first;
    uint32 second;
    uint32 third;
    uint32 fourth;
    uint32 context;
    sint32 x;
    sint32 y;
    sint32 z;

    FUNCTION_MARKER(0x80066704, "SLUS_005.94");
    if (r_s32(0x800ADB44) < 0)
        return 3200;
    owner = r_u32(0x800AE1A0);
    x = r_s16(0x800B9F28);
    y = r_s16(0x800B9F2A);
    source = r_u32(owner);
    z = r_s16(0x800B9F2C);
    first = r_u32(source);
    second = r_u32(source + 4);
    third = r_u32(source + 8);
    fourth = r_u32(source + 12);
    xport_store_le32(matrix, first);
    xport_store_le32(matrix + 4, second);
    xport_store_le32(matrix + 8, third);
    xport_store_le32(matrix + 12, fourth);
    first = r_u32(source + 16);
    second = r_u32(source + 20);
    third = r_u32(source + 24);
    fourth = r_u32(source + 28);
    xport_store_le32(matrix + 16, first);
    xport_store_le32(matrix + 20, second);
    xport_store_le32(matrix + 24, third);
    xport_store_le32(matrix + 28, fourth);
    xport_store_le32(matrix + 20, x);
    xport_store_le32(matrix + 24, y);
    xport_store_le32(matrix + 28, z);
    set_transform_matrix(xport_host_ref(matrix));
    transform_short_vectors(xport_guest_ref(0x800A1AFC), xport_host_ref(points), 2);
    context = r_u32(actor_address + 0x6C);
    if (!trace_camera_segment(r_u32(context + 8), xport_host_ref(points),
        xport_host_ref(points + 8), 15, 129))
        return 3200;
    (void)read_collision_point(xport_host_ref(points + 8));
    (void)subtract_short_vectors(xport_host_ref(points + 8),
        xport_host_ref(points), xport_host_ref(points));
    return (sint32)short_vector_length(xport_host_ref(points));
}

uint32 set_collision_segment_bounds(uint32 first_address, uint32 second_address)
{
    sint32 first;
    sint32 second;
    sint32 lower;
    sint32 upper;
    uint32 index;
    uint32 source_offset;
    uint32 result;

    FUNCTION_MARKER(0x80028A38, "SLUS_005.94");
    for (index = 0; index < 3; ++index)
    {
        source_offset = index == 0 ? 0 : (index == 1 ? 4 : 2);
        first = r_s16(first_address + source_offset);
        second = r_s16(second_address + source_offset);
        result = first;
        lower = second < first ? second : first;
        upper = second < first ? first : second;
        w_u16(0x1F800024 + index * 2, lower);
        w_u16(0x1F80002C + index * 2, upper);
    }
    return result;
}

uint32 collision_manhattan_distance(uint32 point_address)
{
    sint32 point;
    sint32 origin;
    sint32 difference;
    uint32 distance = 0;
    uint32 index;
    uint32 offset;

    FUNCTION_MARKER(0x8002910C, "SLUS_005.94");
    for (index = 0; index < 3; ++index)
    {
        offset = index == 0 ? 0 : (index == 1 ? 4 : 2);
        point = r_s16(point_address + offset);
        origin = r_s16(0x1F80000C + offset);
        difference = point - origin;
        distance += difference < 0 ? -difference : difference;
    }
    return distance;
}

uint32 next_collision_object(uint32 previous_address)
{
    uint32 cursor;
    uint32 difference;
    uint32 product;
    uint32 remaining;

    FUNCTION_MARKER(0x8003342C, "SLUS_005.94");
    cursor = previous_address ? r_u32(0x800AE220) + 20 : 0x800BA080;
    w_u32(0x800AE220, cursor);
    difference = r_u32(0x800AE220) - 0x800BA080;
    product = difference * 0xCCCCCCCD;
    remaining = r_u32(0x800AE228) - (uint32)((sint32)product >> 2);
    while ((sint32)remaining > 0)
    {
        cursor = r_u32(0x800AE220);
        if (r_u16(cursor + 6))
            return r_u32(cursor + 8);
        w_u32(0x800AE220, cursor + 20);
        --remaining;
    }
    return 0;
}

uint32 function_80028888(void)
{
    uint32 second_x;
    uint32 first_x;
    uint32 second_y;
    uint32 first_y;
    uint32 second_z;
    uint32 first_z;
    uint32 saved_x;
    uint32 packed_direction;
    uint32 packed_perpendicular;
    uint32 length;
    sint32 denominator;
    sint32 x;
    sint32 y;
    sint32 z;

    FUNCTION_MARKER(0x80028888, "SLUS_005.94");
    second_x = r_u16(0x1F800014);
    first_x = r_u16(0x1F80000C);
    w_u16(0x1F80001C, second_x - first_x);
    second_y = r_u16(0x1F800018);
    first_y = r_u16(0x1F800010);
    second_z = r_u16(0x1F800016);
    first_z = r_u16(0x1F80000E);
    w_u16(0x1F800020, second_y - first_y);
    saved_x = r_u16(0x1F80001C);
    w_u16(0x1F80001E, second_z - first_z);
    packed_direction = r_u32(0x1F80001C);
    w_u16(0x1F800004, first_z - second_z);
    w_u16(0x1F800006, saved_x);
    packed_perpendicular = r_u32(0x1F800004);
    xport_gte_write_data(12, 0);
    xport_gte_write_data(14, packed_perpendicular);
    xport_gte_write_data(13, packed_direction);
    xport_gte_execute(0x1400006);
    w_u32(0x1F800008, xport_gte_read_data(24));
    length = SquareRoot0(r_s32(0x1F800008));
    if (!length)
        return 0;
    denominator = (sint32)length;
    /* Halfword times 256 cannot reach the signed division overflow case */
    x = r_s16(0x1F80001C) * 256 / denominator;
    y = r_s16(0x1F800020) * 256 / denominator;
    z = r_s16(0x1F80001E) * 256 / denominator;
    w_u16(0x1F80001C, x);
    w_u16(0x1F800020, y);
    w_u16(0x1F80001E, z);
    return length;
}

uint32 function_80028f9c(uint32 record_address, sint32 remaining, uint32 type)
{
    uint32 first;
    uint32 second;
    uint32 third;
    uint32 result;
    uint32 distance;
    uint32 count;
    uint32 best;
    uint32 types;
    uint32 attributes;
    sint32 point_height;
    sint32 height;

    FUNCTION_MARKER(0x80028F9C, "SLUS_005.94");
    first = r_u32(record_address);
    second = r_u32(record_address + 4);
    third = r_u32(record_address + 8);
    w_u32(0x1F800034, first);
    w_u32(0x1F800038, second);
    w_u32(0x1F80003C, third);
    first = r_u32(record_address + 12);
    w_u32(0x1F800040, first);
    result = function_80028ad0();
    if (!result)
        return result;
    distance = function_80028bd0();
    result = function_80028d64(distance);
    if (!result)
        return result;
    if (r_s32(0x1F800060) < remaining)
        (void)function_80028ea4(result);
    point_height = r_s16(0x1F800050);
    result = r_s16(0x1F800038);
    height = point_height - (sint32)result;
    if (height < 0)
        return result;
    if (r_s16(0x1F80003A) < height)
        return 0x1F800000;
    count = r_u32(0x1F80006C);
    best = r_u32(0x1F80005C);
    w_u32(0x1F80006C, count + 1);
    if ((sint32)best < (sint32)distance)
        return 0x1F80006C;
    first = r_u32(0x1F80004C);
    second = r_u32(0x1F800050);
    w_u32(0x1F800054, first);
    w_u32(0x1F800058, second);
    w_u32(0x1F80005C, distance);
    types = r_u32(0x1F800070);
    attributes = r_u16(0x1F80006A);
    w_u32(0x1F800064, record_address);
    result = r_u8(types - (uint32)remaining) << 8;
    w_u16(0x1F800068, attributes | (type & 0x7F) | result);
    return result;
}

uint32 function_80028ad0(void)
{
    sint32 first;
    sint32 second;
    sint32 lower;
    sint32 upper;
    sint32 bound;
    sint32 first_height;
    sint32 second_height;
    sint32 first_extent;
    sint32 second_extent;

    FUNCTION_MARKER(0x80028AD0, "SLUS_005.94");
    first = r_s16(0x1F800034);
    bound = r_s16(0x1F80002C);
    if (bound < first)
        return 0;
    first = r_s16(0x1F80003C);
    bound = r_s16(0x1F800024);
    if (first < bound)
        return 0;
    first = r_s16(0x1F800036);
    second = r_s16(0x1F80003E);
    lower = second < first ? second : first;
    upper = second < first ? first : second;
    bound = r_s16(0x1F800030);
    if (bound < lower)
        return 0;
    bound = r_s16(0x1F800028);
    if (upper < bound)
        return 0;
    bound = r_s16(0x1F80002E);
    first_height = r_s16(0x1F800038);
    second_height = r_s16(0x1F800040);
    if (bound < first_height && bound < second_height)
        return 0;
    bound = r_s16(0x1F800026);
    first_extent = r_s16(0x1F80003A);
    second_extent = r_s16(0x1F800042);
    return first_height + first_extent >= bound || second_height + second_extent >= bound;
}

uint32 function_80028ea4(uint32 region)
{
    sint32 point;
    sint32 base;
    sint32 denominator;
    sint32 numerator;
    sint32 factor;
    sint32 first;
    sint32 second;
    sint32 third;
    uint32 output_first;
    uint32 output_second;
    uint32 output_third;

    FUNCTION_MARKER(0x80028EA4, "SLUS_005.94");
    if (region == 1)
    {
        point = r_s16(0x1F80004C);
        base = r_s16(0x1F800034);
        denominator = r_s16(0x1F800048);
    }
    else
    {
        point = r_s16(0x1F80004E);
        base = r_s16(0x1F800036);
        denominator = r_s16(0x1F80004A);
    }
    numerator = (point - base) * 4096;
    if (!denominator)
        xport_mips_break(7);
    factor = numerator / denominator;
    xport_gte_write_data(8, factor);
    first = r_s16(0x1F800040);
    second = r_s16(0x1F800042);
    third = r_s16(0x1F800044);
    xport_gte_write_control(21, first);
    xport_gte_write_control(22, second);
    xport_gte_write_control(23, third);
    first = r_s16(0x1F800038);
    second = r_s16(0x1F80003A);
    third = r_s16(0x1F80003C);
    xport_gte_write_data(9, first);
    xport_gte_write_data(10, second);
    xport_gte_write_data(11, third);
    xport_gte_execute(0x980011);
    output_first = xport_gte_read_data(9);
    output_second = xport_gte_read_data(10);
    output_third = xport_gte_read_data(11);
    w_u16(0x1F800038, output_first);
    w_u16(0x1F80003A, output_second);
    w_u16(0x1F80003C, output_third);
    return numerator;
}

uint32 function_80028bd0(void)
{
    uint32 end_x;
    uint32 start_x;
    uint32 end_z;
    uint32 start_z;
    uint32 direction;
    uint32 edge;
    uint32 displacement;
    uint32 numerator;
    uint32 dividend;
    sint32 denominator;
    sint32 divisor;
    sint32 quotient;

    FUNCTION_MARKER(0x80028BD0, "SLUS_005.94");
    end_x = r_u16(0x1F80003C);
    start_x = r_u16(0x1F800034);
    end_z = r_u16(0x1F80003E);
    start_z = r_u16(0x1F800036);
    direction = r_u32(0x1F80001C);
    w_u16(0x1F800048, end_x - start_x);
    w_u16(0x1F80004A, end_z - start_z);
    edge = r_u32(0x1F800048);
    xport_gte_write_data(12, 0);
    xport_gte_write_data(14, direction);
    xport_gte_write_data(13, edge);
    xport_gte_execute(0x1400006);
    end_x = r_u16(0x1F80000C);
    start_x = r_u16(0x1F800034);
    end_z = r_u16(0x1F80000E);
    w_u16(0x1F800044, end_x - start_x);
    w_u16(0x1F800046, end_z - start_z);
    denominator = (sint32)xport_gte_read_data(24) / 16;
    displacement = r_u32(0x1F800044);
    if (!denominator)
        return 1000000;
    xport_gte_write_data(12, 0);
    xport_gte_write_data(14, edge);
    xport_gte_write_data(13, displacement);
    xport_gte_execute(0x1400006);
    numerator = xport_gte_read_data(24);
    if ((sint32)numerator < 0)
    {
        numerator = 0u - numerator;
        denominator = -denominator;
    }
    if ((sint32)numerator > 0x08FFFFFF)
    {
        dividend = numerator;
        divisor = denominator / 16;
    }
    else
    {
        dividend = numerator << 4;
        divisor = denominator;
    }
    if (!divisor)
        xport_mips_break(7);
    if (dividend == 0x80000000 && divisor == -1)
        xport_mips_break(6);
    quotient = (sint32)dividend / divisor;
    return quotient < 0 ? 1000000 : (uint32)quotient;
}

uint32 function_80028d64(uint32 distance)
{
    uint32 x_product;
    uint32 y_product;
    uint32 z_product;
    uint32 x;
    uint32 y;
    uint32 z;
    uint32 origin;
    sint32 edge_x;
    sint32 point;
    sint32 bound;

    FUNCTION_MARKER(0x80028D64, "SLUS_005.94");
    x_product = (uint32)r_s16(0x1F80001C) * distance;
    if ((sint32)x_product < 0)
        x_product += 255;
    y_product = (uint32)r_s16(0x1F800020) * distance;
    origin = r_u16(0x1F80000C);
    x = origin + (uint32)((sint32)x_product >> 8);
    w_u16(0x1F80004C, x);
    if ((sint32)y_product < 0)
        y_product += 255;
    z_product = (uint32)r_s16(0x1F80001E) * distance;
    origin = r_u16(0x1F800010);
    y = origin + (uint32)((sint32)y_product >> 8);
    w_u16(0x1F800050, y);
    if ((sint32)z_product < 0)
        z_product += 255;
    origin = r_u16(0x1F80000E);
    edge_x = r_s16(0x1F800048);
    z = origin + (uint32)((sint32)z_product >> 8);
    w_u16(0x1F80004E, z);
    if (edge_x)
    {
        point = (sint16)x;
        bound = r_s16(0x1F800034) - 32;
        if (point < bound)
            return 0;
        bound = r_s16(0x1F80003C) + 32;
        return point <= bound;
    }
    point = (sint16)z;
    bound = r_s16(0x1F800036) - 32;
    if (point < bound)
        return 0;
    bound = r_s16(0x1F80003E) + 32;
    return point <= bound ? 2 : 0;
}

uint32 function_80029428(uint32 record_address)
{
    uint32 first;
    uint32 second;
    uint32 third;
    uint32 flags;
    uint32 result;
    uint32 distance;
    uint32 end_x;
    uint32 start_x;
    uint32 start_y;
    uint32 end_z;
    uint32 start_z;
    uint32 origin;
    uint32 product;
    uint32 index;
    sint32 point;
    sint32 bound;
    sint32 first_height;
    sint32 second_height;
    sint32 denominator;
    sint32 factor;
    sint32 quotients[3];
    sint32 inside;

    FUNCTION_MARKER(0x80029428, "SLUS_005.94");
    first = r_u32(record_address);
    second = r_u32(record_address + 4);
    third = r_u32(record_address + 8);
    w_u32(0x1F800034, first);
    w_u32(0x1F800038, second);
    w_u32(0x1F80003C, third);
    first = r_u32(record_address + 12);
    w_u32(0x1F800040, first);
    point = r_s16(0x1F800036);
    bound = r_s16(0x1F800030);
    if (bound < point)
        return 0;
    point = r_s16(0x1F80003E);
    bound = r_s16(0x1F800028);
    if (point < bound)
        return 0;
    point = r_s16(0x1F800034);
    bound = r_s16(0x1F80002C);
    if (bound < point)
        return 0;
    point = r_s16(0x1F80003C);
    bound = r_s16(0x1F800024);
    if (point < bound)
        return 0;
    point = r_s16(0x1F800038);
    bound = r_s16(0x1F80002E);
    if (bound < point)
        return 0;
    point = r_s16(0x1F800040);
    bound = r_s16(0x1F800026);
    if (point < bound)
        return 0;
    flags = r_s16(0x1F80003A);
    if (flags & 2)
    {
        first_height = r_s16(0x1F800010);
        second_height = r_s16(0x1F800018);
        if (first_height == second_height)
            return second_height;
        distance = function_80029174();
    }
    else
    {
        if (!r_u32(0x1F80008C))
        {
            first = xport_gte_read_control(0);
            second = xport_gte_read_control(1);
            w_u32(0x1F800090, first);
            w_u32(0x1F800094, second);
            first = xport_gte_read_control(2);
            second = xport_gte_read_control(3);
            third = xport_gte_read_control(4);
            w_u32(0x1F800098, first);
            w_u32(0x1F80009C, second);
            w_u32(0x1F8000A0, third);
            first = xport_gte_read_control(5);
            second = xport_gte_read_control(6);
            third = xport_gte_read_control(7);
            w_u32(0x1F8000A4, first);
            w_u32(0x1F8000A8, second);
            w_u32(0x1F8000AC, third);
            w_u32(0x1F80008C, 1);
        }
        w_u32(0x1F80007C, r_s16(record_address + 0x16));
        w_u32(0x1F800080, r_s16(record_address + 0x26));
        w_u32(0x1F800084, r_s16(record_address + 0x1E));
        xport_gte_write_data(9, r_u32(0x1F80007C));
        xport_gte_write_data(10, r_u32(0x1F800080));
        xport_gte_write_data(11, r_u32(0x1F800084));
        end_x = r_u16(0x1F800014);
        start_x = r_u16(0x1F80000C);
        start_y = r_u16(0x1F800010);
        end_z = r_u16(0x1F800016);
        start_z = r_u16(0x1F80000E);
        w_u16(0x1F8000B0, end_x - start_x);
        first = r_u16(0x1F800018);
        w_u16(0x1F8000B4, end_z - start_z);
        w_u16(0x1F8000B2, first - start_y);
        first = r_u16(record_address + 0x10);
        w_u16(0x1F8000B6, first - start_x);
        first = r_u16(record_address + 0x14);
        w_u16(0x1F8000B8, first - start_y);
        first = r_u16(record_address + 0x12);
        w_u16(0x1F8000BA, first - start_z);
        first = r_u32(0x1F8000B0);
        second = r_u32(0x1F8000B4);
        xport_gte_write_control(0, first);
        xport_gte_write_control(1, second);
        first = r_u32(0x1F8000B8);
        second = r_u32(0x1F8000BC);
        third = r_u32(0x1F8000C0);
        xport_gte_write_control(2, first);
        xport_gte_write_control(3, second);
        xport_gte_write_control(4, third);
        xport_gte_execute(0x49E012);
        w_u32(0x1F80007C, xport_gte_read_data(25));
        w_u32(0x1F800080, xport_gte_read_data(26));
        w_u32(0x1F800084, xport_gte_read_data(27));
        denominator = r_s32(0x1F80007C);
        factor = r_s32(0x1F800080);
        distance = 1000000;
        if ((denominator < 0 && factor < 0) || (denominator > 0 && factor > 0))
        {
            for (index = 0; index < 3; ++index)
            {
                product = (uint32)r_s16(0x1F8000B0 + index * 2) * (uint32)factor;
                if (!denominator)
                    xport_mips_break(7);
                if (product == 0x80000000 && denominator == -1)
                    xport_mips_break(6);
                quotients[index] = (sint32)product / denominator;
            }
            origin = r_u16(0x1F80000C);
            w_u32(0x1F800074, 1000000);
            w_u16(0x1F80004C, origin + (uint32)quotients[0]);
            first = r_u16(0x1F800010);
            second = r_u16(0x1F80000E);
            w_u16(0x1F800050, first + (uint32)quotients[1]);
            w_u16(0x1F80004E, second + (uint32)quotients[2]);
            distance = collision_manhattan_distance(0x1F80004C);
        }
    }
    if ((sint32)distance >= r_s32(0x1F80005C))
        return 0;
    inside = 0;
    point = r_s16(0x1F80004C);
    bound = r_s16(0x1F800034);
    if (point >= bound)
    {
        bound = r_s16(0x1F80003C);
        if (point <= bound)
        {
            point = r_s16(0x1F80004E);
            bound = r_s16(0x1F800036);
            if (point >= bound)
            {
                bound = r_s16(0x1F80003E);
                inside = point <= bound;
            }
        }
    }
    result = flags & 1;
    if (!inside)
        return result;
    if (!result)
    {
        result = function_80029290(record_address);
        if (!result)
            return result;
    }
    result = r_u32(0x1F80006C);
    w_u32(0x1F80006C, result + 1);
    result = r_u32(0x1F80004C);
    first = r_u32(0x1F800050);
    w_u32(0x1F800054, result);
    w_u32(0x1F800058, first);
    w_u32(0x1F80005C, distance);
    w_u32(0x1F800064, record_address & 0x7FFFFFFF);
    return result;
}

uint32 function_80029174(void)
{
    sint32 height, start_height, end_height, numerator, denominator;
    sint32 x, y, z;
    uint32 result_x, result_y, result_z, distance;
    FUNCTION_MARKER(0x80029174, "SLUS_005.94");
    height = r_s16(0x1F800038);
    if ((uint32)height == r_u32(0x1F800074))
        return r_u32(0x1F800078);
    start_height = r_s16(0x1F800010);
    end_height = r_s16(0x1F800018);
    numerator = (height - start_height) * 4096;
    denominator = end_height - start_height;
    if (!denominator)
        xport_mips_break(7);
    xport_gte_write_data(8, numerator / denominator);
    x = r_s16(0x1F800014);
    y = r_s16(0x1F800016);
    z = r_s16(0x1F800018);
    xport_gte_write_control(21, x);
    xport_gte_write_control(22, y);
    xport_gte_write_control(23, z);
    x = r_s16(0x1F80000C);
    y = r_s16(0x1F80000E);
    z = r_s16(0x1F800010);
    xport_gte_write_data(9, x);
    xport_gte_write_data(10, y);
    xport_gte_write_data(11, z);
    xport_gte_execute(0x980011);
    result_x = xport_gte_read_data(9);
    result_y = xport_gte_read_data(10);
    result_z = xport_gte_read_data(11);
    w_u16(0x1F80004C, result_x);
    w_u16(0x1F80004E, result_y);
    w_u16(0x1F800050, result_z);
    w_u32(0x1F800074, height);
    distance = collision_manhattan_distance(0x1F80004C);
    w_u32(0x1F800078, distance);
    return distance;
}

uint32 function_80029290(uint32 record_address)
{
    uint32 point, first, second, third, fourth;
    sint32 result;
    int negative;
    FUNCTION_MARKER(0x80029290, "SLUS_005.94");
    point = r_u32(0x1F80004C);
    first = r_u32(record_address + 0x10);
    second = r_u32(record_address + 0x18);
    xport_gte_write_data(12, first);
    xport_gte_write_data(14, point);
    xport_gte_write_data(13, second);
    xport_gte_execute(0x1400006);
    third = r_u32(record_address + 0x20);
    w_u32(0x1F800008, xport_gte_read_data(24));
    negative = r_s32(0x1F800008) < 0;
    xport_gte_write_data(12, second);
    xport_gte_write_data(14, point);
    xport_gte_write_data(13, third);
    xport_gte_execute(0x1400006);
    fourth = r_u32(record_address + 0x28);
    w_u32(0x1F800008, xport_gte_read_data(24));
    result = r_s32(0x1F800008);
    if (negative ? result > 0 : result < 0)
        return 0;
    xport_gte_write_data(12, third);
    xport_gte_write_data(14, point);
    xport_gte_write_data(13, fourth);
    xport_gte_execute(0x1400006);
    w_u32(0x1F800008, xport_gte_read_data(24));
    result = r_s32(0x1F800008);
    if (negative ? result > 0 : result < 0)
        return 0;
    xport_gte_write_data(12, fourth);
    xport_gte_write_data(14, point);
    xport_gte_write_data(13, first);
    xport_gte_execute(0x1400006);
    w_u32(0x1F800008, xport_gte_read_data(24));
    result = r_s32(0x1F800008);
    return negative ? result <= 0 : result >= 0;
}

uint32 update_sight_packet_coordinates(uint32 actor_address, sint32 frame,
    uint32 packet_address, uint32 animation_index, uint32 indices_address,
    uint32 deltas_address, uint32 packet_offset, uint32 flags)
{
    uint32 x_address, y_address, stride, cursor, end, baseline;
    uint32 index, delta_address, value, difference, product, delta_y;
    sint32 delta_x;
    int apply_delta;
    FUNCTION_MARKER(0x800737A4, "SLUS_005.94");
    x_address = packet_address + 8;
    y_address = packet_address + 10;
    stride = ((r_u8(packet_address + 7) >> 2) & 4) + 4;
    cursor = indices_address + animation_index * 4 - 4;
    end = cursor + 4;
    baseline = r_u32(r_u32(actor_address + 0x34) + 8) + packet_offset + 8;
    do
    {
        index = r_u8(cursor);
        if (index)
        {
            delta_address = deltas_address + index * 4 - 4;
            apply_delta = 0;
            if (frame == -1)
            {
                value = r_u8(delta_address);
                difference = value - r_u8(delta_address + 1);
                apply_delta = 1;
            }
            else if ((sint32)r_u8(delta_address) < frame)
            {
                value = r_u8(delta_address + 1) + 1;
                if ((sint32)value >= frame || !(flags & 0x8000))
                {
                    value = r_u32(baseline);
                    w_u32(x_address, value);
                    difference = (uint32)frame - r_u8(delta_address + 1);
                    apply_delta = (sint32)difference < 0;
                }
            }
            if (apply_delta)
            {
                product = difference * (uint32)r_s8(delta_address + 2);
                delta_x = (sint32)product / 4;
                product = difference * (uint32)r_s8(delta_address + 3);
                delta_y = (uint32)((sint32)product / 4);
                value = r_u16(x_address);
                w_u16(x_address, value + (uint32)delta_x);
                value = r_u16(y_address);
                w_u16(y_address, value + delta_y);
            }
        }
        baseline += stride;
        y_address += stride;
        ++cursor;
        x_address += stride;
    } while ((sint32)cursor < (sint32)end);
    return 0;
}

sint32 load_sight_actor(uint32 actor_address, uint32 name_hash, uint32 position_address,
    sint16 parameter, uint32 configuration)
{
    uint32 flags, resource, descriptors, bytes, indices, deltas;
    uint32 buffer, source, destination, value, packet, allocations, frame;
    uint32 index, words;
    sint32 remaining;
    FUNCTION_MARKER(0x80074084, "SLUS_005.94");
    flags = r_u32(actor_address + 0x54);
    resource = find_resource_buffer(resource_key(name_hash, 115));
    w_u32(actor_address + 0x34, resource);
    if (!resource)
        return -1;
    descriptors = r_u32(resource + 4);
    bytes = r_u16(resource);
    remaining = r_u8(resource + 3);
    indices = r_u32(resource + 12);
    deltas = r_u32(resource + 16);
    allocations = 0;
    buffer = allocate_heap2_block(bytes * 2);
    w_u32(actor_address + 0x38, buffer);
    if (!buffer)
        return -1;
    resource = r_u32(actor_address + 0x34);
    w_u32(actor_address + 0x3C, buffer + bytes);
    source = r_u32(resource + 8);
    destination = buffer;
    words = bytes / 4;
    for (index = 0; index < words; ++index)
    {
        value = r_u32(source);
        source += 4;
        w_u32(destination, value);
        destination += 4;
    }
    while (--remaining >= 0)
    {
        packet = buffer + r_u16(descriptors + 2);
        value = r_u32(packet);
        if (value != 255)
            w_u8(packet + 3, value);
        if (!(flags & 2))
        {
            value = r_u8(descriptors);
            if (value)
                (void)update_sight_packet_coordinates(actor_address, -1, packet,
                    value, indices, deltas, 0, 0);
        }
        if (r_u8(packet + 7) & 2)
            ++allocations;
        descriptors += 4;
    }
    source = buffer;
    destination = buffer + bytes;
    for (index = 0; index < words; ++index)
    {
        value = r_u32(source);
        source += 4;
        w_u32(destination, value);
        destination += 4;
    }
    if (flags & 2)
    {
        resource = r_u32(actor_address + 0x34);
        value = r_u8(resource + 2) + 2;
        w_u32(actor_address + 0x2C, value);
    }
    else
        w_u32(actor_address + 0x2C, 0);
    w_u32(actor_address + 0x30, (flags >> 1) & 1);
    w_u32(actor_address + 0x20, parameter);
    w_u32(actor_address + 0x24, position_address);
    if (!allocations)
    {
        w_u32(actor_address + 0x44, 0);
        w_u32(actor_address + 0x48, 0);
    }
    else
    {
        value = allocate_heap2_block(allocations * 16);
        if (!value)
            return -1;
        w_u32(actor_address + 0x44, value);
        w_u32(actor_address + 0x48, value + allocations * 8);
    }
    frame = r_u32(0x800AE0A0);
    w_u32(actor_address + 0x40, allocations);
    w_u32(actor_address + 0x4C, configuration);
    w_u32(actor_address + 0x50, 0);
    w_u32(actor_address + 0x54, 0);
    w_u16(actor_address + 0x5A, 0);
    w_u16(actor_address + 0x58, frame);
    return 0;
}

uint32 destroy_sight_actor(uint32 actor_address)
{
    uint32 buffer, count, flags;
    FUNCTION_MARKER(0x80073FEC, "SLUS_005.94");
    buffer = r_u32(actor_address + 0x38);
    if (buffer)
        (void)defer_heap2_block_free(buffer);
    buffer = r_u32(actor_address + 0x44);
    if (buffer)
        (void)defer_heap2_block_free(buffer);
    count = r_u32(0x800A1D50);
    if ((sint32)count > 0)
    {
        --count;
        w_u32(0x800A1D50, count);
        if (!count)
            w_u32(0x800A1D54, 0xFFFFFFFF);
    }
    flags = r_u32(0x800A1D58) & 0xFFFFFFFE;
    w_u32(0x800A1D58, flags);
    return flags;
}

uint32 allocate_heap2_block(uint32 bytes)
{
    FUNCTION_MARKER(0x800167D8, "SLUS_005.94");
    return allocate_heap_block(2, bytes);
}

uint32 update_sight_actor(uint32 actor_address)
{
    uint32 position, value, expected, flags, previous, frame, counter;
    uint32 resource, descriptors, animation_frame, mode_packet, playback;
    uint32 indices, deltas, packet_buffer, ordering, bit, configuration;
    uint32 descriptor_flags, animation, packet_offset, packet, period_address;
    uint32 period, threshold, packet_word, other;
    sint32 remaining, remainder;
    int animate;
    FUNCTION_MARKER(0x80073AE0, "SLUS_005.94");
    position = r_u32(actor_address + 0x24);
    value = (uint32)r_s16(position);
    expected = r_u32(actor_address + 0x20);
    if (expected != value)
        return request_actor_destruction(actor_address);
    flags = r_u32(actor_address + 0x54);
    previous = r_u16(actor_address + 0x58);
    frame = r_u32(0x800AE0A0);
    w_u32(actor_address + 0x54, flags & 0xFFFF7FFF);
    if (previous != frame)
    {
        counter = r_u16(actor_address + 0x5A) + 1;
        w_u16(actor_address + 0x5A, counter);
        if ((counter & 0xFFFF) == 2)
        {
            flags = r_u32(actor_address + 0x54);
            w_u16(actor_address + 0x5A, 0);
            w_u32(actor_address + 0x54, flags | 0x8000);
        }
    }
    frame = r_u32(0x800AE0A0);
    w_u16(actor_address + 0x58, frame);
    (void)consume_sight_messages();
    value = r_u32(0x800AE130);
    resource = r_u32(actor_address + 0x34);
    frame = r_u32(0x800AE0A0);
    w_u32(actor_address + 0x28, value);
    remaining = r_u8(resource + 3);
    descriptors = r_u32(resource + 4);
    animation_frame = r_u32(actor_address + 0x2C);
    mode_packet = r_u32(actor_address + frame * 4 + 0x44);
    playback = r_u32(actor_address + 0x30);
    indices = r_u32(resource + 12);
    ordering = r_u32(0x800B4358 + frame * 4);
    deltas = r_u32(resource + 16);
    packet_buffer = r_u32(actor_address + frame * 4 + 0x38);
    if (!playback && (sint32)r_u8(resource + 2) < (sint32)animation_frame)
    {
        flags = r_u32(actor_address + 0x54);
        bit = 0x100u << (frame & 31);
        if (!(flags & bit))
        {
            w_u32(actor_address + 0x54, flags | bit);
            (void)reset_sight_packets(actor_address, frame);
        }
        if ((r_u32(actor_address + 0x54) & 0x300) == 0x300)
            w_u32(actor_address + 0x30, 1);
    }
    configuration = r_u32(actor_address + 0x4C);
    flags = r_u32(actor_address + 0x54);
    if (configuration)
    {
        if (r_s16(configuration) || r_s16(configuration + 2))
            w_u32(actor_address + 0x50, 0);
        else
        {
            counter = r_u32(actor_address + 0x50) + 1;
            w_u32(actor_address + 0x50, counter);
            if ((sint32)counter >= 3 && !(flags & 0x8000))
                w_u32(actor_address + 0x50, 2);
        }
    }
    frame = r_u32(0x800AE0A0);
    animate = !(flags & (0x100u << (frame & 31))) && animation_frame != 0;
    while (remaining > 0)
    {
        --remaining;
        packet_offset = r_u16(descriptors + 2);
        descriptor_flags = r_u8(descriptors + 1);
        animation = r_u8(descriptors);
        descriptors += 4;
        packet = packet_buffer + packet_offset;
        if (animate && animation)
            (void)update_sight_packet_coordinates(actor_address, (sint32)animation_frame,
                packet, animation, indices, deltas, packet_offset, flags);
        value = descriptor_flags & 0x3F;
        if (value)
        {
            resource = r_u32(actor_address + 0x34);
            period_address = r_u32(resource + 0x14) + value * 4 - 4;
            period = r_u8(period_address);
            value = r_u32(actor_address + 0x2C);
            if (!period)
                xport_mips_break(7);
            remainder = (sint32)value % (sint32)period;
            threshold = r_u8(period_address + 1);
            if (remainder < (sint32)threshold)
                continue;
        }
        if (playback && configuration)
            (void)offset_sight_packet(actor_address, packet, configuration, packet_offset);
        packet_word = r_u32(packet);
        if (packet_word == 255)
        {
            if (!(r_u32(0x800A1D58) & 1) && !(r_u32(0x800AE1D0) & 0x4000000))
                (void)draw_sight_packet_text(packet);
            continue;
        }
        if (!(r_u32(0x800A1D58) & 1) && !(r_u32(0x800AE1D0) & 0x4000000))
        {
            other = r_u32(ordering);
            w_u32(packet, (packet_word & 0xFF000000) | (other & 0xFFFFFF));
            other = r_u32(ordering);
            w_u32(ordering, (other & 0xFF000000) | (packet & 0xFFFFFF));
        }
        if (r_u8(packet + 7) & 2)
        {
            SetDrawMode1(psx_addr(mode_packet, 8), 0, 1, (descriptor_flags >> 6) * 32);
            if (!(r_u32(0x800A1D58) & 1) && !(r_u32(0x800AE1D0) & 0x4000000))
            {
                packet_word = r_u32(mode_packet);
                other = r_u32(ordering);
                w_u32(mode_packet, (packet_word & 0xFF000000) | (other & 0xFFFFFF));
                other = r_u32(ordering);
                w_u32(ordering, (other & 0xFF000000) | (mode_packet & 0xFFFFFF));
            }
            mode_packet += 8;
        }
    }
    value = r_u32(actor_address + 0x2C);
    if ((sint32)value <= 0x7FFEFFFF && !r_u32(0x800AE0A8))
        w_u32(actor_address + 0x2C, value + 1);
    return reset_ui_text();
}

uint32 request_actor_destruction(uint32 actor_address)
{
    FUNCTION_MARKER(0x800153F8, "SLUS_005.94");
    if (!actor_address)
        (void)report_assertion(0x800ADA60, 470);
    w_u32(actor_address + 8, 0x80015350);
    return 0x80015350;
}

uint32 reset_sight_packets(uint32 actor_address, uint32 frame)
{
    uint32 buffer, resource, descriptors, bytes, source, destination;
    uint32 index, value, packet;
    sint32 remaining;
    FUNCTION_MARKER(0x800739E8, "SLUS_005.94");
    buffer = r_u32(actor_address + frame * 4 + 0x38);
    resource = r_u32(actor_address + 0x34);
    destination = buffer;
    descriptors = r_u32(resource + 4);
    remaining = r_u8(resource + 3);
    bytes = r_u16(resource);
    source = r_u32(resource + 8);
    for (index = 0; index < bytes / 4; ++index)
    {
        value = r_u32(source);
        source += 4;
        w_u32(destination, value);
        destination += 4;
    }
    value = 0;
    while (--remaining >= 0)
    {
        packet = buffer + r_u16(descriptors + 2);
        value = r_u32(packet);
        if (value != 255)
            w_u8(packet + 3, value);
        descriptors += 4;
    }
    return value;
}

uint32 offset_sight_packet(uint32 actor_address, uint32 packet_address,
    uint32 offset_address, uint32 packet_offset)
{
    uint32 resource, baseline, flags, header, count, stride;
    uint32 x_address, y_address, value, offset, index;
    FUNCTION_MARKER(0x8007390C, "SLUS_005.94");
    if (r_s32(actor_address + 0x50) >= 3)
        return 0;
    resource = r_u32(actor_address + 0x34);
    baseline = r_u32(resource + 8);
    flags = r_u8(packet_address + 7);
    baseline += packet_offset;
    header = r_u32(baseline);
    if (header == 255)
        count = 1;
    else if (flags & 0x40)
        count = flags & 4 ? 4 : flags & 8 ? 3 : 2;
    else
        count = flags & 8 ? 4 : 3;
    stride = ((flags >> 4) & 1) * 4 + 4;
    baseline += 8;
    x_address = packet_address + 8;
    y_address = packet_address + 10;
    for (index = 0; index < count; ++index)
    {
        value = r_u32(baseline);
        baseline += stride;
        w_u32(x_address, value);
        value = r_u16(x_address);
        offset = r_u16(offset_address);
        w_u16(x_address, value + offset);
        value = r_u16(y_address);
        offset = r_u16(offset_address + 2);
        x_address += stride;
        w_u16(y_address, value + offset);
        y_address += stride;
    }
    return 0;
}
uint32 draw_ui_text_arguments(XportMemoryRef format, PsxFormatArgumentReader read_argument, void *context)
{
    char text[64];
    uint32 end_address;
    uint32 start_address;
    uint32 capacity;
    uint32 length;
    uint32 required;
    uint32 flags;

    FUNCTION_MARKER(0x8003AF48, "SLUS_005.94");
    if (r_u32(0x800A0A24))
    {
        psx_format_arguments(xport_host_ref(text), format,
            xport_guest_ref(0x800A68B0), read_argument, context);
        end_address = r_u32(0x800A0A2C);
        start_address = r_u32(0x800A0A24);
        capacity = end_address - start_address;
        length = (uint32)strlen(text);
        required = length * 20 + 40;
        if (capacity >= required)
        {
            flags = r_u32(0x800A0A40);
            if (flags & 0x10)
                draw_small_text(0x800A0A24, xport_guest_ref(0x800A0A38), xport_host_ref(text));
            else
                draw_ui_glyphs(0x800A0A24, xport_guest_ref(0x800A0A38), xport_host_ref(text));
            queue_ui_text_draw_mode();
        }
    }
    return r_u32(0x800A0A38);
}

uint32 initialize_actor(uint32 priority, uint32 actor_address, uint32 release_address)
{
    uint32 head_address;
    uint32 next_address;

    FUNCTION_MARKER(0x80015240, "SLUS_005.94");
    if (priority >= 9)
        report_assertion(0x800ADA60, 377);
    head_address = 0x800AF3B8 + priority * 0x44;
    next_address = r_u32(head_address);
    w_u32(head_address, actor_address);
    w_u32(next_address + 4, actor_address);
    w_u32(actor_address + 4, head_address);
    w_u32(actor_address, next_address);
    w_u32(actor_address + 12, 0);
    w_u32(actor_address + 8, 0);
    w_u32(actor_address + 16, release_address);
    return head_address;
}

uint32 actor_new(uint32 priority, uint32 bytes)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800152CC, "SLUS_005.94");
    actor_address = allocate_heap2_block(bytes);
    if (actor_address)
    {
        function_80016768(actor_address, bytes);
        initialize_actor(priority, actor_address, 0x800167FC);
    }
    return actor_address;
}

uint32 actor_destroy(uint32 actor_address)
{
    uint32 previous_address;
    uint32 next_address;
    uint32 callback_address;

    FUNCTION_MARKER(0x80015350, "SLUS_005.94");
    if (!actor_address)
        report_assertion(0x800ADA60, 445);
    previous_address = r_u32(actor_address + 4);
    next_address = r_u32(actor_address);
    if (!previous_address || !next_address)
        report_assertion(0x800ADA60, 451);
    w_u32(previous_address, next_address);
    w_u32(next_address + 4, previous_address);
    callback_address = r_u32(actor_address + 12);
    w_u32(actor_address, 0);
    w_u32(actor_address + 4, 0);
    if (callback_address)
        psx_dispatch_guest_call(callback_address, 1, actor_address, 0, 0);
    callback_address = r_u32(actor_address + 16);
    if (callback_address)
        return psx_dispatch_guest_call(callback_address, 1, actor_address, 0, 0);
    return 0;
}

uint32 initialize_overlay_load_address(void)
{
    uint32 address;

    FUNCTION_MARKER(0x8002BE38, "SLUS_005.94");
    address = get_overlay_load_address();
    w_u32(0x800AE148, address);
    return address;
}

uint32 find_actor_constructor(uint32 actor_class)
{
    uint32 pass;
    uint32 table_address;

    FUNCTION_MARKER(0x8002BE98, "SLUS_005.94");
    for (pass = 0; pass < 2; ++pass)
    {
        table_address = pass ? r_u32(0x800AE148) : 0x8009FA30;
        while (r_u32(table_address + 4))
        {
            if (r_u16(table_address) == actor_class)
                return r_u32(table_address + 4);
            table_address += 8;
        }
    }
    report_memory_error(0x80010C30, actor_class, 0);
    return 0;
}

uint32 initialize_actor_lists(void)
{
    uint32 priority;
    uint32 list_address = 0x800AF398;
    uint32 modes_address = 0x8009FA5C;

    FUNCTION_MARKER(0x80014E7C, "SLUS_005.94");
    for (priority = 0; priority < 9; ++priority)
    {
        w_u32(list_address, 0);
        w_u32(list_address + 4, list_address + 32);
        w_u32(list_address + 32, list_address);
        w_u32(list_address + 36, 0);
        w_u32(list_address + 12, 0);
        w_u32(list_address + 8, 0);
        w_u32(list_address + 44, 0);
        w_u32(list_address + 40, 0);
        w_u16(list_address + 64, r_u16(modes_address));
        w_u16(list_address + 66, r_u16(modes_address + 2));
        list_address += 0x44;
        modes_address += 4;
    }
    w_u32(0x800AE0A8, 0);
    return 0;
}

uint32 clear_resource_loaders(void)
{
    uint32 index;

    FUNCTION_MARKER(0x80015744, "SLUS_005.94");
    for (index = 0; index < 26; ++index)
        w_u32(0x800AF600 + index * 4, 0);
    return 0;
}

uint32 clear_cached_resource_keys(void)
{
    uint32 index;

    FUNCTION_MARKER(0x80015768, "SLUS_005.94");
    for (index = 0; index < 128; ++index)
        w_u32(0x800AF670 + index * 8, 0);
    w_u32(0x800AE0B4, 0);
    w_u32(0x800AE0B8, 0);
    return 0;
}

uint32 restore_resident_memory_top(void)
{
    uint32 top;

    FUNCTION_MARKER(0x800169DC, "SLUS_005.94");
    top = r_u32(0x800ADAA8);
    w_u32(0x800AE0C0, top);
    return top;
}

uint32 reset_controller_state(void)
{
    uint32 port;
    uint32 record_address = 0x800B2D40;
    uint32 history_address = 0x800B2D3C;
    uint32 index;

    FUNCTION_MARKER(0x80016E1C, "SLUS_005.94");
    for (port = 0; port < 2; ++port)
    {
        w_u16(record_address + 4, 0);
        w_u16(record_address + 2, 0);
        w_u16(record_address, 0);
        w_u16(record_address + 8, 0xFFFF);
        record_address += 16;
    }
    w_u32(0x800AE0D0, 0);
    w_u32(0x800ADAB0, 0);
    for (index = 0; index < 6; ++index)
    {
        w_u32(history_address, 0);
        history_address -= 4;
    }
    return history_address;
}

uint32 reset_message_and_controller_state(void)
{
    FUNCTION_MARKER(0x80014D9C, "SLUS_005.94");
    reset_message_queues();
    return reset_controller_state();
}

void set_task_hangup_callback(uint32 callback_address)
{
    FUNCTION_MARKER(0x8008BD3C, "SLUS_005.94");
    w_u32(0x800A6498, callback_address);
}

uint32 initialize_actor_system(void)
{
    uint32 list_address;

    FUNCTION_MARKER(0x80014DEC, "SLUS_005.94");
    initialize_actor_lists();
    restore_resident_memory_top();
    clear_resource_loaders();
    clear_cached_resource_keys();
    reset_message_and_controller_state();
    list_address = initialize_actor(0, 0x800AF378, 0);
    actor_set_named(0x800AF378, 0x80014C30, 0, 0x800ADA58);
    w_u32(0x800AE0A0, 0);
    w_u32(0x800ADA50, 0);
    set_task_hangup_callback(0x80014C00);
    return list_address;
}

uint32 restore_graphics_channel_packets(uint32 channel_address, uint32 frame)
{
    uint32 first;
    uint32 second;
    uint32 third;
    uint32 fourth;
    uint32 offset;
    uint32 source_address;
    uint32 destination_address;

    FUNCTION_MARKER(0x800181D0, "SLUS_005.94");
    first = r_u32(channel_address + 0x64);
    second = r_u32(channel_address + 0x68);
    w_u32(channel_address + 0x5C, first);
    w_u32(channel_address + 0x60, second);
    source_address = channel_address + (frame << 6) + 0x16C;
    destination_address = channel_address + (frame << 6) + 0x6C;
    for (offset = 0; offset < 64; offset += 16)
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
    return first;
}

uint32 prepare_ui_frame(void)
{
    uint32 frame;
    uint32 previous_cursor;
    uint32 previous_base;
    uint32 cursor;
    uint32 head;

    FUNCTION_MARKER(0x8003AD74, "SLUS_005.94");
    cursor = r_u32(0x800A0A24);
    head = r_u32(0x800A0A2C);
    if (head < cursor)
    {
        (void)preserve_result(1);
        abort();
    }
    frame = r_u32(0x800AE0A0);
    previous_cursor = r_u32(0x800A0A24);
    cursor = r_u32(0x800A0A30 + (frame << 2));
    previous_base = r_u32(0x800A0A30 + ((1 - frame) << 2));
    w_u32(0x800A0A24, cursor);
    w_u32(0x800A0A2C, cursor + 8192);
    head = r_u32(0x800B4358 + (frame << 2));
    w_u32(0x800ADE0C, previous_cursor - previous_base);
    w_u32(0x800A0A28, head);
    return reset_ui_text();
}

uint32 prepare_graphics_ordering_tables(uint32 frame)
{
    uint32 channel_address = 0x800B3F80;
    uint32 first_table_pointer = channel_address + (frame << 2);
    uint32 channel;
    uint32 ordering_address;
    uint32 entries;
    uint32 count;
    uint32 bytes;
    uint32 tail_address;
    uint32 packet_address;
    uint32 ending_address;
    uint32 slot_address;
    uint32 tag;
    uint32 head;
    uint32 result;
    sint32 slot;

    FUNCTION_MARKER(0x80018540, "SLUS_005.94");
    for (channel = 0; channel < 3; ++channel)
    {
        ordering_address = r_u32(channel_address + (frame << 2));
        entries = 1U << ((uint32)r_s16(channel_address + 8) & 31);
        tail_address = ordering_address + (entries << 2);
        count = entries + 1;
        bytes = 0;
        if ((sint32)count > 0)
        {
            if (count > PSX_DRAM_SIZE / sizeof(uint32))
                abort();
            bytes = count * sizeof(uint32);
        }
        ClearOTagR((uint32 *)psx_addr(ordering_address, bytes), (sint32)count);
        if (r_s16(channel_address + 14) > 0)
        {
            restore_graphics_channel_packets(channel_address, frame);
            count = r_u16(channel_address + 14);
            w_u16(channel_address + 14, count - 1);
        }
        packet_address = channel_address + (frame << 6) + 0x6C;
        tag = r_u32(packet_address);
        w_u32(packet_address, (tag & 0xFF000000) | (tail_address & 0xFFFFFF));
        tag = r_u32(ordering_address);
        ending_address = channel_address + (frame << 6) + 0xEC;
        w_u32(ordering_address, (tag & 0xFF000000) | (ending_address & 0xFFFFFF));
        slot = r_s16(channel_address + 10);
        if (slot >= 0)
        {
            /* Every channel inserts through the first channel's selected table */
            slot_address = r_u32(first_table_pointer) + ((uint32)slot << 2);
            tag = r_u32(ending_address);
            head = r_u32(slot_address);
            w_u32(ending_address, (tag & 0xFF000000) | (head & 0xFFFFFF));
            tag = r_u32(slot_address);
            result = (tag & 0xFF000000) | (packet_address & 0xFFFFFF);
            w_u32(slot_address, result);
        }
        else
        {
            result = r_u32(ending_address) | 0xFFFFFF;
            w_u32(ending_address, result);
        }
        channel_address += 0x1EC;
    }
    return result;
}
