#ifndef VR10_H
#define VR10_H

#include "../common.h"

uint32 sub_800DE3AC(uint32 option);
uint32 sub_800DE3D0(uint32 option, uint32 default_value);
uint32 sub_800DE418(uint32 option);
uint32 sub_800DE43C(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800DE4BC(uint32 option, uint32 vector_address);
uint32 sub_800D48E8(void);
uint32 sub_800DE4EC(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800DE5DC(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800DE89C(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800DF3F0(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800DF164(uint32 actor_address);
uint32 sub_800DF51C(uint32 flags, uint32 duration);
uint32 sub_800DF5BC(uint32 message_id);
uint32 sub_800D57B4(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800DB750(uint32 unused_parameter, uint32 vector_address);

void sub_800E8158(uint32 actor_address);

uint32 sub_800D1DB4(uint32 value, uint32 incoming_result);

uint32 sub_800DB5B4(uint32 actor_address, uint32 controller, uint32 output_address);

uint32 sub_800DB6BC(uint32 argument, uint32 context);

uint32 sub_800DA7A8(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DA934(uint32 argument, uint32 context);

uint32 sub_800DEF5C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DF0D0(uint32 argument, uint32 context);

uint32 sub_800DAEE8(uint32 actor_address);

uint32 sub_800C78F0(uint32 actor_address, uint32 incoming_result);

uint32 sub_800C6F40(uint32 actor_address);

uint32 sub_800C7160(uint32 actor_address);

uint32 sub_800E6A30(void);

uint64 sub_800E8524(uint32 actor_address);

uint32 sub_800E8BB0(uint32 owner_address, uint32 script_address);
uint32 sub_800E8A3C(uint32 actor_address, uint32 script_address);

uint32 sub_800E163C(uint32 actor_address);

uint32 sub_800E1738(uint32 actor_address);

uint32 sub_800E19EC(uint32 actor_address);

uint32 sub_800E1BBC(uint32 actor_address);

uint32 sub_800E1D48(uint32 actor_address);

uint32 sub_800E1F1C(uint32 actor_address, uint32 script_address);

uint32 sub_800E2154(uint32 unused_argument, uint32 script_address);

uint32 sub_800E398C(uint32 actor_address, uint32 script_address);

uint32 sub_800E3AA4(uint32 unused_argument, uint32 script_address);

uint32 sub_800E6EDC(uint32 current_address, uint32 target_address, uint32 packets_address, uint32 panel_address);

uint32 sub_800DC430(uint32 actor_address, uint32 position_address, uint32 parameter, uint32 mode);

uint32 sub_800DC770(uint32 position_address, uint32 parameter, uint32 mode);

uint32 sub_800D525C(uint32 actor_address, uint32 color);

uint32 sub_800D52FC(uint32 first_address, uint32 second_address, uint32 color);

uint32 sub_800D4004(uint32 actor_address);

uint32 sub_800D40D4(uint32 actor_address);

uint32 sub_800D41E8(uint32 packets_address, uint32 position_address, uint32 unused_texture_name_address, uint32 y_offset);

uint32 sub_800D1F3C(uint32 vector_address, uint32 flags);

uint32 sub_800D2004(void);

uint32 sub_800D2064(void);

uint32 sub_800D1D5C(uint32 value);

uint32 sub_800D1DD4(void);

static uint32 sub_800D1F98(void);

uint32 sub_800CC4D4(uint32 actor_address, uint32 mode);

uint32 sub_800CEFE8(uint32 actor_address);

uint32 sub_800CD3B8(uint32 packets_address, uint32 mode);

uint32 sub_800CF080(uint32 actor_address);

uint32 sub_800CF26C(uint32 actor_address);

uint32 sub_800CF2E0(uint32 actor_address);

uint32 sub_800CEA1C(uint32 actor_address);

uint32 sub_800CF0F4(uint32 actor_address);

uint32 sub_800CF424(uint32 actor_address);

uint32 sub_800CF750(uint32 actor_address);

uint32 sub_800CF4B4(uint32 actor_address);

static uint32 sub_800CF640(uint32 actor_address);

uint32 sub_800CF50C(uint32 actor_address);

uint32 sub_800CF568(uint32 actor_address);

uint32 sub_800CF9E8(uint32 actor_address);

uint32 sub_800CFA84(uint32 actor_address);

uint32 sub_800CFB54(uint32 actor_address);

uint32 sub_800CFBE8(uint32 actor_address);

uint32 sub_800CFC78(uint32 actor_address);

uint32 sub_800CF7F8(uint32 actor_address);

uint32 sub_800D235C(uint32 *output);

uint32 sub_800D23B0(uint32 *output);

uint32 sub_800D240C(uint32 *output);

sint32 sub_800D231C(sint32 divisor);

uint32 sub_800D6FB4(uint32 actor_address);

uint32 sub_800D6EB8(uint32 actor_address);

uint32 sub_800D70A0(uint32 actor_address, uint32 argument, uint32 context);

static uint32 sub_800D72B0(uint32 argument, uint32 context);

uint32 sub_800D6C4C(uint32 actor_address);

uint32 sub_800CFD54(uint32 actor_address);

sint32 sub_800DAF28(void);

uint32 sub_800DAFA8(uint32 actor_address);

uint32 sub_800DB164(uint32 actor_address);

uint32 sub_800DB3DC(void);

uint32 sub_800DBDA4(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800DC0D4(uint32 argument, uint32 context);


static uint32 sub_800CFCF0(uint32 actor_address);

sint32 sub_800E1828(uint32 actor_address, uint32 context);
uint32 sub_800E1968(uint32 unused_argument, uint32 script_address);

static uint32 sub_800E1514(uint32 actor_address, uint32 texture_hash, uint32 packet_address, uint32 x, uint32 y);
uint32 sub_800E7028(uint32 record_address);
uint32 sub_800E834C(uint32 actor_address);
uint32 sub_800E85BC(uint32 actor_address);

static uint32 sub_800D1E38_vr10(void);

void sub_800D1D44(uint32 index, uint32 value);

static uint32 sub_800C79B4(uint32 unused_argument, uint32 output_address);
uint32 sub_800C7A10(uint32 unused_argument, uint32 output_address);

uint32 sub_800C7A6C(uint32 unused_argument, uint32 output_address);

uint32 sub_800C7910(uint32 actor_address);

static uint32 sub_800C80D4(uint32 first_argument, uint32 second_argument);
static uint32 sub_800D3908_vr10(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800C7C14(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800CD9E8(uint32 actor_address, uint32 record_address);
uint32 sub_800D2FB0(uint32 actor_address, uint32 record_address);
uint32 sub_800D3DD8(uint32 first_argument, uint32 second_argument);
uint32 sub_800DAD48(uint32 actor_address, uint32 argument);
uint32 sub_800DADE4(uint32 argument);
uint32 sub_800DD680(uint32 actor_address, uint32 argument);
uint32 sub_800DD838(uint32 argument);

uint32 sub_800D4394(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue);

uint32 sub_800CC910(uint32 actor_address, uint32 selector);
uint32 sub_800CC95C(uint32 actor_address, uint32 callback);
uint32 sub_800CE94C(uint32 actor_address);
uint32 sub_800CE9DC(uint32 actor_address);
uint32 sub_800CFF10(uint32 actor_address);
uint32 sub_800CFFA4(uint32 actor_address);
uint32 sub_800D0014(uint32 actor_address);
uint32 sub_800DB450(uint32 actor_address);

uint32 sub_800D4A68(uint32 container_address, uint32 point_address, uint32 identifier);
uint32 sub_800D4B4C(uint32 container_address, uint32 point_address);

static uint32 sub_800D35F8(void);
uint32 sub_800CCA1C(uint32 actor_address);
uint32 sub_800CCF24(uint32 actor_address);
uint32 sub_800D3840(void);

uint32 sub_800DAC08(uint32 actor_address);
uint32 sub_800E5AC0(uint32 packet_address, uint32 frame);

uint32 sub_800E4618(uint32 rectangle_address);

uint32 sub_800C6CE4(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800C6D50(uint32 first_argument, uint32 second_argument);

uint32 sub_800D4C78(uint32 actor_address, uint32 first_argument, uint32 second_argument);

static uint32 sub_800D4D40(uint32 actor_address);
static uint32 sub_800D4E68(uint32 actor_address);
uint32 sub_800D46EC(uint32 pose_address, uint32 selector, sint32 identifier, sint32 index, uint32 resource_address);
uint32 sub_800D4DD0(void);


uint32 sub_800C88D4(sint32 first_angle, sint32 second_angle);

uint32 sub_800D4494(uint32 actor_address, uint32 pose_address, uint32 selector, uint32 identifier);

uint32 sub_800D4304(uint32 actor_address);

static uint32 sub_800CCECC_vr10(uint32 actor_address);
static uint32 sub_800CD244(uint32 actor_address);
uint32 sub_800CB3D0(uint32 actor_address);
uint32 sub_800CC994(uint32 actor_address);
uint32 sub_800CD024(uint32 actor_address);
uint32 sub_800D1C44(uint32 actor_address);

uint32 sub_800E0034(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument, uint32 fourth_argument);
uint32 sub_800E01DC(uint32 first_argument, uint32 second_argument, uint32 third_argument, uint32 fourth_argument);

uint32 sub_800D4C40(uint32 container_address, uint32 point_address);

uint32 sub_800D55A8(uint32 actor_address, uint32 parent_address, sint32 joint_index);

uint32 sub_800C8158(uint32 actor_address);

static uint32 sub_800D561C(uint32 reference_value, uint32 parent_address, sint32 joint_index, uint32 mode, uint32 unused_argument, uint32 source_address, uint32 configuration);

uint32 sub_800D29D4(uint32 target_value, uint32 record_address);

static uint32 sub_800D102C_vr10(uint32 actor_address);
uint32 sub_800CE5F4(uint32 actor_address);
uint32 sub_800D1144_88abe616(uint32 actor_address);
uint32 sub_800D1344(uint32 actor_address);
uint32 sub_800D1468(uint32 actor_address);
uint32 sub_800D1A1C(uint32 actor_address);

uint32 sub_800D21C8(void);
uint32 sub_800D2474(uint32 selected_sound);
uint32 sub_800D2738(uint32 actor_address);
uint32 sub_800D2820(uint32 record_address);

uint32 sub_800CC764(uint32 actor_address);
uint32 sub_800D2534(void);
uint32 sub_800D3570(uint32 actor_address);

uint32 sub_800C8240(void);
uint32 sub_800C8414(uint32 actor_address);
uint32 sub_800C84D0(uint32 actor_address);
uint32 sub_800CE37C(uint32 actor_address);
uint32 sub_800CE7F8(uint32 actor_address);
uint32 sub_800D47B4(uint32 index, uint32 output_address);

static uint32 sub_800CEF54_vr10(uint32 actor_address);
static uint32 sub_800CFDD8_vr10(uint32 actor_address);
static uint32 sub_800CFE74(uint32 actor_address);
uint32 sub_800CDC7C(void);
uint32 sub_800CDF50(uint32 actor_address);
uint32 sub_800D02EC(uint32 actor_address);

uint32 sub_800CCE24(uint32 actor_address);
uint32 sub_800CD2B4(uint32 actor_address);
uint32 sub_800D48F8(uint32 container_address, uint32 point_address, sint32 first_value, sint32 second_value, sint32 third_value);

static uint32 sub_800CCAA0_vr10(void);
static uint32 sub_800CE6D0_vr10(uint32 actor_address);
static uint32 sub_800D03C0(uint32 actor_address);
uint32 sub_800CCC60(uint32 actor_address);
uint32 sub_800D15EC(uint32 actor_address);

void sub_800DD8BC(uint32 packet_address, sint32 packet_count);
void sub_800E8CCC(uint32 packet_address);

uint32 sub_800C9C24(uint32 actor_address, sint32 state);
uint32 sub_800CA7F4(uint32 actor_address, sint32 state);

uint32 sub_800DE0D4(uint32 actor_address, uint32 owner_value, uint32 source_value, uint32 side_length, uint32 mode);

uint32 sub_800DE1A0(uint32 owner_value, uint32 source_value, uint32 side_length, uint32 mode);

uint32 sub_800CA47C(uint32 actor_address, sint32 state);

uint32 sub_800C7AC8(uint32 actor_address);

static uint32 sub_800CE1A8(uint32 actor_address);
static uint32 sub_800CE834(uint32 actor_address);
uint32 sub_800CE4B4(uint32 actor_address);

static uint32 sub_800CE414(uint32 actor_address);
uint32 sub_800C9324(uint32 actor_address, sint32 state);
uint32 sub_800CDC7C_vr10(uint32 actor_address);
uint32 sub_800D0260(uint32 actor_address);

uint32 sub_800CB624(uint32 actor_address, sint32 state);
uint32 sub_800D17D0(uint32 actor_address);

uint32 sub_800C8928(uint32 actor_address);
uint32 sub_800C9688(uint32 actor_address, sint32 state);

uint32 sub_800C7BA4(uint32 actor_address);
uint32 sub_800C9244(uint32 actor_address, sint32 state);
uint32 sub_800CE558(uint32 actor_address);

static uint32 sub_800C9818_vr10(uint32 actor_address, sint32 state);
uint32 sub_800CDD04(uint32 actor_address);

static uint32 sub_800CEC38_vr10(uint32 actor_address);
uint32 sub_800C7210(uint32 actor_address);


#endif
