#ifndef S08CR_H
#define S08CR_H

#include "../common.h"

uint32 sub_800D0D30(uint32 option);
uint32 sub_800D0D54(uint32 option, uint32 default_value);
uint32 sub_800D0D9C(uint32 option);
uint32 sub_800D0DC0(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800D0E40(uint32 option, uint32 vector_address);
uint32 sub_800D0E70(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800D0F20(void);
uint32 sub_800D0F60(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800D1220(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800D1834(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800D15A8(uint32 actor_address);
uint32 sub_800D1960(uint32 flags, uint32 duration);
uint32 sub_800D1A00(uint32 message_id);
sint32 sub_800D1E7C(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800D2148(uint32 time_value, uint32 enable_value);
uint32 sub_800D21F4(uint32 message_id);
uint32 sub_800D1AAC(uint32 actor_address);
uint32 sub_800CC360(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800CD400(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800CE000(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800CF7F4(uint32 unused_parameter, uint32 vector_address);

uint32 sub_800C8C30(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800C8F10(uint32 argument, uint32 context);

uint32 sub_800C9108(uint32 actor_address, uint32 controller, uint32 output_address);

uint32 sub_800C9210(uint32 argument, uint32 context);

uint32 sub_800D2830(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D2940(uint32 argument, uint32 context);

uint32 sub_800D2D0C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D2F70(uint32 argument, uint32 context);

uint32 sub_800D32B8(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D3388(uint32 argument, uint32 context);

uint32 sub_800D3108(uint32 actor_address);

uint32 sub_800D3204(uint32 actor_address);

uint32 sub_800D318C(uint32 actor_address);

uint32 sub_800CF0BC(uint32 actor_address);

uint32 sub_800CF18C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CF534(uint32 argument, uint32 context);

uint32 sub_800CE104(uint32 actor_address, uint32 packet_address, uint32 count, uint32 texture_address, uint32 incoming_result);

uint32 sub_800CE1C4(uint32 actor_address, uint32 first_address, uint32 second_address);

uint32 sub_800CE3A4(uint32 actor_address);

uint32 sub_800CB5DC(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CB6E8(uint32 argument, uint32 context);

uint32 sub_800C72E8(uint32 actor_address);

uint32 sub_800CD7B4(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CD834(uint32 argument, uint32 context);

uint32 sub_800CF394(uint32 actor_address, uint32 position_address, uint32 direction_address, uint32 parameter);

uint32 sub_800CF69C(uint32 position_address, uint32 direction_address, uint32 parameter);

sint32 sub_800C7328(void);

uint32 sub_800C73A8(uint32 actor_address);

uint32 sub_800C7564(uint32 actor_address);

uint32 sub_800C77DC(void);

uint32 sub_800CB020(uint32 actor_address);

uint32 sub_800CB0C0(uint32 actor_address);

static uint32 sub_800CA2CC(uint32 actor_address);

uint32 sub_800CA464(uint32 actor_address);

uint32 sub_800CB070(uint32 actor_address);

uint32 sub_800CAE54(uint32 actor_address);

uint32 sub_800CAD38(uint32 actor_address);

uint32 sub_800CAA50(uint32 actor_address);

uint32 sub_800CAD8C(uint32 actor_address);

uint32 sub_800CAC10(uint32 actor_address);

uint32 sub_800CA760(uint32 actor_address);

uint32 sub_800CA9E4(uint32 actor_address);

uint32 sub_800CA920(uint32 actor_address, uint32 voice_command);

sint32 sub_800CF960(uint32 actor_address, uint32 context);
static sint32 sub_800CC448(uint32 actor_address, uint32 context);
uint32 sub_800CC7C4(uint32 unused_argument, uint32 script_address);
uint32 sub_800CFC0C(uint32 unused_argument, uint32 script_address);

uint32 sub_800CA3F4(uint32 actor_address);

uint32 sub_800C8114(uint32 unused_argument, uint32 output_address);
uint32 sub_800C8170(uint32 unused_argument, uint32 output_address);

uint32 sub_800C81CC(uint32 unused_argument, uint32 output_address);

static uint32 sub_800D0758_s08cr(uint32 actor_address, uint32 unused_first, uint32 unused_second);
uint32 sub_800D011C(uint32 actor_address, uint32 argument);
uint32 sub_800D02D4(uint32 argument);
uint32 sub_800D0820(uint32 first_argument, uint32 second_argument);
uint32 sub_800D2640(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800D2710(uint32 first_argument, uint32 second_argument);

static uint32 sub_800C93AC(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue);

uint32 sub_800C8FA4(uint32 actor_address);
uint32 sub_800C9FA4(uint32 flags);

static uint32 sub_800C97F4(uint32 actor_address, uint32 identifier);
uint32 sub_800C8070(uint32 actor_address);
uint32 sub_800C9C08(uint32 actor_address);

static uint32 sub_800CBF18(uint32 first_packet, uint32 second_packet, uint32 count, uint32 texture_address, uint32 mode);

uint32 sub_800D27B0(uint32 actor_address);

uint32 sub_800C6628(uint32 actor_address, uint32 second_argument, uint32 first_argument, uint32 columns, uint32 rows);
uint32 sub_800C6868(uint32 first_argument, uint32 second_argument);

uint32 sub_800C6184(uint32 actor_address, uint32 identifier);

static uint32 sub_800C6208(uint32 actor_address, uint32 identifier);

uint32 sub_800C6244(uint32 actor_address);
uint32 sub_800C6314(uint32 actor_address);
uint32 sub_800C64A8(uint32 actor_address);

uint32 sub_800C7914(uint32 actor_address);


uint32 sub_800C5F2C(uint32 actor_address, uint32 identifier);

static uint32 sub_800C6D98_s08cr(uint32 actor_address);
static uint32 sub_800C6E50(uint32 actor_address);
uint32 sub_800C6B68(uint32 actor_address);

uint32 sub_800CC9E8(uint32 packets_address, uint32 actor_address, uint32 enabled, uint32 side, uint32 mode, uint32 count);
uint32 sub_800CD13C(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument);

uint32 sub_800CD258(uint32 first_argument, uint32 second_argument, uint32 third_argument);

uint32 sub_800CD308(uint32 saved_argument);

static uint32 sub_800CC2AC(uint32 first_argument, uint32 second_argument, uint32 third_argument, uint32 fourth_argument);
static uint32 sub_800CF740(uint32 first_argument, uint32 second_argument, uint32 third_argument, uint32 fourth_argument);
uint32 sub_800CC240(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument, uint32 fourth_argument);
uint32 sub_800CF460(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument, uint32 fourth_argument);

uint32 sub_800C6F18(uint32 actor_address, uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue);

static uint32 sub_800C715C(uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue, uint32 unused_argument);

uint32 sub_800D0358(uint32 actor_address, uint32 packet_address);
uint32 sub_800D09CC(uint32 actor_address);

uint32 sub_800D08C0(uint32 source_address, uint32 value, uint32 mode);


uint32 sub_800CC848(void);
uint32 sub_800CCFA0(uint32 actor_address);

uint32 sub_800D341C(uint32 packet_address);

uint32 sub_800CF220(uint32 actor_address, uint32 first_word, uint32 second_word, uint32 third_word, uint32 fourth_word, uint32 fifth_word, uint32 sixth_word);
uint32 sub_800CF5C8(uint32 first_word, uint32 second_word, uint32 third_word, uint32 fourth_word, uint32 fifth_word, uint32 sixth_word);

#endif
