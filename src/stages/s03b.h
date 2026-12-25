#ifndef S03B_H
#define S03B_H

#include "../common.h"

uint32 sub_800D3AF0(uint32 option);
uint32 sub_800D3B14(uint32 option, uint32 default_value);
uint32 sub_800D3B5C(uint32 option);
uint32 sub_800D3B80(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800D3C00(uint32 option, uint32 vector_address);
uint32 sub_800CC634(void);
uint32 sub_800D3C30(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800D3D20(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800D3FE0(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800D3834(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800D35A8(uint32 actor_address);
uint32 sub_800D3960(uint32 flags, uint32 duration);
uint32 sub_800D3A00(uint32 message_id);
sint32 sub_800D4F94(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800D5260(uint32 time_value, uint32 enable_value);
uint32 sub_800D530C(uint32 message_id);
uint32 sub_800D4BC4(uint32 actor_address);
uint32 sub_800D11FC(uint32 unused_parameter, uint32 vector_address);

uint32 sub_800CEE28(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CF108(uint32 argument, uint32 context);

uint32 sub_800CF300(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CF408(uint32 argument, uint32 context);

uint32 sub_800D56F0(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D5954(uint32 argument, uint32 context);

uint32 sub_800D4368(uint32 record_address, uint32 x, uint32 y, uint32 first_texture, uint32 second_texture);

uint32 sub_800D4828(uint32 actor_address, uint32 unused_argument, uint32 unused_context);

uint32 sub_800D494C(uint32 argument, uint32 context);

uint32 sub_800D454C(uint32 ordering_table, uint32 record_address);

uint32 sub_800D473C(uint32 actor_address);

uint32 sub_800D49E0(uint32 actor_address);

uint32 sub_800D4A78(uint32 x, uint32 y, uint32 delay, uint32 duration, uint32 first_texture, uint32 second_texture);

uint32 sub_800D4B9C(uint32 x, uint32 y, uint32 delay, uint32 duration, uint32 texture);

uint32 sub_800D22B8(uint32 actor_address);

uint32 sub_800D2388(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D2730(uint32 argument, uint32 context);

uint32 sub_800D1300(uint32 actor_address, uint32 packet_address, uint32 count, uint32 texture_address, uint32 incoming_result);

uint32 sub_800D13C0(uint32 actor_address, uint32 first_address, uint32 second_address);

uint32 sub_800D15A0(uint32 actor_address);

uint32 sub_800C9D40(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800C9E4C(uint32 argument, uint32 context);

uint32 sub_800C6E50(uint32 actor_address);

uint32 sub_800C7284(uint32 actor_address);

uint32 sub_800C72A4(uint32 actor_address);

uint32 sub_800D2590(uint32 actor_address, uint32 position_address, uint32 direction_address, uint32 parameter);

uint32 sub_800D2898(uint32 position_address, uint32 direction_address, uint32 parameter);

#endif
