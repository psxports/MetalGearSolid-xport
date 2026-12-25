#ifndef D18A_H
#define D18A_H

#include "../common.h"

uint32 sub_800DA30C(uint32 option);
uint32 sub_800DA330(uint32 option, uint32 default_value);
uint32 sub_800DA378(uint32 option);
uint32 sub_800DA39C(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800DA41C(uint32 option, uint32 vector_address);
uint32 sub_800DA44C(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800DA53C(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800DA7FC(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800DA050(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800D9DC4(uint32 actor_address);
uint32 sub_800DA17C(uint32 flags, uint32 duration);
uint32 sub_800DA21C(uint32 message_id);
sint32 sub_800DAF54(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800DB220(uint32 time_value, uint32 enable_value);
uint32 sub_800DB2CC(uint32 message_id);
uint32 sub_800DAB84(uint32 actor_address);
uint32 sub_800D7F80(uint32 unused_parameter, uint32 vector_address);

uint32 sub_800CB050(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CB330(uint32 argument, uint32 context);

uint32 sub_800CB528(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CB630(uint32 argument, uint32 context);

uint32 sub_800C995C(uint32 actor_address);

#endif
