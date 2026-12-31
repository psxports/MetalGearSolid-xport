#ifndef S03D_H
#define S03D_H

#include "../common.h"

uint32 sub_800DA9C0(uint32 option);
uint32 sub_800DA9E4(uint32 option, uint32 default_value);
uint32 sub_800DAA2C(uint32 option);
uint32 sub_800DAA50(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800DAAD0(uint32 option, uint32 vector_address);
uint32 sub_800D4E20(void);
uint32 sub_800DAB00(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800DABF0(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800DAEB0(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800DBF70(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800DBCE4(uint32 actor_address);
uint32 sub_800DC09C(uint32 flags, uint32 duration);
uint32 sub_800DC13C(uint32 message_id);
sint32 sub_800DCDF8(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800DD0C4(uint32 time_value, uint32 enable_value);
uint32 sub_800DD170(uint32 message_id);
uint32 sub_800DCA28(uint32 actor_address);
uint32 sub_800D8804(uint32 unused_parameter, uint32 vector_address);

void sub_800C9080(uint32 actor_address);

uint32 sub_800D6DC8(uint32 value, uint32 incoming_result);

uint32 sub_800CBA2C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CBD0C(uint32 argument, uint32 context);

uint32 sub_800CBF04(uint32 actor_address, uint32 controller, uint32 output_address);

uint32 sub_800CC00C(uint32 argument, uint32 context);

uint32 sub_800DD29C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DD3AC(uint32 argument, uint32 context);

uint32 sub_800DD778(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DD9DC(uint32 argument, uint32 context);

uint32 sub_800DE368(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DE438(uint32 argument, uint32 context);

uint32 sub_800DE1B8(uint32 actor_address);

uint32 sub_800DE2B4(uint32 actor_address);

uint32 sub_800DE23C(uint32 actor_address);

uint32 sub_800DA6E8(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DA8E8(uint32 argument, uint32 context);

uint32 sub_800DC6A4(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DC724(uint32 argument, uint32 context);

uint32 sub_800DC7B8(uint32 incoming_result);

uint32 sub_800CA7EC(uint32 actor_address);

uint32 sub_800D5794(uint32 actor_address, uint32 color);

uint32 sub_800D5834(uint32 first_address, uint32 second_address, uint32 color);

uint32 sub_800D6B30(uint32 actor_address);

uint32 sub_800D6F44(void);

static uint32 sub_800D6A60(uint32 actor_address);

uint32 sub_800D6C44(uint32 packets_address, uint32 position_address, uint32 unused_texture_name_address, uint32 y_offset);

uint32 sub_800D7450(uint32 *output);

sint32 sub_800D7168(sint32 divisor);

uint32 sub_800D71A8(uint32 *output);

uint32 sub_800D7200(uint32 *output);

uint32 sub_800D7258(uint32 *output);

uint32 sub_800D72B0(uint32 *output);

static uint32 sub_800D7308(uint32 *output);

uint32 sub_800D73F8(uint32 *output);

uint32 sub_800D7360(uint32 *output);

uint32 sub_800C9988(uint32 actor_address);

uint32 sub_800C9ABC(uint32 actor_address);

uint32 sub_800C9B80(uint32 actor_address);

uint32 sub_800C9BD8(uint32 actor_address);

uint32 sub_800C9C20(uint32 actor_address, XportMemoryRef position_ref, XportMemoryRef rotation_ref, sint32 mode, uint32 context);

sint32 sub_800CA82C(void);

uint32 sub_800CA8AC(uint32 actor_address);

uint32 sub_800CAA68(uint32 actor_address);

uint32 sub_800CACE0(void);

uint32 sub_800DDF10(void);

uint32 sub_800DE010(void);

static uint32 sub_800DE040(void);

uint32 sub_800C97FC(uint32 actor_address);

uint32 sub_800C9740(uint32 actor_address);

uint32 sub_800C9914(void);

uint32 sub_800DDAD8(void);

static uint32 sub_800DDCB8(uint32 actor_address, uint32 red, uint32 green, uint32 blue);

uint32 sub_800DDDC0(uint32 red, uint32 green, uint32 blue);

uint32 sub_800DDE70(void);

uint32 sub_800CDE1C(uint32 actor_address);

static uint32 sub_800CDEBC(uint32 actor_address);

static uint32 sub_800CD0C8(uint32 actor_address);

uint32 sub_800CD260(uint32 actor_address);

uint32 sub_800CDE6C(uint32 actor_address);

uint32 sub_800CDC50(uint32 actor_address);

uint32 sub_800CDB34(uint32 actor_address);

uint32 sub_800CD84C(uint32 actor_address);

uint32 sub_800CDB88(uint32 actor_address);

uint32 sub_800CDA0C(uint32 actor_address);

uint32 sub_800CD55C(uint32 actor_address);

uint32 sub_800CD7E0(uint32 actor_address);

uint32 sub_800CD71C(uint32 actor_address, uint32 voice_command);

static uint32 sub_800CE3A4(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800CE40C(uint32 argument, uint32 context);


sint32 sub_800D8E00(uint32 actor_address, uint32 context);
sint32 sub_800DA598(uint32 actor_address, uint32 context);
uint32 sub_800D913C(uint32 unused_argument, uint32 script_address);
uint32 sub_800DA864(uint32 unused_argument, uint32 script_address);

static uint32 sub_800CEF48(uint32 object_address);
uint32 sub_800CEE50(uint32 object_address, uint32 incoming_result);
uint32 sub_800CEEF4(uint32 object_address);
uint32 sub_800CF538(uint32 object_address, uint32 incoming_result);

uint32 sub_800CD1F0(uint32 actor_address);

static uint32 sub_800D2FF4(uint32 actor_address);
static uint32 sub_800D5A38(uint32 actor_address);
uint32 sub_800D3C14(uint32 actor_address);
uint32 sub_800D5A14(uint32 actor_address);
void sub_800D4048(uint32 actor_address);

uint32 sub_800CAF10(uint32 unused_argument, uint32 output_address);
uint32 sub_800CAF6C(uint32 unused_argument, uint32 output_address);
uint32 sub_800CFC58(uint32 unused_argument, uint32 output_address);
uint32 sub_800D7014(uint32 unused_argument, uint32 output_address);

uint32 sub_800CAFC8(uint32 unused_argument, uint32 output_address);
uint32 sub_800D82AC(uint32 unused_argument, uint32 output_address);

uint32 sub_800CFCB4(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800D00A4(uint32 first_argument, uint32 second_argument);
uint32 sub_800D83FC(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800D8690(uint32 first_argument, uint32 second_argument);

uint32 sub_800CC1A8(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue);
uint32 sub_800D48CC(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue);

uint32 sub_800CBDA0(uint32 actor_address);
uint32 sub_800CCDA0(uint32 flags);

static uint32 sub_800D4FA0_s03d(uint32 container_address, uint32 point_address, uint32 identifier);
uint32 sub_800D5084(uint32 container_address, uint32 point_address);

static uint32 sub_800CC5F0(uint32 actor_address, uint32 identifier);
uint32 sub_800CAE6C(uint32 actor_address);
uint32 sub_800CCA04(uint32 actor_address);

uint32 sub_800C6748(uint32 actor_address);

static uint32 sub_800C697C(void);

uint32 sub_800D6DE8(void);

uint32 sub_800DD21C(uint32 actor_address);

static uint32 sub_800C82D0_s03d(uint32 actor_address, uint32 second_argument, uint32 first_argument, uint32 columns, uint32 rows);
uint32 sub_800C8510(uint32 first_argument, uint32 second_argument);

uint32 sub_800C7E2C(uint32 actor_address, uint32 identifier);

uint32 sub_800C7EB0(uint32 actor_address, uint32 identifier);

static uint32 sub_800C8150(uint32 actor_address);
uint32 sub_800C7EEC(uint32 actor_address);
uint32 sub_800C7FBC(uint32 actor_address);

uint32 sub_800D6EC4(uint32 group, uint32 identifier);
uint32 sub_800D7BDC(void);

uint32 sub_800D51B0(uint32 actor_address, uint32 first_argument, uint32 second_argument);

uint32 sub_800C7BD4(uint32 actor_address, uint32 identifier);

static uint32 sub_800D4C24_s03d(uint32 pose_address, uint32 selector, sint32 identifier, sint32 index, uint32 resource_address);
uint32 sub_800D5278(uint32 actor_address);
uint32 sub_800D5308(void);
uint32 sub_800D53A0(uint32 actor_address);


uint32 sub_800D085C(sint32 first_angle, sint32 second_angle);

uint32 sub_800D49CC(uint32 actor_address, uint32 pose_address, uint32 selector, uint32 identifier);

static uint32 sub_800D483C(uint32 actor_address);

static uint32 sub_800D0A50(uint32 actor_address);

static uint32 sub_800CA29C_s03d(uint32 actor_address);
uint32 sub_800CA06C(uint32 actor_address);
uint32 sub_800CA354(uint32 actor_address);

static uint32 sub_800D3008_s03d(uint32 actor_address);
static uint32 sub_800D3BB0_s03d(uint32 actor_address);
uint32 sub_800D405C(uint32 actor_address);
uint32 sub_800D4120(uint32 actor_address);
uint32 sub_800D41A8(uint32 actor_address);
uint32 sub_800D6870(uint32 actor_address);

uint32 sub_800D99A4(uint32 packets_address, uint32 actor_address, uint32 enabled, uint32 side, uint32 mode, uint32 count);
uint32 sub_800DA0F8(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument);

static uint32 sub_800DA214(uint32 first_argument, uint32 second_argument, uint32 third_argument);

uint32 sub_800DA2C4(uint32 saved_argument);

uint32 sub_800D5178(uint32 container_address, uint32 point_address);

uint32 sub_800CA41C(uint32 actor_address, uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue);

static uint32 sub_800CA660(uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue, uint32 unused_argument);

uint32 sub_800D9804(void);
uint32 sub_800D9F5C(uint32 actor_address);

uint32 sub_800DE9F0(uint32 packet_address);

void sub_800DB238(uint32 packet_address, sint32 packet_count);
void sub_800DE9B0(uint32 packet_address);

uint32 sub_800DBA50(uint32 actor_address, uint32 owner_value, uint32 source_value, uint32 side_length, uint32 mode);

uint32 sub_800DBB1C(uint32 owner_value, uint32 source_value, uint32 side_length, uint32 mode);

#endif
