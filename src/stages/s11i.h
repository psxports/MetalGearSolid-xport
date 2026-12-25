#ifndef S11I_H
#define S11I_H

#include "../common.h"

uint32 sub_800D56A8(uint32 option);
uint32 sub_800D56CC(uint32 option, uint32 default_value);
uint32 sub_800D5714(uint32 option);
uint32 sub_800D5738(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800D57B8(uint32 option, uint32 vector_address);
uint32 sub_800D57E8(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800D58D8(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800D5B98(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800D63C4(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800D6138(uint32 actor_address);
uint32 sub_800D64F0(uint32 flags, uint32 duration);
uint32 sub_800D6590(uint32 message_id);
sint32 sub_800D6A0C(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800D6CD8(uint32 time_value, uint32 enable_value);
uint32 sub_800D6D84(uint32 message_id);
uint32 sub_800D663C(uint32 actor_address);

uint32 sub_800D3968(uint32 value, uint32 incoming_result);

uint32 sub_800CC130(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CC238(uint32 argument, uint32 context);

uint32 sub_800D6EB0(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D6FC0(uint32 argument, uint32 context);

uint32 sub_800D7308(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D73D8(uint32 argument, uint32 context);

uint32 sub_800D7158(uint32 actor_address);

uint32 sub_800D7254(uint32 actor_address);

uint32 sub_800D71DC(uint32 actor_address);

uint32 sub_800D5F20(uint32 resource, uint32 model_context, uint32 flags);

uint32 sub_800D5FBC(uint32 resource, uint32 model_context);

uint32 sub_800CABAC(uint32 actor_address);

uint32 sub_800D2718(uint32 actor_address);

uint32 sub_800D3940(uint32 index);

uint32 sub_800CB7F8(uint32 actor_address);

uint32 sub_800CB870(uint32 actor_address);

uint32 sub_800D5274(uint32 actor_address, uint32 unused_argument, uint32 context);

uint32 sub_800D549C(uint32 argument, uint32 context);

#endif
