#ifndef S09A_H
#define S09A_H

#include "../common.h"

uint32 sub_800E15B0(uint32 option);
uint32 sub_800E15D4(uint32 option, uint32 default_value);
uint32 sub_800E161C(uint32 option);
uint32 sub_800E1640(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800E16C0(uint32 option, uint32 vector_address);
uint32 sub_800E16F0(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800E17A0(void);
uint32 sub_800E17E0(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800E1AA0(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800E20B4(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800E1E28(uint32 actor_address);
uint32 sub_800E21E0(uint32 flags, uint32 duration);
uint32 sub_800E2280(uint32 message_id);
sint32 sub_800E26FC(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800E29C8(uint32 time_value, uint32 enable_value);
uint32 sub_800E2A74(uint32 message_id);
uint32 sub_800E232C(uint32 actor_address);
uint32 sub_800D5798(uint32 unused_parameter, uint32 vector_address);

uint32 sub_800C9954(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800C9C34(uint32 argument, uint32 context);

uint32 sub_800C9E2C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800C9F34(uint32 argument, uint32 context);

uint32 sub_800E2BA0(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E2CB0(uint32 argument, uint32 context);

uint32 sub_800E0A28(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E0B44(uint32 argument, uint32 context);

uint32 sub_800E06BC(uint32 vertices_address, uint32 count, uint32 context);

uint32 sub_800C8714(uint32 actor_address);

uint32 sub_800CC618(uint32 actor_address, uint32 incoming_result);

#endif
