#include "vr02.h"

uint32 sub_800E3C10(uint32 actor_address)
{
    FUNCTION_MARKER(0x800E3C10, "vr02");
    uint16 difference[3];
    XportMemoryRef local = xport_local_ref(difference);
    subtract_short_vectors(xport_guest_ref(0x800AE188), xport_guest_ref(actor_address + 0x20), local);
    difference[1] = 0;
    uint32 result = vector_direction(local);
    w_u32(actor_address + 0xE08, result);
    result = short_vector_length(local);
    w_u32(actor_address + 0xE0C, result);
    return result;
}
