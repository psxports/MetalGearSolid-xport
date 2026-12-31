#ifndef ENDING_H
#define ENDING_H

#include "../common.h"

uint32 sub_800CBA8C(uint32 option);
uint32 sub_800CBAB0(uint32 option, uint32 default_value);
uint32 sub_800CBAF8(uint32 option);
uint32 sub_800CBB1C(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800CBB9C(uint32 option, uint32 vector_address);
uint32 sub_800CBBCC(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800CBCBC(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800CBF7C(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800CB7D0(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800CB544(uint32 actor_address);
uint32 sub_800CB8FC(uint32 flags, uint32 duration);
uint32 sub_800CB99C(uint32 message_id);
sint32 sub_800CC6D4(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800CC9A0(uint32 time_value, uint32 enable_value);
uint32 sub_800CCA4C(uint32 message_id);
uint32 sub_800CC304(uint32 actor_address);

uint32 sub_800CD46C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CD6D0(uint32 argument, uint32 context);

uint32 sub_800CCEA0(uint32 actor_address);

uint32 sub_800CCF94(uint32 actor_address);

uint32 sub_800C899C(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue);
uint32 sub_800C9784(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue);

uint32 sub_800C9070(uint32 container_address, uint32 point_address, uint32 identifier);
uint32 sub_800C9154(uint32 container_address, uint32 point_address);

static uint32 sub_800C9280(uint32 actor_address, uint32 first_argument, uint32 second_argument);

static uint32 sub_800C9470(uint32 actor_address);
uint32 sub_800C8CF4(uint32 pose_address, uint32 selector, sint32 identifier, sint32 index, uint32 resource_address);
uint32 sub_800C9348(uint32 actor_address);
uint32 sub_800C93D8(void);


uint32 sub_800C8A9C(uint32 actor_address, uint32 pose_address, uint32 selector, uint32 identifier);

uint32 sub_800C890C(uint32 actor_address);

uint32 sub_800C9C48(uint32 actor_address);
uint32 sub_800C9E78(uint32 actor_address);
uint32 sub_800C9F30(uint32 actor_address);

static uint32 sub_800CAB2C_ending(uint32 packets_address, uint32 actor_address, uint32 enabled, uint32 side, uint32 mode, uint32 count);
uint32 sub_800CB280(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument);

uint32 sub_800CB39C(uint32 first_argument, uint32 second_argument, uint32 third_argument);

uint32 sub_800CB44C(uint32 saved_argument);

uint32 sub_800C9FF8(uint32 actor_address, uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue);

uint32 sub_800CA23C(uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue, uint32 unused_argument);

static uint32 sub_800CB0E4(uint32 actor_address);
uint32 sub_800CA98C(void);

uint32 sub_800CE784(uint32 packet_address);

#endif
