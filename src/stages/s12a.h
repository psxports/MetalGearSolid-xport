#ifndef S12A_H
#define S12A_H

#include "../common.h"

uint32 sub_800D7DE4(uint32 option);
uint32 sub_800D7E08(uint32 option, uint32 default_value);
uint32 sub_800D7E50(uint32 option);
uint32 sub_800D7E74(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800D7EF4(uint32 option, uint32 vector_address);
uint32 sub_800D8014(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800D82D4(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800DAEAC(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800DAFD8(uint32 flags, uint32 duration);
uint32 sub_800DB078(uint32 message_id);
sint32 sub_800DC060(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800DC32C(uint32 time_value, uint32 enable_value);
uint32 sub_800DC3D8(uint32 message_id);
uint32 sub_800CBFB0(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800D0334(uint32 unused_parameter, uint32 vector_address);

uint32 sub_800DC504(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DC614(uint32 argument, uint32 context);

uint32 sub_800DC9E0(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DCC44(uint32 argument, uint32 context);

uint32 sub_800DBAFC(uint32 actor_address);

uint32 sub_800DBBFC(uint32 unused_argument, uint32 unused_context);

uint32 sub_800DCF8C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DD05C(uint32 argument, uint32 context);

uint32 sub_800DCDDC(uint32 actor_address);

uint32 sub_800DCED8(uint32 actor_address);

uint32 sub_800DB5E0(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DB660(uint32 argument, uint32 context);

uint32 sub_800CBC10(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CBD1C(uint32 argument, uint32 context);

uint32 sub_800D7C30(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D7D0C(uint32 argument, uint32 context);

uint32 sub_800D865C(uint32 start, uint32 extent);

uint32 sub_800CB22C(uint32 actor_address);

#endif
