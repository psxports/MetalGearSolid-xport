#ifndef S00A_H
#define S00A_H

#include "../common.h"

uint32 sub_800DB654(uint32 option);
uint32 sub_800DB678(uint32 option, uint32 default_value);
uint32 sub_800DB6C0(uint32 option);
uint32 sub_800DB6E4(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800DB764(uint32 option, uint32 vector_address);
uint32 sub_800D4020(void);
uint32 sub_800DB794(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800DB844(void);
uint32 sub_800DB884(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800DBB44(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800E0C84(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800E09F8(uint32 actor_address);
uint32 sub_800E0DB0(uint32 flags, uint32 duration);
uint32 sub_800E0E50(uint32 message_id);
sint32 sub_800E1B28(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800E1DF4(uint32 time_value, uint32 enable_value);
uint32 sub_800E1EA0(uint32 message_id);
uint32 sub_800E1758(uint32 actor_address);
uint32 sub_800C64A0(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800D69F0(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800D8114(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800D8CBC(uint32 unused_parameter, uint32 vector_address);

uint32 sub_800D14EC(uint32 value, uint32 incoming_result);

uint32 sub_800D6788(uint32 actor_address, uint32 controller, uint32 output_address);

uint32 sub_800D6890(uint32 argument, uint32 context);

uint32 sub_800E24DC(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E25EC(uint32 argument, uint32 context);

uint32 sub_800D51A0(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D532C(uint32 argument, uint32 context);

uint32 sub_800E3070(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E30E4(uint32 argument, uint32 context);

uint32 sub_800E2EE0(uint32 actor_address);

uint32 sub_800E0EFC(uint32 record_address, uint32 x, uint32 y, uint32 first_texture, uint32 second_texture);

uint32 sub_800E13BC(uint32 actor_address, uint32 unused_argument, uint32 unused_context);

uint32 sub_800E14E0(uint32 argument, uint32 context);

uint32 sub_800E10E0(uint32 ordering_table, uint32 record_address);

uint32 sub_800E12D0(uint32 actor_address);

uint32 sub_800E1574(uint32 actor_address);

uint32 sub_800E160C(uint32 x, uint32 y, uint32 delay, uint32 duration, uint32 first_texture, uint32 second_texture);

uint32 sub_800E1730(uint32 x, uint32 y, uint32 delay, uint32 duration, uint32 texture);

uint32 sub_800DA838(uint32 argument, uint32 context);

uint32 sub_800D9C4C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DAC38(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DAD54(uint32 argument, uint32 context);

uint32 sub_800DA8CC(uint32 vertices_address, uint32 count, uint32 context);

uint32 sub_800D8A7C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D8B8C(uint32 argument, uint32 context);

uint32 sub_800D8960(uint32 actor_address);



uint32 sub_800E2DC8(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E2E4C(uint32 argument, uint32 context);

uint32 sub_80034898(uint32 vector_address, sint32 effect, uint32 mode);

uint32 sub_80034AA0(uint32 vector_address, sint32 effect, sint32 range);

uint32 sub_800E2C1C(uint32 actor_address);

uint32 sub_800DC8EC(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DCF78(uint32 argument, uint32 context);

uint32 sub_800E07F0(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E0964(uint32 argument, uint32 context);

uint32 sub_800E342C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E34FC(uint32 argument, uint32 context);

uint32 sub_800E327C(uint32 actor_address);

uint32 sub_800E3378(uint32 actor_address);

uint32 sub_800E3300(uint32 actor_address);

uint32 sub_800DF7F4(uint32 resource, uint32 model_context, uint32 flags);

uint32 sub_800DF890(uint32 resource, uint32 model_context);

uint32 sub_800D60BC(uint32 actor_address);

uint32 sub_800C7028(uint32 actor_address, uint32 incoming_result);

uint32 sub_800C6678(uint32 actor_address);

uint32 sub_800C6898(uint32 actor_address);

uint32 sub_800D4994(uint32 actor_address, uint32 color);

uint32 sub_800D4A34(uint32 first_address, uint32 second_address, uint32 color);

uint32 sub_800D373C(uint32 actor_address);

uint32 sub_800D380C(uint32 actor_address);

uint32 sub_800D3920(uint32 packets_address, uint32 position_address, uint32 unused_texture_name_address, uint32 y_offset);

uint32 sub_800D1674(uint32 vector_address, uint32 flags);

uint32 sub_800D173C(void);

uint32 sub_800D16D0(void);

uint32 sub_800D179C(void);

uint32 sub_800D150C(void);

static uint32 sub_800D1494(uint32 value);

uint32 sub_800D1570(void);

uint32 sub_800CBC0C(uint32 actor_address, uint32 mode);

uint32 sub_800CE720(uint32 actor_address);

uint32 sub_800CCAF0(uint32 packets_address, uint32 mode);

uint32 sub_800CE7B8(uint32 actor_address);

uint32 sub_800CE9A4(uint32 actor_address);

static uint32 sub_800CEA18(uint32 actor_address);

uint32 sub_800CE154(uint32 actor_address);

uint32 sub_800CE82C(uint32 actor_address);

uint32 sub_800CEB5C(uint32 actor_address);

uint32 sub_800CEE88(uint32 actor_address);

uint32 sub_800CEBEC(uint32 actor_address);

uint32 sub_800CED78(uint32 actor_address);

uint32 sub_800CEC44(uint32 actor_address);

uint32 sub_800CECA0(uint32 actor_address);

uint32 sub_800CF120(uint32 actor_address);

uint32 sub_800CF1BC(uint32 actor_address);

uint32 sub_800CF28C(uint32 actor_address);

uint32 sub_800CF320(uint32 actor_address);

uint32 sub_800CF3B0(uint32 actor_address);

uint32 sub_800CF428(uint32 actor_address);

static uint32 sub_800D1A94(uint32 *output);

uint32 sub_800D1AE8(uint32 *output);

uint32 sub_800D1B44(uint32 *output);

sint32 sub_800D1A54(sint32 divisor);

uint32 sub_800D8FA0(uint32 actor_address, uint32 row, uint32 phase, uint32 slot);

static uint32 sub_800D9B60(uint32 actor_address, uint32 row, uint32 phase, uint32 direction);

uint32 sub_800D94A8(uint32 actor_address);

uint32 sub_800CF48C(uint32 actor_address);

uint32 sub_800DF8B0(uint32 resource, uint32 model_context);
uint32 sub_800DD538(uint32 object_address, uint32 resource, uint32 flags);

static uint32 sub_800D56A8(uint32 actor_address);
uint32 sub_800D57C4(uint32 actor_address);

uint32 sub_800D55B4(uint32 packet_address, uint8 color);

sint32 sub_800D5858(uint32 actor_address, uint32 context);

uint32 sub_800D5944(uint32 argument, uint32 context);

uint32 sub_800D59D0(uint32 actor_address);

uint32 sub_800D5B04(uint32 actor_address);

uint32 sub_800D5BC8(uint32 actor_address);

uint32 sub_800D5C20(uint32 actor_address);

uint32 sub_800D5C68(uint32 actor_address, XportMemoryRef position_ref, XportMemoryRef rotation_ref, sint32 mode, uint32 context);

sint32 sub_800D60FC(void);

uint32 sub_800D617C(uint32 actor_address);

uint32 sub_800D6338(uint32 actor_address);

static uint32 sub_800D65B0(void);

static uint32 sub_800CEF30(uint32 actor_address);

static void sub_800D147C(uint32 index, uint32 value);

uint32 sub_800C70EC(uint32 unused_argument, uint32 output_address);
uint32 sub_800C7148(uint32 unused_argument, uint32 output_address);

uint32 sub_800C71A4(uint32 unused_argument, uint32 output_address);

uint32 sub_800C7048(uint32 actor_address);

uint32 sub_800C64F8(uint32 actor_address, uint32 argument, uint32 vector_count);
uint32 sub_800C65DC(uint32 unused_argument, uint32 argument);

static uint32 sub_800C780C(uint32 first_argument, uint32 second_argument);
uint32 sub_800C734C(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800CD120(uint32 actor_address, uint32 record_address);
uint32 sub_800D26E8(uint32 actor_address, uint32 record_address);
uint32 sub_800D3040(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800D3510(uint32 first_argument, uint32 second_argument);
uint32 sub_800DAF70(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800DB070(uint32 first_argument, uint32 second_argument);
uint32 sub_800DB474(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800DB570(uint32 first_argument, uint32 second_argument);
uint32 sub_800DDC50(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800DDD50(uint32 first_argument, uint32 second_argument);
uint32 sub_800DECEC(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800DEE3C(uint32 first_argument, uint32 second_argument);
uint32 sub_800E22EC(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800E23BC(uint32 first_argument, uint32 second_argument);

uint32 sub_800D3ACC(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue);

static uint32 sub_800CF74C_s00a(uint32 actor_address);
uint32 sub_800CC048(uint32 actor_address, uint32 selector);
uint32 sub_800CC094(uint32 actor_address, uint32 callback);
uint32 sub_800CE084(uint32 actor_address);
uint32 sub_800CE114(uint32 actor_address);
uint32 sub_800CF648(uint32 actor_address);
uint32 sub_800CF6DC(uint32 actor_address);
uint32 sub_800D6624(uint32 actor_address);

uint32 sub_800D41A0(uint32 container_address, uint32 point_address, uint32 identifier);
uint32 sub_800D4284(uint32 container_address, uint32 point_address);

uint32 sub_800CC154(uint32 actor_address);
uint32 sub_800CC65C(uint32 actor_address);
uint32 sub_800D2D30(void);
uint32 sub_800D2F78(void);

uint32 sub_800E245C(uint32 actor_address);

uint32 sub_800C6130(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800C619C(uint32 first_argument, uint32 second_argument);

uint32 sub_800D43B0(uint32 actor_address, uint32 first_argument, uint32 second_argument);

static uint32 sub_800D3E24_s00a(uint32 pose_address, uint32 selector, sint32 identifier, sint32 index, uint32 resource_address);
uint32 sub_800D4478(uint32 actor_address);
uint32 sub_800D4508(void);
uint32 sub_800D45A0(uint32 actor_address);


uint32 sub_800C800C(sint32 first_angle, sint32 second_angle);

static uint32 sub_800D3BCC_s00a(uint32 actor_address, uint32 pose_address, uint32 selector, uint32 identifier);

uint32 sub_800D3A3C(uint32 actor_address);

static uint32 sub_800CC604_s00a(uint32 actor_address);
static uint32 sub_800CC97C_s00a(uint32 actor_address);
static uint32 sub_800D137C_s00a(uint32 actor_address);
uint32 sub_800CAB08(uint32 actor_address);
uint32 sub_800CC0CC(uint32 actor_address);
uint32 sub_800CC75C(uint32 actor_address);

static uint32 sub_800D4378(uint32 container_address, uint32 point_address);

uint32 sub_800D4CE0(uint32 actor_address, uint32 parent_address, sint32 joint_index);

uint32 sub_800C7890(uint32 actor_address);

uint32 sub_800D4D54(uint32 reference_value, uint32 parent_address, sint32 joint_index, uint32 mode, uint32 unused_argument, uint32 source_address, uint32 configuration);

uint32 sub_800D210C(uint32 target_value, uint32 record_address);

static uint32 sub_800D087C_s00a(uint32 actor_address);
static uint32 sub_800D1154(uint32 actor_address);
uint32 sub_800CDD2C(uint32 actor_address);
uint32 sub_800D0764(uint32 actor_address);
uint32 sub_800D0A7C(uint32 actor_address);
uint32 sub_800D0BA0(uint32 actor_address);

static uint32 sub_800D1E70_s00a(uint32 actor_address);
uint32 sub_800D1900(void);
uint32 sub_800D1BAC(uint32 selected_sound);
uint32 sub_800D1F58(uint32 record_address);

static uint32 sub_800D1C6C_s00a(void);
uint32 sub_800CBE9C(uint32 actor_address);
uint32 sub_800D2CA8(uint32 actor_address);
uint32 sub_800DF930(uint32 object_address, uint32 record_address);

static uint32 sub_800C7B4C_s00a(uint32 actor_address);
static uint32 sub_800C7C08(uint32 actor_address);
static uint32 sub_800D3EEC_s00a(uint32 index, uint32 output_address);
uint32 sub_800C7978(void);
uint32 sub_800CDAB4(uint32 actor_address);
uint32 sub_800CDF30(uint32 actor_address);

static uint32 sub_800CF510(uint32 actor_address);
uint32 sub_800CD3B4(void);
uint32 sub_800CD688(uint32 actor_address);
uint32 sub_800CE68C(uint32 actor_address);
uint32 sub_800CF5AC(uint32 actor_address);
uint32 sub_800CFA24(uint32 actor_address);

static uint32 sub_800CC9EC(uint32 actor_address);
static uint32 sub_800D4030_s00a(uint32 container_address, uint32 point_address, sint32 first_value, sint32 second_value, sint32 third_value);
uint32 sub_800CC55C(uint32 actor_address);

static uint32 sub_800D0D24(uint32 actor_address);
uint32 sub_800CC1D8(void);
uint32 sub_800CC398(uint32 actor_address);
uint32 sub_800CDE08(uint32 actor_address);
uint32 sub_800CFAF8(uint32 actor_address);

void sub_800DFA0C(uint32 packet_address, sint32 packet_count);
void sub_800E3590(uint32 packet_address);

uint32 sub_800C935C(uint32 actor_address, sint32 state);
uint32 sub_800C9F2C(uint32 actor_address, sint32 state);

uint32 sub_800E0224(uint32 actor_address, uint32 owner_value, uint32 source_value, uint32 side_length, uint32 mode);

uint32 sub_800E02F0(uint32 owner_value, uint32 source_value, uint32 side_length, uint32 mode);

uint32 sub_800C9BB4(uint32 actor_address, sint32 state);

uint32 sub_800C7200(uint32 actor_address);

uint32 sub_800CD8E0(uint32 actor_address);
uint32 sub_800CDBEC(uint32 actor_address);
uint32 sub_800CDF6C(uint32 actor_address);

static uint32 sub_800CF998(uint32 actor_address);
uint32 sub_800C8A5C(uint32 actor_address, sint32 state);
uint32 sub_800CD3B4_s00a(uint32 actor_address);
uint32 sub_800CDB4C(uint32 actor_address);

static uint32 sub_800CAD5C(uint32 actor_address, sint32 state);
static uint32 sub_800D0F08(uint32 actor_address);

static uint32 sub_800C8DC0(uint32 actor_address, sint32 state);
uint32 sub_800C8060(uint32 actor_address);

uint32 sub_800C72DC(uint32 actor_address);
uint32 sub_800C897C(uint32 actor_address, sint32 state);
uint32 sub_800CDC90(uint32 actor_address);

static uint32 sub_800CD43C_s00a(uint32 actor_address);
uint32 sub_800C8F50(uint32 actor_address, sint32 state);

static uint32 sub_800CE370_s00a(uint32 actor_address);
uint32 sub_800C6948(uint32 actor_address);


#endif
