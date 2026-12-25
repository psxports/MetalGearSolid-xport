#ifndef PREOPE_H
#define PREOPE_H

#include "common.h"

uint32 preope_set_font_palette(uint32 actor_address, uint32 font_index, uint32 color);
uint32 preope_update_text_record(uint32 actor_address, uint32 index);
uint32 preope_update_text_palette(uint32 actor_address);
uint32 preope_act(uint32 actor_address);
uint32 preope_create_actor(uint32 unused_argument, uint32 script_context);
uint32 preope_update_menu(uint32 actor_address);
uint32 preope_update_child_actors(uint32 actor_address);
uint32 preope_create_first_child(uint32 script_context, uint32 completion_address, uint32 data_address);
uint32 preope_create_second_child(uint32 script_context, uint32 completion_address, uint32 data_address);

uint32 preope_draw_text_records(uint32 actor_address, uint32 ordering_address);
uint32 preope_copy_draw_packets(uint32 actor_address);

uint32 preope_set_panel_geometry(uint32 actor_address, uint32 x, uint32 y, uint32 width, uint32 height, uint32 shade, uint32 style);

uint32 preope_first_child_act(uint32 actor_address);
uint32 preope_first_child_destroy(uint32 actor_address);
uint32 preope_first_child_update_text_palette(uint32 actor_address);
uint32 preope_second_child_act(uint32 actor_address);
uint32 preope_second_child_destroy(uint32 actor_address);
uint32 preope_second_child_update_text_palette(uint32 actor_address);

uint32 preope_first_child_draw_counter(uint32 actor_address);

uint32 preope_second_child_draw_counter(uint32 actor_address);

sint32 preope_initialize_actor(uint32 actor_address, uint32 script_context);
uint32 preope_initialize_textured_quad(uint32 unused_actor, uint32 texture_hash, uint32 packet_address, uint32 x0, uint32 y0, uint32 x1, uint32 y1, uint32 semi_transparent, uint32 uv_mode);

uint32 preope_first_child_copy_draw_packets(uint32 actor_address);
uint32 preope_first_child_draw_text_records(uint32 actor_address, uint32 ordering_address);

uint32 preope_second_child_copy_draw_packets(uint32 actor_address);

uint32 preope_second_child_draw_text_records(uint32 actor_address, uint32 ordering_address);

uint32 preope_first_child_place_font_record(uint32 actor_address, uint32 record_index);
uint32 preope_first_child_update_text_record(uint32 actor_address, uint32 index);
uint32 preope_second_child_place_font_record(uint32 actor_address, uint32 record_index);
uint32 preope_second_child_update_text_record(uint32 actor_address, uint32 index);

uint32 preope_first_child_initialize_textured_quad(uint32 unused_actor, uint32 texture_hash, uint32 packet_address, uint32 x0, uint32 y0, uint32 x1, uint32 y1, uint32 semi_transparent, uint32 uv_mode);
uint32 preope_second_child_initialize_textured_quad(uint32 unused_actor, uint32 texture_hash, uint32 packet_address, uint32 x0, uint32 y0, uint32 x1, uint32 y1, uint32 semi_transparent, uint32 uv_mode);

uint32 preope_first_child_set_panel_geometry(uint32 actor_address, uint32 x, uint32 y, uint32 width, uint32 height, uint32 shade, uint32 style);
uint32 preope_second_child_set_panel_geometry(uint32 actor_address, uint32 x, uint32 y, uint32 width, uint32 height, uint32 shade, uint32 style);

uint32 preope_first_child_update_menu(uint32 actor_address);

uint32 preope_second_child_update_menu(uint32 actor_address);

sint32 preope_initialize_first_child(uint32 actor_address, uint32 script_context, uint32 completion_address, uint32 data_address);

sint32 preope_initialize_second_child(uint32 actor_address, uint32 script_context, uint32 completion_address, uint32 data_address);

/* Pending original bodies */
uint32 preope_second_child_initialize_font_record(uint32 actor_address, uint32 index);
uint32 preope_first_child_initialize_font_record(uint32 actor_address, uint32 index);
uint32 preope_initialize_font_record(uint32 actor_address, uint32 index);

sint32 preope_clear_six_slots(uint32 actor_address);
sint32 preope_clear_nine_slots(uint32 actor_address);

#endif
