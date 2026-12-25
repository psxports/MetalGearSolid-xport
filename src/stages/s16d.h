#ifndef S16D_H
#define S16D_H

#include "../common.h"

uint32 sub_800DF55C(uint32 option);
uint32 sub_800DF580(uint32 option, uint32 default_value);
uint32 sub_800DF5C8(uint32 option);
uint32 sub_800DF5EC(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800DF66C(uint32 option, uint32 vector_address);
uint32 sub_800D3DCC(void);
uint32 sub_800DF69C(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800DF74C(void);
uint32 sub_800DF78C(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800DFA4C(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800E104C(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800E0DC0(uint32 actor_address);
uint32 sub_800E1178(uint32 flags, uint32 duration);
uint32 sub_800E1218(uint32 message_id);
sint32 sub_800E1694(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800E1960(uint32 time_value, uint32 enable_value);
uint32 sub_800E1A0C(uint32 message_id);
uint32 sub_800E12C4(uint32 actor_address);
uint32 sub_800D4C98(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800DC3A8(uint32 unused_parameter, uint32 vector_address);
sint32 sub_800DC400(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800DC8A4(uint32 argument, uint32 context);
uint32 sub_800DC370(uint32 actor_address, uint32 incoming_result);
uint32 sub_800DBEA4(uint32 actor_address);

uint32 sub_800D1298(uint32 value, uint32 incoming_result);

uint32 sub_800D9D34(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DA014(uint32 argument, uint32 context);

uint32 sub_800D8EC0(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D8FC8(uint32 argument, uint32 context);

uint32 sub_800E2048(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E2158(uint32 argument, uint32 context);

uint32 sub_800E2524(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E2788(uint32 argument, uint32 context);

uint32 sub_800D7624(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D77B0(uint32 argument, uint32 context);

uint32 sub_800E0BB8(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E0D2C(uint32 argument, uint32 context);

uint32 sub_800E3114(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E31E4(uint32 argument, uint32 context);

uint32 sub_800E2F64(uint32 actor_address);

uint32 sub_800E3060(uint32 actor_address);

uint32 sub_800E2FE8(uint32 actor_address);

uint32 sub_800D87F4(uint32 actor_address);

uint32 sub_800C6C78(uint32 actor_address, uint32 incoming_result);

uint32 sub_800C62C8(uint32 actor_address);

uint32 sub_800C64E8(uint32 actor_address);

#endif
