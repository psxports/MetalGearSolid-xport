#ifndef S20A_H
#define S20A_H

#include "../common.h"

uint32 sub_800CA2A8(uint32 option);
uint32 sub_800CA2CC(uint32 option, uint32 default_value);
uint32 sub_800CA314(uint32 option);
uint32 sub_800CA338(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800CA3B8(uint32 option, uint32 vector_address);
uint32 sub_800CA3E8(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800CA4D8(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800CA798(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800C9FEC(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800C9D60(uint32 actor_address);
uint32 sub_800CA118(uint32 flags, uint32 duration);
uint32 sub_800CA1B8(uint32 message_id);
sint32 sub_800CAEF0(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800CB1BC(uint32 time_value, uint32 enable_value);
uint32 sub_800CB268(uint32 message_id);
uint32 sub_800CAB20(uint32 actor_address);
uint32 sub_800C785C(uint32 unused_parameter, uint32 vector_address);
sint32 sub_800C78B4(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800C7D58(uint32 argument, uint32 context);
uint32 sub_800C7824(uint32 actor_address, uint32 incoming_result);
uint32 sub_800C7358(uint32 actor_address);

uint32 sub_800CB64C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CB8B0(uint32 argument, uint32 context);

uint32 sub_800CBDE4(void);

uint32 sub_800CBEE4(void);

uint32 sub_800CBF14(void);

uint32 sub_800CB9AC(void);

uint32 sub_800CBB8C(uint32 actor_address, uint32 red, uint32 green, uint32 blue);

uint32 sub_800CBC94(uint32 red, uint32 green, uint32 blue);

uint32 sub_800CBD44(void);

uint32 sub_800C66F8(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue);

static uint32 sub_800C6BBC_s20a(uint32 actor_address);
static uint32 sub_800C6DEC_s20a(uint32 actor_address);
uint32 sub_800C6EA4(uint32 actor_address);

static uint32 sub_800C86C4_s20a(uint32 packets_address, uint32 actor_address, uint32 enabled, uint32 side, uint32 mode, uint32 count);
uint32 sub_800C8E18(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument);

uint32 sub_800C8F34(uint32 first_argument, uint32 second_argument, uint32 third_argument);

uint32 sub_800C8FE4(uint32 saved_argument);

uint32 sub_800C6F6C(uint32 actor_address, uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue);

uint32 sub_800C71B0(uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue, uint32 unused_argument);

static uint32 sub_800C8524_s20a(void);
uint32 sub_800C8C7C(uint32 actor_address);

static uint32 sub_800CCE7C_s20a(uint32 packet_address);

static uint32 sub_800C7DEC_s20a(uint32 first_word, uint32 second_word, uint32 third_word, uint32 fourth_word, uint32 fifth_word, uint32 sixth_word);
uint32 sub_800C7B10(uint32 actor_address, uint32 first_word, uint32 second_word, uint32 third_word, uint32 fourth_word, uint32 fifth_word, uint32 sixth_word);

#endif
