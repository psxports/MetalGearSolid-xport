#ifndef S11A_H
#define S11A_H

#include "../common.h"

uint32 sub_800D8C20(uint32 option);
uint32 sub_800D8C44(uint32 option, uint32 default_value);
uint32 sub_800D8C8C(uint32 option);
uint32 sub_800D8CB0(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800D8D30(uint32 option, uint32 vector_address);
uint32 sub_800D8D60(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800D8E10(void);
uint32 sub_800D8E50(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800D9110(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800D993C(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800D96B0(uint32 actor_address);
uint32 sub_800D9A68(uint32 flags, uint32 duration);
uint32 sub_800D9B08(uint32 message_id);
sint32 sub_800D9F84(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800DA250(uint32 time_value, uint32 enable_value);
uint32 sub_800DA2FC(uint32 message_id);
uint32 sub_800D9BB4(uint32 actor_address);
uint32 sub_800C7254(uint32 unused_parameter, uint32 vector_address);

uint32 sub_800C96DC(uint32 value, uint32 incoming_result);

uint32 sub_800D4E68(uint32 value, uint32 incoming_result);

uint32 sub_800CCE38(uint32 actor_address, uint32 controller, uint32 output_address);

uint32 sub_800CCF40(uint32 argument, uint32 context);

uint32 sub_800DA428(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DA538(uint32 argument, uint32 context);

uint32 sub_800DA880(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DA950(uint32 argument, uint32 context);

uint32 sub_800DA6D0(uint32 actor_address);

uint32 sub_800DA7CC(uint32 actor_address);

uint32 sub_800DA754(uint32 actor_address);

uint32 sub_800D9498(uint32 resource, uint32 model_context, uint32 flags);

uint32 sub_800D9534(uint32 resource, uint32 model_context);

uint32 sub_800CB804(uint32 actor_address);

uint32 sub_800D3164(uint32 actor_address);

uint32 sub_800D4DE4(uint32 actor_address);

uint32 sub_800D2B94(uint32 actor_address, uint32 color);

uint32 sub_800D2C34(uint32 first_address, uint32 second_address, uint32 color);

uint32 sub_800D4B20(uint32 actor_address);

uint32 sub_800D4BF0(uint32 actor_address);

uint32 sub_800D4D04(uint32 packets_address, uint32 position_address, uint32 unused_texture_name_address, uint32 y_offset);

uint32 sub_800C992C(void);

uint32 sub_800C98C0(void);

uint32 sub_800C998C(void);

uint32 sub_800C9C84(uint32 *output);

uint32 sub_800C9CD8(uint32 *output);

static uint32 sub_800C9D34(uint32 *output);

uint32 sub_800D53AC(uint32 *output);

sint32 sub_800C9C44(sint32 divisor);

sint32 sub_800D50C4(sint32 divisor);

uint32 sub_800D515C(uint32 *output);

uint32 sub_800D51B4(uint32 *output);

uint32 sub_800D520C(uint32 *output);

uint32 sub_800D5264(uint32 *output);

static uint32 sub_800D5354(uint32 *output);

uint32 sub_800D52BC(uint32 *output);

uint32 sub_800C83EC(uint32 actor_address);

uint32 sub_800C8300(uint32 actor_address);

uint32 sub_800C84D8(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800C86B8(uint32 argument, uint32 context);

uint32 sub_800C80D4(uint32 actor_address);

uint32 sub_800D9554(uint32 resource, uint32 model_context);

uint32 sub_800C6BBC(uint32 actor_address);

uint32 sub_800C6CF0(uint32 actor_address);

uint32 sub_800C6DB4(uint32 actor_address);

static uint32 sub_800C6E0C(uint32 actor_address);

uint32 sub_800C6E54(uint32 actor_address, XportMemoryRef position_ref, XportMemoryRef rotation_ref, sint32 mode, uint32 context);

sint32 sub_800CB844(void);

uint32 sub_800CB8C4(uint32 actor_address);

uint32 sub_800CBA80(uint32 actor_address);

uint32 sub_800CBCF8(void);

uint32 sub_800C9864(uint32 vector_address, uint32 flags);

void sub_800CC54C(uint32 actor_address);
void sub_800CC5C4(uint32 actor_address);

static uint32 sub_800D5104_s11a(uint32 *output);

uint32 sub_800CC688(uint32 unused_argument, uint32 output_address);

uint32 sub_800CC6E4(uint32 unused_argument, uint32 output_address);

uint32 sub_800CA8D8(uint32 actor_address, uint32 record_address);
uint32 sub_800CB230(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800CB700(uint32 first_argument, uint32 second_argument);
uint32 sub_800CC81C(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800CCC50(uint32 first_argument, uint32 second_argument);
uint32 sub_800D603C(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800D62C8(uint32 first_argument, uint32 second_argument);
uint32 sub_800D67D8(uint32 actor_address, uint32 argument);
uint32 sub_800D6990(uint32 argument);
uint32 sub_800D8648(uint32 actor_address, uint32 unused_first, uint32 unused_second);
uint32 sub_800D8710(uint32 first_argument, uint32 second_argument);

uint32 sub_800D1CCC(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue);

static uint32 sub_800D0F64(uint32 actor_address, uint32 selector);
uint32 sub_800CCCD4(uint32 actor_address);
uint32 sub_800D0FB0(uint32 actor_address, uint32 callback);

uint32 sub_800D23A0(uint32 container_address, uint32 point_address, uint32 identifier);
uint32 sub_800D2484(uint32 container_address, uint32 point_address);

uint32 sub_800CAF20(void);

uint32 sub_800D4E88(void);

uint32 sub_800DA3A8(uint32 actor_address);

uint32 sub_800C6888(uint32 actor_address, uint32 second_argument, uint32 first_argument, uint32 columns, uint32 rows);
uint32 sub_800C6AC8(uint32 first_argument, uint32 second_argument);

uint32 sub_800C63E4(uint32 actor_address, uint32 identifier);

static uint32 sub_800C6468_s11a(uint32 actor_address, uint32 identifier);

static uint32 sub_800C64A4_s11a(uint32 actor_address);
uint32 sub_800C6574(uint32 actor_address);
uint32 sub_800C6708(uint32 actor_address);

uint32 sub_800CC5E4(uint32 actor_address);

uint32 sub_800D30C0(uint32 actor_address);

uint32 sub_800D25B0(uint32 actor_address, uint32 first_argument, uint32 second_argument);

static uint32 sub_800C618C_s11a(uint32 actor_address, uint32 identifier);

static uint32 sub_800D2024_s11a(uint32 pose_address, uint32 selector, sint32 identifier, sint32 index, uint32 resource_address);
uint32 sub_800D2678(uint32 actor_address);
uint32 sub_800D2708(void);
uint32 sub_800D27A0(uint32 actor_address);


uint32 sub_800CD470(sint32 first_angle, sint32 second_angle);

static uint32 sub_800D1DCC_s11a(uint32 actor_address, uint32 pose_address, uint32 selector, uint32 identifier);

uint32 sub_800D1C3C(uint32 actor_address);

uint32 sub_800CD664(uint32 actor_address);

static uint32 sub_800D14B4_s11a(uint32 actor_address);
static uint32 sub_800D150C_s11a(uint32 actor_address);
uint32 sub_800CFBB8(uint32 actor_address);
uint32 sub_800D0FE8(uint32 actor_address);
uint32 sub_800D15F0(uint32 actor_address);
uint32 sub_800D17E4(uint32 actor_address);
uint32 sub_800D4900(uint32 actor_address);

uint32 sub_800D2578(uint32 container_address, uint32 point_address);

uint32 sub_800D2EE0(uint32 actor_address, uint32 parent_address, sint32 joint_index);

uint32 sub_800CCFD4(uint32 actor_address);

uint32 sub_800D2F54(uint32 reference_value, uint32 parent_address, sint32 joint_index, uint32 mode, uint32 unused_argument, uint32 source_address, uint32 configuration);

static uint32 sub_800CA2FC(uint32 target_value, uint32 record_address);

static uint32 sub_800D88BC_s11a(uint32 actor_address);
uint32 sub_800D8248(uint32 actor_address, uint32 packet_address);

static uint32 sub_800D87B0(uint32 source_address, uint32 value, uint32 mode);


static uint32 sub_800C9D9C_s11a(uint32 selected_sound);
uint32 sub_800C9AF0(void);
uint32 sub_800CA060(uint32 actor_address);
uint32 sub_800CA148(uint32 record_address);

uint32 sub_800C9E5C(void);
uint32 sub_800CAE98(uint32 actor_address);
uint32 sub_800D95D4(uint32 object_address, uint32 record_address);

#endif
