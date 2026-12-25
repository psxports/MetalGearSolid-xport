#ifndef S03D_H
#define S03D_H

#include "../common.h"

uint32 sub_800DA9C0(uint32 option);
uint32 sub_800DA9E4(uint32 option, uint32 default_value);
uint32 sub_800DAA2C(uint32 option);
uint32 sub_800DAA50(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800DAAD0(uint32 option, uint32 vector_address);
uint32 sub_800D4E20(void);
uint32 sub_800DAB00(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800DABF0(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800DAEB0(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800DBF70(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800DBCE4(uint32 actor_address);
uint32 sub_800DC09C(uint32 flags, uint32 duration);
uint32 sub_800DC13C(uint32 message_id);
sint32 sub_800DCDF8(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800DD0C4(uint32 time_value, uint32 enable_value);
uint32 sub_800DD170(uint32 message_id);
uint32 sub_800DCA28(uint32 actor_address);
uint32 sub_800D8804(uint32 unused_parameter, uint32 vector_address);

void sub_800C9080(uint32 actor_address);

uint32 sub_800D6DC8(uint32 value, uint32 incoming_result);

uint32 sub_800CBA2C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CBD0C(uint32 argument, uint32 context);

uint32 sub_800CBF04(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CC00C(uint32 argument, uint32 context);

uint32 sub_800DD29C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DD3AC(uint32 argument, uint32 context);

uint32 sub_800DD778(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DD9DC(uint32 argument, uint32 context);

uint32 sub_800DE368(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DE438(uint32 argument, uint32 context);

uint32 sub_800DE1B8(uint32 actor_address);

uint32 sub_800DE2B4(uint32 actor_address);

uint32 sub_800DE23C(uint32 actor_address);

uint32 sub_800DA6E8(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DA8E8(uint32 argument, uint32 context);

uint32 sub_800DC6A4(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DC724(uint32 argument, uint32 context);

uint32 sub_800DC7B8(uint32 incoming_result);

uint32 sub_800CA7EC(uint32 actor_address);

#endif
