#ifndef S08C_H
#define S08C_H

#include "../common.h"

uint32 sub_800D13A4(uint32 option);
uint32 sub_800D13C8(uint32 option, uint32 default_value);
uint32 sub_800D1410(uint32 option);
uint32 sub_800D1434(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800D14B4(uint32 option, uint32 vector_address);
uint32 sub_800D14E4(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800D1594(void);
uint32 sub_800D15D4(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800D1894(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800D1EA8(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800D1C1C(uint32 actor_address);
uint32 sub_800D1FD4(uint32 flags, uint32 duration);
uint32 sub_800D2074(uint32 message_id);
sint32 sub_800D24F0(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800D27BC(uint32 time_value, uint32 enable_value);
uint32 sub_800D2868(uint32 message_id);
uint32 sub_800D2120(uint32 actor_address);
uint32 sub_800CC390(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800CDA74(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800CE674(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800CFE68(uint32 unused_parameter, uint32 vector_address);

uint32 sub_800C8C60(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800C8F40(uint32 argument, uint32 context);

uint32 sub_800C9138(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800C9240(uint32 argument, uint32 context);

uint32 sub_800D2EA4(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D2FB4(uint32 argument, uint32 context);

uint32 sub_800D3380(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D35E4(uint32 argument, uint32 context);

uint32 sub_800D3F70(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D4040(uint32 argument, uint32 context);

uint32 sub_800D3DC0(uint32 actor_address);

uint32 sub_800D3EBC(uint32 actor_address);

uint32 sub_800D3E44(uint32 actor_address);

uint32 sub_800CF730(uint32 actor_address);

uint32 sub_800CF800(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CFBA8(uint32 argument, uint32 context);

uint32 sub_800CE778(uint32 actor_address, uint32 packet_address, uint32 count, uint32 texture_address, uint32 incoming_result);

uint32 sub_800CE838(uint32 actor_address, uint32 first_address, uint32 second_address);

uint32 sub_800CEA18(uint32 actor_address);

uint32 sub_800CB60C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CB718(uint32 argument, uint32 context);

uint32 sub_800C7318(uint32 actor_address);

uint32 sub_800CDE28(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CDEA8(uint32 argument, uint32 context);

uint32 sub_800CFA08(uint32 actor_address, uint32 position_address, uint32 direction_address, uint32 parameter);

uint32 sub_800CFD10(uint32 position_address, uint32 direction_address, uint32 parameter);

#endif
