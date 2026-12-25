#ifndef S14E_H
#define S14E_H

#include "../common.h"

uint32 sub_800D8860(uint32 option);
uint32 sub_800D8884(uint32 option, uint32 default_value);
uint32 sub_800D88CC(uint32 option);
uint32 sub_800D88F0(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800D8970(uint32 option, uint32 vector_address);
uint32 sub_800D89A0(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800D8A50(void);
uint32 sub_800D8A90(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800D8D50(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800DDE58(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800DDBCC(uint32 actor_address);
uint32 sub_800DDF84(uint32 flags, uint32 duration);
uint32 sub_800DE024(uint32 message_id);
sint32 sub_800DE4A0(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800DE76C(uint32 time_value, uint32 enable_value);
uint32 sub_800DE818(uint32 message_id);
uint32 sub_800DE0D0(uint32 actor_address);
uint32 sub_800D5C94(uint32 unused_parameter, uint32 vector_address);

uint32 sub_800D0C28(uint32 value, uint32 incoming_result);

uint32 sub_800C9158(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800C9260(uint32 argument, uint32 context);

uint32 sub_800DE944(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DEA54(uint32 argument, uint32 context);

uint32 sub_800DEF3C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DEFB0(uint32 argument, uint32 context);

uint32 sub_800DEDAC(uint32 actor_address);

uint32 sub_800DEC94(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DED18(uint32 argument, uint32 context);

uint32 sub_80034898(uint32 vector_address, sint32 effect, uint32 mode);

uint32 sub_80034AA0(uint32 vector_address, sint32 effect, sint32 range);

uint32 sub_800DEAE8(uint32 actor_address);

uint32 sub_800D9AF8(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DA184(uint32 argument, uint32 context);

uint32 sub_800DB1C0(uint32 resource, uint32 model_context, uint32 flags);

uint32 sub_800DB25C(uint32 resource, uint32 model_context);

uint32 sub_800DB498(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DB574(uint32 argument, uint32 context);

uint32 sub_800DB608(uint32 start, uint32 extent);

uint32 sub_800C7C4C(uint32 actor_address);

uint32 sub_800D0BA4(uint32 actor_address);

uint32 sub_800D0C00(uint32 index);

uint32 sub_800C88A0(uint32 actor_address);

uint32 sub_800C8918(uint32 actor_address);

#endif
