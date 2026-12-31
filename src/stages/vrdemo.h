#ifndef VRDEMO_H
#define VRDEMO_H

#include "../common.h"

uint32 sub_800C7344(uint32 option);
uint32 sub_800C7368(uint32 option, uint32 default_value);
uint32 sub_800C73B0(uint32 option);
uint32 sub_800C73D4(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800C7454(uint32 option, uint32 vector_address);
uint32 sub_800C7484(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800C7574(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800C7834(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800C7088(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800C6DFC(uint32 actor_address);
uint32 sub_800C71B4(uint32 flags, uint32 duration);
uint32 sub_800C7254(uint32 message_id);

uint32 sub_800CAD74(void);

uint64 sub_800C8A58(uint32 actor_address);

uint32 sub_800C90E4(uint32 owner_address, uint32 script_address);
uint32 sub_800C8F70(uint32 actor_address, uint32 script_address);

uint32 sub_800CB234(uint32 actor_address);

uint32 sub_800C7CE4(uint32 actor_address);

uint32 sub_800C7DE0(uint32 actor_address);


uint32 sub_800C8264(uint32 actor_address);

uint32 sub_800C83F0(uint32 actor_address);

uint32 sub_800C85C4(uint32 actor_address, uint32 script_address);

uint32 sub_800C7ED0(uint32 actor_address, uint32 script_address);

uint32 sub_800C8010(uint32 unused_argument, uint32 script_address);

uint32 sub_800C87FC(uint32 unused_argument, uint32 script_address);

uint32 sub_800C96D0(uint32 current_address, uint32 target_address, uint32 packets_address, uint32 panel_address);

uint32 sub_800C8880(uint32 actor_address);

uint32 sub_800C8AF0(uint32 actor_address);
uint32 sub_800C981C(uint32 record_address);

sint32 sub_800CB6FC(uint32 actor_address, uint32 script_address);
static uint32 sub_800CB7D8(uint32 script_address);

#endif
