#ifndef S12A_H
#define S12A_H

#include "../common.h"

uint32 sub_800D7DE4(uint32 option);
uint32 sub_800D7E08(uint32 option, uint32 default_value);
uint32 sub_800D7E50(uint32 option);
uint32 sub_800D7E74(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800D7EF4(uint32 option, uint32 vector_address);
uint32 sub_800D8014(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800D82D4(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800DAEAC(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800DAFD8(uint32 flags, uint32 duration);
uint32 sub_800DB078(uint32 message_id);
sint32 sub_800DC060(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800DC32C(uint32 time_value, uint32 enable_value);
uint32 sub_800DC3D8(uint32 message_id);
uint32 sub_800CBFB0(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800D0334(uint32 unused_parameter, uint32 vector_address);

uint32 sub_800DC504(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DC614(uint32 argument, uint32 context);

uint32 sub_800DC9E0(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DCC44(uint32 argument, uint32 context);

uint32 sub_800DBAFC(uint32 actor_address);

uint32 sub_800DBBFC(uint32 unused_argument, uint32 unused_context);

uint32 sub_800DCF8C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DD05C(uint32 argument, uint32 context);

uint32 sub_800DCDDC(uint32 actor_address);

uint32 sub_800DCED8(uint32 actor_address);

uint32 sub_800DB5E0(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DB660(uint32 argument, uint32 context);

uint32 sub_800CBC10(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CBD1C(uint32 argument, uint32 context);

uint32 sub_800D7C30(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D7D0C(uint32 argument, uint32 context);

uint32 sub_800D865C(uint32 start, uint32 extent);

uint32 sub_800CB22C(uint32 actor_address);

uint32 sub_800CDCE0(uint32 actor_address);

uint32 sub_800D7F24(uint32 message_id, uint32 candidate_count, uint32 codes_address);

uint32 sub_800CA3C8(uint32 actor_address);

uint32 sub_800CA4FC(uint32 actor_address);

uint32 sub_800CA5C0(uint32 actor_address);

uint32 sub_800CA618(uint32 actor_address);

uint32 sub_800CA660(uint32 actor_address, XportMemoryRef position_ref, XportMemoryRef rotation_ref, sint32 mode, uint32 context);

sint32 sub_800CB26C(void);

uint32 sub_800CB2EC(uint32 actor_address);

uint32 sub_800CB4A8(uint32 actor_address);

uint32 sub_800CB720(void);

static uint32 sub_800CE000(uint32 argument, uint32 context);
uint32 sub_800CD800(uint32 actor_address);
uint32 sub_800CDDCC(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800DAC20(uint32 actor_address);
uint32 sub_800DBC90(uint32 actor_address);

static void sub_800D58D8_s12a(uint32 actor_address);
void sub_800D16B8(uint32 actor_address);
void sub_800D1718(uint32 actor_address);
void sub_800D1738(uint32 actor_address);
void sub_800D491C(uint32 actor_address);

uint32 sub_800DB6F4(uint32 incoming_result);
uint32 sub_800DCE60(uint32 actor_address);

uint32 sub_800D7934(uint32 actor_address, uint32 argument);
uint32 sub_800D7AEC(uint32 argument);

uint32 sub_800C96C8(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue);

static uint32 sub_800C9D9C(uint32 container_address, uint32 point_address, uint32 identifier);
uint32 sub_800C9E80(uint32 container_address, uint32 point_address);

uint32 sub_800CBEC0(uint32 actor_address);

uint32 sub_800D7060(uint32 first_packet, uint32 second_packet, uint32 count, uint32 texture_address, uint32 mode);

uint32 sub_800DC484(uint32 actor_address);

static uint32 sub_800C8268(uint32 first_argument, uint32 second_argument);
uint32 sub_800C8028(uint32 actor_address, uint32 second_argument, uint32 first_argument, uint32 columns, uint32 rows);

static uint32 sub_800C85E0_s12a(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800C864C(uint32 first_argument, uint32 second_argument);

static uint32 sub_800C7B84(uint32 actor_address, uint32 identifier);

uint32 sub_800C7C08(uint32 actor_address, uint32 identifier);

uint32 sub_800C7C44(uint32 actor_address);
uint32 sub_800C7D14(uint32 actor_address);
uint32 sub_800C7EA8(uint32 actor_address);

uint32 sub_800D87A4(uint32 value);

uint32 sub_800DA60C(uint32 indices_address, uint32 output_address, uint32 count, uint32 flags_address);

uint32 sub_800C9FAC(uint32 actor_address, uint32 first_argument, uint32 second_argument);

static uint32 sub_800C792C_s12a(uint32 actor_address, uint32 identifier);

static uint32 sub_800CA104_s12a(void);
uint32 sub_800C9A20(uint32 pose_address, uint32 selector, sint32 identifier, sint32 index, uint32 resource_address);
uint32 sub_800CA074(uint32 actor_address);
uint32 sub_800CA19C(uint32 actor_address);


uint32 sub_800C97C8(uint32 actor_address, uint32 pose_address, uint32 selector, uint32 identifier);

uint32 sub_800C9638(uint32 actor_address);

uint32 sub_800CAAAC(uint32 actor_address);
uint32 sub_800CACDC(uint32 actor_address);
uint32 sub_800CAD94(uint32 actor_address);

uint32 sub_800CF738(uint32 packets_address, uint32 actor_address, uint32 enabled, uint32 side, uint32 mode, uint32 count);
uint32 sub_800CFE8C(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument);

uint32 sub_800CFFA8(uint32 first_argument, uint32 second_argument, uint32 third_argument);

uint32 sub_800D0058(uint32 saved_argument);

uint32 sub_800D7388(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument, uint32 fourth_argument);
uint32 sub_800D73F4(uint32 first_argument, uint32 second_argument, uint32 third_argument, uint32 fourth_argument);

uint32 sub_800CAE5C(uint32 actor_address, uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue);

static uint32 sub_800CB0A0(uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue, uint32 unused_argument);

static uint32 sub_800CFCF0(uint32 actor_address);
uint32 sub_800CF598(void);

uint32 sub_800DEC98(uint32 packet_address);

#endif
