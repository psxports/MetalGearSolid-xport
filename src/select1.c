#include "select1.h"

uint32 select1_act(uint32 actor_address, uint32 incoming_s3)
{
    uint32 buttons;
    uint32 remaining;
    sint32 direction;

    FUNCTION_MARKER(0x800C5A44, "select1");
    buttons = r_u16(0x800B2D40);
    if (buttons & 0x5000)
    {
        direction = buttons & 0x1000 ? -1 : 1;
        if (r_s32(actor_address + 0x34) == direction)
        {
            remaining = r_u32(actor_address + 0x30) - 1;
            w_u32(actor_address + 0x30, remaining);
            if ((sint32)remaining < 0)
            {
                select1_change_selection(actor_address, direction, 0x800B2D40, incoming_s3);
                w_u32(actor_address + 0x30, 2);
            }
        }
        else
        {
            select1_change_selection(actor_address, direction, 0x800B2D40, incoming_s3);
            w_u32(actor_address + 0x30, 10);
            w_u32(actor_address + 0x34, direction);
        }
    }
    else
        w_u32(actor_address + 0x34, 0);
    if (r_u16(0x800B2D42) & 0x20)
    {
        gcl_exec_procedure(r_u32(actor_address + 0x28), 0, NULL);
        request_actor_destruction(actor_address);
    }
    reset_ui_text();
    set_ui_text_position(160, 120, 2);
    return draw_ui_text(r_u32(actor_address + 0x24), NULL, 0);
}

uint32 select1_change_selection(uint32 actor_address, uint32 delta, uint32 incoming_s2, uint32 incoming_s3)
{
    uint32 selected;
    uint32 scanned;
    uint32 label_address;
    uint32 procedure;
    uint32 parameter_address;
    uint32 result;

    FUNCTION_MARKER(0x800C5980, "select1");
    label_address = incoming_s3;
    procedure = incoming_s2;
    selected = r_u32(actor_address + 0x2C) + delta;
    w_u32(actor_address + 0x2C, selected);
    if ((sint32)selected < 0)
        w_u32(actor_address + 0x2C, 0);
    gcl_set_context(r_u32(actor_address + 0x20));
    scanned = 0;
    result = r_u32(actor_address + 0x2C);
    if ((sint32)result >= 0)
    {
        for (;;)
        {
            result = gcl_next_parameter();
            if (result == 0)
            {
                w_u32(actor_address + 0x2C, scanned);
                break;
            }
            ++scanned;
            parameter_address = gcl_next_parameter();
            label_address = gcl_parameter_to_string(parameter_address);
            parameter_address = gcl_next_parameter();
            result = gcl_parameter_to_int(parameter_address);
            procedure = result;
            if (r_s32(actor_address + 0x2C) < (sint32)scanned)
                break;
        }
    }
    w_u32(actor_address + 0x24, label_address);
    w_u32(actor_address + 0x28, procedure);
    return result;
}

sint32 select1_initialize_actor(uint32 actor_address, uint32 incoming_s2, uint32 incoming_s3)
{
    uint32 parameter_address;

    FUNCTION_MARKER(0x800C5B48, "select1");
    if (!gcl_get_option(115))
    {
        diagnostic_print(0x800C5C4C);
        return -1;
    }
    parameter_address = gcl_next_parameter();
    w_u32(actor_address + 0x20, parameter_address);
    w_u32(actor_address + 0x2C, 0);
    w_u32(actor_address + 0x34, 0);
    select1_change_selection(actor_address, 0, incoming_s2, incoming_s3);
    return 0;
}

uint32 select1_create_actor(uint32 actor_code, uint32 unused_context, uint32 incoming_s3)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x800C5BB8, "select1");
    actor_address = actor_new(3, 56);
    if (!actor_address)
        return 0;
    actor_set_named(actor_address, 0x800C5A44, 0, 0x800C5C58);
    if (select1_initialize_actor(actor_address, actor_code, incoming_s3) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}
