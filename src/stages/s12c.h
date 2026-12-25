#ifndef S12C_H
#define S12C_H

#include "../common.h"

uint32 sub_800D6FBC(uint32 option);
uint32 sub_800D6FE0(uint32 option, uint32 default_value);
uint32 sub_800D7028(uint32 option);
uint32 sub_800D704C(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800D70CC(uint32 option, uint32 vector_address);
uint32 sub_800D70FC(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800D71EC(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800D74AC(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800DA084(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800D9DF8(uint32 actor_address);
uint32 sub_800DA1B0(uint32 flags, uint32 duration);
uint32 sub_800DA250(uint32 message_id);
sint32 sub_800DAF0C(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800DB1D8(uint32 time_value, uint32 enable_value);
uint32 sub_800DB284(uint32 message_id);
uint32 sub_800DAB3C(uint32 actor_address);
uint32 sub_800C9560(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800CC5D0(uint32 unused_parameter, uint32 vector_address);

uint32 sub_800DB3B0(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DB4C0(uint32 argument, uint32 context);

uint32 sub_800DBAC8(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DBB3C(uint32 argument, uint32 context);

uint32 sub_800DB938(uint32 actor_address);

uint32 sub_800DBE84(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DBF54(uint32 argument, uint32 context);

uint32 sub_800DBCD4(uint32 actor_address);

uint32 sub_800DBDD0(uint32 actor_address);

uint32 sub_800DBD58(uint32 actor_address);

uint32 sub_800DA7B8(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DA838(uint32 argument, uint32 context);

uint32 sub_800DA8CC(uint32 incoming_result);

uint32 sub_800D6E08(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D6EE4(uint32 argument, uint32 context);

uint32 sub_800D7834(uint32 start, uint32 extent);

uint32 sub_800C8DF8(uint32 actor_address);

#endif
