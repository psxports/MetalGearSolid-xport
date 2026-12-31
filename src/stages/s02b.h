#ifndef S02B_H
#define S02B_H

#include "../common.h"

uint32 sub_800DE28C(uint32 option);
uint32 sub_800DE2B0(uint32 option, uint32 default_value);
uint32 sub_800DE2F8(uint32 option);
uint32 sub_800DE31C(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800DE39C(uint32 option, uint32 vector_address);
uint32 sub_800D634C(void);
uint32 sub_800DE3CC(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800DE4BC(uint32 destination_address, XportMemoryRef matrix, XportMemoryRef first_input, XportMemoryRef second_input);
uint32 sub_800DE77C(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800E3118(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800E2E8C(uint32 actor_address);
uint32 sub_800E3244(uint32 flags, uint32 duration);
uint32 sub_800E32E4(uint32 message_id);
sint32 sub_800E3760(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800E3A2C(uint32 time_value, uint32 enable_value);
uint32 sub_800E3AD8(uint32 message_id);
uint32 sub_800E3390(uint32 actor_address);
uint32 sub_800D7218(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800DB4A0(uint32 unused_parameter, uint32 vector_address);

uint32 sub_800D3818(uint32 value, uint32 incoming_result);

uint32 sub_800DB2F4(uint32 actor_address, uint32 controller, uint32 output_address);

uint32 sub_800DB3FC(uint32 argument, uint32 context);

uint32 sub_800E43CC(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E4630(uint32 argument, uint32 context);

uint32 sub_800D9BA4(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D9D30(uint32 argument, uint32 context);

uint32 sub_800DDAA8(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DDBC4(uint32 argument, uint32 context);

uint32 sub_800DD73C(uint32 vertices_address, uint32 count, uint32 context);

uint32 sub_800DBE08(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DBF18(uint32 argument, uint32 context);

uint32 sub_800DBCEC(uint32 actor_address);



uint32 sub_800E4F14(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E4FE4(uint32 argument, uint32 context);

uint32 sub_800E4D64(uint32 actor_address);

uint32 sub_800E4E60(uint32 actor_address);

uint32 sub_800E4DE8(uint32 actor_address);

uint32 sub_800DCD28(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DCFE0(uint32 argument, uint32 context);

uint32 sub_800DC8BC(uint32 actor_address);

uint32 sub_800DCC7C(uint32 actor_address);

uint32 sub_800E24B8(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E2808(uint32 argument, uint32 context);

uint32 sub_800E2410(uint32 actor_address, uint32 incoming_result);

uint32 sub_800E2C0C(uint32 object_address, uint32 resource, uint32 flags);

uint32 sub_800E2D10(uint32 resource, uint32 model_context);

uint32 sub_800E2458(uint32 actor_address);

uint32 sub_800E2AF8(uint32 actor_address);

uint32 sub_800E2118(uint32 actor_address);

uint32 sub_800E2C74(uint32 resource, uint32 model_context, uint32 flags);

uint32 sub_800DAC28(uint32 actor_address);

uint32 sub_800C91F8(uint32 actor_address, uint32 incoming_result);

uint32 sub_800C8848(uint32 actor_address);

uint32 sub_800C8A68(uint32 actor_address);

uint32 sub_800D6CC0(uint32 actor_address, uint32 color);

uint32 sub_800D6D60(uint32 first_address, uint32 second_address, uint32 color);

uint32 sub_800D5A68(uint32 actor_address);

uint32 sub_800D5B38(uint32 actor_address);

uint32 sub_800D5C4C(uint32 packets_address, uint32 position_address, uint32 unused_texture_name_address, uint32 y_offset);

uint32 sub_800D39A0(uint32 vector_address, uint32 flags);

uint32 sub_800D3A68(void);

uint32 sub_800D39FC(void);

uint32 sub_800D3AC8(void);

uint32 sub_800D3838(void);

static uint32 sub_800D37C0(uint32 value);

static uint32 sub_800D389C(void);

uint32 sub_800CDDDC(uint32 actor_address, uint32 mode);

uint32 sub_800D0A4C(uint32 actor_address);

uint32 sub_800CEE1C(uint32 packets_address, uint32 mode);

uint32 sub_800D0AE4(uint32 actor_address);

uint32 sub_800D0CD0(uint32 actor_address);

uint32 sub_800D0D44(uint32 actor_address);

uint32 sub_800D0480(uint32 actor_address);

uint32 sub_800D0B58(uint32 actor_address);

uint32 sub_800D0E88(uint32 actor_address);

uint32 sub_800D11B4(uint32 actor_address);

uint32 sub_800D0F18(uint32 actor_address);

uint32 sub_800D10A4(uint32 actor_address);

uint32 sub_800D0F70(uint32 actor_address);

uint32 sub_800D0FCC(uint32 actor_address);

uint32 sub_800D144C(uint32 actor_address);

uint32 sub_800D15B8(uint32 actor_address);

uint32 sub_800D164C(uint32 actor_address);

uint32 sub_800D16DC(uint32 actor_address);

uint32 sub_800D1754(uint32 actor_address);

uint32 sub_800D125C(uint32 actor_address);

static uint32 sub_800D3DC0(uint32 *output);

uint32 sub_800D3E14(uint32 *output);

uint32 sub_800D3E70(uint32 *output);

sint32 sub_800D3D80(sint32 divisor);

uint32 sub_800D8A18(uint32 actor_address);

uint32 sub_800D891C(uint32 actor_address);

uint32 sub_800D8B04(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D8D14(uint32 argument, uint32 context);

uint32 sub_800D86B0(uint32 actor_address);

uint32 sub_800D17B8(uint32 actor_address);

uint32 sub_800E2D30(uint32 resource, uint32 model_context);

static uint32 sub_800D9DC4(uint32 actor_address);

uint32 sub_800D9EF8(uint32 actor_address);

uint32 sub_800D9FBC(uint32 actor_address);

static uint32 sub_800DA014(uint32 actor_address);

static uint32 sub_800DA05C(uint32 actor_address, XportMemoryRef position_ref, XportMemoryRef rotation_ref, sint32 mode, uint32 context);

sint32 sub_800DAC68(void);

uint32 sub_800DACE8(uint32 actor_address);

uint32 sub_800DAEA4(uint32 actor_address);

uint32 sub_800DB11C(void);

uint32 sub_800C86BC(uint32 actor_address);

uint32 sub_800C8600(uint32 actor_address);

static uint32 sub_800C87D4(void);

static uint32 sub_800D14E8(uint32 actor_address);

void sub_800D37A8(uint32 index, uint32 value);

static uint32 sub_800C92BC_s02b(uint32 unused_argument, uint32 output_address);
uint32 sub_800C9318(uint32 unused_argument, uint32 output_address);

uint32 sub_800C9374(uint32 unused_argument, uint32 output_address);

uint32 sub_800C9218(uint32 actor_address);

static uint32 sub_800C951C_s02b(uint32 actor_address, uint32 first_argument, uint32 second_argument);
static uint32 sub_800D536C_s02b(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800C99DC(uint32 first_argument, uint32 second_argument);
uint32 sub_800CF44C(uint32 actor_address, uint32 record_address);
uint32 sub_800D4A14(uint32 actor_address, uint32 record_address);
uint32 sub_800D583C(uint32 first_argument, uint32 second_argument);
uint32 sub_800DD500(uint32 actor_address, uint32 argument);
uint32 sub_800DD6B8(uint32 argument);
uint32 sub_800DDDE0(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800DDEE0(uint32 first_argument, uint32 second_argument);
uint32 sub_800DEF04(uint32 actor_address, uint32 unused_first, uint32 unused_second);
uint32 sub_800DEFCC(uint32 first_argument, uint32 second_argument);
uint32 sub_800DFAC8(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800DFBC8(uint32 first_argument, uint32 second_argument);
uint32 sub_800E0B64(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800E0CB4(uint32 first_argument, uint32 second_argument);
uint32 sub_800E3F24(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800E3FF4(uint32 first_argument, uint32 second_argument);

uint32 sub_800D5DF8(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue);

static uint32 sub_800D1A08(uint32 actor_address);
uint32 sub_800CE218(uint32 actor_address, uint32 selector);
uint32 sub_800CE264(uint32 actor_address, uint32 callback);
uint32 sub_800D03B0(uint32 actor_address);
uint32 sub_800D0440(uint32 actor_address);
uint32 sub_800D1974(uint32 actor_address);
uint32 sub_800D1A78(uint32 actor_address);
uint32 sub_800DB190(uint32 actor_address);

static uint32 sub_800D65B0(uint32 container_address, uint32 point_address);
uint32 sub_800D64CC(uint32 container_address, uint32 point_address, uint32 identifier);

static uint32 sub_800CE82C_s02b(uint32 actor_address);
uint32 sub_800CE324(uint32 actor_address);
uint32 sub_800D505C(void);
uint32 sub_800D52A4(void);

uint32 sub_800C628C(uint32 actor_address);

uint32 sub_800C64C0(void);

uint32 sub_800CD010(uint32 actor_address, uint32 frame);
uint32 sub_800CD0C0(uint32 actor_address, uint32 frame);
uint32 sub_800CD23C(uint32 actor_address, uint32 frame);
uint32 sub_800CD3D8(uint32 actor_address, uint32 frame);

uint32 sub_800C8040(uint32 actor_address, uint32 second_argument, uint32 first_argument, uint32 columns, uint32 rows);
uint32 sub_800C8280(uint32 first_argument, uint32 second_argument);

uint32 sub_800C7B9C(uint32 actor_address, uint32 identifier);

uint32 sub_800C7C20(uint32 actor_address, uint32 identifier);

static uint32 sub_800C7C5C_s02b(uint32 actor_address);
static uint32 sub_800C7D2C_s02b(uint32 actor_address);
uint32 sub_800C7EC0(uint32 actor_address);

uint32 sub_800D66DC(uint32 actor_address, uint32 first_argument, uint32 second_argument);

static uint32 sub_800C7944_s02b(uint32 actor_address, uint32 identifier);

uint32 sub_800D6150(uint32 pose_address, uint32 selector, sint32 identifier, sint32 index, uint32 resource_address);
uint32 sub_800D67A4(uint32 actor_address);
uint32 sub_800D6834(void);
uint32 sub_800D68CC(uint32 actor_address);


uint32 sub_800CA1DC(sint32 first_angle, sint32 second_angle);

uint32 sub_800D5EF8(uint32 actor_address, uint32 pose_address, uint32 selector, uint32 identifier);

uint32 sub_800D5D68(uint32 actor_address);

uint32 sub_800CA3D0(uint32 actor_address);

uint32 sub_800DA4A8(uint32 actor_address);
uint32 sub_800DA6D8(uint32 actor_address);
uint32 sub_800DA790(uint32 actor_address);

static uint32 sub_800CE29C_s02b(uint32 actor_address);
static uint32 sub_800CE7D4_s02b(uint32 actor_address);
static uint32 sub_800CEB4C(uint32 actor_address);
static uint32 sub_800D36A8_s02b(uint32 actor_address);
uint32 sub_800CCCD8(uint32 actor_address);
uint32 sub_800CE92C(uint32 actor_address);

uint32 sub_800D66A4(uint32 container_address, uint32 point_address);

uint32 sub_800DA858(uint32 actor_address, uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue);

uint32 sub_800DAA9C(uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue, uint32 unused_argument);

uint32 sub_800D700C(uint32 actor_address, uint32 parent_address, sint32 joint_index);

uint32 sub_800C9A60(uint32 actor_address);

uint32 sub_800D7080(uint32 reference_value, uint32 parent_address, sint32 joint_index, uint32 mode, uint32 unused_argument, uint32 source_address, uint32 configuration);

uint32 sub_800D4438(uint32 target_value, uint32 record_address);

static uint32 sub_800D0058_s02b(uint32 actor_address);
uint32 sub_800D2A90(uint32 actor_address);
uint32 sub_800D2BA8(uint32 actor_address);
uint32 sub_800D2DA8(uint32 actor_address);
uint32 sub_800D2ECC(uint32 actor_address);
uint32 sub_800D3480(uint32 actor_address);
uint32 sub_800DEB04(uint32 actor_address, uint32 packet_address);
uint32 sub_800DF178(uint32 actor_address);

static uint32 sub_800DF06C(uint32 source_address, uint32 value, uint32 mode);


static uint32 sub_800D3C2C_s02b(void);
static uint32 sub_800D3ED8_s02b(uint32 selected_sound);
static uint32 sub_800D4284(uint32 record_address);
uint32 sub_800D419C(uint32 actor_address);

uint32 sub_800CE06C(uint32 actor_address);
uint32 sub_800D3F98(void);
uint32 sub_800D4FD4(uint32 actor_address);
uint32 sub_800E2DB0(uint32 object_address, uint32 record_address);

uint32 sub_800C9B48(void);
uint32 sub_800C9D1C(uint32 actor_address);
uint32 sub_800C9DD8(uint32 actor_address);
uint32 sub_800CFDE0(uint32 actor_address);
uint32 sub_800D025C(uint32 actor_address);
uint32 sub_800D6218(uint32 index, uint32 output_address);

static uint32 sub_800D183C(uint32 actor_address);
uint32 sub_800CF6E0(void);
uint32 sub_800CF9B4(uint32 actor_address);
uint32 sub_800D09B8(uint32 actor_address);
uint32 sub_800D18D8(uint32 actor_address);
uint32 sub_800D1D50(uint32 actor_address);

static uint32 sub_800D635C_s02b(uint32 container_address, uint32 point_address, sint32 first_value, sint32 second_value, sint32 third_value);
uint32 sub_800CE72C(uint32 actor_address);
uint32 sub_800CEBBC(uint32 actor_address);

static uint32 sub_800CE3A8_s02b(void);
static uint32 sub_800D1E24_s02b(uint32 actor_address);
uint32 sub_800CE568(uint32 actor_address);
uint32 sub_800D0134(uint32 actor_address);
uint32 sub_800D3050(uint32 actor_address);

void sub_800E166C(uint32 packet_address, sint32 packet_count);
void sub_800E58C8(uint32 packet_address);

static uint32 sub_800CC0FC(uint32 actor_address, sint32 state);
uint32 sub_800CB52C(uint32 actor_address, sint32 state);

uint32 sub_800E1E84(uint32 actor_address, uint32 owner_value, uint32 source_value, uint32 side_length, uint32 mode);

uint32 sub_800E1F50(uint32 owner_value, uint32 source_value, uint32 side_length, uint32 mode);

uint32 sub_800CBD84(uint32 actor_address, sint32 state);

static uint32 sub_800C93D0(uint32 actor_address);

static uint32 sub_800CFC0C_s02b(uint32 actor_address);
static uint32 sub_800CFF18(uint32 actor_address);
static uint32 sub_800D0298(uint32 actor_address);

uint32 sub_800CAC2C(uint32 actor_address, sint32 state);
uint32 sub_800CF6E0_s02b(uint32 actor_address);
uint32 sub_800CFE78(uint32 actor_address);
uint32 sub_800D1CC4(uint32 actor_address);

uint32 sub_800CCF2C(uint32 actor_address, sint32 state);
uint32 sub_800D3234(uint32 actor_address);

uint32 sub_800CA230(uint32 actor_address);
uint32 sub_800CAF90(uint32 actor_address, sint32 state);

uint32 sub_800C94AC(uint32 actor_address);
uint32 sub_800CAB4C(uint32 actor_address, sint32 state);
uint32 sub_800CFFBC(uint32 actor_address);

uint32 sub_800CB120(uint32 actor_address, sint32 state);
uint32 sub_800CF768(uint32 actor_address);

static uint32 sub_800C8B18(uint32 actor_address);
static uint32 sub_800D069C_s02b(uint32 actor_address);


#endif
