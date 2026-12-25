#ifndef S11B_H
#define S11B_H

#include "../common.h"

uint32 sub_800CF968(uint32 option);
uint32 sub_800CF98C(uint32 option, uint32 default_value);
uint32 sub_800CF9D4(uint32 option);
uint32 sub_800CF9F8(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800CFA78(uint32 option, uint32 vector_address);
uint32 sub_800CFAA8(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800CFB98(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800CFE58(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800CF6AC(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800CF420(uint32 actor_address);
uint32 sub_800CF7D8(uint32 flags, uint32 duration);
uint32 sub_800CF878(uint32 message_id);
sint32 sub_800D05B0(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800D087C(uint32 time_value, uint32 enable_value);
uint32 sub_800D0928(uint32 message_id);
uint32 sub_800D01E0(uint32 actor_address);
uint32 sub_800C9DA0(uint32 unused_parameter, uint32 vector_address);
sint32 sub_800C9DF8(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800CA29C(uint32 argument, uint32 context);
uint32 sub_800C989C(uint32 actor_address);

uint32 sub_800D0A54(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D0B64(uint32 argument, uint32 context);

uint32 sub_800D1698(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D1768(uint32 argument, uint32 context);

uint32 sub_800D14E8(uint32 actor_address);

uint32 sub_800D15E4(uint32 actor_address);

uint32 sub_800D156C(uint32 actor_address);

uint32 sub_800C9298(uint32 actor_address);

#endif
