#ifndef S07A_H
#define S07A_H

#include "../common.h"

uint32 sub_800E2668(uint32 option);
uint32 sub_800E268C(uint32 option, uint32 default_value);
uint32 sub_800E26D4(uint32 option);
uint32 sub_800E26F8(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800E2778(uint32 option, uint32 vector_address);
uint32 sub_800E27A8(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800E2898(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800E2B58(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800E4AE4(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800E4858(uint32 actor_address);
uint32 sub_800E4C10(uint32 flags, uint32 duration);
uint32 sub_800E4CB0(uint32 message_id);
sint32 sub_800E512C(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800E53F8(uint32 time_value, uint32 enable_value);
uint32 sub_800E54A4(uint32 message_id);
uint32 sub_800E4D5C(uint32 actor_address);

uint32 sub_800D3144(uint32 value, uint32 incoming_result);

uint32 sub_800D7DD0(uint32 actor_address, uint32 controller, uint32 output_address);

uint32 sub_800D7ED8(uint32 argument, uint32 context);

uint32 sub_800E55D0(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E56E0(uint32 argument, uint32 context);

uint32 sub_800D6DF8(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D6F84(uint32 argument, uint32 context);

uint32 sub_800E5A28(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E5AF8(uint32 argument, uint32 context);

uint32 sub_800E5878(uint32 actor_address);

uint32 sub_800E5974(uint32 actor_address);

uint32 sub_800E58FC(uint32 actor_address);

uint32 sub_800D7704(uint32 actor_address);

uint32 sub_800C8B24(uint32 actor_address, uint32 incoming_result);

uint32 sub_800D8A2C(uint32 actor_address, uint32 incoming_result);

uint32 sub_800C8174(uint32 actor_address);

uint32 sub_800C8394(uint32 actor_address);

uint32 sub_800D7F6C(uint32 actor_address);

uint32 sub_800E43C4(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E442C(uint32 argument, uint32 context);

uint32 sub_800D65EC(uint32 actor_address, uint32 color);

uint32 sub_800D668C(uint32 first_address, uint32 second_address, uint32 color);

uint32 sub_800D5394(uint32 actor_address);

uint32 sub_800D5464(uint32 actor_address);

uint32 sub_800D5578(uint32 packets_address, uint32 position_address, uint32 unused_texture_name_address, uint32 y_offset);

uint32 sub_800D3394(void);

uint32 sub_800D3328(void);

uint32 sub_800D33F4(void);

uint32 sub_800D30EC(uint32 value);

static uint32 sub_800D32CC(uint32 vector_address, uint32 flags);

static uint32 sub_800D3164(void);

uint32 sub_800D31C8(void);

uint32 sub_800D0378(uint32 actor_address);

uint32 sub_800DFCD8(uint32 actor_address);

uint32 sub_800D0410(uint32 actor_address);

uint32 sub_800D05FC(uint32 actor_address);

uint32 sub_800DFE48(uint32 actor_address);

uint32 sub_800D0670(uint32 actor_address);

uint32 sub_800DFEBC(uint32 actor_address);

uint32 sub_800CFDAC(uint32 actor_address);

uint32 sub_800D0484(uint32 actor_address);

uint32 sub_800D07B4(uint32 actor_address);

uint32 sub_800DF690(uint32 actor_address);

static uint32 sub_800DFDA4(uint32 actor_address);

uint32 sub_800D0AE0(uint32 actor_address);

uint32 sub_800E0260(uint32 actor_address);

uint32 sub_800D0844(uint32 actor_address);

uint32 sub_800E0028(uint32 actor_address);

uint32 sub_800D089C(uint32 actor_address);

uint32 sub_800E0080(uint32 actor_address);

uint32 sub_800D08F8(uint32 actor_address);

uint32 sub_800D36EC(uint32 *output);

uint32 sub_800D3740(uint32 *output);

uint32 sub_800D379C(uint32 *output);

sint32 sub_800D36AC(sint32 divisor);


static sint32 sub_800DF8B0(uint32 actor_address);
uint32 sub_800D84A0(void);

uint32 sub_800D8360(uint32 position_address);

uint32 sub_800D83E0(uint32 position_address);

uint32 sub_800DF02C(uint32 position_address);

uint32 sub_800DF06C(uint32 position_address);

uint32 sub_800D8420(uint32 actor_address);

uint32 sub_800D7018(uint32 actor_address);

uint32 sub_800D714C(uint32 actor_address);

uint32 sub_800D7210(uint32 actor_address);

uint32 sub_800D7268(uint32 actor_address);

static uint32 sub_800D72B0(uint32 actor_address, XportMemoryRef position_ref, XportMemoryRef rotation_ref, sint32 mode, uint32 context);

sint32 sub_800D7744(void);

static uint32 sub_800D77C4(uint32 actor_address);

uint32 sub_800D7980(uint32 actor_address);

uint32 sub_800D7BF8(void);

static uint32 sub_800D0F78(uint32 actor_address);
uint32 sub_800D0B88(uint32 actor_address);
uint32 sub_800D0E14(uint32 actor_address);
uint32 sub_800D0EE4(uint32 actor_address);

static uint32 sub_800D1008(uint32 actor_address);
static uint32 sub_800E0478(uint32 actor_address);
uint32 sub_800D0D78(uint32 actor_address);
uint32 sub_800D1080(uint32 actor_address);
uint32 sub_800D10E4(uint32 actor_address);
uint32 sub_800DC96C(uint32 actor_address, uint32 mode);

static uint32 sub_800D816C_s07a(uint32 actor_address);

void sub_800D30D4(uint32 index, uint32 value);

uint32 sub_800DE4E0(uint32 unused_argument, uint32 record_address);
uint32 sub_800E0AE8(uint32 actor_address);

uint32 sub_800C8BE8(uint32 unused_argument, uint32 output_address);
uint32 sub_800C8C44(uint32 unused_argument, uint32 output_address);
uint32 sub_800D8AF0(uint32 unused_argument, uint32 output_address);

uint32 sub_800C8CA0(uint32 unused_argument, uint32 output_address);
uint32 sub_800D8B4C(uint32 unused_argument, uint32 output_address);

static uint32 sub_800C8B44(uint32 actor_address);
uint32 sub_800D8A4C(uint32 actor_address);

static uint32 sub_800CED78(uint32 actor_address, uint32 record_address);
static uint32 sub_800D4C98_s07a(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800C8E48(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800C9308(uint32 first_argument, uint32 second_argument);
uint32 sub_800D4340(uint32 actor_address, uint32 record_address);
uint32 sub_800D5168(uint32 first_argument, uint32 second_argument);

uint32 sub_800D5724(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue);

static uint32 sub_800CFD6C(uint32 actor_address);
static uint32 sub_800D12A0_s07a(uint32 actor_address);
static uint32 sub_800D1334(uint32 actor_address);
static uint32 sub_800D13A4(uint32 actor_address);
uint32 sub_800CDB44(uint32 actor_address, uint32 selector);
uint32 sub_800CDB90(uint32 actor_address, uint32 callback);
uint32 sub_800CFCDC(uint32 actor_address);
uint32 sub_800D7C6C(uint32 actor_address);
uint32 sub_800DCD60(uint32 actor_address, uint32 selector);
uint32 sub_800DCDAC(uint32 actor_address, uint32 callback);
uint32 sub_800DF560(uint32 actor_address);
uint32 sub_800E0A7C(uint32 actor_address);

static uint32 sub_800D5DF8(uint32 container_address, uint32 point_address, uint32 identifier);
uint32 sub_800D5EDC(uint32 container_address, uint32 point_address);

static uint32 sub_800CDC50(uint32 actor_address);
uint32 sub_800CE158(uint32 actor_address);
uint32 sub_800D4988(void);
uint32 sub_800D4BD0(void);
uint32 sub_800DD99C(uint32 actor_address);

uint32 sub_800C62B8(uint32 actor_address);

uint32 sub_800C64EC(void);

static uint32 sub_800CC93C(uint32 actor_address, uint32 frame);
uint32 sub_800CC9EC(uint32 actor_address, uint32 frame);
uint32 sub_800CCB68(uint32 actor_address, uint32 frame);
uint32 sub_800CCD04(uint32 actor_address, uint32 frame);

uint32 sub_800E5550(uint32 actor_address);

uint32 sub_800C7E40(uint32 actor_address, uint32 second_argument, uint32 first_argument, uint32 columns, uint32 rows);
uint32 sub_800C8080(uint32 first_argument, uint32 second_argument);

uint32 sub_800C799C(uint32 actor_address, uint32 identifier);

static uint32 sub_800C7A20(uint32 actor_address, uint32 identifier);

static uint32 sub_800C7CC0(uint32 actor_address);
uint32 sub_800C7A5C(uint32 actor_address);
uint32 sub_800C7B2C(uint32 actor_address);

uint32 sub_800DE3E8(uint32 actor_address);
uint32 sub_800DE7DC(uint32 actor_address);

uint32 sub_800D6008(uint32 actor_address, uint32 first_argument, uint32 second_argument);

static uint32 sub_800C7744_s07a(uint32 actor_address, uint32 identifier);

uint32 sub_800D5A7C(uint32 pose_address, uint32 selector, sint32 identifier, sint32 index, uint32 resource_address);
uint32 sub_800D60D0(uint32 actor_address);
uint32 sub_800D6160(void);
uint32 sub_800D61F8(uint32 actor_address);


static uint32 sub_800C9B08(sint32 first_angle, sint32 second_angle);
uint32 sub_800D9A70(sint32 first_angle, sint32 second_angle);

uint32 sub_800D5824(uint32 actor_address, uint32 pose_address, uint32 selector, uint32 identifier);

static uint32 sub_800D5694(uint32 actor_address);

static uint32 sub_800CC604_s07a(uint32 actor_address);
static uint32 sub_800DC4E4_s07a(uint32 actor_address);
static uint32 sub_800DE038_s07a(uint32 actor_address);
static uint32 sub_800DE23C(uint32 actor_address);
uint32 sub_800CDBC8(uint32 actor_address);
uint32 sub_800CE100(uint32 actor_address);
uint32 sub_800CE258_96ef6efc(uint32 actor_address);
uint32 sub_800CE478(uint32 actor_address);
uint32 sub_800D2FD4(uint32 actor_address);
uint32 sub_800DDEF4(uint32 actor_address);
uint32 sub_800DDF4C(uint32 actor_address);
uint32 sub_800E2544(uint32 actor_address);

uint32 sub_800D5FD0(uint32 container_address, uint32 point_address);

static uint32 sub_800D6938(uint32 actor_address, uint32 parent_address, sint32 joint_index);

uint32 sub_800C938C(uint32 actor_address);
uint32 sub_800D9654(uint32 actor_address);

static uint32 sub_800D69AC_s07a(uint32 reference_value, uint32 parent_address, sint32 joint_index, uint32 mode, uint32 unused_argument, uint32 source_address, uint32 configuration);

uint32 sub_800D3D64(uint32 target_value, uint32 record_address);

uint32 sub_800CF984(uint32 actor_address);
uint32 sub_800D23BC(uint32 actor_address);
uint32 sub_800D24D4(uint32 actor_address);
uint32 sub_800D26D4(uint32 actor_address);
uint32 sub_800D27F8(uint32 actor_address);
uint32 sub_800D2DAC(uint32 actor_address);
uint32 sub_800DED14(uint32 actor_address);
uint32 sub_800E1994(uint32 actor_address);
uint32 sub_800E1A94(uint32 actor_address);
uint32 sub_800E1C78(uint32 actor_address);
uint32 sub_800E1D80(uint32 actor_address);
uint32 sub_800E231C(uint32 actor_address);

static uint32 sub_800D3AC8(uint32 actor_address);
static uint32 sub_800D3BB0(uint32 record_address);
uint32 sub_800D3558(void);
uint32 sub_800D3804(uint32 selected_sound);

static uint32 sub_800D4900(uint32 actor_address);
uint32 sub_800D38C4(void);

static uint32 sub_800D973C_s07a(void);
static uint32 sub_800D9924_s07a(uint32 actor_address);
uint32 sub_800C9474(void);
uint32 sub_800C9648(uint32 actor_address);
uint32 sub_800C9704(uint32 actor_address);
uint32 sub_800D9A0C(uint32 actor_address);

static uint32 sub_800CF00C_s07a(void);
static uint32 sub_800CF2E0_s07a(uint32 actor_address);
static uint32 sub_800D02E4_s07a(uint32 actor_address);
static uint32 sub_800D1204(uint32 actor_address);
static uint32 sub_800D167C_s07a(uint32 actor_address);
uint32 sub_800D1168(uint32 actor_address);
uint32 sub_800DE600(uint32 actor_address);
uint32 sub_800DFC44(uint32 actor_address);
uint32 sub_800E0824(uint32 actor_address);
uint32 sub_800E08C0(uint32 actor_address);
uint32 sub_800E0C2C(uint32 actor_address);

uint32 sub_800CE4E8(uint32 actor_address);
uint32 sub_800DE2AC(uint32 actor_address);

static uint32 sub_800CDCD4_s07a(void);
static uint32 sub_800DDA84_s07a(void);
static uint32 sub_800DDC88_s07a(uint32 actor_address);
uint32 sub_800CDE94(uint32 actor_address);
uint32 sub_800CFA60(uint32 actor_address);
uint32 sub_800D1750(uint32 actor_address);
uint32 sub_800D297C(uint32 actor_address);
uint32 sub_800DEE30(uint32 actor_address);
uint32 sub_800DF660(uint32 actor_address);
uint32 sub_800E0D00(uint32 actor_address);
uint32 sub_800E1ED4(uint32 actor_address);

static void sub_800E2EE0(uint32 packet_address, sint32 packet_count);
void sub_800E5B8C(uint32 packet_address);

uint32 sub_800CAE58(uint32 actor_address, sint32 state);
uint32 sub_800CBA28(uint32 actor_address, sint32 state);
uint32 sub_800DAE14(uint32 actor_address, sint32 state);
uint32 sub_800DBA28(uint32 actor_address, sint32 state);

uint32 sub_800E36F8(uint32 actor_address, uint32 owner_value, uint32 source_value, uint32 side_length, uint32 mode);

uint32 sub_800E37C4(uint32 owner_value, uint32 source_value, uint32 side_length, uint32 mode);

uint32 sub_800CB6B0(uint32 actor_address, sint32 state);
uint32 sub_800DB5D0(uint32 actor_address, sint32 state);

uint32 sub_800C8CFC(uint32 actor_address);
uint32 sub_800D8BA8(uint32 actor_address);

static uint32 sub_800CF538(uint32 actor_address);
static uint32 sub_800CF844(uint32 actor_address);
uint32 sub_800CFBC4(uint32 actor_address);
uint32 sub_800DEBFC(uint32 actor_address);
uint32 sub_800DEF7C(uint32 actor_address);

uint32 sub_800CA558(uint32 actor_address, sint32 state);
uint32 sub_800CF7A4(uint32 actor_address);
uint32 sub_800DA514(uint32 actor_address, sint32 state);
uint32 sub_800DEB5C(uint32 actor_address);
uint32 sub_800E0BA0(uint32 actor_address);

static uint32 sub_800D15F0(uint32 actor_address);
static uint32 sub_800D2B60_s07a(uint32 actor_address);
uint32 sub_800CC858(uint32 actor_address, sint32 state);

static uint32 sub_800C9B5C(uint32 actor_address);
uint32 sub_800CA8BC(uint32 actor_address, sint32 state);

static uint32 sub_800CF8E8(uint32 actor_address);
uint32 sub_800C8DD8(uint32 actor_address);
uint32 sub_800CA478(uint32 actor_address, sint32 state);

static uint32 sub_800CAA4C(uint32 actor_address, sint32 state);
uint32 sub_800CF094(uint32 actor_address);

static uint32 sub_800CFFC8_s07a(uint32 actor_address);
uint32 sub_800C8444(uint32 actor_address);


#endif
