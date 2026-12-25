#ifndef ENDING_H
#define ENDING_H

#include "../common.h"

uint32 sub_800CBA8C(uint32 option);
uint32 sub_800CBAB0(uint32 option, uint32 default_value);
uint32 sub_800CBAF8(uint32 option);
uint32 sub_800CBB1C(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800CBB9C(uint32 option, uint32 vector_address);
uint32 sub_800CBBCC(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800CBCBC(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800CBF7C(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800CB7D0(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800CB544(uint32 actor_address);
uint32 sub_800CB8FC(uint32 flags, uint32 duration);
uint32 sub_800CB99C(uint32 message_id);
sint32 sub_800CC6D4(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800CC9A0(uint32 time_value, uint32 enable_value);
uint32 sub_800CCA4C(uint32 message_id);
uint32 sub_800CC304(uint32 actor_address);

uint32 sub_800CD46C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CD6D0(uint32 argument, uint32 context);

uint32 sub_800CCEA0(uint32 actor_address);

uint32 sub_800CCF94(uint32 actor_address);

#endif
