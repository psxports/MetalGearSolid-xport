#ifndef VR05_H
#define VR05_H

#include "../common.h"

uint32 sub_800D98F4(uint32 option);
uint32 sub_800D9918(uint32 option, uint32 default_value);
uint32 sub_800D9960(uint32 option);
uint32 sub_800D9984(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800D9A04(uint32 option, uint32 vector_address);
uint32 sub_800D472C(void);
uint32 sub_800D9A34(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800D9B24(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800D9DE4(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800DA938(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800DA6AC(uint32 actor_address);
uint32 sub_800DAA64(uint32 flags, uint32 duration);
uint32 sub_800DAB04(uint32 message_id);
uint32 sub_800D6854(uint32 unused_parameter, uint32 vector_address);

void sub_800E280C(uint32 actor_address);

uint32 sub_800D1BF8(uint32 value, uint32 incoming_result);

uint32 sub_800D66B8(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D67C0(uint32 argument, uint32 context);

uint32 sub_800D58AC(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D5A38(uint32 argument, uint32 context);

uint32 sub_800D8C54(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D8D70(uint32 argument, uint32 context);

uint32 sub_800D88E8(uint32 vertices_address, uint32 count, uint32 context);

uint32 sub_800DA4A4(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DA618(uint32 argument, uint32 context);

uint32 sub_800D5FEC(uint32 actor_address);

uint32 sub_800C7734(uint32 actor_address, uint32 incoming_result);

uint32 sub_800C6D84(uint32 actor_address);

uint32 sub_800C6FA4(uint32 actor_address);

uint32 sub_800E10E4(void);

uint64 sub_800E2BD8(uint32 actor_address);

uint32 sub_800E3264(uint32 owner_address, uint32 script_address);
uint32 sub_800E30F0(uint32 actor_address, uint32 script_address);

uint32 sub_800DBBC8(uint32 actor_address, uint32 texture_hash, uint32 packet_address, uint32 x, uint32 y);

uint32 sub_800DBCF0(uint32 actor_address);

uint32 sub_800DBDEC(uint32 actor_address);

uint32 sub_800DC0A0(uint32 actor_address);

uint32 sub_800DC270(uint32 actor_address);

uint32 sub_800DC3FC(uint32 actor_address);

uint32 sub_800DC5D0(uint32 actor_address, uint32 script_address);

uint32 sub_800DBEDC(uint32 actor_address, uint32 script_address);

uint32 sub_800DC01C(uint32 unused_argument, uint32 script_address);

uint32 sub_800DC808(uint32 unused_argument, uint32 script_address);

uint32 sub_800DE040(uint32 actor_address, uint32 script_address);

uint32 sub_800DE158(uint32 unused_argument, uint32 script_address);

uint32 sub_800E1590(uint32 current_address, uint32 target_address, uint32 packets_address, uint32 panel_address);

uint32 sub_800D7534(uint32 actor_address, uint32 position_address, uint32 parameter, uint32 mode);

uint32 sub_800D7874(uint32 position_address, uint32 parameter, uint32 mode);

#endif
