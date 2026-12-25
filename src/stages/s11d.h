#ifndef S11D_H
#define S11D_H

#include "../common.h"

uint32 sub_800D38E4(uint32 option);
uint32 sub_800D3908(uint32 option, uint32 default_value);
uint32 sub_800D3950(uint32 option);
uint32 sub_800D3974(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800D39F4(uint32 option, uint32 vector_address);
uint32 sub_800D3A24(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800D3B14(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800D3DD4(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800D3628(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800D339C(uint32 actor_address);
uint32 sub_800D3754(uint32 flags, uint32 duration);
uint32 sub_800D37F4(uint32 message_id);
sint32 sub_800D452C(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800D47F8(uint32 time_value, uint32 enable_value);
uint32 sub_800D48A4(uint32 message_id);
uint32 sub_800D415C(uint32 actor_address);

uint32 sub_800D2E34(uint32 actor_address);

#endif
