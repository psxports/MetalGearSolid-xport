#ifndef S00AA_H
#define S00AA_H

#include "../common.h"

uint32 sub_800DC934(uint32 option);
uint32 sub_800DC958(uint32 option, uint32 default_value);
uint32 sub_800DC9A0(uint32 option);
uint32 sub_800DC9C4(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800DCA44(uint32 option, uint32 vector_address);
uint32 sub_800D3DE4(void);
uint32 sub_800DCA74(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800DCB24(void);
uint32 sub_800DCB64(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800DCE24(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800E0810(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800E0584(uint32 actor_address);
uint32 sub_800E093C(uint32 flags, uint32 duration);
uint32 sub_800E09DC(uint32 message_id);
sint32 sub_800E16B4(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800E1980(uint32 time_value, uint32 enable_value);
uint32 sub_800E1A2C(uint32 message_id);
uint32 sub_800E12E4(uint32 actor_address);
uint32 sub_800C6264(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800D67B4(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800D7ED8(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800D8A80(uint32 unused_parameter, uint32 vector_address);

uint32 sub_800D12B0(uint32 value, uint32 incoming_result);

uint32 sub_800D654C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D6654(uint32 argument, uint32 context);

uint32 sub_800E2068(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E2178(uint32 argument, uint32 context);

uint32 sub_800D4F64(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D50F0(uint32 argument, uint32 context);

uint32 sub_800E2BFC(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E2C70(uint32 argument, uint32 context);

uint32 sub_800E2A6C(uint32 actor_address);

uint32 sub_800E0A88(uint32 record_address, uint32 x, uint32 y, uint32 first_texture, uint32 second_texture);

uint32 sub_800E0F48(uint32 actor_address, uint32 unused_argument, uint32 unused_context);

uint32 sub_800E106C(uint32 argument, uint32 context);

uint32 sub_800E0C6C(uint32 ordering_table, uint32 record_address);

uint32 sub_800E0E5C(uint32 actor_address);

uint32 sub_800E1100(uint32 actor_address);

uint32 sub_800E1198(uint32 x, uint32 y, uint32 delay, uint32 duration, uint32 first_texture, uint32 second_texture);

uint32 sub_800E12BC(uint32 x, uint32 y, uint32 delay, uint32 duration, uint32 texture);

uint32 sub_800DA5FC(uint32 argument, uint32 context);

uint32 sub_800D9A10(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DA9FC(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DAB18(uint32 argument, uint32 context);

uint32 sub_800DA690(uint32 vertices_address, uint32 count, uint32 context);

uint32 sub_800D8840(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D8950(uint32 argument, uint32 context);

uint32 sub_800D8724(uint32 actor_address);



uint32 sub_800E2954(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E29D8(uint32 argument, uint32 context);

uint32 sub_80034898(uint32 vector_address, sint32 effect, uint32 mode);

uint32 sub_80034AA0(uint32 vector_address, sint32 effect, sint32 range);

uint32 sub_800E27A8(uint32 actor_address);

uint32 sub_800DBBBC(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DC248(uint32 argument, uint32 context);

uint32 sub_800E037C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E04F0(uint32 argument, uint32 context);

uint32 sub_800E2FB8(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E3088(uint32 argument, uint32 context);

uint32 sub_800E2E08(uint32 actor_address);

uint32 sub_800E2F04(uint32 actor_address);

uint32 sub_800E2E8C(uint32 actor_address);

uint32 sub_800DF380(uint32 resource, uint32 model_context, uint32 flags);

uint32 sub_800DF41C(uint32 resource, uint32 model_context);

uint32 sub_800D5E80(uint32 actor_address);

uint32 sub_800C6DEC(uint32 actor_address, uint32 incoming_result);

uint32 sub_800C643C(uint32 actor_address);

uint32 sub_800C665C(uint32 actor_address);

#endif
