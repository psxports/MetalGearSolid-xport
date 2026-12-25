#ifndef D01A_H
#define D01A_H

#include "../common.h"

uint32 sub_800D08E8(uint32 option);
void sub_800CA138(uint32 value);
uint32 sub_800CEB68(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800CF754(uint32 argument, uint32 context);
uint32 sub_800D1C8C(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800D1EF0(uint32 argument, uint32 context);
uint32 sub_800D090C(uint32 option, uint32 default_value);
uint32 sub_800D0954(uint32 option);
uint32 sub_800D0978(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800D09F8(uint32 option, uint32 vector_address);
uint32 sub_800D0DD8(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
uint32 sub_800D0A28(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800D0B18(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800D03A0(uint32 actor_address);
sint32 sub_800D062C(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800D0758(uint32 flags, uint32 duration);
uint32 sub_800D07F8(uint32 message_id);
uint32 sub_800D17FC(uint32 time_value, uint32 enable_value);
uint32 sub_800D18A8(uint32 message_id);
uint32 sub_800CD09C(uint32 actor_address);
uint32 sub_800CD1B8(uint32 actor_address);
sint32 sub_800D1530(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800D1160(uint32 actor_address);
uint32 sub_800C6D94(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800CDBD8(uint32 unused_parameter, uint32 vector_address);

#endif
