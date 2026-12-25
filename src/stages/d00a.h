#ifndef D00A_H
#define D00A_H

#include "../common.h"

uint32 sub_800C6218(uint32 actor_address);
uint32 sub_800C6438(uint32 actor_address);
uint32 sub_800C6BC8(uint32 actor_address, uint32 incoming_result);
void sub_800D108C(uint32 value);
uint32 sub_800D3BC0(void);
uint32 sub_800D5248(uint32 actor_address);
uint32 sub_800D5364(uint32 actor_address);
uint32 sub_800D4D40(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800D4ECC(uint32 argument, uint32 context);
uint32 sub_800D64B8(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800D65C0(uint32 argument, uint32 context);
uint32 sub_800D9A44(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800DA630(uint32 argument, uint32 context);
uint32 sub_800DB160(uint32 argument, uint32 context);
uint32 sub_800DD618(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800DD734(uint32 argument, uint32 context);
uint32 sub_800DF70C(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800DFD98(uint32 argument, uint32 context);
uint32 sub_800E2384(uint32 actor_address, uint32 unused_argument, uint32 unused_context);
uint32 sub_800E24A8(uint32 argument, uint32 context);
uint32 sub_800E0484(uint32 option);
uint32 sub_800E04A8(uint32 option, uint32 default_value);
uint32 sub_800E04F0(uint32 option);
uint32 sub_800E0514(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800E0594(uint32 option, uint32 vector_address);
uint32 sub_800E0674(void);
uint32 sub_800E0974(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
uint32 sub_800E05C4(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800E06B4(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800E19C0(uint32 actor_address);
sint32 sub_800E1C4C(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800E1D78(uint32 flags, uint32 duration);
uint32 sub_800E1E18(uint32 message_id);
uint32 sub_800E2DBC(uint32 time_value, uint32 enable_value);
uint32 sub_800E2E68(uint32 message_id);
sint32 sub_800E2AF0(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800E2720(uint32 actor_address);
uint32 sub_800C6040(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800D6720(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800DAC64(uint32 unused_parameter, uint32 vector_address);
sint32 sub_800DACBC(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800DAC2C(uint32 actor_address, uint32 incoming_result);
uint32 sub_800DA760(uint32 actor_address);

uint32 sub_800E1EC4(uint32 record_address, uint32 x, uint32 y, uint32 first_texture, uint32 second_texture);

uint32 sub_800E20A8(uint32 ordering_table, uint32 record_address);

uint32 sub_800E2298(uint32 actor_address);

uint32 sub_800E253C(uint32 actor_address);

uint32 sub_800E25D4(uint32 x, uint32 y, uint32 delay, uint32 duration, uint32 first_texture, uint32 second_texture);

uint32 sub_800E26F8(uint32 x, uint32 y, uint32 delay, uint32 duration, uint32 texture);

uint32 sub_800DD2AC(uint32 vertices_address, uint32 count, uint32 context);

uint32 sub_800E0CFC(uint32 resource, uint32 model_context, uint32 flags);

uint32 sub_800E0D98(uint32 resource, uint32 model_context);

#endif
