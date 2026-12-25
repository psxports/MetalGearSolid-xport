#include "batch.h"

uint32 sub_8003F990(void)
{
    uint32 value;

    FUNCTION_MARKER(0x8003F990, "SLUS_005.94");
    value = r_u32(0x800AE260) + 64;
    w_u32(0x800AE260, value);
    if ((sint32)value < 256)
        return 0;
    w_u32(0x800AE260, 256);
    return 1;
}

uint32 sub_8003F9C0(void)
{
    uint32 value;

    FUNCTION_MARKER(0x8003F9C0, "SLUS_005.94");
    value = r_u32(0x800AE260) - 64;
    w_u32(0x800AE260, value);
    if ((sint32)value > 0)
        return 0;
    w_u32(0x800AE260, 0);
    return 1;
}

uint32 sub_8003E5B0(uint32 state_address, uint32 buttons, uint32 incoming_result)
{
    uint32 index;
    uint32 record_address;
    uint32 result;
    uint32 id_word;
    sint32 key;
    sint32 id;
    sint32 current;
    sint32 maximum;
    uint32 increment;
    uint32 count;
    uint32 life;
    uint32 flags;
    uint32 timer;
    sint32 first_id;
    sint32 second_id;

    FUNCTION_MARKER(0x8003E5B0, "SLUS_005.94");
    if (!(buttons & 0x20))
        return incoming_result;
    index = r_u32(state_address + 4);
    record_address = state_address + (index << 3) + 32;
    result = r_s16(record_address + 2);
    if ((sint32)result <= 0)
        return result;
    id_word = r_u16(record_address);
    key = (sint16)(id_word - 9);
    result = (uint32)key << 2;
    if ((uint32)key >= 10)
        return result;
    result = r_u32(0x80011884 + ((uint32)key << 2));
    switch (key)
    {
    case 0:
    case 4:
        if (r_s16(0x800B75A2))
            return play_ui_sound(0, 63, 0x73);
        current = r_s16(0x800B752E);
        maximum = r_s16(0x800B7530);
        if (current == maximum)
            return play_ui_sound(0, 63, 0x23);
        id = r_s16(record_address);
        if (id == 13)
            increment = r_s16(0x800B751A) ? 256 : 384;
        else
        {
            increment = 64;
            w_u16(record_address, 0xFFFF);
            w_u16(0x800B7574, 0);
        }
        count = r_u16(0x800B75C4);
        life = r_u16(0x800B752E);
        ++count;
        life += increment;
        w_u16(0x800B752E, life);
        w_u16(0x800B75C4, count);
        maximum = r_s16(0x800B7530);
        if (maximum < (sint16)life)
            w_u16(0x800B752E, maximum);
        play_ui_sound(0, 63, 12);
        break;
    case 5:
        flags = r_u16(0x800B7532);
        if (flags & 1)
        {
            w_u16(0x800B7532, flags & 0xFFFE);
            w_u16(0x800B75AE, 0);
            w_u16(0x800B75B2, 0);
        }
        play_ui_sound(0, 63, 0x22);
        break;
    case 6:
        flags = r_u16(0x800B7532);
        current = r_s16(0x800B75AA);
        w_u16(0x800B7532, flags | 4);
        if (current < 0)
            w_u16(0x800B75AA, 0);
        timer = r_u16(0x800B75AA);
        w_u16(0x800B75AA, timer + 1200);
        play_ui_sound(0, 63, 0x22);
        break;
    case 9:
        if ((r_u32(0x800AE1D0) & 0x362) || r_u32(0x800A1BBC) || sub_8003DA30(18))
            return play_ui_sound(0, 63, 0x23);
        w_u16(record_address, 0xFFFF);
        w_u16(0x800B7586, 0xFFFF);
        flags = r_u32(0x800AE1D0);
        w_u32(0x800AE1D0, flags | 0x80000);
        return play_ui_sound(0, 63, 0x21);
    default:
        return result;
    }
    first_id = r_s16(record_address);
    second_id = r_s16(record_address);
    count = r_u16(0x800B7562 + ((uint32)first_id << 1));
    result = count - 1;
    w_u16(record_address + 2, result);
    w_u16(0x800B7562 + ((uint32)second_id << 1), result);
    return result;
}
