#ifndef S11A_H
#define S11A_H

#include "../common.h"

uint32 sub_800D8C20(uint32 option);
uint32 sub_800D8C44(uint32 option, uint32 default_value);
uint32 sub_800D8C8C(uint32 option);
uint32 sub_800D8CB0(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800D8D30(uint32 option, uint32 vector_address);
uint32 sub_800D8D60(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800D8E10(void);
uint32 sub_800D8E50(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800D9110(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800D993C(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800D96B0(uint32 actor_address);
uint32 sub_800D9A68(uint32 flags, uint32 duration);
uint32 sub_800D9B08(uint32 message_id);
sint32 sub_800D9F84(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800DA250(uint32 time_value, uint32 enable_value);
uint32 sub_800DA2FC(uint32 message_id);
uint32 sub_800D9BB4(uint32 actor_address);
uint32 sub_800C7254(uint32 unused_parameter, uint32 vector_address);

uint32 sub_800C96DC(uint32 value, uint32 incoming_result);

uint32 sub_800D4E68(uint32 value, uint32 incoming_result);

uint32 sub_800CCE38(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CCF40(uint32 argument, uint32 context);

uint32 sub_800DA428(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DA538(uint32 argument, uint32 context);

uint32 sub_800DA880(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DA950(uint32 argument, uint32 context);

uint32 sub_800DA6D0(uint32 actor_address);

uint32 sub_800DA7CC(uint32 actor_address);

uint32 sub_800DA754(uint32 actor_address);

uint32 sub_800D9498(uint32 resource, uint32 model_context, uint32 flags);

uint32 sub_800D9534(uint32 resource, uint32 model_context);

uint32 sub_800CB804(uint32 actor_address);

uint32 sub_800D3164(uint32 actor_address);

uint32 sub_800D4DE4(uint32 actor_address);

#endif
