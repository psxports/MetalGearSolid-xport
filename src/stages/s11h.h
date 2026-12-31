#ifndef S11H_H
#define S11H_H

#include "../common.h"

uint32 sub_800CD78C(uint32 option);
uint32 sub_800CD7B0(uint32 option, uint32 default_value);
uint32 sub_800CD7F8(uint32 option);
uint32 sub_800CD81C(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800CD89C(uint32 option, uint32 vector_address);
uint32 sub_800CD8CC(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800CD9BC(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
sint32 sub_800CD4D0(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800CD244(uint32 actor_address);
uint32 sub_800CD5FC(uint32 flags, uint32 duration);
uint32 sub_800CD69C(uint32 message_id);
sint32 sub_800CE700(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800CE9CC(uint32 time_value, uint32 enable_value);
uint32 sub_800CEA78(uint32 message_id);
uint32 sub_800CE330(uint32 actor_address);
uint32 sub_800C9E00(uint32 unused_parameter, uint32 vector_address);
sint32 sub_800C9E58(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800CA2FC(uint32 argument, uint32 context);
uint32 sub_800C9DC8(uint32 actor_address, uint32 incoming_result);
uint32 sub_800C98FC(uint32 actor_address);

uint32 sub_800CEBA4(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CECB4(uint32 argument, uint32 context);

uint32 sub_800CE19C(uint32 actor_address);

uint32 sub_800CE29C(uint32 unused_argument, uint32 unused_context);

uint32 sub_800CF640(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CF710(uint32 argument, uint32 context);

uint32 sub_800CF490(uint32 actor_address);

uint32 sub_800CF58C(uint32 actor_address);

uint32 sub_800CF514(uint32 actor_address);

uint32 sub_800CD02C(uint32 resource, uint32 model_context, uint32 flags);

uint32 sub_800CD0C8(uint32 resource, uint32 model_context);

uint32 sub_800C92F8(uint32 actor_address);

uint32 sub_800CC040(uint32 object_address, uint32 resource, uint32 flags);

uint32 sub_800CD0E8(uint32 resource, uint32 model_context);

uint32 sub_800C8494(uint32 actor_address);

uint32 sub_800C85C8(uint32 actor_address);

uint32 sub_800C868C(uint32 actor_address);

uint32 sub_800C86E4(uint32 actor_address);

uint32 sub_800C872C(uint32 actor_address, XportMemoryRef position_ref, XportMemoryRef rotation_ref, sint32 mode, uint32 context);

sint32 sub_800C9338(void);

uint32 sub_800C93B8(uint32 actor_address);

uint32 sub_800C9574(uint32 actor_address);

uint32 sub_800C97EC(void);

static uint32 sub_800CF1E8(void);

uint32 sub_800CF2E8(void);

uint32 sub_800CF318(void);

uint32 sub_800CEDB0(void);

uint32 sub_800CEF90(uint32 actor_address, uint32 red, uint32 green, uint32 blue);

uint32 sub_800CF098(uint32 red, uint32 green, uint32 blue);

uint32 sub_800CF148(void);

uint32 sub_800CF860(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800CF99C(uint32 argument, uint32 context);


uint32 sub_800DCEB0(uint32 actor_address, uint32 argument);
uint32 sub_800DD068(uint32 argument);

static uint32 sub_800CEB24(uint32 actor_address);

static uint32 sub_800C6438_s11h(uint32 actor_address, uint32 second_argument, uint32 first_argument, uint32 columns, uint32 rows);
static uint32 sub_800C6678(uint32 first_argument, uint32 second_argument);

uint32 sub_800C6894(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800C6900(uint32 first_argument, uint32 second_argument);

uint32 sub_800C5F94(uint32 actor_address, uint32 identifier);

uint32 sub_800C6018(uint32 actor_address, uint32 identifier);

static uint32 sub_800C62B8(uint32 actor_address);
uint32 sub_800C6054(uint32 actor_address);
uint32 sub_800C6124(uint32 actor_address);

uint32 sub_800C5D3C(uint32 actor_address, uint32 identifier);

uint32 sub_800C8B78(uint32 actor_address);
uint32 sub_800C8DA8(uint32 actor_address);
uint32 sub_800C8E60(uint32 actor_address);

uint32 sub_800CA9A4(uint32 packets_address, uint32 actor_address, uint32 enabled, uint32 side, uint32 mode, uint32 count);
uint32 sub_800CB0F8(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument);

static uint32 sub_800CB214(uint32 first_argument, uint32 second_argument, uint32 third_argument);

uint32 sub_800CB2C4(uint32 saved_argument);

uint32 sub_800DC8D8(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument, uint32 fourth_argument);
uint32 sub_800DC970(uint32 first_argument, uint32 second_argument, uint32 third_argument, uint32 fourth_argument);

uint32 sub_800C8F28(uint32 actor_address, uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue);

uint32 sub_800C916C(uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue, uint32 unused_argument);

uint32 sub_800CA804(void);
uint32 sub_800CAF5C(uint32 actor_address);

uint32 sub_800DD974(uint32 packet_address);

uint32 sub_800CD168(uint32 object_address, uint32 record_address);

uint32 sub_800CA0B4(uint32 actor_address, uint32 first_word, uint32 second_word, uint32 third_word, uint32 fourth_word, uint32 fifth_word, uint32 sixth_word);
uint32 sub_800CA390(uint32 first_word, uint32 second_word, uint32 third_word, uint32 fourth_word, uint32 fifth_word, uint32 sixth_word);

#endif
