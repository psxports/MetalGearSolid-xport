#ifndef S08A_H
#define S08A_H

#include "../common.h"

uint32 sub_800D6D28(uint32 option);
uint32 sub_800D6D4C(uint32 option, uint32 default_value);
uint32 sub_800D6D94(uint32 option);
uint32 sub_800D6DB8(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800D6E38(uint32 option, uint32 vector_address);
uint32 sub_800D6E68(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800D6F18(void);
uint32 sub_800D6F58(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800D7218(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800D8E08(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800D8B7C(uint32 actor_address);
uint32 sub_800D8F34(uint32 flags, uint32 duration);
uint32 sub_800D8FD4(uint32 message_id);
sint32 sub_800D9450(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800D971C(uint32 time_value, uint32 enable_value);
uint32 sub_800D97C8(uint32 message_id);
uint32 sub_800D9080(uint32 actor_address);
uint32 sub_800CC474(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800CF780(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800D0470(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800D2204(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800D34F4(uint32 unused_parameter, uint32 vector_address);
sint32 sub_800D225C(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800D2700(uint32 argument, uint32 context);
uint32 sub_800D21CC(uint32 actor_address, uint32 incoming_result);
uint32 sub_800D1D00(uint32 actor_address);

uint32 sub_800C9D44(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CA024(uint32 argument, uint32 context);

uint32 sub_800CA21C(uint32 actor_address, uint32 controller, uint32 output_address);

uint32 sub_800CA324(uint32 argument, uint32 context);

uint32 sub_800D9E04(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D9F14(uint32 argument, uint32 context);

uint32 sub_800DA138(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DA1AC(uint32 argument, uint32 context);

uint32 sub_800D9FA8(uint32 actor_address);

uint32 sub_800D8964(uint32 resource, uint32 model_context, uint32 flags);

uint32 sub_800D8A00(uint32 resource, uint32 model_context);

uint32 sub_800D152C(uint32 actor_address);

uint32 sub_800D15FC(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D19A4(uint32 argument, uint32 context);

uint32 sub_800D0574(uint32 actor_address, uint32 packet_address, uint32 count, uint32 texture_address, uint32 incoming_result);

uint32 sub_800D0634(uint32 actor_address, uint32 first_address, uint32 second_address);

uint32 sub_800D0814(uint32 actor_address);

uint32 sub_800C8B04(uint32 actor_address);

uint32 sub_800D885C(uint32 argument, uint32 context);

uint32 sub_800D86AC(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D2D28(uint32 argument, uint32 context);

uint32 sub_800D2BBC(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D77F4(uint32 argument, uint32 context);

uint32 sub_800D7760(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D7A4C(uint32 argument, uint32 context);

uint32 sub_800D79DC(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D1804(uint32 actor_address, uint32 position_address, uint32 direction_address, uint32 parameter);

uint32 sub_800D1B0C(uint32 position_address, uint32 direction_address, uint32 parameter);

uint32 sub_800D4620(uint32 actor_address, uint32 position_address, uint32 direction_address, uint32 parameter);

uint32 sub_800D4694(uint32 position_address, uint32 direction_address, uint32 parameter);

uint32 sub_800D7740(uint32 actor_address, uint32 incoming_result);

static uint32 sub_800CE1A4(uint32 actor_address);

static uint32 sub_800CE290(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CDCC4(uint32 actor_address);

uint32 sub_800CE4C4(uint32 argument, uint32 context);

uint32 sub_800D8A20(uint32 resource, uint32 model_context);

sint32 sub_800C8B44(void);

uint32 sub_800C8BC4(uint32 actor_address);

uint32 sub_800C8D80(uint32 actor_address);

uint32 sub_800C8FF8(void);

uint32 sub_800CC134(uint32 actor_address);

uint32 sub_800CC1D4(uint32 actor_address);

uint32 sub_800CB3E0(uint32 actor_address);

uint32 sub_800CB578(uint32 actor_address);

uint32 sub_800CC184(uint32 actor_address);

uint32 sub_800CBF68(uint32 actor_address);

uint32 sub_800CBE4C(uint32 actor_address);

uint32 sub_800CBB64(uint32 actor_address);

uint32 sub_800CBEA0(uint32 actor_address);

uint32 sub_800CBD24(uint32 actor_address);

uint32 sub_800CB874(uint32 actor_address);

static uint32 sub_800CBAF8(uint32 actor_address);

uint32 sub_800CBA34(uint32 actor_address, uint32 voice_command);

static uint32 sub_800D3AB8(uint32 argument, uint32 context);
uint32 sub_800D3A04(uint32 actor_address, uint32 argument, uint32 context);


uint32 sub_800CB508(uint32 actor_address);

uint32 sub_800C9228(uint32 unused_argument, uint32 output_address);
uint32 sub_800C9284(uint32 unused_argument, uint32 output_address);

uint32 sub_800C92E0(uint32 unused_argument, uint32 output_address);

static uint32 sub_800D5808_s08a(uint32 actor_address, uint32 argument);
uint32 sub_800D59C0(uint32 argument);
uint32 sub_800D7EE0(uint32 actor_address, uint32 unused_first, uint32 unused_second);
uint32 sub_800D7FA8(uint32 first_argument, uint32 second_argument);
uint32 sub_800D9C14(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800D9CE4(uint32 first_argument, uint32 second_argument);

static uint32 sub_800CA4C0(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue);

static uint32 sub_800CA0B8(uint32 actor_address);
uint32 sub_800CB0B8(uint32 flags);

uint32 sub_800CC384(uint32 actor_address);

static uint32 sub_800CAD1C(uint32 actor_address);
uint32 sub_800C9184(uint32 actor_address);
uint32 sub_800CA908(uint32 actor_address, uint32 identifier);

uint32 sub_800C6224(uint32 actor_address);

uint32 sub_800C6458(void);

uint32 sub_800D9D84(uint32 actor_address);

uint32 sub_800C7FD8(uint32 actor_address, uint32 second_argument, uint32 first_argument, uint32 columns, uint32 rows);
uint32 sub_800C8218(uint32 first_argument, uint32 second_argument);

uint32 sub_800C7B34(uint32 actor_address, uint32 identifier);

static uint32 sub_800C7BB8(uint32 actor_address, uint32 identifier);

uint32 sub_800C7BF4(uint32 actor_address);
uint32 sub_800C7CC4(uint32 actor_address);
uint32 sub_800C7E58(uint32 actor_address);


uint32 sub_800C78DC(uint32 actor_address, uint32 identifier);

uint32 sub_800C8384(uint32 actor_address);
uint32 sub_800C85B4(uint32 actor_address);
uint32 sub_800C866C(uint32 actor_address);

uint32 sub_800D18D0(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument, uint32 fourth_argument);
uint32 sub_800D1BB0(uint32 first_argument, uint32 second_argument, uint32 third_argument, uint32 fourth_argument);

static uint32 sub_800C8734(uint32 actor_address, uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue);

uint32 sub_800C8978(uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue, uint32 unused_argument);

static uint32 sub_800D8154(uint32 actor_address);
uint32 sub_800D7AE0(uint32 actor_address, uint32 packet_address);

uint32 sub_800D8048(uint32 source_address, uint32 value, uint32 mode);


uint32 sub_800D8AA0(uint32 object_address, uint32 record_address);

static uint32 sub_800D1690_s08a(uint32 actor_address, uint32 first_word, uint32 second_word, uint32 third_word, uint32 fourth_word, uint32 fifth_word, uint32 sixth_word);
static uint32 sub_800D1A38(uint32 first_word, uint32 second_word, uint32 third_word, uint32 fourth_word, uint32 fifth_word, uint32 sixth_word);
uint32 sub_800D24B8(uint32 actor_address, uint32 first_word, uint32 second_word, uint32 third_word, uint32 fourth_word, uint32 fifth_word, uint32 sixth_word);
uint32 sub_800D2794(uint32 first_word, uint32 second_word, uint32 third_word, uint32 fourth_word, uint32 fifth_word, uint32 sixth_word);

#endif
