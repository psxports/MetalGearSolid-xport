#ifndef S19B_H
#define S19B_H

#include "../common.h"

uint32 sub_800CD1DC(uint32 option);
uint32 sub_800CD200(uint32 option, uint32 default_value);
uint32 sub_800CD248(uint32 option);
uint32 sub_800CD26C(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800CD2EC(uint32 option, uint32 vector_address);
uint32 sub_800CD31C(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800CD40C(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800CD6CC(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800DDBE0(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800DD954(uint32 actor_address);
uint32 sub_800DDD0C(uint32 flags, uint32 duration);
uint32 sub_800DDDAC(uint32 message_id);
sint32 sub_800DE228(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800DE4F4(uint32 time_value, uint32 enable_value);
uint32 sub_800DE5A0(uint32 message_id);
uint32 sub_800DDE58(uint32 actor_address);

uint32 sub_800DF100(void);

uint32 sub_800DF114(void);

uint32 sub_800D3E08(uint32 value, uint32 incoming_result);

uint32 sub_800E0110(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E01E0(uint32 argument, uint32 context);

uint32 sub_800DFF60(uint32 actor_address);

uint32 sub_800E005C(uint32 actor_address);

uint32 sub_800DFFE4(uint32 actor_address);

uint32 sub_800D4DB0(uint32 resource, uint32 model_context, uint32 flags);

uint32 sub_800D4E4C(uint32 resource, uint32 model_context);

uint32 sub_800DF730(uint32 actor_address, uint32 argument);

uint32 sub_800DF7DC(uint32 argument, uint32 context);

uint32 sub_800DF058(void);

uint32 sub_800DF3F8(uint32 index);

uint32 sub_800DF5F0(uint32 actor_address);

uint32 sub_800DF0CC(void);

uint32 sub_800DF470(uint32 index, uint32 repeat);

uint32 sub_800DF138(void);

uint32 sub_800DF530(uint32 request_next);

uint32 sub_800DF5C4(void);

uint32 sub_800CDB14(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CDBF0(uint32 argument, uint32 context);

uint32 sub_800CDC84(uint32 start, uint32 extent);

uint32 sub_800DF710(uint32 incoming_result);

uint32 sub_800D36E0(void);

uint32 sub_800C6AB4(uint32 actor_address);

uint32 sub_800DE878(uint32 current_address, uint32 target_address);

uint32 sub_800DE898(uint32 current_address, uint32 target_address);

uint32 sub_800DE8B8(uint32 current_address, uint32 target_address);

uint32 sub_800DE8F8(uint32 current_address, uint32 target_address);

uint32 sub_800DE918(uint32 current_address, uint32 target_address);

uint32 sub_800CC3B0(uint32 actor_address, uint32 matrix_address, uint32 flags, uint32 duration);

uint32 sub_800CC448(uint32 matrix_address, uint32 flags, uint32 duration);

uint32 sub_800CCB7C(uint32 actor_address, uint32 matrix_address, uint32 flags, uint32 duration);

uint32 sub_800CCC0C(uint32 matrix_address, uint32 flags, uint32 duration);

uint32 sub_800D4BE0(uint32 actor_address, uint32 position_address, uint32 texture_hash);

uint32 sub_800D4D0C(uint32 position_address, uint32 texture_hash);

#endif
