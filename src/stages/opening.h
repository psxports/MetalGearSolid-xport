#ifndef OPENING_H
#define OPENING_H

#include "../common.h"

uint32 sub_800CC470(uint32 option);
uint32 sub_800CC494(uint32 option, uint32 default_value);
uint32 sub_800CC4DC(uint32 option);
uint32 sub_800CC500(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800CC580(uint32 option, uint32 vector_address);
uint32 sub_800CC5B0(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800CC660(void);
uint32 sub_800CC6A0(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800CC960(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800CD908(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800CD67C(uint32 actor_address);
uint32 sub_800CDA34(uint32 flags, uint32 duration);
uint32 sub_800CDAD4(uint32 message_id);
sint32 sub_800CE7AC(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800CEA78(uint32 time_value, uint32 enable_value);
uint32 sub_800CEB24(uint32 message_id);
uint32 sub_800CE3DC(uint32 actor_address);
uint32 sub_800C5E7C(uint32 unused_parameter, uint32 vector_address);

uint32 sub_800CEF08(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CF16C(uint32 argument, uint32 context);

uint32 sub_800CDB80(uint32 record_address, uint32 x, uint32 y, uint32 first_texture, uint32 second_texture);

uint32 sub_800CE040(uint32 actor_address, uint32 unused_argument, uint32 unused_context);

uint32 sub_800CE164(uint32 argument, uint32 context);

uint32 sub_800CDD64(uint32 ordering_table, uint32 record_address);

uint32 sub_800CDF54(uint32 actor_address);

uint32 sub_800CE1F8(uint32 actor_address);

uint32 sub_800CE290(uint32 x, uint32 y, uint32 delay, uint32 duration, uint32 first_texture, uint32 second_texture);

uint32 sub_800CE3B4(uint32 x, uint32 y, uint32 delay, uint32 duration, uint32 texture);

uint32 sub_800C79F8(uint32 argument, uint32 context);

uint32 sub_800C6E0C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CAD1C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CAE38(uint32 argument, uint32 context);

uint32 sub_800CA9B0(uint32 vertices_address, uint32 count, uint32 context);

#endif
