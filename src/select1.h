#ifndef SELECT1_H
#define SELECT1_H

#include "common.h"

uint32 select1_change_selection(uint32 actor_address, uint32 delta, uint32 incoming_s2, uint32 incoming_s3);
uint32 select1_act(uint32 actor_address, uint32 incoming_s3);
sint32 select1_initialize_actor(uint32 actor_address, uint32 incoming_s2, uint32 incoming_s3);
uint32 select1_create_actor(uint32 actor_code, uint32 unused_context, uint32 incoming_s3);

#endif
