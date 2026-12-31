#ifndef VR09_H
#define VR09_H

#include "../common.h"

uint32 sub_800DBC1C(uint32 option);
uint32 sub_800DBC40(uint32 option, uint32 default_value);
uint32 sub_800DBC88(uint32 option);
uint32 sub_800DBCAC(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800DBD2C(uint32 option, uint32 vector_address);
uint32 sub_800D47C0(void);
uint32 sub_800DBD5C(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800DBE4C(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800DC10C(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800DCC60(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800DC9D4(uint32 actor_address);
uint32 sub_800DCD8C(uint32 flags, uint32 duration);
uint32 sub_800DCE2C(uint32 message_id);
uint32 sub_800D568C(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800D8FC0(uint32 unused_parameter, uint32 vector_address);

void sub_800E4B34(uint32 actor_address);

uint32 sub_800D1C8C(uint32 value, uint32 incoming_result);

uint32 sub_800D8E24(uint32 actor_address, uint32 controller, uint32 output_address);

uint32 sub_800D8F2C(uint32 argument, uint32 context);

uint32 sub_800D8018(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D81A4(uint32 argument, uint32 context);

uint32 sub_800DC7CC(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DC940(uint32 argument, uint32 context);

uint32 sub_800D8758(uint32 actor_address);

uint32 sub_800C77C8(uint32 actor_address, uint32 incoming_result);

uint32 sub_800C6E18(uint32 actor_address);

uint32 sub_800C7038(uint32 actor_address);

uint32 sub_800E340C(void);

uint64 sub_800E4F00(uint32 actor_address);

uint32 sub_800E558C(uint32 owner_address, uint32 script_address);
uint32 sub_800E5418(uint32 actor_address, uint32 script_address);

uint32 sub_800DDEF0(uint32 actor_address, uint32 texture_hash, uint32 packet_address, uint32 x, uint32 y);

uint32 sub_800DE018(uint32 actor_address);

uint32 sub_800DE114(uint32 actor_address);

uint32 sub_800DE3C8(uint32 actor_address);

uint32 sub_800DE598(uint32 actor_address);

uint32 sub_800DE204(uint32 actor_address, uint32 script_address);

uint32 sub_800DE344(uint32 unused_argument, uint32 script_address);

uint32 sub_800E0368(uint32 actor_address, uint32 script_address);

uint32 sub_800E0480(uint32 unused_argument, uint32 script_address);

uint32 sub_800E38B8(uint32 current_address, uint32 target_address, uint32 packets_address, uint32 panel_address);

uint32 sub_800D9CA0(uint32 actor_address, uint32 position_address, uint32 parameter, uint32 mode);

uint32 sub_800D9FE0(uint32 position_address, uint32 parameter, uint32 mode);

uint32 sub_800D5134(uint32 actor_address, uint32 color);

uint32 sub_800D51D4(uint32 first_address, uint32 second_address, uint32 color);

uint32 sub_800D3EDC(uint32 actor_address);

uint32 sub_800D3FAC(uint32 actor_address);

uint32 sub_800D40C0(uint32 packets_address, uint32 position_address, uint32 unused_texture_name_address, uint32 y_offset);

uint32 sub_800D1E14(uint32 vector_address, uint32 flags);

uint32 sub_800D1EDC(void);

uint32 sub_800D1C34(uint32 value);

uint32 sub_800D1CAC(void);

static uint32 sub_800D1F3C(void);

uint32 sub_800D1D10(void);

uint32 sub_800CC3AC(uint32 actor_address, uint32 mode);

uint32 sub_800CEEC0(uint32 actor_address);

uint32 sub_800CD290(uint32 packets_address, uint32 mode);

uint32 sub_800CEF58(uint32 actor_address);

uint32 sub_800CF144(uint32 actor_address);

uint32 sub_800CF1B8(uint32 actor_address);

uint32 sub_800CE8F4(uint32 actor_address);

uint32 sub_800CEFCC(uint32 actor_address);

uint32 sub_800CF2FC(uint32 actor_address);

uint32 sub_800CF628(uint32 actor_address);

uint32 sub_800CF38C(uint32 actor_address);

uint32 sub_800CF518(uint32 actor_address);

uint32 sub_800CF3E4(uint32 actor_address);

uint32 sub_800CF440(uint32 actor_address);

uint32 sub_800CF8C0(uint32 actor_address);

uint32 sub_800CF95C(uint32 actor_address);

uint32 sub_800CFA2C(uint32 actor_address);

uint32 sub_800CFAC0(uint32 actor_address);

uint32 sub_800CFB50(uint32 actor_address);

uint32 sub_800CFBC8(uint32 actor_address);

uint32 sub_800CF6D0(uint32 actor_address);

uint32 sub_800D2234(uint32 *output);

uint32 sub_800D2288(uint32 *output);

uint32 sub_800D22E4(uint32 *output);

static sint32 sub_800D21F4(sint32 divisor);

uint32 sub_800D6E8C(uint32 actor_address);

uint32 sub_800D6D90(uint32 actor_address);

uint32 sub_800D6F78(uint32 actor_address, uint32 argument, uint32 context);

static uint32 sub_800D6B24(uint32 actor_address);

uint32 sub_800D7188(uint32 argument, uint32 context);

uint32 sub_800CFC2C(uint32 actor_address);

sint32 sub_800D8798(void);

uint32 sub_800D8818(uint32 actor_address);

static uint32 sub_800D89D4(uint32 actor_address);

uint32 sub_800D8C4C(void);

uint32 sub_800D9614(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800D9944(uint32 argument, uint32 context);


static sint32 sub_800DE8F8(uint32 actor_address, uint32 context);
uint32 sub_800DEB30(uint32 unused_argument, uint32 script_address);

static uint32 sub_800DE724(uint32 actor_address);
static uint32 sub_800DE8F8(uint32 actor_address, uint32 script_address);
uint32 sub_800E3A04(uint32 record_address);
uint32 sub_800E4D28(uint32 actor_address);
uint32 sub_800E4F98(uint32 actor_address);

static uint32 sub_800D1E70_vr09(void);

static void sub_800D1C1C(uint32 index, uint32 value);

uint32 sub_800C788C(uint32 unused_argument, uint32 output_address);
uint32 sub_800C78E8(uint32 unused_argument, uint32 output_address);

uint32 sub_800C7944(uint32 unused_argument, uint32 output_address);

static uint32 sub_800C77E8_vr09(uint32 actor_address);

uint32 sub_800C7AEC(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800C7FAC(uint32 first_argument, uint32 second_argument);
uint32 sub_800CD8C0(uint32 actor_address, uint32 record_address);
uint32 sub_800D2E88(uint32 actor_address, uint32 record_address);
uint32 sub_800D37E0(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800D3CB0(uint32 first_argument, uint32 second_argument);
uint32 sub_800D85B8(uint32 actor_address, uint32 argument);
uint32 sub_800D8654(uint32 argument);
uint32 sub_800DAEF0(uint32 actor_address, uint32 argument);
uint32 sub_800DB0A8(uint32 argument);

uint32 sub_800D426C(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue);

static uint32 sub_800CC7E8_vr09(uint32 actor_address, uint32 selector);
uint32 sub_800CC834(uint32 actor_address, uint32 callback);
uint32 sub_800CE824(uint32 actor_address);
uint32 sub_800CE8B4(uint32 actor_address);
uint32 sub_800CFDE8(uint32 actor_address);
uint32 sub_800CFE7C(uint32 actor_address);
uint32 sub_800CFEEC(uint32 actor_address);
uint32 sub_800D8CC0(uint32 actor_address);

uint32 sub_800D4940(uint32 container_address, uint32 point_address, uint32 identifier);
uint32 sub_800D4A24(uint32 container_address, uint32 point_address);

static uint32 sub_800D34D0(void);
uint32 sub_800CC8F4(uint32 actor_address);
uint32 sub_800CCDFC(uint32 actor_address);
uint32 sub_800D3718(void);

static uint32 sub_800E249C(uint32 packet_address, uint32 frame);
uint32 sub_800D8478(uint32 actor_address);

uint32 sub_800E0FF4(uint32 rectangle_address);

uint32 sub_800CB5E0(uint32 actor_address, uint32 frame);
uint32 sub_800CB690(uint32 actor_address, uint32 frame);
uint32 sub_800CB80C(uint32 actor_address, uint32 frame);
uint32 sub_800CB9A8(uint32 actor_address, uint32 frame);

static uint32 sub_800C6BBC_vr09(uint32 actor_address, uint32 first_argument, uint32 second_argument);
static uint32 sub_800C6C28(uint32 first_argument, uint32 second_argument);

uint32 sub_800D4B50(uint32 actor_address, uint32 first_argument, uint32 second_argument);

static uint32 sub_800D45C4_vr09(uint32 pose_address, uint32 selector, sint32 identifier, sint32 index, uint32 resource_address);
static uint32 sub_800D4CA8_vr09(void);
static uint32 sub_800D4D40(uint32 actor_address);
uint32 sub_800D4C18(uint32 actor_address);


static uint32 sub_800C87AC(sint32 first_angle, sint32 second_angle);

static uint32 sub_800D436C_vr09(uint32 actor_address, uint32 pose_address, uint32 selector, uint32 identifier);

uint32 sub_800D41DC(uint32 actor_address);

uint32 sub_800C89A0(uint32 actor_address);

static uint32 sub_800CD11C(uint32 actor_address);
uint32 sub_800CB2A8(uint32 actor_address);
uint32 sub_800CC86C(uint32 actor_address);
uint32 sub_800CCDA4(uint32 actor_address);
uint32 sub_800CCEFC(uint32 actor_address);
uint32 sub_800D1B1C(uint32 actor_address);

static uint32 sub_800D4B18(uint32 container_address, uint32 point_address);

static uint32 sub_800D5480_vr09(uint32 actor_address, uint32 parent_address, sint32 joint_index);

uint32 sub_800C8030(uint32 actor_address);

uint32 sub_800D54F4(uint32 reference_value, uint32 parent_address, sint32 joint_index, uint32 mode, uint32 unused_argument, uint32 source_address, uint32 configuration);

static uint32 sub_800D28AC_vr09(uint32 target_value, uint32 record_address);

static uint32 sub_800CE4CC_vr09(uint32 actor_address);
static uint32 sub_800D101C_vr09(uint32 actor_address);
uint32 sub_800D0F04(uint32 actor_address);
uint32 sub_800D121C(uint32 actor_address);
uint32 sub_800D1340(uint32 actor_address);
uint32 sub_800D18F4(uint32 actor_address);

static uint32 sub_800D20A0_vr09(void);
uint32 sub_800D234C(uint32 selected_sound);
uint32 sub_800D2610(uint32 actor_address);
uint32 sub_800D26F8(uint32 record_address);

static uint32 sub_800D240C(void);
uint32 sub_800CC63C(uint32 actor_address);
uint32 sub_800D3448(uint32 actor_address);

uint32 sub_800C8118(void);
uint32 sub_800C82EC(uint32 actor_address);
uint32 sub_800C83A8(uint32 actor_address);
uint32 sub_800CE254(uint32 actor_address);
uint32 sub_800CE6D0(uint32 actor_address);
uint32 sub_800D468C(uint32 index, uint32 output_address);

static uint32 sub_800CDE28_vr09(uint32 actor_address);
static uint32 sub_800CEE2C(uint32 actor_address);
uint32 sub_800CDB54(void);
uint32 sub_800CFCB0(uint32 actor_address);
uint32 sub_800CFD4C(uint32 actor_address);
uint32 sub_800D01C4(uint32 actor_address);

static uint32 sub_800D47D0_vr09(uint32 container_address, uint32 point_address, sint32 first_value, sint32 second_value, sint32 third_value);
uint32 sub_800CCCFC(uint32 actor_address);
uint32 sub_800CD18C(uint32 actor_address);

static uint32 sub_800CE5A8_vr09(uint32 actor_address);
static uint32 sub_800D14C4(uint32 actor_address);
uint32 sub_800CC978(void);
uint32 sub_800CCB38(uint32 actor_address);
uint32 sub_800D0298(uint32 actor_address);

void sub_800DB12C(uint32 packet_address, sint32 packet_count);
void sub_800E56A8(uint32 packet_address);

static uint32 sub_800C9AFC_vr09(uint32 actor_address, sint32 state);
static uint32 sub_800CA6CC(uint32 actor_address, sint32 state);

uint32 sub_800DB944(uint32 actor_address, uint32 owner_value, uint32 source_value, uint32 side_length, uint32 mode);

uint32 sub_800DBA10(uint32 owner_value, uint32 source_value, uint32 side_length, uint32 mode);

static uint32 sub_800CA354(uint32 actor_address, sint32 state);

uint32 sub_800C79A0(uint32 actor_address);

uint32 sub_800CE080(uint32 actor_address);
uint32 sub_800CE38C(uint32 actor_address);
uint32 sub_800CE70C(uint32 actor_address);

uint32 sub_800C91FC(uint32 actor_address, sint32 state);
uint32 sub_800CDB54_vr09(uint32 actor_address);
uint32 sub_800CE2EC(uint32 actor_address);
uint32 sub_800D0138(uint32 actor_address);

uint32 sub_800CB4FC(uint32 actor_address, sint32 state);
uint32 sub_800D16A8(uint32 actor_address);

static uint32 sub_800C8800_vr09(uint32 actor_address);
static uint32 sub_800C9560(uint32 actor_address, sint32 state);

static uint32 sub_800C7A7C(uint32 actor_address);
static uint32 sub_800CE430_vr09(uint32 actor_address);
uint32 sub_800C911C(uint32 actor_address, sint32 state);

uint32 sub_800C96F0(uint32 actor_address, sint32 state);
uint32 sub_800CDBDC(uint32 actor_address);

static uint32 sub_800CEB10_vr09(uint32 actor_address);
uint32 sub_800C70E8(uint32 actor_address);


#endif
