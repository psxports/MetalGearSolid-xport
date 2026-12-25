#include "batch.h"

uint32 sub_8004468C(uint32 actor_address)
{
    FUNCTION_MARKER(0x8004468C, "SLUS_005.94");
    w_u32(0x800ADDC0, 0);
    w_u32(0x800AE290, 0);
    w_u16(actor_address + 0x212, 8);
    w_u16(actor_address + 0x210, 0);
    return sub_8004A440(actor_address);
}

uint32 sub_800446C4(uint32 actor_address, uint32 context_address)
{
    uint32 flags;
    uint32 mode;
    uint32 pad;
    uint32 result;
    uint32 previous;
    uint32 procedure;
    uint32 output;
    uint32 values[2];
    uint32 opening;
    sint32 kind;
    sint32 countdown;
    sint32 phase;
    sint32 value;

    FUNCTION_MARKER(0x800446C4, "SLUS_005.94");
    flags = r_u32(0x800AE1D0);
    mode = r_u8(actor_address + 0x2A);
    pad = r_u32(actor_address + 0x24);
    result = flags & 0x8000;
    if (result)
        return result;
    if (mode)
    {
        if (mode != 4)
            return 20;
        if (r_s16(actor_address + 0x210) != 20)
            return sub_80043AC0(actor_address, context_address, pad);
        if (!sub_80039F48())
            return sub_80043AC0(actor_address, context_address, pad);
        w_u8(actor_address + 0x2A, 0);
        (void)sub_8003AD50();
        (void)sub_8004A4AC(actor_address);
        (void)function_80014ca8();
        flags = r_u32(0x800AE0A8);
        w_u32(0x800AE0A8, flags & 0xFFFFFFFE);
        result = function_80018c28();
        (void)preserve_result(result);
        (void)DrawSync(0);
        (void)refresh_ui_selection_0(actor_address);
        (void)refresh_ui_selection_1(actor_address);
        (void)upload_ui_radar_texture();
        (void)r_s16(0x800AE28C);
        flags = r_u32(0x800ADB44);
        (void)r_u32(0x800AE288);
        flags &= 0xFFF7FFFF;
        w_u32(0x800ADB44, flags);
        (void)preserve_result(flags);
        kind = r_s16(0x800AE28C);
        if (kind != 15)
        {
            procedure = r_u32(0x800AE288);
            if ((sint32)procedure > 0)
            {
                value = r_s16(0x800AE28E);
                values[0] = kind & 15;
                values[1] = value;
                (void)preserve_result(values[0]);
                procedure = r_u32(0x800AE288);
                (void)gcl_exec_procedure(procedure, 2, values);
            }
        }
        w_u32(0x800ADAB8, 3);
        (void)sub_80018D20();
        result = r_u32(0x800AE29C);
        w_u32(0x8009FBB0, result);
        return preserve_result(result);
    }
    result = r_u32(0x800ADB44) & 0x2420;
    if (result)
        return result;
    result = r_u32(0x800AE0A8);
    if (result)
        return result;
    kind = r_s16(0x800A0E60);
    opening = 0;
    if (kind > 0)
        opening = r_s16(0x800A0E62) < 0;
    if (!opening)
        opening = (r_u16(pad + 2) & 0x100) != 0;
    if (opening)
    {
        previous = r_u32(0x8009FBB0);
        flags = r_u32(0x800ADB44);
        w_u32(0x8009FBB0, 2);
        w_u16(0x800AE28C, 15);
        w_u32(0x800AE29C, previous);
        w_u32(0x800ADB44, flags & 0xE7FFFFFF);
        w_u8(actor_address + 0x2A, 4);
        sub_8003AD64();
        (void)hide_subtitle();
        flags = r_u32(0x800AE0A8);
        w_u32(0x800AE0A8, flags | 1);
        (void)function_80018bac();
        (void)sub_80018CF8();
        (void)initialize_photo_capture_heaps();
        (void)sub_8004468C(actor_address);
        kind = r_s16(0x800A0E60);
        w_u16(0x800ADDC4, -32);
        w_u16(0x800AE298, 255);
        if (kind > 0)
        {
            w_u32(0x800ADDBC, kind);
            countdown = r_s16(0x800A0E62);
            if (countdown == -2 || countdown == -4)
            {
                w_u16(0x800ADDC4, 0);
                w_u16(actor_address + 0x210, 1);
            }
        }
        if (r_u32(0x800A0E68))
            w_u16(0x800A0E62, -1);
        w_u32(actor_address + 0x214, 0);
        result = sub_80039F48();
        if (result == 0xFFFFFFFF)
            w_u32(0x800AE294, result);
        else
        {
            result = sub_8003A08C();
            w_u32(0x800AE294, result);
            (void)preserve_result(result);
        }
        (void)sub_8003A020();
        w_u32(0x800ADAB8, 2);
        (void)sub_80034B24(0x1FFFF20, 0);
        result = r_u16(0x800A0E60);
        if (result - 1 < 2)
        {
            (void)initialize_radio_font(actor_address);
            kind = r_s16(0x800A0E60);
            procedure = r_u32(0x800A0E64);
            if (kind == 1)
                (void)sub_8004FAB0(procedure);
            else
                (void)sub_8004FA58(procedure, 0);
            w_u16(actor_address + 0x210, 14);
            w_u16(0x800AE28C, 1);
        }
    }
    kind = r_s16(0x800A0E60);
    if (kind <= 0)
        return kind;
    countdown = r_s16(0x800A0E62);
    if (countdown <= 0)
        return countdown;
    --countdown;
    w_u16(0x800A0E62, countdown);
    if (countdown == 0)
    {
        if (r_u32(0x800A0E68))
            w_u16(0x800A0E62, -1);
        else
            w_u16(0x800A0E60, 0);
        return 0xFFFFFFFF;
    }
    flags = r_u32(0x800A0E68);
    if (!flags && countdown < 81)
        return 0x66660000;
    phase = (399 - countdown) % 40;
    result = 0x4EC40000;
    if (phase < 26)
    {
        result = phase % 13 < 8;
        if (result)
        {
            output = r_u32(actor_address + 0x20);
            (void)sub_80042990(output);
            (void)set_ui_text_color(255, 255, 255);
            set_ui_text_position(160, 63, 2);
            (void)draw_ui_text(0x80011CE0, NULL, 0);
            result = reset_ui_text();
        }
    }
    if (phase)
        return result;
    countdown = r_s16(0x800A0E62);
    if (countdown >= 241)
        return play_ui_sound(0, 63, 16);
    result = r_u32(0x800A0E68);
    if (result)
        return play_ui_sound(0, 63, 16);
    return 0;
}
