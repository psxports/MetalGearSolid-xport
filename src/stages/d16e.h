#ifndef D16E_H
#define D16E_H

#include "../common.h"

uint32 sub_800D1F08(uint32 option);
uint32 sub_800D1F2C(uint32 option, uint32 default_value);
uint32 sub_800D1F74(uint32 option);
uint32 sub_800D1F98(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800D2018(uint32 option, uint32 vector_address);
uint32 sub_800D2048(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800D2138(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800D23F8(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800D1C4C(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800D19C0(uint32 actor_address);
uint32 sub_800D1D78(uint32 flags, uint32 duration);
uint32 sub_800D1E18(uint32 message_id);
sint32 sub_800D2B50(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800D2E1C(uint32 time_value, uint32 enable_value);
uint32 sub_800D2EC8(uint32 message_id);
uint32 sub_800D2780(uint32 actor_address);
uint32 sub_800C5E30(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800CEDF4(uint32 unused_parameter, uint32 vector_address);
sint32 sub_800CEE4C(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800CF2F0(uint32 argument, uint32 context);
uint32 sub_800CEDBC(uint32 actor_address, uint32 incoming_result);
uint32 sub_800CE8F0(uint32 actor_address);

uint32 sub_800C8950(uint32 value, uint32 incoming_result);

uint32 sub_800CC324(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CC604(uint32 argument, uint32 context);

uint32 sub_800CC7FC(uint32 actor_address, uint32 controller, uint32 output_address);

uint32 sub_800CC904(uint32 argument, uint32 context);

uint32 sub_800D2FF4(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D3104(uint32 argument, uint32 context);

uint32 sub_800D34D0(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D3734(uint32 argument, uint32 context);

uint32 sub_800CB0E4(uint32 actor_address);

uint32 sub_800C8AD8(uint32 vector_address, uint32 flags);

uint32 sub_800C8BA0(void);

uint32 sub_800C8B34(void);

uint32 sub_800C8C00(void);

uint32 sub_800C8EF8(uint32 *output);

uint32 sub_800C8F4C(uint32 *output);

uint32 sub_800C8FA8(uint32 *output);

sint32 sub_800C8EB8(sint32 divisor);

uint32 sub_800C7630(uint32 actor_address);

uint32 sub_800C7534(uint32 actor_address);

uint32 sub_800C771C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800C792C(uint32 argument, uint32 context);

uint32 sub_800C72C8(uint32 actor_address);

uint32 sub_800CA9F8(uint32 actor_address);

uint32 sub_800CAB2C(uint32 actor_address);

uint32 sub_800CABF0(uint32 actor_address);

uint32 sub_800CAC48(uint32 actor_address);

uint32 sub_800CAC90(uint32 actor_address, XportMemoryRef position_ref, XportMemoryRef rotation_ref, sint32 mode, uint32 context);

sint32 sub_800CB124(void);

uint32 sub_800CB1A4(uint32 actor_address);

uint32 sub_800CB360(uint32 actor_address);

uint32 sub_800CB5D8(void);

uint32 sub_800D3C68(void);

uint32 sub_800D3D68(void);

uint32 sub_800D3D98(void);

uint32 sub_800D3830(void);

uint32 sub_800D3A10(uint32 actor_address, uint32 red, uint32 green, uint32 blue);

static uint32 sub_800D3B18(uint32 red, uint32 green, uint32 blue);

static uint32 sub_800D3BC8(void);

uint32 sub_800CE714(uint32 actor_address);

uint32 sub_800CE7B4(uint32 actor_address);

uint32 sub_800CD9C0(uint32 actor_address);

uint32 sub_800CDB58(uint32 actor_address);

uint32 sub_800CE764(uint32 actor_address);

uint32 sub_800CE548(uint32 actor_address);

uint32 sub_800CE42C(uint32 actor_address);

uint32 sub_800CE144(uint32 actor_address);

uint32 sub_800CE480(uint32 actor_address);

uint32 sub_800CE304(uint32 actor_address);

uint32 sub_800CDE54(uint32 actor_address);

uint32 sub_800CE0D8(uint32 actor_address);

uint32 sub_800CE014(uint32 actor_address, uint32 voice_command);

uint32 sub_800C8970(void);

uint32 sub_800CDAE8(uint32 actor_address);

uint32 sub_800CB808(uint32 unused_argument, uint32 output_address);
uint32 sub_800CB864(uint32 unused_argument, uint32 output_address);

static uint32 sub_800CB8C0(uint32 unused_argument, uint32 output_address);

uint32 sub_800C9B4C(uint32 actor_address, uint32 record_address);
uint32 sub_800CA4A4(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800CA974(uint32 first_argument, uint32 second_argument);
uint32 sub_800D1784(uint32 actor_address, uint32 argument);
uint32 sub_800D193C(uint32 argument);

uint32 sub_800CCAA0(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue);

uint32 sub_800CC698(uint32 actor_address);
uint32 sub_800CD698(uint32 flags);

uint32 sub_800CA194(void);

uint32 sub_800CB764(uint32 actor_address);
uint32 sub_800CCEE8(uint32 actor_address, uint32 identifier);
uint32 sub_800CD2FC(uint32 actor_address);

uint32 sub_800D2F74(uint32 actor_address);


static uint32 sub_800D03B0(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument);
uint32 sub_800CFC5C(uint32 packets_address, uint32 actor_address, uint32 enabled, uint32 side, uint32 mode, uint32 count);

uint32 sub_800D04CC(uint32 first_argument, uint32 second_argument, uint32 third_argument);

uint32 sub_800D057C(uint32 saved_argument);

uint32 sub_800C9570(uint32 target_value, uint32 record_address);

static uint32 sub_800C92D4(uint32 actor_address);
uint32 sub_800C8D64(void);
uint32 sub_800C9010(uint32 selected_sound);
uint32 sub_800C93BC(uint32 record_address);

static uint32 sub_800CFABC_d16e(void);
uint32 sub_800D0214(uint32 actor_address);

uint32 sub_800D4D00(uint32 packet_address);

static uint32 sub_800C90D0_d16e(void);
uint32 sub_800CA10C(uint32 actor_address);

static uint32 sub_800CF0A8_d16e(uint32 actor_address, uint32 first_word, uint32 second_word, uint32 third_word, uint32 fourth_word, uint32 fifth_word, uint32 sixth_word);
uint32 sub_800CF384(uint32 first_word, uint32 second_word, uint32 third_word, uint32 fourth_word, uint32 fifth_word, uint32 sixth_word);

#endif
