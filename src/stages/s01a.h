#ifndef S01A_H
#define S01A_H

#include "../common.h"

uint32 sub_800E30D0(uint32 option);
uint32 sub_800E30F4(uint32 option, uint32 default_value);
uint32 sub_800E313C(uint32 option);
uint32 sub_800E3160(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800E31E0(uint32 option, uint32 vector_address);
uint32 sub_800D6D74(void);
uint32 sub_800E3210(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800E32C0(void);
uint32 sub_800E3300(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800E35C0(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800E4BC0(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800E4934(uint32 actor_address);
uint32 sub_800E4CEC(uint32 flags, uint32 duration);
uint32 sub_800E4D8C(uint32 message_id);
sint32 sub_800E5208(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800E54D4(uint32 time_value, uint32 enable_value);
uint32 sub_800E5580(uint32 message_id);
uint32 sub_800E4E38(uint32 actor_address);
uint32 sub_800D7C40(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800E1E04(uint32 unused_parameter, uint32 vector_address);

void sub_800C7250(uint32 actor_address);

uint32 sub_800D4240(uint32 value, uint32 incoming_result);

uint32 sub_800DFC64(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DFF44(uint32 argument, uint32 context);

uint32 sub_800DEDF0(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DEEF8(uint32 argument, uint32 context);

uint32 sub_800E56AC(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E57BC(uint32 argument, uint32 context);

uint32 sub_800DD808(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DD994(uint32 argument, uint32 context);

uint32 sub_800E6F1C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E6F90(uint32 argument, uint32 context);

uint32 sub_800E6D8C(uint32 actor_address);

uint32 sub_800E63CC(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E6450(uint32 argument, uint32 context);

uint32 sub_80034898(uint32 vector_address, sint32 effect, uint32 mode);

uint32 sub_80034AA0(uint32 vector_address, sint32 effect, sint32 range);

uint32 sub_800E6220(uint32 actor_address);

uint32 sub_800E472C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E48A0(uint32 argument, uint32 context);

uint32 sub_800E72D8(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E73A8(uint32 argument, uint32 context);

uint32 sub_800E7128(uint32 actor_address);

uint32 sub_800E7224(uint32 actor_address);

uint32 sub_800E71AC(uint32 actor_address);

uint32 sub_800DE724(uint32 actor_address);

uint32 sub_800C9D7C(uint32 actor_address, uint32 incoming_result);

uint32 sub_800C93CC(uint32 actor_address);

uint32 sub_800C95EC(uint32 actor_address);

#endif
