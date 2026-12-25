#ifndef TITLE_H
#define TITLE_H

#include "common.h"

uint32 title_create_menu_actor(uint32 script_address);
sint32 title_initialize_menu_actor(uint32 actor_address, uint32 script_address);

uint32 title_update_menu_actor(uint32 actor_address);
uint32 title_process_menu_input(uint32 actor_address);
void title_update_menu_selection(uint32 actor_address);
uint32 title_update_option_procedure(uint32 actor_address);

uint32 title_scan_card_capacity(uint32 actor_address);

uint32 title_scan_card_unlocks(uint32 actor_address);

uint32 title_initialize_font_record(uint32 actor_address, uint32 index);
uint32 title_update_font_record(uint32 actor_address, uint32 index);

uint32 title_draw_difficulty_choices(uint32 actor_address, uint32 ordering_address);

uint32 title_animate_grayscale_vertical_texture(uint32 actor_address, uint32 packet_index);

uint32 title_scroll_grayscale_background(uint32 actor_address, uint32 packet_index);

uint32 title_update_disc_menu(uint32 actor_address);
uint32 title_update_disc_transition(uint32 actor_address);
uint32 title_draw_card_confirmation(uint32 actor_address, uint32 ordering_address);

uint32 title_draw_option_palettes(uint32 actor_address, uint32 ordering_address);

uint32 title_draw_font_sprites(uint32 actor_address, uint32 ordering_address);

uint32 title_update_logo_actor(uint32 actor_address);

uint32 title_draw_logo(uint32 actor_address, uint32 ordering_address);

uint32 title_initialize_black_texture_quad(uint32 texture_hash, uint32 packet_address, uint32 x0, uint32 y0, uint32 x1, uint32 y1, uint32 semi_transparent);
uint32 title_initialize_black_gouraud_texture_quad(uint32 texture_hash, uint32 packet_address, uint32 x0, uint32 y0, uint32 x1, uint32 y1, uint32 semi_transparent);

uint32 title_update_selection_palettes(uint32 actor_address);
uint32 title_destroy_menu_resources(uint32 actor_address);
uint32 title_initialize_textured_quad(uint32 unused_actor, uint32 texture_hash, uint32 packet_address, uint32 x0, uint32 y0, uint32 x1, uint32 y1, uint32 semi_transparent, uint32 edge_mode);

uint32 title_pulse_red_packet(uint32 actor_address, uint32 packet_index);
uint32 title_pulse_red_gouraud_quad(uint32 actor_address, uint32 packet_index);

uint32 title_animate_colored_background(uint32 actor_address, uint32 packet_index);

uint32 title_animate_vertical_texture(uint32 actor_address, uint32 packet_index);

uint32 title_scroll_background_segments(uint32 actor_address, uint32 packet_index);
uint32 title_fade_red_packet(uint32 actor_address, uint32 packet_index);
uint32 title_fade_delayed_packet(uint32 actor_address, uint32 packet_index);

uint32 title_fade_secondary_packet_pair(uint32 actor_address, uint32 packet_index);

uint32 title_fade_secondary_packet(uint32 actor_address, uint32 packet_index);
uint32 title_flash_primary_packet(uint32 actor_address, uint32 packet_index);

uint32 title_animate_background_segments(uint32 actor_address, uint32 packet_index);

uint32 title_prepare_background_segments(uint32 actor_address, uint32 packet_index);

uint32 title_set_quad_texture_left_width(uint32 packet_address, uint32 texture_address, uint32 width);
uint32 title_set_quad_texture_right_offset(uint32 packet_address, uint32 texture_address, uint32 offset);

void title_initialize_logo_vectors(uint32 actor_address);
uint32 title_create_logo_actor(uint32 argument);

uint32 title_update_color_cycle(uint32 actor_address);
uint32 title_fade_packet_pair_to_menu(uint32 actor_address, uint32 packet_index);

uint32 title_prepare_complementary_color(uint32 actor_address);
uint32 title_fade_packet_pair_to_state(uint32 actor_address, uint32 packet_index, uint32 next_state);

uint32 title_fade_menu_packets(uint32 actor_address);

uint32 title_update_rgb_from_direction(uint32 actor_address);

uint32 title_update_eye_animation(uint32 actor_address, uint32 packet_index);

uint32 title_copy_menu_packets(uint32 actor_address);
uint32 title_random_is_one(uint32 range);

uint32 title_set_texture_blend_mode(uint32 packet_address, uint32 blend_mode);
uint32 title_randomize_quad_texture_region(uint32 packet_address, uint32 texture_address, sint32 segments, uint32 width, uint32 height);

uint32 title_initialize_frame_geometry(uint32 actor_address, uint32 x, uint32 y, uint32 width, uint32 height, uint32 color, uint32 style);
uint32 title_initialize_secondary_frame_geometry(uint32 actor_address, uint32 x, uint32 y, uint32 width, uint32 height, uint32 color, uint32 style);

uint32 title_random_below(uint32 range);
uint32 title_set_quad_pair_green_tint(uint32 packet_address, uint32 first_color, uint32 second_color);

sint32 title_clear_menu_slots(uint32 actor_address);
sint32 title_clear_seventeen_slots(uint32 actor_address);
sint32 title_clear_nine_slots(uint32 actor_address);

uint32 title_set_font_palette(uint32 actor_address, uint32 font_index, uint32 color);

uint32 title_set_quad_pair_colors(uint32 packet_address, uint32 first_red, uint32 first_green, uint32 first_blue, uint32 second_red, uint32 second_green, uint32 second_blue);

#endif
