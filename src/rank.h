#ifndef RANK_H
#define RANK_H

#include "common.h"

uint32 rank_initialize_font(uint32 actor_address, uint32 font_index);

uint32 rank_calculate_result(uint32 actor_address);

uint32 rank_initialize_textured_quad(uint32 actor_address, uint32 texture_hash, uint32 packet_address, uint32 x0, uint32 y0, uint32 x1, uint32 y1, uint32 semi_transparent, uint32 edge_mode);
uint32 rank_layout_panel(uint32 actor_address, uint32 x, uint32 y, uint32 width, uint32 height, uint32 color, uint32 mode);

sint32 rank_clear_secondary_visibility(uint32 actor_address);

uint32 rank_initialize_quad(uint32 unused_actor, uint32 packet_address, uint32 x0, uint32 y0, uint32 x1, uint32 y1, uint32 semi_transparent);
uint32 rank_destroy_actor(uint32 actor_address);
uint32 rank_create_actor(uint32 unused_argument, uint32 context_address);
uint32 rank_act(uint32 actor_address);
uint32 rank_handle_exit(uint32 actor_address);
sint32 rank_initialize_actor(uint32 actor_address, uint32 context_address);
uint32 rank_draw_text_records(uint32 actor_address, uint32 ordering_address);
uint32 rank_animate_intro(uint32 actor_address);
uint32 rank_draw_results(uint32 actor_address);
uint32 rank_fade_primary_packets(uint32 actor_address);
uint32 rank_draw_fading_results(uint32 actor_address);
uint32 rank_update_save_prompt(uint32 actor_address);

uint32 rank_update_text_record(uint32 actor_address, uint32 index);
uint32 rank_copy_draw_packets(uint32 actor_address);

uint32 rank_create_demo_loader(void);

uint32 rank_set_font_palette(uint32 actor_address, uint32 font_index, uint32 color);

uint32 rank_handle_dismiss_input(uint32 actor_address);

#endif
