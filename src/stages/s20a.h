#ifndef S20A_H
#define S20A_H

#include "../common.h"

uint32 sub_800CA2A8(uint32 option);
uint32 sub_800CA2CC(uint32 option, uint32 default_value);
uint32 sub_800CA314(uint32 option);
uint32 sub_800CA338(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800CA3B8(uint32 option, uint32 vector_address);
uint32 sub_800CA3E8(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800CA4D8(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800CA798(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800C9FEC(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800C9D60(uint32 actor_address);
uint32 sub_800CA118(uint32 flags, uint32 duration);
uint32 sub_800CA1B8(uint32 message_id);
sint32 sub_800CAEF0(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800CB1BC(uint32 time_value, uint32 enable_value);
uint32 sub_800CB268(uint32 message_id);
uint32 sub_800CAB20(uint32 actor_address);
uint32 sub_800C785C(uint32 unused_parameter, uint32 vector_address);
sint32 sub_800C78B4(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800C7D58(uint32 argument, uint32 context);
uint32 sub_800C7824(uint32 actor_address, uint32 incoming_result);
uint32 sub_800C7358(uint32 actor_address);

uint32 sub_800CB64C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CB8B0(uint32 argument, uint32 context);

#endif
