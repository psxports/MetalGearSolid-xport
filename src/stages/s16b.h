#ifndef S16B_H
#define S16B_H

#include "../common.h"

uint32 sub_800C6B7C(uint32 option);
uint32 sub_800C6BA0(uint32 option, uint32 default_value);
uint32 sub_800C6BE8(uint32 option);
uint32 sub_800C6C0C(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800C6C8C(uint32 option, uint32 vector_address);
uint32 sub_800C6CBC(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800C6DAC(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800C706C(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800C68C0(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800C6634(uint32 actor_address);
uint32 sub_800C69EC(uint32 flags, uint32 duration);
uint32 sub_800C6A8C(uint32 message_id);

uint32 sub_800C7474(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800C7584(uint32 argument, uint32 context);

uint32 sub_800C60CC(uint32 actor_address);

uint32 sub_800C59E0(uint32 actor_address);

uint32 sub_800C5B14(uint32 actor_address);

uint32 sub_800C5BD8(uint32 actor_address);

uint32 sub_800C5C30(uint32 actor_address);

uint32 sub_800C5C78(uint32 actor_address, XportMemoryRef position_ref, XportMemoryRef rotation_ref, sint32 mode, uint32 context);

sint32 sub_800C610C(void);

uint32 sub_800C618C(uint32 actor_address);

uint32 sub_800C6348(uint32 actor_address);

uint32 sub_800C65C0(void);

uint32 sub_800C7AB8(void);

uint32 sub_800C7BB8(void);

uint32 sub_800C7BE8(void);

uint32 sub_800C7680(void);

uint32 sub_800C7860(uint32 actor_address, uint32 red, uint32 green, uint32 blue);

uint32 sub_800C7968(uint32 red, uint32 green, uint32 blue);

uint32 sub_800C7A18(void);

uint32 sub_800C73F4(uint32 actor_address);

#endif
