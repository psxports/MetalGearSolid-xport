#ifndef S08A_H
#define S08A_H

#include "../common.h"

uint32 sub_800D6D28(uint32 option);
uint32 sub_800D6D4C(uint32 option, uint32 default_value);
uint32 sub_800D6D94(uint32 option);
uint32 sub_800D6DB8(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800D6E38(uint32 option, uint32 vector_address);
uint32 sub_800D6E68(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800D6F18(void);
uint32 sub_800D6F58(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800D7218(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800D8E08(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800D8B7C(uint32 actor_address);
uint32 sub_800D8F34(uint32 flags, uint32 duration);
uint32 sub_800D8FD4(uint32 message_id);
sint32 sub_800D9450(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800D971C(uint32 time_value, uint32 enable_value);
uint32 sub_800D97C8(uint32 message_id);
uint32 sub_800D9080(uint32 actor_address);
uint32 sub_800CC474(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800CF780(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800D0470(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800D2204(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800D34F4(uint32 unused_parameter, uint32 vector_address);
sint32 sub_800D225C(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800D2700(uint32 argument, uint32 context);
uint32 sub_800D21CC(uint32 actor_address, uint32 incoming_result);
uint32 sub_800D1D00(uint32 actor_address);

uint32 sub_800C9D44(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CA024(uint32 argument, uint32 context);

uint32 sub_800CA21C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CA324(uint32 argument, uint32 context);

uint32 sub_800D9E04(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D9F14(uint32 argument, uint32 context);

uint32 sub_800DA138(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DA1AC(uint32 argument, uint32 context);

uint32 sub_800D9FA8(uint32 actor_address);

uint32 sub_800D8964(uint32 resource, uint32 model_context, uint32 flags);

uint32 sub_800D8A00(uint32 resource, uint32 model_context);

uint32 sub_800D152C(uint32 actor_address);

uint32 sub_800D15FC(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D19A4(uint32 argument, uint32 context);

uint32 sub_800D0574(uint32 actor_address, uint32 packet_address, uint32 count, uint32 texture_address, uint32 incoming_result);

uint32 sub_800D0634(uint32 actor_address, uint32 first_address, uint32 second_address);

uint32 sub_800D0814(uint32 actor_address);

uint32 sub_800C8B04(uint32 actor_address);

uint32 sub_800D885C(uint32 argument, uint32 context);

uint32 sub_800D86AC(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D2D28(uint32 argument, uint32 context);

uint32 sub_800D2BBC(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D77F4(uint32 argument, uint32 context);

uint32 sub_800D7760(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D7A4C(uint32 argument, uint32 context);

uint32 sub_800D79DC(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D1804(uint32 actor_address, uint32 position_address, uint32 direction_address, uint32 parameter);

uint32 sub_800D1B0C(uint32 position_address, uint32 direction_address, uint32 parameter);

uint32 sub_800D4620(uint32 actor_address, uint32 position_address, uint32 direction_address, uint32 parameter);

uint32 sub_800D4694(uint32 position_address, uint32 direction_address, uint32 parameter);

#endif
