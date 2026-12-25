#ifndef S03A_H
#define S03A_H

#include "../common.h"

uint32 sub_800D34D8(uint32 option);
uint32 sub_800D34FC(uint32 option, uint32 default_value);
uint32 sub_800D3544(uint32 option);
uint32 sub_800D3568(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800D35E8(uint32 option, uint32 vector_address);
uint32 sub_800D3618(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800D36C8(void);
uint32 sub_800D3708(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800D39C8(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800D541C(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800D5190(uint32 actor_address);
uint32 sub_800D5548(uint32 flags, uint32 duration);
uint32 sub_800D55E8(uint32 message_id);
sint32 sub_800D6B00(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800D6DCC(uint32 time_value, uint32 enable_value);
uint32 sub_800D6E78(uint32 message_id);
uint32 sub_800D6730(uint32 actor_address);
uint32 sub_800CCE8C(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800CDA48(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800D0F8C(uint32 unused_parameter, uint32 vector_address);
sint32 sub_800D0FE4(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800D1488(uint32 argument, uint32 context);
uint32 sub_800D0F54(uint32 actor_address, uint32 incoming_result);
uint32 sub_800D0A88(uint32 actor_address);

uint32 sub_800CA95C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CAC3C(uint32 argument, uint32 context);

uint32 sub_800CAE34(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CAF3C(uint32 argument, uint32 context);

uint32 sub_800D6FA4(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D70B4(uint32 argument, uint32 context);

uint32 sub_800D7480(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D76E4(uint32 argument, uint32 context);

uint32 sub_800D5ED4(uint32 record_address, uint32 x, uint32 y, uint32 first_texture, uint32 second_texture);

uint32 sub_800D6394(uint32 actor_address, uint32 unused_argument, uint32 unused_context);

uint32 sub_800D64B8(uint32 argument, uint32 context);

uint32 sub_800D60B8(uint32 ordering_table, uint32 record_address);

uint32 sub_800D62A8(uint32 actor_address);

uint32 sub_800D654C(uint32 actor_address);

uint32 sub_800D65E4(uint32 x, uint32 y, uint32 delay, uint32 duration, uint32 first_texture, uint32 second_texture);

uint32 sub_800D6708(uint32 x, uint32 y, uint32 delay, uint32 duration, uint32 texture);

uint32 sub_800D8070(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D8140(uint32 argument, uint32 context);

uint32 sub_800D7EC0(uint32 actor_address);

uint32 sub_800D7FBC(uint32 actor_address);

uint32 sub_800D7F44(uint32 actor_address);

uint32 sub_800D2B38(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D2D38(uint32 argument, uint32 context);

uint32 sub_800D5B50(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D5BD0(uint32 argument, uint32 context);

uint32 sub_800D5C64(uint32 incoming_result);

uint32 sub_800C971C(uint32 actor_address);

#endif
