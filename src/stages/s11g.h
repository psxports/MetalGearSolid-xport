#ifndef S11G_H
#define S11G_H

#include "../common.h"

uint32 sub_800D1B98(uint32 option);
uint32 sub_800D1BBC(uint32 option, uint32 default_value);
uint32 sub_800D1C04(uint32 option);
uint32 sub_800D1C28(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800D1CA8(uint32 option, uint32 vector_address);
uint32 sub_800D1CD8(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800D1DC8(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800D2088(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800D18DC(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800D1650(uint32 actor_address);
uint32 sub_800D1A08(uint32 flags, uint32 duration);
uint32 sub_800D1AA8(uint32 message_id);
sint32 sub_800D27E0(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800D2AAC(uint32 time_value, uint32 enable_value);
uint32 sub_800D2B58(uint32 message_id);
uint32 sub_800D2410(uint32 actor_address);
uint32 sub_800CB2B8(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800CB780(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800CFD28(uint32 unused_parameter, uint32 vector_address);
sint32 sub_800CFD80(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800D0224(uint32 argument, uint32 context);
uint32 sub_800CFCF0(uint32 actor_address, uint32 incoming_result);
uint32 sub_800CF824(uint32 actor_address);

uint32 sub_800D2C84(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D2D94(uint32 argument, uint32 context);

uint32 sub_800D3160(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D33C4(uint32 argument, uint32 context);

uint32 sub_800D3EF8(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D3FC8(uint32 argument, uint32 context);

uint32 sub_800D3D48(uint32 actor_address);

uint32 sub_800D3E44(uint32 actor_address);

uint32 sub_800D3DCC(uint32 actor_address);

uint32 sub_800D1438(uint32 resource, uint32 model_context, uint32 flags);

uint32 sub_800D14D4(uint32 resource, uint32 model_context);

uint32 sub_800CC83C(uint32 actor_address);

uint32 sub_800CC90C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CCCB4(uint32 argument, uint32 context);

uint32 sub_800CB884(uint32 actor_address, uint32 packet_address, uint32 count, uint32 texture_address, uint32 incoming_result);

uint32 sub_800CB944(uint32 actor_address, uint32 first_address, uint32 second_address);

uint32 sub_800CBB24(uint32 actor_address);

uint32 sub_800C9514(uint32 actor_address);

uint32 sub_800CB66C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CB6EC(uint32 argument, uint32 context);

uint32 sub_800CCB14(uint32 actor_address, uint32 position_address, uint32 direction_address, uint32 parameter);

uint32 sub_800CCE1C(uint32 position_address, uint32 direction_address, uint32 parameter);

#endif
