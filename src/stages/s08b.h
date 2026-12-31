#ifndef S08B_H
#define S08B_H

#include "../common.h"

uint32 sub_800E0564(uint32 option);
uint32 sub_800E0588(uint32 option, uint32 default_value);
uint32 sub_800E05D0(uint32 option);
uint32 sub_800E05F4(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800E0674(uint32 option, uint32 vector_address);
uint32 sub_800E06A4(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800E0754(void);
uint32 sub_800E0794(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800E0A54(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800E19FC(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800E1770(uint32 actor_address);
uint32 sub_800E1B28(uint32 flags, uint32 duration);
uint32 sub_800E1BC8(uint32 message_id);
sint32 sub_800E2BCC(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800E2E98(uint32 time_value, uint32 enable_value);
uint32 sub_800E2F44(uint32 message_id);
uint32 sub_800E27FC(uint32 actor_address);
uint32 sub_800D997C(uint32 unused_parameter, uint32 vector_address);

uint32 sub_800E3070(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E3180(uint32 argument, uint32 context);

uint32 sub_800E354C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E37B0(uint32 argument, uint32 context);

uint32 sub_800E1E0C(uint32 actor_address);

uint32 sub_800E1F0C(uint32 unused_argument, uint32 unused_context);

uint32 sub_800E1FA0(uint32 record_address, uint32 x, uint32 y, uint32 first_texture, uint32 second_texture);

uint32 sub_800E2460(uint32 actor_address, uint32 unused_argument, uint32 unused_context);

uint32 sub_800E2584(uint32 argument, uint32 context);

uint32 sub_800E2184(uint32 ordering_table, uint32 record_address);

uint32 sub_800E2374(uint32 actor_address);

uint32 sub_800E2618(uint32 actor_address);

uint32 sub_800E26B0(uint32 x, uint32 y, uint32 delay, uint32 duration, uint32 first_texture, uint32 second_texture);

uint32 sub_800E27D4(uint32 x, uint32 y, uint32 delay, uint32 duration, uint32 texture);

uint32 sub_800E42E4(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E43B4(uint32 argument, uint32 context);

uint32 sub_800E4134(uint32 actor_address);

uint32 sub_800E4230(uint32 actor_address);

uint32 sub_800E41B8(uint32 actor_address);

uint32 sub_800E4A0C(uint32 resource, uint32 model_context, uint32 flags);

uint32 sub_800E4AA8(uint32 resource, uint32 model_context);

uint32 sub_800DAA38(uint32 actor_address);

uint32 sub_800DAB08(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DAEB0(uint32 argument, uint32 context);

uint32 sub_800D9A80(uint32 actor_address, uint32 packet_address, uint32 count, uint32 texture_address, uint32 incoming_result);

uint32 sub_800D9B40(uint32 actor_address, uint32 first_address, uint32 second_address);

uint32 sub_800D9D20(uint32 actor_address);

uint32 sub_800C94DC(uint32 actor_address);

uint32 sub_800D8D04(uint32 argument, uint32 context);

uint32 sub_800D8B9C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E4978(uint32 argument, uint32 context);

uint32 sub_800E468C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D85E8(uint32 actor_address, uint32 first_parameter, uint32 second_parameter, uint32 third_parameter);

uint32 sub_800D86E8(uint32 first_parameter, uint32 second_parameter, uint32 third_parameter);

uint32 sub_800DAD10(uint32 actor_address, uint32 position_address, uint32 direction_address, uint32 parameter);

uint32 sub_800DB018(uint32 position_address, uint32 direction_address, uint32 parameter);

uint32 sub_800DD1E0(uint32 actor_address, uint32 position_address, uint32 direction_address, uint32 parameter);

uint32 sub_800DD254(uint32 position_address, uint32 direction_address, uint32 parameter);

uint32 sub_800E4AC8(uint32 resource, uint32 model_context);

uint32 sub_800C8678(uint32 actor_address);

uint32 sub_800C87AC(uint32 actor_address);

uint32 sub_800C8870(uint32 actor_address);

uint32 sub_800C88C8(uint32 actor_address);

static uint32 sub_800C8910(uint32 actor_address, XportMemoryRef position_ref, XportMemoryRef rotation_ref, sint32 mode, uint32 context);

sint32 sub_800C951C(void);

uint32 sub_800C959C(uint32 actor_address);

uint32 sub_800C9758(uint32 actor_address);

uint32 sub_800C99D0(void);

uint32 sub_800CB414(uint32 unused_argument, uint32 output_address);

uint32 sub_800CB354(uint32 unused_argument, uint32 output_address);

static uint32 sub_800DF724(uint32 argument);
uint32 sub_800DF630(uint32 actor_address, uint32 argument);
uint32 sub_800E02E4(uint32 actor_address, uint32 argument);
uint32 sub_800E049C(uint32 argument);
uint32 sub_800E11DC(uint32 actor_address, uint32 unused_first, uint32 unused_second);
uint32 sub_800E12A4(uint32 first_argument, uint32 second_argument);

static uint32 sub_800D9534(uint32 first_packet, uint32 second_packet, uint32 count, uint32 texture_address, uint32 mode);

uint32 sub_800E2FF0(uint32 actor_address);

static uint32 sub_800C8294_s08b(uint32 first_argument, uint32 second_argument);
uint32 sub_800C8054(uint32 actor_address, uint32 second_argument, uint32 first_argument, uint32 columns, uint32 rows);

uint32 sub_800C7BB0(uint32 actor_address, uint32 identifier);

uint32 sub_800C7C34(uint32 actor_address, uint32 identifier);

uint32 sub_800C7C70(uint32 actor_address);
uint32 sub_800C7D40(uint32 actor_address);
uint32 sub_800C7ED4(uint32 actor_address);

uint32 sub_800C9B08(uint32 actor_address);

static uint32 sub_800D3FFC(uint32 actor_address);
uint32 sub_800D3EE0(uint32 actor_address);
uint32 sub_800D3F1C(uint32 actor_address);

uint32 sub_800C7958(uint32 actor_address, uint32 identifier);

uint32 sub_800C8D5C(uint32 actor_address);
uint32 sub_800C8F8C(uint32 actor_address);
uint32 sub_800C9044(uint32 actor_address);

static uint32 sub_800DB310_s08b(uint32 packets_address, uint32 actor_address, uint32 enabled, uint32 side, uint32 mode, uint32 count);
uint32 sub_800DBA64(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument);

static uint32 sub_800DBB80(uint32 first_argument, uint32 second_argument, uint32 third_argument);

static uint32 sub_800DBC30_s08b(uint32 saved_argument);

uint32 sub_800D985C(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument, uint32 fourth_argument);
uint32 sub_800D98C8(uint32 first_argument, uint32 second_argument, uint32 third_argument, uint32 fourth_argument);
uint32 sub_800DADDC(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument, uint32 fourth_argument);
uint32 sub_800DB0BC(uint32 first_argument, uint32 second_argument, uint32 third_argument, uint32 fourth_argument);

static uint32 sub_800C910C_s08b(uint32 actor_address, uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue);

static uint32 sub_800C9350(uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue, uint32 unused_argument);

uint32 sub_800E0DDC(uint32 actor_address, uint32 packet_address);
uint32 sub_800E1450(uint32 actor_address);

uint32 sub_800E1344(uint32 source_address, uint32 value, uint32 mode);


uint32 sub_800DB170(void);
uint32 sub_800DB8C8(uint32 actor_address);

uint32 sub_800E5C44(uint32 packet_address);

uint32 sub_800E4B48(uint32 object_address, uint32 record_address);

uint32 sub_800DAB9C(uint32 actor_address, uint32 first_word, uint32 second_word, uint32 third_word, uint32 fourth_word, uint32 fifth_word, uint32 sixth_word);
uint32 sub_800DAF44(uint32 first_word, uint32 second_word, uint32 third_word, uint32 fourth_word, uint32 fifth_word, uint32 sixth_word);

#endif
