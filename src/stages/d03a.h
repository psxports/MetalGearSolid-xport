#ifndef D03A_H
#define D03A_H

#include "../common.h"

uint32 sub_800C877C(uint32 option);
uint32 sub_800C87A0(uint32 option, uint32 default_value);
uint32 sub_800C87E8(uint32 option);
uint32 sub_800C880C(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800C888C(uint32 option, uint32 vector_address);
uint32 sub_800C88BC(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800C896C(void);
uint32 sub_800C89AC(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800C8C6C(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800C9280(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800C8FF4(uint32 actor_address);
uint32 sub_800C93AC(uint32 flags, uint32 duration);
uint32 sub_800C944C(uint32 message_id);
sint32 sub_800C677C(uint32 actor_address, uint32 context);
sint32 sub_800C7134(uint32 actor_address, uint32 argument, uint32 context);
sint32 sub_800C98C8(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800C6AB8(uint32 unused_argument, uint32 script_address);
uint32 sub_800C75D8(uint32 argument, uint32 context);
uint32 sub_800C9B94(uint32 time_value, uint32 enable_value);
uint32 sub_800C9C40(uint32 message_id);
uint32 sub_800C94F8(uint32 actor_address);
uint32 sub_800C70DC(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800C70A4(uint32 actor_address, uint32 incoming_result);
uint32 sub_800C6BD8(uint32 actor_address);
uint32 sub_800C6DB0(uint32 actor_address);
uint32 sub_800C6180(uint32 unused_parameter, uint32 vector_address);

uint32 sub_800CA18C(void);

uint32 sub_800CA28C(void);

uint32 sub_800CA2BC(void);

uint32 sub_800C9D54(void);

static uint32 sub_800C9F34(uint32 actor_address, uint32 red, uint32 green, uint32 blue);

uint32 sub_800CA03C(uint32 red, uint32 green, uint32 blue);

uint32 sub_800CA0EC(void);

uint32 sub_800C81A4(uint32 actor_address, uint32 unused_first, uint32 unused_second);
uint32 sub_800C826C(uint32 first_argument, uint32 second_argument);

static uint32 sub_800C5CB0_d03a(uint32 actor_address);
static uint32 sub_800C5D68(uint32 actor_address);
uint32 sub_800C5A80(uint32 actor_address);

static uint32 sub_800C5E30(uint32 actor_address, uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue);

uint32 sub_800C6074(uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue, uint32 unused_argument);

uint32 sub_800C7DA4(uint32 actor_address, uint32 packet_address);
uint32 sub_800C8418(uint32 actor_address);

uint32 sub_800C830C(uint32 source_address, uint32 value, uint32 mode);


static uint32 sub_800C7390_d03a(uint32 actor_address, uint32 first_word, uint32 second_word, uint32 third_word, uint32 fourth_word, uint32 fifth_word, uint32 sixth_word);
static uint32 sub_800C766C(uint32 first_word, uint32 second_word, uint32 third_word, uint32 fourth_word, uint32 fifth_word, uint32 sixth_word);

#endif
