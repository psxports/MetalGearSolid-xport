#include "batch.h"

uint32 sub_80041CC0(uint32 style)
{
    uint32 row;
    uint32 x;
    uint32 y;
    uint32 bytes;
    uint32 buffer_address;
    PSX_RECT *rectangle;
    XportMemoryRef font;

    FUNCTION_MARKER(0x80041CC0, "SLUS_005.94");
    row = r_u16(0x800ADD7E);
    w_u8(0x800C010B, 4);
    w_u8(0x800C010F, 100);
    w_u8(0x800C010C, 128);
    w_u8(0x800C010D, 128);
    w_u8(0x800C010E, 128);
    w_u16(0x800C0118, 200);
    w_u8(0x800C0114, 0);
    w_u16(0x800C011A, 80);
    w_u8(0x800C0115, row);
    x = r_u16(0x800ADD84 + (style << 2));
    w_u16(0x800C0110, x);
    y = r_u16(0x800ADD86 + (style << 2));
    w_u16(0x800C0116, 0x7FBC);
    w_u16(0x800C0112, y);
    rectangle = (PSX_RECT *)psx_addr(0x800ADD7C, sizeof(PSX_RECT));
    if (!rectangle)
        abort();
    ClearImage(rectangle, 0, 0, 0);
    font = xport_guest_ref(0x800C00D8);
    font_initialize(font, 0x800ADD7C, 960, 510);
    font_configure(font, -1, -1, 0, 6, 2, 0);
    bytes = font_buffer_size(font);
    buffer_address = allocate_heap2_block(bytes);
    if (!buffer_address)
        return 0;
    font_bind_buffer(font, buffer_address);
    font_set_palette(font, 0, 0x6739, 0);
    font_upload_palette(font);
    return 1;
}

uint32 sub_800408F4(uint32 actor_address)
{
    uint32 flags;
    uint32 count;
    uint32 index;
    uint32 list_address;
    uint32 offset;
    sint32 equipped;
    sint32 remembered;
    sint32 quantity;
    sint32 selected;

    FUNCTION_MARKER(0x800408F4, "SLUS_005.94");
    flags = r_u32(0x800ADB44);
    if (flags & 0x40000)
    {
        list_address = sub_8003F554(1);
        w_u32(actor_address + 0x1FC, list_address);
        if (!list_address)
            return 0;
        sub_8003F5DC(list_address + 32, 0xFFFFFFFF, 1);
    }
    else
    {
        count = 0;
        for (index = 0; index < 10; ++index)
        {
            quantity = r_s16(0x800B753A + (index << 1));
            if (quantity >= 0)
                ++count;
        }
        list_address = sub_8003F554(count + 1);
        w_u32(actor_address + 0x1FC, list_address);
        if (!list_address)
            return 0;
        equipped = r_s16(0x800B7534);
        if (equipped != -1)
            w_u32(0x800AE268, equipped);
        else
        {
            remembered = r_s32(0x800AE268);
            if (remembered < 0)
                w_u32(0x800AE268, 0);
        }
        offset = 32;
        for (index = 0; index < 10; ++index)
        {
            remembered = r_s32(0x800AE268);
            if (index == (uint32)remembered)
            {
                sub_8003F5DC(list_address + offset, 0xFFFFFFFF, 1);
                offset += 8;
            }
            quantity = r_s16(0x800B753A + (index << 1));
            if (quantity >= 0)
            {
                sub_8003F5DC(list_address + offset, index, quantity);
                offset += 8;
            }
        }
    }
    if (!sub_80041CC0(1))
    {
        sub_80022DD4(list_address, 2);
        return 0;
    }
    w_u32(0x800ADD60, 0);
    w_u32(0x800ADD5C, 0);
    w_u8(actor_address + 0x200, 2);
    sub_8003F978();
    sub_8003F25C(0x800BFFF8, 11, 2);
    list_address = r_u32(actor_address + 0x1FC);
    selected = r_s16(actor_address + 0x1F0);
    sub_8003F700(list_address, selected);
    play_ui_sound(0, 63, 21);
    return 1;
}

uint32 sub_8003E034(uint32 actor_address)
{
    uint32 flags;
    uint32 count;
    uint32 index;
    uint32 list_address;
    uint32 offset;
    sint32 equipped;
    sint32 remembered;
    sint32 quantity;
    sint32 special;
    sint32 selected;

    FUNCTION_MARKER(0x8003E034, "SLUS_005.94");
    flags = r_u32(0x800ADB44);
    if (flags & 0x40000)
    {
        list_address = sub_8003F554(1);
        w_u32(actor_address + 0x1E8, list_address);
        if (!list_address)
            return 0;
        sub_8003F5DC(list_address + 32, 0xFFFFFFFF, 1);
    }
    else
    {
        count = 0;
        for (index = 0; index < 24; ++index)
        {
            quantity = r_s16(0x800B7562 + (index << 1));
            if (quantity > 0)
                ++count;
        }
        list_address = sub_8003F554(count + 1);
        w_u32(actor_address + 0x1E8, list_address);
        if (!list_address)
            return 0;
        equipped = r_s16(0x800B7536);
        if (equipped != -1 && equipped != 17)
            w_u32(0x800AE250, equipped);
        else
        {
            remembered = r_s32(0x800AE250);
            if (remembered < 0)
                w_u32(0x800AE250, 0);
        }
        quantity = r_s16(0x800B7584);
        special = quantity < 1 ? -1 : 0;
        offset = 32;
        for (index = 0; index < 24; ++index)
        {
            remembered = r_s32(0x800AE250);
            if (index == (uint32)remembered)
            {
                sub_8003F5DC(list_address + offset, 0xFFFFFFFF, 1);
                offset += 8;
                if (!special)
                {
                    equipped = r_s16(0x800B7536);
                    if (equipped == -1)
                    {
                        quantity = r_s16(0x800B7584);
                        sub_8003F5DC(list_address + offset, 17, quantity);
                        offset += 8;
                    }
                    else
                        special = 1;
                }
            }
            quantity = r_s16(0x800B7562 + (index << 1));
            if (quantity > 0 && index != 17)
            {
                sub_8003F5DC(list_address + offset, index, quantity);
                offset += 8;
            }
            if (special > 0)
            {
                quantity = r_s16(0x800B7584);
                sub_8003F5DC(list_address + offset, 17, quantity);
                offset += 8;
                special = 0;
            }
        }
    }
    if (!sub_80041CC0(0))
    {
        sub_80022DD4(list_address, 2);
        return 0;
    }
    w_u32(0x800ADD00, 0);
    w_u32(0x800ADCFC, 0);
    w_u8(actor_address + 0x1EC, 2);
    sub_8003F978();
    sub_8003F25C(0x800BFD10, 21, 2);
    list_address = r_u32(actor_address + 0x1E8);
    selected = r_s16(actor_address + 0x1DC);
    sub_8003F700(list_address, selected);
    play_ui_sound(0, 63, 21);
    return 1;
}
