#ifndef S16B_H
#define S16B_H

#include "../common.h"

uint32 sub_800C6B7C(uint32 option);
uint32 sub_800C6BA0(uint32 option, uint32 default_value);
uint32 sub_800C6BE8(uint32 option);
uint32 sub_800C6C0C(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800C6C8C(uint32 option, uint32 vector_address);
uint32 sub_800C6CBC(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800C6DAC(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800C706C(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800C68C0(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800C6634(uint32 actor_address);
uint32 sub_800C69EC(uint32 flags, uint32 duration);
uint32 sub_800C6A8C(uint32 message_id);

uint32 sub_800C7474(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800C7584(uint32 argument, uint32 context);

uint32 sub_800C60CC(uint32 actor_address);

#endif
