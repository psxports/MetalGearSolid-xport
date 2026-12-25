#include "batch.h"

uint32 sub_8003F5EC(uint32 destination_address, uint32 source_address)
{
    uint32 value;
    uint32 quantity;

    FUNCTION_MARKER(0x8003F5EC, "SLUS_005.94");
    value = r_u16(source_address);
    w_u16(destination_address, value);
    quantity = r_u16(source_address + 2);
    w_u16(destination_address + 6, 1);
    w_u16(destination_address + 4, 0);
    w_u16(destination_address + 2, quantity);
    return 1;
}

uint32 sub_8004197C(void)
{
    uint32 flags;

    FUNCTION_MARKER(0x8004197C, "SLUS_005.94");
    flags = r_u32(0x800ADB44) & 0xFFFF7FFF;
    w_u32(0x800ADB44, flags);
    return flags;
}

uint32 sub_800420CC(void)
{
    uint32 flags;
    uint32 buffer_address;

    FUNCTION_MARKER(0x800420CC, "SLUS_005.94");
    flags = r_u8(0x800BFAFB);
    w_u8(0x800BFAFB, flags & 0xFD);
    sub_8004197C();
    buffer_address = read_record_word_28(0x800C00D8);
    return free_heap2_block(buffer_address);
}

uint32 sub_800407E8(uint32 actor_address)
{
    uint32 list_address;
    uint32 index;
    sint32 selection;
    uint32 selected_word;
    uint32 descriptor_address;

    FUNCTION_MARKER(0x800407E8, "SLUS_005.94");
    list_address = r_u32(actor_address + 0x1FC);
    w_u8(actor_address + 0x200, 0);
    index = r_u32(list_address + 4);
    sub_8003F5EC(actor_address + 0x1F0, list_address + (index << 3) + 32);
    selection = r_s16(actor_address + 0x1F0);
    if (selection >= 0 && !sub_80040388(selection))
    {
        selected_word = r_u16(actor_address + 0x1F0);
        w_u16(0x800AE158, 1);
        w_u16(0x800B7534, selected_word);
        if (!(selected_word & 0x8000))
        {
            selection = r_s16(actor_address + 0x1F0);
            descriptor_address = find_ui_selection_1_record(selection);
            upload_ui_sprite_resource(descriptor_address, 1);
        }
        selected_word = r_u16(0x800B7534);
        w_u8(actor_address + 0x201, selected_word);
    }
    else
    {
        if (selection != -1)
        {
            w_u32(0x800AE268, selection);
            w_u8(actor_address + 0x201, selection);
        }
        w_u16(0x800B7534, 0xFFFF);
        w_u16(actor_address + 0x1F0, 0xFFFF);
        w_u16(0x800AE158, 1);
    }
    list_address = r_u32(actor_address + 0x1FC);
    w_u16(actor_address + 0x202, 10);
    sub_80022DD4(list_address, 10);
    sub_800420CC();
    return play_ui_sound(0, 63, 0x14);
}

uint32 sub_80040AB0(uint32 actor_address, uint32 context_address)
{
    uint32 mode;
    uint32 countdown;
    uint32 phase;
    uint32 result;
    uint32 changed;
    sint32 equipped;
    sint32 selection;
    uint32 descriptor_address;
    uint32 quantity;
    uint32 list_address;
    uint32 index;
    uint32 record_address;
    uint32 ready;
    uint32 timer;
    uint32 flags;

    FUNCTION_MARKER(0x80040AB0, "SLUS_005.94");
    mode = r_u8(actor_address + 0x200);
    if (mode == 0)
    {
        countdown = r_u16(actor_address + 0x202);
        if (countdown)
        {
            w_u16(actor_address + 0x202, countdown - 1);
            phase = countdown & 3;
            if (phase < 2)
                return 1;
            sub_8003FE64(actor_address, context_address, actor_address + 0x1F0);
            if (phase != 3)
                return 3;
            equipped = r_s16(0x800B7534);
            selection = r_s16(actor_address + 0x1F0);
            if (equipped == selection)
                return equipped;
            result = sub_80040388(selection);
            if (!result)
                return result;
            result = r_u32(0x800ADAB8);
            if (result)
                return result;
            return play_ui_sound(0, 63, 0x36);
        }
        changed = 0;
        equipped = r_s16(0x800B7534);
        if (sub_80040388(equipped))
        {
            equipped = r_s16(0x800B7534);
            w_u16(0x800AE158, 1);
            w_u16(0x800B7534, 0xFFFF);
            w_u16(actor_address + 0x202, 19);
            w_u32(0x800AE268, equipped);
            return 19;
        }
        equipped = r_s16(0x800B7534);
        selection = r_s16(actor_address + 0x1F0);
        result = 1;
        if (equipped != selection)
        {
            (void)r_s16(actor_address + 0x1F0);
            w_u16(0x800AE158, 1);
            result = preserve_result(result);
            changed = 1;
            selection = r_s16(actor_address + 0x1F0);
            if (selection != -1)
                w_u32(0x800AE268, selection);
            result = r_u16(0x800B7534);
            w_u16(actor_address + 0x1F0, result);
        }
        equipped = r_s16(0x800B7534);
        if (equipped < 0)
            return result;
        if (changed)
        {
            descriptor_address = find_ui_selection_1_record(equipped);
            upload_ui_sprite_resource(descriptor_address, 1);
            result = r_u16(0x800B7534);
            w_u8(actor_address + 0x201, result);
        }
        equipped = r_s16(0x800B7534);
        quantity = r_u16(0x800B753A + ((uint32)equipped << 1));
        w_u16(actor_address + 0x1F2, quantity);
        return sub_8003FE64(actor_address, context_address, actor_address + 0x1F0);
    }
    if (mode == 3)
    {
        if (sub_8003F9C0())
        {
            w_u8(actor_address + 0x2A, 0);
            flags = r_u32(0x800AE0A8);
            w_u32(0x800AE0A8, flags & 0xFFFFFFFB);
            return sub_800407E8(actor_address);
        }
        return sub_8003FC30(actor_address, context_address, actor_address + 0x1F0);
    }
    if (mode == 2)
    {
        if (sub_8003F990())
            w_u8(actor_address + 0x200, 1);
    }
    else if (mode != 1)
        return 3;
    list_address = r_u32(actor_address + 0x1FC);
    index = r_u32(list_address + 4);
    record_address = list_address + (index << 3) + 32;
    if (r_s16(record_address + 4) || r_s16(record_address) < 0)
    {
        w_u32(0x800ADD60, 0);
        w_u32(0x800ADD5C, 0);
        ready = r_u32(0x800ADD60);
    }
    else
    {
        ready = r_u32(0x800ADD60);
        if (!ready)
        {
            timer = r_u32(0x800ADD5C) + 1;
            w_u32(0x800ADD5C, timer);
            if (timer == 4)
            {
                selection = r_s16(record_address);
                sub_80040480(selection);
                w_u32(0x800ADD60, 1);
            }
            ready = r_u32(0x800ADD60);
        }
    }
    if (ready)
        sub_80041E5C(actor_address, context_address, 0x800ADD64);
    return sub_8003FC30(actor_address, context_address, actor_address + 0x1F0);
}
