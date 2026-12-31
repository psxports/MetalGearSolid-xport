#ifndef S06A_H
#define S06A_H

#include "../common.h"

uint32 sub_800DFDB4(uint32 option);
uint32 sub_800DFDD8(uint32 option, uint32 default_value);
uint32 sub_800DFE20(uint32 option);
uint32 sub_800DFE44(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800DFEC4(uint32 option, uint32 vector_address);
uint32 sub_800D5F8C(void);
uint32 sub_800DFEF4(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800DFFA4(void);
uint32 sub_800DFFE4(uint32 destination_address, XportMemoryRef matrix, XportMemoryRef first_input, XportMemoryRef second_input);
uint32 sub_800E02A4(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800E2A6C(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800E27E0(uint32 actor_address);
uint32 sub_800E2B98(uint32 flags, uint32 duration);
uint32 sub_800E2C38(uint32 message_id);
sint32 sub_800E33E0(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800E36AC(uint32 time_value, uint32 enable_value);
uint32 sub_800E3758(uint32 message_id);
uint32 sub_800E3010(uint32 actor_address);
uint32 sub_800C82B0(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800D6E58(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800DD7A0(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800DF47C(uint32 unused_parameter, uint32 vector_address);

uint32 sub_800D3458(uint32 value, uint32 incoming_result);

uint32 sub_800DB630(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DB910(uint32 argument, uint32 context);

uint32 sub_800DA7BC(uint32 actor_address, uint32 controller, uint32 output_address);

uint32 sub_800DA8C4(uint32 argument, uint32 context);

uint32 sub_800E3D94(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E3EA4(uint32 argument, uint32 context);

uint32 sub_800D97E4(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D9970(uint32 argument, uint32 context);

uint32 sub_800E44AC(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E4520(uint32 argument, uint32 context);

uint32 sub_800E431C(uint32 actor_address);

uint32 sub_800E2E7C(uint32 actor_address);

uint32 sub_800E2F7C(uint32 unused_argument, uint32 unused_context);

uint32 sub_800DF31C(uint32 argument, uint32 context);

uint32 sub_800DE730(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E4868(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E4938(uint32 argument, uint32 context);

uint32 sub_800E46B8(uint32 actor_address);

uint32 sub_800E47B4(uint32 actor_address);

uint32 sub_800E473C(uint32 actor_address);

uint32 sub_800E1E0C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E215C(uint32 argument, uint32 context);

uint32 sub_800E1D64(uint32 actor_address, uint32 incoming_result);

uint32 sub_800E2560(uint32 object_address, uint32 resource, uint32 flags);

uint32 sub_800E2664(uint32 resource, uint32 model_context);

uint32 sub_800E1DAC(uint32 actor_address);

uint32 sub_800E244C(uint32 actor_address);

uint32 sub_800E1A6C(uint32 actor_address);

uint32 sub_800E25C8(uint32 resource, uint32 model_context, uint32 flags);

uint32 sub_800DA0F0(uint32 actor_address);

uint32 sub_800C8E38(uint32 actor_address, uint32 incoming_result);

uint32 sub_800C8488(uint32 actor_address);

uint32 sub_800C86A8(uint32 actor_address);

uint32 sub_800D6900(uint32 actor_address, uint32 color);

uint32 sub_800D69A0(uint32 first_address, uint32 second_address, uint32 color);

uint32 sub_800D5778(uint32 actor_address);

uint32 sub_800D35E0(uint32 vector_address, uint32 flags);

uint32 sub_800D36A8(void);

uint32 sub_800D363C(void);

uint32 sub_800D3400(uint32 value);

uint32 sub_800D3478(void);

static uint32 sub_800D3708(void);

static uint32 sub_800D56A8(uint32 actor_address);

uint32 sub_800D588C(uint32 packets_address, uint32 position_address, uint32 unused_texture_name_address, uint32 y_offset);

uint32 sub_800D34DC(void);

uint32 sub_800CDA1C(uint32 actor_address, uint32 mode);

uint32 sub_800D068C(uint32 actor_address);

uint32 sub_800CEA5C(uint32 packets_address, uint32 mode);

uint32 sub_800D0724(uint32 actor_address);

uint32 sub_800D0984(uint32 actor_address);

uint32 sub_800D00C0(uint32 actor_address);

uint32 sub_800D0798(uint32 actor_address);

uint32 sub_800D0AC8(uint32 actor_address);

uint32 sub_800D0DF4(uint32 actor_address);

uint32 sub_800D0B58(uint32 actor_address);

uint32 sub_800D0CE4(uint32 actor_address);

uint32 sub_800D0BB0(uint32 actor_address);

uint32 sub_800D0C0C(uint32 actor_address);

uint32 sub_800D11F8(uint32 actor_address);

uint32 sub_800D128C(uint32 actor_address);

uint32 sub_800D1394(uint32 actor_address);

static uint32 sub_800D3A00(uint32 *output);

uint32 sub_800D3A54(uint32 *output);

uint32 sub_800D3AB0(uint32 *output);

sint32 sub_800D39C0(sint32 divisor);

uint32 sub_800DDA84(uint32 actor_address, uint32 row, uint32 phase, uint32 slot);

uint32 sub_800DE644(uint32 actor_address, uint32 row, uint32 phase, uint32 direction);

uint32 sub_800DDF8C(uint32 actor_address);

uint32 sub_800D8658(uint32 actor_address);

uint32 sub_800D855C(uint32 actor_address);

uint32 sub_800D8744(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D8954(uint32 argument, uint32 context);

uint32 sub_800D82F0(uint32 actor_address);

uint32 sub_800D13F8(uint32 actor_address);

uint32 sub_800E2684(uint32 resource, uint32 model_context);

static uint32 sub_800D9A04(uint32 actor_address);

static uint32 sub_800D9B38(uint32 actor_address);

uint32 sub_800D9BFC(uint32 actor_address);

uint32 sub_800D9C54(uint32 actor_address);

uint32 sub_800D9C9C(uint32 actor_address, XportMemoryRef position_ref, XportMemoryRef rotation_ref, sint32 mode, uint32 context);

sint32 sub_800DA130(void);

static uint32 sub_800DA1B0(uint32 actor_address);

uint32 sub_800DA36C(uint32 actor_address);

uint32 sub_800DA5E4(void);

uint32 sub_800DD5C4(uint32 actor_address);

static uint32 sub_800DD664(uint32 actor_address);

uint32 sub_800DC9CC(uint32 actor_address);

static uint32 sub_800DCB64(uint32 actor_address);

uint32 sub_800DD614(uint32 actor_address);

uint32 sub_800DD3F8(uint32 actor_address);

uint32 sub_800DD2DC(uint32 actor_address);

uint32 sub_800DCFF4(uint32 actor_address);

uint32 sub_800DD330(uint32 actor_address);

uint32 sub_800DD1B4(uint32 actor_address);

uint32 sub_800DCD04(uint32 actor_address);

uint32 sub_800DCF88(uint32 actor_address);

uint32 sub_800DCEC4(uint32 actor_address, uint32 voice_command);

static uint32 sub_800D0E9C(uint32 actor_address);
static uint32 sub_800D1128(uint32 actor_address);

static uint32 sub_800D0910_s06a(uint32 actor_address);
static uint32 sub_800D108C(uint32 actor_address);
static uint32 sub_800D131C_s06a(uint32 actor_address);

uint32 sub_800DCAF4(uint32 actor_address);
void sub_800D33E8(uint32 index, uint32 value);

uint32 sub_800C8EFC(uint32 unused_argument, uint32 output_address);
uint32 sub_800C8F58(uint32 unused_argument, uint32 output_address);
uint32 sub_800DAB14(uint32 unused_argument, uint32 output_address);
uint32 sub_800DAB70(uint32 unused_argument, uint32 output_address);

uint32 sub_800C8FB4(uint32 unused_argument, uint32 output_address);
uint32 sub_800DABCC(uint32 unused_argument, uint32 output_address);

uint32 sub_800C8E58(uint32 actor_address);

static uint32 sub_800C83EC(uint32 unused_argument, uint32 argument);
uint32 sub_800C8308(uint32 actor_address, uint32 argument, uint32 vector_count);
uint32 sub_800DF4D4(uint32 actor_address, uint32 argument, uint32 vector_count);
uint32 sub_800DF60C(uint32 unused_argument, uint32 argument);

static uint32 sub_800D4FAC_s06a(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800C915C(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800C961C(uint32 first_argument, uint32 second_argument);
uint32 sub_800CF08C(uint32 actor_address, uint32 record_address);
uint32 sub_800D4654(uint32 actor_address, uint32 record_address);
uint32 sub_800D547C(uint32 first_argument, uint32 second_argument);
uint32 sub_800DFB34(uint32 actor_address, uint32 argument);
uint32 sub_800DFCEC(uint32 argument);
uint32 sub_800E0A2C(uint32 actor_address, uint32 unused_first, uint32 unused_second);
uint32 sub_800E0AF4(uint32 first_argument, uint32 second_argument);
uint32 sub_800E3BA4(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800E3C74(uint32 first_argument, uint32 second_argument);
uint32 sub_800E4200(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800E427C(uint32 first_argument, uint32 second_argument);

static uint32 sub_800D5A38(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue);
uint32 sub_800DBAAC(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue);

static uint32 sub_800D16B8(uint32 actor_address);
static uint32 sub_800DC6A4(uint32 flags);
uint32 sub_800CDE58(uint32 actor_address, uint32 selector);
uint32 sub_800CDEA4(uint32 actor_address, uint32 callback);
uint32 sub_800CFFF0(uint32 actor_address);
uint32 sub_800D0080(uint32 actor_address);
uint32 sub_800D15B4(uint32 actor_address);
uint32 sub_800D1648(uint32 actor_address);
uint32 sub_800DA658(uint32 actor_address);

uint32 sub_800D610C(uint32 container_address, uint32 point_address, uint32 identifier);
uint32 sub_800D61F0(uint32 container_address, uint32 point_address);

uint32 sub_800CDF64(uint32 actor_address);
uint32 sub_800CE46C(uint32 actor_address);
uint32 sub_800D4C9C(void);
uint32 sub_800D4EE4(void);

uint32 sub_800DAA70(uint32 actor_address);
uint32 sub_800DBEF4(uint32 actor_address, uint32 identifier);
uint32 sub_800DC308(uint32 actor_address);

uint32 sub_800C62E0(uint32 actor_address);

uint32 sub_800C6514(void);

static uint32 sub_800CCC50(uint32 actor_address, uint32 frame);
uint32 sub_800CCD00(uint32 actor_address, uint32 frame);
uint32 sub_800CCE7C(uint32 actor_address, uint32 frame);
uint32 sub_800CD018(uint32 actor_address, uint32 frame);

static uint32 sub_800E3D14_s06a(uint32 actor_address);

uint32 sub_800C7E68(uint32 actor_address, uint32 second_argument, uint32 first_argument, uint32 columns, uint32 rows);
uint32 sub_800C80A8(uint32 first_argument, uint32 second_argument);

uint32 sub_800C79C4(uint32 actor_address, uint32 identifier);

static uint32 sub_800C7A48(uint32 actor_address, uint32 identifier);

uint32 sub_800C7A84(uint32 actor_address);
uint32 sub_800C7B54(uint32 actor_address);
uint32 sub_800C7CE8(uint32 actor_address);

uint32 sub_800D631C(uint32 actor_address, uint32 first_argument, uint32 second_argument);

uint32 sub_800C776C(uint32 actor_address, uint32 identifier);

uint32 sub_800D5D90(uint32 pose_address, uint32 selector, sint32 identifier, sint32 index, uint32 resource_address);
uint32 sub_800D63E4(uint32 actor_address);
uint32 sub_800D6474(void);
uint32 sub_800D650C(uint32 actor_address);


uint32 sub_800C9E1C(sint32 first_angle, sint32 second_angle);

static uint32 sub_800D5B38_s06a(uint32 actor_address, uint32 pose_address, uint32 selector, uint32 identifier);

uint32 sub_800D59A8(uint32 actor_address);

uint32 sub_800CA010(uint32 actor_address);

static uint32 sub_800CE56C_s06a(uint32 actor_address);
static uint32 sub_800CE78C(uint32 actor_address);
static uint32 sub_800D32E8_s06a(uint32 actor_address);
uint32 sub_800CC918(uint32 actor_address);
uint32 sub_800CDEDC(uint32 actor_address);
uint32 sub_800CE414(uint32 actor_address);

uint32 sub_800D62E4(uint32 container_address, uint32 point_address);

static uint32 sub_800D6C4C(uint32 actor_address, uint32 parent_address, sint32 joint_index);

uint32 sub_800C96A0(uint32 actor_address);

static uint32 sub_800D6CC0(uint32 reference_value, uint32 parent_address, sint32 joint_index, uint32 mode, uint32 unused_argument, uint32 source_address, uint32 configuration);

uint32 sub_800D4078(uint32 target_value, uint32 record_address);

static uint32 sub_800D29E8_s06a(uint32 actor_address);
static uint32 sub_800D30C0(uint32 actor_address);
uint32 sub_800CFC98(uint32 actor_address);
uint32 sub_800D26D0(uint32 actor_address);
uint32 sub_800D27E8(uint32 actor_address);
uint32 sub_800D2B0C(uint32 actor_address);
uint32 sub_800E062C(uint32 actor_address, uint32 packet_address);
uint32 sub_800E0CA0(uint32 actor_address);

uint32 sub_800E0B94(uint32 source_address, uint32 value, uint32 mode);


static uint32 sub_800D3B18_s06a(uint32 selected_sound);
static uint32 sub_800D3DDC(uint32 actor_address);
static uint32 sub_800D3EC4(uint32 record_address);
uint32 sub_800D386C(void);

static uint32 sub_800D3BD8(void);
static uint32 sub_800D4C14(uint32 actor_address);
uint32 sub_800CDCAC(uint32 actor_address);
uint32 sub_800E2704(uint32 object_address, uint32 record_address);

static uint32 sub_800C995C_s06a(uint32 actor_address);
static uint32 sub_800C9A18(uint32 actor_address);
uint32 sub_800C9788(void);
uint32 sub_800CFA20(uint32 actor_address);
uint32 sub_800CFE9C(uint32 actor_address);
uint32 sub_800D5E58(uint32 index, uint32 output_address);

static uint32 sub_800CF320_s06a(void);
static uint32 sub_800D147C(uint32 actor_address);
static uint32 sub_800D1518(uint32 actor_address);
static uint32 sub_800D1990(uint32 actor_address);
uint32 sub_800CF5F4(uint32 actor_address);
uint32 sub_800D05F8(uint32 actor_address);

uint32 sub_800CE36C(uint32 actor_address);
uint32 sub_800CE7FC(uint32 actor_address);
uint32 sub_800D5F9C(uint32 container_address, uint32 point_address, sint32 first_value, sint32 second_value, sint32 third_value);

static uint32 sub_800D2C90(uint32 actor_address);
uint32 sub_800CDFE8(void);
uint32 sub_800CE1A8(uint32 actor_address);
uint32 sub_800CFD74(uint32 actor_address);
uint32 sub_800D1A64(uint32 actor_address);

void sub_800E0FC0(uint32 packet_address, sint32 packet_count);
void sub_800E49CC(uint32 packet_address);

uint32 sub_800CB16C(uint32 actor_address, sint32 state);
uint32 sub_800CBD3C(uint32 actor_address, sint32 state);

uint32 sub_800E17D8(uint32 actor_address, uint32 owner_value, uint32 source_value, uint32 side_length, uint32 mode);

uint32 sub_800E18A4(uint32 owner_value, uint32 source_value, uint32 side_length, uint32 mode);

uint32 sub_800CB9C4(uint32 actor_address, sint32 state);

static uint32 sub_800C9010(uint32 actor_address);

static uint32 sub_800CFB58(uint32 actor_address);
uint32 sub_800CF84C(uint32 actor_address);
uint32 sub_800CFED8(uint32 actor_address);

static uint32 sub_800CA86C_s06a(uint32 actor_address, sint32 state);
uint32 sub_800CFAB8(uint32 actor_address);

static uint32 sub_800D2E74(uint32 actor_address);
uint32 sub_800CCB6C(uint32 actor_address, sint32 state);
uint32 sub_800D1904(uint32 actor_address);

uint32 sub_800C9E70(uint32 actor_address);
uint32 sub_800CABD0(uint32 actor_address, sint32 state);

uint32 sub_800C90EC(uint32 actor_address);
uint32 sub_800CA78C(uint32 actor_address, sint32 state);
uint32 sub_800CFBFC(uint32 actor_address);

static uint32 sub_800CAD60(uint32 actor_address, sint32 state);
uint32 sub_800CF3A8(uint32 actor_address);

static uint32 sub_800D02DC_s06a(uint32 actor_address);
uint32 sub_800C8758(uint32 actor_address);


#endif
