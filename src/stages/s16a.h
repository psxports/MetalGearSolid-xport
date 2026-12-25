#ifndef S16A_H
#define S16A_H

#include "../common.h"
#include "../batch.h"

uint32 sub_800D0DC8(uint32 option);
uint32 sub_800D0DEC(uint32 option, uint32 default_value);
uint32 sub_800D0E34(uint32 option);
uint32 sub_800D0E58(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800D0ED8(uint32 option, uint32 vector_address);
uint32 sub_800D0F08(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800D0FB8(void);
uint32 sub_800D0FF8(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800D12B8(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800D2EDC(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800D2C50(uint32 actor_address);
uint32 sub_800D3008(uint32 flags, uint32 duration);
uint32 sub_800D30A8(uint32 message_id);
sint32 sub_800D3524(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800D37F0(uint32 time_value, uint32 enable_value);
uint32 sub_800D389C(uint32 message_id);
uint32 sub_800D3154(uint32 actor_address);
uint32 sub_800C81E4(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800CB1F4(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800CE1A4(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800CF038(uint32 unused_parameter, uint32 vector_address);
sint32 sub_800CE1FC(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800CE6A0(uint32 argument, uint32 context);
uint32 sub_800CE16C(uint32 actor_address, uint32 incoming_result);
uint32 sub_800CDCA0(uint32 actor_address);

uint32 sub_800D3ED8(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D3FE8(uint32 argument, uint32 context);

uint32 sub_800CFC50(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CFD6C(uint32 argument, uint32 context);

uint32 sub_800CF8E4(uint32 vertices_address, uint32 count, uint32 context);

uint32 sub_800C7A7C(uint32 actor_address);

uint32 sub_800CF090(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CF188(uint32 argument, uint32 context);

#endif
