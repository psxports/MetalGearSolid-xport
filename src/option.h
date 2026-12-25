#ifndef OPTION_H
#define OPTION_H

#include "common.h"

uint32 option_initialize_font(uint32 actor_address, uint32 index);

uint32 option_act(uint32 actor_address);

uint32 option_update_menu(uint32 actor_address);

uint32 option_change_menu_state(uint32 actor_address, uint32 direction);
uint32 option_update_category_input(uint32 actor_address);

sint32 option_toggle_setting(uint32 actor_address);

uint32 option_draw_menu_text(uint32 actor_address, uint32 ordering_address);

uint32 option_set_panel_geometry(uint32 actor_address, uint32 x, uint32 y, uint32 width, uint32 height, uint32 shade, uint32 style);

sint32 option_update_layout(uint32 actor_address);

uint32 option_initialize_textured_quad(uint32 unused_actor, uint32 texture_hash, uint32 packet_address, uint32 x0, uint32 y0, uint32 x1, uint32 y1, uint32 semi_transparent, uint32 uv_mode);

uint32 option_update_toggle_highlight(uint32 actor_address);
uint32 option_create_actor(uint32 unused_argument, uint32 context_address);
uint32 option_destroy_actor(uint32 actor_address);
sint32 option_initialize_actor(uint32 actor_address, uint32 context_address);

uint32 option_copy_draw_packets(uint32 actor_address);

uint32 option_draw_text_records(uint32 actor_address, uint32 ordering_address);

uint32 option_update_text_record(uint32 actor_address, uint32 index);
uint32 option_update_selection_highlight(uint32 actor_address);

uint32 option_set_font_palette(uint32 actor_address, uint32 font_index, uint32 color);

#endif
