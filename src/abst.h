#ifndef ABST_H
#define ABST_H

#include "common.h"

uint32 abst_update_demo2_actor(uint32 actor_address);
uint32 abst_update_actor(uint32 actor_address);
uint32 abst_update_demo1_actor(uint32 actor_address);

uint32 abst_initialize_menu_font(uint32 actor_address, uint32 index);

uint32 abst_initialize_demo2_font(uint32 actor_address, uint32 index);

uint32 abst_initialize_demo1_font(uint32 actor_address, uint32 index);

uint32 abst_draw_demo2_menu(uint32 actor_address, uint32 ordering_address, uint32 shadows);

uint32 abst_draw_demo1_menu(uint32 actor_address, uint32 ordering_address, uint32 shadows);

uint32 abst_draw_menu(uint32 actor_address, uint32 ordering_address, uint32 shadows);

uint32 abst_load_menu_texture(uint32 texture_hash);
uint32 abst_load_demo1_texture(uint32 texture_hash);
uint32 abst_load_demo2_texture(uint32 texture_hash);

uint32 abst_update_character_actor(uint32 actor_address);
uint32 abst_draw_character_menu(uint32 actor_address, uint32 ordering_address);
uint32 abst_handle_character_menu(uint32 actor_address);

uint32 abst_create_demo_loader(void);

uint32 abst_update_logo_actor(uint32 actor_address);
uint32 abst_draw_logo(uint32 actor_address, uint32 ordering_address);

uint32 abst_initialize_character_font(uint32 actor_address, uint32 index);
uint32 abst_update_character_text_region(uint32 actor_address, uint32 index);
uint32 abst_create_logo_actor(uint32 completion_address);
void abst_initialize_logo_vectors(uint32 actor_address);

uint32 abst_update_character_menu_palette(uint32 actor_address);



uint32 abst_initialize_texture_quad(uint32 texture_hash, uint32 packet_address, uint32 x0, uint32 y0, uint32 x1, uint32 y1, uint32 semi_transparent, uint32 mode);

uint32 abst_draw_page_counter(uint32 actor_address);
uint32 abst_draw_demo2_page_counter(uint32 actor_address);

uint32 abst_update_text_region(uint32 actor_address, uint32 index);
uint32 abst_copy_menu_packets(uint32 actor_address);

uint32 abst_set_font_palette(uint32 actor_address, uint32 font_index, uint32 color);
uint32 abst_set_secondary_font_palette(uint32 actor_address, uint32 font_index, uint32 color);

uint32 abst_create_actor(uint32 script_address);
sint32 abst_load_actor(uint32 actor_address, uint32 script_address);
uint32 abst_create_character_actor(uint32 script_address);
sint32 abst_load_character_actor(uint32 actor_address, uint32 script_address);
uint32 abst_create_demo1_actor(uint32 script_address);
sint32 abst_load_demo1_actor(uint32 actor_address, uint32 script_address);
uint32 abst_create_demo2_actor(uint32 script_address);
sint32 abst_load_demo2_actor(uint32 actor_address, uint32 script_address);
uint32 abst_destroy_actor_resources(uint32 actor_address);
uint32 abst_destroy_demo1_resources(uint32 actor_address);
uint32 abst_destroy_demo2_resources(uint32 actor_address);

uint32 abst_initialize_demo1_texture_quad(uint32 texture_hash, uint32 packet_address, uint32 x0, uint32 y0, uint32 x1, uint32 y1, uint32 semi_transparent, uint32 mode);
uint32 abst_initialize_demo2_texture_quad(uint32 texture_hash, uint32 packet_address, uint32 x0, uint32 y0, uint32 x1, uint32 y1, uint32 semi_transparent, uint32 mode);
uint32 abst_update_demo1_text_region(uint32 actor_address, uint32 index);
uint32 abst_update_demo2_text_region(uint32 actor_address, uint32 index);

uint32 abst_copy_demo1_menu_packets(uint32 actor_address);
uint32 abst_copy_demo2_menu_packets(uint32 actor_address);

uint32 abst_initialize_frame_geometry(uint32 actor_address, uint32 x, uint32 y, uint32 width, uint32 height, uint32 color, uint32 style);

uint32 abst_initialize_demo1_frame_geometry(uint32 actor_address, uint32 x, uint32 y, uint32 width, uint32 height, uint32 color, uint32 style);
uint32 abst_initialize_demo2_frame_geometry(uint32 actor_address, uint32 x, uint32 y, uint32 width, uint32 height, uint32 color, uint32 style);

#endif
