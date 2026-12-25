#ifndef CAMERA_H
#define CAMERA_H

#include "xport.h"

sint32 camera_save_native_picture(uint32 actor_address, uint32 picture_index);
sint32 camera_read_native_picture(uint32 picture_index);

uint32 camera_expand_picture_stream(uint32 unused_argument, uint32 output_address);
uint32 camera_initialize_picture_quads(uint32 actor_address);
uint32 camera_copy_display_packets(uint32 actor_address);
uint32 camera_load_texture(uint32 unused_argument, uint32 selection);
uint32 camera_initialize_frame_quads(uint32 actor_address);
uint32 camera_initialize_ghost_frame(uint32 actor_address);
uint32 camera_load_picture(uint32 actor_address);
uint32 camera_decode_picture(uint32 input_address, PSX_RECT *rectangle);
uint32 camera_create_actor(uint32 unused_argument, uint32 context);
sint32 camera_load_actor(uint32 actor_address, uint32 context);
uint32 camera_write_save_payload(uint32 destination_address);
void camera_set_label_layout(uint32 layout_address, uint32 x, uint32 y, uint32 texture_page);
uint32 camera_set_label_color(uint32 layout_address, uint32 red, uint32 green, uint32 blue);
uint32 camera_clear_actor_word_arrays(uint32 actor_address);
uint32 camera_clear_actor_middle_array(uint32 actor_address);
uint32 camera_link_label_draw_mode(uint32 output_address, uint32 layout_address);
uint32 camera_emit_label_glyphs(uint32 output_address, uint32 layout_address, const uint8 *text);

uint32 camera_set_panel_quads_400(uint32 actor_address, uint32 x, uint32 y, uint32 width, uint32 height, uint32 shade);

uint32 camera_set_panel_quads_200(uint32 actor_address, uint32 x, uint32 y, uint32 width, uint32 height, uint32 shade);
uint32 camera_update_panel_transition(uint32 actor_address);
uint32 camera_act(uint32 actor_address);
void camera_update_browser(uint32 actor_address);
uint32 camera_initialize_textured_quad(uint32 unused_actor, uint32 texture_hash, uint32 packet_address, uint32 x0, uint32 y0, uint32 x1, uint32 y1, uint32 semi_transparent, uint32 uv_mode);
uint32 camera_initialize_label_template(void);
void camera_destroy_actor(uint32 actor_address);
uint32 camera_handle_action_input(uint32 actor_address);
uint32 camera_handle_photo_confirmation(uint32 actor_address);
uint32 camera_draw_color_adjustments(uint32 actor_address);
void camera_update_color_menu(uint32 actor_address);
uint32 camera_handle_color_input(uint32 actor_address);

uint32 camera_handle_name_input(uint32 actor_address);

void camera_update_name_menu(uint32 actor_address);
uint32 camera_draw_formatted_label(uint32 output_address, uint32 layout_address, uint32 format_address, uint32 second_format_argument);

uint32 camera_update_photo_confirmation(uint32 actor_address);

#endif
