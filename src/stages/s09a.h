#ifndef S09A_H
#define S09A_H

#include "../common.h"

uint32 sub_800E15B0(uint32 option);
uint32 sub_800E15D4(uint32 option, uint32 default_value);
uint32 sub_800E161C(uint32 option);
uint32 sub_800E1640(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800E16C0(uint32 option, uint32 vector_address);
uint32 sub_800E16F0(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800E17A0(void);
uint32 sub_800E17E0(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800E1AA0(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800E20B4(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800E1E28(uint32 actor_address);
uint32 sub_800E21E0(uint32 flags, uint32 duration);
uint32 sub_800E2280(uint32 message_id);
sint32 sub_800E26FC(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800E29C8(uint32 time_value, uint32 enable_value);
uint32 sub_800E2A74(uint32 message_id);
uint32 sub_800E232C(uint32 actor_address);
uint32 sub_800D5798(uint32 unused_parameter, uint32 vector_address);

uint32 sub_800C9954(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800C9C34(uint32 argument, uint32 context);

uint32 sub_800C9E2C(uint32 actor_address, uint32 controller, uint32 output_address);

uint32 sub_800C9F34(uint32 argument, uint32 context);

uint32 sub_800E2BA0(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E2CB0(uint32 argument, uint32 context);

uint32 sub_800E0A28(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E0B44(uint32 argument, uint32 context);

uint32 sub_800E06BC(uint32 vertices_address, uint32 count, uint32 context);

uint32 sub_800C8714(uint32 actor_address);

uint32 sub_800CC618(uint32 actor_address, uint32 incoming_result);

uint32 sub_800C78B0(uint32 actor_address);

uint32 sub_800C79E4(uint32 actor_address);

uint32 sub_800C7AA8(uint32 actor_address);

uint32 sub_800C7B00(uint32 actor_address);

uint32 sub_800C7B48(uint32 actor_address, XportMemoryRef position_ref, XportMemoryRef rotation_ref, sint32 mode, uint32 context);

sint32 sub_800C8754(void);

uint32 sub_800C87D4(uint32 actor_address);

uint32 sub_800C8990(uint32 actor_address);

uint32 sub_800C8C08(void);

uint32 sub_800CBBE8(uint32 actor_address);

uint32 sub_800CBC88(uint32 actor_address);

uint32 sub_800CAFF0(uint32 actor_address);

uint32 sub_800CB188(uint32 actor_address);

uint32 sub_800CBC38(uint32 actor_address);

uint32 sub_800CBA1C(uint32 actor_address);

uint32 sub_800CB900(uint32 actor_address);

uint32 sub_800CB618(uint32 actor_address);

uint32 sub_800CB954(uint32 actor_address);

uint32 sub_800CB7D8(uint32 actor_address);

uint32 sub_800CB328(uint32 actor_address);

uint32 sub_800CB5AC(uint32 actor_address);

uint32 sub_800CB4E8(uint32 actor_address, uint32 voice_command);

static uint32 sub_800DFE20(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800CC9B4(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800CCE4C(uint32 argument, uint32 context);
uint32 sub_800DF130(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800DFBB0(uint32 argument, uint32 context);
uint32 sub_800E0038(uint32 argument, uint32 context);


uint32 sub_800CB118(uint32 actor_address);

static uint32 sub_800C8E38(uint32 unused_argument, uint32 output_address);
uint32 sub_800C8E94(uint32 unused_argument, uint32 output_address);
uint32 sub_800CC744(uint32 unused_argument, uint32 output_address);

uint32 sub_800C8EF0(uint32 unused_argument, uint32 output_address);
uint32 sub_800CC7A0(uint32 unused_argument, uint32 output_address);

uint32 sub_800D57F0(uint32 actor_address, uint32 argument, uint32 vector_count);
uint32 sub_800D5928(uint32 unused_argument, uint32 argument);

uint32 sub_800E0254(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800E0354(uint32 first_argument, uint32 second_argument);
uint32 sub_800E0FD8(uint32 actor_address, uint32 unused_first, uint32 unused_second);
uint32 sub_800E10A0(uint32 first_argument, uint32 second_argument);

uint32 sub_800C6BB0(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue);
uint32 sub_800CA0D0(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue);

uint32 sub_800C9CC8(uint32 actor_address);
uint32 sub_800CACC8(uint32 flags);

static uint32 sub_800C7284(uint32 container_address, uint32 point_address, uint32 identifier);
static uint32 sub_800C7368(uint32 container_address, uint32 point_address);

uint32 sub_800C8D94(uint32 actor_address);
uint32 sub_800CA518(uint32 actor_address, uint32 identifier);
uint32 sub_800CA92C(uint32 actor_address);

uint32 sub_800E2B20(uint32 actor_address);

uint32 sub_800C642C(uint32 actor_address, uint32 second_argument, uint32 first_argument, uint32 columns, uint32 rows);
uint32 sub_800C666C(uint32 first_argument, uint32 second_argument);

static uint32 sub_800C6888(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800C68F4(uint32 first_argument, uint32 second_argument);

uint32 sub_800C5F88(uint32 actor_address, uint32 identifier);

uint32 sub_800C600C(uint32 actor_address, uint32 identifier);

uint32 sub_800C6048(uint32 actor_address);
uint32 sub_800C6118(uint32 actor_address);
uint32 sub_800C62AC(uint32 actor_address);

uint32 sub_800C7494(uint32 actor_address, uint32 first_argument, uint32 second_argument);

uint32 sub_800C5D30(uint32 actor_address, uint32 identifier);

static uint32 sub_800C75EC_s09a(void);
uint32 sub_800C6F08(uint32 pose_address, uint32 selector, sint32 identifier, sint32 index, uint32 resource_address);
uint32 sub_800C755C(uint32 actor_address);
uint32 sub_800C7684(uint32 actor_address);


uint32 sub_800CD280(sint32 first_angle, sint32 second_angle);

uint32 sub_800C6CB0(uint32 actor_address, uint32 pose_address, uint32 selector, uint32 identifier);

uint32 sub_800C6B20(uint32 actor_address);

static uint32 sub_800C81C4_s09a(uint32 actor_address);
uint32 sub_800C7F94(uint32 actor_address);
uint32 sub_800C827C(uint32 actor_address);

uint32 sub_800C8344(uint32 actor_address, uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue);

uint32 sub_800C8588(uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue, uint32 unused_argument);

uint32 sub_800D1A98(uint32 actor_address, uint32 parent_address, sint32 joint_index);

static uint32 sub_800D1B0C(uint32 reference_value, uint32 parent_address, sint32 joint_index, uint32 mode, uint32 unused_argument, uint32 source_address, uint32 configuration);

uint32 sub_800E0BD8(uint32 actor_address, uint32 packet_address);
uint32 sub_800E124C(uint32 actor_address);

uint32 sub_800E1140(uint32 source_address, uint32 value, uint32 mode);


#endif
