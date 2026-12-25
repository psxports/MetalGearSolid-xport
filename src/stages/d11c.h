#ifndef D11C_H
#define D11C_H

#include "../common.h"

uint32 sub_800C7BC0(uint32 option);
uint32 sub_800C7BE4(uint32 option, uint32 default_value);
uint32 sub_800C7C2C(uint32 option);
uint32 sub_800C7C50(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800C7CD0(uint32 option, uint32 vector_address);
uint32 sub_800C7D00(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800C7DB0(void);
uint32 sub_800C7DF0(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800C80B0(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800C86C4(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800C8438(uint32 actor_address);
uint32 sub_800C87F0(uint32 flags, uint32 duration);
uint32 sub_800C8890(uint32 message_id);
sint32 sub_800C8D0C(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800C8FD8(uint32 time_value, uint32 enable_value);
uint32 sub_800C9084(uint32 message_id);
uint32 sub_800C893C(uint32 actor_address);

#endif
