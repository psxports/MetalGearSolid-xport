#ifndef VR10_H
#define VR10_H

#include "../common.h"

uint32 sub_800DE3AC(uint32 option);
uint32 sub_800DE3D0(uint32 option, uint32 default_value);
uint32 sub_800DE418(uint32 option);
uint32 sub_800DE43C(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800DE4BC(uint32 option, uint32 vector_address);
uint32 sub_800D48E8(void);
uint32 sub_800DE4EC(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800DE5DC(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800DE89C(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800DF3F0(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800DF164(uint32 actor_address);
uint32 sub_800DF51C(uint32 flags, uint32 duration);
uint32 sub_800DF5BC(uint32 message_id);
uint32 sub_800D57B4(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800DB750(uint32 unused_parameter, uint32 vector_address);

void sub_800E8158(uint32 actor_address);

uint32 sub_800D1DB4(uint32 value, uint32 incoming_result);

uint32 sub_800DB5B4(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DB6BC(uint32 argument, uint32 context);

uint32 sub_800DA7A8(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DA934(uint32 argument, uint32 context);

uint32 sub_800DEF5C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DF0D0(uint32 argument, uint32 context);

uint32 sub_800DAEE8(uint32 actor_address);

uint32 sub_800C78F0(uint32 actor_address, uint32 incoming_result);

uint32 sub_800C6F40(uint32 actor_address);

uint32 sub_800C7160(uint32 actor_address);

uint32 sub_800E6A30(void);

uint64 sub_800E8524(uint32 actor_address);

uint32 sub_800E8BB0(uint32 owner_address, uint32 script_address);
uint32 sub_800E8A3C(uint32 actor_address, uint32 script_address);

uint32 sub_800E163C(uint32 actor_address);

uint32 sub_800E1738(uint32 actor_address);

uint32 sub_800E19EC(uint32 actor_address);

uint32 sub_800E1BBC(uint32 actor_address);

uint32 sub_800E1D48(uint32 actor_address);

uint32 sub_800E1F1C(uint32 actor_address, uint32 script_address);

uint32 sub_800E2154(uint32 unused_argument, uint32 script_address);

uint32 sub_800E398C(uint32 actor_address, uint32 script_address);

uint32 sub_800E3AA4(uint32 unused_argument, uint32 script_address);

uint32 sub_800E6EDC(uint32 current_address, uint32 target_address, uint32 packets_address, uint32 panel_address);

uint32 sub_800DC430(uint32 actor_address, uint32 position_address, uint32 parameter, uint32 mode);

uint32 sub_800DC770(uint32 position_address, uint32 parameter, uint32 mode);

#endif
