#ifndef S07C_H
#define S07C_H

#include "../common.h"

uint32 sub_800D358C(uint32 option);
uint32 sub_800D35B0(uint32 option, uint32 default_value);
uint32 sub_800D35F8(uint32 option);
uint32 sub_800D361C(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800D369C(uint32 option, uint32 vector_address);
uint32 sub_800D36CC(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800D377C(void);
uint32 sub_800D37BC(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800D3A7C(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800D58F0(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800D5664(uint32 actor_address);
uint32 sub_800D5A1C(uint32 flags, uint32 duration);
uint32 sub_800D5ABC(uint32 message_id);
sint32 sub_800D6794(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800D6A60(uint32 time_value, uint32 enable_value);
uint32 sub_800D6B0C(uint32 message_id);
uint32 sub_800D63C4(uint32 actor_address);

uint32 sub_800D6C38(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D6D48(uint32 argument, uint32 context);

uint32 sub_800D7114(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D7378(uint32 argument, uint32 context);

uint32 sub_800D5B68(uint32 record_address, uint32 x, uint32 y, uint32 first_texture, uint32 second_texture);

uint32 sub_800D6028(uint32 actor_address, uint32 unused_argument, uint32 unused_context);

uint32 sub_800D614C(uint32 argument, uint32 context);

uint32 sub_800D5D4C(uint32 ordering_table, uint32 record_address);

uint32 sub_800D5F3C(uint32 actor_address);

uint32 sub_800D61E0(uint32 actor_address);

uint32 sub_800D6278(uint32 x, uint32 y, uint32 delay, uint32 duration, uint32 first_texture, uint32 second_texture);

uint32 sub_800D639C(uint32 x, uint32 y, uint32 delay, uint32 duration, uint32 texture);

uint32 sub_800C8E9C(uint32 actor_address);

uint32 sub_800C9CF4(uint32 actor_address, uint32 incoming_result);

uint32 sub_800D51D0(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800C8038(uint32 actor_address);

uint32 sub_800C816C(uint32 actor_address);

uint32 sub_800C8230(uint32 actor_address);

uint32 sub_800C8288(uint32 actor_address);

uint32 sub_800C82D0(uint32 actor_address, XportMemoryRef position_ref, XportMemoryRef rotation_ref, sint32 mode, uint32 context);

sint32 sub_800C8EDC(void);

uint32 sub_800C8F5C(uint32 actor_address);

uint32 sub_800C9118(uint32 actor_address);

uint32 sub_800C9390(void);

static uint32 sub_800D5238(uint32 argument, uint32 context);
uint32 sub_800CA090(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800CA528(uint32 argument, uint32 context);


static uint32 sub_800C9E20(uint32 unused_argument, uint32 output_address);

uint32 sub_800C9E7C(uint32 unused_argument, uint32 output_address);

uint32 sub_800D4204(uint32 actor_address, uint32 unused_first, uint32 unused_second);
uint32 sub_800D42CC(uint32 first_argument, uint32 second_argument);

uint32 sub_800C605C(uint32 actor_address);

uint32 sub_800C6290(void);

uint32 sub_800D6BB8(uint32 actor_address);

static uint32 sub_800C7BE4_s07c(uint32 actor_address, uint32 second_argument, uint32 first_argument, uint32 columns, uint32 rows);
uint32 sub_800C7E24(uint32 first_argument, uint32 second_argument);

uint32 sub_800C7740(uint32 actor_address, uint32 identifier);

uint32 sub_800C77C4(uint32 actor_address, uint32 identifier);

uint32 sub_800C7800(uint32 actor_address);
uint32 sub_800C78D0(uint32 actor_address);
uint32 sub_800C7A64(uint32 actor_address);

uint32 sub_800C74E8(uint32 actor_address, uint32 identifier);

static uint32 sub_800CA95C(sint32 first_angle, sint32 second_angle);

uint32 sub_800C871C(uint32 actor_address);
uint32 sub_800C894C(uint32 actor_address);
uint32 sub_800C8A04(uint32 actor_address);

uint32 sub_800C8ACC(uint32 actor_address, uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue);

uint32 sub_800C8D10(uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue, uint32 unused_argument);

uint32 sub_800CF2D0(uint32 actor_address, uint32 parent_address, sint32 joint_index);

static uint32 sub_800CF344(uint32 reference_value, uint32 parent_address, sint32 joint_index, uint32 mode, uint32 unused_argument, uint32 source_address, uint32 configuration);

static uint32 sub_800D4478(uint32 actor_address);
uint32 sub_800D3E04(uint32 actor_address, uint32 packet_address);

static uint32 sub_800D436C_s07c(uint32 source_address, uint32 value, uint32 mode);


#endif
