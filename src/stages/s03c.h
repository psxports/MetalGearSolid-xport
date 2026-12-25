#ifndef S03C_H
#define S03C_H

#include "../common.h"

uint32 sub_800D810C(uint32 option);
uint32 sub_800D8130(uint32 option, uint32 default_value);
uint32 sub_800D8178(uint32 option);
uint32 sub_800D819C(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800D821C(uint32 option, uint32 vector_address);
uint32 sub_800D824C(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800D82FC(void);
uint32 sub_800D833C(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800D85FC(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800D8C10(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800D8984(uint32 actor_address);
uint32 sub_800D8D3C(uint32 flags, uint32 duration);
uint32 sub_800D8DDC(uint32 message_id);
sint32 sub_800D9258(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800D9524(uint32 time_value, uint32 enable_value);
uint32 sub_800D95D0(uint32 message_id);
uint32 sub_800D8E88(uint32 actor_address);
uint32 sub_800D20E8(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800D2CA4(uint32 unused_parameter, uint32 vector_address);

uint32 sub_800D1F4C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D2054(uint32 argument, uint32 context);

uint32 sub_800D96FC(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D980C(uint32 argument, uint32 context);

uint32 sub_800D9BD8(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D9E3C(uint32 argument, uint32 context);

uint32 sub_800D6DD8(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D6FD8(uint32 argument, uint32 context);

uint32 sub_800C67C4(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800C68D0(uint32 argument, uint32 context);

uint32 sub_800D1880(uint32 actor_address);

#endif
