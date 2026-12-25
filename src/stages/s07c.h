#ifndef S07C_H
#define S07C_H

#include "../common.h"

uint32 sub_800D358C(uint32 option);
uint32 sub_800D35B0(uint32 option, uint32 default_value);
uint32 sub_800D35F8(uint32 option);
uint32 sub_800D361C(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800D369C(uint32 option, uint32 vector_address);
uint32 sub_800D36CC(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800D377C(void);
uint32 sub_800D37BC(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800D3A7C(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800D58F0(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800D5664(uint32 actor_address);
uint32 sub_800D5A1C(uint32 flags, uint32 duration);
uint32 sub_800D5ABC(uint32 message_id);
sint32 sub_800D6794(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800D6A60(uint32 time_value, uint32 enable_value);
uint32 sub_800D6B0C(uint32 message_id);
uint32 sub_800D63C4(uint32 actor_address);

uint32 sub_800D6C38(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D6D48(uint32 argument, uint32 context);

uint32 sub_800D7114(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D7378(uint32 argument, uint32 context);

uint32 sub_800D5B68(uint32 record_address, uint32 x, uint32 y, uint32 first_texture, uint32 second_texture);

uint32 sub_800D6028(uint32 actor_address, uint32 unused_argument, uint32 unused_context);

uint32 sub_800D614C(uint32 argument, uint32 context);

uint32 sub_800D5D4C(uint32 ordering_table, uint32 record_address);

uint32 sub_800D5F3C(uint32 actor_address);

uint32 sub_800D61E0(uint32 actor_address);

uint32 sub_800D6278(uint32 x, uint32 y, uint32 delay, uint32 duration, uint32 first_texture, uint32 second_texture);

uint32 sub_800D639C(uint32 x, uint32 y, uint32 delay, uint32 duration, uint32 texture);

uint32 sub_800C8E9C(uint32 actor_address);

uint32 sub_800C9CF4(uint32 actor_address, uint32 incoming_result);

uint32 sub_800D51D0(uint32 actor_address, uint32 argument, uint32 context);

#endif
