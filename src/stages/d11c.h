#ifndef D11C_H
#define D11C_H

#include "../common.h"

uint32 sub_800C7BC0(uint32 option);
uint32 sub_800C7BE4(uint32 option, uint32 default_value);
uint32 sub_800C7C2C(uint32 option);
uint32 sub_800C7C50(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800C7CD0(uint32 option, uint32 vector_address);
uint32 sub_800C7D00(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800C7DB0(void);
uint32 sub_800C7DF0(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800C80B0(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800C86C4(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800C8438(uint32 actor_address);
uint32 sub_800C87F0(uint32 flags, uint32 duration);
uint32 sub_800C8890(uint32 message_id);
sint32 sub_800C8D0C(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800C8FD8(uint32 time_value, uint32 enable_value);
uint32 sub_800C9084(uint32 message_id);
uint32 sub_800C893C(uint32 actor_address);

uint32 sub_800C6404(uint32 actor_address);

uint32 sub_800C6538(uint32 actor_address);

uint32 sub_800C65FC(uint32 actor_address);

uint32 sub_800C6654(uint32 actor_address);

uint32 sub_800C669C(uint32 actor_address, XportMemoryRef position_ref, XportMemoryRef rotation_ref, sint32 mode, uint32 context);

uint32 sub_800C75E8(uint32 actor_address, uint32 unused_first, uint32 unused_second);
uint32 sub_800C76B0(uint32 first_argument, uint32 second_argument);

uint32 sub_800C60D0(uint32 actor_address, uint32 second_argument, uint32 first_argument, uint32 columns, uint32 rows);
uint32 sub_800C6310(uint32 first_argument, uint32 second_argument);

uint32 sub_800C5C2C(uint32 actor_address, uint32 identifier);

uint32 sub_800C5CB0(uint32 actor_address, uint32 identifier);

static uint32 sub_800C5F50(uint32 actor_address);
uint32 sub_800C5CEC(uint32 actor_address);
uint32 sub_800C5DBC(uint32 actor_address);

uint32 sub_800C59D4(uint32 actor_address, uint32 identifier);

uint32 sub_800C6AE8(uint32 actor_address);
uint32 sub_800C6D18(uint32 actor_address);
uint32 sub_800C6DD0(uint32 actor_address);

uint32 sub_800C6E98(uint32 actor_address, uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue);

static uint32 sub_800C70DC(uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue, uint32 unused_argument);

static uint32 sub_800C785C(uint32 actor_address);
uint32 sub_800C71E8(uint32 actor_address, uint32 packet_address);

uint32 sub_800C7750(uint32 source_address, uint32 value, uint32 mode);


#endif
