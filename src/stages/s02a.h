#ifndef S02A_H
#define S02A_H

#include "../common.h"

uint32 sub_800DEF64(uint32 option);
uint32 sub_800DEF88(uint32 option, uint32 default_value);
uint32 sub_800DEFD0(uint32 option);
uint32 sub_800DEFF4(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800DF074(uint32 option, uint32 vector_address);
uint32 sub_800DF0A4(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800DF154(void);
uint32 sub_800DF194(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800DF454(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800E307C(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800E2DF0(uint32 actor_address);
uint32 sub_800E31A8(uint32 flags, uint32 duration);
uint32 sub_800E3248(uint32 message_id);
sint32 sub_800E36C4(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800E3990(uint32 time_value, uint32 enable_value);
uint32 sub_800E3A3C(uint32 message_id);
uint32 sub_800E32F4(uint32 actor_address);
uint32 sub_800D6FDC(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800DB264(uint32 unused_parameter, uint32 vector_address);

uint32 sub_800D35DC(uint32 value, uint32 incoming_result);

uint32 sub_800DB0B8(uint32 actor_address, uint32 controller, uint32 output_address);

uint32 sub_800DB1C0(uint32 argument, uint32 context);

uint32 sub_800E4078(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E4188(uint32 argument, uint32 context);

uint32 sub_800E4554(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E47B8(uint32 argument, uint32 context);

uint32 sub_800D9968(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D9AF4(uint32 argument, uint32 context);

uint32 sub_800DE780(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DE89C(uint32 argument, uint32 context);

uint32 sub_800DE414(uint32 vertices_address, uint32 count, uint32 context);

uint32 sub_800DBBCC(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DBCDC(uint32 argument, uint32 context);

uint32 sub_800DBAB0(uint32 actor_address);



uint32 sub_800E509C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E516C(uint32 argument, uint32 context);

uint32 sub_800E4EEC(uint32 actor_address);

uint32 sub_800E4FE8(uint32 actor_address);

uint32 sub_800E4F70(uint32 actor_address);

uint32 sub_800DDA00(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DDCB8(uint32 argument, uint32 context);

uint32 sub_800DD594(uint32 actor_address);

uint32 sub_800DD954(uint32 actor_address);

uint32 sub_800DA9EC(uint32 actor_address);

uint32 sub_800C8FBC(uint32 actor_address, uint32 incoming_result);

uint32 sub_800C860C(uint32 actor_address);

uint32 sub_800C882C(uint32 actor_address);

uint32 sub_800D6A84(uint32 actor_address, uint32 color);

uint32 sub_800D6B24(uint32 first_address, uint32 second_address, uint32 color);

uint32 sub_800D582C(uint32 actor_address);

uint32 sub_800D58FC(uint32 actor_address);

uint32 sub_800D5A10(uint32 packets_address, uint32 position_address, uint32 unused_texture_name_address, uint32 y_offset);

uint32 sub_800D3764(uint32 vector_address, uint32 flags);

uint32 sub_800D382C(void);

uint32 sub_800D37C0(void);

uint32 sub_800D388C(void);

uint32 sub_800D35FC(void);

static uint32 sub_800D3584(uint32 value);

uint32 sub_800D3660(void);

uint32 sub_800CDBA0(uint32 actor_address, uint32 mode);

uint32 sub_800D0810(uint32 actor_address);

uint32 sub_800CEBE0(uint32 packets_address, uint32 mode);

uint32 sub_800D08A8(uint32 actor_address);

uint32 sub_800D0A94(uint32 actor_address);

uint32 sub_800D0B08(uint32 actor_address);

uint32 sub_800D0244(uint32 actor_address);

uint32 sub_800D091C(uint32 actor_address);

uint32 sub_800D0C4C(uint32 actor_address);

uint32 sub_800D0F78(uint32 actor_address);

uint32 sub_800D0CDC(uint32 actor_address);

static sint32 sub_800D6028(uint32 object_address, sint32 previous_index, uint32 position_address);

uint32 sub_800D0E68(uint32 actor_address);

uint32 sub_800D0D34(uint32 actor_address);

uint32 sub_800D0D90(uint32 actor_address);

uint32 sub_800D1210(uint32 actor_address);

uint32 sub_800D12AC(uint32 actor_address);

uint32 sub_800D137C(uint32 actor_address);

uint32 sub_800D14A0(uint32 actor_address);

uint32 sub_800D1518(uint32 actor_address);

uint32 sub_800D1020(uint32 actor_address);

uint32 sub_800D3B84(uint32 *output);

uint32 sub_800D3BD8(uint32 *output);

uint32 sub_800D3C34(uint32 *output);

sint32 sub_800D3B44(sint32 divisor);

uint32 sub_800D87DC(uint32 actor_address);

uint32 sub_800D86E0(uint32 actor_address);

uint32 sub_800D88C8(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D8AD8(uint32 argument, uint32 context);

uint32 sub_800D8474(uint32 actor_address);

uint32 sub_800D157C(uint32 actor_address);

uint32 sub_800D9B88(uint32 actor_address);

uint32 sub_800D9CBC(uint32 actor_address);

static uint32 sub_800D9D80(uint32 actor_address);

uint32 sub_800D9DD8(uint32 actor_address);

uint32 sub_800D9E20(uint32 actor_address, XportMemoryRef position_ref, XportMemoryRef rotation_ref, sint32 mode, uint32 context);

static sint32 sub_800DAA2C(void);

uint32 sub_800DAAAC(uint32 actor_address);

static uint32 sub_800DAC68(uint32 actor_address);

uint32 sub_800DAEE0(void);

uint32 sub_800C8480(uint32 actor_address);

uint32 sub_800C83C4(uint32 actor_address);

uint32 sub_800C8598(void);

static uint32 sub_800D1410(uint32 actor_address);

sint32 sub_800DCE20(uint32 actor_address, uint32 context);
uint32 sub_800DD244(uint32 unused_argument, uint32 script_address);

void sub_800D356C(uint32 index, uint32 value);

static uint32 sub_800C9080(uint32 unused_argument, uint32 output_address);
uint32 sub_800C90DC(uint32 unused_argument, uint32 output_address);

static uint32 sub_800C9138(uint32 unused_argument, uint32 output_address);

uint32 sub_800C8FDC(uint32 actor_address);

static uint32 sub_800C92E0_s02a(uint32 actor_address, uint32 first_argument, uint32 second_argument);
static uint32 sub_800D5130_s02a(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800C97A0(uint32 first_argument, uint32 second_argument);
uint32 sub_800CF210(uint32 actor_address, uint32 record_address);
uint32 sub_800D47D8(uint32 actor_address, uint32 record_address);
uint32 sub_800D5600(uint32 first_argument, uint32 second_argument);
uint32 sub_800DE1D8(uint32 actor_address, uint32 argument);
uint32 sub_800DE390(uint32 argument);
uint32 sub_800DEAB8(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800DEBB8(uint32 first_argument, uint32 second_argument);
uint32 sub_800DFBDC(uint32 actor_address, uint32 unused_first, uint32 unused_second);
uint32 sub_800DFCA4(uint32 first_argument, uint32 second_argument);
uint32 sub_800E07A0(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800E08A0(uint32 first_argument, uint32 second_argument);
uint32 sub_800E183C(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800E198C(uint32 first_argument, uint32 second_argument);
uint32 sub_800E3E88(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800E3F58(uint32 first_argument, uint32 second_argument);

uint32 sub_800D5BBC(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue);

static uint32 sub_800D1738(uint32 actor_address);
static uint32 sub_800DAF54(uint32 actor_address);
uint32 sub_800CDFDC(uint32 actor_address, uint32 selector);
uint32 sub_800CE028(uint32 actor_address, uint32 callback);
uint32 sub_800D0174(uint32 actor_address);
uint32 sub_800D0204(uint32 actor_address);
uint32 sub_800D17CC(uint32 actor_address);
uint32 sub_800D183C(uint32 actor_address);

static uint32 sub_800D6374(uint32 container_address, uint32 point_address);
uint32 sub_800D6290(uint32 container_address, uint32 point_address, uint32 identifier);

static uint32 sub_800CE5F0(uint32 actor_address);
static uint32 sub_800D4E20(void);
uint32 sub_800CE0E8(uint32 actor_address);
uint32 sub_800D5068(void);

uint32 sub_800C627C(uint32 actor_address);

uint32 sub_800C64B0(void);

uint32 sub_800CCDD4(uint32 actor_address, uint32 frame);
uint32 sub_800CCE84(uint32 actor_address, uint32 frame);
uint32 sub_800CD000(uint32 actor_address, uint32 frame);
uint32 sub_800CD19C(uint32 actor_address, uint32 frame);

static uint32 sub_800E3FF8_s02a(uint32 actor_address);

uint32 sub_800C7E04(uint32 actor_address, uint32 second_argument, uint32 first_argument, uint32 columns, uint32 rows);
uint32 sub_800C8044(uint32 first_argument, uint32 second_argument);

uint32 sub_800C7960(uint32 actor_address, uint32 identifier);

static uint32 sub_800C79E4(uint32 actor_address, uint32 identifier);

static uint32 sub_800C7A20_s02a(uint32 actor_address);
uint32 sub_800C7AF0(uint32 actor_address);
uint32 sub_800C7C84(uint32 actor_address);

uint32 sub_800D64A0(uint32 actor_address, uint32 first_argument, uint32 second_argument);

uint32 sub_800C7708(uint32 actor_address, uint32 identifier);

static uint32 sub_800D65F8_s02a(void);
uint32 sub_800D5F14(uint32 pose_address, uint32 selector, sint32 identifier, sint32 index, uint32 resource_address);
uint32 sub_800D6568(uint32 actor_address);
uint32 sub_800D6690(uint32 actor_address);


uint32 sub_800C9FA0(sint32 first_angle, sint32 second_angle);

uint32 sub_800D5CBC(uint32 actor_address, uint32 pose_address, uint32 selector, uint32 identifier);

uint32 sub_800D5B2C(uint32 actor_address);

static uint32 sub_800CA194(uint32 actor_address);

uint32 sub_800DA26C(uint32 actor_address);
uint32 sub_800DA49C(uint32 actor_address);
uint32 sub_800DA554(uint32 actor_address);

uint32 sub_800CCA9C(uint32 actor_address);
uint32 sub_800CE060(uint32 actor_address);
uint32 sub_800CE598(uint32 actor_address);
uint32 sub_800CE6F0(uint32 actor_address);
uint32 sub_800CE910(uint32 actor_address);
uint32 sub_800D346C(uint32 actor_address);

uint32 sub_800DBF10(uint32 packets_address, uint32 actor_address, uint32 enabled, uint32 side, uint32 mode, uint32 count);
uint32 sub_800DC664(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument);

uint32 sub_800DC780(uint32 first_argument, uint32 second_argument, uint32 third_argument);

uint32 sub_800DC830(uint32 saved_argument);

static uint32 sub_800D6468_s02a(uint32 container_address, uint32 point_address);

uint32 sub_800DA61C(uint32 actor_address, uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue);

uint32 sub_800DA860(uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue, uint32 unused_argument);

uint32 sub_800D6DD0(uint32 actor_address, uint32 parent_address, sint32 joint_index);

static uint32 sub_800C9824(uint32 actor_address);

uint32 sub_800D6E44(uint32 reference_value, uint32 parent_address, sint32 joint_index, uint32 mode, uint32 unused_argument, uint32 source_address, uint32 configuration);

uint32 sub_800D41FC(uint32 target_value, uint32 record_address);

static uint32 sub_800D3244(uint32 actor_address);
static uint32 sub_800DF7DC_s02a(uint32 actor_address, uint32 packet_address);
uint32 sub_800CFE1C(uint32 actor_address);
uint32 sub_800D2854(uint32 actor_address);
uint32 sub_800D296C(uint32 actor_address);
uint32 sub_800D2B6C(uint32 actor_address);
uint32 sub_800D2C90(uint32 actor_address);
uint32 sub_800DFE50(uint32 actor_address);

uint32 sub_800DFD44(uint32 source_address, uint32 value, uint32 mode);


static uint32 sub_800D4048(uint32 record_address);
uint32 sub_800D39F0(void);
uint32 sub_800D3C9C(uint32 selected_sound);
uint32 sub_800D3F60(uint32 actor_address);

uint32 sub_800DBD70(void);
uint32 sub_800DC4C8(uint32 actor_address);

uint32 sub_800E5A90(uint32 packet_address);

static uint32 sub_800CDE30(uint32 actor_address);
static uint32 sub_800D4D98_s02a(uint32 actor_address);
uint32 sub_800D3D5C(void);

static uint32 sub_800D5FDC_s02a(uint32 index, uint32 output_address);
uint32 sub_800C990C(void);
uint32 sub_800C9AE0(uint32 actor_address);
uint32 sub_800C9B9C(uint32 actor_address);
uint32 sub_800CFBA4(uint32 actor_address);
uint32 sub_800D0020(uint32 actor_address);

static uint32 sub_800CF778_s02a(uint32 actor_address);
static uint32 sub_800D1B14(uint32 actor_address);
uint32 sub_800CF4A4(void);
uint32 sub_800D077C(uint32 actor_address);
uint32 sub_800D1600(uint32 actor_address);
uint32 sub_800D169C(uint32 actor_address);

uint32 sub_800CE4F0(uint32 actor_address);
uint32 sub_800CE980(uint32 actor_address);
uint32 sub_800D6120(uint32 container_address, uint32 point_address, sint32 first_value, sint32 second_value, sint32 third_value);

static uint32 sub_800CE16C_s02a(void);
static uint32 sub_800D1BE8_s02a(uint32 actor_address);
uint32 sub_800CE32C(uint32 actor_address);
uint32 sub_800CFEF8(uint32 actor_address);
uint32 sub_800D2E14(uint32 actor_address);

void sub_800E2344(uint32 packet_address, sint32 packet_count);
void sub_800E5A50(uint32 packet_address);

static uint32 sub_800CBEC0(uint32 actor_address, sint32 state);
uint32 sub_800CB2F0(uint32 actor_address, sint32 state);

uint32 sub_800E2B5C(uint32 actor_address, uint32 owner_value, uint32 source_value, uint32 side_length, uint32 mode);

uint32 sub_800E2C28(uint32 owner_value, uint32 source_value, uint32 side_length, uint32 mode);

uint32 sub_800CBB48(uint32 actor_address, sint32 state);

static uint32 sub_800C9194(uint32 actor_address);

static uint32 sub_800CFCDC(uint32 actor_address);
uint32 sub_800CF9D0(uint32 actor_address);
uint32 sub_800D005C(uint32 actor_address);

static uint32 sub_800CFC3C(uint32 actor_address);
static uint32 sub_800D1A88(uint32 actor_address);
uint32 sub_800CA9F0(uint32 actor_address, sint32 state);
uint32 sub_800CF4A4_s02a(uint32 actor_address);

uint32 sub_800CCCF0(uint32 actor_address, sint32 state);
uint32 sub_800D2FF8(uint32 actor_address);

uint32 sub_800C9FF4(uint32 actor_address);
uint32 sub_800CAD54(uint32 actor_address, sint32 state);

static uint32 sub_800CFD80(uint32 actor_address);
uint32 sub_800C9270(uint32 actor_address);
uint32 sub_800CA910(uint32 actor_address, sint32 state);

uint32 sub_800CAEE4(uint32 actor_address, sint32 state);
uint32 sub_800CF52C(uint32 actor_address);

static uint32 sub_800D0460_s02a(uint32 actor_address);
uint32 sub_800C88DC(uint32 actor_address);


#endif
