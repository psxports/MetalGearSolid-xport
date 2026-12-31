#ifndef VR06_H
#define VR06_H

#include "../common.h"

uint32 sub_800D9D24(uint32 option);
uint32 sub_800D9D48(uint32 option, uint32 default_value);
uint32 sub_800D9D90(uint32 option);
uint32 sub_800D9DB4(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800D9E34(uint32 option, uint32 vector_address);
uint32 sub_800D5668(void);
uint32 sub_800D9E64(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800D9F54(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800DA214(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800DAD68(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800DAADC(uint32 actor_address);
uint32 sub_800DAE94(uint32 flags, uint32 duration);
uint32 sub_800DAF34(uint32 message_id);
uint32 sub_800D7790(uint32 unused_parameter, uint32 vector_address);

void sub_800E2C3C(uint32 actor_address);

uint32 sub_800D2B34(uint32 value, uint32 incoming_result);

uint32 sub_800D75F4(uint32 actor_address, uint32 controller, uint32 output_address);

uint32 sub_800D76FC(uint32 argument, uint32 context);

uint32 sub_800D67E8(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D6974(uint32 argument, uint32 context);

uint32 sub_800DA8D4(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DAA48(uint32 argument, uint32 context);

uint32 sub_800D6F28(uint32 actor_address);

uint32 sub_800C8670(uint32 actor_address, uint32 incoming_result);

uint32 sub_800C7CC0(uint32 actor_address);

uint32 sub_800C7EE0(uint32 actor_address);

uint32 sub_800E1514(void);

uint64 sub_800E3008(uint32 actor_address);

uint32 sub_800E3694(uint32 owner_address, uint32 script_address);
uint32 sub_800E3520(uint32 actor_address, uint32 script_address);

uint32 sub_800DBFF8(uint32 actor_address, uint32 texture_hash, uint32 packet_address, uint32 x, uint32 y);

uint32 sub_800DC120(uint32 actor_address);

uint32 sub_800DC21C(uint32 actor_address);

uint32 sub_800DC4D0(uint32 actor_address);

uint32 sub_800DC6A0(uint32 actor_address);

uint32 sub_800DC82C(uint32 actor_address);

uint32 sub_800DCA00(uint32 actor_address, uint32 script_address);

uint32 sub_800DC30C(uint32 actor_address, uint32 script_address);

uint32 sub_800DC44C(uint32 unused_argument, uint32 script_address);

uint32 sub_800DCC38(uint32 unused_argument, uint32 script_address);

uint32 sub_800DE470(uint32 actor_address, uint32 script_address);

uint32 sub_800DE588(uint32 unused_argument, uint32 script_address);

uint32 sub_800D8470(uint32 actor_address, uint32 position_address, uint32 parameter, uint32 mode);

uint32 sub_800D87B0(uint32 position_address, uint32 parameter, uint32 mode);

uint32 sub_800D4D84(uint32 actor_address);

uint32 sub_800D2CBC(uint32 vector_address, uint32 flags);

uint32 sub_800D2D84(void);

uint32 sub_800D2D18(void);

uint32 sub_800D2DE4(void);

uint32 sub_800D2ADC(uint32 value);

uint32 sub_800D2B54(void);

static uint32 sub_800D4E54(uint32 actor_address);

uint32 sub_800D4F68(uint32 packets_address, uint32 position_address, uint32 unused_texture_name_address, uint32 y_offset);

uint32 sub_800D2BB8(void);

uint32 sub_800CD254(uint32 actor_address, uint32 mode);

uint32 sub_800CFD68(uint32 actor_address);

uint32 sub_800CE138(uint32 packets_address, uint32 mode);

uint32 sub_800CFE00(uint32 actor_address);

uint32 sub_800CFFEC(uint32 actor_address);

uint32 sub_800D0060(uint32 actor_address);

uint32 sub_800CF79C(uint32 actor_address);

uint32 sub_800CFE74(uint32 actor_address);

uint32 sub_800D01A4(uint32 actor_address);

uint32 sub_800D04D0(uint32 actor_address);

uint32 sub_800D0234(uint32 actor_address);

uint32 sub_800D03C0(uint32 actor_address);

uint32 sub_800D028C(uint32 actor_address);

uint32 sub_800D02E8(uint32 actor_address);

uint32 sub_800D0768(uint32 actor_address);

uint32 sub_800D0804(uint32 actor_address);

uint32 sub_800D08D4(uint32 actor_address);

uint32 sub_800D0968(uint32 actor_address);

uint32 sub_800D0A70(uint32 actor_address);

uint32 sub_800D0578(uint32 actor_address);

uint32 sub_800D3130(uint32 *output);

static uint32 sub_800D318C(uint32 *output);

sint32 sub_800D309C(sint32 divisor);

uint32 sub_800D0AD4(uint32 actor_address);

sint32 sub_800D6F68(void);

uint32 sub_800D6FE8(uint32 actor_address);

uint32 sub_800D71A4(uint32 actor_address);

uint32 sub_800D741C(void);

static uint32 sub_800D7DE4(uint32 actor_address, uint32 argument, uint32 context);
static uint32 sub_800D8114(uint32 argument, uint32 context);


static uint32 sub_800D09F8(uint32 actor_address);

static uint32 sub_800D5FDC_vr06(uint32 actor_address, uint32 color);
static uint32 sub_800D607C(uint32 first_address, uint32 second_address, uint32 color);

static uint32 sub_800E19C0(uint32 current_address, uint32 target_address, uint32 packets_address, uint32 panel_address);
uint32 sub_800E1B0C(uint32 record_address);
uint32 sub_800E2E30(uint32 actor_address);
uint32 sub_800E30A0(uint32 actor_address);

static uint32 sub_800D30DC_vr06(uint32 *output);

void sub_800D2AC4(uint32 index, uint32 value);

static uint32 sub_800C8790(uint32 unused_argument, uint32 output_address);
uint32 sub_800C8734(uint32 unused_argument, uint32 output_address);

uint32 sub_800C87EC(uint32 unused_argument, uint32 output_address);

uint32 sub_800C8690(uint32 actor_address);

static uint32 sub_800CE768(uint32 actor_address, uint32 record_address);
static uint32 sub_800D4688_vr06(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800C8994(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800C8E54(uint32 first_argument, uint32 second_argument);
uint32 sub_800D3D30(uint32 actor_address, uint32 record_address);
uint32 sub_800D4B58(uint32 first_argument, uint32 second_argument);
uint32 sub_800D6D88(uint32 actor_address, uint32 argument);
uint32 sub_800D6E24(uint32 argument);

uint32 sub_800D5114(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue);

static uint32 sub_800CF75C(uint32 actor_address);
uint32 sub_800CD690(uint32 actor_address, uint32 selector);
uint32 sub_800CD6DC(uint32 actor_address, uint32 callback);
uint32 sub_800CF6CC(uint32 actor_address);
uint32 sub_800D0C90(uint32 actor_address);
uint32 sub_800D0D24(uint32 actor_address);
uint32 sub_800D0D94(uint32 actor_address);
uint32 sub_800D7490(uint32 actor_address);

static uint32 sub_800D57E8(uint32 container_address, uint32 point_address, uint32 identifier);
uint32 sub_800D58CC(uint32 container_address, uint32 point_address);

static uint32 sub_800CDCA4(uint32 actor_address);
static uint32 sub_800D45C0(void);
uint32 sub_800CD79C(uint32 actor_address);
uint32 sub_800D4378(void);

uint32 sub_800D6C48(uint32 actor_address);
uint32 sub_800E05A4(uint32 packet_address, uint32 frame);

static uint32 sub_800DF0FC_vr06(uint32 rectangle_address);

static uint32 sub_800CC850_vr06(uint32 actor_address, uint32 frame);
uint32 sub_800CC488(uint32 actor_address, uint32 frame);
uint32 sub_800CC538(uint32 actor_address, uint32 frame);
uint32 sub_800CC6B4(uint32 actor_address, uint32 frame);

uint32 sub_800C6B48(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800C6BB4(uint32 first_argument, uint32 second_argument);

uint32 sub_800D59F8(uint32 actor_address, uint32 first_argument, uint32 second_argument);

static uint32 sub_800D546C_vr06(uint32 pose_address, uint32 selector, sint32 identifier, sint32 index, uint32 resource_address);
static uint32 sub_800D5B50_vr06(void);
uint32 sub_800D5AC0(uint32 actor_address);
uint32 sub_800D5BE8(uint32 actor_address);


uint32 sub_800C9654(sint32 first_angle, sint32 second_angle);

uint32 sub_800D5214(uint32 actor_address, uint32 pose_address, uint32 selector, uint32 identifier);

static uint32 sub_800D5084(uint32 actor_address);

uint32 sub_800C9848(uint32 actor_address);

uint32 sub_800CC150(uint32 actor_address);
uint32 sub_800CD714(uint32 actor_address);
uint32 sub_800CDC4C(uint32 actor_address);
uint32 sub_800CDDA4(uint32 actor_address);
uint32 sub_800CDFC4(uint32 actor_address);
uint32 sub_800D29C4(uint32 actor_address);

static uint32 sub_800D59C0(uint32 container_address, uint32 point_address);

uint32 sub_800D6328(uint32 actor_address, uint32 parent_address, sint32 joint_index);

uint32 sub_800C8ED8(uint32 actor_address);

static uint32 sub_800D639C(uint32 reference_value, uint32 parent_address, sint32 joint_index, uint32 mode, uint32 unused_argument, uint32 source_address, uint32 configuration);

static uint32 sub_800D3754_vr06(uint32 target_value, uint32 record_address);

static uint32 sub_800CF374_vr06(uint32 actor_address);
static uint32 sub_800D21E8_vr06(uint32 actor_address);
uint32 sub_800D1DAC(uint32 actor_address);
uint32 sub_800D1EC4(uint32 actor_address);
uint32 sub_800D20C4(uint32 actor_address);
uint32 sub_800D279C(uint32 actor_address);

static uint32 sub_800D2F48_vr06(void);
static uint32 sub_800D34B8(uint32 actor_address);
static uint32 sub_800D35A0_vr06(uint32 record_address);
uint32 sub_800D31F4(uint32 selected_sound);

uint32 sub_800CD4E4(uint32 actor_address);
uint32 sub_800D32B4(void);
uint32 sub_800D42F0(uint32 actor_address);

uint32 sub_800C8FC0(void);
uint32 sub_800C9194(uint32 actor_address);
uint32 sub_800C9250(uint32 actor_address);
uint32 sub_800CF0FC(uint32 actor_address);
uint32 sub_800CF578(uint32 actor_address);
uint32 sub_800D5534(uint32 index, uint32 output_address);

static uint32 sub_800D0B58(uint32 actor_address);
uint32 sub_800CE9FC(void);
uint32 sub_800CECD0(uint32 actor_address);
uint32 sub_800CFCD4(uint32 actor_address);
uint32 sub_800D0BF4(uint32 actor_address);
uint32 sub_800D106C(uint32 actor_address);

uint32 sub_800CDBA4(uint32 actor_address);
uint32 sub_800CE034(uint32 actor_address);
uint32 sub_800D5678(uint32 container_address, uint32 point_address, sint32 first_value, sint32 second_value, sint32 third_value);

static uint32 sub_800D1140(uint32 actor_address);
uint32 sub_800CD820(void);
uint32 sub_800CD9E0(uint32 actor_address);
uint32 sub_800CF450(uint32 actor_address);
uint32 sub_800D236C(uint32 actor_address);

static void sub_800E37B0_vr06(uint32 packet_address);
void sub_800D9234(uint32 packet_address, sint32 packet_count);

static uint32 sub_800CA9A4(uint32 actor_address, sint32 state);
uint32 sub_800CB574(uint32 actor_address, sint32 state);

uint32 sub_800D9A4C(uint32 actor_address, uint32 owner_value, uint32 source_value, uint32 side_length, uint32 mode);

uint32 sub_800D9B18(uint32 owner_value, uint32 source_value, uint32 side_length, uint32 mode);

uint32 sub_800CB1FC(uint32 actor_address, sint32 state);

static uint32 sub_800C8848(uint32 actor_address);

static uint32 sub_800CEF28_vr06(uint32 actor_address);
static uint32 sub_800CF234(uint32 actor_address);
static uint32 sub_800CF5B4(uint32 actor_address);

static uint32 sub_800CA0A4_vr06(uint32 actor_address, sint32 state);
uint32 sub_800CE9FC_vr06(uint32 actor_address);
uint32 sub_800CF194(uint32 actor_address);
uint32 sub_800D0FE0(uint32 actor_address);

uint32 sub_800CC3A4(uint32 actor_address, sint32 state);
uint32 sub_800D2550(uint32 actor_address);

uint32 sub_800C96A8(uint32 actor_address);
uint32 sub_800CA408(uint32 actor_address, sint32 state);

uint32 sub_800C8924(uint32 actor_address);
uint32 sub_800C9FC4(uint32 actor_address, sint32 state);
uint32 sub_800CF2D8(uint32 actor_address);

uint32 sub_800CA598(uint32 actor_address, sint32 state);
uint32 sub_800CEA84(uint32 actor_address);

static uint32 sub_800CF9B8_vr06(uint32 actor_address);
uint32 sub_800C7F90(uint32 actor_address);


#endif
