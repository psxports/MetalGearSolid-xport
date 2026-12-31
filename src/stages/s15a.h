#ifndef S15A_H
#define S15A_H

#include "../common.h"

uint32 sub_800D7C68(uint32 option);
uint32 sub_800D7C8C(uint32 option, uint32 default_value);
uint32 sub_800D7CD4(uint32 option);
uint32 sub_800D7CF8(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800D7D78(uint32 option, uint32 vector_address);
uint32 sub_800D7DA8(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800D7E58(void);
uint32 sub_800D7E98(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800D8158(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800D8984(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800D86F8(uint32 actor_address);
uint32 sub_800D8AB0(uint32 flags, uint32 duration);
uint32 sub_800D8B50(uint32 message_id);
sint32 sub_800D92F8(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800D95C4(uint32 time_value, uint32 enable_value);
uint32 sub_800D9670(uint32 message_id);
uint32 sub_800D8F28(uint32 actor_address);
uint32 sub_800C97B0(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800CA238(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800D5CC8(uint32 unused_parameter, uint32 vector_address);
sint32 sub_800CA290(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800CA734(uint32 argument, uint32 context);
uint32 sub_800CA200(uint32 actor_address, uint32 incoming_result);
uint32 sub_800C9D34(uint32 actor_address);

uint32 sub_800D979C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D98AC(uint32 argument, uint32 context);

uint32 sub_800D9C78(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D9EDC(uint32 argument, uint32 context);

uint32 sub_800D8D94(uint32 actor_address);

uint32 sub_800D8E94(uint32 unused_argument, uint32 unused_context);

uint32 sub_800DA868(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DA938(uint32 argument, uint32 context);

uint32 sub_800DA6B8(uint32 actor_address);

uint32 sub_800DA7B4(uint32 actor_address);

uint32 sub_800DA73C(uint32 actor_address);

uint32 sub_800D84E0(uint32 resource, uint32 model_context, uint32 flags);

uint32 sub_800D857C(uint32 resource, uint32 model_context);

uint32 sub_800C8A2C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800C8B38(uint32 argument, uint32 context);

uint32 sub_800C8048(uint32 actor_address);

uint32 sub_800DAD8C(uint32 argument, uint32 context);

uint32 sub_800DAC94(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D0E78(uint32 object_address, uint32 resource, uint32 flags);

uint32 sub_800D859C(uint32 resource, uint32 model_context);

uint32 sub_800C71E4(uint32 actor_address);

static uint32 sub_800C7318(uint32 actor_address);

uint32 sub_800C73DC(uint32 actor_address);

uint32 sub_800C7434(uint32 actor_address);

uint32 sub_800C747C(uint32 actor_address, XportMemoryRef position_ref, XportMemoryRef rotation_ref, sint32 mode, uint32 context);

sint32 sub_800C8088(void);

static uint32 sub_800C8108(uint32 actor_address);

uint32 sub_800C82C4(uint32 actor_address);

uint32 sub_800C853C(void);

uint32 sub_800DA410(void);

uint32 sub_800DA510(void);

uint32 sub_800DA540(void);

uint32 sub_800D9FD8(void);

uint32 sub_800DA1B8(uint32 actor_address, uint32 red, uint32 green, uint32 blue);

uint32 sub_800DA2C0(uint32 red, uint32 green, uint32 blue);

static uint32 sub_800DA370(void);

sint32 sub_800C9898(uint32 actor_address, uint32 context);
sint32 sub_800D59CC(uint32 actor_address, uint32 context);
uint32 sub_800C9C14(uint32 unused_argument, uint32 script_address);
uint32 sub_800D5BC4(uint32 unused_argument, uint32 script_address);

static void sub_800D087C_s15a(uint32 actor_address);
void sub_800CCE0C(uint32 actor_address);

uint32 sub_800D7690(uint32 actor_address, uint32 unused_first, uint32 unused_second);
uint32 sub_800D7758(uint32 first_argument, uint32 second_argument);

uint32 sub_800C9368(uint32 first_packet, uint32 second_packet, uint32 count, uint32 texture_address, uint32 mode);

static uint32 sub_800D971C(uint32 actor_address);
uint32 sub_800DAC14(uint32 actor_address);

static uint32 sub_800C6634(uint32 first_argument, uint32 second_argument);
uint32 sub_800C63F4(uint32 actor_address, uint32 second_argument, uint32 first_argument, uint32 columns, uint32 rows);

uint32 sub_800C70E4(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800C7150(uint32 first_argument, uint32 second_argument);

uint32 sub_800C5F50(uint32 actor_address, uint32 identifier);

uint32 sub_800C5FD4(uint32 actor_address, uint32 identifier);

uint32 sub_800C6010(uint32 actor_address);
uint32 sub_800C60E0(uint32 actor_address);
uint32 sub_800C6274(uint32 actor_address);

uint32 sub_800C5CF8(uint32 actor_address, uint32 identifier);

static uint32 sub_800C7BB0(uint32 actor_address);
uint32 sub_800C78C8(uint32 actor_address);
uint32 sub_800C7AF8(uint32 actor_address);

static uint32 sub_800CB0A0_s15a(uint32 packets_address, uint32 actor_address, uint32 enabled, uint32 side, uint32 mode, uint32 count);
uint32 sub_800CB7F4(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument);

uint32 sub_800CB910(uint32 first_argument, uint32 second_argument, uint32 third_argument);

uint32 sub_800CB9C0(uint32 saved_argument);

uint32 sub_800C9690(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument, uint32 fourth_argument);
uint32 sub_800C96FC(uint32 first_argument, uint32 second_argument, uint32 third_argument, uint32 fourth_argument);

static uint32 sub_800C7C78_s15a(uint32 actor_address, uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue);

static uint32 sub_800C7EBC_s15a(uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue, uint32 unused_argument);

uint32 sub_800D7290(uint32 actor_address, uint32 packet_address);
uint32 sub_800D7904(uint32 actor_address);

static uint32 sub_800D77F8(uint32 source_address, uint32 value, uint32 mode);


static uint32 sub_800CAF00_s15a(void);
uint32 sub_800CB658(uint32 actor_address);

uint32 sub_800DAE40(uint32 packet_address);

uint32 sub_800D861C(uint32 object_address, uint32 record_address);

uint32 sub_800CA4EC(uint32 actor_address, uint32 first_word, uint32 second_word, uint32 third_word, uint32 fourth_word, uint32 fifth_word, uint32 sixth_word);
uint32 sub_800CA7C8(uint32 first_word, uint32 second_word, uint32 third_word, uint32 fourth_word, uint32 fifth_word, uint32 sixth_word);

#endif
