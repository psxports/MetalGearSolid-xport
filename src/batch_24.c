#include "batch.h"

uint32 sub_8003DF44(uint32 actor_address)
{
    uint32 list_address;
    uint32 index;
    sint32 quantity;
    sint32 selection;
    uint32 descriptor_address;
    uint32 selected_word;

    FUNCTION_MARKER(0x8003DF44, "SLUS_005.94");
    list_address = r_u32(actor_address + 0x1E8);
    w_u8(actor_address + 0x1EC, 0);
    index = r_u32(list_address + 4);
    sub_8003F5EC(actor_address + 0x1DC, list_address + (index << 3) + 32);
    quantity = r_s16(actor_address + 0x1DE);
    if (quantity <= 0)
        w_u16(actor_address + 0x1DC, 0xFFFF);
    selection = r_s16(actor_address + 0x1DC);
    if (selection >= 0 && !sub_8003DA30(selection))
    {
        w_u16(0x800B7536, selection);
        descriptor_address = find_ui_selection_0_record(selection);
        upload_ui_sprite_resource(descriptor_address, 0);
        selected_word = r_u16(0x800B7536);
        w_u8(actor_address + 0x1ED, selected_word);
    }
    else
    {
        if (selection != -1)
            w_u32(0x800AE250, selection);
        w_u16(0x800B7536, 0xFFFF);
        w_u16(actor_address + 0x1DC, 0xFFFF);
    }
    list_address = r_u32(actor_address + 0x1E8);
    w_u16(actor_address + 0x1EE, 10);
    sub_80022DD4(list_address, 10);
    sub_800420CC();
    return play_ui_sound(0, 63, 0x14);
}

uint32 sub_8003E278(uint32 actor_address, uint32 context_address)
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
    sint32 value;

    FUNCTION_MARKER(0x8003E278, "SLUS_005.94");
    mode = r_u8(actor_address + 0x1EC);
    if (mode == 0)
    {
        countdown = r_u16(actor_address + 0x1EE);
        if (countdown)
        {
            w_u16(actor_address + 0x1EE, countdown - 1);
            phase = countdown & 3;
            if (phase < 2)
                return 1;
            sub_8003FE64(actor_address, context_address, actor_address + 0x1DC);
            if (phase != 3)
                return 3;
            selection = r_s16(actor_address + 0x1DC);
            equipped = r_s16(0x800B7536);
            if (selection == equipped)
                return equipped;
            result = sub_8003DA30(selection);
            if (!result)
                return result;
            result = r_u32(0x800ADAB8);
            if (result)
                return result;
            return play_ui_sound(0, 63, 0x36);
        }
        changed = 0;
        equipped = r_s16(0x800B7536);
        if (sub_8003DA30(equipped))
        {
            equipped = r_s16(0x800B7536);
            w_u16(0x800B7536, 0xFFFF);
            w_u16(actor_address + 0x1EE, 19);
            w_u32(0x800AE250, equipped);
            return equipped;
        }
        selection = r_s16(actor_address + 0x1DC);
        equipped = r_s16(0x800B7536);
        result = 0xFFFFFFFF;
        if (selection != equipped)
        {
            changed = 1;
            if (selection != -1 && selection != 17)
                w_u32(0x800AE250, selection);
            result = r_u16(0x800B7536);
            w_u16(actor_address + 0x1DC, result);
        }
        equipped = r_s16(0x800B7536);
        if (equipped < 0)
            return result;
        if (changed)
        {
            descriptor_address = find_ui_selection_0_record(equipped);
            upload_ui_sprite_resource(descriptor_address, 0);
            result = r_u16(0x800B7536);
            w_u8(actor_address + 0x1ED, result);
        }
        equipped = r_s16(0x800B7536);
        quantity = r_u16(0x800B7562 + ((uint32)equipped << 1));
        w_u16(actor_address + 0x1DE, quantity);
        return sub_8003FE64(actor_address, context_address, actor_address + 0x1DC);
    }
    if (mode == 3)
    {
        if (sub_8003F9C0())
        {
            w_u8(actor_address + 0x2A, 0);
            flags = r_u32(0x800AE0A8);
            w_u32(0x800AE0A8, flags & 0xFFFFFFFB);
            return sub_8003DF44(actor_address);
        }
        return sub_8003FC30(actor_address, context_address, actor_address + 0x1DC);
    }
    if (mode == 2)
    {
        if (sub_8003F990())
            w_u8(actor_address + 0x1EC, 1);
        w_u32(0x800ADCFC, 0);
    }
    else if (mode != 1)
        return 3;
    list_address = r_u32(actor_address + 0x1E8);
    flags = r_u32(0x800ADB44);
    index = r_u32(list_address + 4);
    record_address = list_address + (index << 3) + 32;
    if (flags & 0x1000)
    {
        w_u32(0x800ADD00, 0);
        w_u32(0x800ADCFC, 0);
    }
    if (r_s16(record_address + 4) || r_s16(record_address) < 0)
    {
        w_u32(0x800ADD00, 0);
        w_u32(0x800ADCFC, 0);
        ready = r_u32(0x800ADD00);
    }
    else
    {
        ready = r_u32(0x800ADD00);
        if (!ready)
        {
            timer = r_u32(0x800ADCFC) + 1;
            w_u32(0x800ADCFC, timer);
            if (timer == 4)
            {
                selection = r_s16(record_address);
                sub_8003D974(selection);
                w_u32(0x800ADD00, 1);
            }
            ready = r_u32(0x800ADD00);
        }
    }
    if (ready)
    {
        selection = r_s16(record_address);
        if (selection == 16)
        {
            value = r_s16(0x800B759A);
            sub_8003DAF4(actor_address, context_address, value);
        }
        sub_80041E5C(actor_address, context_address, 0x800ADD04);
    }
    return sub_8003FC30(actor_address, context_address, actor_address + 0x1DC);
}
