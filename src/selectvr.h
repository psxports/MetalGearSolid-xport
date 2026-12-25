#ifndef SELECTVR_H
#define SELECTVR_H

#include "common.h"

sint32 selectvr_save_native_progress(void);
sint32 selectvr_load_native_progress(void);

uint32 selectvr_update_fade(uint32 actor_address);
uint32 selectvr_match_message_codes(uint32 message_id, uint32 candidate_count, uint32 codes_address);
sint32 selectvr_initialize_fade(uint32 actor_address, uint32 flags, uint32 duration);
uint32 selectvr_create_fade(uint32 flags, uint32 duration);
uint32 selectvr_create_fade_from_script(uint32 message_id);
uint32 selectvr_option_integer(uint32 option);
uint32 selectvr_option_u16_or(uint32 option, uint32 default_value);
uint32 selectvr_option_u16(uint32 option);
uint32 selectvr_option_vector_or(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 selectvr_option_vector(uint32 option, uint32 vector_address);
uint32 selectvr_scroll_background(uint32 actor_address);
uint32 selectvr_upload_background(uint32 actor_address);
uint32 selectvr_initialize_background(uint32 actor_address, uint32 script_address);
uint32 selectvr_create_background(uint32 unused_argument, uint32 script_address);
uint32 selectvr_update_texture_quads(uint32 actor_address);
uint32 selectvr_upload_texture_quads(uint32 actor_address);
uint32 selectvr_initialize_texture_quads(uint32 actor_address, uint32 script_address);
uint32 selectvr_create_texture_background(uint32 unused_argument, uint32 script_address);
uint32 selectvr_update_menu_navigation(uint32 actor_address);
uint64 selectvr_initialize_menu(uint32 actor_address);
uint32 selectvr_update_pause_menu(uint32 actor_address);
uint32 selectvr_draw_menu_record(uint32 record_address);
uint32 selectvr_draw_menu_geometry(uint32 current_address, uint32 target_address, uint32 packets_address, uint32 panel_address);

uint32 selectvr_initialize_menu_item(uint32 record_address, const uint32 *procedure_override);
uint32 selectvr_update_menu_item(uint32 record_address);
uint32 selectvr_set_menu_item_states(uint32 category, uint32 selection);
uint32 selectvr_initialize_item_grid(uint32 category, uint32 selection);
uint32 selectvr_update_item_grid(uint32 category, uint32 selection);
uint32 selectvr_close_item_grid(void);
uint32 selectvr_crc32(uint32 bytes, uint32 data_address);
uint32 selectvr_import_progress(uint32 data_address);
uint32 selectvr_allocate_card_objects(void);
uint32 selectvr_free_card_objects(void);
uint32 selectvr_draw_animated_choices(uint32 output_address, uint32 control_address);
uint32 selectvr_draw_choice_list(uint32 output_address, uint32 descriptor_address);
uint32 selectvr_set_animated_text(uint32 index, uint32 x, uint32 y, sint32 duration, sint32 text_index);
uint32 selectvr_set_animated_choices(uint32 index, uint32 x, uint32 y, sint32 duration, uint32 descriptor_address);
uint32 selectvr_set_animated_line(uint32 index, uint32 first_x, uint32 first_y, uint32 second_x, uint32 second_y, sint32 duration);
uint32 selectvr_disable_card_object(uint32 index);
uint32 selectvr_set_animated_panel(uint32 x, uint32 y, uint32 width, uint32 height, sint32 duration);
uint32 selectvr_draw_actor_sprite(uint32 actor_address, uint32 ordering_address);
uint32 selectvr_close_card_info(uint32 info_address);
uint32 selectvr_allocate_card_info(uint32 pointer_address, uint32 count);
uint32 selectvr_initialize_card_choices(uint32 actor_address, uint32 title_address, uint32 info_address);
uint32 selectvr_initialize_confirmation(uint32 actor_address, uint32 strings_address, sint32 count, uint32 selected, uint32 title_address, uint32 info_address);
uint32 selectvr_update_choice_input(uint32 input_address, uint32 *result_address, uint32 info_address);
uint32 selectvr_free_card_font(uint32 actor_address);
uint32 selectvr_initialize_card_menu(uint32 descriptor_address, uint32 mode);
uint32 selectvr_begin_progress_save(uint32 context, uint32 slot);
uint32 selectvr_begin_progress_load(uint32 context);
uint32 selectvr_open_save_menu(uint32 descriptor_address);
uint32 selectvr_update_save_menu(uint32 input_address);
uint32 selectvr_close_save_menu(void);
uint32 selectvr_initialize_card_font(uint32 actor_address);
uint32 selectvr_update_card_menu(uint32 actor_address, uint32 input_address);
uint32 selectvr_draw_card_file_list(uint32 actor_address, uint32 ordering_address, uint32 info_address);
uint32 selectvr_update_card_objects(uint32 output_address);
uint32 selectvr_shift_extra_items_down(uint32 actor_address);
uint32 selectvr_restore_extra_items(uint32 actor_address);
uint32 selectvr_upload_selection_texture(void);
uint32 selectvr_begin_category_transition(uint32 actor_address);
uint32 selectvr_update_selection_panel(uint32 actor_address);
uint32 selectvr_disable_item_range(uint32 category, uint32 first_index, uint32 last_index);
uint32 selectvr_enable_all_items(void);
uint32 selectvr_update_menu_mode(uint32 actor_address);
uint32 selectvr_reset_menu_mode(uint32 actor_address);
uint32 selectvr_update_menu_input(uint32 actor_address);
uint32 selectvr_update_progress_labels(uint32 actor_address);
uint32 selectvr_apply_progress_unlocks(void);
uint32 selectvr_create_menu_actor(uint32 unused_argument, uint32 script_address);
uint32 selectvr_match_messages(uint32 message_id, sint32 candidate_count, uint32 codes_address);
uint32 selectvr_initialize_pause_actor(uint32 actor_address, uint32 script_address);
uint32 selectvr_create_pause_actor(uint32 owner_address, uint32 script_address);
uint32 selectvr_register_menu_texture_slices(void);
uint32 selectvr_start_card_task(uint32 mode);
uint32 selectvr_load_progress(uint32 directory_address, uint32 selection);
uint32 selectvr_card_request(uint32 request);
uint32 selectvr_card_worker(void);
uint32 selectvr_save_progress(uint32 directory_address);
uint32 selectvr_format_save_title(uint32 destination_address);
uint32 selectvr_serialize_progress(uint32 destination_address);
uint32 selectvr_build_dynamic_segment(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 selectvr_destroy_actors_for_arrays(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);

#endif
