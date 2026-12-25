#ifndef S02A_H
#define S02A_H

#include "../common.h"

uint32 sub_800DEF64(uint32 option);
uint32 sub_800DEF88(uint32 option, uint32 default_value);
uint32 sub_800DEFD0(uint32 option);
uint32 sub_800DEFF4(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800DF074(uint32 option, uint32 vector_address);
uint32 sub_800DF0A4(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800DF154(void);
uint32 sub_800DF194(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800DF454(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800E307C(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800E2DF0(uint32 actor_address);
uint32 sub_800E31A8(uint32 flags, uint32 duration);
uint32 sub_800E3248(uint32 message_id);
sint32 sub_800E36C4(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800E3990(uint32 time_value, uint32 enable_value);
uint32 sub_800E3A3C(uint32 message_id);
uint32 sub_800E32F4(uint32 actor_address);
uint32 sub_800D6FDC(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800DB264(uint32 unused_parameter, uint32 vector_address);

uint32 sub_800D35DC(uint32 value, uint32 incoming_result);

uint32 sub_800DB0B8(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DB1C0(uint32 argument, uint32 context);

uint32 sub_800E4078(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E4188(uint32 argument, uint32 context);

uint32 sub_800E4554(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E47B8(uint32 argument, uint32 context);

uint32 sub_800D9968(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D9AF4(uint32 argument, uint32 context);

uint32 sub_800DE780(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DE89C(uint32 argument, uint32 context);

uint32 sub_800DE414(uint32 vertices_address, uint32 count, uint32 context);

uint32 sub_800DBBCC(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DBCDC(uint32 argument, uint32 context);

uint32 sub_800DBAB0(uint32 actor_address);



uint32 sub_800E509C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E516C(uint32 argument, uint32 context);

uint32 sub_800E4EEC(uint32 actor_address);

uint32 sub_800E4FE8(uint32 actor_address);

uint32 sub_800E4F70(uint32 actor_address);

uint32 sub_800DDA00(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DDCB8(uint32 argument, uint32 context);

uint32 sub_800DD594(uint32 actor_address);

uint32 sub_800DD954(uint32 actor_address);

uint32 sub_800DA9EC(uint32 actor_address);

uint32 sub_800C8FBC(uint32 actor_address, uint32 incoming_result);

uint32 sub_800C860C(uint32 actor_address);

uint32 sub_800C882C(uint32 actor_address);

#endif
