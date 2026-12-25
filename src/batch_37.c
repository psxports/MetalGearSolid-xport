#include "batch.h"

uint32 sub_800453EC(uint32 actor_address, uint32 ordering_address, uint32 x, uint32 y, sint32 filled, sint32 count, sint32 tinted_count, uint32 incoming_result)
{
    sint32 index;
    uint32 cursor_address;
    uint32 packet_address;
    uint32 words[4];
    uint32 last_word;
    uint32 tag;
    uint32 head;
    uint32 result;

    FUNCTION_MARKER(0x800453EC, "SLUS_005.94");
    index = 0;
    result = incoming_result;
    if (count > 0)
    {
        do
        {
            cursor_address = r_u32(actor_address + 0x20);
            packet_address = r_u32(cursor_address);
            x -= 3;
            w_u32(cursor_address, packet_address + 20);
            words[0] = r_u32(0x800C0140);
            words[1] = r_u32(0x800C0144);
            words[2] = r_u32(0x800C0148);
            words[3] = r_u32(0x800C014C);
            w_u32(packet_address, words[0]);
            w_u32(packet_address + 4, words[1]);
            w_u32(packet_address + 8, words[2]);
            w_u32(packet_address + 12, words[3]);
            last_word = r_u32(0x800C0150);
            w_u32(packet_address + 16, last_word);
            w_u16(packet_address + 8, x);
            w_u16(packet_address + 10, y);
            if (index < filled)
            {
                if (index < tinted_count)
                {
                    w_u8(packet_address + 4, 0x80);
                    w_u8(packet_address + 5, 0x20);
                    w_u8(packet_address + 6, 0x20);
                }
                w_u8(packet_address + 12, 0xD8);
            }
            else
                w_u8(packet_address + 12, 0xDC);
            w_u8(packet_address + 13, 0xE8);
            w_u16(packet_address + 16, 4);
            tag = r_u32(packet_address);
            ++index;
            w_u16(packet_address + 18, 9);
            head = r_u32(ordering_address);
            w_u32(packet_address, (tag & 0xFF000000) | (head & 0xFFFFFF));
            head = r_u32(ordering_address);
            result = index < count;
            w_u32(ordering_address, (head & 0xFF000000) | (packet_address & 0xFFFFFF));
        }
        while (result);
    }
    return result;
}
