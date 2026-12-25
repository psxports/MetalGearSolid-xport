#ifndef S07A_H
#define S07A_H

#include "../common.h"

uint32 sub_800E2668(uint32 option);
uint32 sub_800E268C(uint32 option, uint32 default_value);
uint32 sub_800E26D4(uint32 option);
uint32 sub_800E26F8(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800E2778(uint32 option, uint32 vector_address);
uint32 sub_800E27A8(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800E2898(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800E2B58(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800E4AE4(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800E4858(uint32 actor_address);
uint32 sub_800E4C10(uint32 flags, uint32 duration);
uint32 sub_800E4CB0(uint32 message_id);
sint32 sub_800E512C(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800E53F8(uint32 time_value, uint32 enable_value);
uint32 sub_800E54A4(uint32 message_id);
uint32 sub_800E4D5C(uint32 actor_address);

uint32 sub_800D3144(uint32 value, uint32 incoming_result);

uint32 sub_800D7DD0(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D7ED8(uint32 argument, uint32 context);

uint32 sub_800E55D0(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E56E0(uint32 argument, uint32 context);

uint32 sub_800D6DF8(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D6F84(uint32 argument, uint32 context);

uint32 sub_800E5A28(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E5AF8(uint32 argument, uint32 context);

uint32 sub_800E5878(uint32 actor_address);

uint32 sub_800E5974(uint32 actor_address);

uint32 sub_800E58FC(uint32 actor_address);

uint32 sub_800D7704(uint32 actor_address);

uint32 sub_800C8B24(uint32 actor_address, uint32 incoming_result);

uint32 sub_800D8A2C(uint32 actor_address, uint32 incoming_result);

uint32 sub_800C8174(uint32 actor_address);

uint32 sub_800C8394(uint32 actor_address);

uint32 sub_800D7F6C(uint32 actor_address);

uint32 sub_800E43C4(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E442C(uint32 argument, uint32 context);

#endif
