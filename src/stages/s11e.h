#ifndef S11E_H
#define S11E_H

#include "../common.h"

uint32 sub_800DE724(uint32 option);
uint32 sub_800DE748(uint32 option, uint32 default_value);
uint32 sub_800DE790(uint32 option);
uint32 sub_800DE7B4(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800DE834(uint32 option, uint32 vector_address);
uint32 sub_800D45C4(void);
uint32 sub_800DE864(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800DE914(void);
uint32 sub_800DE954(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800DEC14(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800E0668(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800E03DC(uint32 actor_address);
uint32 sub_800E0794(uint32 flags, uint32 duration);
uint32 sub_800E0834(uint32 message_id);
sint32 sub_800E0CB0(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800E0F7C(uint32 time_value, uint32 enable_value);
uint32 sub_800E1028(uint32 message_id);
uint32 sub_800E08E0(uint32 actor_address);

uint32 sub_800D1A90(uint32 value, uint32 incoming_result);

uint32 sub_800DCA14(uint32 value, uint32 incoming_result);

uint32 sub_800D60B0(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D61B8(uint32 argument, uint32 context);

uint32 sub_800D5744(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D58D0(uint32 argument, uint32 context);

uint32 sub_800E1264(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E12D8(uint32 argument, uint32 context);

uint32 sub_800E10D4(uint32 actor_address);

uint32 sub_800E1620(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E16F0(uint32 argument, uint32 context);

uint32 sub_800E1470(uint32 actor_address);

uint32 sub_800E156C(uint32 actor_address);

uint32 sub_800E14F4(uint32 actor_address);

uint32 sub_800D59E4(uint32 actor_address);

uint32 sub_800C7470(uint32 actor_address, uint32 incoming_result);

uint32 sub_800DB990(uint32 actor_address);

uint32 sub_800DC478(uint32 actor_address);

uint32 sub_800C6AC0(uint32 actor_address);

uint32 sub_800C6CE0(uint32 actor_address);

#endif
