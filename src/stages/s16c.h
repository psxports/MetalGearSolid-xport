#ifndef S16C_H
#define S16C_H

#include "../common.h"

uint32 sub_800DD57C(uint32 option);
uint32 sub_800DD5A0(uint32 option, uint32 default_value);
uint32 sub_800DD5E8(uint32 option);
uint32 sub_800DD60C(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800DD68C(uint32 option, uint32 vector_address);
uint32 sub_800D39B0(void);
uint32 sub_800DD6BC(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800DD76C(void);
uint32 sub_800DD7AC(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800DDA6C(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800DEB2C(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800DE8A0(uint32 actor_address);
uint32 sub_800DEC58(uint32 flags, uint32 duration);
uint32 sub_800DECF8(uint32 message_id);
sint32 sub_800DF174(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800DF440(uint32 time_value, uint32 enable_value);
uint32 sub_800DF4EC(uint32 message_id);
uint32 sub_800DEDA4(uint32 actor_address);
uint32 sub_800D487C(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800DB814(uint32 unused_parameter, uint32 vector_address);
sint32 sub_800DB86C(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800DBD10(uint32 argument, uint32 context);
uint32 sub_800DB310(uint32 actor_address);

uint32 sub_800D0E7C(uint32 value, uint32 incoming_result);

uint32 sub_800D91A0(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D9480(uint32 argument, uint32 context);

uint32 sub_800D832C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D8434(uint32 argument, uint32 context);

uint32 sub_800DF618(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DF728(uint32 argument, uint32 context);

uint32 sub_800D7208(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D7394(uint32 argument, uint32 context);

uint32 sub_800D7C60(uint32 actor_address);

uint32 sub_800C685C(uint32 actor_address, uint32 incoming_result);

uint32 sub_800C5EAC(uint32 actor_address);

#endif
