#ifndef D18A_H
#define D18A_H

#include "../common.h"

uint32 sub_800DA30C(uint32 option);
uint32 sub_800DA330(uint32 option, uint32 default_value);
uint32 sub_800DA378(uint32 option);
uint32 sub_800DA39C(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800DA41C(uint32 option, uint32 vector_address);
uint32 sub_800DA44C(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800DA53C(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800DA7FC(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800DA050(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800D9DC4(uint32 actor_address);
uint32 sub_800DA17C(uint32 flags, uint32 duration);
uint32 sub_800DA21C(uint32 message_id);
sint32 sub_800DAF54(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800DB220(uint32 time_value, uint32 enable_value);
uint32 sub_800DB2CC(uint32 message_id);
uint32 sub_800DAB84(uint32 actor_address);
uint32 sub_800D7F80(uint32 unused_parameter, uint32 vector_address);

uint32 sub_800CB050(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CB330(uint32 argument, uint32 context);

uint32 sub_800CB528(uint32 actor_address, uint32 controller, uint32 output_address);

uint32 sub_800CB630(uint32 argument, uint32 context);

uint32 sub_800C995C(uint32 actor_address);

uint32 sub_800C8AF8(uint32 actor_address);

uint32 sub_800C8C2C(uint32 actor_address);

uint32 sub_800C8CF0(uint32 actor_address);

uint32 sub_800C8D48(uint32 actor_address);

uint32 sub_800C8D90(uint32 actor_address, XportMemoryRef position_ref, XportMemoryRef rotation_ref, sint32 mode, uint32 context);

sint32 sub_800C999C(void);

uint32 sub_800C9A1C(uint32 actor_address);

static uint32 sub_800C9BD8(uint32 actor_address);

uint32 sub_800C9E50(void);

uint32 sub_800CD440(uint32 actor_address);

uint32 sub_800CD4E0(uint32 actor_address);

uint32 sub_800CC6EC(uint32 actor_address);

uint32 sub_800CC884(uint32 actor_address);

uint32 sub_800CD490(uint32 actor_address);

uint32 sub_800CD274(uint32 actor_address);

uint32 sub_800CD158(uint32 actor_address);

uint32 sub_800CCE70(uint32 actor_address);

uint32 sub_800CD1AC(uint32 actor_address);

uint32 sub_800CD030(uint32 actor_address);

static uint32 sub_800CCB80(uint32 actor_address);

uint32 sub_800CCE04(uint32 actor_address);

uint32 sub_800CCD40(uint32 actor_address, uint32 voice_command);

uint32 sub_800CC814(uint32 actor_address);

uint32 sub_800CA534(uint32 unused_argument, uint32 output_address);
uint32 sub_800CA590(uint32 unused_argument, uint32 output_address);

uint32 sub_800CA5EC(uint32 unused_argument, uint32 output_address);

uint32 sub_800C9FC8(uint32 actor_address, uint32 argument);
uint32 sub_800CA160(uint32 argument);

uint32 sub_800CB7CC(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue);

uint32 sub_800CB3C4(uint32 actor_address);
uint32 sub_800CC3C4(uint32 flags);

uint32 sub_800CA490(uint32 actor_address);
uint32 sub_800CBC14(uint32 actor_address, uint32 identifier);
uint32 sub_800CC028(uint32 actor_address);

uint32 sub_800D7B98(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800D7DF4(uint32 first_argument, uint32 second_argument);


uint32 sub_800C91DC(uint32 actor_address);
uint32 sub_800C940C(uint32 actor_address);
uint32 sub_800C94C4(uint32 actor_address);

uint32 sub_800D8E60(uint32 packets_address, uint32 actor_address, uint32 enabled, uint32 side, uint32 mode, uint32 count);
uint32 sub_800D95B4(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument);

uint32 sub_800D96D0(uint32 first_argument, uint32 second_argument, uint32 third_argument);

uint32 sub_800D9780(uint32 saved_argument);

static uint32 sub_800C958C(uint32 actor_address, uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue);

uint32 sub_800C97D0(uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue, uint32 unused_argument);

static uint32 sub_800D8CC0_d18a(void);
uint32 sub_800D9418(uint32 actor_address);

uint32 sub_800DC378(uint32 packet_address);

#endif
