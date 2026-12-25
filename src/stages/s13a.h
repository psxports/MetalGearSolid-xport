#ifndef S13A_H
#define S13A_H

#include "../common.h"

uint32 sub_800E11C0(uint32 option);
uint32 sub_800E11E4(uint32 option, uint32 default_value);
uint32 sub_800E122C(uint32 option);
uint32 sub_800E1250(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800E12D0(uint32 option, uint32 vector_address);
uint32 sub_800D4440(void);
uint32 sub_800E1300(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800E13F0(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800E16B0(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800E3104(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800E2E78(uint32 actor_address);
uint32 sub_800E3230(uint32 flags, uint32 duration);
uint32 sub_800E32D0(uint32 message_id);
uint32 sub_800D6D58(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800D8854(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800DA004(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800DBE14(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800DEB18(uint32 unused_parameter, uint32 vector_address);

uint32 sub_800D190C(uint32 value, uint32 incoming_result);

uint32 sub_800D6598(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D66A0(uint32 argument, uint32 context);

uint32 sub_800E33FC(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E350C(uint32 argument, uint32 context);

uint32 sub_800D55C0(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D574C(uint32 argument, uint32 context);

uint32 sub_800E3CCC(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E3D40(uint32 argument, uint32 context);

uint32 sub_800E3B3C(uint32 actor_address);

uint32 sub_800DBB80(uint32 argument, uint32 context);

uint32 sub_800DAF94(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E4088(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E4158(uint32 argument, uint32 context);

uint32 sub_800E3ED8(uint32 actor_address);

uint32 sub_800E3FD4(uint32 actor_address);

uint32 sub_800E3F5C(uint32 actor_address);

uint32 sub_800D5ECC(uint32 actor_address);

uint32 sub_800C72EC(uint32 actor_address, uint32 incoming_result);

uint32 sub_800C693C(uint32 actor_address);

uint32 sub_800E4844(uint32 actor_address, uint32 position_address, uint32 duration);

uint32 sub_800E48B8(uint32 argument, uint32 context);

#endif
