#include "batch.h"

uint32 sub_800703A0(XportMemoryRef parameters, uint32 actor_address, XportMemoryRef configuration, uint32 mode)
{
    uint8 *local_configuration = (uint8 *)configuration.host_pointer;
    uint32 context;
    uint32 value;

    FUNCTION_MARKER(0x800703A0, "SLUS_005.94");
    context = r_u32(0x800AE130);
    w_u32(actor_address + 0x38, 0);
    w_u32(actor_address + 0x20, context);
    value = configuration.kind == XPORT_MEMORY_REF_GUEST ? r_u32(configuration.guest_address + 0x14) : xport_load_le32(local_configuration + 0x14);
    w_u16(actor_address + 0x24, value);
    value = configuration.kind == XPORT_MEMORY_REF_GUEST ? r_u32(configuration.guest_address + 0x18) : xport_load_le32(local_configuration + 0x18);
    w_u16(actor_address + 0x26, value);
    value = configuration.kind == XPORT_MEMORY_REF_GUEST ? r_u32(configuration.guest_address + 0x1C) : xport_load_le32(local_configuration + 0x1C);
    w_u16(actor_address + 0x28, value);
    sub_800701FC(parameters, actor_address, mode);
    return 0;
}

uint32 sub_800703F0(XportMemoryRef configuration, XportMemoryRef parameters)
{
    uint32 actor_address;
    uint32 context;
    uint32 result;
    sint32 priority;
    sint32 secondary;
    uint32 first_word;
    uint32 second_word;

    FUNCTION_MARKER(0x800703F0, "SLUS_005.94");
    actor_address = actor_new(6, 0x84);
    if (actor_address)
    {
        actor_set_named(actor_address, 0x80070120, 0x8007019C, 0x80012C18);
        context = r_u32(0x800AE130);
        w_u32(0x800AE15C, context);
        result = sub_800703A0(parameters, actor_address, configuration, 1);
        if ((sint32)result < 0)
        {
            request_actor_destruction(actor_address);
            return 0;
        }
        priority = r_s32(0x800AE1A4);
        if (priority <= 255)
        {
            secondary = 0;
            if (priority == 255)
                secondary = r_s32(0x800AE1B0);
            if (priority != 255 || secondary <= 32)
            {
                w_u32(0x800AE1A4, 255);
                w_u32(0x800AE1B0, 32);
                (void)r_masked_u32(actor_address + 0x24, 15);
                first_word = r_masked_u32(actor_address + 0x24, 15);
                (void)r_masked_u32(actor_address + 0x28, 15);
                second_word = r_masked_u32(actor_address + 0x28, 15);
                w_masked_u32(0x800AE178, first_word, 15);
                w_masked_u32(0x800AE178, first_word, 15);
                w_masked_u32(0x800AE17C, second_word, 15);
                w_masked_u32(0x800AE17C, second_word, 15);
            }
        }
    }
    sub_8007BA7C();
    return actor_address;
}

uint32 sub_80070120(uint32 actor_address)
{
    uint32 counter;
    uint32 context;

    FUNCTION_MARKER(0x80070120, "SLUS_005.94");
    counter = r_u32(actor_address + 0x38);
    context = r_u32(actor_address + 0x20);
    counter += 1;
    w_u32(0x800AE130, context);
    w_u32(actor_address + 0x38, counter);
    if (counter == 1)
        sub_80070660(actor_address + 0x24);
    if (counter == 2)
        sub_8007BAD4();
    if ((sint32)counter >= 30)
        return request_actor_destruction(actor_address);
    return 1;
}

uint32 sub_8007019C(uint32 actor_address)
{
    uint32 result;
    uint32 primitive_address;

    FUNCTION_MARKER(0x8007019C, "SLUS_005.94");
    result = (sint32)r_u32(actor_address + 0x38) < 2;
    if (result)
        result = sub_8007BAD4();
    primitive_address = r_u32(actor_address + 0x2C);
    if (primitive_address)
    {
        result = sub_80018A6C(primitive_address);
        return sub_8001C65C(primitive_address, result);
    }
    return result;
}
