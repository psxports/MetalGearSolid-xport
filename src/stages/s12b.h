#ifndef S12B_H
#define S12B_H

#include "../common.h"

uint32 sub_800D6FC8(uint32 option);
uint32 sub_800D6FEC(uint32 option, uint32 default_value);
uint32 sub_800D7034(uint32 option);
uint32 sub_800D7058(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800D70D8(uint32 option, uint32 vector_address);
uint32 sub_800D7108(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800D71F8(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800D74B8(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800DA090(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800D9E04(uint32 actor_address);
uint32 sub_800DA1BC(uint32 flags, uint32 duration);
uint32 sub_800DA25C(uint32 message_id);
sint32 sub_800DB244(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800DB510(uint32 time_value, uint32 enable_value);
uint32 sub_800DB5BC(uint32 message_id);
uint32 sub_800DAE74(uint32 actor_address);
uint32 sub_800C956C(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800CC5DC(uint32 unused_parameter, uint32 vector_address);

uint32 sub_800DB6E8(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DB7F8(uint32 argument, uint32 context);

uint32 sub_800DACE0(uint32 actor_address);

uint32 sub_800DADE0(uint32 unused_argument, uint32 unused_context);

uint32 sub_800DBF24(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DBFF4(uint32 argument, uint32 context);

uint32 sub_800DBD74(uint32 actor_address);

uint32 sub_800DBE70(uint32 actor_address);

uint32 sub_800DBDF8(uint32 actor_address);

uint32 sub_800DA7C4(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DA844(uint32 argument, uint32 context);

uint32 sub_800DA8D8(uint32 incoming_result);

uint32 sub_800D6E14(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D6EF0(uint32 argument, uint32 context);

uint32 sub_800D7840(uint32 start, uint32 extent);

uint32 sub_800C8E04(uint32 actor_address);

uint32 sub_800DC7B4(uint32 argument, uint32 context);

uint32 sub_800DC6BC(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CB29C(uint32 actor_address);

uint32 sub_800CB388(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CADBC(uint32 actor_address);

uint32 sub_800CB5BC(uint32 argument, uint32 context);

uint32 sub_800C8718(uint32 actor_address);

uint32 sub_800C884C(uint32 actor_address);

uint32 sub_800C8910(uint32 actor_address);

uint32 sub_800C8968(uint32 actor_address);

uint32 sub_800C89B0(uint32 actor_address, XportMemoryRef position_ref, XportMemoryRef rotation_ref, sint32 mode, uint32 context);

sint32 sub_800C8E44(void);

uint32 sub_800C8EC4(uint32 actor_address);

static uint32 sub_800C9080(uint32 actor_address);

static uint32 sub_800C92F8(void);

uint32 sub_800D55E4(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800D6064(uint32 argument, uint32 context);
uint32 sub_800D63E0(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800D65F8(uint32 argument, uint32 context);


static uint32 sub_800CC634(uint32 actor_address, uint32 argument, uint32 vector_count);
uint32 sub_800CC76C(uint32 unused_argument, uint32 argument);

static uint32 sub_800D6B18_s12b(uint32 actor_address, uint32 argument);
uint32 sub_800D6CD0(uint32 argument);
uint32 sub_800DBB54(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800DBBD0(uint32 first_argument, uint32 second_argument);

static uint32 sub_800C7A18(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue);

uint32 sub_800C80EC(uint32 container_address, uint32 point_address, uint32 identifier);
uint32 sub_800C81D0(uint32 container_address, uint32 point_address);

uint32 sub_800C947C(uint32 actor_address);

uint32 sub_800DB668(uint32 actor_address);
uint32 sub_800DC63C(uint32 actor_address);

uint32 sub_800C6378(uint32 actor_address, uint32 second_argument, uint32 first_argument, uint32 columns, uint32 rows);
uint32 sub_800C65B8(uint32 first_argument, uint32 second_argument);

static uint32 sub_800C67D4(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800C6840(uint32 first_argument, uint32 second_argument);

uint32 sub_800C5ED4(uint32 actor_address, uint32 identifier);

uint32 sub_800C5F58(uint32 actor_address, uint32 identifier);

static uint32 sub_800C5F94_s12b(uint32 actor_address);
static uint32 sub_800C61F8(uint32 actor_address);
uint32 sub_800C6064(uint32 actor_address);

uint32 sub_800D7988(uint32 value);

uint32 sub_800D97F0(uint32 indices_address, uint32 output_address, uint32 count, uint32 flags_address);

uint32 sub_800C82FC(uint32 actor_address, uint32 first_argument, uint32 second_argument);

static uint32 sub_800C5C7C_s12b(uint32 actor_address, uint32 identifier);

static uint32 sub_800C83C4_s12b(uint32 actor_address);
uint32 sub_800C7D70(uint32 pose_address, uint32 selector, sint32 identifier, sint32 index, uint32 resource_address);
uint32 sub_800C8454(void);
uint32 sub_800C84EC(uint32 actor_address);


uint32 sub_800C7B18(uint32 actor_address, uint32 pose_address, uint32 selector, uint32 identifier);

uint32 sub_800C7988(uint32 actor_address);

#endif
