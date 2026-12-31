#ifndef S14E_H
#define S14E_H

#include "../common.h"

uint32 sub_800D8860(uint32 option);
uint32 sub_800D8884(uint32 option, uint32 default_value);
uint32 sub_800D88CC(uint32 option);
uint32 sub_800D88F0(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800D8970(uint32 option, uint32 vector_address);
uint32 sub_800D89A0(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800D8A50(void);
uint32 sub_800D8A90(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800D8D50(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800DDE58(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800DDBCC(uint32 actor_address);
uint32 sub_800DDF84(uint32 flags, uint32 duration);
uint32 sub_800DE024(uint32 message_id);
sint32 sub_800DE4A0(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800DE76C(uint32 time_value, uint32 enable_value);
uint32 sub_800DE818(uint32 message_id);
uint32 sub_800DE0D0(uint32 actor_address);
uint32 sub_800D5C94(uint32 unused_parameter, uint32 vector_address);

uint32 sub_800D0C28(uint32 value, uint32 incoming_result);

uint32 sub_800C9158(uint32 actor_address, uint32 controller, uint32 output_address);

uint32 sub_800C9260(uint32 argument, uint32 context);

uint32 sub_800DE944(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DEA54(uint32 argument, uint32 context);

uint32 sub_800DEF3C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DEFB0(uint32 argument, uint32 context);

uint32 sub_800DEDAC(uint32 actor_address);

uint32 sub_800DEC94(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DED18(uint32 argument, uint32 context);

uint32 sub_80034898(uint32 vector_address, sint32 effect, uint32 mode);

uint32 sub_80034AA0(uint32 vector_address, sint32 effect, sint32 range);

uint32 sub_800DEAE8(uint32 actor_address);

uint32 sub_800D9AF8(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DA184(uint32 argument, uint32 context);

uint32 sub_800DB1C0(uint32 resource, uint32 model_context, uint32 flags);

uint32 sub_800DB25C(uint32 resource, uint32 model_context);

uint32 sub_800DB498(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DB574(uint32 argument, uint32 context);

uint32 sub_800DB608(uint32 start, uint32 extent);

uint32 sub_800C7C4C(uint32 actor_address);

uint32 sub_800D0BA4(uint32 actor_address);

uint32 sub_800D0C00(uint32 index);

uint32 sub_800C88A0(uint32 actor_address);

uint32 sub_800C8918(uint32 actor_address);

uint32 sub_800CF0DC(uint32 actor_address, uint32 color);

uint32 sub_800CF17C(uint32 first_address, uint32 second_address, uint32 color);

uint32 sub_800D08E0(uint32 actor_address);

uint32 sub_800D09B0(uint32 actor_address);

uint32 sub_800D0AC4(uint32 packets_address, uint32 position_address, uint32 unused_texture_name_address, uint32 y_offset);

uint32 sub_800D1244(uint32 *output);

sint32 sub_800D0F5C(sint32 divisor);

uint32 sub_800D0F9C(uint32 *output);

uint32 sub_800D0FF4(uint32 *output);

uint32 sub_800D104C(uint32 *output);

static uint32 sub_800D10A4(uint32 *output);

uint32 sub_800D10FC(uint32 *output);

uint32 sub_800D11EC(uint32 *output);

uint32 sub_800D1154(uint32 *output);

uint32 sub_800D3FD8(uint32 actor_address);

uint32 sub_800D40C4(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D3AF8(uint32 actor_address);

uint32 sub_800D42F8(uint32 argument, uint32 context);

uint32 sub_800DA744(uint32 object_address, uint32 resource, uint32 flags);

uint32 sub_800DB27C(uint32 resource, uint32 model_context);

uint32 sub_800C6DE8(uint32 actor_address);

uint32 sub_800C6F1C(uint32 actor_address);

uint32 sub_800C6FE0(uint32 actor_address);

static uint32 sub_800C7038(uint32 actor_address);

uint32 sub_800C7080(uint32 actor_address, XportMemoryRef position_ref, XportMemoryRef rotation_ref, sint32 mode, uint32 context);

sint32 sub_800C7C8C(void);

uint32 sub_800C7D0C(uint32 actor_address);

uint32 sub_800C7EC8(uint32 actor_address);

uint32 sub_800C8140(void);

static uint32 sub_800DF138(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800DF19C(uint32 argument, uint32 context);



uint32 sub_800D01F4(uint32 actor_address);

static uint32 sub_800CF6AC(uint32 actor_address);

uint32 sub_800C89DC(uint32 unused_argument, uint32 output_address);
uint32 sub_800D0E08(uint32 unused_argument, uint32 output_address);

uint32 sub_800C8A38(uint32 unused_argument, uint32 output_address);

static uint32 sub_800C8F70(uint32 first_argument, uint32 second_argument);
static uint32 sub_800D816C_s14e(uint32 argument);
static uint32 sub_800DAC2C_s14e(uint32 actor_address, uint32 unused_first, uint32 unused_second);
uint32 sub_800C8B70(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800D1E3C(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800D2024(uint32 first_argument, uint32 second_argument);
uint32 sub_800D7FB4(uint32 actor_address, uint32 argument);
uint32 sub_800DACF4(uint32 first_argument, uint32 second_argument);

uint32 sub_800CE214(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue);

static uint32 sub_800C8FF4(uint32 actor_address);
uint32 sub_800CD288(uint32 actor_address, uint32 selector);
uint32 sub_800CD2D4(uint32 actor_address, uint32 callback);

static uint32 sub_800CE9CC(uint32 container_address, uint32 point_address);
uint32 sub_800CE8E8(uint32 container_address, uint32 point_address, uint32 identifier);

uint32 sub_800D21B8(uint32 actor_address);

uint32 sub_800D0C48(void);

uint32 sub_800DE8C4(uint32 actor_address);

uint32 sub_800C6730(uint32 actor_address, uint32 second_argument, uint32 first_argument, uint32 columns, uint32 rows);
uint32 sub_800C6970(uint32 first_argument, uint32 second_argument);

uint32 sub_800C6B8C(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800C6BF8(uint32 first_argument, uint32 second_argument);

static uint32 sub_800C628C(uint32 actor_address, uint32 identifier);

static uint32 sub_800C6310(uint32 actor_address, uint32 identifier);

uint32 sub_800C634C(uint32 actor_address);
uint32 sub_800C641C(uint32 actor_address);
uint32 sub_800C65B0(uint32 actor_address);

static uint32 sub_800D0D24(uint32 group, uint32 identifier);
static uint32 sub_800DB750(uint32 value);
uint32 sub_800C8938(uint32 actor_address);
uint32 sub_800D19AC(void);

uint32 sub_800CF608(uint32 actor_address);
uint32 sub_800DD5B8(uint32 indices_address, uint32 output_address, uint32 count, uint32 flags_address);

uint32 sub_800CEAF8(uint32 actor_address, uint32 first_argument, uint32 second_argument);

uint32 sub_800C6034(uint32 actor_address, uint32 identifier);

static uint32 sub_800CE56C_s14e(uint32 pose_address, uint32 selector, sint32 identifier, sint32 index, uint32 resource_address);
static uint32 sub_800CECE8(uint32 actor_address);
uint32 sub_800CEBC0(uint32 actor_address);
uint32 sub_800CEC50(void);


static uint32 sub_800C9804(sint32 first_angle, sint32 second_angle);

static uint32 sub_800CE314_s14e(uint32 actor_address, uint32 pose_address, uint32 selector, uint32 identifier);

uint32 sub_800CE184(uint32 actor_address);

uint32 sub_800C99F8(uint32 actor_address);

static uint32 sub_800C76FC_s14e(uint32 actor_address);
uint32 sub_800C74CC(uint32 actor_address);
uint32 sub_800C77B4(uint32 actor_address);

uint32 sub_800CC044(uint32 actor_address);
uint32 sub_800CD30C(uint32 actor_address);
uint32 sub_800CD7D8(uint32 actor_address);
uint32 sub_800CD830(uint32 actor_address);
uint32 sub_800CD914(uint32 actor_address);
uint32 sub_800CDAF0(uint32 actor_address);
uint32 sub_800D06F0(uint32 actor_address);

uint32 sub_800D5054(uint32 packets_address, uint32 actor_address, uint32 enabled, uint32 side, uint32 mode, uint32 count);
uint32 sub_800D57A8(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument);

uint32 sub_800D58C4(uint32 first_argument, uint32 second_argument, uint32 third_argument);

uint32 sub_800D5974(uint32 saved_argument);

static uint32 sub_800CEAC0(uint32 container_address, uint32 point_address);

uint32 sub_800C787C(uint32 actor_address, uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue);

uint32 sub_800C7AC0(uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue, uint32 unused_argument);

static uint32 sub_800CF428(uint32 actor_address, uint32 parent_address, sint32 joint_index);

uint32 sub_800C92F4(uint32 actor_address);

uint32 sub_800CF49C(uint32 reference_value, uint32 parent_address, sint32 joint_index, uint32 mode, uint32 unused_argument, uint32 source_address, uint32 configuration);

static uint32 sub_800DAEA0(uint32 actor_address);
uint32 sub_800DA82C(uint32 actor_address, uint32 packet_address);

uint32 sub_800DAD94(uint32 source_address, uint32 value, uint32 mode);


uint32 sub_800D4EB4(void);
uint32 sub_800D560C(uint32 actor_address);

uint32 sub_800DF714(uint32 packet_address);

uint32 sub_800CD108(uint32 actor_address);
uint32 sub_800DB2FC(uint32 object_address, uint32 record_address);

static uint32 sub_800C96C8_s14e(uint32 actor_address);
uint32 sub_800CA830(uint32 actor_address, sint32 state);

uint32 sub_800C8A94(uint32 actor_address);

#endif
