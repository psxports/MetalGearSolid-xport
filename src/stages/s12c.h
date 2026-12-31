#ifndef S12C_H
#define S12C_H

#include "../common.h"

uint32 sub_800D6FBC(uint32 option);
uint32 sub_800D6FE0(uint32 option, uint32 default_value);
uint32 sub_800D7028(uint32 option);
uint32 sub_800D704C(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800D70CC(uint32 option, uint32 vector_address);
uint32 sub_800D70FC(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800D71EC(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800D74AC(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800DA084(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800D9DF8(uint32 actor_address);
uint32 sub_800DA1B0(uint32 flags, uint32 duration);
uint32 sub_800DA250(uint32 message_id);
sint32 sub_800DAF0C(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800DB1D8(uint32 time_value, uint32 enable_value);
uint32 sub_800DB284(uint32 message_id);
uint32 sub_800DAB3C(uint32 actor_address);
uint32 sub_800C9560(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800CC5D0(uint32 unused_parameter, uint32 vector_address);

uint32 sub_800DB3B0(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DB4C0(uint32 argument, uint32 context);

uint32 sub_800DBAC8(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DBB3C(uint32 argument, uint32 context);

uint32 sub_800DB938(uint32 actor_address);

uint32 sub_800DBE84(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DBF54(uint32 argument, uint32 context);

uint32 sub_800DBCD4(uint32 actor_address);

uint32 sub_800DBDD0(uint32 actor_address);

uint32 sub_800DBD58(uint32 actor_address);

uint32 sub_800DA7B8(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DA838(uint32 argument, uint32 context);

uint32 sub_800DA8CC(uint32 incoming_result);

uint32 sub_800D6E08(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D6EE4(uint32 argument, uint32 context);

uint32 sub_800D7834(uint32 start, uint32 extent);

uint32 sub_800C8DF8(uint32 actor_address);

uint32 sub_800CB290(uint32 actor_address);

uint32 sub_800CB37C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CADB0(uint32 actor_address);

uint32 sub_800CB5B0(uint32 argument, uint32 context);

uint32 sub_800C870C(uint32 actor_address);

uint32 sub_800C8840(uint32 actor_address);

uint32 sub_800C8904(uint32 actor_address);

uint32 sub_800C895C(uint32 actor_address);

uint32 sub_800C89A4(uint32 actor_address, XportMemoryRef position_ref, XportMemoryRef rotation_ref, sint32 mode, uint32 context);

static sint32 sub_800C8E38(void);

static uint32 sub_800C8EB8(uint32 actor_address);

uint32 sub_800C9074(uint32 actor_address);

uint32 sub_800C92EC(void);

static uint32 sub_800D65EC(uint32 argument, uint32 context);
uint32 sub_800D55D8(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800D6058(uint32 argument, uint32 context);
uint32 sub_800D63D4(uint32 actor_address, uint32 argument, uint32 context);


uint32 sub_800CC628(uint32 actor_address, uint32 argument, uint32 vector_count);
uint32 sub_800CC760(uint32 unused_argument, uint32 argument);

static uint32 sub_800D6B0C_s12c(uint32 actor_address, uint32 argument);
static uint32 sub_800DB81C_s12c(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800D6CC4(uint32 argument);
uint32 sub_800DB898(uint32 first_argument, uint32 second_argument);

uint32 sub_800C7A0C(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue);

uint32 sub_800C80E0(uint32 container_address, uint32 point_address, uint32 identifier);
uint32 sub_800C81C4(uint32 container_address, uint32 point_address);

uint32 sub_800C9470(uint32 actor_address);

uint32 sub_800DB330(uint32 actor_address);

uint32 sub_800C636C(uint32 actor_address, uint32 second_argument, uint32 first_argument, uint32 columns, uint32 rows);
uint32 sub_800C65AC(uint32 first_argument, uint32 second_argument);

uint32 sub_800C67C8(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800C6834(uint32 first_argument, uint32 second_argument);

uint32 sub_800C5EC8(uint32 actor_address, uint32 identifier);

uint32 sub_800C5F4C(uint32 actor_address, uint32 identifier);

static uint32 sub_800C5F88_s12c(uint32 actor_address);
uint32 sub_800C6058(uint32 actor_address);
uint32 sub_800C61EC(uint32 actor_address);

uint32 sub_800D797C(uint32 value);

static uint32 sub_800D97E4(uint32 indices_address, uint32 output_address, uint32 count, uint32 flags_address);

uint32 sub_800C82F0(uint32 actor_address, uint32 first_argument, uint32 second_argument);

static uint32 sub_800C83B8_s12c(uint32 actor_address);
uint32 sub_800C7D64(uint32 pose_address, uint32 selector, sint32 identifier, sint32 index, uint32 resource_address);
uint32 sub_800C8448(void);
uint32 sub_800C84E0(uint32 actor_address);


uint32 sub_800C7B0C(uint32 actor_address, uint32 pose_address, uint32 selector, uint32 identifier);

uint32 sub_800C797C(uint32 actor_address);

#endif
