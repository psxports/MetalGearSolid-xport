#ifndef D03A_H
#define D03A_H

#include "../common.h"

uint32 sub_800C877C(uint32 option);
uint32 sub_800C87A0(uint32 option, uint32 default_value);
uint32 sub_800C87E8(uint32 option);
uint32 sub_800C880C(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800C888C(uint32 option, uint32 vector_address);
uint32 sub_800C88BC(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800C896C(void);
uint32 sub_800C89AC(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800C8C6C(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800C9280(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800C8FF4(uint32 actor_address);
uint32 sub_800C93AC(uint32 flags, uint32 duration);
uint32 sub_800C944C(uint32 message_id);
sint32 sub_800C677C(uint32 actor_address, uint32 context);
sint32 sub_800C7134(uint32 actor_address, uint32 argument, uint32 context);
sint32 sub_800C98C8(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800C6AB8(uint32 unused_argument, uint32 script_address);
uint32 sub_800C75D8(uint32 argument, uint32 context);
uint32 sub_800C9B94(uint32 time_value, uint32 enable_value);
uint32 sub_800C9C40(uint32 message_id);
uint32 sub_800C94F8(uint32 actor_address);
uint32 sub_800C70DC(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800C70A4(uint32 actor_address, uint32 incoming_result);
uint32 sub_800C6BD8(uint32 actor_address);
uint32 sub_800C6DB0(uint32 actor_address);
uint32 sub_800C6180(uint32 unused_parameter, uint32 vector_address);

#endif
