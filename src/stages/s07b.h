#ifndef S07B_H
#define S07B_H

#include "../common.h"

uint32 sub_800E45A4(uint32 option);
uint32 sub_800E45C8(uint32 option, uint32 default_value);
uint32 sub_800E4610(uint32 option);
uint32 sub_800E4634(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800E46B4(uint32 option, uint32 vector_address);
uint32 sub_800E46E4(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800E4794(void);
uint32 sub_800E47D4(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800E4A94(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800E50A8(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800E4E1C(uint32 actor_address);
uint32 sub_800E51D4(uint32 flags, uint32 duration);
uint32 sub_800E5274(uint32 message_id);
sint32 sub_800E6278(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800E6544(uint32 time_value, uint32 enable_value);
uint32 sub_800E65F0(uint32 message_id);
uint32 sub_800E5EA8(uint32 actor_address);
uint32 sub_800E05B8(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800E234C(uint32 unused_parameter, uint32 vector_address);
sint32 sub_800E23A4(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800E2848(uint32 argument, uint32 context);
uint32 sub_800E2314(uint32 actor_address, uint32 incoming_result);
uint32 sub_800E1E48(uint32 actor_address);

uint32 sub_800DE088(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DE368(uint32 argument, uint32 context);

uint32 sub_800DE560(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DE668(uint32 argument, uint32 context);

uint32 sub_800E671C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E682C(uint32 argument, uint32 context);

uint32 sub_800E6BF8(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E6E5C(uint32 argument, uint32 context);

uint32 sub_800E54B8(uint32 actor_address);

uint32 sub_800E55B8(uint32 unused_argument, uint32 unused_context);

uint32 sub_800E564C(uint32 record_address, uint32 x, uint32 y, uint32 first_texture, uint32 second_texture);

uint32 sub_800E5B0C(uint32 actor_address, uint32 unused_argument, uint32 unused_context);

uint32 sub_800E5C30(uint32 argument, uint32 context);

uint32 sub_800E5830(uint32 ordering_table, uint32 record_address);

uint32 sub_800E5A20(uint32 actor_address);

uint32 sub_800E5CC4(uint32 actor_address);

uint32 sub_800E5D5C(uint32 x, uint32 y, uint32 delay, uint32 duration, uint32 first_texture, uint32 second_texture);

uint32 sub_800E5E80(uint32 x, uint32 y, uint32 delay, uint32 duration, uint32 texture);

uint32 sub_800E77E8(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E78B8(uint32 argument, uint32 context);

uint32 sub_800E7638(uint32 actor_address);

uint32 sub_800E7734(uint32 actor_address);

uint32 sub_800E76BC(uint32 actor_address);

uint32 sub_800E1674(uint32 actor_address);

uint32 sub_800E1744(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E1AEC(uint32 argument, uint32 context);

uint32 sub_800E06BC(uint32 actor_address, uint32 packet_address, uint32 count, uint32 texture_address, uint32 incoming_result);

uint32 sub_800E077C(uint32 actor_address, uint32 first_address, uint32 second_address);

uint32 sub_800E095C(uint32 actor_address);

uint32 sub_800DCE48(uint32 actor_address);

uint32 sub_800E194C(uint32 actor_address, uint32 position_address, uint32 direction_address, uint32 parameter);

uint32 sub_800E1C54(uint32 position_address, uint32 direction_address, uint32 parameter);

#endif
