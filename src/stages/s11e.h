#ifndef S11E_H
#define S11E_H

#include "../common.h"

uint32 sub_800DE724(uint32 option);
uint32 sub_800DE748(uint32 option, uint32 default_value);
uint32 sub_800DE790(uint32 option);
uint32 sub_800DE7B4(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800DE834(uint32 option, uint32 vector_address);
uint32 sub_800D45C4(void);
uint32 sub_800DE864(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800DE914(void);
uint32 sub_800DE954(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800DEC14(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800E0668(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800E03DC(uint32 actor_address);
uint32 sub_800E0794(uint32 flags, uint32 duration);
uint32 sub_800E0834(uint32 message_id);
sint32 sub_800E0CB0(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800E0F7C(uint32 time_value, uint32 enable_value);
uint32 sub_800E1028(uint32 message_id);
uint32 sub_800E08E0(uint32 actor_address);

uint32 sub_800D1A90(uint32 value, uint32 incoming_result);

uint32 sub_800DCA14(uint32 value, uint32 incoming_result);

uint32 sub_800D60B0(uint32 actor_address, uint32 controller, uint32 output_address);

uint32 sub_800D61B8(uint32 argument, uint32 context);

uint32 sub_800D5744(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D58D0(uint32 argument, uint32 context);

uint32 sub_800E1264(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E12D8(uint32 argument, uint32 context);

uint32 sub_800E10D4(uint32 actor_address);

uint32 sub_800E1620(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E16F0(uint32 argument, uint32 context);

uint32 sub_800E1470(uint32 actor_address);

uint32 sub_800E156C(uint32 actor_address);

uint32 sub_800E14F4(uint32 actor_address);

uint32 sub_800D59E4(uint32 actor_address);

uint32 sub_800C7470(uint32 actor_address, uint32 incoming_result);

uint32 sub_800DB990(uint32 actor_address);

uint32 sub_800DC478(uint32 actor_address);

uint32 sub_800C6AC0(uint32 actor_address);

uint32 sub_800C6CE0(uint32 actor_address);

uint32 sub_800D4F38(uint32 actor_address, uint32 color);

uint32 sub_800D4FD8(uint32 first_address, uint32 second_address, uint32 color);

uint32 sub_800D3CE0(uint32 actor_address);

uint32 sub_800D3DB0(uint32 actor_address);

uint32 sub_800D3EC4(uint32 packets_address, uint32 position_address, uint32 unused_texture_name_address, uint32 y_offset);

uint32 sub_800D1C18(uint32 vector_address, uint32 flags);

uint32 sub_800D1CE0(void);

uint32 sub_800D1C74(void);

uint32 sub_800D1D40(void);

uint32 sub_800D1A38(uint32 value);

static uint32 sub_800D1AB0(void);

uint32 sub_800D1B14(void);

uint32 sub_800CC054(uint32 actor_address, uint32 mode);

uint32 sub_800CECC4(uint32 actor_address);

uint32 sub_800CD094(uint32 packets_address, uint32 mode);

uint32 sub_800CED5C(uint32 actor_address);

uint32 sub_800CEF48(uint32 actor_address);

uint32 sub_800CEFBC(uint32 actor_address);

uint32 sub_800CE6F8(uint32 actor_address);

uint32 sub_800CEDD0(uint32 actor_address);

uint32 sub_800CF100(uint32 actor_address);

uint32 sub_800CF42C(uint32 actor_address);

uint32 sub_800CF190(uint32 actor_address);

uint32 sub_800CF31C(uint32 actor_address);

uint32 sub_800CF1E8(uint32 actor_address);

uint32 sub_800CF244(uint32 actor_address);

uint32 sub_800CF6C4(uint32 actor_address);

uint32 sub_800CF760(uint32 actor_address);

uint32 sub_800CF830(uint32 actor_address);

uint32 sub_800CF8C4(uint32 actor_address);

uint32 sub_800CF954(uint32 actor_address);

uint32 sub_800CF9CC(uint32 actor_address);

uint32 sub_800CF4D4(uint32 actor_address);

uint32 sub_800D2038(uint32 *output);

uint32 sub_800D208C(uint32 *output);

static uint32 sub_800D20E8(uint32 *output);

uint32 sub_800DD030(uint32 *output);

sint32 sub_800D1FF8(sint32 divisor);

sint32 sub_800DCD48(sint32 divisor);

uint32 sub_800DCD88(uint32 *output);

uint32 sub_800DCDE0(uint32 *output);

uint32 sub_800DCE38(uint32 *output);

uint32 sub_800DCE90(uint32 *output);

uint32 sub_800DCEE8(uint32 *output);

uint32 sub_800DCFD8(uint32 *output);

uint32 sub_800DCF40(uint32 *output);

uint32 sub_800CFA30(uint32 actor_address);

static sint32 sub_800D5A24(void);

uint32 sub_800D5AA4(uint32 actor_address);

uint32 sub_800D5C60(uint32 actor_address);

uint32 sub_800D5ED8(void);

void sub_800D6978(uint32 actor_address);
void sub_800D6A28(uint32 actor_address);

static void sub_800D1A20_s11e(uint32 index, uint32 value);

static uint32 sub_800C7534(uint32 unused_argument, uint32 output_address);
uint32 sub_800C7590(uint32 unused_argument, uint32 output_address);
uint32 sub_800D6AEC(uint32 unused_argument, uint32 output_address);
uint32 sub_800DCBF4(uint32 unused_argument, uint32 output_address);

uint32 sub_800C75EC(uint32 unused_argument, uint32 output_address);
uint32 sub_800D6B48(uint32 unused_argument, uint32 output_address);

uint32 sub_800C7490(uint32 actor_address);

static uint32 sub_800D35E4_s11e(uint32 actor_address, uint32 first_argument, uint32 second_argument);
static uint32 sub_800D70B4(uint32 first_argument, uint32 second_argument);
uint32 sub_800C7794(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800C7C54(uint32 first_argument, uint32 second_argument);
uint32 sub_800CD6C4(uint32 actor_address, uint32 record_address);
uint32 sub_800D2C8C(uint32 actor_address, uint32 record_address);
uint32 sub_800D3AB4(uint32 first_argument, uint32 second_argument);
uint32 sub_800D6C80(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800DDD54(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800DE030(uint32 first_argument, uint32 second_argument);
uint32 sub_800DF39C(uint32 actor_address, uint32 unused_first, uint32 unused_second);
uint32 sub_800DF464(uint32 first_argument, uint32 second_argument);

uint32 sub_800D4070(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue);

static uint32 sub_800CC4DC(uint32 actor_address, uint32 callback);
static uint32 sub_800CE628(uint32 actor_address);
static uint32 sub_800CFCF0(uint32 actor_address);
uint32 sub_800CC490(uint32 actor_address, uint32 selector);
uint32 sub_800CE6B8(uint32 actor_address);
uint32 sub_800CFBEC(uint32 actor_address);
uint32 sub_800CFC80(uint32 actor_address);
uint32 sub_800D5F4C(uint32 actor_address);
uint32 sub_800DAF10(uint32 actor_address, uint32 selector);
uint32 sub_800DAF5C(uint32 actor_address, uint32 callback);

static uint32 sub_800D4828(uint32 container_address, uint32 point_address);
uint32 sub_800D4744(uint32 container_address, uint32 point_address, uint32 identifier);

static uint32 sub_800D32D4(void);
uint32 sub_800CC59C(uint32 actor_address);
uint32 sub_800CCAA4(uint32 actor_address);
uint32 sub_800D351C(void);

uint32 sub_800DCA34(void);

uint32 sub_800CB288(uint32 actor_address, uint32 frame);
uint32 sub_800CB338(uint32 actor_address, uint32 frame);
uint32 sub_800CB4B4(uint32 actor_address, uint32 frame);
uint32 sub_800CB650(uint32 actor_address, uint32 frame);

uint32 sub_800C678C(uint32 actor_address, uint32 second_argument, uint32 first_argument, uint32 columns, uint32 rows);
uint32 sub_800C69CC(uint32 first_argument, uint32 second_argument);

uint32 sub_800C62E8(uint32 actor_address, uint32 identifier);

static uint32 sub_800C636C(uint32 actor_address, uint32 identifier);

uint32 sub_800C63A8(uint32 actor_address);
uint32 sub_800C6478(uint32 actor_address);
uint32 sub_800C660C(uint32 actor_address);

uint32 sub_800D6A48(uint32 actor_address);
uint32 sub_800DCB10(uint32 group, uint32 identifier);
uint32 sub_800DD7B8(void);

uint32 sub_800DB8EC(uint32 actor_address);

uint32 sub_800D4954(uint32 actor_address, uint32 first_argument, uint32 second_argument);

static uint32 sub_800D43C8_s11e(uint32 pose_address, uint32 selector, sint32 identifier, sint32 index, uint32 resource_address);
static uint32 sub_800D4AAC_s11e(void);
uint32 sub_800D4A1C(uint32 actor_address);
uint32 sub_800D4B44(uint32 actor_address);


static uint32 sub_800C8454(sint32 first_angle, sint32 second_angle);
uint32 sub_800D75AC(sint32 first_angle, sint32 second_angle);

uint32 sub_800D4170(uint32 actor_address, uint32 pose_address, uint32 selector, uint32 identifier);

static uint32 sub_800D3FE0(uint32 actor_address);

uint32 sub_800C8648(uint32 actor_address);
uint32 sub_800D77A0(uint32 actor_address);

static uint32 sub_800CCA4C_s11e(uint32 actor_address);
uint32 sub_800CAF50(uint32 actor_address);
uint32 sub_800CC514(uint32 actor_address);
uint32 sub_800CCBA4(uint32 actor_address);
uint32 sub_800CCDC4(uint32 actor_address);
uint32 sub_800D1920(uint32 actor_address);
uint32 sub_800D9C90(uint32 actor_address);
uint32 sub_800DB460(uint32 actor_address);
uint32 sub_800DB4B8(uint32 actor_address);
uint32 sub_800DB59C(uint32 actor_address);
uint32 sub_800DB778(uint32 actor_address);
uint32 sub_800DC924(uint32 actor_address);

static uint32 sub_800D491C(uint32 container_address, uint32 point_address);

uint32 sub_800D5284(uint32 actor_address, uint32 parent_address, sint32 joint_index);

uint32 sub_800C7CD8(uint32 actor_address);
uint32 sub_800D7138(uint32 actor_address);

static uint32 sub_800D52F8(uint32 reference_value, uint32 parent_address, sint32 joint_index, uint32 mode, uint32 unused_argument, uint32 source_address, uint32 configuration);

uint32 sub_800D26B0(uint32 target_value, uint32 record_address);

static uint32 sub_800D1020_s11e(uint32 actor_address);
static uint32 sub_800D16F8(uint32 actor_address);
uint32 sub_800CE2D0(uint32 actor_address);
uint32 sub_800D0D08(uint32 actor_address);
uint32 sub_800D0E20(uint32 actor_address);
uint32 sub_800D1144(uint32 actor_address);
uint32 sub_800DEF9C(uint32 actor_address, uint32 packet_address);
uint32 sub_800DF610(uint32 actor_address);

uint32 sub_800DF504(uint32 source_address, uint32 value, uint32 mode);


static uint32 sub_800D2150_s11e(uint32 selected_sound);
static uint32 sub_800D24FC_s11e(uint32 record_address);
uint32 sub_800D1EA4(void);
uint32 sub_800D2414(uint32 actor_address);

uint32 sub_800D2210(void);
uint32 sub_800D324C(uint32 actor_address);

static uint32 sub_800C7DC0_s11e(void);
static uint32 sub_800C7F94(uint32 actor_address);
static uint32 sub_800C8050_s11e(uint32 actor_address);
static uint32 sub_800CE4D4_s11e(uint32 actor_address);
static uint32 sub_800D4490_s11e(uint32 index, uint32 output_address);
uint32 sub_800CE058(uint32 actor_address);
uint32 sub_800D7220(void);
uint32 sub_800D7420(uint32 actor_address);
uint32 sub_800D7478(uint32 actor_address);

static uint32 sub_800CD958_s11e(void);
static uint32 sub_800CFB50(uint32 actor_address);
static uint32 sub_800CFFC8_s11e(uint32 actor_address);
uint32 sub_800CDC2C(uint32 actor_address);
uint32 sub_800CEC30(uint32 actor_address);
uint32 sub_800CFAB4(uint32 actor_address);

static uint32 sub_800D45D4_s11e(uint32 container_address, uint32 point_address, sint32 first_value, sint32 second_value, sint32 third_value);
uint32 sub_800CC9A4(uint32 actor_address);
uint32 sub_800CCE34(uint32 actor_address);

uint32 sub_800CC620(void);
uint32 sub_800CC7E0(uint32 actor_address);
uint32 sub_800CE3AC(uint32 actor_address);
uint32 sub_800D009C(uint32 actor_address);
uint32 sub_800D12C8(uint32 actor_address);

static void sub_800DF930(uint32 packet_address, sint32 packet_count);
void sub_800E1784(uint32 packet_address);

uint32 sub_800C97A4(uint32 actor_address, sint32 state);
uint32 sub_800CA374(uint32 actor_address, sint32 state);
uint32 sub_800D8544(uint32 actor_address, sint32 state);

uint32 sub_800E0148(uint32 actor_address, uint32 owner_value, uint32 source_value, uint32 side_length, uint32 mode);

uint32 sub_800E0214(uint32 owner_value, uint32 source_value, uint32 side_length, uint32 mode);

uint32 sub_800C9FFC(uint32 actor_address, sint32 state);

uint32 sub_800C7648(uint32 actor_address);
uint32 sub_800D6BA4(uint32 actor_address);

uint32 sub_800CDE84(uint32 actor_address);
uint32 sub_800CE190(uint32 actor_address);
uint32 sub_800CE510(uint32 actor_address);

uint32 sub_800C8EA4(uint32 actor_address, sint32 state);
uint32 sub_800CE0F0(uint32 actor_address);

static uint32 sub_800CB1A4(uint32 actor_address, sint32 state);
static uint32 sub_800CFF3C(uint32 actor_address);
uint32 sub_800D14AC(uint32 actor_address);

uint32 sub_800C84A8(uint32 actor_address);
uint32 sub_800C9208(uint32 actor_address, sint32 state);

static uint32 sub_800C7724_s11e(uint32 actor_address);
uint32 sub_800C8DC4(uint32 actor_address, sint32 state);
uint32 sub_800CE234(uint32 actor_address);

static uint32 sub_800CD9E0(uint32 actor_address);
uint32 sub_800C9398(uint32 actor_address, sint32 state);

static uint32 sub_800C6D90(uint32 actor_address);
static uint32 sub_800CE914_s11e(uint32 actor_address);


#endif
