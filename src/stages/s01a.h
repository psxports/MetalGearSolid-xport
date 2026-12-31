#ifndef S01A_H
#define S01A_H

#include "../common.h"

uint32 sub_800E30D0(uint32 option);
uint32 sub_800E30F4(uint32 option, uint32 default_value);
uint32 sub_800E313C(uint32 option);
uint32 sub_800E3160(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800E31E0(uint32 option, uint32 vector_address);
uint32 sub_800D6D74(void);
uint32 sub_800E3210(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800E32C0(void);
uint32 sub_800E3300(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800E35C0(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800E4BC0(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800E4934(uint32 actor_address);
uint32 sub_800E4CEC(uint32 flags, uint32 duration);
uint32 sub_800E4D8C(uint32 message_id);
sint32 sub_800E5208(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800E54D4(uint32 time_value, uint32 enable_value);
uint32 sub_800E5580(uint32 message_id);
uint32 sub_800E4E38(uint32 actor_address);
uint32 sub_800D7C40(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800E1E04(uint32 unused_parameter, uint32 vector_address);

void sub_800C7250(uint32 actor_address);

uint32 sub_800D4240(uint32 value, uint32 incoming_result);

uint32 sub_800DFC64(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DFF44(uint32 argument, uint32 context);

uint32 sub_800DEDF0(uint32 actor_address, uint32 controller, uint32 output_address);

uint32 sub_800DEEF8(uint32 argument, uint32 context);

uint32 sub_800E56AC(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E57BC(uint32 argument, uint32 context);

uint32 sub_800DD808(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DD994(uint32 argument, uint32 context);

uint32 sub_800E6F1C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E6F90(uint32 argument, uint32 context);

uint32 sub_800E6D8C(uint32 actor_address);

uint32 sub_800E63CC(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E6450(uint32 argument, uint32 context);

uint32 sub_80034898(uint32 vector_address, sint32 effect, uint32 mode);

uint32 sub_80034AA0(uint32 vector_address, sint32 effect, sint32 range);

uint32 sub_800E6220(uint32 actor_address);

uint32 sub_800E472C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E48A0(uint32 argument, uint32 context);

uint32 sub_800E72D8(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E73A8(uint32 argument, uint32 context);

uint32 sub_800E7128(uint32 actor_address);

uint32 sub_800E7224(uint32 actor_address);

uint32 sub_800E71AC(uint32 actor_address);

uint32 sub_800DE724(uint32 actor_address);

uint32 sub_800C9D7C(uint32 actor_address, uint32 incoming_result);

uint32 sub_800C93CC(uint32 actor_address);

uint32 sub_800C95EC(uint32 actor_address);

uint32 sub_800D76E8(uint32 actor_address, uint32 color);

uint32 sub_800D7788(uint32 first_address, uint32 second_address, uint32 color);

uint32 sub_800D6490(uint32 actor_address);

uint32 sub_800D6560(uint32 actor_address);

uint32 sub_800D6674(uint32 packets_address, uint32 position_address, uint32 unused_texture_name_address, uint32 y_offset);

uint32 sub_800D43C8(uint32 vector_address, uint32 flags);

uint32 sub_800D4424(void);

uint32 sub_800D44F0(void);

uint32 sub_800D4260(void);

static uint32 sub_800D41E8(uint32 value);

static uint32 sub_800D4490(void);

uint32 sub_800D42C4(void);

uint32 sub_800CE960(uint32 actor_address, uint32 mode);

uint32 sub_800D1474(uint32 actor_address);

uint32 sub_800CF844(uint32 packets_address, uint32 mode);

static uint32 sub_800D150C(uint32 actor_address);

uint32 sub_800D16F8(uint32 actor_address);

uint32 sub_800D176C(uint32 actor_address);

uint32 sub_800D0EA8(uint32 actor_address);

uint32 sub_800D1580(uint32 actor_address);

uint32 sub_800D18B0(uint32 actor_address);

uint32 sub_800D1BDC(uint32 actor_address);

uint32 sub_800D1940(uint32 actor_address);

uint32 sub_800D1ACC(uint32 actor_address);

uint32 sub_800D1998(uint32 actor_address);

uint32 sub_800D19F4(uint32 actor_address);

uint32 sub_800D1E74(uint32 actor_address);

uint32 sub_800D1F10(uint32 actor_address);

uint32 sub_800D1FE0(uint32 actor_address);

uint32 sub_800D2104(uint32 actor_address);

uint32 sub_800D217C(uint32 actor_address);

uint32 sub_800D1C84(uint32 actor_address);

uint32 sub_800D47E8(uint32 *output);

uint32 sub_800D483C(uint32 *output);

uint32 sub_800D4898(uint32 *output);

sint32 sub_800D47A8(sint32 divisor);

uint32 sub_800D9440(uint32 actor_address);

uint32 sub_800D9344(uint32 actor_address);

uint32 sub_800D952C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D973C(uint32 argument, uint32 context);

uint32 sub_800D90D8(uint32 actor_address);

uint32 sub_800D21E0(uint32 actor_address);

uint32 sub_800DDD10(uint32 actor_address);
uint32 sub_800DDE2C(uint32 actor_address);

uint32 sub_800DDC1C(uint32 packet_address, uint8 color);

sint32 sub_800DDEC0(uint32 actor_address, uint32 context);

uint32 sub_800DDFAC(uint32 argument, uint32 context);

uint32 sub_800DE038(uint32 actor_address);

uint32 sub_800DE16C(uint32 actor_address);

uint32 sub_800DE230(uint32 actor_address);

uint32 sub_800DE288(uint32 actor_address);

uint32 sub_800DE2D0(uint32 actor_address, XportMemoryRef position_ref, XportMemoryRef rotation_ref, sint32 mode, uint32 context);

sint32 sub_800DE764(void);

uint32 sub_800DE7E4(uint32 actor_address);

uint32 sub_800DE9A0(uint32 actor_address);

uint32 sub_800DEC18(void);

uint32 sub_800C66B4(uint32 actor_address);

uint32 sub_800C6760(void);

uint32 sub_800C789C(uint32 actor_address);

uint32 sub_800C77E0(uint32 actor_address);

uint32 sub_800C79B4(void);

uint32 sub_800E1BF8(uint32 actor_address);

uint32 sub_800E1C98(uint32 actor_address);

uint32 sub_800E1000(uint32 actor_address);

static uint32 sub_800E1198(uint32 actor_address);

uint32 sub_800E1C48(uint32 actor_address);

static uint32 sub_800E1A2C(uint32 actor_address);

uint32 sub_800E1910(uint32 actor_address);

uint32 sub_800E1628(uint32 actor_address);

uint32 sub_800E1964(uint32 actor_address);

uint32 sub_800E17E8(uint32 actor_address);

uint32 sub_800E1338(uint32 actor_address);

uint32 sub_800E15BC(uint32 actor_address);

uint32 sub_800E14F8(uint32 actor_address, uint32 voice_command);

static uint32 sub_800D2074(uint32 actor_address);

uint32 sub_800E1128(uint32 actor_address);
void sub_800D41D0(uint32 index, uint32 value);

uint32 sub_800DCA2C(uint32 unused_argument, uint32 output_address);
uint32 sub_800DF148(uint32 unused_argument, uint32 output_address);
uint32 sub_800DF1A4(uint32 unused_argument, uint32 output_address);

uint32 sub_800DF200(uint32 unused_argument, uint32 output_address);

uint32 sub_800C9D9C(uint32 actor_address);

uint32 sub_800E1E5C(uint32 actor_address, uint32 argument, uint32 vector_count);
uint32 sub_800E1F94(uint32 unused_argument, uint32 argument);

static uint32 sub_800CFE74(uint32 actor_address, uint32 record_address);
static uint32 sub_800D6264_s01a(uint32 first_argument, uint32 second_argument);
static uint32 sub_800E2AF8_s01a(uint32 actor_address, uint32 unused_first, uint32 unused_second);
uint32 sub_800CA0A0(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800CA560(uint32 first_argument, uint32 second_argument);
uint32 sub_800D543C(uint32 actor_address, uint32 record_address);
uint32 sub_800D5D94(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800E24BC(uint32 actor_address, uint32 argument);
uint32 sub_800E2674(uint32 argument);
uint32 sub_800E2BC0(uint32 first_argument, uint32 second_argument);
uint32 sub_800E5B18(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800E5B94(uint32 first_argument, uint32 second_argument);

uint32 sub_800D6820(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue);
uint32 sub_800E00E0(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue);

static uint32 sub_800D0DD8(uint32 actor_address);
static uint32 sub_800D0E68(uint32 actor_address);
uint32 sub_800CED9C(uint32 actor_address, uint32 selector);
uint32 sub_800CEDE8(uint32 actor_address, uint32 callback);
uint32 sub_800D239C(uint32 actor_address);
uint32 sub_800D2430(uint32 actor_address);
uint32 sub_800D24A0(uint32 actor_address);
uint32 sub_800DEC8C(uint32 actor_address);
uint32 sub_800E0CD8(uint32 flags);

static uint32 sub_800D6FD8(uint32 container_address, uint32 point_address);
uint32 sub_800D6EF4(uint32 container_address, uint32 point_address, uint32 identifier);

static uint32 sub_800CF3B0(uint32 actor_address);
uint32 sub_800CEEA8(uint32 actor_address);
uint32 sub_800D5A84(void);
uint32 sub_800D5CCC(void);

static uint32 sub_800DF0A4(uint32 actor_address);
static uint32 sub_800E093C(uint32 actor_address);
uint32 sub_800E0528(uint32 actor_address, uint32 identifier);

static uint32 sub_800CDB94_s01a(uint32 actor_address, uint32 frame);
uint32 sub_800CDC44(uint32 actor_address, uint32 frame);
uint32 sub_800CDDC0(uint32 actor_address, uint32 frame);
uint32 sub_800CDF5C(uint32 actor_address, uint32 frame);

uint32 sub_800E562C(uint32 actor_address);

static uint32 sub_800C7584_s01a(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800C75F0(uint32 first_argument, uint32 second_argument);

uint32 sub_800D7104(uint32 actor_address, uint32 first_argument, uint32 second_argument);

uint32 sub_800D6B78(uint32 pose_address, uint32 selector, sint32 identifier, sint32 index, uint32 resource_address);
uint32 sub_800D71CC(uint32 actor_address);
uint32 sub_800D725C(void);
uint32 sub_800D72F4(uint32 actor_address);


uint32 sub_800CAD60(sint32 first_angle, sint32 second_angle);

uint32 sub_800D6920(uint32 actor_address, uint32 pose_address, uint32 selector, uint32 identifier);

uint32 sub_800D6790(uint32 actor_address);

uint32 sub_800CAF54(uint32 actor_address);

static uint32 sub_800CF6D0(uint32 actor_address);
uint32 sub_800CD85C(uint32 actor_address);
uint32 sub_800CEE20(uint32 actor_address);
uint32 sub_800CF358(uint32 actor_address);
uint32 sub_800CF4B0(uint32 actor_address);
uint32 sub_800D40D0(uint32 actor_address);

uint32 sub_800E68C4(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument, uint32 fourth_argument);
uint32 sub_800E6A6C(uint32 first_argument, uint32 second_argument, uint32 third_argument, uint32 fourth_argument);

static uint32 sub_800D70CC(uint32 container_address, uint32 point_address);

uint32 sub_800D7A34(uint32 actor_address, uint32 parent_address, sint32 joint_index);

uint32 sub_800CA5E4(uint32 actor_address);

uint32 sub_800D7AA8(uint32 reference_value, uint32 parent_address, sint32 joint_index, uint32 mode, uint32 unused_argument, uint32 source_address, uint32 configuration);

uint32 sub_800D4E60(uint32 target_value, uint32 record_address);

static uint32 sub_800D0A80_s01a(uint32 actor_address);
static uint32 sub_800D34B8_s01a(uint32 actor_address);
static uint32 sub_800D35D0_s01a(uint32 actor_address);
static uint32 sub_800E26F8_s01a(uint32 actor_address, uint32 packet_address);
static uint32 sub_800E2D6C(uint32 actor_address);
uint32 sub_800D37D0(uint32 actor_address);
uint32 sub_800D38F4(uint32 actor_address);
uint32 sub_800D3EA8(uint32 actor_address);

uint32 sub_800E2C60(uint32 source_address, uint32 value, uint32 mode);


static uint32 sub_800D4654_s01a(void);
static uint32 sub_800D4900(uint32 selected_sound);
static uint32 sub_800D4BC4(uint32 actor_address);
static uint32 sub_800D4CAC(uint32 record_address);

static uint32 sub_800D49C0(void);
uint32 sub_800CEBF0(uint32 actor_address);
uint32 sub_800D59FC(uint32 actor_address);

static uint32 sub_800CA8A0_s01a(uint32 actor_address);
static uint32 sub_800CA95C(uint32 actor_address);
uint32 sub_800CA6CC(void);
uint32 sub_800D0808(uint32 actor_address);
uint32 sub_800D0C84(uint32 actor_address);
uint32 sub_800D6C40(uint32 index, uint32 output_address);

static uint32 sub_800D2264(uint32 actor_address);
uint32 sub_800D0108(void);
uint32 sub_800D03DC(uint32 actor_address);
uint32 sub_800D13E0(uint32 actor_address);
uint32 sub_800D2300(uint32 actor_address);
uint32 sub_800D2778(uint32 actor_address);

static uint32 sub_800CF740(uint32 actor_address);
static uint32 sub_800D6D84_s01a(uint32 container_address, uint32 point_address, sint32 first_value, sint32 second_value, sint32 third_value);
uint32 sub_800CF2B0(uint32 actor_address);

static uint32 sub_800D0B5C_s01a(uint32 actor_address);
static uint32 sub_800D3A78(uint32 actor_address);
uint32 sub_800CEF2C(void);
uint32 sub_800CF0EC(uint32 actor_address);
uint32 sub_800D284C(uint32 actor_address);

void sub_800E3948(uint32 packet_address, sint32 packet_count);
void sub_800E743C(uint32 packet_address);

uint32 sub_800CC0B0(uint32 actor_address, sint32 state);
uint32 sub_800CCC80(uint32 actor_address, sint32 state);

uint32 sub_800E4160(uint32 actor_address, uint32 owner_value, uint32 source_value, uint32 side_length, uint32 mode);

uint32 sub_800E422C(uint32 owner_value, uint32 source_value, uint32 side_length, uint32 mode);

uint32 sub_800CC908(uint32 actor_address, sint32 state);

static uint32 sub_800C9F54(uint32 actor_address);

static uint32 sub_800D0634_s01a(uint32 actor_address);
uint32 sub_800D0940(uint32 actor_address);
uint32 sub_800D0CC0(uint32 actor_address);

uint32 sub_800CB7B0(uint32 actor_address, sint32 state);
uint32 sub_800D0108_s01a(uint32 actor_address);
uint32 sub_800D08A0(uint32 actor_address);
uint32 sub_800D26EC(uint32 actor_address);

static uint32 sub_800CDAB0_s01a(uint32 actor_address, sint32 state);
uint32 sub_800D3C5C(uint32 actor_address);

uint32 sub_800CADB4(uint32 actor_address);
uint32 sub_800CBB14(uint32 actor_address, sint32 state);

static uint32 sub_800CB6D0(uint32 actor_address, sint32 state);
static uint32 sub_800D09E4_s01a(uint32 actor_address);
uint32 sub_800CA030(uint32 actor_address);

static uint32 sub_800CBCA4_s01a(uint32 actor_address, sint32 state);
uint32 sub_800D0190(uint32 actor_address);

static uint32 sub_800D10C4_s01a(uint32 actor_address);
uint32 sub_800C969C(uint32 actor_address);


#endif
