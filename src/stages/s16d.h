#ifndef S16D_H
#define S16D_H

#include "../common.h"

uint32 sub_800DF55C(uint32 option);
uint32 sub_800DF580(uint32 option, uint32 default_value);
uint32 sub_800DF5C8(uint32 option);
uint32 sub_800DF5EC(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800DF66C(uint32 option, uint32 vector_address);
uint32 sub_800D3DCC(void);
uint32 sub_800DF69C(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800DF74C(void);
uint32 sub_800DF78C(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800DFA4C(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800E104C(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800E0DC0(uint32 actor_address);
uint32 sub_800E1178(uint32 flags, uint32 duration);
uint32 sub_800E1218(uint32 message_id);
sint32 sub_800E1694(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800E1960(uint32 time_value, uint32 enable_value);
uint32 sub_800E1A0C(uint32 message_id);
uint32 sub_800E12C4(uint32 actor_address);
uint32 sub_800D4C98(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800DC3A8(uint32 unused_parameter, uint32 vector_address);
sint32 sub_800DC400(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800DC8A4(uint32 argument, uint32 context);
uint32 sub_800DC370(uint32 actor_address, uint32 incoming_result);
uint32 sub_800DBEA4(uint32 actor_address);

uint32 sub_800D1298(uint32 value, uint32 incoming_result);

uint32 sub_800D9D34(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DA014(uint32 argument, uint32 context);

uint32 sub_800D8EC0(uint32 actor_address, uint32 controller, uint32 output_address);

uint32 sub_800D8FC8(uint32 argument, uint32 context);

uint32 sub_800E2048(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E2158(uint32 argument, uint32 context);

uint32 sub_800E2524(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E2788(uint32 argument, uint32 context);

uint32 sub_800D7624(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D77B0(uint32 argument, uint32 context);

uint32 sub_800E0BB8(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E0D2C(uint32 argument, uint32 context);

uint32 sub_800E3114(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E31E4(uint32 argument, uint32 context);

uint32 sub_800E2F64(uint32 actor_address);

uint32 sub_800E3060(uint32 actor_address);

uint32 sub_800E2FE8(uint32 actor_address);

uint32 sub_800D87F4(uint32 actor_address);

uint32 sub_800C6C78(uint32 actor_address, uint32 incoming_result);

uint32 sub_800C62C8(uint32 actor_address);

uint32 sub_800C64E8(uint32 actor_address);

uint32 sub_800D4740(uint32 actor_address, uint32 color);

uint32 sub_800D47E0(uint32 first_address, uint32 second_address, uint32 color);

uint32 sub_800D34E8(uint32 actor_address);

uint32 sub_800D35B8(uint32 actor_address);

uint32 sub_800D147C(void);

uint32 sub_800D1548(void);

uint32 sub_800D1240(uint32 value);

static uint32 sub_800D14E8(void);

static uint32 sub_800D12B8(void);

static uint32 sub_800D36CC(uint32 packets_address, uint32 position_address, uint32 unused_texture_name_address, uint32 y_offset);

uint32 sub_800CE4CC(uint32 actor_address);

uint32 sub_800CB85C(uint32 actor_address, uint32 mode);

uint32 sub_800CE564(uint32 actor_address);

uint32 sub_800CE750(uint32 actor_address);

uint32 sub_800CE7C4(uint32 actor_address);

uint32 sub_800CDF00(uint32 actor_address);

uint32 sub_800CE5D8(uint32 actor_address);

uint32 sub_800CE908(uint32 actor_address);

uint32 sub_800CEC34(uint32 actor_address);

uint32 sub_800CE998(uint32 actor_address);

static uint32 sub_800CEB24(uint32 actor_address);

uint32 sub_800CE9F0(uint32 actor_address);

uint32 sub_800CEA4C(uint32 actor_address);

uint32 sub_800D1840(uint32 *output);

static uint32 sub_800D1894(uint32 *output);

uint32 sub_800D18F0(uint32 *output);

sint32 sub_800D1800(sint32 divisor);

uint32 sub_800D6498(uint32 actor_address);

static uint32 sub_800D639C(uint32 actor_address);

uint32 sub_800D6584(uint32 actor_address, uint32 argument, uint32 context);

static uint32 sub_800D6794(uint32 argument, uint32 context);

uint32 sub_800D6130(uint32 actor_address);

uint32 sub_800D7990(uint32 actor_address);

uint32 sub_800D7AC4(uint32 actor_address);

uint32 sub_800D7B88(uint32 actor_address);

uint32 sub_800D7BE0(uint32 actor_address);

uint32 sub_800D7C28(uint32 actor_address, XportMemoryRef position_ref, XportMemoryRef rotation_ref, sint32 mode, uint32 context);

sint32 sub_800D8834(void);

uint32 sub_800D88B4(uint32 actor_address);

uint32 sub_800D8A70(uint32 actor_address);

uint32 sub_800D8CE8(void);

uint32 sub_800E2CBC(void);

static uint32 sub_800E2DBC(void);

uint32 sub_800E2DEC(void);

static uint32 sub_800DE040(uint32 actor_address, uint32 record_index, uint32 position_address, uint32 rotation_address, uint32 width, uint32 height);

uint32 sub_800E2884(void);

uint32 sub_800E2A64(uint32 actor_address, uint32 red, uint32 green, uint32 blue);

uint32 sub_800E2B6C(uint32 red, uint32 green, uint32 blue);

static uint32 sub_800E2C1C(void);

uint32 sub_800DBCC8(uint32 actor_address);

uint32 sub_800DBD68(uint32 actor_address);

uint32 sub_800DB0D0(uint32 actor_address);

uint32 sub_800DB268(uint32 actor_address);

uint32 sub_800DBD18(uint32 actor_address);

static uint32 sub_800DBAFC(uint32 actor_address);

uint32 sub_800DB9E0(uint32 actor_address);

uint32 sub_800DB6F8(uint32 actor_address);

uint32 sub_800DBA34(uint32 actor_address);

uint32 sub_800DB8B8(uint32 actor_address);

uint32 sub_800DB408(uint32 actor_address);

uint32 sub_800DB68C(uint32 actor_address);

uint32 sub_800DB5C8(uint32 actor_address, uint32 voice_command);

static uint32 sub_800CF038(uint32 actor_address);
uint32 sub_800CECDC(uint32 actor_address);
uint32 sub_800CEF68(uint32 actor_address);
uint32 sub_800CF0CC(uint32 actor_address);

static uint32 sub_800C6234_s16d(uint32 argument, uint32 context);
uint32 sub_800C60F0(uint32 actor_address, uint32 argument, uint32 context);


static uint32 sub_800CF15C(uint32 actor_address);
uint32 sub_800CEECC(uint32 actor_address);
uint32 sub_800CF1D4(uint32 actor_address);
uint32 sub_800CF238(uint32 actor_address);

static uint32 sub_800D1420(uint32 vector_address, uint32 flags);

static uint32 sub_800D131C_s16d(void);
static uint32 sub_800DE204(uint32 actor_address);
uint32 sub_800DE448(void);

uint32 sub_800DB1F8(uint32 actor_address);
void sub_800D1228(uint32 index, uint32 value);

uint32 sub_800C6D3C(uint32 unused_argument, uint32 output_address);
uint32 sub_800C6D98(uint32 unused_argument, uint32 output_address);
uint32 sub_800D9218(uint32 unused_argument, uint32 output_address);
uint32 sub_800D9274(uint32 unused_argument, uint32 output_address);

uint32 sub_800C6DF4(uint32 unused_argument, uint32 output_address);
uint32 sub_800D92D0(uint32 unused_argument, uint32 output_address);

static uint32 sub_800C6C98(uint32 actor_address);

uint32 sub_800C6F9C(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800C745C(uint32 first_argument, uint32 second_argument);
uint32 sub_800CCECC(uint32 actor_address, uint32 record_address);
uint32 sub_800D2494(uint32 actor_address, uint32 record_address);
uint32 sub_800D2DEC(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800D32BC(uint32 first_argument, uint32 second_argument);
uint32 sub_800D790C(uint32 argument);
uint32 sub_800DE948(uint32 actor_address, uint32 argument);
uint32 sub_800DEB00(uint32 argument);
uint32 sub_800DEF84(uint32 actor_address, uint32 unused_first, uint32 unused_second);
uint32 sub_800DF04C(uint32 first_argument, uint32 second_argument);
uint32 sub_800E1E58(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800E1F28(uint32 first_argument, uint32 second_argument);

static uint32 sub_800DA1B0(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue);
uint32 sub_800D3878(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue);

static uint32 sub_800CBC98(uint32 actor_address, uint32 selector);
uint32 sub_800CBCE4(uint32 actor_address, uint32 callback);
uint32 sub_800CDE30(uint32 actor_address);
uint32 sub_800CDEC0(uint32 actor_address);
uint32 sub_800CF3F4(uint32 actor_address);
uint32 sub_800CF488(uint32 actor_address);
uint32 sub_800CF4F8(uint32 actor_address);
uint32 sub_800D8D5C(uint32 actor_address);
uint32 sub_800DADA8(uint32 flags);

uint32 sub_800D3F4C(uint32 container_address, uint32 point_address, uint32 identifier);
uint32 sub_800D4030(uint32 container_address, uint32 point_address);

static uint32 sub_800D2ADC(void);
uint32 sub_800CBDA4(uint32 actor_address);
uint32 sub_800CC2AC(uint32 actor_address);
uint32 sub_800D2D24(void);

uint32 sub_800D9174(uint32 actor_address);
uint32 sub_800DA5F8(uint32 actor_address, uint32 identifier);
uint32 sub_800DAA0C(uint32 actor_address);

uint32 sub_800E1FC8(uint32 actor_address);

static uint32 sub_800D415C(uint32 actor_address, uint32 first_argument, uint32 second_argument);

uint32 sub_800D3BD0(uint32 pose_address, uint32 selector, sint32 identifier, sint32 index, uint32 resource_address);
uint32 sub_800D4224(uint32 actor_address);
uint32 sub_800D42B4(void);
uint32 sub_800D434C(uint32 actor_address);


static uint32 sub_800C7C5C_s16d(sint32 first_angle, sint32 second_angle);

uint32 sub_800D3978(uint32 actor_address, uint32 pose_address, uint32 selector, uint32 identifier);

uint32 sub_800D37E8(uint32 actor_address);

uint32 sub_800C7E50(uint32 actor_address);

uint32 sub_800D8074(uint32 actor_address);
uint32 sub_800D82A4(uint32 actor_address);
uint32 sub_800D835C(uint32 actor_address);

static uint32 sub_800CA758_s16d(uint32 actor_address);
static uint32 sub_800CBD1C_s16d(uint32 actor_address);
static uint32 sub_800CC3AC_s16d(uint32 actor_address);
static uint32 sub_800D1128_s16d(uint32 actor_address);
uint32 sub_800CC254(uint32 actor_address);
uint32 sub_800CC5CC(uint32 actor_address);

uint32 sub_800DD210(uint32 packets_address, uint32 actor_address, uint32 enabled, uint32 side, uint32 mode, uint32 count);
uint32 sub_800DD964(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument);

uint32 sub_800DDA80(uint32 first_argument, uint32 second_argument, uint32 third_argument);

uint32 sub_800DDB30(uint32 saved_argument);

uint32 sub_800D4124(uint32 container_address, uint32 point_address);

uint32 sub_800D8424(uint32 actor_address, uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue);

uint32 sub_800D8668(uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue, uint32 unused_argument);

uint32 sub_800D4A8C(uint32 actor_address, uint32 parent_address, sint32 joint_index);

uint32 sub_800C74E0(uint32 actor_address);

uint32 sub_800D4B00(uint32 reference_value, uint32 parent_address, sint32 joint_index, uint32 mode, uint32 unused_argument, uint32 source_address, uint32 configuration);

static uint32 sub_800D1EB8_s16d(uint32 target_value, uint32 record_address);

static uint32 sub_800D0F00(uint32 actor_address);
uint32 sub_800CDAD8(uint32 actor_address);
uint32 sub_800D0510(uint32 actor_address);
uint32 sub_800D0628(uint32 actor_address);
uint32 sub_800D0828(uint32 actor_address);
uint32 sub_800D094C(uint32 actor_address);
uint32 sub_800DEB84(uint32 actor_address, uint32 packet_address);
uint32 sub_800DF1F8(uint32 actor_address);

uint32 sub_800DF0EC(uint32 source_address, uint32 value, uint32 mode);


static uint32 sub_800D1C1C(uint32 actor_address);
uint32 sub_800D16AC(void);
uint32 sub_800D1958(uint32 selected_sound);
uint32 sub_800D1D04(uint32 record_address);

uint32 sub_800DD070(void);
uint32 sub_800DD7C8(uint32 actor_address);

uint32 sub_800E32B8(uint32 packet_address);

uint32 sub_800CBAEC(uint32 actor_address);
uint32 sub_800D1A18(void);
uint32 sub_800D2A54(uint32 actor_address);

uint32 sub_800C75C8(void);
uint32 sub_800C779C(uint32 actor_address);
uint32 sub_800C7858(uint32 actor_address);
uint32 sub_800CD860(uint32 actor_address);
uint32 sub_800CDCDC(uint32 actor_address);
uint32 sub_800D3C98(uint32 index, uint32 output_address);

static uint32 sub_800CE438(uint32 actor_address);
static uint32 sub_800CF358(uint32 actor_address);
static uint32 sub_800CF7D0(uint32 actor_address);
uint32 sub_800CD160(void);
uint32 sub_800CD434(uint32 actor_address);
uint32 sub_800CF2BC(uint32 actor_address);

static uint32 sub_800CC63C(uint32 actor_address);
static uint32 sub_800D3DDC_s16d(uint32 container_address, uint32 point_address, sint32 first_value, sint32 second_value, sint32 third_value);
uint32 sub_800CC1AC(uint32 actor_address);

uint32 sub_800CBE28(void);
uint32 sub_800CBFE8(uint32 actor_address);
uint32 sub_800CDBB4(uint32 actor_address);
uint32 sub_800CF8A4(uint32 actor_address);
uint32 sub_800D0AD0(uint32 actor_address);

void sub_800DFDD4(uint32 packet_address, sint32 packet_count);
void sub_800E3278(uint32 packet_address);

uint32 sub_800C8FAC(uint32 actor_address, sint32 state);
uint32 sub_800C9B7C(uint32 actor_address, sint32 state);

static uint32 sub_800E05EC(uint32 actor_address, uint32 owner_value, uint32 source_value, uint32 side_length, uint32 mode);

static uint32 sub_800E06B8(uint32 owner_value, uint32 source_value, uint32 side_length, uint32 mode);

uint32 sub_800DC65C(uint32 actor_address, uint32 first_word, uint32 second_word, uint32 third_word, uint32 fourth_word, uint32 fifth_word, uint32 sixth_word);
uint32 sub_800DC938(uint32 first_word, uint32 second_word, uint32 third_word, uint32 fourth_word, uint32 fifth_word, uint32 sixth_word);

static uint32 sub_800C9804(uint32 actor_address, sint32 state);

static uint32 sub_800C6E50(uint32 actor_address);

static uint32 sub_800CD998(uint32 actor_address);
uint32 sub_800CD68C(uint32 actor_address);
uint32 sub_800CDD18(uint32 actor_address);

uint32 sub_800C86AC(uint32 actor_address, sint32 state);
uint32 sub_800CD160_s16d(uint32 actor_address);
uint32 sub_800CD8F8(uint32 actor_address);
uint32 sub_800CF744(uint32 actor_address);

static uint32 sub_800D0CB4(uint32 actor_address);
uint32 sub_800CA9AC(uint32 actor_address, sint32 state);

uint32 sub_800C7CB0(uint32 actor_address);
uint32 sub_800C8A10(uint32 actor_address, sint32 state);

static uint32 sub_800C85CC_s16d(uint32 actor_address, sint32 state);
uint32 sub_800C6F2C(uint32 actor_address);
uint32 sub_800CDA3C(uint32 actor_address);

static uint32 sub_800C8BA0(uint32 actor_address, sint32 state);
uint32 sub_800CD1E8(uint32 actor_address);

static uint32 sub_800C6598(uint32 actor_address);
static uint32 sub_800CE11C_s16d(uint32 actor_address);


#endif
