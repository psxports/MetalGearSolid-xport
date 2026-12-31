#ifndef S11I_H
#define S11I_H

#include "../common.h"

uint32 sub_800D56A8(uint32 option);
uint32 sub_800D56CC(uint32 option, uint32 default_value);
uint32 sub_800D5714(uint32 option);
uint32 sub_800D5738(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800D57B8(uint32 option, uint32 vector_address);
uint32 sub_800D57E8(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800D58D8(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800D5B98(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800D63C4(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800D6138(uint32 actor_address);
uint32 sub_800D64F0(uint32 flags, uint32 duration);
uint32 sub_800D6590(uint32 message_id);
sint32 sub_800D6A0C(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800D6CD8(uint32 time_value, uint32 enable_value);
uint32 sub_800D6D84(uint32 message_id);
uint32 sub_800D663C(uint32 actor_address);

uint32 sub_800D3968(uint32 value, uint32 incoming_result);

uint32 sub_800CC130(uint32 actor_address, uint32 controller, uint32 output_address);

uint32 sub_800CC238(uint32 argument, uint32 context);

uint32 sub_800D6EB0(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D6FC0(uint32 argument, uint32 context);

uint32 sub_800D7308(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D73D8(uint32 argument, uint32 context);

uint32 sub_800D7158(uint32 actor_address);

uint32 sub_800D7254(uint32 actor_address);

uint32 sub_800D71DC(uint32 actor_address);

uint32 sub_800D5F20(uint32 resource, uint32 model_context, uint32 flags);

uint32 sub_800D5FBC(uint32 resource, uint32 model_context);

uint32 sub_800CABAC(uint32 actor_address);

uint32 sub_800D2718(uint32 actor_address);

uint32 sub_800D3940(uint32 index);

uint32 sub_800CB7F8(uint32 actor_address);

uint32 sub_800CB870(uint32 actor_address);

uint32 sub_800D5274(uint32 actor_address, uint32 unused_argument, uint32 context);

uint32 sub_800D549C(uint32 argument, uint32 context);

uint32 sub_800D3FEC(uint32 *output);

sint32 sub_800D3D04(sint32 divisor);

uint32 sub_800D3D44(uint32 *output);

uint32 sub_800D3D9C(uint32 *output);

uint32 sub_800D3DF4(uint32 *output);

uint32 sub_800D3E4C(uint32 *output);

uint32 sub_800D3EA4(uint32 *output);

static uint32 sub_800D3F94(uint32 *output);

uint32 sub_800D3EFC(uint32 *output);

uint32 sub_800CA4C0(uint32 actor_address);

uint32 sub_800CA5F4(uint32 actor_address);

uint32 sub_800CA6B8(uint32 actor_address);

uint32 sub_800CA710(uint32 actor_address);

uint32 sub_800CA758(uint32 actor_address, XportMemoryRef position_ref, XportMemoryRef rotation_ref, sint32 mode, uint32 context);

sint32 sub_800CABEC(void);

uint32 sub_800CAC6C(uint32 actor_address);

uint32 sub_800CAE28(uint32 actor_address);

uint32 sub_800CB0A0(void);

static uint32 sub_800D2148_s11i(uint32 actor_address, uint32 color);
uint32 sub_800D21E8(uint32 first_address, uint32 second_address, uint32 color);

static uint32 sub_800D5FDC_s11i(uint32 resource, uint32 model_context);

static uint32 sub_800D3AF4_s11i(void);
uint32 sub_800C6F84(uint32 actor_address);
uint32 sub_800D2788(uint32 actor_address);
uint32 sub_800D3AE4(void);

static uint32 sub_800D3BB0(uint32 unused_argument, uint32 output_address);
uint32 sub_800CB934(uint32 unused_argument, uint32 output_address);

uint32 sub_800CB990(uint32 unused_argument, uint32 output_address);

static uint32 sub_800CBAC8_s11i(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800CBF48(uint32 first_argument, uint32 second_argument);
uint32 sub_800D4C58(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800D4EC4(uint32 first_argument, uint32 second_argument);

uint32 sub_800D1280(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue);

static uint32 sub_800D02DC_s11i(uint32 actor_address, uint32 selector);
uint32 sub_800CBFCC(uint32 actor_address);
uint32 sub_800D0328(uint32 actor_address, uint32 callback);

static uint32 sub_800D1A38(uint32 container_address, uint32 point_address);
uint32 sub_800D1954(uint32 container_address, uint32 point_address, uint32 identifier);

uint32 sub_800D3988(void);

uint32 sub_800D6E30(uint32 actor_address);

static uint32 sub_800C6514_s11i(uint32 actor_address, uint32 second_argument, uint32 first_argument, uint32 columns, uint32 rows);
uint32 sub_800C6754(uint32 first_argument, uint32 second_argument);

static uint32 sub_800C6970_s11i(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800C69DC(uint32 first_argument, uint32 second_argument);

uint32 sub_800C6070(uint32 actor_address, uint32 identifier);

uint32 sub_800C60F4(uint32 actor_address, uint32 identifier);

static uint32 sub_800C6130(uint32 actor_address);
static uint32 sub_800C6200_s11i(uint32 actor_address);
uint32 sub_800C6394(uint32 actor_address);

static uint32 sub_800CB890_s11i(uint32 actor_address);
uint32 sub_800D3A64(uint32 group, uint32 identifier);
uint32 sub_800D4638(void);

uint32 sub_800D2674(uint32 actor_address);

uint32 sub_800D1B64(uint32 actor_address, uint32 first_argument, uint32 second_argument);

uint32 sub_800C5E18(uint32 actor_address, uint32 identifier);

uint32 sub_800D15D8(uint32 pose_address, uint32 selector, sint32 identifier, sint32 index, uint32 resource_address);
uint32 sub_800D1C2C(uint32 actor_address);
uint32 sub_800D1CBC(void);
uint32 sub_800D1D54(uint32 actor_address);


uint32 sub_800CC66C(sint32 first_angle, sint32 second_angle);

uint32 sub_800D1380(uint32 actor_address, uint32 pose_address, uint32 selector, uint32 identifier);

uint32 sub_800D11F0(uint32 actor_address);

uint32 sub_800CC8E0(uint32 actor_address);

static uint32 sub_800CEF08_s11i(uint32 actor_address);
static uint32 sub_800D0968_s11i(uint32 actor_address);
static uint32 sub_800D389C_s11i(uint32 actor_address);
uint32 sub_800D0360(uint32 actor_address);
uint32 sub_800D082C(uint32 actor_address);
uint32 sub_800D0884(uint32 actor_address);
uint32 sub_800D0B5C(uint32 actor_address);

uint32 sub_800D1B2C(uint32 container_address, uint32 point_address);

static uint32 sub_800D2494(uint32 actor_address, uint32 parent_address, sint32 joint_index);

uint32 sub_800CC2CC(uint32 actor_address);

uint32 sub_800D2508(uint32 reference_value, uint32 parent_address, sint32 joint_index, uint32 mode, uint32 unused_argument, uint32 source_address, uint32 configuration);

uint32 sub_800D006C(uint32 actor_address);
uint32 sub_800D605C(uint32 object_address, uint32 record_address);

static uint32 sub_800CD830(uint32 actor_address, sint32 state);
uint32 sub_800CC5F4(uint32 actor_address);

uint32 sub_800CB9EC(uint32 actor_address);

#endif
