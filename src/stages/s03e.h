#ifndef S03E_H
#define S03E_H

#include "../common.h"

uint32 sub_800CD154(uint32 option);
uint32 sub_800CD178(uint32 option, uint32 default_value);
uint32 sub_800CD1C0(uint32 option);
uint32 sub_800CD1E4(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800CD264(uint32 option, uint32 vector_address);
uint32 sub_800CD294(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800CD384(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800CD644(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800CDC58(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800CD9CC(uint32 actor_address);
uint32 sub_800CDD84(uint32 flags, uint32 duration);
uint32 sub_800CDE24(uint32 message_id);
sint32 sub_800CE2A0(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800CE56C(uint32 time_value, uint32 enable_value);
uint32 sub_800CE618(uint32 message_id);
uint32 sub_800CDED0(uint32 actor_address);
uint32 sub_800C8EE8(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800C9AA4(uint32 unused_parameter, uint32 vector_address);

uint32 sub_800CE978(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CEA48(uint32 argument, uint32 context);

uint32 sub_800CE7C8(uint32 actor_address);

uint32 sub_800CE8C4(uint32 actor_address);

uint32 sub_800CE84C(uint32 actor_address);

uint32 sub_800C8980(uint32 actor_address);

uint32 sub_800CB7D4(uint32 actor_address);

uint32 sub_800CB8C0(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CB2F4(uint32 actor_address);

uint32 sub_800CBAF4(uint32 argument, uint32 context);

uint32 sub_800C83C8(uint32 actor_address);

uint32 sub_800C84E4(uint32 actor_address);

uint32 sub_800C852C(uint32 actor_address, XportMemoryRef position_ref, XportMemoryRef rotation_ref, sint32 mode, uint32 context);

sint32 sub_800C89C0(void);

uint32 sub_800C8A40(uint32 actor_address);

uint32 sub_800C8BFC(uint32 actor_address);

uint32 sub_800C8E74(void);

static uint32 sub_800C8108(uint32 actor_address);

uint32 sub_800C804C(uint32 actor_address);

uint32 sub_800C8220(void);

sint32 sub_800C94E4(uint32 actor_address, uint32 context);
static uint32 sub_800C8294_s03e(uint32 actor_address);
uint32 sub_800C848C(uint32 actor_address);
uint32 sub_800C9820(uint32 unused_argument, uint32 script_address);

uint32 sub_800CCED4(uint32 actor_address, uint32 argument);
uint32 sub_800CD08C(uint32 argument);

uint32 sub_800C99B4(uint32 actor_address);

uint32 sub_800C5F04(uint32 actor_address);

uint32 sub_800C6138(void);

uint32 sub_800C7A8C(uint32 actor_address, uint32 second_argument, uint32 first_argument, uint32 columns, uint32 rows);
uint32 sub_800C7CCC(uint32 first_argument, uint32 second_argument);

static uint32 sub_800C75E8(uint32 actor_address, uint32 identifier);

uint32 sub_800C766C(uint32 actor_address, uint32 identifier);

uint32 sub_800C76A8(uint32 actor_address);
uint32 sub_800C7778(uint32 actor_address);
uint32 sub_800C790C(uint32 actor_address);

static uint32 sub_800C7390_s03e(uint32 actor_address, uint32 identifier);

#endif
