#ifndef D01A_H
#define D01A_H

#include "../common.h"

uint32 sub_800D08E8(uint32 option);
void sub_800CA138(uint32 value);
uint32 sub_800CEB68(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800CF754(uint32 argument, uint32 context);
uint32 sub_800D1C8C(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800D1EF0(uint32 argument, uint32 context);
uint32 sub_800D090C(uint32 option, uint32 default_value);
uint32 sub_800D0954(uint32 option);
uint32 sub_800D0978(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800D09F8(uint32 option, uint32 vector_address);
uint32 sub_800D0DD8(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
uint32 sub_800D0A28(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800D0B18(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800D03A0(uint32 actor_address);
sint32 sub_800D062C(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800D0758(uint32 flags, uint32 duration);
uint32 sub_800D07F8(uint32 message_id);
uint32 sub_800D17FC(uint32 time_value, uint32 enable_value);
uint32 sub_800D18A8(uint32 message_id);
uint32 sub_800CD09C(uint32 actor_address);
uint32 sub_800CD1B8(uint32 actor_address);
sint32 sub_800D1530(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800D1160(uint32 actor_address);
uint32 sub_800C6D94(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800CDBD8(uint32 unused_parameter, uint32 vector_address);

uint32 sub_800CA2C0(uint32 vector_address, uint32 flags);

uint32 sub_800CA388(void);

uint32 sub_800CA31C(void);

uint32 sub_800CA158(void);

static uint32 sub_800CA3E8(void);

uint32 sub_800CA6E0(uint32 *output);

static uint32 sub_800CA734(uint32 *output);

uint32 sub_800CA790(uint32 *output);

sint32 sub_800CA6A0(sint32 divisor);

uint32 sub_800CDEBC(uint32 actor_address, uint32 row, uint32 phase, uint32 slot);

uint32 sub_800CEA7C(uint32 actor_address, uint32 row, uint32 phase, uint32 direction);

uint32 sub_800CE3C4(uint32 actor_address);

uint32 sub_800CCFA8(uint32 packet_address, uint8 color);

sint32 sub_800CD24C(uint32 actor_address, uint32 context);

uint32 sub_800CD338(uint32 argument, uint32 context);

uint32 sub_800CC2B8(uint32 unused_argument, uint32 output_address);

static uint32 sub_800C6DEC(uint32 actor_address, uint32 argument, uint32 vector_count);
uint32 sub_800C6ED0(uint32 unused_argument, uint32 argument);

uint32 sub_800CB334(uint32 actor_address, uint32 record_address);
uint32 sub_800CBC8C(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800CC15C(uint32 first_argument, uint32 second_argument);

uint32 sub_800CB97C(void);

static uint32 sub_800CD43C_d01a(uint32 actor_address);
uint32 sub_800CD66C(uint32 actor_address);
uint32 sub_800CD724(uint32 actor_address);

static uint32 sub_800CF988_d01a(uint32 packets_address, uint32 actor_address, uint32 enabled, uint32 side, uint32 mode, uint32 count);
static uint32 sub_800D00DC(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument);

static uint32 sub_800D01F8_d01a(uint32 first_argument, uint32 second_argument, uint32 third_argument);

uint32 sub_800D02A8(uint32 saved_argument);

static uint32 sub_800D32E4(uint32 first_argument, uint32 second_argument, uint32 third_argument, uint32 fourth_argument);
uint32 sub_800D313C(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument, uint32 fourth_argument);

uint32 sub_800CD7EC(uint32 actor_address, uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue);

uint32 sub_800CDA30(uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue, uint32 unused_argument);

void sub_800CAD58(uint32 target_value, uint32 record_address);

static uint32 sub_800CABA4_d01a(uint32 record_address);
uint32 sub_800CA54C(void);
uint32 sub_800CA7F8(uint32 selected_sound);
uint32 sub_800CAABC(uint32 actor_address);

uint32 sub_800CF7E8(void);
uint32 sub_800CFF40(uint32 actor_address);

uint32 sub_800D3AE8(uint32 packet_address);

uint32 sub_800CA8B8(void);
uint32 sub_800CB8F4(uint32 actor_address);

#endif
