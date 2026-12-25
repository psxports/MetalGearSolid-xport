#include "batch.h"

uint32 sub_8003B528(uint32 actor_address, uint32 ordering_address, uint32 options)
{
    uint32 result;
    uint32 player;
    uint32 world;
    uint32 scale;
    uint32 words[3];
    uint32 product;
    uint32 cursor;
    uint32 packet;
    uint32 anchor;
    uint32 middle_head;
    uint32 tag;
    uint32 head;
    uint32 flags;
    uint32 state;
    uint32 entities;
    uint32 entity;
    uint32 noise_x;
    uint32 noise_y;
    uint32 random;
    uint32 near;
    uint32 color;
    uint32 edge;
    uint32 limit;
    uint32 pass;
    uint32 active;
    uint32 mask;
    uint32 row_offset;
    uint32 previous;
    uint32 header;
    uint32 row;
    uint32 vertices;
    uint32 pointers;
    uint32 line;
    uint32 line_flags;
    uint32 height_flags;
    uint32 destination;
    uint32 first_x;
    uint32 first_y;
    uint8 sector[6];
    sint32 center_x;
    sint32 center_z;
    sint32 coordinate;
    sint32 dx;
    sint32 dz;
    sint32 height;
    sint32 difference;
    sint32 half_width;
    sint32 half_height;
    sint32 x0;
    sint32 x1;
    sint32 y0;
    sint32 y1;
    sint32 bound;
    sint32 span;
    uint32 count;
    uint32 index;

    FUNCTION_MARKER(0x8003B528, "SLUS_005.94");
    result = r_u32(0x800ADB44);
    if ((sint32)result < 0)
        return result;
    player = r_u32(0x800B7E50);
    (void)r_u32(player);
    words[0] = r_u32(player);
    (void)r_u32(player + 4);
    words[1] = r_u32(player + 4);
    w_u32(0x1F800000, words[0]);
    w_u32(0x1F800000, words[0]);
    w_u32(0x1F800004, words[1]);
    w_u32(0x1F800004, words[1]);
    result = r_u16(player + 0x34);
    w_u16(0x1F800002, result);
    world = r_u32(player + 0x2C);
    scale = r_u32(0x800ADC00);
    if (!world)
        return result;
    coordinate = r_s16(0x1F800000);
    product = (uint32)coordinate * scale;
    center_x = (sint32)product / 4096;
    coordinate = r_s16(0x1F800004);
    product = (uint32)coordinate * scale;
    center_z = (sint32)product / 4096;
    coordinate = r_s32(0x800ADA50);
    if (coordinate % 8 >= 2)
    {
        cursor = r_u32(actor_address + 0x20);
        anchor = r_u32(cursor);
        w_u32(cursor, anchor + 12);
        w_u8(anchor + 3, 2);
        tag = r_u32(anchor);
        w_u32(anchor + 4, 0xC8C8C8);
        w_u8(anchor + 7, 0x68);
        w_u16(anchor + 8, 0);
        w_u16(anchor + 10, 0);
        head = r_u32(ordering_address);
        w_u32(anchor, (tag & 0xFF000000) | (head & 0xFFFFFF));
        head = r_u32(ordering_address);
        state = r_u32(0x800AE1D0);
        w_u32(ordering_address, (head & 0xFF000000) | (anchor & 0xFFFFFF));
        if (state & 1)
        {
            xport_store_le16(sector, r_u16(player + 10));
            coordinate = r_s16(player + 8);
            product = (uint32)rcos(coordinate) * 6144;
            xport_store_le16(sector + 2, (sint32)product / 4096);
            xport_store_le16(sector + 4, 600);
            (void)sub_8003B284(actor_address, ordering_address, xport_host_ref(sector), 0, 0, 0x48A000, 0, scale);
        }
        count = r_u32(0x800AE134) - 1;
        entities = 0x800B7E54;
        while ((sint32)count > 0)
        {
            entity = r_u32(entities);
            coordinate = r_s16(entity);
            product = (uint32)coordinate * scale;
            entities += 4;
            flags = r_u16(entity + 0x3A);
            dx = (sint32)product / 4096;
            coordinate = r_s16(entity + 4);
            product = (uint32)coordinate * scale;
            dx -= center_x;
            dz = (sint32)product / 4096 - center_z;
            if (!(flags & 1))
                goto next_entity;
            if (!(flags & 8))
            {
                row = r_u32(entity + 0x2C);
                state = r_u32(0x800AE18C);
                if (!(r_u32(row) & state))
                    goto next_entity;
            }
            cursor = r_u32(actor_address + 0x20);
            packet = r_u32(cursor);
            w_u32(cursor, packet + 12);
            w_u16(packet + 8, dx);
            w_u16(packet + 10, dz);
            if (flags & 0x10)
            {
                noise_x = (uint32)dx - 2;
                noise_y = (uint32)dz - 2;
                w_u8(packet + 3, 2);
                w_u32(packet + 4, 0x80FF00);
                tag = r_u32(packet);
                w_u8(packet + 7, 0x68);
                head = r_u32(anchor);
                w_u32(packet, (tag & 0xFF000000) | (head & 0xFFFFFF));
                head = r_u32(anchor);
                w_u32(anchor, (head & 0xFF000000) | (packet & 0xFFFFFF));
                for (index = 0; index < 16; ++index)
                {
                    cursor = r_u32(actor_address + 0x20);
                    packet = r_u32(cursor);
                    w_u32(cursor, packet + 12);
                    random = sub_8009114C();
                    w_u16(packet + 8, noise_x + random % 4);
                    random = sub_8009114C();
                    w_u8(packet + 3, 2);
                    w_u32(packet + 4, 0x64C800);
                    tag = r_u32(packet);
                    w_u16(packet + 10, noise_y + random % 4);
                    w_u8(packet + 7, 0x68);
                    head = r_u32(anchor);
                    w_u32(packet, (tag & 0xFF000000) | (head & 0xFFFFFF));
                    head = r_u32(anchor);
                    w_u32(anchor, (head & 0xFF000000) | (packet & 0xFFFFFF));
                }
                goto next_entity;
            }
            height = r_s16(entity + 2);
            difference = height - r_s16(0x1F800002);
            if (flags & 0x40)
            {
                near = (uint16)difference < 6000;
                flags |= 4;
            }
            else if (flags & 0x20)
                near = (uint32)(difference + 2749) < 4749;
            else
                near = (uint16)(difference + 2000) < 4000;
            w_u8(packet + 3, 2);
            tag = r_u32(packet);
            w_u32(packet + 4, near ? 0x64FF : 200);
            w_u8(packet + 7, 0x68);
            destination = near ? ordering_address : anchor;
            head = r_u32(destination);
            w_u32(packet, (tag & 0xFF000000) | (head & 0xFFFFFF));
            head = r_u32(destination);
            w_u32(destination, (head & 0xFF000000) | (packet & 0xFFFFFF));
            if (near && (flags & 4))
            {
                index = (flags >> 12) * 8;
                color = r_u32(0x800A0A48 + index);
                edge = r_u32(0x800A0A4C + index);
                (void)sub_8003B284(actor_address, ordering_address, xport_guest_ref(entity + 0x3C), dx, dz, color, edge, scale);
            }
next_entity:
            --count;
        }
        cursor = r_u32(actor_address + 0x20);
        packet = r_u32(cursor);
        w_u32(cursor, packet + 8);
        w_u32(packet + 4, 0xE100043F);
        w_u8(packet + 3, 1);
        tag = r_u32(packet);
        head = r_u32(ordering_address);
        w_u32(packet, (tag & 0xFF000000) | (head & 0xFFFFFF));
        head = r_u32(ordering_address);
        w_u32(ordering_address, (head & 0xFF000000) | (packet & 0xFFFFFF));
    }
    cursor = r_u32(actor_address + 0x20);
    middle_head = r_u32(cursor);
    w_u32(cursor, middle_head + 4);
    w_u32(middle_head, 0);
    head = r_u32(ordering_address);
    w_u32(middle_head, head & 0xFFFFFF);
    head = r_u32(ordering_address);
    product = r_u32(0x800ADC04);
    w_u32(ordering_address, (head & 0xFF000000) | (middle_head & 0xFFFFFF));
    x0 = r_s16(0x1F800000);
    height = r_s16(0x1F800002);
    half_width = (sint32)product / 2;
    w_u32(0x1F800008, (uint32)x0 - half_width);
    product = r_u32(0x800ADC08);
    w_u32(0x1F80000C, (uint32)x0 + half_width);
    y0 = r_s16(0x1F800004);
    half_height = (sint32)product / 2;
    w_u32(0x1F800010, (uint32)y0 - half_height);
    w_u32(0x1F800014, (uint32)y0 + half_height);
    w_u32(0x1F800018, height + 1000);
    w_u32(0x1F80001C, height - 800);
    cursor = r_u32(actor_address + 0x20);
    packet = r_u32(cursor);
    limit = r_u32(cursor + 8) - 1024;
    w_u32(0x800BFD04, 0 - (uint32)center_x);
    w_u32(0x800BFD08, 0 - (uint32)center_z);
    words[0] = r_u32(0x800BFCF0);
    words[1] = r_u32(0x800BFCF4);
    xport_gte_write_control(0, words[0]);
    xport_gte_write_control(1, words[1]);
    words[0] = r_u32(0x800BFCF8);
    words[1] = r_u32(0x800BFCFC);
    words[2] = r_u32(0x800BFD00);
    xport_gte_write_control(2, words[0]);
    xport_gte_write_control(3, words[1]);
    xport_gte_write_control(4, words[2]);
    words[0] = r_u32(0x800BFD04);
    words[1] = r_u32(0x800BFD08);
    xport_gte_write_control(5, words[0]);
    words[2] = r_u32(0x800BFD0C);
    xport_gte_write_control(6, words[1]);
    xport_gte_write_control(7, words[2]);
    for (pass = 0; pass < 2; ++pass)
    {
        header = r_u32(world + 8);
        header = r_u32(header);
        active = r_u32(0x800AE128);
        coordinate = r_s16(header + 10);
        mask = 1u << ((uint32)coordinate & 31);
        row_offset = (uint32)coordinate * 24;
        previous = 0;
        for (;;)
        {
            if (!pass)
            {
                mask = (uint32)((sint32)mask >> 1);
                row_offset -= 24;
                if (!mask)
                    break;
                if (!(active & mask))
                    continue;
                header = r_u32(world + 8);
                header = r_u32(header);
                row = r_u32(header + 16) + row_offset;
                line_flags = r_u32(row + 20);
                coordinate = r_s16(row + 2);
                vertices = r_u32(row + 8);
                height_flags = line_flags + coordinate;
            }
            else
            {
                previous = next_collision_object(previous);
                if (!previous)
                    break;
                pointers = r_u32(previous + 32);
                line_flags = r_u32(previous + 36);
                span = r_s16(previous + 18);
                coordinate = r_s16(previous + 10);
                height_flags = line_flags + span;
            }
            count = coordinate;
            while ((sint32)count > 0)
            {
                if (!pass)
                {
                    line = vertices;
                    vertices += 16;
                }
                else
                {
                    line = r_u32(pointers);
                    pointers += 4;
                }
                if (r_u8(line_flags) & 0x80)
                    goto next_line;
                words[0] = r_u32(line);
                w_u32(0x1F800020, words[0]);
                x0 = r_s16(0x1F800020);
                bound = r_s32(0x1F80000C);
                words[0] = r_u32(line + 8);
                w_u32(0x1F800024, words[0]);
                if (bound < x0)
                    goto next_line;
                x1 = r_s16(0x1F800024);
                bound = r_s32(0x1F800008);
                if (x1 < bound)
                    goto next_line;
                y0 = r_s16(0x1F800022);
                y1 = r_s16(0x1F800026);
                if (y1 < y0)
                {
                    if (r_s32(0x1F800014) < y1)
                        goto next_line;
                    bound = r_s32(0x1F800010);
                    if (y0 < bound)
                        goto next_line;
                }
                else
                {
                    if (r_s32(0x1F800014) < y0)
                        goto next_line;
                    bound = r_s32(0x1F800010);
                    if (y1 < bound)
                        goto next_line;
                }
                xport_gte_write_data(0, r_u32(0x1F800020));
                xport_gte_mvmva(0x480012);
                height = r_s16(line + 4);
                bound = r_s32(0x1F800018);
                near = 0;
                if (bound >= height)
                {
                    span = r_s16(line + 6);
                    coordinate = r_s32(0x1F80001C);
                    near = height + span >= coordinate;
                }
                if (!near)
                {
                    height = r_s16(line + 12);
                    if (bound >= height)
                    {
                        span = r_s16(line + 14);
                        coordinate = r_s32(0x1F80001C);
                        near = height + span >= coordinate;
                    }
                }
                if (near)
                {
                    color = r_u8(height_flags) & 0x80 ? 0x404020B4 : 0x4048A000;
                    destination = middle_head;
                }
                else
                {
                    color = 0x40004000;
                    destination = ordering_address;
                }
                first_x = xport_gte_read_data(9);
                first_y = xport_gte_read_data(10);
                w_u16(packet + 8, first_x);
                w_u16(packet + 10, first_y);
                xport_gte_write_data(0, r_u32(0x1F800024));
                xport_gte_mvmva(0x480012);
                w_u32(packet + 4, color);
                head = r_u32(destination);
                w_u32(packet, head | 0x03000000);
                w_u32(destination, packet & 0xFFFFFF);
                first_x = xport_gte_read_data(9);
                first_y = xport_gte_read_data(10);
                w_u16(packet + 12, first_x);
                w_u16(packet + 14, first_y);
                packet += 16;
                if (limit < packet)
                    goto finish_lines;
next_line:
                --count;
                ++line_flags;
                ++height_flags;
            }
        }
    }
finish_lines:
    cursor = r_u32(actor_address + 0x20);
    w_u32(cursor, packet);
    cursor = r_u32(actor_address + 0x20);
    packet = r_u32(cursor);
    w_u32(cursor, packet + 16);
    w_u16(packet + 8, -34);
    w_u16(packet + 12, 69);
    w_u16(packet + 10, -26);
    w_u16(packet + 14, 52);
    w_u32(packet + 4, options ? 0xFFFF : 0x181800);
    w_u8(packet + 3, 3);
    tag = r_u32(packet);
    w_u8(packet + 7, 0x62);
    head = r_u32(ordering_address);
    w_u32(packet, (tag & 0xFF000000) | (head & 0xFFFFFF));
    head = r_u32(ordering_address);
    w_u32(ordering_address, (head & 0xFF000000) | (packet & 0xFFFFFF));
    cursor = r_u32(actor_address + 0x20);
    packet = r_u32(cursor);
    w_u32(cursor, packet + 8);
    w_u8(packet + 3, 1);
    tag = r_u32(packet);
    w_u32(packet + 4, 0xE100041F);
    head = r_u32(ordering_address);
    w_u32(packet, (tag & 0xFF000000) | (head & 0xFFFFFF));
    head = r_u32(ordering_address);
    result = (head & 0xFF000000) | (packet & 0xFFFFFF);
    w_u32(ordering_address, result);
    return result;
}
