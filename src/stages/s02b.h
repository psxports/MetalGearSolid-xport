#ifndef S02B_H
#define S02B_H

#include "../common.h"

uint32 sub_800DE28C(uint32 option);
uint32 sub_800DE2B0(uint32 option, uint32 default_value);
uint32 sub_800DE2F8(uint32 option);
uint32 sub_800DE31C(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800DE39C(uint32 option, uint32 vector_address);
uint32 sub_800D634C(void);
uint32 sub_800DE3CC(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800DE4BC(uint32 destination_address, XportMemoryRef matrix, XportMemoryRef first_input, XportMemoryRef second_input);
uint32 sub_800DE77C(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800E3118(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800E2E8C(uint32 actor_address);
uint32 sub_800E3244(uint32 flags, uint32 duration);
uint32 sub_800E32E4(uint32 message_id);
sint32 sub_800E3760(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800E3A2C(uint32 time_value, uint32 enable_value);
uint32 sub_800E3AD8(uint32 message_id);
uint32 sub_800E3390(uint32 actor_address);
uint32 sub_800D7218(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800DB4A0(uint32 unused_parameter, uint32 vector_address);

uint32 sub_800D3818(uint32 value, uint32 incoming_result);

uint32 sub_800DB2F4(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DB3FC(uint32 argument, uint32 context);

uint32 sub_800E43CC(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E4630(uint32 argument, uint32 context);

uint32 sub_800D9BA4(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D9D30(uint32 argument, uint32 context);

uint32 sub_800DDAA8(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DDBC4(uint32 argument, uint32 context);

uint32 sub_800DD73C(uint32 vertices_address, uint32 count, uint32 context);

uint32 sub_800DBE08(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DBF18(uint32 argument, uint32 context);

uint32 sub_800DBCEC(uint32 actor_address);



uint32 sub_800E4F14(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E4FE4(uint32 argument, uint32 context);

uint32 sub_800E4D64(uint32 actor_address);

uint32 sub_800E4E60(uint32 actor_address);

uint32 sub_800E4DE8(uint32 actor_address);

uint32 sub_800DCD28(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DCFE0(uint32 argument, uint32 context);

uint32 sub_800DC8BC(uint32 actor_address);

uint32 sub_800DCC7C(uint32 actor_address);

uint32 sub_800E24B8(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E2808(uint32 argument, uint32 context);

uint32 sub_800E2410(uint32 actor_address);

uint32 sub_800E2C0C(uint32 object_address, uint32 resource, uint32 flags);

uint32 sub_800E2D10(uint32 resource, uint32 model_context);

uint32 sub_800E2458(uint32 actor_address);

uint32 sub_800E2AF8(uint32 actor_address);

uint32 sub_800E2118(uint32 actor_address);

uint32 sub_800E2C74(uint32 resource, uint32 model_context, uint32 flags);

uint32 sub_800DAC28(uint32 actor_address);

uint32 sub_800C91F8(uint32 actor_address, uint32 incoming_result);

uint32 sub_800C8848(uint32 actor_address);

uint32 sub_800C8A68(uint32 actor_address);

#endif
