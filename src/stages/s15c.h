#ifndef S15C_H
#define S15C_H

#include "../common.h"

uint32 sub_800E2584(uint32 option);
uint32 sub_800E25A8(uint32 option, uint32 default_value);
uint32 sub_800E25F0(uint32 option);
uint32 sub_800E2614(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800E2694(uint32 option, uint32 vector_address);
uint32 sub_800E26C4(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800E2774(void);
uint32 sub_800E27B4(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800E2A74(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800E3D4C(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800E3AC0(uint32 actor_address);
uint32 sub_800E3E78(uint32 flags, uint32 duration);
uint32 sub_800E3F18(uint32 message_id);
sint32 sub_800E46C0(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800E498C(uint32 time_value, uint32 enable_value);
uint32 sub_800E4A38(uint32 message_id);
uint32 sub_800E42F0(uint32 actor_address);
uint32 sub_800D67D0(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800E05E4(uint32 unused_parameter, uint32 vector_address);

uint32 sub_800D6634(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D673C(uint32 argument, uint32 context);

uint32 sub_800E4B64(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E4C74(uint32 argument, uint32 context);

uint32 sub_800D565C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D57E8(uint32 argument, uint32 context);

uint32 sub_800E415C(uint32 actor_address);

uint32 sub_800E425C(uint32 unused_argument, uint32 unused_context);

uint32 sub_800E4FBC(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E508C(uint32 argument, uint32 context);

uint32 sub_800E4E0C(uint32 actor_address);

uint32 sub_800E4F08(uint32 actor_address);

uint32 sub_800E4E90(uint32 actor_address);

uint32 sub_800E2DFC(uint32 resource, uint32 model_context, uint32 flags);

uint32 sub_800E2E98(uint32 resource, uint32 model_context);

uint32 sub_800D5F68(uint32 actor_address);

uint32 sub_800C74E4(uint32 actor_address, uint32 incoming_result);

uint32 sub_800E54E0(uint32 argument, uint32 context);

uint32 sub_800E53E8(uint32 actor_address, uint32 argument, uint32 context);

#endif
