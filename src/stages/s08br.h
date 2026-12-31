#ifndef S08BR_H
#define S08BR_H

#include "../common.h"

uint32 sub_800E055C(uint32 option);
uint32 sub_800E0580(uint32 option, uint32 default_value);
uint32 sub_800E05C8(uint32 option);
uint32 sub_800E05EC(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800E066C(uint32 option, uint32 vector_address);
uint32 sub_800E069C(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800E074C(void);
uint32 sub_800E078C(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800E0A4C(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800E19F4(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800E1768(uint32 actor_address);
uint32 sub_800E1B20(uint32 flags, uint32 duration);
uint32 sub_800E1BC0(uint32 message_id);
sint32 sub_800E2BC4(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800E2E90(uint32 time_value, uint32 enable_value);
uint32 sub_800E2F3C(uint32 message_id);
uint32 sub_800E27F4(uint32 actor_address);
uint32 sub_800D9974(uint32 unused_parameter, uint32 vector_address);

uint32 sub_800E3068(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E3178(uint32 argument, uint32 context);

uint32 sub_800E3544(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E37A8(uint32 argument, uint32 context);

uint32 sub_800E1E04(uint32 actor_address);

uint32 sub_800E1F04(uint32 unused_argument, uint32 unused_context);

uint32 sub_800E1F98(uint32 record_address, uint32 x, uint32 y, uint32 first_texture, uint32 second_texture);

uint32 sub_800E2458(uint32 actor_address, uint32 unused_argument, uint32 unused_context);

uint32 sub_800E257C(uint32 argument, uint32 context);

uint32 sub_800E217C(uint32 ordering_table, uint32 record_address);

uint32 sub_800E236C(uint32 actor_address);

uint32 sub_800E2610(uint32 actor_address);

uint32 sub_800E26A8(uint32 x, uint32 y, uint32 delay, uint32 duration, uint32 first_texture, uint32 second_texture);

uint32 sub_800E27CC(uint32 x, uint32 y, uint32 delay, uint32 duration, uint32 texture);

uint32 sub_800E42DC(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E43AC(uint32 argument, uint32 context);

uint32 sub_800E412C(uint32 actor_address);

uint32 sub_800E4228(uint32 actor_address);

uint32 sub_800E41B0(uint32 actor_address);

uint32 sub_800E4A04(uint32 resource, uint32 model_context, uint32 flags);

uint32 sub_800E4AA0(uint32 resource, uint32 model_context);

uint32 sub_800DAA30(uint32 actor_address);

uint32 sub_800DAB00(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DAEA8(uint32 argument, uint32 context);

uint32 sub_800D9A78(uint32 actor_address, uint32 packet_address, uint32 count, uint32 texture_address, uint32 incoming_result);

uint32 sub_800D9B38(uint32 actor_address, uint32 first_address, uint32 second_address);

uint32 sub_800D9D18(uint32 actor_address);

uint32 sub_800C94D4(uint32 actor_address);

uint32 sub_800D8CFC(uint32 argument, uint32 context);

uint32 sub_800D8B94(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E4970(uint32 argument, uint32 context);

uint32 sub_800E4684(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DD1D8(uint32 actor_address, uint32 position_address, uint32 direction_address, uint32 parameter);

uint32 sub_800DD24C(uint32 position_address, uint32 direction_address, uint32 parameter);

uint32 sub_800E4AC0(uint32 resource, uint32 model_context);

static uint32 sub_800C8670(uint32 actor_address);

uint32 sub_800C87A4(uint32 actor_address);

uint32 sub_800C8868(uint32 actor_address);

uint32 sub_800C8908(uint32 actor_address, XportMemoryRef position_ref, XportMemoryRef rotation_ref, sint32 mode, uint32 context);

static sint32 sub_800C9514(void);

uint32 sub_800C9594(uint32 actor_address);

uint32 sub_800C9750(uint32 actor_address);

uint32 sub_800C99C8(void);

static uint32 sub_800D86E0(uint32 position_address, uint32 direction_address, uint32 parameter);
static uint32 sub_800DAD08(uint32 actor_address, uint32 position_address, uint32 direction_address, uint32 parameter);
uint32 sub_800DB010(uint32 position_address, uint32 direction_address, uint32 parameter);

uint32 sub_800CB40C(uint32 unused_argument, uint32 output_address);

uint32 sub_800CB34C(uint32 unused_argument, uint32 output_address);

uint32 sub_800DF628(uint32 actor_address, uint32 argument);
uint32 sub_800DF71C(uint32 argument);
uint32 sub_800E02DC(uint32 actor_address, uint32 argument);
uint32 sub_800E0494(uint32 argument);
uint32 sub_800E11D4(uint32 actor_address, uint32 unused_first, uint32 unused_second);
uint32 sub_800E129C(uint32 first_argument, uint32 second_argument);

static uint32 sub_800D952C(uint32 first_packet, uint32 second_packet, uint32 count, uint32 texture_address, uint32 mode);

static uint32 sub_800E2FE8(uint32 actor_address);

static uint32 sub_800C804C_s08br(uint32 actor_address, uint32 second_argument, uint32 first_argument, uint32 columns, uint32 rows);
uint32 sub_800C828C(uint32 first_argument, uint32 second_argument);

uint32 sub_800C7BA8(uint32 actor_address, uint32 identifier);

static uint32 sub_800C7C2C(uint32 actor_address, uint32 identifier);

uint32 sub_800C7C68(uint32 actor_address);
uint32 sub_800C7D38(uint32 actor_address);
uint32 sub_800C7ECC(uint32 actor_address);

uint32 sub_800C9B00(uint32 actor_address);

static uint32 sub_800D3ED8(uint32 actor_address);
uint32 sub_800D3F14(uint32 actor_address);
uint32 sub_800D3FF4(uint32 actor_address);

uint32 sub_800C7950(uint32 actor_address, uint32 identifier);

uint32 sub_800C8D54(uint32 actor_address);
uint32 sub_800C8F84(uint32 actor_address);
uint32 sub_800C903C(uint32 actor_address);

uint32 sub_800DB308(uint32 packets_address, uint32 actor_address, uint32 enabled, uint32 side, uint32 mode, uint32 count);
uint32 sub_800DBA5C(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument);

uint32 sub_800DBB78(uint32 first_argument, uint32 second_argument, uint32 third_argument);

uint32 sub_800DBC28(uint32 saved_argument);

static uint32 sub_800DADD4_s08br(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument, uint32 fourth_argument);
uint32 sub_800D9854(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument, uint32 fourth_argument);
uint32 sub_800D98C0(uint32 first_argument, uint32 second_argument, uint32 third_argument, uint32 fourth_argument);
uint32 sub_800DB0B4(uint32 first_argument, uint32 second_argument, uint32 third_argument, uint32 fourth_argument);

uint32 sub_800C9104(uint32 actor_address, uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue);

static uint32 sub_800C9348(uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue, uint32 unused_argument);

static uint32 sub_800E1448(uint32 actor_address);
uint32 sub_800E0DD4(uint32 actor_address, uint32 packet_address);

uint32 sub_800E133C(uint32 source_address, uint32 value, uint32 mode);


uint32 sub_800DB168(void);
uint32 sub_800DB8C0(uint32 actor_address);

uint32 sub_800E5C3C(uint32 packet_address);

uint32 sub_800E4B40(uint32 object_address, uint32 record_address);

uint32 sub_800DAB94(uint32 actor_address, uint32 first_word, uint32 second_word, uint32 third_word, uint32 fourth_word, uint32 fifth_word, uint32 sixth_word);
uint32 sub_800DAF3C(uint32 first_word, uint32 second_word, uint32 third_word, uint32 fourth_word, uint32 fifth_word, uint32 sixth_word);

#endif
