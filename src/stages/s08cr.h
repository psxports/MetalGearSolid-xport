#ifndef S08CR_H
#define S08CR_H

#include "../common.h"

uint32 sub_800D0D30(uint32 option);
uint32 sub_800D0D54(uint32 option, uint32 default_value);
uint32 sub_800D0D9C(uint32 option);
uint32 sub_800D0DC0(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800D0E40(uint32 option, uint32 vector_address);
uint32 sub_800D0E70(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800D0F20(void);
uint32 sub_800D0F60(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800D1220(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800D1834(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800D15A8(uint32 actor_address);
uint32 sub_800D1960(uint32 flags, uint32 duration);
uint32 sub_800D1A00(uint32 message_id);
sint32 sub_800D1E7C(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800D2148(uint32 time_value, uint32 enable_value);
uint32 sub_800D21F4(uint32 message_id);
uint32 sub_800D1AAC(uint32 actor_address);
uint32 sub_800CC360(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800CD400(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800CE000(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800CF7F4(uint32 unused_parameter, uint32 vector_address);

uint32 sub_800C8C30(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800C8F10(uint32 argument, uint32 context);

uint32 sub_800C9108(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800C9210(uint32 argument, uint32 context);

uint32 sub_800D2830(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D2940(uint32 argument, uint32 context);

uint32 sub_800D2D0C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D2F70(uint32 argument, uint32 context);

uint32 sub_800D32B8(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D3388(uint32 argument, uint32 context);

uint32 sub_800D3108(uint32 actor_address);

uint32 sub_800D3204(uint32 actor_address);

uint32 sub_800D318C(uint32 actor_address);

uint32 sub_800CF0BC(uint32 actor_address);

uint32 sub_800CF18C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CF534(uint32 argument, uint32 context);

uint32 sub_800CE104(uint32 actor_address, uint32 packet_address, uint32 count, uint32 texture_address, uint32 incoming_result);

uint32 sub_800CE1C4(uint32 actor_address, uint32 first_address, uint32 second_address);

uint32 sub_800CE3A4(uint32 actor_address);

uint32 sub_800CB5DC(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CB6E8(uint32 argument, uint32 context);

uint32 sub_800C72E8(uint32 actor_address);

uint32 sub_800CD7B4(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CD834(uint32 argument, uint32 context);

uint32 sub_800CF394(uint32 actor_address, uint32 position_address, uint32 direction_address, uint32 parameter);

uint32 sub_800CF69C(uint32 position_address, uint32 direction_address, uint32 parameter);

#endif
