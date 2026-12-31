#ifndef S08C_H
#define S08C_H

#include "../common.h"

uint32 sub_800D13A4(uint32 option);
uint32 sub_800D13C8(uint32 option, uint32 default_value);
uint32 sub_800D1410(uint32 option);
uint32 sub_800D1434(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800D14B4(uint32 option, uint32 vector_address);
uint32 sub_800D14E4(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800D1594(void);
uint32 sub_800D15D4(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800D1894(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800D1EA8(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800D1C1C(uint32 actor_address);
uint32 sub_800D1FD4(uint32 flags, uint32 duration);
uint32 sub_800D2074(uint32 message_id);
sint32 sub_800D24F0(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800D27BC(uint32 time_value, uint32 enable_value);
uint32 sub_800D2868(uint32 message_id);
uint32 sub_800D2120(uint32 actor_address);
uint32 sub_800CC390(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800CDA74(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800CE674(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800CFE68(uint32 unused_parameter, uint32 vector_address);

uint32 sub_800C8C60(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800C8F40(uint32 argument, uint32 context);

static uint32 sub_800C9138(uint32 actor_address, uint32 controller, uint32 output_address);

uint32 sub_800C9240(uint32 argument, uint32 context);

uint32 sub_800D2EA4(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D2FB4(uint32 argument, uint32 context);

uint32 sub_800D3380(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D35E4(uint32 argument, uint32 context);

uint32 sub_800D3F70(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D4040(uint32 argument, uint32 context);

uint32 sub_800D3DC0(uint32 actor_address);

uint32 sub_800D3EBC(uint32 actor_address);

uint32 sub_800D3E44(uint32 actor_address);

uint32 sub_800CF730(uint32 actor_address);

uint32 sub_800CF800(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CFBA8(uint32 argument, uint32 context);

uint32 sub_800CE778(uint32 actor_address, uint32 packet_address, uint32 count, uint32 texture_address, uint32 incoming_result);

uint32 sub_800CE838(uint32 actor_address, uint32 first_address, uint32 second_address);

uint32 sub_800CEA18(uint32 actor_address);

uint32 sub_800CB60C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CB718(uint32 argument, uint32 context);

uint32 sub_800C7318(uint32 actor_address);

uint32 sub_800CDE28(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CDEA8(uint32 argument, uint32 context);

uint32 sub_800CFA08(uint32 actor_address, uint32 position_address, uint32 direction_address, uint32 parameter);

uint32 sub_800CFD10(uint32 position_address, uint32 direction_address, uint32 parameter);

static sint32 sub_800C7358(void);

uint32 sub_800C73D8(uint32 actor_address);

uint32 sub_800C7594(uint32 actor_address);

uint32 sub_800C780C(void);

uint32 sub_800D3B18(void);

uint32 sub_800D3C18(void);

uint32 sub_800D3C48(void);

static uint32 sub_800D36E0(void);

uint32 sub_800D38C0(uint32 actor_address, uint32 red, uint32 green, uint32 blue);

static uint32 sub_800D39C8(uint32 red, uint32 green, uint32 blue);

uint32 sub_800D3A78(void);

static uint32 sub_800CB050(uint32 actor_address);

uint32 sub_800CB0F0(uint32 actor_address);

static uint32 sub_800CA2FC(uint32 actor_address);

uint32 sub_800CA494(uint32 actor_address);

static uint32 sub_800CB0A0(uint32 actor_address);

uint32 sub_800CAE84(uint32 actor_address);

uint32 sub_800CAD68(uint32 actor_address);

uint32 sub_800CAA80(uint32 actor_address);

static uint32 sub_800CADBC(uint32 actor_address);

uint32 sub_800CAC40(uint32 actor_address);

static uint32 sub_800CA790(uint32 actor_address);

uint32 sub_800CAA14(uint32 actor_address);

uint32 sub_800CA950(uint32 actor_address, uint32 voice_command);

sint32 sub_800CC478(uint32 actor_address, uint32 context);
sint32 sub_800CFFD4(uint32 actor_address, uint32 context);
uint32 sub_800CC7F4(uint32 unused_argument, uint32 script_address);
uint32 sub_800D0280(uint32 unused_argument, uint32 script_address);

uint32 sub_800CA424(uint32 actor_address);

uint32 sub_800C8144(uint32 unused_argument, uint32 output_address);
uint32 sub_800C81A0(uint32 unused_argument, uint32 output_address);

uint32 sub_800C81FC(uint32 unused_argument, uint32 output_address);

static uint32 sub_800D2CB4_s08c(uint32 actor_address, uint32 first_argument, uint32 second_argument);
static uint32 sub_800D2D84(uint32 first_argument, uint32 second_argument);
uint32 sub_800D0790(uint32 actor_address, uint32 argument);
uint32 sub_800D0948(uint32 argument);
uint32 sub_800D0DCC(uint32 actor_address, uint32 unused_first, uint32 unused_second);
uint32 sub_800D0E94(uint32 first_argument, uint32 second_argument);

uint32 sub_800C93DC(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue);

static uint32 sub_800C9FD4(uint32 flags);
uint32 sub_800C8FD4(uint32 actor_address);

uint32 sub_800C80A0(uint32 actor_address);
uint32 sub_800C9824(uint32 actor_address, uint32 identifier);
uint32 sub_800C9C38(uint32 actor_address);

static uint32 sub_800CBF48(uint32 first_packet, uint32 second_packet, uint32 count, uint32 texture_address, uint32 mode);

uint32 sub_800D2E24(uint32 actor_address);

static uint32 sub_800C6898(uint32 first_argument, uint32 second_argument);
uint32 sub_800C6658(uint32 actor_address, uint32 second_argument, uint32 first_argument, uint32 columns, uint32 rows);

uint32 sub_800C61B4(uint32 actor_address, uint32 identifier);

uint32 sub_800C6238(uint32 actor_address, uint32 identifier);

uint32 sub_800C6274(uint32 actor_address);
uint32 sub_800C6344(uint32 actor_address);
uint32 sub_800C64D8(uint32 actor_address);

static uint32 sub_800C7944(uint32 actor_address);


uint32 sub_800C5F5C(uint32 actor_address, uint32 identifier);

uint32 sub_800C6B98(uint32 actor_address);
uint32 sub_800C6DC8(uint32 actor_address);
uint32 sub_800C6E80(uint32 actor_address);

static uint32 sub_800CD7B0(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument);
uint32 sub_800CD05C(uint32 packets_address, uint32 actor_address, uint32 enabled, uint32 side, uint32 mode, uint32 count);

static uint32 sub_800CD8CC(uint32 first_argument, uint32 second_argument, uint32 third_argument);

uint32 sub_800CD97C(uint32 saved_argument);

uint32 sub_800CC270(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument, uint32 fourth_argument);
uint32 sub_800CC2DC(uint32 first_argument, uint32 second_argument, uint32 third_argument, uint32 fourth_argument);
uint32 sub_800CFAD4(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument, uint32 fourth_argument);
uint32 sub_800CFDB4(uint32 first_argument, uint32 second_argument, uint32 third_argument, uint32 fourth_argument);

uint32 sub_800C6F48(uint32 actor_address, uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue);

uint32 sub_800C718C(uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue, uint32 unused_argument);

uint32 sub_800D09CC(uint32 actor_address, uint32 packet_address);
uint32 sub_800D1040(uint32 actor_address);

uint32 sub_800D0F34(uint32 source_address, uint32 value, uint32 mode);


uint32 sub_800CCEBC(void);
uint32 sub_800CD614(uint32 actor_address);

uint32 sub_800D40F4(uint32 packet_address);

uint32 sub_800CF894(uint32 actor_address, uint32 first_word, uint32 second_word, uint32 third_word, uint32 fourth_word, uint32 fifth_word, uint32 sixth_word);
uint32 sub_800CFC3C(uint32 first_word, uint32 second_word, uint32 third_word, uint32 fourth_word, uint32 fifth_word, uint32 sixth_word);

#endif
