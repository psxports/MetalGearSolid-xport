#ifndef S02D_H
#define S02D_H

#include "../common.h"

uint32 sub_800DE7F0(uint32 option);
uint32 sub_800DE814(uint32 option, uint32 default_value);
uint32 sub_800DE85C(uint32 option);
uint32 sub_800DE880(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800DE900(uint32 option, uint32 vector_address);
uint32 sub_800D6308(void);
uint32 sub_800DE930(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800DE9E0(void);
uint32 sub_800DEA20(uint32 destination_address, XportMemoryRef matrix, XportMemoryRef first_input, XportMemoryRef second_input);
uint32 sub_800DECE0(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800E367C(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800E33F0(uint32 actor_address);
uint32 sub_800E37A8(uint32 flags, uint32 duration);
uint32 sub_800E3848(uint32 message_id);
uint32 sub_800D71D4(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800DACE4(uint32 unused_parameter, uint32 vector_address);

uint32 sub_800D37D4(uint32 value, uint32 incoming_result);

uint32 sub_800DAB38(uint32 actor_address, uint32 controller, uint32 output_address);

uint32 sub_800DAC40(uint32 argument, uint32 context);

uint32 sub_800D9B60(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D9CEC(uint32 argument, uint32 context);

uint32 sub_800DD17C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DD298(uint32 argument, uint32 context);

uint32 sub_800DCE10(uint32 vertices_address, uint32 count, uint32 context);

uint32 sub_800DB64C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DB75C(uint32 argument, uint32 context);

uint32 sub_800DB530(uint32 actor_address);



uint32 sub_800E48B0(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E4980(uint32 argument, uint32 context);

uint32 sub_800E4700(uint32 actor_address);

uint32 sub_800E47FC(uint32 actor_address);

uint32 sub_800E4784(uint32 actor_address);

uint32 sub_800E2A1C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E2D6C(uint32 argument, uint32 context);

uint32 sub_800E2974(uint32 actor_address, uint32 incoming_result);

uint32 sub_800E3170(uint32 object_address, uint32 resource, uint32 flags);

uint32 sub_800E3274(uint32 resource, uint32 model_context);

uint32 sub_800E29BC(uint32 actor_address);

uint32 sub_800E305C(uint32 actor_address);

uint32 sub_800E267C(uint32 actor_address);

uint32 sub_800E31D8(uint32 resource, uint32 model_context, uint32 flags);

uint32 sub_800DA46C(uint32 actor_address);

uint32 sub_800C91B4(uint32 actor_address, uint32 incoming_result);

uint32 sub_800C8804(uint32 actor_address);

uint32 sub_800C8A24(uint32 actor_address);

uint32 sub_800D6C7C(uint32 actor_address, uint32 color);

uint32 sub_800D6D1C(uint32 first_address, uint32 second_address, uint32 color);

uint32 sub_800D5A24(uint32 actor_address);

uint32 sub_800D5AF4(uint32 actor_address);

uint32 sub_800D5C08(uint32 packets_address, uint32 position_address, uint32 unused_texture_name_address, uint32 y_offset);

uint32 sub_800D395C(uint32 vector_address, uint32 flags);

uint32 sub_800D39B8(void);

uint32 sub_800D3A84(void);

static uint32 sub_800D377C(uint32 value);

static uint32 sub_800D3A24(void);

static uint32 sub_800D37F4(void);

uint32 sub_800D3858(void);

uint32 sub_800CDD98(uint32 actor_address, uint32 mode);

uint32 sub_800D0A08(uint32 actor_address);

uint32 sub_800CEDD8(uint32 packets_address, uint32 mode);

uint32 sub_800D0AA0(uint32 actor_address);

uint32 sub_800D0C8C(uint32 actor_address);

uint32 sub_800D0D00(uint32 actor_address);

uint32 sub_800D043C(uint32 actor_address);

uint32 sub_800D0B14(uint32 actor_address);

uint32 sub_800D0E44(uint32 actor_address);

uint32 sub_800D1170(uint32 actor_address);

uint32 sub_800D0ED4(uint32 actor_address);

static uint32 sub_800D1060(uint32 actor_address);

uint32 sub_800D0F2C(uint32 actor_address);

static uint32 sub_800D0F88(uint32 actor_address);

uint32 sub_800D1408(uint32 actor_address);

uint32 sub_800D14A4(uint32 actor_address);

uint32 sub_800D1574(uint32 actor_address);

uint32 sub_800D1710(uint32 actor_address);

uint32 sub_800D1218(uint32 actor_address);

uint32 sub_800D3D7C(uint32 *output);

uint32 sub_800D3DD0(uint32 *output);

uint32 sub_800D3E2C(uint32 *output);

sint32 sub_800D3D3C(sint32 divisor);

uint32 sub_800D89D4(uint32 actor_address);

uint32 sub_800D88D8(uint32 actor_address);

uint32 sub_800D8AC0(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D8CD0(uint32 argument, uint32 context);

uint32 sub_800D866C(uint32 actor_address);

uint32 sub_800D1774(uint32 actor_address);

uint32 sub_800E3294(uint32 resource, uint32 model_context);

uint32 sub_800D9D80(uint32 actor_address);

uint32 sub_800D9EB4(uint32 actor_address);

uint32 sub_800D9F78(uint32 actor_address);

uint32 sub_800D9FD0(uint32 actor_address);

uint32 sub_800DA018(uint32 actor_address, XportMemoryRef position_ref, XportMemoryRef rotation_ref, sint32 mode, uint32 context);

sint32 sub_800DA4AC(void);

uint32 sub_800DA52C(uint32 actor_address);

static uint32 sub_800DA6E8(uint32 actor_address);

uint32 sub_800DA960(void);

static uint32 sub_800C8678(uint32 actor_address);

uint32 sub_800C85BC(uint32 actor_address);

uint32 sub_800C8790(void);

static uint32 sub_800D1608_s02d(uint32 actor_address);

static uint32 sub_800D1698(uint32 actor_address);

static void sub_800D3764(uint32 index, uint32 value);

uint32 sub_800C9278(uint32 unused_argument, uint32 output_address);
uint32 sub_800C92D4(uint32 unused_argument, uint32 output_address);

uint32 sub_800C9330(uint32 unused_argument, uint32 output_address);

uint32 sub_800C91D4(uint32 actor_address);

static uint32 sub_800C9998(uint32 first_argument, uint32 second_argument);
static uint32 sub_800CF408(uint32 actor_address, uint32 record_address);
static uint32 sub_800D49D0(uint32 actor_address, uint32 record_address);
static uint32 sub_800D57F8(uint32 first_argument, uint32 second_argument);
static uint32 sub_800DE344_s02d(uint32 actor_address, uint32 first_argument, uint32 second_argument);
static uint32 sub_800DF530(uint32 first_argument, uint32 second_argument);
static uint32 sub_800E1218(uint32 first_argument, uint32 second_argument);
static uint32 sub_800E3F5C_s02d(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800C94D8(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800D5328(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800DBC7C(uint32 actor_address, uint32 argument);
uint32 sub_800DBE34(uint32 argument);
uint32 sub_800DE444(uint32 first_argument, uint32 second_argument);
uint32 sub_800DF468(uint32 actor_address, uint32 unused_first, uint32 unused_second);
uint32 sub_800E002C(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800E012C(uint32 first_argument, uint32 second_argument);
uint32 sub_800E10C8(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800E3C94(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800E3D64(uint32 first_argument, uint32 second_argument);
uint32 sub_800E3FC0(uint32 first_argument, uint32 second_argument);

uint32 sub_800D5DB4(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue);

uint32 sub_800CE1D4(uint32 actor_address, uint32 selector);
uint32 sub_800CE220(uint32 actor_address, uint32 callback);
uint32 sub_800D036C(uint32 actor_address);
uint32 sub_800D03FC(uint32 actor_address);
uint32 sub_800D1930(uint32 actor_address);
uint32 sub_800D19C4(uint32 actor_address);
uint32 sub_800D1A34(uint32 actor_address);
uint32 sub_800DA9D4(uint32 actor_address);

uint32 sub_800D6488(uint32 container_address, uint32 point_address, uint32 identifier);
uint32 sub_800D656C(uint32 container_address, uint32 point_address);

static uint32 sub_800D5260(void);
uint32 sub_800CE2E0(uint32 actor_address);
uint32 sub_800CE7E8(uint32 actor_address);
uint32 sub_800D5018(void);

uint32 sub_800C6248(uint32 actor_address);

uint32 sub_800C647C(void);

static uint32 sub_800CCFCC(uint32 actor_address, uint32 frame);
uint32 sub_800CD07C(uint32 actor_address, uint32 frame);
uint32 sub_800CD1F8(uint32 actor_address, uint32 frame);
uint32 sub_800CD394(uint32 actor_address, uint32 frame);

uint32 sub_800C7FFC(uint32 actor_address, uint32 second_argument, uint32 first_argument, uint32 columns, uint32 rows);
uint32 sub_800C823C(uint32 first_argument, uint32 second_argument);

uint32 sub_800C7B58(uint32 actor_address, uint32 identifier);

uint32 sub_800C7BDC(uint32 actor_address, uint32 identifier);

uint32 sub_800C7C18(uint32 actor_address);
uint32 sub_800C7CE8(uint32 actor_address);
uint32 sub_800C7E7C(uint32 actor_address);

uint32 sub_800D6698(uint32 actor_address, uint32 first_argument, uint32 second_argument);

static uint32 sub_800C7900(uint32 actor_address, uint32 identifier);

static uint32 sub_800D610C_s02d(uint32 pose_address, uint32 selector, sint32 identifier, sint32 index, uint32 resource_address);
uint32 sub_800D6760(uint32 actor_address);
uint32 sub_800D67F0(void);
uint32 sub_800D6888(uint32 actor_address);


uint32 sub_800CA198(sint32 first_angle, sint32 second_angle);

uint32 sub_800D5EB4(uint32 actor_address, uint32 pose_address, uint32 selector, uint32 identifier);

static uint32 sub_800D5D24_s02d(uint32 actor_address);

uint32 sub_800CA38C(uint32 actor_address);

static uint32 sub_800CE790_s02d(uint32 actor_address);
static uint32 sub_800CE8E8_s02d(uint32 actor_address);
uint32 sub_800CCC94(uint32 actor_address);
uint32 sub_800CE258(uint32 actor_address);
uint32 sub_800CEB08(uint32 actor_address);
uint32 sub_800D3664(uint32 actor_address);

uint32 sub_800D6660(uint32 container_address, uint32 point_address);

static uint32 sub_800D6FC8(uint32 actor_address, uint32 parent_address, sint32 joint_index);

static uint32 sub_800C9A1C(uint32 actor_address);

uint32 sub_800D703C(uint32 reference_value, uint32 parent_address, sint32 joint_index, uint32 mode, uint32 unused_argument, uint32 source_address, uint32 configuration);

static uint32 sub_800D43F4_s02d(uint32 target_value, uint32 record_address);

static uint32 sub_800D0014_s02d(uint32 actor_address);
static uint32 sub_800D2E88_s02d(uint32 actor_address);
static uint32 sub_800D343C(uint32 actor_address);
uint32 sub_800D2A4C(uint32 actor_address);
uint32 sub_800D2B64(uint32 actor_address);
uint32 sub_800D2D64(uint32 actor_address);
uint32 sub_800DF068(uint32 actor_address, uint32 packet_address);
uint32 sub_800DF6DC(uint32 actor_address);

uint32 sub_800DF5D0(uint32 source_address, uint32 value, uint32 mode);


static uint32 sub_800D3BE8_s02d(void);
static uint32 sub_800D4240(uint32 record_address);
uint32 sub_800D3E94(uint32 selected_sound);
uint32 sub_800D4158(uint32 actor_address);

static uint32 sub_800CE028(uint32 actor_address);
static uint32 sub_800D3F54_s02d(void);
static uint32 sub_800E3314_s02d(uint32 object_address, uint32 record_address);
uint32 sub_800D4F90(uint32 actor_address);

static uint32 sub_800C9CD8_s02d(uint32 actor_address);
uint32 sub_800C9B04(void);
uint32 sub_800C9D94(uint32 actor_address);
uint32 sub_800CFD9C(uint32 actor_address);
uint32 sub_800D0218(uint32 actor_address);
uint32 sub_800D61D4(uint32 index, uint32 output_address);

static uint32 sub_800CF69C_s02d(void);
static uint32 sub_800D1894(uint32 actor_address);
uint32 sub_800CF970(uint32 actor_address);
uint32 sub_800D0974(uint32 actor_address);
uint32 sub_800D17F8(uint32 actor_address);
uint32 sub_800D1D0C(uint32 actor_address);

uint32 sub_800CE6E8(uint32 actor_address);
uint32 sub_800CEB78(uint32 actor_address);
uint32 sub_800D6318(uint32 container_address, uint32 point_address, sint32 first_value, sint32 second_value, sint32 third_value);

uint32 sub_800CE364(void);
uint32 sub_800CE524(uint32 actor_address);
uint32 sub_800D00F0(uint32 actor_address);
uint32 sub_800D1DE0(uint32 actor_address);
uint32 sub_800D300C(uint32 actor_address);

void sub_800E1BD0(uint32 packet_address, sint32 packet_count);
void sub_800E4D80(uint32 packet_address);

static uint32 sub_800CB4E8(uint32 actor_address, sint32 state);
uint32 sub_800CC0B8(uint32 actor_address, sint32 state);

uint32 sub_800E23E8(uint32 actor_address, uint32 owner_value, uint32 source_value, uint32 side_length, uint32 mode);

static uint32 sub_800E24B4_s02d(uint32 owner_value, uint32 source_value, uint32 side_length, uint32 mode);

uint32 sub_800CBD40(uint32 actor_address, sint32 state);

static uint32 sub_800C938C(uint32 actor_address);

static uint32 sub_800CFBC8_s02d(uint32 actor_address);
uint32 sub_800CFED4(uint32 actor_address);
uint32 sub_800D0254(uint32 actor_address);

uint32 sub_800CABE8(uint32 actor_address, sint32 state);
uint32 sub_800CFE34(uint32 actor_address);

static uint32 sub_800CCEE8(uint32 actor_address, sint32 state);
uint32 sub_800D1C80(uint32 actor_address);
uint32 sub_800D31F0(uint32 actor_address);

uint32 sub_800CA1EC(uint32 actor_address);
uint32 sub_800CAF4C(uint32 actor_address, sint32 state);

static uint32 sub_800CAB08(uint32 actor_address, sint32 state);
uint32 sub_800C9468(uint32 actor_address);
uint32 sub_800CFF78(uint32 actor_address);

uint32 sub_800CB0DC(uint32 actor_address, sint32 state);
uint32 sub_800CF724(uint32 actor_address);

static uint32 sub_800D0658_s02d(uint32 actor_address);
uint32 sub_800C8AD4(uint32 actor_address);


#endif
