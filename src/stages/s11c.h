#ifndef S11C_H
#define S11C_H

#include "../common.h"

uint32 sub_800CC610(uint32 option);
uint32 sub_800CC634(uint32 option, uint32 default_value);
uint32 sub_800CC67C(uint32 option);
uint32 sub_800CC6A0(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800CC720(uint32 option, uint32 vector_address);
uint32 sub_800CC750(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800CC800(void);
uint32 sub_800CC840(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800CCB00(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800D39B4(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800D3728(uint32 actor_address);
uint32 sub_800D3AE0(uint32 flags, uint32 duration);
uint32 sub_800D3B80(uint32 message_id);
sint32 sub_800D3FFC(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800D42C8(uint32 time_value, uint32 enable_value);
uint32 sub_800D4374(uint32 message_id);
uint32 sub_800D3C2C(uint32 actor_address);
uint32 sub_800C8D0C(uint32 unused_parameter, uint32 vector_address);

uint32 sub_800D44A0(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D45B0(uint32 argument, uint32 context);

uint32 sub_800D47D4(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D4848(uint32 argument, uint32 context);

uint32 sub_800D4644(uint32 actor_address);

uint32 sub_800D3520(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D3694(uint32 argument, uint32 context);

uint32 sub_800D4B90(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D4C60(uint32 argument, uint32 context);

uint32 sub_800D49E0(uint32 actor_address);

uint32 sub_800D4ADC(uint32 actor_address);

uint32 sub_800D4A64(uint32 actor_address);

uint32 sub_800D07DC(uint32 resource, uint32 model_context, uint32 flags);

uint32 sub_800D0878(uint32 resource, uint32 model_context);

uint32 sub_800D0AB4(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D0B90(uint32 argument, uint32 context);

uint32 sub_800D0C24(uint32 start, uint32 extent);

uint32 sub_800C85A4(uint32 actor_address);

uint32 sub_800D50B4(uint32 argument, uint32 context);

uint32 sub_800D4FBC(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CAA3C(uint32 actor_address);

uint32 sub_800CAB28(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CA55C(uint32 actor_address);

uint32 sub_800CAD5C(uint32 argument, uint32 context);

uint32 sub_800CFDBC(uint32 object_address, uint32 resource, uint32 flags);

uint32 sub_800D0898(uint32 resource, uint32 model_context);

uint32 sub_800C7EB8(uint32 actor_address);

uint32 sub_800C7FEC(uint32 actor_address);

static uint32 sub_800C80B0(uint32 actor_address);

uint32 sub_800C8108(uint32 actor_address);

uint32 sub_800C8150(uint32 actor_address, XportMemoryRef position_ref, XportMemoryRef rotation_ref, sint32 mode, uint32 context);

sint32 sub_800C85E4(void);

uint32 sub_800C8664(uint32 actor_address);

uint32 sub_800C8820(uint32 actor_address);

uint32 sub_800C8A98(void);

static uint32 sub_800CFB6C(uint32 argument, uint32 context);
uint32 sub_800CF7C8(uint32 actor_address, uint32 argument, uint32 context);



static uint32 sub_800CC390_s11c(uint32 actor_address, uint32 argument);
uint32 sub_800CC548(uint32 argument);
uint32 sub_800CEABC(uint32 actor_address, uint32 unused_first, uint32 unused_second);
uint32 sub_800CEB84(uint32 first_argument, uint32 second_argument);

uint32 sub_800C8C1C(uint32 actor_address);

uint32 sub_800C5FFC(uint32 actor_address);

uint32 sub_800C6230(void);

uint32 sub_800D4420(uint32 actor_address);
uint32 sub_800D4F3C(uint32 actor_address);

uint32 sub_800C7B84(uint32 actor_address, uint32 second_argument, uint32 first_argument, uint32 columns, uint32 rows);
uint32 sub_800C7DC4(uint32 first_argument, uint32 second_argument);

uint32 sub_800C76E0(uint32 actor_address, uint32 identifier);

static uint32 sub_800C7764_s11c(uint32 actor_address, uint32 identifier);

uint32 sub_800C77A0(uint32 actor_address);
uint32 sub_800C7870(uint32 actor_address);
uint32 sub_800C7A04(uint32 actor_address);

uint32 sub_800D0D6C(uint32 value);

uint32 sub_800D2BD4(uint32 indices_address, uint32 output_address, uint32 count, uint32 flags_address);

uint32 sub_800C7488(uint32 actor_address, uint32 identifier);

uint32 sub_800CE6BC(uint32 actor_address, uint32 packet_address);
uint32 sub_800CED30(uint32 actor_address);

uint32 sub_800CEC24(uint32 source_address, uint32 value, uint32 mode);


uint32 sub_800D0918(uint32 object_address, uint32 record_address);

#endif
