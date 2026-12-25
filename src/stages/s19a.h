#ifndef S19A_H
#define S19A_H

#include "../common.h"

uint32 sub_800DB81C(uint32 option);
uint32 sub_800DB840(uint32 option, uint32 default_value);
uint32 sub_800DB888(uint32 option);
uint32 sub_800DB8AC(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800DB92C(uint32 option, uint32 vector_address);
uint32 sub_800DB95C(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800DBA4C(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800DBD0C(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800DFDA4(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800DFB18(uint32 actor_address);
uint32 sub_800DFED0(uint32 flags, uint32 duration);
uint32 sub_800DFF70(uint32 message_id);
sint32 sub_800E03EC(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800E06B8(uint32 time_value, uint32 enable_value);
uint32 sub_800E0764(uint32 message_id);
uint32 sub_800E001C(uint32 actor_address);
uint32 sub_800C7B4C(uint32 unused_parameter, uint32 vector_address);

uint32 sub_800E08B8(void);

uint32 sub_800E08CC(void);

uint32 sub_800CD33C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CD61C(uint32 argument, uint32 context);

uint32 sub_800CD814(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CD91C(uint32 argument, uint32 context);

uint32 sub_800E11B8(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E122C(uint32 argument, uint32 context);

uint32 sub_800E1028(uint32 actor_address);

uint32 sub_800E1574(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E1644(uint32 argument, uint32 context);

uint32 sub_800E13C4(uint32 actor_address);

uint32 sub_800E14C0(uint32 actor_address);

uint32 sub_800E1448(uint32 actor_address);

uint32 sub_800DF900(uint32 resource, uint32 model_context, uint32 flags);

uint32 sub_800DF99C(uint32 resource, uint32 model_context);

uint32 sub_800E0EE8(uint32 actor_address, uint32 argument);

uint32 sub_800E0F94(uint32 argument, uint32 context);

uint32 sub_800E0810(void);

uint32 sub_800E0BB0(uint32 index);

uint32 sub_800E0DA8(uint32 actor_address);

uint32 sub_800E0884(void);

uint32 sub_800E0C28(uint32 index, uint32 repeat);

uint32 sub_800E08F0(void);

uint32 sub_800E0CE8(uint32 request_next);

uint32 sub_800E0D7C(void);

uint32 sub_800E0EC8(uint32 incoming_result);

uint32 sub_800CC0FC(uint32 actor_address);

uint32 sub_800DF6C4(uint32 actor_address);

uint32 sub_800DF754(uint32 actor_address, uint32 unused_argument, uint32 context);

uint32 sub_800DF804(uint32 argument, uint32 context);

uint32 sub_800DF898(uint32 object_address, uint32 hash, uint32 flags);

uint32 sub_800E17FC(uint32 actor_address, uint32 matrix_address, uint32 flags, uint32 duration);

uint32 sub_800E188C(uint32 matrix_address, uint32 flags, uint32 duration);

uint32 sub_800E1ADC(uint32 actor_address);

uint32 sub_800E2000(uint32 actor_address, uint32 matrix_address, uint32 flags, uint32 duration);

uint32 sub_800E2090(uint32 matrix_address, uint32 flags, uint32 duration);

#endif
