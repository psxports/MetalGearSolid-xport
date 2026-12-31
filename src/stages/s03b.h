#ifndef S03B_H
#define S03B_H

#include "../common.h"

uint32 sub_800D3AF0(uint32 option);
uint32 sub_800D3B14(uint32 option, uint32 default_value);
uint32 sub_800D3B5C(uint32 option);
uint32 sub_800D3B80(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800D3C00(uint32 option, uint32 vector_address);
uint32 sub_800CC634(void);
uint32 sub_800D3C30(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800D3D20(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800D3FE0(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800D3834(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800D35A8(uint32 actor_address);
uint32 sub_800D3960(uint32 flags, uint32 duration);
uint32 sub_800D3A00(uint32 message_id);
sint32 sub_800D4F94(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800D5260(uint32 time_value, uint32 enable_value);
uint32 sub_800D530C(uint32 message_id);
uint32 sub_800D4BC4(uint32 actor_address);
uint32 sub_800D11FC(uint32 unused_parameter, uint32 vector_address);

uint32 sub_800CEE28(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CF108(uint32 argument, uint32 context);

uint32 sub_800CF300(uint32 actor_address, uint32 controller, uint32 output_address);

uint32 sub_800CF408(uint32 argument, uint32 context);

uint32 sub_800D56F0(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D5954(uint32 argument, uint32 context);

uint32 sub_800D4368(uint32 record_address, uint32 x, uint32 y, uint32 first_texture, uint32 second_texture);

uint32 sub_800D4828(uint32 actor_address, uint32 unused_argument, uint32 unused_context);

uint32 sub_800D494C(uint32 argument, uint32 context);

uint32 sub_800D454C(uint32 ordering_table, uint32 record_address);

uint32 sub_800D473C(uint32 actor_address);

uint32 sub_800D49E0(uint32 actor_address);

uint32 sub_800D4A78(uint32 x, uint32 y, uint32 delay, uint32 duration, uint32 first_texture, uint32 second_texture);

uint32 sub_800D4B9C(uint32 x, uint32 y, uint32 delay, uint32 duration, uint32 texture);

uint32 sub_800D22B8(uint32 actor_address);

uint32 sub_800D2388(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D2730(uint32 argument, uint32 context);

uint32 sub_800D1300(uint32 actor_address, uint32 packet_address, uint32 count, uint32 texture_address, uint32 incoming_result);

uint32 sub_800D13C0(uint32 actor_address, uint32 first_address, uint32 second_address);

uint32 sub_800D15A0(uint32 actor_address);

uint32 sub_800C9D40(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800C9E4C(uint32 argument, uint32 context);

uint32 sub_800C6E50(uint32 actor_address);

uint32 sub_800C7284(uint32 actor_address);

uint32 sub_800C72A4(uint32 actor_address);

uint32 sub_800D2590(uint32 actor_address, uint32 position_address, uint32 direction_address, uint32 parameter);

uint32 sub_800D2898(uint32 position_address, uint32 direction_address, uint32 parameter);

uint32 sub_800CBF2C(uint32 destination_address, uint32 incoming_result);

uint32 sub_800D5E88(void);

uint32 sub_800D5F88(void);

uint32 sub_800D5FB8(void);

uint32 sub_800D5A50(void);

uint32 sub_800D5C30(uint32 actor_address, uint32 red, uint32 green, uint32 blue);

uint32 sub_800D5D38(uint32 red, uint32 green, uint32 blue);

static uint32 sub_800D5DE8(void);

uint32 sub_800D10BC(uint32 actor_address);

uint32 sub_800D115C(uint32 actor_address);

uint32 sub_800D04C4(uint32 actor_address);

uint32 sub_800D065C(uint32 actor_address);

uint32 sub_800D110C(uint32 actor_address);

uint32 sub_800D0EF0(uint32 actor_address);

uint32 sub_800D0DD4(uint32 actor_address);

uint32 sub_800D0AEC(uint32 actor_address);

static uint32 sub_800D0E28(uint32 actor_address);

uint32 sub_800D0CAC(uint32 actor_address);

uint32 sub_800D07FC(uint32 actor_address);

uint32 sub_800D0A80(uint32 actor_address);

uint32 sub_800D09BC(uint32 actor_address, uint32 voice_command);

uint32 sub_800D05EC(uint32 actor_address);

uint32 sub_800C6A4C(uint32 actor_address);

uint32 sub_800CE30C(uint32 unused_argument, uint32 output_address);
uint32 sub_800CE368(uint32 unused_argument, uint32 output_address);

static uint32 sub_800CE3C4(uint32 unused_argument, uint32 output_address);

uint32 sub_800CF5A4(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue);

uint32 sub_800CF19C(uint32 actor_address);
uint32 sub_800D019C(uint32 flags);

static uint32 sub_800CFE00(uint32 actor_address);
uint32 sub_800CE268(uint32 actor_address);
uint32 sub_800CF9EC(uint32 actor_address, uint32 identifier);

uint32 sub_800C6328(uint32 actor_address, uint32 second_argument, uint32 first_argument, uint32 columns, uint32 rows);
uint32 sub_800C6568(uint32 first_argument, uint32 second_argument);

uint32 sub_800C9714(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800C9A18(uint32 first_argument, uint32 second_argument);
uint32 sub_800CBF3C(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800CC210(uint32 first_argument, uint32 second_argument);
uint32 sub_800CCF14(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800CD038(uint32 first_argument, uint32 second_argument);

uint32 sub_800C5E84(uint32 actor_address, uint32 identifier);

uint32 sub_800C5F08(uint32 actor_address, uint32 identifier);

uint32 sub_800C5F44(uint32 actor_address);
uint32 sub_800C6014(uint32 actor_address);
uint32 sub_800C61A8(uint32 actor_address);


static uint32 sub_800C5C2C_s03b(uint32 actor_address, uint32 identifier);

uint32 sub_800CDA50(uint32 actor_address);
uint32 sub_800CDC80(uint32 actor_address);
uint32 sub_800CDD38(uint32 actor_address);

uint32 sub_800D2B90(uint32 packets_address, uint32 actor_address, uint32 enabled, uint32 side, uint32 mode, uint32 count);
uint32 sub_800D32E4(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument);

static uint32 sub_800D3400(uint32 first_argument, uint32 second_argument, uint32 third_argument);

static uint32 sub_800D34B0_s03b(uint32 saved_argument);

static uint32 sub_800D293C(uint32 first_argument, uint32 second_argument, uint32 third_argument, uint32 fourth_argument);
uint32 sub_800D265C(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument, uint32 fourth_argument);

uint32 sub_800CDE00(uint32 actor_address, uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue);

uint32 sub_800CE044(uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue, uint32 unused_argument);

uint32 sub_800D29F0(void);
uint32 sub_800D3148(uint32 actor_address);

uint32 sub_800D604C(uint32 packet_address);

uint32 sub_800D241C(uint32 actor_address, uint32 first_word, uint32 second_word, uint32 third_word, uint32 fourth_word, uint32 fifth_word, uint32 sixth_word);
uint32 sub_800D27C4(uint32 first_word, uint32 second_word, uint32 third_word, uint32 fourth_word, uint32 fifth_word, uint32 sixth_word);

#endif
