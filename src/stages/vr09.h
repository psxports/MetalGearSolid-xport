#ifndef VR09_H
#define VR09_H

#include "../common.h"

uint32 sub_800DBC1C(uint32 option);
uint32 sub_800DBC40(uint32 option, uint32 default_value);
uint32 sub_800DBC88(uint32 option);
uint32 sub_800DBCAC(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800DBD2C(uint32 option, uint32 vector_address);
uint32 sub_800D47C0(void);
uint32 sub_800DBD5C(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800DBE4C(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800DC10C(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800DCC60(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800DC9D4(uint32 actor_address);
uint32 sub_800DCD8C(uint32 flags, uint32 duration);
uint32 sub_800DCE2C(uint32 message_id);
uint32 sub_800D568C(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800D8FC0(uint32 unused_parameter, uint32 vector_address);

void sub_800E4B34(uint32 actor_address);

uint32 sub_800D1C8C(uint32 value, uint32 incoming_result);

uint32 sub_800D8E24(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D8F2C(uint32 argument, uint32 context);

uint32 sub_800D8018(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D81A4(uint32 argument, uint32 context);

uint32 sub_800DC7CC(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DC940(uint32 argument, uint32 context);

uint32 sub_800D8758(uint32 actor_address);

uint32 sub_800C77C8(uint32 actor_address, uint32 incoming_result);

uint32 sub_800C6E18(uint32 actor_address);

uint32 sub_800C7038(uint32 actor_address);

uint32 sub_800E340C(void);

uint64 sub_800E4F00(uint32 actor_address);

uint32 sub_800E558C(uint32 owner_address, uint32 script_address);
uint32 sub_800E5418(uint32 actor_address, uint32 script_address);

uint32 sub_800DDEF0(uint32 actor_address, uint32 texture_hash, uint32 packet_address, uint32 x, uint32 y);

uint32 sub_800DE018(uint32 actor_address);

uint32 sub_800DE114(uint32 actor_address);

uint32 sub_800DE3C8(uint32 actor_address);

uint32 sub_800DE598(uint32 actor_address);

uint32 sub_800DE204(uint32 actor_address, uint32 script_address);

uint32 sub_800DE344(uint32 unused_argument, uint32 script_address);

uint32 sub_800E0368(uint32 actor_address, uint32 script_address);

uint32 sub_800E0480(uint32 unused_argument, uint32 script_address);

uint32 sub_800E38B8(uint32 current_address, uint32 target_address, uint32 packets_address, uint32 panel_address);

uint32 sub_800D9CA0(uint32 actor_address, uint32 position_address, uint32 parameter, uint32 mode);

uint32 sub_800D9FE0(uint32 position_address, uint32 parameter, uint32 mode);

#endif
