#ifndef S06A_H
#define S06A_H

#include "../common.h"

uint32 sub_800DFDB4(uint32 option);
uint32 sub_800DFDD8(uint32 option, uint32 default_value);
uint32 sub_800DFE20(uint32 option);
uint32 sub_800DFE44(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800DFEC4(uint32 option, uint32 vector_address);
uint32 sub_800D5F8C(void);
uint32 sub_800DFEF4(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800DFFA4(void);
uint32 sub_800DFFE4(uint32 destination_address, XportMemoryRef matrix, XportMemoryRef first_input, XportMemoryRef second_input);
uint32 sub_800E02A4(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800E2A6C(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800E27E0(uint32 actor_address);
uint32 sub_800E2B98(uint32 flags, uint32 duration);
uint32 sub_800E2C38(uint32 message_id);
sint32 sub_800E33E0(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800E36AC(uint32 time_value, uint32 enable_value);
uint32 sub_800E3758(uint32 message_id);
uint32 sub_800E3010(uint32 actor_address);
uint32 sub_800C82B0(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800D6E58(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800DD7A0(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800DF47C(uint32 unused_parameter, uint32 vector_address);

uint32 sub_800D3458(uint32 value, uint32 incoming_result);

uint32 sub_800DB630(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DB910(uint32 argument, uint32 context);

uint32 sub_800DA7BC(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DA8C4(uint32 argument, uint32 context);

uint32 sub_800E3D94(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E3EA4(uint32 argument, uint32 context);

uint32 sub_800D97E4(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D9970(uint32 argument, uint32 context);

uint32 sub_800E44AC(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E4520(uint32 argument, uint32 context);

uint32 sub_800E431C(uint32 actor_address);

uint32 sub_800E2E7C(uint32 actor_address);

uint32 sub_800E2F7C(uint32 unused_argument, uint32 unused_context);

uint32 sub_800DF31C(uint32 argument, uint32 context);

uint32 sub_800DE730(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E4868(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E4938(uint32 argument, uint32 context);

uint32 sub_800E46B8(uint32 actor_address);

uint32 sub_800E47B4(uint32 actor_address);

uint32 sub_800E473C(uint32 actor_address);

uint32 sub_800E1E0C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E215C(uint32 argument, uint32 context);

uint32 sub_800E1D64(uint32 actor_address);

uint32 sub_800E2560(uint32 object_address, uint32 resource, uint32 flags);

uint32 sub_800E2664(uint32 resource, uint32 model_context);

uint32 sub_800E1DAC(uint32 actor_address);

uint32 sub_800E244C(uint32 actor_address);

uint32 sub_800E1A6C(uint32 actor_address);

uint32 sub_800E25C8(uint32 resource, uint32 model_context, uint32 flags);

uint32 sub_800DA0F0(uint32 actor_address);

uint32 sub_800C8E38(uint32 actor_address, uint32 incoming_result);

uint32 sub_800C8488(uint32 actor_address);

uint32 sub_800C86A8(uint32 actor_address);

#endif
