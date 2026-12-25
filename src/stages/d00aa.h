#ifndef D00AA_H
#define D00AA_H

#include "../common.h"

uint32 sub_800DFE30(uint32 option);
uint32 sub_800C6208(uint32 actor_address);
uint32 sub_800C6428(uint32 actor_address);
uint32 sub_800C6BB8(uint32 actor_address, uint32 incoming_result);
void sub_800D107C(uint32 value);
uint32 sub_800D3BB0(void);
uint32 sub_800D4D30(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800D4EBC(uint32 argument, uint32 context);
uint32 sub_800D5238(uint32 actor_address);
uint32 sub_800D5354(uint32 actor_address);
uint32 sub_800D64A8(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800D65B0(uint32 argument, uint32 context);
uint32 sub_800D9A34(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800DA620(uint32 argument, uint32 context);
uint32 sub_800DB150(uint32 argument, uint32 context);
uint32 sub_800DCFC4(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800DD0E0(uint32 argument, uint32 context);
uint32 sub_800DF0B8(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800DF744(uint32 argument, uint32 context);
uint32 sub_800E0020(void);
uint32 sub_800E1D30(uint32 actor_address, uint32 unused_argument, uint32 unused_context);
uint32 sub_800E1E54(uint32 argument, uint32 context);
uint32 sub_800DFE54(uint32 option, uint32 default_value);
uint32 sub_800DFE9C(uint32 option);
uint32 sub_800DFEC0(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800DFF40(uint32 option, uint32 vector_address);
uint32 sub_800E0320(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
uint32 sub_800DFF70(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800E0060(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800E136C(uint32 actor_address);
sint32 sub_800E15F8(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800E1724(uint32 flags, uint32 duration);
uint32 sub_800E17C4(uint32 message_id);
uint32 sub_800E2768(uint32 time_value, uint32 enable_value);
uint32 sub_800E2814(uint32 message_id);
sint32 sub_800E249C(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800E20CC(uint32 actor_address);
uint32 sub_800C6030(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800D6710(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800D8AA4(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800DAC54(uint32 unused_parameter, uint32 vector_address);
sint32 sub_800DACAC(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800DAC1C(uint32 actor_address, uint32 incoming_result);
uint32 sub_800DA750(uint32 actor_address);

uint32 sub_800E1870(uint32 record_address, uint32 x, uint32 y, uint32 first_texture, uint32 second_texture);

uint32 sub_800E1A54(uint32 ordering_table, uint32 record_address);

uint32 sub_800E1C44(uint32 actor_address);

uint32 sub_800E1EE8(uint32 actor_address);

uint32 sub_800E1F80(uint32 x, uint32 y, uint32 delay, uint32 duration, uint32 first_texture, uint32 second_texture);

uint32 sub_800E20A4(uint32 x, uint32 y, uint32 delay, uint32 duration, uint32 texture);

uint32 sub_800DCC58(uint32 vertices_address, uint32 count, uint32 context);

uint32 sub_800E06A8(uint32 resource, uint32 model_context, uint32 flags);

uint32 sub_800E0744(uint32 resource, uint32 model_context);

#endif
