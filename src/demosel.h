#ifndef DEMOSEL_H
#define DEMOSEL_H

#include "common.h"

uint32 demosel_update_text_record(uint32 actor_address, uint32 index);
uint32 demosel_draw_text_records(uint32 actor_address, uint32 ordering_address);
uint32 demosel_update_text_palette(uint32 actor_address);
uint32 demosel_update_disc_exit(uint32 actor_address);
sint32 demosel_update_disc_check(uint32 actor_address);
uint32 demosel_clear_words_2d4(uint32 actor_address);
uint32 demosel_clear_words_2f4(uint32 actor_address);
uint32 demosel_clear_text_palettes(uint32 actor_address);

uint32 demosel_set_panel_geometry(uint32 actor_address, uint32 x, uint32 y, uint32 width, uint32 height, uint32 shade, uint32 style);
uint32 demosel_copy_draw_packets(uint32 actor_address);

void demosel_initialize_logo_vectors(uint32 actor_address);
uint32 demosel_create_logo_actor(uint32 signal_address);
uint32 demosel_act_logo(uint32 actor_address);
uint32 demosel_draw_logo(uint32 actor_address, uint32 ordering_address);

uint32 demosel_initialize_textured_quad(uint32 unused_actor, uint32 texture_hash, uint32 packet_address, uint32 x0, uint32 y0, uint32 x1, uint32 y1, uint32 semi_transparent, uint32 uv_mode);
uint32 demosel_create_actor(uint32 unused_argument, uint32 script_context);
uint32 demosel_initialize_actor(uint32 actor_address, uint32 script_context);

uint32 demosel_act(uint32 actor_address);
void demosel_update_menu(uint32 actor_address);

uint32 demosel_initialize_font_record(uint32 actor_address, uint32 index);

#endif
