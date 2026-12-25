#ifndef CHANGE_H
#define CHANGE_H

#include "common.h"

uint32 change_update_text_record(uint32 actor_address, uint32 index);
uint32 change_draw_text_records(uint32 actor_address, uint32 ordering_address);

uint32 change_update_text_palette(uint32 actor_address);

uint32 change_act(uint32 actor_address);
uint32 change_destroy_actor(uint32 actor_address);
uint32 change_initialize_actor(uint32 actor_address, uint32 script_context);
uint32 change_create_actor(uint32 unused_argument, uint32 script_context);
void change_initialize_logo_vectors(uint32 actor_address);
uint32 change_create_logo_actor(uint32 signal_address);

uint32 change_initialize_font_record(uint32 actor_address, uint32 index);
void change_update_disc_state(uint32 actor_address);


uint32 change_act_logo(uint32 actor_address);
uint32 change_draw_logo(uint32 actor_address, uint32 ordering_address);

#endif
