#ifndef SOUND_H
#define SOUND_H

#include "common.h"

/* Native data setup for the active sound overlay */
void sound_initialize_data(void);
uint32 sound_act(uint32 actor_address, uint32 incoming_s3);

uint32 sound_select_record(uint32 actor_address, uint32 delta, uint32 incoming_s2, uint32 incoming_s3);
sint32 sound_initialize_actor(uint32 actor_address, uint32 incoming_s2, uint32 incoming_s3);
uint32 sound_create_actor(uint32 actor_code, uint32 incoming_s3);

#endif
