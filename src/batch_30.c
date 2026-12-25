#include "batch.h"

uint32 sub_8007B998(uint32 color)
{
    PSX_RECT rectangle;
    uint32 first_word;
    uint32 second_word;
    uint32 *pixels;
    size_t bytes;
    size_t transfer_bytes;
    uint32 row;
    uint32 index;
    uint32 value;
    uint32 high_bit;
    uint32 result;

    FUNCTION_MARKER(0x8007B998, "SLUS_005.94");
    (void)r_masked_u32(0x800A1E7C, 15);
    first_word = r_masked_u32(0x800A1E7C, 15);
    (void)r_masked_u32(0x800A1E80, 15);
    second_word = r_masked_u32(0x800A1E80, 15);
    xport_store_le32((uint8 *)&rectangle, first_word);
    xport_store_le32((uint8 *)&rectangle + 4, second_word);
    bytes = 1024;
    if (rectangle.w >= 0 && rectangle.h >= 0)
    {
        transfer_bytes = (size_t)rectangle.w * rectangle.h * 2;
        if (bytes < transfer_bytes)
            bytes = transfer_bytes;
    }
    pixels = (uint32 *)psx_addr(0x800B5F98, bytes);
    if (!pixels)
        abort();
    for (row = 0; row < 15; ++row)
    {
        DrawSync(0);
        StoreImage(&rectangle, pixels);
        DrawSync(0);
        for (index = 0; index < 512; ++index)
        {
            value = r_u16(0x800B5F98 + index * 2);
            high_bit = value & 0x8000;
            value = value & 0x7FFF ? color | high_bit : high_bit;
            w_u16(0x800B5F98 + index * 2, value);
        }
        LoadImagePSX(&rectangle, pixels);
        result = (uint16)rectangle.y + 2;
        rectangle.y = (sint16)result;
    }
    return result;
}

uint32 sub_8007B8BC(void)
{
    PSX_RECT destination;
    PSX_RECT source;
    uint32 first_word;
    uint32 second_word;
    uint32 *pixels;
    size_t bytes;
    size_t transfer_bytes;
    uint32 row;
    uint32 result;
    uint32 destination_y;

    FUNCTION_MARKER(0x8007B8BC, "SLUS_005.94");
    (void)r_masked_u32(0x800A1E7C, 15);
    first_word = r_masked_u32(0x800A1E7C, 15);
    (void)r_masked_u32(0x800A1E80, 15);
    second_word = r_masked_u32(0x800A1E80, 15);
    xport_store_le32((uint8 *)&destination, first_word);
    xport_store_le32((uint8 *)&destination + 4, second_word);
    (void)r_masked_u32(0x800A1E84, 15);
    first_word = r_masked_u32(0x800A1E84, 15);
    (void)r_masked_u32(0x800A1E88, 15);
    second_word = r_masked_u32(0x800A1E88, 15);
    xport_store_le32((uint8 *)&source, first_word);
    xport_store_le32((uint8 *)&source + 4, second_word);
    bytes = 1024;
    if (source.w >= 0 && source.h >= 0)
    {
        transfer_bytes = (size_t)source.w * source.h * 2;
        if (bytes < transfer_bytes)
            bytes = transfer_bytes;
    }
    if (destination.w >= 0 && destination.h >= 0)
    {
        transfer_bytes = (size_t)destination.w * destination.h * 2;
        if (bytes < transfer_bytes)
            bytes = transfer_bytes;
    }
    pixels = (uint32 *)psx_addr(0x800B5F98, bytes);
    if (!pixels)
        abort();
    for (row = 0; row < 15; ++row)
    {
        DrawSync(0);
        StoreImage(&source, pixels);
        DrawSync(0);
        LoadImagePSX(&destination, pixels);
        result = (uint16)source.y + 2;
        destination_y = (uint16)destination.y + 2;
        source.y = (sint16)result;
        destination.y = (sint16)destination_y;
    }
    return result;
}

uint32 sub_8007BA7C(void)
{
    uint32 flags;
    uint32 color;
    uint32 callback_address;

    FUNCTION_MARKER(0x8007BA7C, "SLUS_005.94");
    flags = r_u32(0x800A1E78) | 1;
    w_u32(0x800A1E78, flags);
    color = 0x7FFF;
    if (flags & 2)
    {
        callback_address = r_u32(0x800C0724);
        color = psx_dispatch_guest_call(callback_address, 1, 0x7FFF, 0, 0);
    }
    return sub_8007B998(color & 0xFFFF);
}

uint32 sub_8007BAD4(void)
{
    uint32 flags;
    uint32 callback_address;

    FUNCTION_MARKER(0x8007BAD4, "SLUS_005.94");
    flags = r_u32(0x800A1E78);
    w_u32(0x800A1E78, flags & 0xFFFFFFFE);
    if (flags & 2)
    {
        callback_address = r_u32(0x800C0720);
        return psx_dispatch_guest_call(callback_address, 0, 0, 0, 0);
    }
    return sub_8007B8BC();
}
