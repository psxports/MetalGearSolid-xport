#ifndef S03E_H
#define S03E_H

#include "../common.h"

uint32 sub_800CD154(uint32 option);
uint32 sub_800CD178(uint32 option, uint32 default_value);
uint32 sub_800CD1C0(uint32 option);
uint32 sub_800CD1E4(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800CD264(uint32 option, uint32 vector_address);
uint32 sub_800CD294(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800CD384(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800CD644(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800CDC58(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800CD9CC(uint32 actor_address);
uint32 sub_800CDD84(uint32 flags, uint32 duration);
uint32 sub_800CDE24(uint32 message_id);
sint32 sub_800CE2A0(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800CE56C(uint32 time_value, uint32 enable_value);
uint32 sub_800CE618(uint32 message_id);
uint32 sub_800CDED0(uint32 actor_address);
uint32 sub_800C8EE8(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800C9AA4(uint32 unused_parameter, uint32 vector_address);

uint32 sub_800CE978(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CEA48(uint32 argument, uint32 context);

uint32 sub_800CE7C8(uint32 actor_address);

uint32 sub_800CE8C4(uint32 actor_address);

uint32 sub_800CE84C(uint32 actor_address);

uint32 sub_800C8980(uint32 actor_address);

#endif
