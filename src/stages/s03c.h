#ifndef S03C_H
#define S03C_H

#include "../common.h"

uint32 sub_800D810C(uint32 option);
uint32 sub_800D8130(uint32 option, uint32 default_value);
uint32 sub_800D8178(uint32 option);
uint32 sub_800D819C(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800D821C(uint32 option, uint32 vector_address);
uint32 sub_800D824C(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800D82FC(void);
uint32 sub_800D833C(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800D85FC(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800D8C10(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800D8984(uint32 actor_address);
uint32 sub_800D8D3C(uint32 flags, uint32 duration);
uint32 sub_800D8DDC(uint32 message_id);
sint32 sub_800D9258(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800D9524(uint32 time_value, uint32 enable_value);
uint32 sub_800D95D0(uint32 message_id);
uint32 sub_800D8E88(uint32 actor_address);
uint32 sub_800D20E8(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800D2CA4(uint32 unused_parameter, uint32 vector_address);

uint32 sub_800D1F4C(uint32 actor_address, uint32 controller, uint32 output_address);

uint32 sub_800D2054(uint32 argument, uint32 context);

uint32 sub_800D96FC(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D980C(uint32 argument, uint32 context);

uint32 sub_800D9BD8(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D9E3C(uint32 argument, uint32 context);

uint32 sub_800D6DD8(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D6FD8(uint32 argument, uint32 context);

uint32 sub_800C67C4(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800C68D0(uint32 argument, uint32 context);

uint32 sub_800D1880(uint32 actor_address);

uint32 sub_800C73E0(uint32 destination_address, uint16 first_component, uint16 second_component, uint32 descriptor, uint32 incoming_result);

uint32 sub_800D49D4(uint32 actor_address);

uint32 sub_800D4AC0(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D44F4(uint32 actor_address);

uint32 sub_800D4CF4(uint32 argument, uint32 context);

sint32 sub_800D18C0(void);

static uint32 sub_800D1940(uint32 actor_address);

uint32 sub_800D1AFC(uint32 actor_address);

uint32 sub_800D1D74(void);

uint32 sub_800DA370(void);

uint32 sub_800DA470(void);

uint32 sub_800DA4A0(void);

uint32 sub_800D9F38(void);

uint32 sub_800DA118(uint32 actor_address, uint32 red, uint32 green, uint32 blue);

uint32 sub_800DA220(uint32 red, uint32 green, uint32 blue);

uint32 sub_800DA2D0(void);

sint32 sub_800D26E4(uint32 actor_address, uint32 context);
sint32 sub_800D6C88(uint32 actor_address, uint32 context);
uint32 sub_800D2A20(uint32 unused_argument, uint32 script_address);
uint32 sub_800D6F54(uint32 unused_argument, uint32 script_address);

uint32 sub_800C6D70(uint32 actor_address);
uint32 sub_800C6EFC(uint32 actor_address);
void sub_800C6F10(uint32 actor_address, uint32 index);

uint32 sub_800D74F8(uint32 actor_address, uint32 argument);
uint32 sub_800D76B0(uint32 argument);
uint32 sub_800D7B34(uint32 actor_address, uint32 unused_first, uint32 unused_second);
uint32 sub_800D7BFC(uint32 first_argument, uint32 second_argument);

uint32 sub_800D1DE8(uint32 actor_address);

uint32 sub_800D2BB4(uint32 actor_address);

uint32 sub_800D967C(uint32 actor_address);

uint32 sub_800C6358(uint32 actor_address, uint32 second_argument, uint32 first_argument, uint32 columns, uint32 rows);
uint32 sub_800C6598(uint32 first_argument, uint32 second_argument);

static uint32 sub_800CD190_s03c(uint32 actor_address, uint32 first_argument, uint32 second_argument);
static uint32 sub_800CEBD8(uint32 first_argument, uint32 second_argument);
static uint32 sub_800CF440_s03c(uint32 actor_address, uint32 first_argument, uint32 second_argument);
static uint32 sub_800D0724(uint32 first_argument, uint32 second_argument);
uint32 sub_800CD364(uint32 first_argument, uint32 second_argument);
uint32 sub_800CE948(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800CF5BC(uint32 first_argument, uint32 second_argument);
uint32 sub_800D0104(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800D0228(uint32 first_argument, uint32 second_argument);
uint32 sub_800D05C0(uint32 actor_address, uint32 first_argument, uint32 second_argument);

uint32 sub_800C5EB4(uint32 actor_address, uint32 identifier);

uint32 sub_800C5F38(uint32 actor_address, uint32 identifier);

uint32 sub_800C5F74(uint32 actor_address);
uint32 sub_800C6044(uint32 actor_address);
uint32 sub_800C61D8(uint32 actor_address);


uint32 sub_800C5C5C(uint32 actor_address, uint32 identifier);

static uint32 sub_800D1100_s03c(uint32 actor_address);
static uint32 sub_800D13E8(uint32 actor_address);
uint32 sub_800D1330(uint32 actor_address);

static uint32 sub_800D67E8(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument);
uint32 sub_800D6094(uint32 packets_address, uint32 actor_address, uint32 enabled, uint32 side, uint32 mode, uint32 count);

uint32 sub_800D6904(uint32 first_argument, uint32 second_argument, uint32 third_argument);

uint32 sub_800D69B4(uint32 saved_argument);

uint32 sub_800D14B0(uint32 actor_address, uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue);

uint32 sub_800D16F4(uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue, uint32 unused_argument);

static uint32 sub_800D7DA8(uint32 actor_address);
uint32 sub_800D7734(uint32 actor_address, uint32 packet_address);

uint32 sub_800D7C9C(uint32 source_address, uint32 value, uint32 mode);


uint32 sub_800D5EF4(void);
uint32 sub_800D664C(uint32 actor_address);

uint32 sub_800DA534(uint32 packet_address);

#endif
