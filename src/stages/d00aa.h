#ifndef D00AA_H
#define D00AA_H

#include "../common.h"

uint32 sub_800DFE30(uint32 option);
uint32 sub_800C6208(uint32 actor_address);
uint32 sub_800C6428(uint32 actor_address);
uint32 sub_800C6BB8(uint32 actor_address, uint32 incoming_result);
void sub_800D107C(uint32 value);
uint32 sub_800D3BB0(void);
uint32 sub_800D4D30(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800D4EBC(uint32 argument, uint32 context);
uint32 sub_800D5238(uint32 actor_address);
uint32 sub_800D5354(uint32 actor_address);
uint32 sub_800D64A8(uint32 actor_address, uint32 controller, uint32 output_address);
uint32 sub_800D65B0(uint32 argument, uint32 context);
static uint32 sub_800D9A34(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800DA620(uint32 argument, uint32 context);
uint32 sub_800DB150(uint32 argument, uint32 context);
uint32 sub_800DCFC4(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800DD0E0(uint32 argument, uint32 context);
uint32 sub_800DF0B8(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800DF744(uint32 argument, uint32 context);
uint32 sub_800E0020(void);
uint32 sub_800E1D30(uint32 actor_address, uint32 unused_argument, uint32 unused_context);
uint32 sub_800E1E54(uint32 argument, uint32 context);
uint32 sub_800DFE54(uint32 option, uint32 default_value);
uint32 sub_800DFE9C(uint32 option);
uint32 sub_800DFEC0(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800DFF40(uint32 option, uint32 vector_address);
uint32 sub_800E0320(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
uint32 sub_800DFF70(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800E0060(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800E136C(uint32 actor_address);
sint32 sub_800E15F8(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800E1724(uint32 flags, uint32 duration);
uint32 sub_800E17C4(uint32 message_id);
uint32 sub_800E2768(uint32 time_value, uint32 enable_value);
uint32 sub_800E2814(uint32 message_id);
sint32 sub_800E249C(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800E20CC(uint32 actor_address);
uint32 sub_800C6030(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800D6710(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800D8AA4(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800DAC54(uint32 unused_parameter, uint32 vector_address);
sint32 sub_800DACAC(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800DAC1C(uint32 actor_address, uint32 incoming_result);
uint32 sub_800DA750(uint32 actor_address);

uint32 sub_800E1870(uint32 record_address, uint32 x, uint32 y, uint32 first_texture, uint32 second_texture);

uint32 sub_800E1A54(uint32 ordering_table, uint32 record_address);

uint32 sub_800E1C44(uint32 actor_address);

uint32 sub_800E1EE8(uint32 actor_address);

uint32 sub_800E1F80(uint32 x, uint32 y, uint32 delay, uint32 duration, uint32 first_texture, uint32 second_texture);

uint32 sub_800E20A4(uint32 x, uint32 y, uint32 delay, uint32 duration, uint32 texture);

uint32 sub_800DCC58(uint32 vertices_address, uint32 count, uint32 context);

uint32 sub_800E06A8(uint32 resource, uint32 model_context, uint32 flags);

uint32 sub_800E0744(uint32 resource, uint32 model_context);

uint32 sub_800D4524(uint32 actor_address, uint32 color);

uint32 sub_800D32CC(uint32 actor_address);

uint32 sub_800D1204(uint32 vector_address, uint32 flags);

uint32 sub_800D12CC(void);

uint32 sub_800D1260(void);

uint32 sub_800D132C(void);

uint32 sub_800D1024(uint32 value);

uint32 sub_800D109C(void);

static uint32 sub_800D45C4(uint32 first_address, uint32 second_address, uint32 color);

static uint32 sub_800D339C(uint32 actor_address);

uint32 sub_800D1100(void);

uint32 sub_800CB79C(uint32 actor_address, uint32 mode);

uint32 sub_800CC680(uint32 packets_address, uint32 mode);

uint32 sub_800CE348(uint32 actor_address);

uint32 sub_800CE534(uint32 actor_address);

uint32 sub_800CE5A8(uint32 actor_address);

uint32 sub_800CDCE4(uint32 actor_address);

uint32 sub_800CE3BC(uint32 actor_address);

uint32 sub_800CE6EC(uint32 actor_address);

static uint32 sub_800CEA18(uint32 actor_address);

uint32 sub_800CE77C(uint32 actor_address);

static sint32 sub_800D3AC8(uint32 object_address, sint32 previous_index, uint32 position_address);

static uint32 sub_800CE908(uint32 actor_address);

uint32 sub_800CE7D4(uint32 actor_address);

uint32 sub_800CE830(uint32 actor_address);

uint32 sub_800CECB0(uint32 actor_address);

uint32 sub_800CEE1C(uint32 actor_address);

uint32 sub_800CEEB0(uint32 actor_address);

uint32 sub_800CEF40(uint32 actor_address);

uint32 sub_800CEFB8(uint32 actor_address);

uint32 sub_800CEAC0(uint32 actor_address);

uint32 sub_800D1624(uint32 *output);

uint32 sub_800D1678(uint32 *output);

uint32 sub_800D16D4(uint32 *output);

static sint32 sub_800D15E4(sint32 divisor);

uint32 sub_800D8D88(uint32 actor_address, uint32 row, uint32 phase, uint32 slot);

uint32 sub_800D9948(uint32 actor_address, uint32 row, uint32 phase, uint32 direction);

uint32 sub_800D9290(uint32 actor_address);

uint32 sub_800CF01C(uint32 actor_address);

uint32 sub_800DFD04(uint32 object_address, uint32 resource, uint32 flags);

static uint32 sub_800E0764(uint32 resource, uint32 model_context);

uint32 sub_800D5144(uint32 packet_address, uint8 color);

sint32 sub_800D53E8(uint32 actor_address, uint32 context);

uint32 sub_800D54D4(uint32 argument, uint32 context);

uint32 sub_800D5560(uint32 actor_address);

uint32 sub_800D5694(uint32 actor_address);

uint32 sub_800D5758(uint32 actor_address);

uint32 sub_800D57B0(uint32 actor_address);

uint32 sub_800D57F8(uint32 actor_address, XportMemoryRef position_ref, XportMemoryRef rotation_ref, sint32 mode, uint32 context);

static uint32 sub_800CED4C_d00aa(uint32 actor_address);

uint32 sub_800CE2B0(uint32 actor_address);

static uint32 sub_800D34B0_d00aa(uint32 packets_address, uint32 position_address, uint32 unused_texture_name_address, uint32 y_offset);

void sub_800D100C(uint32 index, uint32 value);

uint32 sub_800C6C7C(uint32 unused_argument, uint32 output_address);
uint32 sub_800C6CD8(uint32 unused_argument, uint32 output_address);

uint32 sub_800C6D34(uint32 unused_argument, uint32 output_address);

static uint32 sub_800C6BD8(uint32 actor_address);

uint32 sub_800C6088(uint32 actor_address, uint32 argument, uint32 vector_count);
uint32 sub_800C616C(uint32 unused_argument, uint32 argument);

static uint32 sub_800D2278_d00aa(uint32 actor_address, uint32 record_address);
uint32 sub_800C6EDC(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800C739C(uint32 first_argument, uint32 second_argument);
uint32 sub_800CCCB0(uint32 actor_address, uint32 record_address);
uint32 sub_800D2BD0(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800D30A0(uint32 first_argument, uint32 second_argument);
uint32 sub_800DD2FC(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800DD3FC(uint32 first_argument, uint32 second_argument);
uint32 sub_800DDB90(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800DDCE0(uint32 first_argument, uint32 second_argument);

uint32 sub_800D365C(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue);

static uint32 sub_800CF26C(uint32 actor_address);
uint32 sub_800CBBD8(uint32 actor_address, uint32 selector);
uint32 sub_800CBC24(uint32 actor_address, uint32 callback);
uint32 sub_800CDC14(uint32 actor_address);
uint32 sub_800CDCA4(uint32 actor_address);
uint32 sub_800CF1D8(uint32 actor_address);
uint32 sub_800CF2DC(uint32 actor_address);
uint32 sub_800D6344(uint32 actor_address);

static uint32 sub_800D3D30(uint32 container_address, uint32 point_address, uint32 identifier);
static uint32 sub_800D3E14(uint32 container_address, uint32 point_address);

static uint32 sub_800CBCE4(uint32 actor_address);
static uint32 sub_800D2B08(void);
uint32 sub_800CC1EC(uint32 actor_address);
uint32 sub_800D28C0(void);

uint32 sub_800D85C0(uint32 first_packet, uint32 second_packet, uint32 count, uint32 texture_address, uint32 mode);

uint32 sub_800D3F40(uint32 actor_address, uint32 first_argument, uint32 second_argument);

static uint32 sub_800D39B4_d00aa(uint32 pose_address, uint32 selector, sint32 identifier, sint32 index, uint32 resource_address);
uint32 sub_800D4008(uint32 actor_address);
uint32 sub_800D4098(void);
uint32 sub_800D4130(uint32 actor_address);


static uint32 sub_800C7B9C(sint32 first_angle, sint32 second_angle);

uint32 sub_800D375C(uint32 actor_address, uint32 pose_address, uint32 selector, uint32 identifier);

static uint32 sub_800D35CC_d00aa(uint32 actor_address);

uint32 sub_800D5C44(uint32 actor_address);
uint32 sub_800D5E74(uint32 actor_address);
uint32 sub_800D5F2C(uint32 actor_address);

static uint32 sub_800D0F0C_d00aa(uint32 actor_address);
uint32 sub_800CA698(uint32 actor_address);
uint32 sub_800CBC5C(uint32 actor_address);
uint32 sub_800CC194(uint32 actor_address);
uint32 sub_800CC2EC(uint32 actor_address);
uint32 sub_800CC50C(uint32 actor_address);

static uint32 sub_800DB478_d00aa(uint32 packets_address, uint32 actor_address, uint32 enabled, uint32 side, uint32 mode, uint32 count);
static uint32 sub_800DBBCC(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument);

uint32 sub_800DBCE8(uint32 first_argument, uint32 second_argument, uint32 third_argument);

uint32 sub_800DBD98(uint32 saved_argument);

static uint32 sub_800D88E8(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument, uint32 fourth_argument);
static uint32 sub_800D8954(uint32 first_argument, uint32 second_argument, uint32 third_argument, uint32 fourth_argument);

static uint32 sub_800D3F08_d00aa(uint32 container_address, uint32 point_address);

static uint32 sub_800D5FF4_d00aa(uint32 actor_address, uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue);

uint32 sub_800D6238(uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue, uint32 unused_argument);

uint32 sub_800D4870(uint32 actor_address, uint32 parent_address, sint32 joint_index);

uint32 sub_800C7420(uint32 actor_address);

static uint32 sub_800D48E4(uint32 reference_value, uint32 parent_address, sint32 joint_index, uint32 mode, uint32 unused_argument, uint32 source_address, uint32 configuration);

void sub_800D1C9C(uint32 target_value, uint32 record_address);

static uint32 sub_800D0CE4(uint32 actor_address);
uint32 sub_800CD8BC(uint32 actor_address);
uint32 sub_800D02F4(uint32 actor_address);
uint32 sub_800D040C(uint32 actor_address);
uint32 sub_800D060C(uint32 actor_address);
uint32 sub_800D0730(uint32 actor_address);

static uint32 sub_800D173C_d00aa(uint32 selected_sound);
static uint32 sub_800D1A00(uint32 actor_address);
static uint32 sub_800D1AE8(uint32 record_address);
uint32 sub_800D1490(void);

uint32 sub_800DB2D8(void);
uint32 sub_800DBA30(uint32 actor_address);

uint32 sub_800E3380(uint32 packet_address);

static uint32 sub_800CBA2C(uint32 actor_address);
static uint32 sub_800D17FC(void);
uint32 sub_800D2838(uint32 actor_address);
uint32 sub_800E07E4(uint32 object_address, uint32 record_address);

static uint32 sub_800CD644(uint32 actor_address);
static uint32 sub_800CDAC0_d00aa(uint32 actor_address);
static uint32 sub_800D3A7C_d00aa(uint32 index, uint32 output_address);
uint32 sub_800C7508(void);
uint32 sub_800C76DC(uint32 actor_address);
uint32 sub_800C7798(uint32 actor_address);

static uint32 sub_800CF0A0_d00aa(uint32 actor_address);
static uint32 sub_800CF5B4(uint32 actor_address);
uint32 sub_800CCF44(void);
uint32 sub_800CD218(uint32 actor_address);
uint32 sub_800CE21C(uint32 actor_address);
uint32 sub_800CF13C(uint32 actor_address);

static uint32 sub_800D3BC0_d00aa(uint32 container_address, uint32 point_address, sint32 first_value, sint32 second_value, sint32 third_value);
uint32 sub_800CC0EC(uint32 actor_address);
uint32 sub_800CC57C(uint32 actor_address);

uint32 sub_800CBD68(void);
uint32 sub_800CBF28(uint32 actor_address);
uint32 sub_800CD998(uint32 actor_address);
uint32 sub_800CF688(uint32 actor_address);
uint32 sub_800D08B4(uint32 actor_address);

static void sub_800E08C0(uint32 packet_address, sint32 packet_count);
void sub_800E3340(uint32 packet_address);

static uint32 sub_800C9ABC(uint32 actor_address, sint32 state);
uint32 sub_800C8EEC(uint32 actor_address, sint32 state);

uint32 sub_800E10D8(uint32 actor_address, uint32 owner_value, uint32 source_value, uint32 side_length, uint32 mode);

uint32 sub_800E11A4(uint32 owner_value, uint32 source_value, uint32 side_length, uint32 mode);

uint32 sub_800DAF08(uint32 actor_address, uint32 first_word, uint32 second_word, uint32 third_word, uint32 fourth_word, uint32 fifth_word, uint32 sixth_word);
uint32 sub_800DB1E4(uint32 first_word, uint32 second_word, uint32 third_word, uint32 fourth_word, uint32 fifth_word, uint32 sixth_word);

uint32 sub_800C9744(uint32 actor_address, sint32 state);

uint32 sub_800C6D90(uint32 actor_address);

static uint32 sub_800CD470_d00aa(uint32 actor_address);
uint32 sub_800CD77C(uint32 actor_address);
uint32 sub_800CDAFC(uint32 actor_address);

static uint32 sub_800CD6DC(uint32 actor_address);
uint32 sub_800C85EC(uint32 actor_address, sint32 state);
uint32 sub_800CCF44_d00aa(uint32 actor_address);
uint32 sub_800CF528(uint32 actor_address);

static uint32 sub_800CD998_d00aa(uint32 actor_address);
uint32 sub_800CA8EC(uint32 actor_address, sint32 state);
uint32 sub_800D0A98(uint32 actor_address);

static uint32 sub_800C8950(uint32 actor_address, sint32 state);
uint32 sub_800C7BF0(uint32 actor_address);

static uint32 sub_800CD820(uint32 actor_address);
uint32 sub_800C6E6C(uint32 actor_address);
uint32 sub_800C850C(uint32 actor_address, sint32 state);

static uint32 sub_800C8AE0(uint32 actor_address, sint32 state);

static uint32 sub_800C64D8(uint32 actor_address);
static uint32 sub_800CDF00_d00aa(uint32 actor_address);


#endif
