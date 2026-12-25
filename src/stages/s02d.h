#ifndef S02D_H
#define S02D_H

#include "../common.h"

uint32 sub_800DE7F0(uint32 option);
uint32 sub_800DE814(uint32 option, uint32 default_value);
uint32 sub_800DE85C(uint32 option);
uint32 sub_800DE880(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800DE900(uint32 option, uint32 vector_address);
uint32 sub_800D6308(void);
uint32 sub_800DE930(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800DE9E0(void);
uint32 sub_800DEA20(uint32 destination_address, XportMemoryRef matrix, XportMemoryRef first_input, XportMemoryRef second_input);
uint32 sub_800DECE0(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800E367C(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800E33F0(uint32 actor_address);
uint32 sub_800E37A8(uint32 flags, uint32 duration);
uint32 sub_800E3848(uint32 message_id);
uint32 sub_800D71D4(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800DACE4(uint32 unused_parameter, uint32 vector_address);

uint32 sub_800D37D4(uint32 value, uint32 incoming_result);

uint32 sub_800DAB38(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DAC40(uint32 argument, uint32 context);

uint32 sub_800D9B60(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D9CEC(uint32 argument, uint32 context);

uint32 sub_800DD17C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DD298(uint32 argument, uint32 context);

uint32 sub_800DCE10(uint32 vertices_address, uint32 count, uint32 context);

uint32 sub_800DB64C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DB75C(uint32 argument, uint32 context);

uint32 sub_800DB530(uint32 actor_address);



uint32 sub_800E48B0(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E4980(uint32 argument, uint32 context);

uint32 sub_800E4700(uint32 actor_address);

uint32 sub_800E47FC(uint32 actor_address);

uint32 sub_800E4784(uint32 actor_address);

uint32 sub_800E2A1C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E2D6C(uint32 argument, uint32 context);

uint32 sub_800E2974(uint32 actor_address);

uint32 sub_800E3170(uint32 object_address, uint32 resource, uint32 flags);

uint32 sub_800E3274(uint32 resource, uint32 model_context);

uint32 sub_800E29BC(uint32 actor_address);

uint32 sub_800E305C(uint32 actor_address);

uint32 sub_800E267C(uint32 actor_address);

uint32 sub_800E31D8(uint32 resource, uint32 model_context, uint32 flags);

uint32 sub_800DA46C(uint32 actor_address);

uint32 sub_800C91B4(uint32 actor_address, uint32 incoming_result);

uint32 sub_800C8804(uint32 actor_address);

uint32 sub_800C8A24(uint32 actor_address);

#endif
