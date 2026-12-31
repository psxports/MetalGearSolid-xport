#ifndef S15B_H
#define S15B_H

#include "../common.h"

uint32 sub_800CC6B8(uint32 option);
uint32 sub_800CC6DC(uint32 option, uint32 default_value);
uint32 sub_800CC724(uint32 option);
uint32 sub_800CC748(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800CC7C8(uint32 option, uint32 vector_address);
uint32 sub_800CC7F8(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800CC8A8(void);
uint32 sub_800CC8E8(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
sint32 sub_800CD3D4(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800CD148(uint32 actor_address);
uint32 sub_800CD500(uint32 flags, uint32 duration);
uint32 sub_800CD5A0(uint32 message_id);
uint32 sub_800C7394(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800CA338(uint32 unused_parameter, uint32 vector_address);

uint32 sub_800CD6CC(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CD7DC(uint32 argument, uint32 context);

uint32 sub_800CE5A4(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CE628(uint32 argument, uint32 context);

uint32 sub_80034898(uint32 vector_address, sint32 effect, uint32 mode);

uint32 sub_80034AA0(uint32 vector_address, sint32 effect, sint32 range);

uint32 sub_800CE3F8(uint32 actor_address);

uint32 sub_800CE970(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CEA40(uint32 argument, uint32 context);

uint32 sub_800CE7C0(uint32 actor_address);

uint32 sub_800CE8BC(uint32 actor_address);

uint32 sub_800CE844(uint32 actor_address);

uint32 sub_800CCF30(uint32 resource, uint32 model_context, uint32 flags);

uint32 sub_800CCFCC(uint32 resource, uint32 model_context);

uint32 sub_800C6C2C(uint32 actor_address);

uint32 sub_800C90C4(uint32 actor_address);

uint32 sub_800C91B0(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800C8BE4(uint32 actor_address);

uint32 sub_800C93E4(uint32 argument, uint32 context);

uint32 sub_800CCFEC(uint32 resource, uint32 model_context);

uint32 sub_800C6540(uint32 actor_address);

uint32 sub_800C6674(uint32 actor_address);

uint32 sub_800C6738(uint32 actor_address);

uint32 sub_800C6790(uint32 actor_address);

uint32 sub_800C67D8(uint32 actor_address, XportMemoryRef position_ref, XportMemoryRef rotation_ref, sint32 mode, uint32 context);

sint32 sub_800C6C6C(void);

uint32 sub_800C6CEC(uint32 actor_address);

uint32 sub_800C6EA8(uint32 actor_address);

uint32 sub_800C7120(void);

static uint32 sub_800CAC10(uint32 argument, uint32 context);
uint32 sub_800CA948(uint32 actor_address, uint32 argument, uint32 context);


static sint32 sub_800CA464(uint32 actor_address, uint32 context);
uint32 sub_800CA4CC(uint32 unused_argument, uint32 script_address);

uint32 sub_800CB130(uint32 actor_address, uint32 argument);
uint32 sub_800CB2E8(uint32 argument);

static uint32 sub_800C72A4(uint32 actor_address);

static uint32 sub_800CD64C_s15b(uint32 actor_address);

uint32 sub_800C620C(uint32 actor_address, uint32 second_argument, uint32 first_argument, uint32 columns, uint32 rows);
uint32 sub_800C644C(uint32 first_argument, uint32 second_argument);

uint32 sub_800C5D68(uint32 actor_address, uint32 identifier);

static uint32 sub_800C5DEC(uint32 actor_address, uint32 identifier);

uint32 sub_800C5E28(uint32 actor_address);
uint32 sub_800C5EF8(uint32 actor_address);
uint32 sub_800C608C(uint32 actor_address);

uint32 sub_800C5B10(uint32 actor_address, uint32 identifier);

uint32 sub_800CD06C(uint32 object_address, uint32 record_address);

#endif
