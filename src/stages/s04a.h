#ifndef S04A_H
#define S04A_H

#include "../common.h"

uint32 sub_800DA490(uint32 option);
uint32 sub_800DA4B4(uint32 option, uint32 default_value);
uint32 sub_800DA4FC(uint32 option);
uint32 sub_800DA520(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800DA5A0(uint32 option, uint32 vector_address);
uint32 sub_800D5E08(void);
uint32 sub_800DA5D0(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800DA6C0(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
sint32 sub_800DBC58(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800DB9CC(uint32 actor_address);
uint32 sub_800DBD84(uint32 flags, uint32 duration);
uint32 sub_800DBE24(uint32 message_id);
uint32 sub_800C812C(uint32 unused_parameter, uint32 vector_address);

uint32 sub_800D32D4(uint32 value, uint32 incoming_result);

uint32 sub_800D7F60(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D8068(uint32 argument, uint32 context);

uint32 sub_800DBF50(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DC060(uint32 argument, uint32 context);

uint32 sub_800D6F88(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D7114(uint32 argument, uint32 context);

uint32 sub_800DC994(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DCA64(uint32 argument, uint32 context);

uint32 sub_800DC7E4(uint32 actor_address);

uint32 sub_800DC8E0(uint32 actor_address);

uint32 sub_800DC868(uint32 actor_address);

uint32 sub_800DAD08(uint32 resource, uint32 model_context, uint32 flags);

uint32 sub_800DADA4(uint32 resource, uint32 model_context);

uint32 sub_800D7894(uint32 actor_address);

uint32 sub_800C8CB4(uint32 actor_address, uint32 incoming_result);

uint32 sub_800C8304(uint32 actor_address);

uint32 sub_800C8524(uint32 actor_address);

uint32 sub_800DA284(uint32 argument, uint32 context);
uint32 sub_800DA05C(uint32 actor_address, uint32 unused_argument, uint32 context);

#endif
