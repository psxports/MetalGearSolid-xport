#ifndef S03A_H
#define S03A_H

#include "../common.h"

uint32 sub_800D34D8(uint32 option);
uint32 sub_800D34FC(uint32 option, uint32 default_value);
uint32 sub_800D3544(uint32 option);
uint32 sub_800D3568(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800D35E8(uint32 option, uint32 vector_address);
uint32 sub_800D3618(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800D36C8(void);
uint32 sub_800D3708(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800D39C8(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800D541C(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800D5190(uint32 actor_address);
uint32 sub_800D5548(uint32 flags, uint32 duration);
uint32 sub_800D55E8(uint32 message_id);
sint32 sub_800D6B00(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800D6DCC(uint32 time_value, uint32 enable_value);
uint32 sub_800D6E78(uint32 message_id);
uint32 sub_800D6730(uint32 actor_address);
uint32 sub_800CCE8C(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800CDA48(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800D0F8C(uint32 unused_parameter, uint32 vector_address);
sint32 sub_800D0FE4(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800D1488(uint32 argument, uint32 context);
uint32 sub_800D0F54(uint32 actor_address, uint32 incoming_result);
uint32 sub_800D0A88(uint32 actor_address);

uint32 sub_800CA95C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CAC3C(uint32 argument, uint32 context);

uint32 sub_800CAE34(uint32 actor_address, uint32 controller, uint32 output_address);

uint32 sub_800CAF3C(uint32 argument, uint32 context);

uint32 sub_800D6FA4(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D70B4(uint32 argument, uint32 context);

uint32 sub_800D7480(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D76E4(uint32 argument, uint32 context);

uint32 sub_800D5ED4(uint32 record_address, uint32 x, uint32 y, uint32 first_texture, uint32 second_texture);

uint32 sub_800D6394(uint32 actor_address, uint32 unused_argument, uint32 unused_context);

uint32 sub_800D64B8(uint32 argument, uint32 context);

uint32 sub_800D60B8(uint32 ordering_table, uint32 record_address);

uint32 sub_800D62A8(uint32 actor_address);

uint32 sub_800D654C(uint32 actor_address);

uint32 sub_800D65E4(uint32 x, uint32 y, uint32 delay, uint32 duration, uint32 first_texture, uint32 second_texture);

uint32 sub_800D6708(uint32 x, uint32 y, uint32 delay, uint32 duration, uint32 texture);

uint32 sub_800D8070(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D8140(uint32 argument, uint32 context);

uint32 sub_800D7EC0(uint32 actor_address);

uint32 sub_800D7FBC(uint32 actor_address);

uint32 sub_800D7F44(uint32 actor_address);

uint32 sub_800D2B38(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D2D38(uint32 argument, uint32 context);

uint32 sub_800D5B50(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D5BD0(uint32 argument, uint32 context);

uint32 sub_800D5C64(uint32 incoming_result);

uint32 sub_800C971C(uint32 actor_address);

uint32 sub_800CF778(uint32 actor_address);

uint32 sub_800CF864(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CF298(uint32 actor_address);

uint32 sub_800CFA98(uint32 argument, uint32 context);

uint32 sub_800C88B8(uint32 actor_address);

uint32 sub_800C89EC(uint32 actor_address);

uint32 sub_800C8AB0(uint32 actor_address);

uint32 sub_800C8B08(uint32 actor_address);

uint32 sub_800C8B50(uint32 actor_address, XportMemoryRef position_ref, XportMemoryRef rotation_ref, sint32 mode, uint32 context);

sint32 sub_800C975C(void);

uint32 sub_800C97DC(uint32 actor_address);

uint32 sub_800C9998(uint32 actor_address);

uint32 sub_800C9C10(void);

uint32 sub_800D7C18(void);

uint32 sub_800D7D18(void);

uint32 sub_800D7D48(void);

static uint32 sub_800C872C(uint32 actor_address);

static uint32 sub_800C8670(uint32 actor_address);

uint32 sub_800C8844(void);

uint32 sub_800D77E0(void);

uint32 sub_800D79C0(uint32 actor_address, uint32 red, uint32 green, uint32 blue);

uint32 sub_800D7AC8(uint32 red, uint32 green, uint32 blue);

uint32 sub_800D7B78(void);

uint32 sub_800CCD4C(uint32 actor_address);

uint32 sub_800CCDEC(uint32 actor_address);

uint32 sub_800CBFF8(uint32 actor_address);

uint32 sub_800CC190(uint32 actor_address);

uint32 sub_800CCD9C(uint32 actor_address);

uint32 sub_800CCB80(uint32 actor_address);

uint32 sub_800CCA64(uint32 actor_address);

uint32 sub_800CC77C(uint32 actor_address);

uint32 sub_800CCAB8(uint32 actor_address);

uint32 sub_800CC93C(uint32 actor_address);

uint32 sub_800CC48C(uint32 actor_address);

uint32 sub_800CC710(uint32 actor_address);

uint32 sub_800CC64C(uint32 actor_address, uint32 voice_command);

sint32 sub_800CD488(uint32 actor_address, uint32 context);
static sint32 sub_800D29E8(uint32 actor_address, uint32 context);
uint32 sub_800CD7C4(uint32 unused_argument, uint32 script_address);
uint32 sub_800D2CB4(uint32 unused_argument, uint32 script_address);

uint32 sub_800CC120(uint32 actor_address);

uint32 sub_800D3258(uint32 actor_address, uint32 argument);
uint32 sub_800D3410(uint32 argument);
uint32 sub_800D4150(uint32 actor_address, uint32 unused_first, uint32 unused_second);
uint32 sub_800D4218(uint32 first_argument, uint32 second_argument);

uint32 sub_800CB0D8(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue);

static uint32 sub_800CBCD0_s03a(uint32 flags);
uint32 sub_800CACD0(uint32 actor_address);

uint32 sub_800CD958(uint32 actor_address);

static uint32 sub_800C9D9C(uint32 actor_address);
static uint32 sub_800CB934(uint32 actor_address);
uint32 sub_800CB520(uint32 actor_address, uint32 identifier);

uint32 sub_800C60D4(uint32 actor_address);

uint32 sub_800C6308(void);

uint32 sub_800D6F24(uint32 actor_address);

uint32 sub_800C7E88(uint32 actor_address, uint32 second_argument, uint32 first_argument, uint32 columns, uint32 rows);
uint32 sub_800C80C8(uint32 first_argument, uint32 second_argument);

static uint32 sub_800C79E4(uint32 actor_address, uint32 identifier);

uint32 sub_800C7A68(uint32 actor_address, uint32 identifier);

uint32 sub_800C7AA4(uint32 actor_address);
uint32 sub_800C7B74(uint32 actor_address);
uint32 sub_800C7D08(uint32 actor_address);


uint32 sub_800C778C(uint32 actor_address, uint32 identifier);

static uint32 sub_800C9284(uint32 actor_address);
uint32 sub_800C8F9C(uint32 actor_address);
uint32 sub_800C91CC(uint32 actor_address);

uint32 sub_800D1DF4(uint32 packets_address, uint32 actor_address, uint32 enabled, uint32 side, uint32 mode, uint32 count);
uint32 sub_800D2548(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument);

uint32 sub_800D2664(uint32 first_argument, uint32 second_argument, uint32 third_argument);

uint32 sub_800D2714(uint32 saved_argument);

uint32 sub_800C934C(uint32 actor_address, uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue);

uint32 sub_800C9590(uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue, uint32 unused_argument);

static uint32 sub_800D43C4(uint32 actor_address);
uint32 sub_800D3D50(uint32 actor_address, uint32 packet_address);

uint32 sub_800D42B8(uint32 source_address, uint32 value, uint32 mode);


uint32 sub_800D1C54(void);
uint32 sub_800D23AC(uint32 actor_address);

uint32 sub_800D8214(uint32 packet_address);

static void sub_800D46E4(uint32 packet_address, sint32 packet_count);
void sub_800D81D4(uint32 packet_address);

uint32 sub_800D4EFC(uint32 actor_address, uint32 owner_value, uint32 source_value, uint32 side_length, uint32 mode);

uint32 sub_800D4FC8(uint32 owner_value, uint32 source_value, uint32 side_length, uint32 mode);

static uint32 sub_800D1240_s03a(uint32 actor_address, uint32 first_word, uint32 second_word, uint32 third_word, uint32 fourth_word, uint32 fifth_word, uint32 sixth_word);
uint32 sub_800D151C(uint32 first_word, uint32 second_word, uint32 third_word, uint32 fourth_word, uint32 fifth_word, uint32 sixth_word);

#endif
