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

uint32 sub_800C6160(uint32 actor_address, uint32 row, uint32 phase, uint32 slot);

uint32 sub_800C6D20(uint32 actor_address, uint32 row, uint32 phase, uint32 direction);

uint32 sub_800C6668(uint32 actor_address);

uint32 sub_800C5CC0(uint32 actor_address);

uint32 sub_800C5D6C(void);

uint32 sub_800CA1B4(uint32 actor_address, uint32 record_index, uint32 position_address, uint32 rotation_address, uint32 width, uint32 height);

uint32 sub_800CF6A8(uint32 texture_address, uint32 rectangle_address);

uint64 sub_800CF718(uint32 actor_address, uint32 record_address, uint32 packet_address, uint32 character_offset);

static uint32 sub_800CF7D8(uint32 actor_address, uint32 record_address, uint32 packet_address);

uint32 sub_800CF8A0(uint32 character);

uint32 sub_800CF854(uint32 actor_address);

uint32 sub_800CF8BC(uint32 actor_address);

uint32 sub_800CA93C(void);
uint32 sub_800CFB58(uint32 actor_address);
uint32 sub_800CFD78(void);

static void sub_800CF514_opening(uint32 actor_address);
void sub_800CF5B4(uint32 actor_address);

static uint32 sub_800CD0E8_opening(uint32 actor_address, uint32 unused_first, uint32 unused_second);
uint32 sub_800CB924(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800CBA74(uint32 first_argument, uint32 second_argument);
uint32 sub_800CD1B0(uint32 first_argument, uint32 second_argument);

uint32 sub_800C8270(uint32 packets_address, uint32 actor_address, uint32 enabled, uint32 side, uint32 mode, uint32 count);
uint32 sub_800C89C4(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument);

uint32 sub_800C8AE0(uint32 first_argument, uint32 second_argument, uint32 third_argument);

static uint32 sub_800C8B90(uint32 saved_argument);

uint32 sub_800CCCE8(uint32 actor_address, uint32 packet_address);
uint32 sub_800CD35C(uint32 actor_address);

uint32 sub_800CD250(uint32 source_address, uint32 value, uint32 mode);


uint32 sub_800C80D0(void);
uint32 sub_800C8828(uint32 actor_address);

uint32 sub_800CFE0C(uint32 packet_address);

#endif
