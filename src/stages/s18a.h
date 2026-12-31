#ifndef S18A_H
#define S18A_H

#include "../common.h"

uint32 sub_800E4878(uint32 option);
uint32 sub_800E489C(uint32 option, uint32 default_value);
uint32 sub_800E48E4(uint32 option);
uint32 sub_800E4908(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800E4988(uint32 option, uint32 vector_address);
uint32 sub_800C9858(void);
uint32 sub_800E49B8(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800E4AA8(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800E4D68(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800E45BC(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800E4330(uint32 actor_address);
uint32 sub_800E46E8(uint32 flags, uint32 duration);
uint32 sub_800E4788(uint32 message_id);
sint32 sub_800E54C0(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800E578C(uint32 time_value, uint32 enable_value);
uint32 sub_800E5838(uint32 message_id);
uint32 sub_800E50F0(uint32 actor_address);
uint32 sub_800E2A38(uint32 unused_parameter, uint32 vector_address);

uint32 sub_800C9868(uint32 value, uint32 incoming_result);

uint32 sub_800D5B08(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D5DE8(uint32 argument, uint32 context);

uint32 sub_800D5FE0(uint32 actor_address, uint32 controller, uint32 output_address);

uint32 sub_800D60E8(uint32 argument, uint32 context);

uint32 sub_800C711C(uint32 actor_address);

uint32 sub_800C6A30(uint32 actor_address);

uint32 sub_800C6B64(uint32 actor_address);

uint32 sub_800C6C28(uint32 actor_address);

uint32 sub_800C6C80(uint32 actor_address);

uint32 sub_800C6CC8(uint32 actor_address, XportMemoryRef position_ref, XportMemoryRef rotation_ref, sint32 mode, uint32 context);

sint32 sub_800C715C(void);

uint32 sub_800C71DC(uint32 actor_address);

uint32 sub_800C7398(uint32 actor_address);

uint32 sub_800C7610(void);

uint32 sub_800E5D84(void);

uint32 sub_800E5E84(void);

uint32 sub_800E5EB4(void);

uint32 sub_800E594C(void);

uint32 sub_800E5B2C(uint32 actor_address, uint32 red, uint32 green, uint32 blue);

uint32 sub_800E5C34(uint32 red, uint32 green, uint32 blue);

uint32 sub_800E5CE4(void);

uint32 sub_800D7EF8(uint32 actor_address);

uint32 sub_800D7F98(uint32 actor_address);

static uint32 sub_800D71A4(uint32 actor_address);

uint32 sub_800D733C(uint32 actor_address);

uint32 sub_800D7F48(uint32 actor_address);

uint32 sub_800D7D2C(uint32 actor_address);

uint32 sub_800D7C10(uint32 actor_address);

uint32 sub_800D7928(uint32 actor_address);

uint32 sub_800D7C64(uint32 actor_address);

uint32 sub_800D7AE8(uint32 actor_address);

uint32 sub_800D7638(uint32 actor_address);

uint32 sub_800D78BC(uint32 actor_address);

uint32 sub_800D77F8(uint32 actor_address, uint32 voice_command);

sint32 sub_800D3A08(uint32 actor_address, uint32 context);
uint32 sub_800D3AC4(uint32 unused_argument, uint32 script_address);

uint32 sub_800D72CC(uint32 actor_address);

uint32 sub_800C8B7C(uint32 unused_argument, uint32 output_address);
uint32 sub_800D4FEC(uint32 unused_argument, uint32 output_address);

uint32 sub_800C8AA8(uint32 unused_argument, uint32 output_address);
uint32 sub_800D50A4(uint32 unused_argument, uint32 output_address);

static uint32 sub_800D451C(uint32 argument);
uint32 sub_800D4384(uint32 actor_address, uint32 argument);

uint32 sub_800D6284(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue);

uint32 sub_800D5E7C(uint32 actor_address);
uint32 sub_800D6E7C(uint32 flags);

static uint32 sub_800D1A20_s18a(uint32 actor_address);
static uint32 sub_800D1E14(uint32 actor_address);
static uint32 sub_800D21B8(uint32 actor_address);
static uint32 sub_800D4F48_s18a(uint32 actor_address);
uint32 sub_800D1A70(uint32 actor_address);
uint32 sub_800D1DC4(uint32 actor_address);
uint32 sub_800D1E64(uint32 actor_address);
uint32 sub_800D1F40(uint32 actor_address);
uint32 sub_800D2050(uint32 actor_address);
uint32 sub_800D20A0(uint32 actor_address);
uint32 sub_800D22D8(uint32 actor_address);
uint32 sub_800D2328(uint32 actor_address);
uint32 sub_800D24EC(uint32 actor_address);
uint32 sub_800D253C(uint32 actor_address);
uint32 sub_800D25D4(uint32 actor_address);
uint32 sub_800D66CC(uint32 actor_address, uint32 identifier);
uint32 sub_800D6AE0(uint32 actor_address);

uint32 sub_800E2650(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800E28AC(uint32 first_argument, uint32 second_argument);


uint32 sub_800E3918(uint32 packets_address, uint32 actor_address, uint32 enabled, uint32 side, uint32 mode, uint32 count);
uint32 sub_800E406C(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument);

static uint32 sub_800E4188(uint32 first_argument, uint32 second_argument, uint32 third_argument);

uint32 sub_800E4238(uint32 saved_argument);

uint32 sub_800E3778(void);
uint32 sub_800E3ED0(uint32 actor_address);

uint32 sub_800E5F28(uint32 packet_address);

#endif
