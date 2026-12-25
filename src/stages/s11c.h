#ifndef S11C_H
#define S11C_H

#include "../common.h"

uint32 sub_800CC610(uint32 option);
uint32 sub_800CC634(uint32 option, uint32 default_value);
uint32 sub_800CC67C(uint32 option);
uint32 sub_800CC6A0(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800CC720(uint32 option, uint32 vector_address);
uint32 sub_800CC750(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800CC800(void);
uint32 sub_800CC840(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800CCB00(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800D39B4(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800D3728(uint32 actor_address);
uint32 sub_800D3AE0(uint32 flags, uint32 duration);
uint32 sub_800D3B80(uint32 message_id);
sint32 sub_800D3FFC(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800D42C8(uint32 time_value, uint32 enable_value);
uint32 sub_800D4374(uint32 message_id);
uint32 sub_800D3C2C(uint32 actor_address);
uint32 sub_800C8D0C(uint32 unused_parameter, uint32 vector_address);

uint32 sub_800D44A0(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D45B0(uint32 argument, uint32 context);

uint32 sub_800D47D4(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D4848(uint32 argument, uint32 context);

uint32 sub_800D4644(uint32 actor_address);

uint32 sub_800D3520(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D3694(uint32 argument, uint32 context);

uint32 sub_800D4B90(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D4C60(uint32 argument, uint32 context);

uint32 sub_800D49E0(uint32 actor_address);

uint32 sub_800D4ADC(uint32 actor_address);

uint32 sub_800D4A64(uint32 actor_address);

uint32 sub_800D07DC(uint32 resource, uint32 model_context, uint32 flags);

uint32 sub_800D0878(uint32 resource, uint32 model_context);

uint32 sub_800D0AB4(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D0B90(uint32 argument, uint32 context);

uint32 sub_800D0C24(uint32 start, uint32 extent);

uint32 sub_800C85A4(uint32 actor_address);

uint32 sub_800D50B4(uint32 argument, uint32 context);

uint32 sub_800D4FBC(uint32 actor_address, uint32 argument, uint32 context);

#endif
