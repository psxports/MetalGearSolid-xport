#include "batch.h"

uint32 sub_8003F31C(uint32 descriptor_address)
{
    uint32 allocated;
    uint32 bit;
    uint32 index;
    uint32 slot_address;
    uint32 value;
    sint32 width;
    sint32 slot_index;
    uint32 upload;
    uint32 pixels_address;
    PSX_RECT *rectangle;
    uint32 *pixels;
    size_t bytes;
    uint32 result;

    FUNCTION_MARKER(0x8003F31C, "SLUS_005.94");
    if (!r_u32(descriptor_address + 12))
    {
        allocated = r_u32(0x800AE258);
        bit = 1;
        slot_address = 0x800BFEB8;
        for (index = 0; index < 9; ++index)
        {
            if (!(allocated & bit))
            {
                w_u32(slot_address + 4, descriptor_address);
                width = r_s16(descriptor_address + 16);
                w_u8(descriptor_address + 8, index);
                value = r_u32(0x800AE258);
                allocated = value | bit;
                value = r_u32(slot_address);
                w_u32(descriptor_address + 12, value);
                w_u32(0x800AE258, allocated);
                w_u16(slot_address + 12, width / 4);
                value = r_u16(descriptor_address + 18);
                w_u16(slot_address + 14, value);
                for (upload = 0; upload < 2; ++upload)
                {
                    pixels_address = r_u32(descriptor_address + upload * 4);
                    rectangle = (PSX_RECT *)psx_addr(slot_address + 8 + upload * 8, sizeof(PSX_RECT));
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
                    LoadImagePSX(rectangle, pixels);
                }
                break;
            }
            bit <<= 1;
            slot_address += 24;
        }
    }
    slot_index = r_s8(descriptor_address + 8);
    result = 1;
    if (slot_index >= 0)
    {
        value = r_u32(0x800AE25C);
        result = 1u << (slot_index & 31);
        w_u32(0x800AE25C, value | result);
    }
    return result;
}

uint32 sub_8003DC54(uint32 actor_address, uint32 ordering_address, uint32 x, uint32 y, uint32 entry_address)
{
    sint32 selection;
    sint32 status;
    sint32 quantity;
    sint32 maximum;
    uint32 descriptor_address;
    uint32 cursor_address;
    uint32 packet_address;
    uint32 color;
    uint32 tag;
    uint32 head;
    uint32 text_address;
    uint32 layout[4];
    uint32 next_y;
    uint32 active;

    FUNCTION_MARKER(0x8003DC54, "SLUS_005.94");
    selection = r_s16(entry_address);
    text_address = 0x800ADCF4;
    if (selection >= 0)
    {
        descriptor_address = find_ui_selection_0_record(selection);
        sub_8003F31C(descriptor_address);
        selection = r_s16(entry_address);
        if (sub_8003DA30(selection))
        {
            cursor_address = r_u32(actor_address + 0x20);
            sub_80045B84(cursor_address, x, y);
        }
        status = r_s16(0x800B75A2);
        selection = r_s16(entry_address);
        if (status == 1 && (selection == 13 || selection == 9))
        {
            cursor_address = r_u32(actor_address + 0x20);
            sub_80045BAC(cursor_address, x, y);
            selection = r_s16(entry_address);
        }
        if (r_u16(0x8009FCEE + ((uint32)selection << 1)) & 0x2000)
        {
            quantity = r_s16(entry_address + 2);
            maximum = r_s16(0x800B7578 + ((uint32)selection << 1));
            sub_80045570(actor_address, x, y + 11, quantity, maximum);
        }
        else if (selection == 17)
        {
            layout[0] = x;
            layout[1] = y + 14;
            layout[2] = 0;
            layout[3] = 0x64808080;
            cursor_address = r_u32(actor_address + 0x20);
            draw_ui_glyphs(cursor_address, xport_host_ref(layout), xport_guest_ref(0x800ADCF0));
            next_y = layout[1] - 2;
            quantity = r_s16(0x800B7584);
            layout[1] = next_y;
            cursor_address = r_u32(actor_address + 0x20);
            sub_80044F24(cursor_address, xport_host_ref(layout), quantity);
        }
        else if (selection == 18)
        {
            quantity = r_s16(0x800B7586);
            sub_80045528(actor_address, ordering_address, x + 10, y + 10, quantity, 0);
        }
        if (r_u32(descriptor_address + 12))
        {
            cursor_address = r_u32(actor_address + 0x20);
            packet_address = r_u32(cursor_address);
            w_u32(cursor_address, packet_address + 20);
            color = r_s16(entry_address + 4) ? 0x404040 : 0x808080;
            sub_8003F500(packet_address, descriptor_address, x, y);
            w_u8(packet_address + 3, 4);
            tag = r_u32(packet_address);
            w_u32(packet_address + 4, color);
            w_u8(packet_address + 7, 0x64);
            head = r_u32(ordering_address);
            w_u32(packet_address, (tag & 0xFF000000) | (head & 0xFFFFFF));
            head = r_u32(ordering_address);
            w_u32(ordering_address, (head & 0xFF000000) | (packet_address & 0xFFFFFF));
        }
        selection = r_s16(entry_address);
        text_address = r_u32(0x800A0BDC + ((uint32)selection << 3));
    }
    sub_800456A4(actor_address, ordering_address, x + 46, y + 22, text_address, 1);
    active = 0;
    if (!r_s16(entry_address + 4))
        active = r_s16(entry_address + 6) == 0;
    cursor_address = r_u32(actor_address + 0x20);
    return sub_80040000(cursor_address, x, y, active);
}

uint32 sub_80040524(uint32 actor_address, uint32 ordering_address, uint32 x, uint32 y, uint32 entry_address)
{
    sint32 initial_selection;
    sint32 selection;
    uint32 quantity;
    sint32 maximum;
    uint32 descriptor_address;
    uint32 label_address;
    uint32 text_address;
    uint32 cursor_address;
    uint32 packet_address;
    uint32 color;
    uint32 tag;
    uint32 head;
    sint32 count;
    sint32 value;
    sint32 equipped;
    sint32 tinted_count;
    uint32 active;

    FUNCTION_MARKER(0x80040524, "SLUS_005.94");
    initial_selection = r_s16(entry_address);
    x += 4;
    text_address = 0x800ADD54;
    if (initial_selection >= 0)
    {
        if (sub_80040388(initial_selection))
        {
            cursor_address = r_u32(actor_address + 0x20);
            sub_80045B84(cursor_address, x, y);
        }
        quantity = r_u16(entry_address + 2);
        if (quantity < 10000)
        {
            selection = r_s16(entry_address);
            maximum = r_s16(0x800B754E + ((uint32)selection << 1));
            sub_80045570(actor_address, x, y + 11, quantity, maximum);
        }
        label_address = 0x800A0CD4 + ((uint32)initial_selection << 3);
        descriptor_address = find_ui_selection_1_record(initial_selection);
        if (!r_s16(entry_address + 6))
            sub_8003F31C(descriptor_address);
        else if (r_s8(descriptor_address + 8) < 16)
            upload_ui_sprite_resource(descriptor_address, 1);
        if (r_u32(descriptor_address + 12))
        {
            cursor_address = r_u32(actor_address + 0x20);
            packet_address = r_u32(cursor_address);
            w_u32(cursor_address, packet_address + 20);
            color = r_s16(entry_address + 4) ? 0x404040 : 0x808080;
            w_u32(packet_address + 4, color);
            sub_8003F500(packet_address, descriptor_address, x, y);
            w_u8(packet_address + 3, 4);
            tag = r_u32(packet_address);
            w_u8(packet_address + 7, 0x64);
            head = r_u32(ordering_address);
            w_u32(packet_address, (tag & 0xFF000000) | (head & 0xFFFFFF));
            head = r_u32(ordering_address);
            w_u32(ordering_address, (head & 0xFF000000) | (packet_address & 0xFFFFFF));
        }
        if (r_s16(entry_address + 6))
        {
            count = r_s16(0x800AE1AC);
            if (count > 0)
            {
                equipped = r_s16(0x800B7534);
                value = r_s16(0x800AE16C);
                tinted_count = equipped == 1 ? 3 : 0;
                sub_800453EC(actor_address, ordering_address, x + 45, y + 20, value, count, tinted_count, tinted_count);
                goto draw_frame;
            }
        }
        text_address = r_u32(label_address);
    }
    sub_800456A4(actor_address, ordering_address, x + 46, y + 22, text_address, 1);
draw_frame:
    active = 0;
    if (!r_s16(entry_address + 4))
        active = r_s16(entry_address + 6) == 0;
    cursor_address = r_u32(actor_address + 0x20);
    return sub_80040000(cursor_address, x, y, active);
}
