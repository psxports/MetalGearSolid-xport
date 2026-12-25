#ifndef S04C_H
#define S04C_H

#include "../common.h"

uint32 sub_800CEA40(uint32 option);
uint32 sub_800CEA64(uint32 option, uint32 default_value);
uint32 sub_800CEAAC(uint32 option);
uint32 sub_800CEAD0(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800CEB50(uint32 option, uint32 vector_address);
uint32 sub_800CEB80(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800CEC70(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800CEF30(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800CF75C(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800CF4D0(uint32 actor_address);
uint32 sub_800CF888(uint32 flags, uint32 duration);
uint32 sub_800CF928(uint32 message_id);
sint32 sub_800D00D0(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800D039C(uint32 time_value, uint32 enable_value);
uint32 sub_800D0448(uint32 message_id);
uint32 sub_800CFD00(uint32 actor_address);
uint32 sub_800C9A78(uint32 unused_parameter, uint32 vector_address);

uint32 sub_800D0DF0(void);

uint32 sub_800D0E04(void);

uint32 sub_800D0574(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D0684(uint32 argument, uint32 context);

uint32 sub_800D0A50(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D0CB4(uint32 argument, uint32 context);

uint32 sub_800CFB6C(uint32 actor_address);

uint32 sub_800CFC6C(uint32 unused_argument, uint32 unused_context);

uint32 sub_800D1E58(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D1F28(uint32 argument, uint32 context);

uint32 sub_800D1CA8(uint32 actor_address);

uint32 sub_800D1DA4(uint32 actor_address);

uint32 sub_800D1D2C(uint32 actor_address);

uint32 sub_800CF2B8(uint32 resource, uint32 model_context, uint32 flags);

uint32 sub_800CF354(uint32 resource, uint32 model_context);

uint32 sub_800D1420(uint32 actor_address, uint32 argument);

uint32 sub_800D14CC(uint32 argument, uint32 context);

uint32 sub_800D0D48(void);

uint32 sub_800D10E8(uint32 index);

uint32 sub_800D12E0(uint32 actor_address);

uint32 sub_800D0DBC(void);

uint32 sub_800D1160(uint32 index, uint32 repeat);

uint32 sub_800D0E28(void);

uint32 sub_800D1208(void);

uint32 sub_800D1220(uint32 request_next);

uint32 sub_800D12B4(void);

uint32 sub_800D1400(uint32 incoming_result);

uint32 sub_800C9310(uint32 actor_address);

uint32 sub_800CE60C(uint32 actor_address, uint32 unused_argument, uint32 context);

uint32 sub_800CE834(uint32 argument, uint32 context);

uint32 sub_800DA070(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DA358(uint32 argument, uint32 context);

#endif
