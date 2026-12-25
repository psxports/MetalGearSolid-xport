#ifndef S00A_H
#define S00A_H

#include "../common.h"

uint32 sub_800DB654(uint32 option);
uint32 sub_800DB678(uint32 option, uint32 default_value);
uint32 sub_800DB6C0(uint32 option);
uint32 sub_800DB6E4(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800DB764(uint32 option, uint32 vector_address);
uint32 sub_800D4020(void);
uint32 sub_800DB794(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800DB844(void);
uint32 sub_800DB884(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800DBB44(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800E0C84(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800E09F8(uint32 actor_address);
uint32 sub_800E0DB0(uint32 flags, uint32 duration);
uint32 sub_800E0E50(uint32 message_id);
sint32 sub_800E1B28(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800E1DF4(uint32 time_value, uint32 enable_value);
uint32 sub_800E1EA0(uint32 message_id);
uint32 sub_800E1758(uint32 actor_address);
uint32 sub_800C64A0(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800D69F0(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800D8114(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800D8CBC(uint32 unused_parameter, uint32 vector_address);

uint32 sub_800D14EC(uint32 value, uint32 incoming_result);

uint32 sub_800D6788(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D6890(uint32 argument, uint32 context);

uint32 sub_800E24DC(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E25EC(uint32 argument, uint32 context);

uint32 sub_800D51A0(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D532C(uint32 argument, uint32 context);

uint32 sub_800E3070(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E30E4(uint32 argument, uint32 context);

uint32 sub_800E2EE0(uint32 actor_address);

uint32 sub_800E0EFC(uint32 record_address, uint32 x, uint32 y, uint32 first_texture, uint32 second_texture);

uint32 sub_800E13BC(uint32 actor_address, uint32 unused_argument, uint32 unused_context);

uint32 sub_800E14E0(uint32 argument, uint32 context);

uint32 sub_800E10E0(uint32 ordering_table, uint32 record_address);

uint32 sub_800E12D0(uint32 actor_address);

uint32 sub_800E1574(uint32 actor_address);

uint32 sub_800E160C(uint32 x, uint32 y, uint32 delay, uint32 duration, uint32 first_texture, uint32 second_texture);

uint32 sub_800E1730(uint32 x, uint32 y, uint32 delay, uint32 duration, uint32 texture);

uint32 sub_800DA838(uint32 argument, uint32 context);

uint32 sub_800D9C4C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DAC38(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DAD54(uint32 argument, uint32 context);

uint32 sub_800DA8CC(uint32 vertices_address, uint32 count, uint32 context);

uint32 sub_800D8A7C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D8B8C(uint32 argument, uint32 context);

uint32 sub_800D8960(uint32 actor_address);



uint32 sub_800E2DC8(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E2E4C(uint32 argument, uint32 context);

uint32 sub_80034898(uint32 vector_address, sint32 effect, uint32 mode);

uint32 sub_80034AA0(uint32 vector_address, sint32 effect, sint32 range);

uint32 sub_800E2C1C(uint32 actor_address);

uint32 sub_800DC8EC(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DCF78(uint32 argument, uint32 context);

uint32 sub_800E07F0(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E0964(uint32 argument, uint32 context);

uint32 sub_800E342C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E34FC(uint32 argument, uint32 context);

uint32 sub_800E327C(uint32 actor_address);

uint32 sub_800E3378(uint32 actor_address);

uint32 sub_800E3300(uint32 actor_address);

uint32 sub_800DF7F4(uint32 resource, uint32 model_context, uint32 flags);

uint32 sub_800DF890(uint32 resource, uint32 model_context);

uint32 sub_800D60BC(uint32 actor_address);

uint32 sub_800C7028(uint32 actor_address, uint32 incoming_result);

uint32 sub_800C6678(uint32 actor_address);

uint32 sub_800C6898(uint32 actor_address);

#endif
