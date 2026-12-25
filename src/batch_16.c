#include "batch.h"

uint32 sub_8003C424(uint32 cursor_address, uint32 style)
{
    sint32 count;
    sint32 rows;
    sint32 phase;
    uint32 color;
    uint32 first_packet;
    uint32 packet_address;
    uint32 clut;
    uint32 texture;
    uint32 width;
    uint32 tag;
    uint32 head;
    uint32 ordering_address;
    uint32 row;
    uint32 y;
    uint32 value;
    uint32 word0;
    uint32 word1;
    uint32 word2;
    uint32 word3;
    uint32 result;

    FUNCTION_MARKER(0x8003C424, "SLUS_005.94");
    count = r_s32(0x800ADC38);
    color = r_u32(0x800A0B0C + (style << 2));
    rows = count < 6 ? count : 5;
    first_packet = r_u32(cursor_address);
    w_u32(cursor_address, first_packet + 20);
    clut = r_u16(0x800ADC20);
    w_u16(first_packet + 8, 4);
    w_u16(first_packet + 10, ((uint32)rows << 1) - 12);
    w_u16(first_packet + 14, clut);
    texture = r_u8(0x800A0A88);
    w_u8(first_packet + 12, texture);
    count = r_s32(0x800ADC38);
    texture = r_u8(0x800A0A89);
    w_u8(first_packet + 13, texture + count % 16);
    width = r_u32(0x800ADC3C);
    w_u8(first_packet + 3, 4);
    tag = r_u32(first_packet);
    w_u16(first_packet + 18, 1);
    w_u32(first_packet + 4, color);
    w_u8(first_packet + 7, 0x66);
    w_u16(first_packet + 16, width);
    ordering_address = r_u32(cursor_address + 4);
    head = r_u32(ordering_address);
    w_u32(first_packet, (tag & 0xFF000000) | (head & 0x00FFFFFF));
    ordering_address = r_u32(cursor_address + 4);
    head = r_u32(ordering_address);
    w_u32(ordering_address, (head & 0xFF000000) | (first_packet & 0x00FFFFFF));
    for (row = 1; (sint32)row <= rows; ++row)
    {
        packet_address = r_u32(cursor_address);
        w_u32(cursor_address, packet_address + 20);
        word0 = r_u32(first_packet);
        word1 = r_u32(first_packet + 4);
        word2 = r_u32(first_packet + 8);
        word3 = r_u32(first_packet + 12);
        w_u32(packet_address, word0);
        w_u32(packet_address + 4, word1);
        w_u32(packet_address + 8, word2);
        w_u32(packet_address + 12, word3);
        value = r_u32(first_packet + 16);
        w_u32(packet_address + 16, value);
        y = r_u16(first_packet + 10);
        value = r_u32(0x800ADC38);
        w_u16(packet_address + 16, 24);
        value = value - row + 16;
        w_u16(packet_address + 10, y - (row << 1));
        phase = (sint32)value % 16;
        texture = r_u8(0x800A0A89);
        w_u8(packet_address + 13, texture + phase);
        ordering_address = r_u32(cursor_address + 4);
        tag = r_u32(packet_address);
        head = r_u32(ordering_address);
        w_u32(packet_address, (tag & 0xFF000000) | (head & 0x00FFFFFF));
        ordering_address = r_u32(cursor_address + 4);
        head = r_u32(ordering_address);
        w_u32(ordering_address, (head & 0xFF000000) | (packet_address & 0x00FFFFFF));
    }
    result = r_u32(0x800ADC3C) + 1;
    w_u32(0x800ADC3C, result);
    if ((sint32)result < 25)
        return 1;
    result = r_u32(0x800ADC38);
    w_u32(0x800ADC3C, 0);
    ++result;
    w_u32(0x800ADC38, result);
    return result;
}

uint32 sub_8003C9C4(uint32 cursor_address, uint32 parameter, uint32 style)
{
    uint32 product;
    sint32 number;
    sint32 digit;
    uint32 column;
    uint32 row;
    uint32 bits;
    uint32 color;
    uint32 pixel_address;
    uint32 packet_address;
    uint32 template_address;
    uint32 value;
    uint32 tag;
    uint32 head;
    uint32 ordering_address;
    uint32 x;
    uint32 clut;
    PSX_RECT *rectangle;
    uint32 *pixels;
    size_t bytes;

    FUNCTION_MARKER(0x8003C9C4, "SLUS_005.94");
    if (parameter == 255)
        parameter = 256;
    product = parameter * 9999;
    number = (sint32)product / 256;
    for (column = 0; column < 4; ++column)
    {
        digit = number % 10;
        number /= 10;
        bits = r_u8(0x800A0D64 + (uint32)digit);
        pixel_address = 0x800A0A8E + (column << 5);
        for (row = 0; row < 7; ++row)
        {
            if (bits & 1)
                color = r_u16(0x800ADC28 + (style << 1));
            else
                color = r_u16(0x800ADC30 + (style << 1));
            w_u16(pixel_address, color);
            pixel_address += 2;
            bits >>= 1;
        }
    }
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
    for (row = 0; row < 3; ++row)
    {
        template_address = 0x800A0B1C + (row << 2);
        packet_address = r_u32(cursor_address);
        w_u32(cursor_address, packet_address + 16);
        value = r_u8(template_address);
        w_u16(packet_address + 8, value - 34);
        value = r_u8(template_address + 1);
        w_u16(packet_address + 10, value - 26);
        color = r_u32(0x800A0B0C + (style << 2));
        w_u32(packet_address + 4, color);
        value = r_u8(template_address + 2);
        w_u16(packet_address + 12, value);
        value = r_u8(template_address + 3);
        w_u8(packet_address + 3, 3);
        w_u8(packet_address + 7, 0x62);
        w_u16(packet_address + 14, value);
        ordering_address = r_u32(cursor_address + 4);
        tag = r_u32(packet_address);
        head = r_u32(ordering_address);
        w_u32(packet_address, (tag & 0xFF000000) | (head & 0x00FFFFFF));
        ordering_address = r_u32(cursor_address + 4);
        head = r_u32(ordering_address);
        w_u32(ordering_address, (head & 0xFF000000) | (packet_address & 0x00FFFFFF));
    }
    x = 0xFFFFFFE7;
    for (column = 0; column < 4; ++column)
    {
        packet_address = r_u32(cursor_address);
        w_u32(cursor_address, packet_address + 20);
        sub_8003C0BC(packet_address, x, 6, 0x800A0A84, 0x80808080);
        clut = r_u16(0x800ADC20 + ((3 - column) << 1));
        w_u16(packet_address + 14, clut);
        ordering_address = r_u32(cursor_address + 4);
        tag = r_u32(packet_address);
        head = r_u32(ordering_address);
        w_u32(packet_address, (tag & 0xFF000000) | (head & 0x00FFFFFF));
        ordering_address = r_u32(cursor_address + 4);
        head = r_u32(ordering_address);
        w_u32(ordering_address, (head & 0xFF000000) | (packet_address & 0x00FFFFFF));
        x += 12;
        if (column == 1)
            x += 5;
    }
    return sub_8003C424(cursor_address, style);
}
