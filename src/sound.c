#include "sound.h"

uint32 sound_act(uint32 actor_address, uint32 incoming_s3)
{
    uint32 buttons;
    uint32 remaining;
    uint32 selected_stream;
    uint32 channel_address;
    uint32 counter_address;
    uint32 counter;
    uint32 next;
    uint32 state_index;
    sint32 direction;
    sint32 character;
    sint32 state_character;
    sint32 note;
    sint32 y;

    FUNCTION_MARKER(0x800C5A44, "sound");
    if (!r_u32(actor_address + 0x20))
    {
        buttons = r_u16(0x800B2D40);
        if (buttons & 0x5000)
        {
            direction = buttons & 0x1000 ? -1 : 1;
            if (buttons & 4)
                direction *= 10;
            if (r_s32(actor_address + 0x38) == direction)
            {
                remaining = r_u32(actor_address + 0x34) - 1;
                w_u32(actor_address + 0x34, remaining);
                if ((sint32)remaining < 0)
                {
                    sound_select_record(actor_address, direction, actor_address, incoming_s3);
                    w_u32(actor_address + 0x34, 2);
                }
            }
            else
            {
                sound_select_record(actor_address, direction, actor_address, incoming_s3);
                w_u32(actor_address + 0x34, 10);
                w_u32(actor_address + 0x38, direction);
            }
        }
        else
            w_u32(actor_address + 0x38, 0);
        if (r_u16(0x800B2D42) & 0x20)
        {
            selected_stream = r_u32(actor_address + 0x2C);
            w_u32(actor_address + 0x20, 1);
            function_8003a10c(selected_stream, 0);
        }
        set_ui_text_position(160, 120, 2);
        return draw_ui_text(r_u32(actor_address + 0x28), NULL, 0);
    }
    set_ui_text_position(160, 120, 2);
    draw_ui_text(0x800C5DA0, NULL, 0);
    if (r_u16(0x800B2D42) & 0x40)
        function_8003a020();
    if (stream_playback_status() == -1)
    {
        selected_stream = r_u32(actor_address + 0x2C);
        w_u32(actor_address + 0x20, 0);
        function_8003a10c(selected_stream, 0);
    }
    /* Original 0x8003A93C returns this guest table */
    channel_address = 0x800BBAB0;
    counter_address = actor_address + 0x3C;
    for (y = 32; y < 92; y += 10)
    {
        if (r_u8(channel_address + 2))
        {
            w_u8(channel_address + 2, 0);
            w_u32(counter_address, 1);
        }
        counter = r_u32(counter_address);
        if ((sint32)counter > 0)
        {
            next = counter + 1;
            character = r_u8(0x800C5DA7 + (sint32)next / 2);
            w_u32(counter_address, next);
            if ((sint32)next >= 7)
                w_u32(counter_address, 0);
        }
        else
            character = '0';
        set_ui_text_position(116, y, 0);
        state_index = r_u8(channel_address + 3);
        note = r_u16(channel_address);
        channel_address += 4;
        state_character = r_u8(0x800C5DB8 + state_index);
        counter_address += 4;
        {
            uint32 text_arguments[3];
            text_arguments[0] = character;
            text_arguments[1] = state_character;
            text_arguments[2] = note;
            draw_ui_text(0x800C5DAC, text_arguments, 3);
        }
    }
    return 0;
}

/* Preserve packed strings, interior references and padding */
static const uint8 initial_sound_data[53] = {
    0x50, 0x4C, 0x41, 0x59, 0x49, 0x4E, 0x47, 0x00, 0x2D, 0x3D, 0x4F, 0x00,
    0x25, 0x63, 0x20, 0x20, 0x25, 0x63, 0x20, 0x20, 0x3A, 0x25, 0x64, 0x00,
    0x2D, 0x30, 0x3D, 0x2D, 0x00, 0x00, 0x00, 0x00, 0x4E, 0x4F, 0x20, 0x4D,
    0x45, 0x4E, 0x55, 0x0A, 0x00, 0x00, 0x00, 0x00, 0x73, 0x6E, 0x64, 0x74,
    0x73, 0x74, 0x2E, 0x63, 0x00
};

void sound_initialize_data(void)
{
    uint32 index;

    /* Original constructor address remains a guest callback token */
    w_u32(0x800C5970, 0x4EFC);
    w_u32(0x800C5974, 0x800C5CF0);
    w_u32(0x800C5978, 0);
    w_u32(0x800C597C, 0);
    for (index = 0; index < sizeof(initial_sound_data); ++index)
    {
        w_u8(0x800C5DA0 + index, initial_sound_data[index]);
    }
}

uint32 sound_select_record(uint32 actor_address, uint32 delta, uint32 incoming_s2, uint32 incoming_s3)
{
    uint32 selected;
    uint32 scanned;
    uint32 label_address;
    uint32 value;
    uint32 parameter;
    uint32 result;

    FUNCTION_MARKER(0x800C5980, "sound");
    label_address = incoming_s3;
    value = incoming_s2;
    selected = r_u32(actor_address + 0x30) + delta;
    w_u32(actor_address + 0x30, selected);
    if ((sint32)selected < 0)
    {
        w_u32(actor_address + 0x30, 0);
    }
    scanned = 0;
    gcl_set_context(r_u32(actor_address + 0x24));
    result = r_u32(actor_address + 0x30);
    if ((sint32)result >= 0)
    {
        for (;;)
        {
            result = gcl_next_parameter();
            if (!result)
            {
                w_u32(actor_address + 0x30, scanned);
                break;
            }
            ++scanned;
            parameter = gcl_next_parameter();
            label_address = gcl_parameter_to_string(parameter);
            parameter = gcl_next_parameter();
            result = gcl_parameter_to_int(parameter);
            value = result;
            if (r_s32(actor_address + 0x30) < (sint32)scanned)
            {
                break;
            }
        }
    }
    w_u32(actor_address + 0x28, label_address);
    w_u32(actor_address + 0x2C, value);
    return result;
}

sint32 sound_initialize_actor(uint32 actor_address, uint32 incoming_s2, uint32 incoming_s3)
{
    uint32 parameter;

    FUNCTION_MARKER(0x800C5C7C, "sound");
    if (gcl_get_option(0x73))
    {
        parameter = gcl_next_parameter();
        w_u32(actor_address + 0x24, parameter);
        w_u32(actor_address + 0x30, 0);
        w_u32(actor_address + 0x38, 0);
        sound_select_record(actor_address, 0, incoming_s2, incoming_s3);
        w_u32(actor_address + 0x20, 0);
        return 0;
    }
    diagnostic_print(0x800C5DC0);
    return -1;
}

uint32 sound_create_actor(uint32 actor_code, uint32 incoming_s3)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800C5CF0, "sound");
    w_u32(0x800ADB44, r_u32(0x800ADB44) | 0x004A6000);
    actor_address = actor_new(3, 84);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800C5A44, 0, 0x800C5DCC);
    if (sound_initialize_actor(actor_address, actor_code, incoming_s3) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}
