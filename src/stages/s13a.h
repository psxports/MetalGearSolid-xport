#ifndef S13A_H
#define S13A_H

#include "../common.h"

uint32 sub_800E11C0(uint32 option);
uint32 sub_800E11E4(uint32 option, uint32 default_value);
uint32 sub_800E122C(uint32 option);
uint32 sub_800E1250(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800E12D0(uint32 option, uint32 vector_address);
uint32 sub_800D4440(void);
uint32 sub_800E1300(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800E13F0(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800E16B0(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800E3104(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800E2E78(uint32 actor_address);
uint32 sub_800E3230(uint32 flags, uint32 duration);
uint32 sub_800E32D0(uint32 message_id);
uint32 sub_800D6D58(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800D8854(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800DA004(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800DBE14(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800DEB18(uint32 unused_parameter, uint32 vector_address);

uint32 sub_800D190C(uint32 value, uint32 incoming_result);

uint32 sub_800D6598(uint32 actor_address, uint32 controller, uint32 output_address);

uint32 sub_800D66A0(uint32 argument, uint32 context);

uint32 sub_800E33FC(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E350C(uint32 argument, uint32 context);

uint32 sub_800D55C0(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D574C(uint32 argument, uint32 context);

uint32 sub_800E3CCC(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E3D40(uint32 argument, uint32 context);

uint32 sub_800E3B3C(uint32 actor_address);

uint32 sub_800DBB80(uint32 argument, uint32 context);

uint32 sub_800DAF94(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E4088(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E4158(uint32 argument, uint32 context);

uint32 sub_800E3ED8(uint32 actor_address);

uint32 sub_800E3FD4(uint32 actor_address);

uint32 sub_800E3F5C(uint32 actor_address);

uint32 sub_800D5ECC(uint32 actor_address);

uint32 sub_800C72EC(uint32 actor_address, uint32 incoming_result);

uint32 sub_800C693C(uint32 actor_address);

uint32 sub_800E4844(uint32 actor_address, uint32 position_address, uint32 duration);

uint32 sub_800E48B8(uint32 argument, uint32 context);

uint32 sub_800D4DB4(uint32 actor_address, uint32 color);

uint32 sub_800D4E54(uint32 first_address, uint32 second_address, uint32 color);

uint32 sub_800D1A94(uint32 vector_address, uint32 flags);

uint32 sub_800D1B5C(void);

uint32 sub_800D1AF0(void);

uint32 sub_800D18B4(uint32 value);

uint32 sub_800D192C(void);

static uint32 sub_800D1BBC(void);

static uint32 sub_800D3B5C(uint32 actor_address);

static uint32 sub_800D3C2C(uint32 actor_address);

uint32 sub_800D3D40(uint32 packets_address, uint32 position_address, uint32 unused_texture_name_address, uint32 y_offset);

uint32 sub_800D1990(void);

uint32 sub_800CBED0(uint32 actor_address, uint32 mode);

uint32 sub_800CEB40(uint32 actor_address);

uint32 sub_800CCF10(uint32 packets_address, uint32 mode);

uint32 sub_800CEBD8(uint32 actor_address);

uint32 sub_800CEE38(uint32 actor_address);

uint32 sub_800CE574(uint32 actor_address);

uint32 sub_800CEC4C(uint32 actor_address);

uint32 sub_800CEF7C(uint32 actor_address);

uint32 sub_800CF2A8(uint32 actor_address);

uint32 sub_800CF00C(uint32 actor_address);

uint32 sub_800CF198(uint32 actor_address);

uint32 sub_800CF064(uint32 actor_address);

uint32 sub_800CF0C0(uint32 actor_address);

uint32 sub_800CF540(uint32 actor_address);

uint32 sub_800CF740(uint32 actor_address);

uint32 sub_800CF7D0(uint32 actor_address);

uint32 sub_800CF848(uint32 actor_address);

uint32 sub_800CF350(uint32 actor_address);

uint32 sub_800D1EB4(uint32 *output);

static uint32 sub_800D1F08(uint32 *output);

uint32 sub_800D1F64(uint32 *output);

static sint32 sub_800D1E74(sint32 divisor);

uint32 sub_800DA2E8(uint32 actor_address, uint32 row, uint32 phase, uint32 slot);

static uint32 sub_800DAEA8(uint32 actor_address, uint32 row, uint32 phase, uint32 direction);

uint32 sub_800DA7F0(uint32 actor_address);

uint32 sub_800DDB44(uint32 actor_address);

uint32 sub_800DDC30(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DD664(uint32 actor_address);

uint32 sub_800DDE64(uint32 argument, uint32 context);

uint32 sub_800CF8AC(uint32 actor_address);

uint32 sub_800D57E0(uint32 actor_address);

uint32 sub_800D5914(uint32 actor_address);

uint32 sub_800D5A30(uint32 actor_address);

uint32 sub_800D5A78(uint32 actor_address, XportMemoryRef position_ref, XportMemoryRef rotation_ref, sint32 mode, uint32 context);

sint32 sub_800D5F0C(void);

static uint32 sub_800D5F8C(uint32 actor_address);

uint32 sub_800D6148(uint32 actor_address);

uint32 sub_800D63C0(void);

static uint32 sub_800CF5DC(uint32 actor_address);
static uint32 sub_800CF6AC(uint32 actor_address);

uint32 sub_800E0F04(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800E10E8(uint32 argument, uint32 context);


static uint32 sub_800CEDC4_s13a(uint32 actor_address);

static uint32 sub_800D59D8_s13a(uint32 actor_address);

static uint32 sub_800C6B5C_s13a(uint32 actor_address);

void sub_800D189C(uint32 index, uint32 value);

uint32 sub_800E08D4(uint32 actor_address);

static uint32 sub_800C73B0(uint32 unused_argument, uint32 output_address);
uint32 sub_800C740C(uint32 unused_argument, uint32 output_address);

uint32 sub_800C7468(uint32 unused_argument, uint32 output_address);

uint32 sub_800C730C(uint32 actor_address);

static uint32 sub_800C7610_s13a(uint32 actor_address, uint32 first_argument, uint32 second_argument);
static uint32 sub_800DFE9C(uint32 argument);
static uint32 sub_800E4684(uint32 first_argument, uint32 second_argument);
uint32 sub_800C7AD0(uint32 first_argument, uint32 second_argument);
uint32 sub_800CD540(uint32 actor_address, uint32 record_address);
uint32 sub_800D2B08(uint32 actor_address, uint32 record_address);
uint32 sub_800D3460(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800D3930(uint32 first_argument, uint32 second_argument);
uint32 sub_800DFCE4(uint32 actor_address, uint32 argument);
uint32 sub_800E1E38(uint32 actor_address, uint32 unused_first, uint32 unused_second);
uint32 sub_800E1F00(uint32 first_argument, uint32 second_argument);
uint32 sub_800E4594(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800E4D78(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800E4EC8(uint32 first_argument, uint32 second_argument);

uint32 sub_800D3EEC(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue);

static uint32 sub_800CE534(uint32 actor_address);
static uint32 sub_800CFB6C(uint32 actor_address);
uint32 sub_800CC30C(uint32 actor_address, uint32 selector);
uint32 sub_800CC358(uint32 actor_address, uint32 callback);
uint32 sub_800CE4A4(uint32 actor_address);
uint32 sub_800CFA68(uint32 actor_address);
uint32 sub_800CFAFC(uint32 actor_address);
uint32 sub_800D6434(uint32 actor_address);

uint32 sub_800D45C0(uint32 container_address, uint32 point_address, uint32 identifier);
uint32 sub_800D46A4(uint32 container_address, uint32 point_address);

uint32 sub_800CC418(uint32 actor_address);
uint32 sub_800CC920(uint32 actor_address);
uint32 sub_800D3150(void);
uint32 sub_800D3398(void);
uint32 sub_800DBD24(uint32 actor_address);

static uint32 sub_800CB330(uint32 actor_address, uint32 frame);
uint32 sub_800CB104(uint32 actor_address, uint32 frame);
uint32 sub_800CB1B4(uint32 actor_address, uint32 frame);
uint32 sub_800CB4CC(uint32 actor_address, uint32 frame);

uint32 sub_800E337C(uint32 actor_address);

uint32 sub_800C6608(uint32 actor_address, uint32 second_argument, uint32 first_argument, uint32 columns, uint32 rows);
uint32 sub_800C6848(uint32 first_argument, uint32 second_argument);

uint32 sub_800C6164(uint32 actor_address, uint32 identifier);

uint32 sub_800C61E8(uint32 actor_address, uint32 identifier);

static uint32 sub_800C6224_s13a(uint32 actor_address);
uint32 sub_800C62F4(uint32 actor_address);
uint32 sub_800C6488(uint32 actor_address);

uint32 sub_800D47D0(uint32 actor_address, uint32 first_argument, uint32 second_argument);

static uint32 sub_800D4898_s13a(uint32 actor_address);
uint32 sub_800D4244(uint32 pose_address, uint32 selector, sint32 identifier, sint32 index, uint32 resource_address);
uint32 sub_800D4928(void);
uint32 sub_800D49C0(uint32 actor_address);


static uint32 sub_800C82D0(sint32 first_angle, sint32 second_angle);

static uint32 sub_800D3FEC_s13a(uint32 actor_address, uint32 pose_address, uint32 selector, uint32 identifier);

uint32 sub_800D3E5C(uint32 actor_address);

uint32 sub_800C84C4(uint32 actor_address);

static uint32 sub_800CC390_s13a(uint32 actor_address);
static uint32 sub_800D179C_s13a(uint32 actor_address);
uint32 sub_800CADCC(uint32 actor_address);
uint32 sub_800CC8C8(uint32 actor_address);
uint32 sub_800CCA20(uint32 actor_address);
uint32 sub_800CCC40(uint32 actor_address);

uint32 sub_800D4798(uint32 container_address, uint32 point_address);

uint32 sub_800D5100(uint32 actor_address, uint32 parent_address, sint32 joint_index);

static uint32 sub_800C7B54(uint32 actor_address);

uint32 sub_800D5174(uint32 reference_value, uint32 parent_address, sint32 joint_index, uint32 mode, uint32 unused_argument, uint32 source_address, uint32 configuration);

uint32 sub_800D252C(uint32 target_value, uint32 record_address);

static uint32 sub_800D0C9C(uint32 actor_address);
static uint32 sub_800D0E9C_s13a(uint32 actor_address);
static uint32 sub_800D1574(uint32 actor_address);
uint32 sub_800CE14C(uint32 actor_address);
uint32 sub_800D0B84(uint32 actor_address);
uint32 sub_800D0FC0(uint32 actor_address);
uint32 sub_800E1A38(uint32 actor_address, uint32 packet_address);
uint32 sub_800E20AC(uint32 actor_address);

static uint32 sub_800E1FA0(uint32 source_address, uint32 value, uint32 mode);


uint32 sub_800D1D20(void);
uint32 sub_800D1FCC(uint32 selected_sound);
uint32 sub_800D2290(uint32 actor_address);
uint32 sub_800D2378(uint32 record_address);

static uint32 sub_800D208C(void);
uint32 sub_800CC160(uint32 actor_address);
uint32 sub_800D30C8(uint32 actor_address);

static uint32 sub_800C7ECC(uint32 actor_address);
static uint32 sub_800CDED4_s13a(uint32 actor_address);
uint32 sub_800C7C3C(void);
uint32 sub_800C7E10(uint32 actor_address);
uint32 sub_800CE350(uint32 actor_address);
uint32 sub_800D430C(uint32 index, uint32 output_address);

static uint32 sub_800CEAAC(uint32 actor_address);
static uint32 sub_800CF9CC(uint32 actor_address);
uint32 sub_800CD7D4(void);
uint32 sub_800CDAA8(uint32 actor_address);
uint32 sub_800CF930(uint32 actor_address);
uint32 sub_800CFE44(uint32 actor_address);

static uint32 sub_800CC820(uint32 actor_address);
static uint32 sub_800CCCB0(uint32 actor_address);
uint32 sub_800D4450(uint32 container_address, uint32 point_address, sint32 first_value, sint32 second_value, sint32 third_value);

static uint32 sub_800CC65C_s13a(uint32 actor_address);
static uint32 sub_800D1144(uint32 actor_address);
uint32 sub_800CC49C(void);
uint32 sub_800CE228(uint32 actor_address);
uint32 sub_800CFF18(uint32 actor_address);

void sub_800E23CC(uint32 packet_address, sint32 packet_count);
void sub_800E5880(uint32 packet_address);

uint32 sub_800C9620(uint32 actor_address, sint32 state);
uint32 sub_800CA1F0(uint32 actor_address, sint32 state);

uint32 sub_800E2BE4(uint32 actor_address, uint32 owner_value, uint32 source_value, uint32 side_length, uint32 mode);

static uint32 sub_800E2CB0(uint32 owner_value, uint32 source_value, uint32 side_length, uint32 mode);

static uint32 sub_800C9E78(uint32 actor_address, sint32 state);

static uint32 sub_800C74C4(uint32 actor_address);

static uint32 sub_800CDD00_s13a(uint32 actor_address);
uint32 sub_800CE00C(uint32 actor_address);
uint32 sub_800CE38C(uint32 actor_address);

static uint32 sub_800CDF6C(uint32 actor_address);
uint32 sub_800C8D20(uint32 actor_address, sint32 state);
uint32 sub_800CD7D4_s13a(uint32 actor_address);
uint32 sub_800CFDB8(uint32 actor_address);

static uint32 sub_800CB020(uint32 actor_address, sint32 state);
uint32 sub_800D1328(uint32 actor_address);

static uint32 sub_800C9084(uint32 actor_address, sint32 state);
uint32 sub_800C8324(uint32 actor_address);

static uint32 sub_800CE0B0(uint32 actor_address);
uint32 sub_800C75A0(uint32 actor_address);
uint32 sub_800C8C40(uint32 actor_address, sint32 state);

static uint32 sub_800CD85C(uint32 actor_address);
uint32 sub_800C9214(uint32 actor_address, sint32 state);

static uint32 sub_800C6C0C(uint32 actor_address);
static uint32 sub_800CE790_s13a(uint32 actor_address);


#endif
