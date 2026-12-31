#ifndef S11G_H
#define S11G_H

#include "../common.h"

uint32 sub_800D1B98(uint32 option);
uint32 sub_800D1BBC(uint32 option, uint32 default_value);
uint32 sub_800D1C04(uint32 option);
uint32 sub_800D1C28(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800D1CA8(uint32 option, uint32 vector_address);
uint32 sub_800D1CD8(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800D1DC8(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800D2088(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800D18DC(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800D1650(uint32 actor_address);
uint32 sub_800D1A08(uint32 flags, uint32 duration);
uint32 sub_800D1AA8(uint32 message_id);
sint32 sub_800D27E0(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800D2AAC(uint32 time_value, uint32 enable_value);
uint32 sub_800D2B58(uint32 message_id);
uint32 sub_800D2410(uint32 actor_address);
uint32 sub_800CB2B8(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800CB780(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800CFD28(uint32 unused_parameter, uint32 vector_address);
sint32 sub_800CFD80(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800D0224(uint32 argument, uint32 context);
uint32 sub_800CFCF0(uint32 actor_address, uint32 incoming_result);
uint32 sub_800CF824(uint32 actor_address);

uint32 sub_800D2C84(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D2D94(uint32 argument, uint32 context);

uint32 sub_800D3160(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D33C4(uint32 argument, uint32 context);

uint32 sub_800D3EF8(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D3FC8(uint32 argument, uint32 context);

uint32 sub_800D3D48(uint32 actor_address);

uint32 sub_800D3E44(uint32 actor_address);

uint32 sub_800D3DCC(uint32 actor_address);

uint32 sub_800D1438(uint32 resource, uint32 model_context, uint32 flags);

uint32 sub_800D14D4(uint32 resource, uint32 model_context);

uint32 sub_800CC83C(uint32 actor_address);

uint32 sub_800CC90C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CCCB4(uint32 argument, uint32 context);

uint32 sub_800CB884(uint32 actor_address, uint32 packet_address, uint32 count, uint32 texture_address, uint32 incoming_result);

uint32 sub_800CB944(uint32 actor_address, uint32 first_address, uint32 second_address);

uint32 sub_800CBB24(uint32 actor_address);

uint32 sub_800C9514(uint32 actor_address);

uint32 sub_800CB66C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CB6EC(uint32 argument, uint32 context);

uint32 sub_800CCB14(uint32 actor_address, uint32 position_address, uint32 direction_address, uint32 parameter);

uint32 sub_800CCE1C(uint32 position_address, uint32 direction_address, uint32 parameter);

uint32 sub_800CCF74(uint32 object_address, uint32 resource, uint32 flags);

uint32 sub_800D14F4(uint32 resource, uint32 model_context);

uint32 sub_800C86B0(uint32 actor_address);

uint32 sub_800C87E4(uint32 actor_address);

uint32 sub_800C88A8(uint32 actor_address);

uint32 sub_800C8948(uint32 actor_address, XportMemoryRef position_ref, XportMemoryRef rotation_ref, sint32 mode, uint32 context);

sint32 sub_800C9554(void);

uint32 sub_800C95D4(uint32 actor_address);

uint32 sub_800C9790(uint32 actor_address);

uint32 sub_800C9A08(void);

uint32 sub_800C6B80(uint32 actor_address);

uint32 sub_800C6AC4(uint32 actor_address);

uint32 sub_800C6C98(void);

uint32 sub_800CF09C(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800CF6F4(uint32 argument, uint32 context);


static uint32 sub_800C8900_s11g(uint32 actor_address);

static uint32 sub_800D11FC_s11g(uint32 actor_address, uint32 argument);
uint32 sub_800D13B4(uint32 argument);

uint32 sub_800D2C04(uint32 actor_address);

uint32 sub_800C640C(uint32 actor_address, uint32 second_argument, uint32 first_argument, uint32 columns, uint32 rows);
uint32 sub_800C664C(uint32 first_argument, uint32 second_argument);

static uint32 sub_800C6868_s11g(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800C68D4(uint32 first_argument, uint32 second_argument);

uint32 sub_800C5F68(uint32 actor_address, uint32 identifier);

uint32 sub_800C5FEC(uint32 actor_address, uint32 identifier);

static uint32 sub_800C628C(uint32 actor_address);
uint32 sub_800C6028(uint32 actor_address);
uint32 sub_800C60F8(uint32 actor_address);

uint32 sub_800C5D10(uint32 actor_address, uint32 identifier);

static uint32 sub_800C8D94_s11g(uint32 actor_address);
uint32 sub_800C8FC4(uint32 actor_address);
uint32 sub_800C907C(uint32 actor_address);

uint32 sub_800C9C1C(uint32 packets_address, uint32 actor_address, uint32 enabled, uint32 side, uint32 mode, uint32 count);
uint32 sub_800CA370(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument);

uint32 sub_800CA48C(uint32 first_argument, uint32 second_argument, uint32 third_argument);

static uint32 sub_800CA53C(uint32 saved_argument);

static uint32 sub_800DEFB0_s11g(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument, uint32 fourth_argument);
uint32 sub_800CCBE0(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument, uint32 fourth_argument);
uint32 sub_800CCEC0(uint32 first_argument, uint32 second_argument, uint32 third_argument, uint32 fourth_argument);
uint32 sub_800DF048(uint32 first_argument, uint32 second_argument, uint32 third_argument, uint32 fourth_argument);

uint32 sub_800C9144(uint32 actor_address, uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue);

uint32 sub_800C9388(uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue, uint32 unused_argument);

uint32 sub_800C9A7C(void);
uint32 sub_800CA1D4(uint32 actor_address);

uint32 sub_800DF984(uint32 packet_address);

static uint32 sub_800D1574(uint32 object_address, uint32 record_address);

static uint32 sub_800CC9A0_s11g(uint32 actor_address, uint32 first_word, uint32 second_word, uint32 third_word, uint32 fourth_word, uint32 fifth_word, uint32 sixth_word);
static uint32 sub_800CFFDC_s11g(uint32 actor_address, uint32 first_word, uint32 second_word, uint32 third_word, uint32 fourth_word, uint32 fifth_word, uint32 sixth_word);
uint32 sub_800CCD48(uint32 first_word, uint32 second_word, uint32 third_word, uint32 fourth_word, uint32 fifth_word, uint32 sixth_word);
uint32 sub_800D02B8(uint32 first_word, uint32 second_word, uint32 third_word, uint32 fourth_word, uint32 fifth_word, uint32 sixth_word);

#endif
