#ifndef S11H_H
#define S11H_H

#include "../common.h"

uint32 sub_800CD78C(uint32 option);
uint32 sub_800CD7B0(uint32 option, uint32 default_value);
uint32 sub_800CD7F8(uint32 option);
uint32 sub_800CD81C(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800CD89C(uint32 option, uint32 vector_address);
uint32 sub_800CD8CC(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800CD9BC(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
sint32 sub_800CD4D0(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800CD244(uint32 actor_address);
uint32 sub_800CD5FC(uint32 flags, uint32 duration);
uint32 sub_800CD69C(uint32 message_id);
sint32 sub_800CE700(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800CE9CC(uint32 time_value, uint32 enable_value);
uint32 sub_800CEA78(uint32 message_id);
uint32 sub_800CE330(uint32 actor_address);
uint32 sub_800C9E00(uint32 unused_parameter, uint32 vector_address);
sint32 sub_800C9E58(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800CA2FC(uint32 argument, uint32 context);
uint32 sub_800C9DC8(uint32 actor_address, uint32 incoming_result);
uint32 sub_800C98FC(uint32 actor_address);

uint32 sub_800CEBA4(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CECB4(uint32 argument, uint32 context);

uint32 sub_800CE19C(uint32 actor_address);

uint32 sub_800CE29C(uint32 unused_argument, uint32 unused_context);

uint32 sub_800CF640(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CF710(uint32 argument, uint32 context);

uint32 sub_800CF490(uint32 actor_address);

uint32 sub_800CF58C(uint32 actor_address);

uint32 sub_800CF514(uint32 actor_address);

uint32 sub_800CD02C(uint32 resource, uint32 model_context, uint32 flags);

uint32 sub_800CD0C8(uint32 resource, uint32 model_context);

uint32 sub_800C92F8(uint32 actor_address);

#endif
