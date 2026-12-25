#ifndef S15A_H
#define S15A_H

#include "../common.h"

uint32 sub_800D7C68(uint32 option);
uint32 sub_800D7C8C(uint32 option, uint32 default_value);
uint32 sub_800D7CD4(uint32 option);
uint32 sub_800D7CF8(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800D7D78(uint32 option, uint32 vector_address);
uint32 sub_800D7DA8(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800D7E58(void);
uint32 sub_800D7E98(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800D8158(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800D8984(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800D86F8(uint32 actor_address);
uint32 sub_800D8AB0(uint32 flags, uint32 duration);
uint32 sub_800D8B50(uint32 message_id);
sint32 sub_800D92F8(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800D95C4(uint32 time_value, uint32 enable_value);
uint32 sub_800D9670(uint32 message_id);
uint32 sub_800D8F28(uint32 actor_address);
uint32 sub_800C97B0(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800CA238(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800D5CC8(uint32 unused_parameter, uint32 vector_address);
sint32 sub_800CA290(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800CA734(uint32 argument, uint32 context);
uint32 sub_800CA200(uint32 actor_address, uint32 incoming_result);
uint32 sub_800C9D34(uint32 actor_address);

uint32 sub_800D979C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D98AC(uint32 argument, uint32 context);

uint32 sub_800D9C78(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D9EDC(uint32 argument, uint32 context);

uint32 sub_800D8D94(uint32 actor_address);

uint32 sub_800D8E94(uint32 unused_argument, uint32 unused_context);

uint32 sub_800DA868(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DA938(uint32 argument, uint32 context);

uint32 sub_800DA6B8(uint32 actor_address);

uint32 sub_800DA7B4(uint32 actor_address);

uint32 sub_800DA73C(uint32 actor_address);

uint32 sub_800D84E0(uint32 resource, uint32 model_context, uint32 flags);

uint32 sub_800D857C(uint32 resource, uint32 model_context);

uint32 sub_800C8A2C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800C8B38(uint32 argument, uint32 context);

uint32 sub_800C8048(uint32 actor_address);

uint32 sub_800DAD8C(uint32 argument, uint32 context);

uint32 sub_800DAC94(uint32 actor_address, uint32 argument, uint32 context);

#endif
