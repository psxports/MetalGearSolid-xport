#ifndef S18A_H
#define S18A_H

#include "../common.h"

uint32 sub_800E4878(uint32 option);
uint32 sub_800E489C(uint32 option, uint32 default_value);
uint32 sub_800E48E4(uint32 option);
uint32 sub_800E4908(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800E4988(uint32 option, uint32 vector_address);
uint32 sub_800C9858(void);
uint32 sub_800E49B8(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800E4AA8(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800E4D68(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800E45BC(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800E4330(uint32 actor_address);
uint32 sub_800E46E8(uint32 flags, uint32 duration);
uint32 sub_800E4788(uint32 message_id);
sint32 sub_800E54C0(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800E578C(uint32 time_value, uint32 enable_value);
uint32 sub_800E5838(uint32 message_id);
uint32 sub_800E50F0(uint32 actor_address);
uint32 sub_800E2A38(uint32 unused_parameter, uint32 vector_address);

uint32 sub_800C9868(uint32 value, uint32 incoming_result);

uint32 sub_800D5B08(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D5DE8(uint32 argument, uint32 context);

uint32 sub_800D5FE0(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D60E8(uint32 argument, uint32 context);

uint32 sub_800C711C(uint32 actor_address);

#endif
