#ifndef S05A_H
#define S05A_H

#include "../common.h"

uint32 sub_800D0EF8(uint32 option);
uint32 sub_800D0F1C(uint32 option, uint32 default_value);
uint32 sub_800D0F64(uint32 option);
uint32 sub_800D0F88(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800D1008(uint32 option, uint32 vector_address);
uint32 sub_800D1038(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800D10E8(void);
uint32 sub_800D1128(uint32 destination_address, XportMemoryRef matrix, XportMemoryRef first_input, XportMemoryRef second_input);
uint32 sub_800D13E8(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800D2770(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800D24E4(uint32 actor_address);
uint32 sub_800D289C(uint32 flags, uint32 duration);
uint32 sub_800D293C(uint32 message_id);
sint32 sub_800D3614(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800D38E0(uint32 time_value, uint32 enable_value);
uint32 sub_800D398C(uint32 message_id);
uint32 sub_800D3244(uint32 actor_address);
uint32 sub_800CB3EC(uint32 unused_parameter, uint32 vector_address);

uint32 sub_800D3AB8(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D3BC8(uint32 argument, uint32 context);

uint32 sub_800D3F94(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D41F8(uint32 argument, uint32 context);

uint32 sub_800D441C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D4490(uint32 argument, uint32 context);

uint32 sub_800D428C(uint32 actor_address);

uint32 sub_800D29E8(uint32 record_address, uint32 x, uint32 y, uint32 first_texture, uint32 second_texture);

uint32 sub_800D2EA8(uint32 actor_address, uint32 unused_argument, uint32 unused_context);

uint32 sub_800D2FCC(uint32 argument, uint32 context);

uint32 sub_800D2BCC(uint32 ordering_table, uint32 record_address);

uint32 sub_800D2DBC(uint32 actor_address);

uint32 sub_800D3060(uint32 actor_address);

uint32 sub_800D30F8(uint32 x, uint32 y, uint32 delay, uint32 duration, uint32 first_texture, uint32 second_texture);

uint32 sub_800D321C(uint32 x, uint32 y, uint32 delay, uint32 duration, uint32 texture);

uint32 sub_800E00A4(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E01C0(uint32 argument, uint32 context);

uint32 sub_800DFD38(uint32 vertices_address, uint32 count, uint32 context);

uint32 sub_800D1B10(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D1E60(uint32 argument, uint32 context);

uint32 sub_800D1A68(uint32 actor_address, uint32 incoming_result);

uint32 sub_800D2264(uint32 object_address, uint32 resource, uint32 flags);

uint32 sub_800D2368(uint32 resource, uint32 model_context);

uint32 sub_800D1AB0(uint32 actor_address);

uint32 sub_800D2150(uint32 actor_address);

uint32 sub_800D1770(uint32 actor_address);

uint32 sub_800D22CC(uint32 resource, uint32 model_context, uint32 flags);

uint32 sub_800CAC84(uint32 actor_address);

uint32 sub_800D48E4(uint32 argument, uint32 context);

uint32 sub_800D47EC(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CD11C(uint32 actor_address);

uint32 sub_800CD208(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CCC3C(uint32 actor_address);

uint32 sub_800CD43C(uint32 argument, uint32 context);

static uint32 sub_800D2388(uint32 resource, uint32 model_context);

uint32 sub_800C9E20(uint32 actor_address);

uint32 sub_800C9F54(uint32 actor_address);

uint32 sub_800CA018(uint32 actor_address);

uint32 sub_800CA070(uint32 actor_address);

uint32 sub_800CA0B8(uint32 actor_address, XportMemoryRef position_ref, XportMemoryRef rotation_ref, sint32 mode, uint32 context);

sint32 sub_800CACC4(void);

uint32 sub_800CAD44(uint32 actor_address);

uint32 sub_800CAF00(uint32 actor_address);

uint32 sub_800CB178(void);

static uint32 sub_800D02E4_s05a(uint32 actor_address, uint32 argument);
uint32 sub_800D049C(uint32 argument);
uint32 sub_800D0920(uint32 actor_address, uint32 unused_first, uint32 unused_second);
uint32 sub_800D09E8(uint32 first_argument, uint32 second_argument);

uint32 sub_800C9120(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue);

uint32 sub_800C97F4(uint32 container_address, uint32 point_address, uint32 identifier);
uint32 sub_800C98D8(uint32 container_address, uint32 point_address);

uint32 sub_800CB2FC(uint32 actor_address);

uint32 sub_800D3A38(uint32 actor_address);
uint32 sub_800D476C(uint32 actor_address);

uint32 sub_800C6944(uint32 actor_address, uint32 second_argument, uint32 first_argument, uint32 columns, uint32 rows);
uint32 sub_800C6B84(uint32 first_argument, uint32 second_argument);

uint32 sub_800C74D8(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800C7544(uint32 first_argument, uint32 second_argument);

static uint32 sub_800C64A0(uint32 actor_address, uint32 identifier);

uint32 sub_800C6524(uint32 actor_address, uint32 identifier);

static uint32 sub_800C67C4(uint32 actor_address);
uint32 sub_800C6560(uint32 actor_address);
uint32 sub_800C6630(uint32 actor_address);

uint32 sub_800C9A04(uint32 actor_address, uint32 first_argument, uint32 second_argument);

static uint32 sub_800C6248_s05a(uint32 actor_address, uint32 identifier);

uint32 sub_800C9478(uint32 pose_address, uint32 selector, sint32 identifier, sint32 index, uint32 resource_address);
uint32 sub_800C9ACC(uint32 actor_address);
uint32 sub_800C9B5C(void);
uint32 sub_800C9BF4(uint32 actor_address);


uint32 sub_800C9220(uint32 actor_address, uint32 pose_address, uint32 selector, uint32 identifier);

uint32 sub_800C9090(uint32 actor_address);

static uint32 sub_800CA734_s05a(uint32 actor_address);
static uint32 sub_800CA7EC(uint32 actor_address);
uint32 sub_800CA504(uint32 actor_address);

static uint32 sub_800CEEF4(uint32 packets_address, uint32 actor_address, uint32 enabled, uint32 side, uint32 mode, uint32 count);
static uint32 sub_800CF648(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument);

uint32 sub_800CF764(uint32 first_argument, uint32 second_argument, uint32 third_argument);

uint32 sub_800CF814(uint32 saved_argument);

uint32 sub_800CA8B4(uint32 actor_address, uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue);

uint32 sub_800CAAF8(uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue, uint32 unused_argument);

uint32 sub_800D0520(uint32 actor_address, uint32 packet_address);
uint32 sub_800D0B94(uint32 actor_address);

static uint32 sub_800D0A88(uint32 source_address, uint32 value, uint32 mode);


uint32 sub_800CED54(void);
uint32 sub_800CF4AC(uint32 actor_address);

uint32 sub_800E58D8(uint32 packet_address);

uint32 sub_800D2408(uint32 object_address, uint32 record_address);

#endif
