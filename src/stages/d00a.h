#ifndef D00A_H
#define D00A_H

#include "../common.h"

uint32 sub_800C6218(uint32 actor_address);
uint32 sub_800C6438(uint32 actor_address);
uint32 sub_800C6BC8(uint32 actor_address, uint32 incoming_result);
void sub_800D108C(uint32 value);
uint32 sub_800D3BC0(void);
uint32 sub_800D5248(uint32 actor_address);
uint32 sub_800D5364(uint32 actor_address);
uint32 sub_800D4D40(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800D4ECC(uint32 argument, uint32 context);
static uint32 sub_800D64B8(uint32 actor_address, uint32 controller, uint32 output_address);
uint32 sub_800D65C0(uint32 argument, uint32 context);
uint32 sub_800D9A44(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800DA630(uint32 argument, uint32 context);
uint32 sub_800DB160(uint32 argument, uint32 context);
uint32 sub_800DD618(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800DD734(uint32 argument, uint32 context);
uint32 sub_800DF70C(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800DFD98(uint32 argument, uint32 context);
uint32 sub_800E2384(uint32 actor_address, uint32 unused_argument, uint32 unused_context);
uint32 sub_800E24A8(uint32 argument, uint32 context);
uint32 sub_800E0484(uint32 option);
uint32 sub_800E04A8(uint32 option, uint32 default_value);
uint32 sub_800E04F0(uint32 option);
uint32 sub_800E0514(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800E0594(uint32 option, uint32 vector_address);
uint32 sub_800E0674(void);
uint32 sub_800E0974(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
uint32 sub_800E05C4(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800E06B4(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800E19C0(uint32 actor_address);
sint32 sub_800E1C4C(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800E1D78(uint32 flags, uint32 duration);
uint32 sub_800E1E18(uint32 message_id);
uint32 sub_800E2DBC(uint32 time_value, uint32 enable_value);
uint32 sub_800E2E68(uint32 message_id);
sint32 sub_800E2AF0(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800E2720(uint32 actor_address);
uint32 sub_800C6040(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800D6720(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800DAC64(uint32 unused_parameter, uint32 vector_address);
sint32 sub_800DACBC(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800DAC2C(uint32 actor_address, uint32 incoming_result);
uint32 sub_800DA760(uint32 actor_address);

uint32 sub_800E1EC4(uint32 record_address, uint32 x, uint32 y, uint32 first_texture, uint32 second_texture);

uint32 sub_800E20A8(uint32 ordering_table, uint32 record_address);

uint32 sub_800E2298(uint32 actor_address);

uint32 sub_800E253C(uint32 actor_address);

uint32 sub_800E25D4(uint32 x, uint32 y, uint32 delay, uint32 duration, uint32 first_texture, uint32 second_texture);

uint32 sub_800E26F8(uint32 x, uint32 y, uint32 delay, uint32 duration, uint32 texture);

uint32 sub_800DD2AC(uint32 vertices_address, uint32 count, uint32 context);

uint32 sub_800E0CFC(uint32 resource, uint32 model_context, uint32 flags);

uint32 sub_800E0D98(uint32 resource, uint32 model_context);

uint32 sub_800D4534(uint32 actor_address, uint32 color);

uint32 sub_800D45D4(uint32 first_address, uint32 second_address, uint32 color);

uint32 sub_800D32DC(uint32 actor_address);

uint32 sub_800D33AC(uint32 actor_address);

uint32 sub_800D34C0(uint32 packets_address, uint32 position_address, uint32 unused_texture_name_address, uint32 y_offset);

uint32 sub_800D1214(uint32 vector_address, uint32 flags);

uint32 sub_800D12DC(void);

uint32 sub_800D1270(void);

uint32 sub_800D133C(void);

uint32 sub_800D1034(uint32 value);

uint32 sub_800D10AC(void);

uint32 sub_800CB7AC(uint32 actor_address, uint32 mode);

uint32 sub_800CE2C0(uint32 actor_address);

uint32 sub_800CC690(uint32 packets_address, uint32 mode);

uint32 sub_800CE358(uint32 actor_address);

uint32 sub_800CE544(uint32 actor_address);

uint32 sub_800CE5B8(uint32 actor_address);

uint32 sub_800CDCF4(uint32 actor_address);

uint32 sub_800CE3CC(uint32 actor_address);

uint32 sub_800CE6FC(uint32 actor_address);

uint32 sub_800CEA28(uint32 actor_address);

uint32 sub_800CE78C(uint32 actor_address);

uint32 sub_800CE918(uint32 actor_address);

uint32 sub_800CE7E4(uint32 actor_address);

uint32 sub_800CE840(uint32 actor_address);

uint32 sub_800CECC0(uint32 actor_address);

uint32 sub_800CEF50(uint32 actor_address);

uint32 sub_800CEFC8(uint32 actor_address);

uint32 sub_800D1634(uint32 *output);

uint32 sub_800D1688(uint32 *output);

uint32 sub_800D16E4(uint32 *output);

sint32 sub_800D15F4(sint32 divisor);

uint32 sub_800D8D98(uint32 actor_address, uint32 row, uint32 phase, uint32 slot);

uint32 sub_800D9958(uint32 actor_address, uint32 row, uint32 phase, uint32 direction);

uint32 sub_800D92A0(uint32 actor_address);

uint32 sub_800CF02C(uint32 actor_address);

uint32 sub_800E0358(uint32 object_address, uint32 resource, uint32 flags);

uint32 sub_800E0DB8(uint32 resource, uint32 model_context);

uint32 sub_800D5154(uint32 packet_address, uint8 color);

sint32 sub_800D53F8(uint32 actor_address, uint32 context);

uint32 sub_800D54E4(uint32 argument, uint32 context);

uint32 sub_800D5570(uint32 actor_address);

uint32 sub_800D56A4(uint32 actor_address);

uint32 sub_800D5768(uint32 actor_address);

uint32 sub_800D57C0(uint32 actor_address);

uint32 sub_800D5808(uint32 actor_address, XportMemoryRef position_ref, XportMemoryRef rotation_ref, sint32 mode, uint32 context);

static uint32 sub_800CEAD0(uint32 actor_address);
static uint32 sub_800CED5C(uint32 actor_address);
static uint32 sub_800CEE2C(uint32 actor_address);
static uint32 sub_800CEEC0(uint32 actor_address);

static uint32 sub_800D1110_d00a(void);

void sub_800D101C(uint32 index, uint32 value);

static uint32 sub_800C6C8C(uint32 unused_argument, uint32 output_address);
uint32 sub_800C6CE8(uint32 unused_argument, uint32 output_address);

uint32 sub_800C6D44(uint32 unused_argument, uint32 output_address);

static uint32 sub_800C6BE8(uint32 actor_address);

uint32 sub_800C6098(uint32 actor_address, uint32 argument, uint32 vector_count);
uint32 sub_800C617C(uint32 unused_argument, uint32 argument);

static uint32 sub_800D2288(uint32 actor_address, uint32 record_address);
static uint32 sub_800D30B0(uint32 first_argument, uint32 second_argument);
uint32 sub_800C6EEC(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800C73AC(uint32 first_argument, uint32 second_argument);
uint32 sub_800CCCC0(uint32 actor_address, uint32 record_address);
uint32 sub_800D2BE0(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800DD950(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800DDA50(uint32 first_argument, uint32 second_argument);
uint32 sub_800DE1E4(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800DE334(uint32 first_argument, uint32 second_argument);

uint32 sub_800D366C(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue);

static uint32 sub_800CBBE8(uint32 actor_address, uint32 selector);
static uint32 sub_800CF1E8(uint32 actor_address);
uint32 sub_800CBC34(uint32 actor_address, uint32 callback);
uint32 sub_800CDC24(uint32 actor_address);
uint32 sub_800CDCB4(uint32 actor_address);
uint32 sub_800CF27C(uint32 actor_address);
uint32 sub_800CF2EC(uint32 actor_address);
uint32 sub_800D6354(uint32 actor_address);

static uint32 sub_800D3D40(uint32 container_address, uint32 point_address, uint32 identifier);
uint32 sub_800D3E24(uint32 container_address, uint32 point_address);

uint32 sub_800CBCF4(uint32 actor_address);
uint32 sub_800CC1FC(uint32 actor_address);
uint32 sub_800D28D0(void);
uint32 sub_800D2B18(void);

uint32 sub_800D85D0(uint32 first_packet, uint32 second_packet, uint32 count, uint32 texture_address, uint32 mode);

uint32 sub_800D3F50(uint32 actor_address, uint32 first_argument, uint32 second_argument);

uint32 sub_800D39C4(uint32 pose_address, uint32 selector, sint32 identifier, sint32 index, uint32 resource_address);
uint32 sub_800D4018(uint32 actor_address);
uint32 sub_800D40A8(void);
uint32 sub_800D4140(uint32 actor_address);


uint32 sub_800C7BAC(sint32 first_angle, sint32 second_angle);

uint32 sub_800D376C(uint32 actor_address, uint32 pose_address, uint32 selector, uint32 identifier);

static uint32 sub_800D35DC(uint32 actor_address);

static uint32 sub_800D5F3C(uint32 actor_address);
uint32 sub_800D5C54(uint32 actor_address);
uint32 sub_800D5E84(uint32 actor_address);

static uint32 sub_800D0F1C_d00a(uint32 actor_address);
uint32 sub_800CA6A8(uint32 actor_address);
uint32 sub_800CBC6C(uint32 actor_address);
uint32 sub_800CC1A4(uint32 actor_address);
uint32 sub_800CC2FC(uint32 actor_address);
uint32 sub_800CC51C(uint32 actor_address);

uint32 sub_800DBACC(uint32 packets_address, uint32 actor_address, uint32 enabled, uint32 side, uint32 mode, uint32 count);
uint32 sub_800DC220(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument);

uint32 sub_800DC33C(uint32 first_argument, uint32 second_argument, uint32 third_argument);

uint32 sub_800DC3EC(uint32 saved_argument);

static uint32 sub_800D8964(uint32 first_argument, uint32 second_argument, uint32 third_argument, uint32 fourth_argument);
uint32 sub_800D88F8(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument, uint32 fourth_argument);

static uint32 sub_800D3F18(uint32 container_address, uint32 point_address);

uint32 sub_800D6004(uint32 actor_address, uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue);

uint32 sub_800D6248(uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue, uint32 unused_argument);

uint32 sub_800D4880(uint32 actor_address, uint32 parent_address, sint32 joint_index);

uint32 sub_800C7430(uint32 actor_address);

uint32 sub_800D48F4(uint32 reference_value, uint32 parent_address, sint32 joint_index, uint32 mode, uint32 unused_argument, uint32 source_address, uint32 configuration);

static void sub_800D1CAC(uint32 target_value, uint32 record_address);

static uint32 sub_800CD8CC_d00a(uint32 actor_address);
uint32 sub_800D0304(uint32 actor_address);
uint32 sub_800D041C(uint32 actor_address);
uint32 sub_800D061C(uint32 actor_address);
uint32 sub_800D0740(uint32 actor_address);
uint32 sub_800D0CF4(uint32 actor_address);

static uint32 sub_800D14A0_d00a(void);
uint32 sub_800D174C(uint32 selected_sound);
uint32 sub_800D1A10(uint32 actor_address);
uint32 sub_800D1AF8(uint32 record_address);

static uint32 sub_800DB92C_d00a(void);
uint32 sub_800DC084(uint32 actor_address);

uint32 sub_800E39D4(uint32 packet_address);

static uint32 sub_800D2848_d00a(uint32 actor_address);
uint32 sub_800CBA3C(uint32 actor_address);
uint32 sub_800D180C(void);
uint32 sub_800E0E38(uint32 object_address, uint32 record_address);

uint32 sub_800C7518(void);
uint32 sub_800C76EC(uint32 actor_address);
uint32 sub_800C77A8(uint32 actor_address);
uint32 sub_800CD654(uint32 actor_address);
uint32 sub_800CDAD0(uint32 actor_address);
uint32 sub_800D3A8C(uint32 index, uint32 output_address);

static uint32 sub_800CF0B0(uint32 actor_address);
uint32 sub_800CCF54(void);
uint32 sub_800CD228(uint32 actor_address);
uint32 sub_800CE22C(uint32 actor_address);
uint32 sub_800CF14C(uint32 actor_address);
uint32 sub_800CF5C4(uint32 actor_address);

static uint32 sub_800CC0FC(uint32 actor_address);
static uint32 sub_800D3BD0_d00a(uint32 container_address, uint32 point_address, sint32 first_value, sint32 second_value, sint32 third_value);
uint32 sub_800CC58C(uint32 actor_address);

uint32 sub_800CBD78(void);
uint32 sub_800CBF38(uint32 actor_address);
uint32 sub_800CD9A8(uint32 actor_address);
uint32 sub_800CF698(uint32 actor_address);
uint32 sub_800D08C4(uint32 actor_address);

void sub_800E0F14(uint32 packet_address, sint32 packet_count);
void sub_800E3994(uint32 packet_address);

static uint32 sub_800C8EFC(uint32 actor_address, sint32 state);
static uint32 sub_800C9ACC(uint32 actor_address, sint32 state);

uint32 sub_800E172C(uint32 actor_address, uint32 owner_value, uint32 source_value, uint32 side_length, uint32 mode);

uint32 sub_800E17F8(uint32 owner_value, uint32 source_value, uint32 side_length, uint32 mode);

uint32 sub_800DAF18(uint32 actor_address, uint32 first_word, uint32 second_word, uint32 third_word, uint32 fourth_word, uint32 fifth_word, uint32 sixth_word);
uint32 sub_800DB1F4(uint32 first_word, uint32 second_word, uint32 third_word, uint32 fourth_word, uint32 fifth_word, uint32 sixth_word);

uint32 sub_800C9754(uint32 actor_address, sint32 state);

uint32 sub_800C6DA0(uint32 actor_address);

static uint32 sub_800CD78C(uint32 actor_address);
uint32 sub_800CD480(uint32 actor_address);
uint32 sub_800CDB0C(uint32 actor_address);

static uint32 sub_800CF538(uint32 actor_address);
uint32 sub_800C85FC(uint32 actor_address, sint32 state);
uint32 sub_800CCF54_d00a(uint32 actor_address);
uint32 sub_800CD6EC(uint32 actor_address);

uint32 sub_800CA8FC(uint32 actor_address, sint32 state);
uint32 sub_800D0AA8(uint32 actor_address);

uint32 sub_800C7C00(uint32 actor_address);
uint32 sub_800C8960(uint32 actor_address, sint32 state);

static uint32 sub_800C851C(uint32 actor_address, sint32 state);
static uint32 sub_800CD830(uint32 actor_address);
uint32 sub_800C6E7C(uint32 actor_address);

static uint32 sub_800C8AF0(uint32 actor_address, sint32 state);
uint32 sub_800CCFDC(uint32 actor_address);

static uint32 sub_800C64E8(uint32 actor_address);
static uint32 sub_800CDF10_d00a(uint32 actor_address);


#endif
