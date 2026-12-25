#ifndef S05A_H
#define S05A_H

#include "../common.h"

uint32 sub_800D0EF8(uint32 option);
uint32 sub_800D0F1C(uint32 option, uint32 default_value);
uint32 sub_800D0F64(uint32 option);
uint32 sub_800D0F88(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800D1008(uint32 option, uint32 vector_address);
uint32 sub_800D1038(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800D10E8(void);
uint32 sub_800D1128(uint32 destination_address, XportMemoryRef matrix, XportMemoryRef first_input, XportMemoryRef second_input);
uint32 sub_800D13E8(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800D2770(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800D24E4(uint32 actor_address);
uint32 sub_800D289C(uint32 flags, uint32 duration);
uint32 sub_800D293C(uint32 message_id);
sint32 sub_800D3614(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800D38E0(uint32 time_value, uint32 enable_value);
uint32 sub_800D398C(uint32 message_id);
uint32 sub_800D3244(uint32 actor_address);
uint32 sub_800CB3EC(uint32 unused_parameter, uint32 vector_address);

uint32 sub_800D3AB8(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D3BC8(uint32 argument, uint32 context);

uint32 sub_800D3F94(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D41F8(uint32 argument, uint32 context);

uint32 sub_800D441C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D4490(uint32 argument, uint32 context);

uint32 sub_800D428C(uint32 actor_address);

uint32 sub_800D29E8(uint32 record_address, uint32 x, uint32 y, uint32 first_texture, uint32 second_texture);

uint32 sub_800D2EA8(uint32 actor_address, uint32 unused_argument, uint32 unused_context);

uint32 sub_800D2FCC(uint32 argument, uint32 context);

uint32 sub_800D2BCC(uint32 ordering_table, uint32 record_address);

uint32 sub_800D2DBC(uint32 actor_address);

uint32 sub_800D3060(uint32 actor_address);

uint32 sub_800D30F8(uint32 x, uint32 y, uint32 delay, uint32 duration, uint32 first_texture, uint32 second_texture);

uint32 sub_800D321C(uint32 x, uint32 y, uint32 delay, uint32 duration, uint32 texture);

uint32 sub_800E00A4(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E01C0(uint32 argument, uint32 context);

uint32 sub_800DFD38(uint32 vertices_address, uint32 count, uint32 context);

uint32 sub_800D1B10(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D1E60(uint32 argument, uint32 context);

uint32 sub_800D1A68(uint32 actor_address);

uint32 sub_800D2264(uint32 object_address, uint32 resource, uint32 flags);

uint32 sub_800D2368(uint32 resource, uint32 model_context);

uint32 sub_800D1AB0(uint32 actor_address);

uint32 sub_800D2150(uint32 actor_address);

uint32 sub_800D1770(uint32 actor_address);

uint32 sub_800D22CC(uint32 resource, uint32 model_context, uint32 flags);

uint32 sub_800CAC84(uint32 actor_address);

uint32 sub_800D48E4(uint32 argument, uint32 context);

uint32 sub_800D47EC(uint32 actor_address, uint32 argument, uint32 context);

#endif
