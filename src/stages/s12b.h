#ifndef S12B_H
#define S12B_H

#include "../common.h"

uint32 sub_800D6FC8(uint32 option);
uint32 sub_800D6FEC(uint32 option, uint32 default_value);
uint32 sub_800D7034(uint32 option);
uint32 sub_800D7058(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800D70D8(uint32 option, uint32 vector_address);
uint32 sub_800D7108(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800D71F8(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800D74B8(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800DA090(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800D9E04(uint32 actor_address);
uint32 sub_800DA1BC(uint32 flags, uint32 duration);
uint32 sub_800DA25C(uint32 message_id);
sint32 sub_800DB244(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800DB510(uint32 time_value, uint32 enable_value);
uint32 sub_800DB5BC(uint32 message_id);
uint32 sub_800DAE74(uint32 actor_address);
uint32 sub_800C956C(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800CC5DC(uint32 unused_parameter, uint32 vector_address);

uint32 sub_800DB6E8(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DB7F8(uint32 argument, uint32 context);

uint32 sub_800DACE0(uint32 actor_address);

uint32 sub_800DADE0(uint32 unused_argument, uint32 unused_context);

uint32 sub_800DBF24(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DBFF4(uint32 argument, uint32 context);

uint32 sub_800DBD74(uint32 actor_address);

uint32 sub_800DBE70(uint32 actor_address);

uint32 sub_800DBDF8(uint32 actor_address);

uint32 sub_800DA7C4(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DA844(uint32 argument, uint32 context);

uint32 sub_800DA8D8(uint32 incoming_result);

uint32 sub_800D6E14(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D6EF0(uint32 argument, uint32 context);

uint32 sub_800D7840(uint32 start, uint32 extent);

uint32 sub_800C8E04(uint32 actor_address);

uint32 sub_800DC7B4(uint32 argument, uint32 context);

uint32 sub_800DC6BC(uint32 actor_address, uint32 argument, uint32 context);

#endif
