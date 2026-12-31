#ifndef S16C_H
#define S16C_H

#include "../common.h"

uint32 sub_800DD57C(uint32 option);
uint32 sub_800DD5A0(uint32 option, uint32 default_value);
uint32 sub_800DD5E8(uint32 option);
uint32 sub_800DD60C(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800DD68C(uint32 option, uint32 vector_address);
uint32 sub_800D39B0(void);
uint32 sub_800DD6BC(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800DD76C(void);
uint32 sub_800DD7AC(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800DDA6C(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800DEB2C(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800DE8A0(uint32 actor_address);
uint32 sub_800DEC58(uint32 flags, uint32 duration);
uint32 sub_800DECF8(uint32 message_id);
sint32 sub_800DF174(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800DF440(uint32 time_value, uint32 enable_value);
uint32 sub_800DF4EC(uint32 message_id);
uint32 sub_800DEDA4(uint32 actor_address);
uint32 sub_800D487C(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800DB814(uint32 unused_parameter, uint32 vector_address);
sint32 sub_800DB86C(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800DBD10(uint32 argument, uint32 context);
uint32 sub_800DB310(uint32 actor_address);

uint32 sub_800D0E7C(uint32 value, uint32 incoming_result);

uint32 sub_800D91A0(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D9480(uint32 argument, uint32 context);

uint32 sub_800D832C(uint32 actor_address, uint32 controller, uint32 output_address);

uint32 sub_800D8434(uint32 argument, uint32 context);

uint32 sub_800DF618(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DF728(uint32 argument, uint32 context);

uint32 sub_800D7208(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D7394(uint32 argument, uint32 context);

uint32 sub_800D7C60(uint32 actor_address);

uint32 sub_800C685C(uint32 actor_address, uint32 incoming_result);

uint32 sub_800C5EAC(uint32 actor_address);

uint32 sub_800D4324(uint32 actor_address, uint32 color);

uint32 sub_800D43C4(uint32 first_address, uint32 second_address, uint32 color);

uint32 sub_800D30CC(uint32 actor_address);

uint32 sub_800D319C(uint32 actor_address);

uint32 sub_800D32B0(uint32 packets_address, uint32 position_address, uint32 unused_texture_name_address, uint32 y_offset);

uint32 sub_800D1004(uint32 vector_address, uint32 flags);

uint32 sub_800D10CC(void);

uint32 sub_800D1060(void);

uint32 sub_800D112C(void);

uint32 sub_800D0E24(uint32 value);

uint32 sub_800D0E9C(void);

uint32 sub_800D0F00(void);

uint32 sub_800CB440(uint32 actor_address, uint32 mode);

uint32 sub_800CE0B0(uint32 actor_address);

uint32 sub_800CC480(uint32 packets_address, uint32 mode);

uint32 sub_800CE148(uint32 actor_address);

uint32 sub_800CE334(uint32 actor_address);

uint32 sub_800CE3A8(uint32 actor_address);

uint32 sub_800CDAE4(uint32 actor_address);

uint32 sub_800CE1BC(uint32 actor_address);

uint32 sub_800CE4EC(uint32 actor_address);

uint32 sub_800CE818(uint32 actor_address);

static uint32 sub_800CE57C(uint32 actor_address);

uint32 sub_800CE708(uint32 actor_address);

uint32 sub_800CE5D4(uint32 actor_address);

uint32 sub_800CE630(uint32 actor_address);

uint32 sub_800CEAB0(uint32 actor_address);

uint32 sub_800CEB4C(uint32 actor_address);

uint32 sub_800CEC1C(uint32 actor_address);

uint32 sub_800CED40(uint32 actor_address);

uint32 sub_800CEDB8(uint32 actor_address);

uint32 sub_800CE8C0(uint32 actor_address);

uint32 sub_800D1424(uint32 *output);

uint32 sub_800D607C(uint32 actor_address);

uint32 sub_800D5F80(uint32 actor_address);

uint32 sub_800D6168(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D6378(uint32 argument, uint32 context);

uint32 sub_800D5D14(uint32 actor_address);

static uint32 sub_800CEE1C(uint32 actor_address);

uint32 sub_800D7574(uint32 actor_address);

uint32 sub_800D76A8(uint32 actor_address);

uint32 sub_800D776C(uint32 actor_address);

uint32 sub_800D77C4(uint32 actor_address);

uint32 sub_800D780C(uint32 actor_address, XportMemoryRef position_ref, XportMemoryRef rotation_ref, sint32 mode, uint32 context);

sint32 sub_800D7CA0(void);

uint32 sub_800D7D20(uint32 actor_address);

uint32 sub_800D7EDC(uint32 actor_address);

uint32 sub_800D8154(void);

uint32 sub_800DFC5C(void);

uint32 sub_800DFD5C(void);

uint32 sub_800DFD8C(void);

uint32 sub_800DF824(void);

uint32 sub_800DFA04(uint32 actor_address, uint32 red, uint32 green, uint32 blue);

uint32 sub_800DFB0C(uint32 red, uint32 green, uint32 blue);

uint32 sub_800DFBBC(void);

uint32 sub_800DB134(uint32 actor_address);

uint32 sub_800DB1D4(uint32 actor_address);

static uint32 sub_800DA53C(uint32 actor_address);

uint32 sub_800DA6D4(uint32 actor_address);

uint32 sub_800DB184(uint32 actor_address);

uint32 sub_800DAF68(uint32 actor_address);

uint32 sub_800DAE4C(uint32 actor_address);

uint32 sub_800DAB64(uint32 actor_address);

uint32 sub_800DAEA0(uint32 actor_address);

uint32 sub_800DAD24(uint32 actor_address);

uint32 sub_800DA874(uint32 actor_address);

uint32 sub_800DAAF8(uint32 actor_address);

uint32 sub_800DAA34(uint32 actor_address, uint32 voice_command);

static uint32 sub_800CECB0(uint32 actor_address);

static sint32 sub_800D13E4_s16c(sint32 divisor);
static uint32 sub_800D14D4(uint32 *output);
uint32 sub_800D1478(uint32 *output);

static uint32 sub_800C60CC(uint32 actor_address);

uint32 sub_800DA664(uint32 actor_address);
void sub_800D0E0C(uint32 index, uint32 value);

static uint32 sub_800D86E0(uint32 unused_argument, uint32 output_address);
uint32 sub_800C6920(uint32 unused_argument, uint32 output_address);
uint32 sub_800C697C(uint32 unused_argument, uint32 output_address);
uint32 sub_800D8684(uint32 unused_argument, uint32 output_address);

uint32 sub_800C69D8(uint32 unused_argument, uint32 output_address);
uint32 sub_800D873C(uint32 unused_argument, uint32 output_address);

uint32 sub_800C687C(uint32 actor_address);

static uint32 sub_800C6B80_s16c(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800C7040(uint32 first_argument, uint32 second_argument);
uint32 sub_800CCAB0(uint32 actor_address, uint32 record_address);
uint32 sub_800D2078(uint32 actor_address, uint32 record_address);
uint32 sub_800D29D0(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800D2EA0(uint32 first_argument, uint32 second_argument);
uint32 sub_800D74F0(uint32 argument);
uint32 sub_800DC968(uint32 actor_address, uint32 argument);
uint32 sub_800DCB20(uint32 argument);
uint32 sub_800DCFA4(uint32 actor_address, uint32 unused_first, uint32 unused_second);
uint32 sub_800DD06C(uint32 first_argument, uint32 second_argument);

static uint32 sub_800D345C(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue);
uint32 sub_800D961C(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue);

static uint32 sub_800CF0DC(uint32 actor_address);
static uint32 sub_800DA214(uint32 flags);
uint32 sub_800CB87C(uint32 actor_address, uint32 selector);
uint32 sub_800CB8C8(uint32 actor_address, uint32 callback);
uint32 sub_800CDA14(uint32 actor_address);
uint32 sub_800CDAA4(uint32 actor_address);
uint32 sub_800CEFD8(uint32 actor_address);
uint32 sub_800CF06C(uint32 actor_address);
uint32 sub_800D81C8(uint32 actor_address);

static uint32 sub_800D3C14(uint32 container_address, uint32 point_address);
uint32 sub_800D3B30(uint32 container_address, uint32 point_address, uint32 identifier);

uint32 sub_800CB988(uint32 actor_address);
uint32 sub_800CBE90(uint32 actor_address);
uint32 sub_800D26C0(void);
uint32 sub_800D2908(void);

static uint32 sub_800D85E0_s16c(uint32 actor_address);
uint32 sub_800D9A64(uint32 actor_address, uint32 identifier);
uint32 sub_800D9E78(uint32 actor_address);

static uint32 sub_800CAA3C(uint32 actor_address, uint32 frame);
uint32 sub_800CA674(uint32 actor_address, uint32 frame);
uint32 sub_800CA724(uint32 actor_address, uint32 frame);
uint32 sub_800CA8A0(uint32 actor_address, uint32 frame);

uint32 sub_800DF598(uint32 actor_address);

static uint32 sub_800D3D40(uint32 actor_address, uint32 first_argument, uint32 second_argument);

static uint32 sub_800D37B4_s16c(uint32 pose_address, uint32 selector, sint32 identifier, sint32 index, uint32 resource_address);
static uint32 sub_800D3E08_s16c(uint32 actor_address);
uint32 sub_800D3E98(void);
uint32 sub_800D3F30(uint32 actor_address);


static uint32 sub_800C7840(sint32 first_angle, sint32 second_angle);

uint32 sub_800D355C(uint32 actor_address, uint32 pose_address, uint32 selector, uint32 identifier);

uint32 sub_800D33CC(uint32 actor_address);

static uint32 sub_800CB900_s16c(uint32 actor_address);
uint32 sub_800CA33C(uint32 actor_address);
uint32 sub_800CBE38(uint32 actor_address);
uint32 sub_800CBF90(uint32 actor_address);
uint32 sub_800CC1B0(uint32 actor_address);
uint32 sub_800D0D0C(uint32 actor_address);

static uint32 sub_800D3D08_s16c(uint32 container_address, uint32 point_address);

uint32 sub_800D4670(uint32 actor_address, uint32 parent_address, sint32 joint_index);

uint32 sub_800C70C4(uint32 actor_address);

uint32 sub_800D46E4(uint32 reference_value, uint32 parent_address, sint32 joint_index, uint32 mode, uint32 unused_argument, uint32 source_address, uint32 configuration);

uint32 sub_800D1A9C(uint32 target_value, uint32 record_address);

static uint32 sub_800D0AE4(uint32 actor_address);
uint32 sub_800CD6BC(uint32 actor_address);
uint32 sub_800D00F4(uint32 actor_address);
uint32 sub_800D020C(uint32 actor_address);
uint32 sub_800D040C_dfc12435(uint32 actor_address);
uint32 sub_800D0530(uint32 actor_address);
uint32 sub_800DCBA4(uint32 actor_address, uint32 packet_address);
uint32 sub_800DD218(uint32 actor_address);

uint32 sub_800DD10C(uint32 source_address, uint32 value, uint32 mode);


static uint32 sub_800D1800(uint32 actor_address);
uint32 sub_800D1290(void);
uint32 sub_800D153C(uint32 selected_sound);
uint32 sub_800D18E8(uint32 record_address);

static uint32 sub_800D15FC(void);
uint32 sub_800CB6D0(uint32 actor_address);
uint32 sub_800D2638(uint32 actor_address);

static uint32 sub_800CD8C0(uint32 actor_address);
static uint32 sub_800D387C_s16c(uint32 index, uint32 output_address);
uint32 sub_800C71AC(void);
uint32 sub_800C7380(uint32 actor_address);
uint32 sub_800C743C(uint32 actor_address);
uint32 sub_800CD444(uint32 actor_address);

static uint32 sub_800CD018_s16c(uint32 actor_address);
static uint32 sub_800CE01C_s16c(uint32 actor_address);
uint32 sub_800CCD44(void);
uint32 sub_800CEEA0(uint32 actor_address);
uint32 sub_800CEF3C(uint32 actor_address);
uint32 sub_800CF3B4(uint32 actor_address);

static uint32 sub_800D39C0_s16c(uint32 container_address, uint32 point_address, sint32 first_value, sint32 second_value, sint32 third_value);
uint32 sub_800CBD90(uint32 actor_address);
uint32 sub_800CC220(uint32 actor_address);

static uint32 sub_800CBBCC_s16c(uint32 actor_address);
static uint32 sub_800CF488(uint32 actor_address);
uint32 sub_800CBA0C(void);
uint32 sub_800CD798(uint32 actor_address);
uint32 sub_800D06B4(uint32 actor_address);

void sub_800DDDF4(uint32 packet_address, sint32 packet_count);
void sub_800E039C(uint32 packet_address);

static uint32 sub_800C8B90(uint32 actor_address, sint32 state);
uint32 sub_800C9760(uint32 actor_address, sint32 state);

uint32 sub_800DE60C(uint32 actor_address, uint32 owner_value, uint32 source_value, uint32 side_length, uint32 mode);

uint32 sub_800DE6D8(uint32 owner_value, uint32 source_value, uint32 side_length, uint32 mode);

static uint32 sub_800DBAC8_s16c(uint32 actor_address, uint32 first_word, uint32 second_word, uint32 third_word, uint32 fourth_word, uint32 fifth_word, uint32 sixth_word);
static uint32 sub_800DBDA4(uint32 first_word, uint32 second_word, uint32 third_word, uint32 fourth_word, uint32 fifth_word, uint32 sixth_word);

uint32 sub_800C93E8(uint32 actor_address, sint32 state);

uint32 sub_800C6A34(uint32 actor_address);

uint32 sub_800CD270(uint32 actor_address);
uint32 sub_800CD57C(uint32 actor_address);
uint32 sub_800CD8FC(uint32 actor_address);

uint32 sub_800C8290(uint32 actor_address, sint32 state);
uint32 sub_800CCD44_s16c(uint32 actor_address);
uint32 sub_800CD4DC(uint32 actor_address);
uint32 sub_800CF328(uint32 actor_address);

static uint32 sub_800CA590(uint32 actor_address, sint32 state);
static uint32 sub_800D0898(uint32 actor_address);

uint32 sub_800C7894(uint32 actor_address);
uint32 sub_800C85F4(uint32 actor_address, sint32 state);

uint32 sub_800C6B10(uint32 actor_address);
uint32 sub_800C81B0(uint32 actor_address, sint32 state);
uint32 sub_800CD620(uint32 actor_address);

uint32 sub_800C8784(uint32 actor_address, sint32 state);
uint32 sub_800CCDCC(uint32 actor_address);

static uint32 sub_800C617C(uint32 actor_address);
static uint32 sub_800CDD00_s16c(uint32 actor_address);
static uint32 sub_800D040C(uint32 actor_address);


#endif
