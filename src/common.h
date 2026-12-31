#ifndef COMMON_H
#define COMMON_H

#include "xport.h"
#include "xport_trace.h"
#include "psx.h"

typedef struct GCL_ARGUMENTS
{
    uint16 count;
    XportMemoryRef values;
} GCL_ARGUMENTS;

uint32 set_quad_texture(uint32 texture_hash, uint32 packet_address);

uint32 draw_textured_sprite(uint32 packet_address, uint32 x, uint32 y, uint32 texture_hash, uint32 color, uint32 ordering_address);

uint32 request_demo_from_script(void);
uint32 update_demo_loader(uint32 actor_address);
uint32 gcl_next_integer(void);
uint32 gcl_option_integer_or(uint32 option, uint32 default_value);
uint32 return_zero(void);
uint32 preserve_result(uint32 incoming_result);
uint32 free_record_word_24(uint32 record_address, uint32 incoming_result);
uint32 build_background_sprite(uint32 actor_address, uint32 texture_hash, uint32 packet_address, uint32 x, uint32 y);
uint32 build_texture_quad(uint32 unused_argument, uint32 texture_address, uint32 packet_address, uint32 u, uint32 v, uint32 width, uint32 height, uint32 x, uint32 y);
uint32 initialize_menu_texture_pair(uint32 record_address, const uint32 *availability_override, uint32 flags);
uint32 execute_menu_record(uint32 record_address, uint32 incoming_result);
uint32 execute_menu_item(uint32 record_address, uint32 incoming_result);
uint32 advance_menu_rectangle(uint32 destination_address, uint32 current_address, uint32 target_address);
uint32 draw_menu_frame(uint32 packets_address, uint32 panel_address, uint32 x, uint32 y, uint32 width, uint32 height);
uint32 draw_animated_text(uint32 output_address, uint32 control_address);
uint32 draw_animated_line(uint32 output_address, uint32 control_address);
uint32 draw_animated_panel(uint32 output_address, uint32 control_address);
uint32 draw_selection_panel(uint32 actor_address, uint32 x, uint32 y, uint32 width, uint32 height);
uint32 update_menu_quad_rectangle(uint32 actor_address, XportMemoryRef rectangle);
uint32 initialize_menu_frame_packets(uint32 packets_address, uint32 panels_address, uint32 clut);
uint32 initialize_embedded_menu_packets(uint32 object_address, uint32 clut);
uint32 lookup_texture_resource(uint32 *descriptor, uint32 pixel_key, uint32 palette_key);
uint32 address_in_stride16_array(uint32 address, uint32 count, uint32 first_address);
uint32 cached_address_in_stride48_array(uint32 address, uint32 count, uint32 first_address);
uint32 draw_movie_shade(uint32 level);
uint32 queue_demo_request(uint32 request_id, uint32 script_address, uint32 mode);
uint32 reset_demo_request(void);

uint32 finish_logo_actor(void);
sint32 stream_playback_status(void);
uint32 function_8008b188(void);
uint32 enable_cd_audio(void);
uint32 disable_cd_audio(void);
uint32 exit_current_task(void);

uint32 link_fullscreen_shade(uint32 actor_address, uint32 ordering_address, uint32 color);

uint32 initialize_black_textured_quad(uint32 packet_address, uint32 x0, uint32 y0, uint32 x1, uint32 y1, uint32 semi_transparent);

uint32 set_font_array_28_palette(uint32 actor_address, uint32 font_index, uint32 color);
uint32 set_font_array_2d0_palette(uint32 actor_address, uint32 font_index, uint32 color);
uint32 set_font_array_324_palette(uint32 actor_address, uint32 font_index, uint32 color);

uint32 read_record_word_28(uint32 record_address);
sint32 clear_nine_panel_flags(uint32 actor_address);
uint32 copy_card_directory_suffix(uint32 destination_address, uint32 record_address);
uint32 brighten_graph_packet_pair(uint32 actor_address, uint32 first_packet, uint32 second_packet);
uint32 crossfade_three_to_one_graph_quads(uint32 actor_address);
uint32 crossfade_one_to_three_graph_quads(uint32 actor_address);
uint32 actor_new(uint32 priority, uint32 bytes);
uint32 initialize_actor(uint32 priority, uint32 actor_address, uint32 release_address);
uint32 initialize_actor_lists(void);
uint32 initialize_actor_system(void);
uint32 clear_resource_loaders(void);
uint32 reset_controller_state(void);
uint32 reset_message_and_controller_state(void);
void set_task_hangup_callback(uint32 callback_address);
uint32 actor_link(uint32 priority, uint32 actor_address, uint32 free_callback_address);
void actor_set_named(uint32 actor_address, uint32 act_address, uint32 destroy_address, uint32 name_address);
uint32 actor_destroy(uint32 actor_address);
uint32 request_actor_destruction(uint32 actor_address);
void destroy_actor_primitive(uint32 actor_address);
void destroy_actor_primitive_pair(uint32 actor_address);
void graphics_dequeue_primitive(uint32 primitive_address);
void graphics_free_primitive(uint32 primitive_address);
uint32 restore_resident_memory_top(void);
uint32 allocate_resident_block(uint32 bytes);
uint32 swap_controller_buttons(uint32 buttons, uint32 first, uint32 second);
uint32 remap_controller_buttons(uint32 buttons);
uint32 map_analog_buttons(uint32 *buttons, const uint8 *report);
/* Disc zero reloads the selected DATA root and fails if none is selected */
sint32 load_native_disc_resources(uint32 disc);
const char *resolve_native_resource_sector(uint32 sector, uint32 *byte_offset, uint32 *sector_bytes);
sint32 read_native_resource_extent(uint32 sector, uint32 destination_address, uint32 bytes);
uint32 begin_resource_read(uint32 destination_address, uint32 sector, uint32 bytes, uint32 callback_address);
uint32 resource_read_remaining(void);
typedef uint32 (*RESOURCE_READ_CALLBACK)(uint32 callback_address, uint32 request_address);
sint32 step_native_resource_request(RESOURCE_READ_CALLBACK dispatch);
uint32 dispatch_resource_read_callback(uint32 callback_address, uint32 request_address);
uint32 update_stage_index_read(uint32 request_address);
uint32 update_stage_header_read(uint32 request_address);
uint32 update_stage_resource_read(uint32 request_address);
uint32 update_wave_load_stream(uint32 data_end_address);
uint32 update_demo_resource_read(uint32 request_address);
uint32 process_stage_resource_record(uint32 record_address, uint32 request_address);
uint32 finish_sound_resource_load(void);
uint32 finish_wave_resource_load(void);
uint32 begin_song_resource_load(void);
uint32 get_effect_resource_buffer(void);
uint32 begin_wave_resource_load(void);



uint32 clear_cached_resource_keys(void);
void reset_graphics_cache(void);
uint32 string_code(uint32 string_address);
uint32 stage_set_request(uint32 stage_code, uint32 name_address);
uint32 function_8008ee9c(uint32 card_index, uint32 value);
uint32 function_8008eee8(uint32 card_index, uint32 value);
uint32 function_8008ef50(uint32 card_index);
uint32 find_texture(uint32 texture_hash);
uint32 texture_get_rectangle(uint32 texture_address, XportMemoryRef rectangle);
uint32 texture_get_palette_rectangle(uint32 texture_address, XportMemoryRef rectangle);
uint32 register_texture(uint32 texture_hash, uint32 depth, uint32 blend, XportMemoryRef rectangle, XportMemoryRef palette_rectangle, uint32 palette_colors);
uint32 gcl_get_option(uint32 option);
uint32 gcl_next_parameter(void);
uint32 gcl_parameter_to_int(uint32 parameter_address);
uint32 gcl_parameter_to_vector(uint32 parameter_address, uint32 vector_address);
uint32 graphics_new_primitive(uint32 type, uint32 count, uint32 channel, uint32 vertices_address, uint32 rectangle_address);
void configure_custom_primitive(uint32 packet_bytes, uint32 vertices, uint32 position_offset, uint32 flags);
void graphics_queue_primitive(uint32 primitive_address);
uint32 function_80034b24(uint32 command, uint32 argument);
uint32 function_8003483c(uint32 channel, uint32 volume, uint32 sound);
uint32 diagnostic_print(uint32 format_address, ...);
uint32 free_heap2_block(uint32 block_address);
uint32 allocate_heap2_block(uint32 bytes);
uint32 allocate_heap_block(uint32 heap_index, uint32 bytes);
uint32 allocate_heap_block_with_owner(uint32 heap_index, uint32 bytes, uint32 owner_address);
uint32 free_heap_block(uint32 heap_index, uint32 block_address);
uint32 remove_heap_records(uint32 heap_address, uint32 record_address, uint32 count);
sint32 load_briefing_archive_extent(uint32 sector, uint32 requested_bytes, uint32 destination_address);
uint32 load_texture(uint32 data_address, uint32 texture_hash);
uint32 suspend_current_task(void);
void advance_value_delta_pairs(uint32 pair_address, sint32 count);
uint32 draw_small_text(uint32 output_address, XportMemoryRef layout, XportMemoryRef text);
uint32 align_text_sprites(uint32 first_address, uint32 end_address, uint32 x, uint32 width, uint32 flags);
uint32 get_sprite_resource(uint32 index);
uint32 load_sprite_resources(XportMemoryRef descriptor, uint32 image_index, uint32 palette_index);
uint32 initialize_small_font(void);
uint32 draw_text(uint32 output_address, uint32 *layout, XportMemoryRef text);
uint32 draw_fixed_textured_quad(uint32 output_address, uint32 descriptor_address);
uint32 card_read_file(uint32 card_index, uint32 name_address, uint32 offset, uint32 destination_address, uint32 bytes);
sint32 card_operation_status(void);
uint32 wait_task(uint32 ticks);
uint32 configure_task_stack(uint32 task_id, uint32 stack_top, uint32 bytes);
uint32 start_task(uint32 task_id, uint32 entry_address, uint32 stack_top);
uint32 serialize_game_state(uint32 destination_address);
uint32 restore_game_state(uint32 source_address);
uint32 commit_backup_state_halfword(uint32 source_address);
sint32 save_game(uint32 heap_index);
sint32 load_game(void);
sint32 save_record(uint32 kind, uint32 index, const void *data, uint32 bytes);
sint32 load_record(uint32 kind, uint32 index, void *data, uint32 capacity);
sint32 list_save_records(uint32 kind, uint32 *indices, uint32 capacity);
sint32 delete_save_record(uint32 kind, uint32 index);
sint32 save_captured_picture(uint32 picture_index, uint32 picture_number);
uint32 compress_captured_picture(uint32 actor_address);
void update_picture_capture(uint32 actor_address);
uint32 act_picture_camera(uint32 actor_address);
uint32 create_picture_camera(uint32 control_address, uint32 parent_address);
uint32 load_picture_camera(uint32 actor_address, uint32 control_address, uint32 parent_address);
uint32 destroy_picture_camera(uint32 actor_address);
uint32 restore_goggle_joint_angles(uint32 object_address, uint32 first_angle_address, uint32 second_angle_address);
uint32 initialize_character_object(uint32 object_address, uint32 resource_hash, uint32 flags, uint32 configuration);
uint32 attach_character_object_joint(uint32 object_address, uint32 parent_address, sint32 joint_index);
uint32 set_character_object_context(uint32 object_address, uint32 context_address, uint32 incoming_result);
uint32 prepare_goggle_joint_angles(uint32 object_address, uint32 first_angle_address, uint32 second_angle_address);
uint32 update_picture_camera_input(uint32 actor_address);
uint32 test_photo_capture_spot(void);
uint32 point_visibility_test(uint32 point_address);
uint32 initialize_photo_capture_heaps(void);
uint64 change_viewport_size(sint32 width, sint32 height);
uint32 create_sight_actor(uint32 name_hash, uint32 group_hash, uint32 position_address, sint16 parameter, uint32 configuration);
uint32 initialize_picture_transform_table(void);
uint32 compress_picture_region(uint32 actor_address, const sint16 rectangle[4], uint32 quantization);
uint32 expand_picture_block(uint32 input_address, uint32 output_address);
uint32 encode_picture_block(uint32 actor_address, uint32 input_address, uint32 quantization);
uint32 prepare_picture_planes(uint32 input_address, uint32 luma_address, uint32 first_chroma_address, uint32 second_chroma_address);
uint32 split_picture_luma(uint32 input_address, uint32 top_left_address, uint32 top_right_address, uint32 bottom_left_address, uint32 bottom_right_address);
uint32 reduce_picture_chroma(uint32 first_input_address, uint32 second_input_address, uint32 first_output_address, uint32 second_output_address);
uint32 transform_picture_coefficients(uint32 actor_address, uint32 input_address, uint32 output_address);
uint32 quantize_picture_coefficients(uint32 input_address, uint32 output_address, uint32 quantization);
uint32 write_picture_coefficients(uint32 actor_address, uint32 input_address, uint32 quantization);
uint32 write_stage_history_to_save(uint32 destination_address);
uint32 restore_stage_history(uint32 source_address);
uint32 saved_game_checksum(uint32 bytes, XportMemoryRef data);
uint32 write_game_save_payload(uint32 destination_address);
void gcl_set_context(uint32 context_address);
uint32 gcl_assign_variable(uint32 definition_address, uint32 value);
uint32 gcl_parameter_to_string(uint32 parameter_address);
uint32 gcl_read_variable(uint32 definition_address, XportMemoryRef type, XportMemoryRef value);
uint32 gcl_argument_value(sint32 index);
uint32 gcl_decode_parameter(uint32 parameter_address, XportMemoryRef type, XportMemoryRef value);
uint32 gcl_evaluate_expression(uint32 expression_address, XportMemoryRef result);
uint32 gcl_apply_operator(uint32 operation, uint32 left, uint32 right);
uint32 gcl_load_selected_script(uint32 data_address, uint32 key);
uint32 gcl_select_scenario(uint32 demo);
uint32 gcl_start(void);
uint32 gcl_load_script(uint32 data_address);
uint32 gcl_initialize_parser(void);
uint32 gcl_initialize_variables(void);
uint32 gcl_initialize_basic_commands(void);
uint32 gcl_convert_procedure_index(uint32 records_address);
uint32 gcl_reset_argument_stack(void);
uint32 gcl_reset_parameter_stack(void);
uint32 gcl_register_command_list(uint32 list_address);
uint32 gcl_push_arguments(XportMemoryRef arguments);
void gcl_restore_argument_stack(uint32 stack_address);
uint32 gcl_find_procedure(uint32 procedure);
uint32 gcl_execute_block(uint32 code_address, XportMemoryRef arguments);
uint32 gcl_exec_procedure_ref(uint32 procedure, XportMemoryRef arguments);
uint32 gcl_exec_procedure_unconditionally(uint32 procedure, XportMemoryRef arguments);
uint32 gcl_execute_main(void);
uint32 gcl_schedule_code(uint32 code, XportMemoryRef arguments, sint32 delay);
uint32 gcl_update_delayed_code(uint32 actor_address);
uint32 gcl_dispatch_trigger(uint32 trigger_address, uint32 event_address, uint32 argument, uint32 second_argument);
uint32 release_character_control(uint32 control_address);
uint32 dequeue_control(uint32 control_address, uint32 incoming_result);
uint32 release_character_object(uint32 objects_address, uint32 incoming_result);
uint32 graphics_dequeue_object(uint32 object_address);
uint32 graphics_destroy_object(uint32 object_address, uint32 incoming_result);
uint32 graphics_release_auxiliary_buffer(uint32 object_address, uint32 incoming_result);
uint32 character_destroy(uint32 actor_address);
uint32 gcl_execute_command(uint32 command_address);
uint32 gcl_call_procedure(uint32 code_address);
uint32 gcl_find_command(uint32 command);
uint32 gcl_push_parameter_end(uint32 end_address);
uint32 gcl_pop_parameter_end(void);
void font_set_bank(uint32 bank, uint32 glyphs_address);
uint32 format_string(char *destination, const char *format, ...);

uint32 consume_stream_cue(uint32 cue_hash);
void function_8004a8ac(void);
uint32 function_80039fd4(void);
uint32 function_8003a10c(uint32 stream, uint32 flags);
uint32 function_80018bac(void);
uint32 function_80014ca8(void);
uint32 function_80018c28(void);
uint32 initialize_heap(uint32 heap_index, uint32 flags, uint32 address, uint32 bytes);
uint32 release_object_packets(uint32 object_address, uint32 frame, uint32 incoming_result);
uint32 release_mesh_packets(uint32 mesh_address, uint32 frame);
uint32 free_heap_block_from_owner(uint32 heap_index, uint32 owner_address);
uint32 find_heap_block(uint32 heap_address, uint32 block_address);
uint32 report_memory_error(uint32 format_address, uint32 heap_index, uint32 incoming_result);
uint32 hide_subtitle(void);
uint32 set_subtitle_text(uint32 text_address, sint32 duration);
/* Original 8004B774 takes the live UI actor and guest ordering head */
uint32 update_subtitle_packets(uint32 ui_actor_address, uint32 ordering_address);
uint32 emit_filled_rectangle(uint32 output_address, uint32 x, uint32 y, uint32 width, uint32 height, uint32 color);
uint32 function_8003a020(void);
uint32 create_vibration_actor(uint32 records_address, uint32 type);
uint32 find_current_message(uint32 message_id, XportMemoryRef message_address);
void set_transform_matrix(XportMemoryRef matrix);
void transform_short_vectors(XportMemoryRef input, XportMemoryRef output, uint32 count);
uint32 normalize_dynamic_segment(uint32 source_address, uint32 destination_address);
uint32 resource_key(uint32 hash, uint32 extension);
uint32 resource_key_from_name(uint32 name_address, uint32 extension);
uint32 load_sprite_resource_table(uint32 name_address);
uint32 find_resource_buffer(uint32 key);
uint32 find_cached_resource(uint32 key);
sint32 cache_resource_buffer(uint32 key, uint32 buffer_address);
uint32 register_resource_loader(uint32 extension, uint32 callback_address);
uint32 font_load_tables(void);
uint32 find_movie_descriptor(uint32 movie_id);
void disable_frame_interrupts(void);
void enable_frame_interrupts(void);
uint32 get_frame_clock(void);
uint32 function_80092b28(uint32 environment_address);
/* Original LoadImage2 boundary, pending native GPU service binding */
sint32 function_80094b20(XportMemoryRef rectangle, uint32 pixels_address);
uint32 set_channel_draw_environment(uint32 channel, XportMemoryRef environment);
uint32 build_channel_draw_environment(uint32 channel_address, XportMemoryRef environment, uint32 publish_display);
uint32 initialize_graphics_channel(uint32 channel_address, uint32 ordering_address, uint32 rank, uint32 queue_address, uint32 limit, sint32 slot_index, uint32 page_mode);
uint32 record_draw_completion_tick(void);
uint32 initialize_graphics_channels(uint32 page_offset);
uint32 initialize_draw_environment(XportMemoryRef environment, sint32 x, sint32 y, sint32 width, sint32 height);
uint32 register_ui_actor(void);
uint32 activate_ui_actor(void);
uint32 initialize_ui_actor(uint32 actor_address);
uint32 update_ui_actor(uint32 actor_address);
uint32 destroy_ui_actor(uint32 actor_address);
uint32 disable_ui_component_0(uint32 actor_address);
uint32 disable_ui_component_1(uint32 actor_address);
uint32 disable_ui_component_2(uint32 actor_address);
uint32 disable_ui_component_3(uint32 actor_address);
uint32 disable_ui_component_4(uint32 actor_address);
uint32 clear_ui_font_activity(uint32 incoming_result);
uint32 initialize_ui_component_0(uint32 actor_address);
uint32 initialize_ui_component_4(uint32 actor_address);
uint32 initialize_ui_component_1(uint32 actor_address);
uint32 initialize_ui_textures(void);
uint32 initialize_subtitle_font(void);
uint32 initialize_subtitle_font_record(uint32 font_address);
uint32 initialize_ui_component_2(uint32 actor_address);
uint32 initialize_ui_component_3(uint32 actor_address);
uint32 initialize_ui_sprite_records(void);
uint32 initialize_ui_selector(uint32 selector_address, uint32 index, uint32 callback_address);
uint32 prepare_ui_radar_environment(uint32 actor_address, uint32 frame);
uint32 update_ui_radar(uint32 actor_address, uint32 ordering_address);
uint32 draw_ui_radar(uint32 actor_address, uint32 ordering_address);
uint32 draw_ui_radar_border(uint32 actor_address);

uint32 draw_ui_radar_mode(uint32 actor_address, uint32 ordering_address, sint32 mode, uint32 parameter);
uint32 play_ui_sound(uint32 position, uint32 volume, uint32 effect);
uint32 submit_sound_effect(uint32 command, uint32 options);

uint32 initialize_ui_radar_resources(void);
uint32 upload_ui_radar_texture(void);
uint32 set_ui_radar_scale(sint32 scale);
uint32 initialize_ui_selection_0_records(void);
uint32 refresh_ui_selection_0(uint32 actor_address);
uint32 initialize_ui_selection_0_indicator(void);
uint32 initialize_ui_selection_1_records(void);
uint32 refresh_ui_selection_1(uint32 actor_address);
uint32 upload_ui_sprite_resource(uint32 descriptor_address, uint32 slot);
uint32 find_ui_selection_1_record(sint32 selection);
uint32 find_ui_selection_0_record(sint32 selection);
uint32 refresh_ui_selection_0_indicator(void);
uint32 clear_ui_text_slots(void);
uint32 reset_ui_font_state(void);
uint32 function_8008cfd4(uint32 task_id);
sint32 function_8008e0ac(uint32 task_id);
uint32 function_8004396c(uint32 actor_address, uint32 ordering_address);
void function_80016768(uint32 destination_address, uint32 bytes);
/* Zero count with null values represents an absent argument descriptor */
uint32 gcl_exec_procedure(uint32 procedure, uint32 count, const uint32 *values);

uint32 initialize_quad(uint32 unused_actor, uint32 packet_address, uint32 x0, uint32 y0, uint32 x1, uint32 y1, uint32 semi_transparent);
uint32 initialize_sprite(uint32 packet_address);
uint32 draw_actor_text(uint32 actor_address, uint32 text_address);
uint32 font_clear_buffer(uint32 font_address);
uint32 font_draw_string(uint32 font_address, sint32 x, sint32 y, XportMemoryRef text, uint32 color);
uint32 font_glyph_index(uint32 code);
uint32 font_ruby_index(sint32 code);
uint32 font_measure_ruby(XportMemoryRef count, XportMemoryRef text);
uint32 font_blit_ruby(uint32 pixels_address, sint32 x, sint32 y, uint32 row_bytes, uint32 glyph_index);
void font_draw_ruby(uint32 pixels_address, sint32 x, sint32 y, uint32 row_bytes, XportMemoryRef text);
uint32 font_character_metrics(sint32 code);
uint32 font_character_width(sint32 code);
void font_set_ruby_bounds(sint32 right, sint32 left, sint32 y);
void font_set_ruby_right(sint32 right);
uint32 font_blit_character(uint32 pixels_address, sint32 x, sint32 y, uint32 row_bytes, uint32 code);
uint32 font_blit_glyph(uint32 pixels_address, sint32 x, sint32 y, uint32 row_bytes, uint32 glyph_address);
uint32 font_draw_text(uint32 font_address, uint32 text_address);
uint32 initialize_radio_font(uint32 actor_address);
uint32 update_frame_services(void);
uint32 wait_and_update_frame_input(void);
uint32 function_80016e7c(void);
uint32 read_controller_buttons(uint32 unused_argument);
uint32 read_controller_report(uint32 port, uint8 *report);
uint32 configure_controller_actuators(uint32 port);
uint32 update_controller_reports(void);
void initialize_controller_io(void);
void set_frame_input_callback(uint32 callback_address);
uint32 advance_game_frame(void);
uint32 function_80016b00(void);
uint32 reset_frame_primitive_cursor(void);
uint32 process_heap_deferred_work(uint32 heap_index);
void submit_graphics_frame(uint32 frame);
uint32 coalesce_heap_free_records(uint32 heap_address);
uint32 compact_heap_blocks(uint32 heap_address);
uint32 copy_guest_memory_forward(uint32 source_address, uint32 destination_address, uint32 bytes);
uint32 prepare_ui_frame(void);
uint32 prepare_graphics_ordering_tables(uint32 frame);
uint32 restore_graphics_channel_packets(uint32 channel_address, uint32 frame);
uint32 vector_direction(XportMemoryRef vector);
uint32 font_upload_buffer(uint32 font_address);
uint32 font_initialize(XportMemoryRef font, uint32 rectangle_address, uint32 palette_x, uint32 palette_y);
uint32 font_configure(XportMemoryRef font, sint32 columns, sint32 rows, sint32 horizontal_gap, sint32 vertical_gap, sint32 spacing, sint32 flags);
uint32 font_buffer_size(XportMemoryRef font);
void font_bind_buffer(XportMemoryRef font, uint32 buffer_address);
uint32 font_set_palette(XportMemoryRef font, sint32 palette, uint32 foreground, uint32 background);
uint32 font_upload_palette(XportMemoryRef font);
uint32 retain_font_rectangle(const uint32 rectangle_words[2]);
const uint8 *find_native_font_rectangle(uint32 reference);
void release_font_rectangle(uint32 reference);
uint32 draw_filled_panel(uint32 output_address, uint32 x, uint32 y, uint32 width, uint32 height);
uint32 draw_panel_border(uint32 output_address, uint32 x, uint32 y, uint32 width, uint32 height, uint32 incoming_result);
void set_ui_text_position(uint32 x, uint32 y, uint32 flags);
uint32 reset_ui_text(void);
uint32 set_ui_text_color(uint32 red, uint32 green, uint32 blue);
uint32 draw_ui_text(uint32 format_address, const uint32 *argument_words, uint32 argument_count);
uint32 draw_ui_text_arguments(XportMemoryRef format, PsxFormatArgumentReader read_argument, void *context);
uint32 card_delete_file(uint32 card_index, uint32 name_address);
uint32 card_get_directory(uint32 card_index);
uint32 card_poll_state(uint32 card_index);
uint32 card_write_file(uint32 card_index, uint32 name_address, uint32 offset, uint32 source_address, uint32 bytes);
uint32 card_format(uint32 card_index);
uint32 ensure_task_vblank_control(void);
uint32 report_assertion(uint32 file_name_address, uint32 line);

uint32 build_confirmation_choices(uint32 actor_address, uint32 names_address, sint32 count, uint32 selected, uint32 title_address, uint32 info_address);

uint32 draw_flat_triangle(uint32 output_address, uint32 template_address);
sint32 mesh_primitive_offset(uint32 mesh_resource_address);

uint32 get_overlay_load_address(void);
uint32 initialize_overlay_load_address(void);
uint32 find_actor_constructor(uint32 actor_class);

uint32 sub_800D102C(uint32 target, uint32 phase_bits);
uint32 sub_800CBF0C(uint32 actor_address);

uint32 sub_80022DD4(uint32 block_address, uint32 incoming_result);
uint32 sub_800DF0D8(uint32 option);
uint32 sub_800D1E1C(uint32 option);
uint32 sub_800E30E4(uint32 option);
uint32 sub_800D10EC(uint32 option);
uint32 sub_800D8DD8(uint32 option);
uint32 sub_800DF0FC(uint32 option, uint32 default_value);
uint32 sub_800DF144(uint32 option);
uint32 sub_800DF168(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800DF1E8(uint32 option, uint32 vector_address);
uint32 sub_800D1E40(uint32 option, uint32 default_value);
uint32 sub_800D1E88(uint32 option);
uint32 sub_800D1EAC(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800D1F2C(uint32 option, uint32 vector_address);
uint32 sub_800E3108(uint32 option, uint32 default_value);
uint32 sub_800E3150(uint32 option);
uint32 sub_800E3174(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800E31F4(uint32 option, uint32 vector_address);
uint32 sub_800D1110(uint32 option, uint32 default_value);
uint32 sub_800D1158(uint32 option);
uint32 sub_800D117C(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800D11FC(uint32 option, uint32 vector_address);
uint32 sub_800D8DFC(uint32 option, uint32 default_value);
uint32 sub_800D8E44(uint32 option);
uint32 sub_800D8E68(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800D8EE8(uint32 option, uint32 vector_address);
uint32 sub_800D6110(void);
uint32 sub_800DF218(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800DF2C8(void);
uint32 sub_800DF308(uint32 destination_address, XportMemoryRef matrix, XportMemoryRef first_input, XportMemoryRef second_input);
uint32 sub_800D1F5C(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800D204C(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800D5C78(void);
uint32 sub_800C737C(void);
uint32 sub_800E3224(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800E32D4(void);
uint32 sub_800E3314(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800D122C(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800D131C(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800D9008(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800DF5C8(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
uint32 sub_800D230C(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
uint32 sub_800E35D4(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
uint32 sub_800D92C8(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800E3F64(uint32 actor_address, uint32 flags, uint32 duration);
sint32 sub_800D2B38(uint32 actor_address, uint32 flags, uint32 duration);
sint32 sub_800E3BE8(uint32 actor_address, uint32 flags, uint32 duration);
sint32 sub_800D23D0(uint32 actor_address, uint32 flags, uint32 duration);
sint32 sub_800D9E1C(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800E3CD8(uint32 actor_address);
uint32 sub_800D28AC(uint32 actor_address);
uint32 sub_800E395C(uint32 actor_address);
uint32 sub_800D2144(uint32 actor_address);
uint32 sub_800E4090(uint32 flags, uint32 duration);
uint32 sub_800E4130(uint32 message_id);
uint32 sub_800D2C64(uint32 flags, uint32 duration);
uint32 sub_800D2D04(uint32 message_id);
uint32 sub_800E3D14(uint32 flags, uint32 duration);
uint32 sub_800E3DB4(uint32 message_id);
uint32 sub_800D24FC(uint32 flags, uint32 duration);
uint32 sub_800D259C(uint32 message_id);
uint32 sub_800D9F48(uint32 flags, uint32 duration);
uint32 sub_800D9FE8(uint32 message_id);
sint32 sub_800E45AC(uint32 actor_address, uint32 argument, uint32 context);
sint32 sub_800D3D08(uint32 actor_address, uint32 argument, uint32 context);
sint32 sub_800E4DB8(uint32 actor_address, uint32 argument, uint32 context);
sint32 sub_800D2A18(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800E4878(uint32 time_value, uint32 enable_value);
uint32 sub_800E4924(uint32 message_id);
uint32 sub_800D3FD4(uint32 time_value, uint32 enable_value);
uint32 sub_800D4080(uint32 message_id);
uint32 sub_800E5084(uint32 time_value, uint32 enable_value);
uint32 sub_800E5130(uint32 message_id);
uint32 sub_800D2CE4(uint32 time_value, uint32 enable_value);
uint32 sub_800D2D90(uint32 message_id);
uint32 sub_800E2AC0(uint32 record_address, uint32 incoming_result);
uint32 sub_800E41DC(uint32 actor_address);
uint32 sub_800D3938(uint32 actor_address);
uint32 sub_800E49E8(uint32 actor_address);
uint32 sub_800D2648(uint32 actor_address);
uint32 sub_800D8AB4(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800D6FD0(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800DAC2C(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800CBCA4(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800CEC48(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800D22A8(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800D3BBC(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800D67C8(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800D7250(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800D96A0(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800DF38C(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800CB5F0(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800CD384(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800D6844(uint32 unused_parameter, uint32 vector_address);
sint32 sub_800D72A8(uint32 actor_address, uint32 argument, uint32 context);
sint32 sub_800CD3DC(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800D774C(uint32 argument, uint32 context);
uint32 sub_800CD880(uint32 argument, uint32 context);
uint32 sub_800D7218(uint32 actor_address, uint32 incoming_result);
uint32 sub_800CD34C(uint32 actor_address, uint32 incoming_result);
uint32 sub_800DA920(uint32 actor_address, uint32 duration, uint32 red, uint32 green, uint32 blue);
uint32 sub_800D6D4C(uint32 actor_address);
uint32 sub_800CCE80(uint32 actor_address);
uint32 sub_800DA6C4(uint32 message_id, uint32 candidate_count, XportMemoryRef codes);

uint32 sub_800D4A28(void);

uint32 sub_800D4A3C(void);

uint32 sub_800D2EE4(void);

uint32 sub_800D2EF8(void);

void sub_800E1CF0(uint32 actor_address);

uint32 sub_800D0D2C(uint32 value, uint32 incoming_result);

uint32 sub_800C8900(void);

uint32 sub_800D2F24(void);

uint32 sub_800C9BCC(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800C9EAC(uint32 argument, uint32 context);

uint32 sub_800CA0A4(uint32 actor_address, uint32 controller, uint32 output_address);

uint32 sub_800CA1AC(uint32 argument, uint32 context);

uint32 sub_800D66A8(uint32 actor_address, uint32 controller, uint32 output_address);

uint32 sub_800D67B0(uint32 argument, uint32 context);

uint32 sub_800DAA80(uint32 actor_address, uint32 controller, uint32 output_address);

uint32 sub_800DAB88(uint32 argument, uint32 context);

uint32 sub_800D41AC(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D42BC(uint32 argument, uint32 context);

uint32 sub_800E51BC(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E525C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E52CC(uint32 argument, uint32 context);

uint32 sub_800E536C(uint32 argument, uint32 context);

uint32 sub_800D4688(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D48EC(uint32 argument, uint32 context);

uint32 sub_800E5738(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E599C(uint32 argument, uint32 context);

uint32 sub_800D589C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D5A28(uint32 argument, uint32 context);

uint32 sub_800D995C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D9AE8(uint32 argument, uint32 context);

uint32 sub_800E5A8C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E5B00(uint32 argument, uint32 context);

uint32 sub_800E58FC(uint32 actor_address);

uint32 sub_8009114C(void);

uint32 sub_800D2F48(uint32 actor_address);

uint32 sub_800E3FF8(uint32 actor_address);

uint32 sub_800D3048(uint32 unused_argument, uint32 unused_context);

uint32 sub_800E40F8(uint32 unused_argument, uint32 unused_context);

uint32 sub_800D2DB0(uint32 actor_address);
uint32 sub_8003472C(uint32 position_address, uint32 sound_code);

uint32 sub_800D30DC(uint32 record_address, uint32 x, uint32 y, uint32 first_texture, uint32 second_texture);

uint32 sub_800D359C(uint32 actor_address, uint32 unused_argument, uint32 unused_context);

uint32 sub_800E418C(uint32 record_address, uint32 x, uint32 y, uint32 first_texture, uint32 second_texture);

uint32 sub_800E464C(uint32 actor_address, uint32 unused_argument, uint32 unused_context);

uint32 sub_800D36C0(uint32 argument, uint32 context);

uint32 sub_800E4770(uint32 argument, uint32 context);

uint32 sub_800D32C0(uint32 ordering_table, uint32 record_address);

uint32 sub_800D34B0(uint32 actor_address);

uint32 sub_800E4370(uint32 ordering_table, uint32 record_address);

uint32 sub_800E4560(uint32 actor_address);

uint32 sub_800E2354(uint32 actor_address, uint32 incoming_result);

uint32 sub_800D3754(uint32 actor_address);

uint32 sub_800E4804(uint32 actor_address);

uint32 sub_800D37EC(uint32 x, uint32 y, uint32 delay, uint32 duration, uint32 first_texture, uint32 second_texture);

uint32 sub_800E489C(uint32 x, uint32 y, uint32 delay, uint32 duration, uint32 first_texture, uint32 second_texture);

uint32 sub_800D3910(uint32 x, uint32 y, uint32 delay, uint32 duration, uint32 texture);

uint32 sub_800E49C0(uint32 x, uint32 y, uint32 delay, uint32 duration, uint32 texture);

uint32 sub_800DDA64(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DDB80(uint32 argument, uint32 context);

uint32 sub_800E255C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E2678(uint32 argument, uint32 context);

uint32 sub_800DD404(uint32 first_packet, uint32 second_packet, uint32 count, uint32 texture, uint32 incoming_result);

uint32 sub_800DD6F8(uint32 vertices_address, uint32 count, uint32 context);

uint32 sub_800E21F0(uint32 vertices_address, uint32 count, uint32 context);

uint32 sub_800DF420(uint32 first_packet, uint32 second_packet, uint32 count, uint32 texture, uint32 incoming_result);

uint32 sub_800DB594(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DB6A4(uint32 argument, uint32 context);

uint32 sub_800DB478(uint32 actor_address);

uint32 sub_800D816C(uint32 packet, uint32 count, uint32 texture, uint32 incoming_result);




uint32 sub_800D88B0(uint32 actor_address, uint32 index, uint32 incoming_result);

uint32 sub_800E6220(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E62A4(uint32 argument, uint32 context);

uint32 sub_80034898(uint32 vector_address, sint32 effect, uint32 mode);

uint32 sub_80034AA0(uint32 vector_address, sint32 effect, sint32 range);

uint32 sub_800E6074(uint32 actor_address);

uint32 sub_800D9988(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D9AFC(uint32 argument, uint32 context);

uint32 sub_800D544C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D551C(uint32 argument, uint32 context);

uint32 sub_800E5E48(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E5F18(uint32 argument, uint32 context);

uint32 sub_800E65EC(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E66BC(uint32 argument, uint32 context);

uint32 sub_800E3178(uint32 actor_address);

uint32 sub_800E326C(uint32 actor_address);

uint32 sub_8001791C(uint32 result_address, uint32 first_address, uint32 second_address, uint32 duration);

uint32 sub_800D529C(uint32 actor_address);

uint32 sub_800E5C98(uint32 actor_address);

uint32 sub_800E643C(uint32 actor_address);

uint32 sub_80015350(uint32 actor_address);

uint32 sub_800D5398(uint32 actor_address);

uint32 sub_800E5D94(uint32 actor_address);

uint32 sub_800E6538(uint32 actor_address);

uint32 sub_800D5320(uint32 actor_address);

uint32 sub_800E5D1C(uint32 actor_address);

uint32 sub_800E64C0(uint32 actor_address);

uint32 sub_800DD9B4(uint32 actor_address, uint32 incoming_result);

uint32 sub_8001AF5C(uint32 position_address, uint32 light_address);

uint32 sub_8001C6F0(XportMemoryRef position, XportMemoryRef rotation);

uint32 sub_80036B50(uint32 objects_address);

uint32 sub_800355A8(uint32 packet, uint32 texture);

uint32 sub_80033364(uint32 context);

uint32 sub_800369B8(uint32 object_address, uint32 resource_hash, uint32 flags, uint32 configuration);

uint32 sub_80036DD0(uint32 object_address);

uint32 sub_800E3304(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E3654(uint32 argument, uint32 context);

uint32 sub_80072340(uint32 context_address, uint32 segment_address);

uint32 sub_8007254C(uint32 context_address, uint32 floor_address, uint32 incoming_result);

uint32 sub_800E0E00(uint32 object_address);

uint32 sub_800E28F8(uint32 actor_address);

uint32 sub_800E2AA0(uint32 actor_address, uint32 incoming_result);

uint32 sub_8002ECBC(uint32 target_address, uint32 incoming_result);

uint32 sub_800E325C(uint32 actor_address, uint32 incoming_result);

uint32 sub_800722D4(uint32 context_address, uint32 segment_address, uint32 flags);

uint32 sub_800E289C(uint32 actor_address);

uint32 sub_800E2950(uint32 actor_address);

uint32 sub_800724FC(uint32 context_address, uint32 floor_address);

uint32 sub_800E2A48(uint32 actor_address);

uint32 sub_800E3A58(uint32 object_address, uint32 resource, uint32 flags);

uint32 sub_800E3B5C(uint32 resource, uint32 model_context);

uint32 sub_800E32A4(uint32 actor_address);

uint32 sub_800E3944(uint32 actor_address);

uint32 sub_800E2F64(uint32 actor_address);

uint32 sub_800E3AC0(uint32 resource, uint32 model_context, uint32 flags);

uint32 sub_800D2694(uint32 resource, uint32 model_context, uint32 flags);

uint32 sub_800D1964(uint32 resource, uint32 model_context, uint32 flags);

uint32 sub_800D2730(uint32 resource, uint32 model_context);

uint32 create_model_type_57(uint32 resource, uint32 model_context);

uint32 sub_800CDAA0(uint32 vector_address, sint32 effect);

uint32 sub_800D3514(uint32 actor_address, uint32 argument);

uint32 sub_800D35C0(uint32 argument, uint32 context);

uint32 sub_800D5058(uint32 actor_address, uint32 argument);

uint32 sub_800D5104(uint32 argument, uint32 context);

uint32 sub_800D5B18(void);

uint32 sub_800D336C(uint32 actor_address, uint32 incoming_result);

uint32 sub_800D4980(void);

uint32 sub_800D4D20(uint32 index);

uint32 sub_800D2E3C(void);

uint32 sub_800D31DC(uint32 index);

uint32 sub_800D4F18(uint32 actor_address);

uint32 sub_800D49F4(void);

uint32 sub_800D4D98(uint32 index, uint32 repeat);

uint32 sub_800D4A60(void);

uint32 sub_800D33D4(uint32 actor_address);

uint32 sub_800D2EB0(void);

uint32 sub_800D3254(uint32 index, uint32 repeat);

uint32 sub_800D2F1C(void);

uint32 sub_800D4E40(void);

uint32 sub_800D4E58(uint32 request_next);

uint32 sub_800D4EEC(void);

uint32 sub_800D3314(uint32 request_next);

uint32 sub_800CC6AC(uint32 actor_address);

uint32 initialize_actor_route_options(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CCB24(uint32 argument, uint32 context);

uint32 sub_800CFD04(uint32 actor_address);

uint32 sub_800CFDD4(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D017C(uint32 argument, uint32 context);

uint32 sub_800CED4C(uint32 actor_address, uint32 packet_address, uint32 count, uint32 texture_address, uint32 incoming_result);

uint32 sub_800CB6F4(uint32 actor_address, uint32 packet_address, uint32 count, uint32 texture_address, uint32 incoming_result);

uint32 sub_800D2278(uint32 actor_address, uint32 incoming_result);

uint32 sub_800D1BE4(uint32 actor_address, uint32 index, uint32 radius);

uint32 sub_800D170C(uint32 actor_address);

uint32 sub_800CEE0C(uint32 actor_address, uint32 first_address, uint32 second_address);

uint32 sub_800CB7B4(uint32 actor_address, uint32 first_address, uint32 second_address);

uint32 sub_800CEFEC(uint32 actor_address);

uint32 sub_800CB994(uint32 actor_address);

uint32 sub_800DCD30(uint32 packet_address, uint32 color, uint32 incoming_result);

uint32 sub_800CA86C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CA978(uint32 argument, uint32 context);

uint32 sub_800CAD20(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CAE2C(uint32 argument, uint32 context);

uint32 sub_800D203C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D2148(uint32 argument, uint32 context);

uint32 sub_800D5038(uint32 incoming_result);

uint32 sub_800CB064(uint32 actor_address);

uint32 sub_800DA3B4(uint32 actor_address);

uint32 sub_800C9C34(uint32 actor_address);

uint32 sub_800C898C(uint32 actor_address);

uint32 sub_800C9E88(uint32 actor_address);

uint32 sub_800D5FDC(uint32 actor_address);

uint32 sub_800C6B5C(uint32 actor_address, uint32 incoming_result);

uint32 sub_800C8FB0(uint32 actor_address, uint32 incoming_result);

uint32 sub_800C7724(uint32 actor_address, uint32 incoming_result);

uint32 sub_800C9AB0(uint32 actor_address, uint32 incoming_result);

uint32 sub_800D0CA8(uint32 actor_address);

uint32 sub_800D0D04(uint32 index);

uint32 sub_800D26BC(uint32 actor_address);

uint32 sub_800C63C4(uint32 actor_address);

uint32 sub_800D19E8(uint32 actor_address, uint32 unused_argument, uint32 context);

uint32 sub_800D1C10(uint32 argument, uint32 context);

uint32 sub_800D85E0(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D8930(uint32 argument, uint32 context);

uint32 sub_800DDC80(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DDF68(uint32 argument, uint32 context);

uint32 sub_800D8B10(uint32 packet_address, uint32 texture_address);

uint32 sub_800C6EB4(uint32 actor_address, uint32 ordering_address, uint32 color);

uint32 sub_800C9224(void);

uint64 sub_800E20BC(uint32 actor_address);

uint32 sub_800DB0AC(uint32 actor_address, uint32 texture_hash, uint32 packet_address, uint32 x, uint32 y);

uint32 scroll_background_packets(uint32 actor_address);

uint32 sub_800DB2D0(uint32 actor_address);

uint32 sub_800DB584(uint32 actor_address);

uint32 sub_800DB754(uint32 actor_address);

uint32 sub_800DB8E0(uint32 actor_address);

uint32 sub_800DBAB4(uint32 actor_address, uint32 script_address);

uint32 sub_800DB3C0(uint32 actor_address, uint32 script_address);

uint32 sub_800DB500(uint32 unused_argument, uint32 script_address);

uint32 sub_800DD524(uint32 actor_address, uint32 script_address);

uint32 sub_800DD63C(uint32 unused_argument, uint32 script_address);

uint32 sub_800E0A74(uint32 current_address, uint32 target_address, uint32 packets_address, uint32 panel_address);

uint32 sub_8006BBF8(void);

uint32 sub_800D9398(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D9428(uint32 argument, uint32 context);

uint32 sub_800D20B0(uint32 argument, uint32 context);

uint32 sub_800D1F78(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D1B7C(uint32 model_address, uint32 minimum_address, uint32 maximum_address, uint32 incoming_result);

uint32 sub_800D1E70(uint32 actor_address);

uint32 sub_800D1E24(uint32 actor_address);

uint32 sub_800D5490(uint32 actor_address, uint32 matrix_address, uint32 flags, uint32 duration);

uint32 sub_800D5520(uint32 matrix_address, uint32 flags, uint32 duration);

uint32 sub_800D5770(uint32 actor_address);

uint32 sub_800DFA68(uint32 actor_address, uint32 matrix_address, uint32 flags, uint32 duration);

uint32 sub_800DFAF8(uint32 matrix_address, uint32 flags, uint32 duration);

uint32 sub_800DFD48(uint32 actor_address);

uint32 sub_800CC984(uint32 actor_address, uint32 position_address, uint32 direction_address, uint32 parameter);

uint32 sub_800CCC8C(uint32 position_address, uint32 direction_address, uint32 parameter);

uint32 sub_800CFFDC(uint32 actor_address, uint32 position_address, uint32 direction_address, uint32 parameter);

uint32 sub_800D02E4(uint32 position_address, uint32 direction_address, uint32 parameter);

uint32 sub_800D7524(uint32 actor_address, uint32 position_address, uint32 parameter, uint32 mode);

uint32 sub_800D7864(uint32 position_address, uint32 parameter, uint32 mode);

uint32 sub_800E4234(uint32 actor_address, uint32 matrix_address, uint32 direction_address, uint32 parameter);

uint32 sub_800E43E0(uint32 matrix_address, uint32 direction_address, uint32 parameter);

uint32 sub_800D569C(uint32 packet_address, uint32 texture_address, uint32 count, uint32 incoming_result);

uint32 sub_800D5DC8(uint32 packet_address, uint32 texture_address, uint32 count, uint32 incoming_result);

uint32 sub_800D5E98(uint32 actor_address);



uint32 sub_800E0504(uint32 actor_address);

uint32 sub_800D536C(uint32 actor_address);

uint32 sub_800D5838(uint32 actor_address, uint32 spawn);

uint32 sub_800D5B70(uint32 actor_address);

uint32 sub_800D5F60(uint32 actor_address, uint32 spawn);

uint32 sub_800DF944(uint32 actor_address);

uint32 sub_800DFE10(uint32 actor_address, uint32 spawn);

uint32 sub_800E05CC(uint32 actor_address, uint32 spawn);
uint32 sub_800E01A4(uint32 actor_address);
uint32 sub_800E4EF8(uint32 primitive_address, uint32 texture_address);

uint32 sub_800D55C4(uint32 matrix_address, uint32 vector_address, uint32 flags, uint32 duration);
uint32 sub_800DFB9C(uint32 matrix_address, uint32 vector_address, uint32 flags, uint32 duration);

uint32 sub_800E02B4(uint32 actor_address, uint32 matrix_address, uint32 duration);
uint32 sub_800E0340(uint32 matrix_address, uint32 position_address, uint32 direction_address, uint32 duration);

uint32 sub_800D5450(uint32 actor_address, uint32 incoming_result);

uint32 sub_800D941C(uint32 actor_address, uint32 incoming_result);
uint32 sub_800C98BC(uint32 actor_address, uint32 incoming_result);
uint32 sub_800D7198(uint32 actor_address, uint32 incoming_result);

uint32 sub_800D3FF8(void);
uint32 sub_800D35A0(uint32 primitive_address, uint32 red, uint32 green, uint32 blue);

uint32 sub_800D5620(uint32 object_address, uint32 incoming_result);

uint32 sub_800D35CC(uint32 destination_address, uint32 first, uint32 second, uint32 third, uint32 incoming_result);

uint32 sub_800CE6C8(XportMemoryRef first, XportMemoryRef second);

uint32 sub_800C5FE0(uint32 destination_address, sint32 width, sint32 height, sint32 columns, sint32 rows);

uint32 sub_800D6430(uint32 packet_address, uint32 texture_address, uint32 brightness);

uint32 sub_800D4C88(uint32 actor_address, uint32 incoming_result);

uint32 sub_800E24B4(uint32 actor_address);

uint32 sub_8005ED5C(uint32 object_address, uint32 first_zone, uint32 second_zone);
uint32 sub_800D1F80(uint32 object_address, XportMemoryRef first_position, XportMemoryRef second_position);

uint32 sub_800D4860(uint32 actor_address, uint32 incoming_result);

uint32 sub_800D311C(uint32 actor_address, uint32 incoming_result);

uint32 sub_800D994C(uint32 actor_address, uint32 incoming_result);

uint32 sub_800D47C4(uint32 actor_address, uint32 incoming_result);

uint32 sub_800C8294(uint32 actor_address);

uint32 sub_800D15C0(uint32 packet_address, sint32 count);

uint32 sub_800D1608(uint32 packet_address, sint32 count, sint32 brightness, uint32 incoming_result);

uint32 sub_800D13E4(uint32 positions_address, uint32 lines_address, XportMemoryRef matrix, sint32 count, uint32 incoming_result);

uint32 sub_800E2224(uint32 velocities_address, uint32 lines_address, sint32 count, uint32 incoming_result);

uint32 sub_800D1388(uint32 destination_address);

sint32 sub_800D1C94(sint32 first, sint32 second);

uint32 sub_800D27D0(uint32 parameter_address);

sint32 sub_800D5BDC(sint32 first, sint32 second, sint32 third);

sint32 sub_800D5C04(sint32 first, sint32 second, sint32 third);

uint32 sub_800D5C2C(XportMemoryRef first, XportMemoryRef second);

uint32 sub_800C6468(uint32 object_address, uint32 records_address, uint32 incoming_result);

uint32 sub_800C68C8(uint32 actor_address);

uint32 sub_800C74C0(uint32 actor_address);

sint32 sub_800C74DC(uint32 vector_address);

sint32 sub_800CBCD0(uint32 actor_address);

uint32 sub_800DE4A8(uint32 object_address, uint32 records_address, uint32 incoming_result);

uint32 sub_800D4480(uint32 packets_address, uint32 color);

uint32 sub_800D44C0(uint32 actor_address);

uint32 sub_800CE730(uint32 first_address, uint32 second_address, sint32 limit);

uint32 sub_800E0408(uint32 procedure, uint32 value, uint32 incoming_result);

uint32 sub_800CE63C(uint32 actor_address, sint32 limit);

uint32 sub_800CDAB8(uint32 actor_address);

uint32 sub_800E16FC(uint32 actor_address, uint32 incoming_result);

uint32 sub_800CD6D4(uint32 actor_address);

uint32 sub_800CF168(uint32 actor_address);

uint32 sub_800D436C(uint32 first_address, uint32 second_address, uint32 segments_address);

uint32 sub_800D6A78(uint32 actor_address, uint32 color);

uint32 sub_800CEDC4(uint32 actor_address, uint32 color);

uint32 sub_800D5090(uint32 actor_address, uint32 color);

uint32 sub_800D6B18(uint32 first_address, uint32 second_address, uint32 color);

uint32 sub_800CEE64(uint32 first_address, uint32 second_address, uint32 color);

uint32 sub_800D5130(uint32 first_address, uint32 second_address, uint32 color);

uint32 sub_800D3134(uint32 packet_address, uint32 texture_address);

uint32 sub_800D31E0(uint32 actor_address);

uint32 sub_800D5820(uint32 actor_address);

uint32 sub_800D09E4(uint32 actor_address);

uint32 sub_800D3E38(uint32 actor_address);

uint32 sub_800D3F08(uint32 actor_address);

uint32 sub_800D401C(uint32 packets_address, uint32 position_address, uint32 unused_texture_name_address, uint32 y_offset);

uint32 sub_800D3820(void);

uint32 sub_800D1E38(void);

uint32 sub_800D0DA4(void);

uint32 sub_800CDB94(uint32 actor_address, uint32 mode);

uint32 sub_800CC308(uint32 actor_address, uint32 mode);

uint32 sub_800CD1EC(uint32 packets_address, uint32 mode);

uint32 sub_800CD708(uint32 actor_address, uint32 mode);

uint32 sub_800CEBD4(uint32 packets_address, uint32 mode);

uint32 sub_800D1D70(uint32 vector_address, uint32 flags);

uint32 sub_800D3758(uint32 vector_address, uint32 flags);

uint32 sub_800CF0A0(uint32 actor_address);

uint32 sub_800D0AFC(uint32 actor_address);

uint32 sub_800CF114(uint32 actor_address);

uint32 sub_800CE850(uint32 actor_address);

uint32 sub_800CEF28(uint32 actor_address);

uint32 sub_800CF258(uint32 actor_address);

uint32 sub_800D0238(uint32 actor_address);

uint32 sub_800D0910(uint32 actor_address);

uint32 sub_800D0C40(uint32 actor_address);

uint32 sub_800CEEDC(uint32 actor_address);

uint32 sub_800D0F6C(uint32 actor_address);

uint32 sub_800CF74C(uint32 actor_address);

uint32 sub_800CF584(uint32 actor_address);

uint32 sub_800CFA6C(uint32 actor_address, sint32 limit);

uint32 sub_800D779C(uint32 actor_address, sint32 limit);

uint32 update_actor_selected_index(uint32 actor_address);

sint32 sub_800D3AD8(uint32 object_address, sint32 previous_index, uint32 position_address);

sint32 sub_800D3F38(uint32 object_address, sint32 previous_index, uint32 position_address);

sint32 sub_800D3CFC(uint32 object_address, sint32 previous_index, uint32 position_address);

sint32 sub_800D6C8C(uint32 object_address, sint32 previous_index, uint32 position_address);

sint32 sub_800D6264(uint32 object_address, sint32 previous_index, uint32 position_address);

sint32 sub_800D6220(uint32 object_address, sint32 previous_index, uint32 position_address);

sint32 sub_800D5D20(uint32 object_address, sint32 previous_index, uint32 position_address);

sint32 sub_800D5EA4(uint32 object_address, sint32 previous_index, uint32 position_address);

sint32 sub_800D5B90(uint32 object_address, sint32 previous_index, uint32 position_address);

sint32 sub_800D44DC(uint32 object_address, sint32 previous_index, uint32 position_address);

sint32 sub_800D4358(uint32 object_address, sint32 previous_index, uint32 position_address);

sint32 sub_800D43F4(uint32 object_address, sint32 previous_index, uint32 position_address);

sint32 sub_800D38C8(uint32 object_address, sint32 previous_index, uint32 position_address);

sint32 sub_800D3CE4(uint32 object_address, sint32 previous_index, uint32 position_address);

sint32 sub_800D4634(uint32 object_address, sint32 previous_index, uint32 position_address);

sint32 sub_800D5580(uint32 object_address, sint32 previous_index, uint32 position_address);

sint32 sub_800D46D8(uint32 object_address, sint32 previous_index, uint32 position_address);

sint32 sub_800D4800(uint32 object_address, sint32 previous_index, uint32 position_address);

uint32 sub_800D09D0(uint32 actor_address);

uint32 sub_800D0D28(uint32 actor_address);

uint32 sub_800CF340(uint32 actor_address);

sint32 sub_800CDF10(uint32 actor_address);

sint32 sub_800CDF00(uint32 actor_address);

sint32 sub_800CE370(uint32 actor_address);

sint32 sub_800CE134(uint32 actor_address);

sint32 sub_800D10C4(uint32 actor_address);

sint32 sub_800D0460(uint32 actor_address);

sint32 sub_800D069C(uint32 actor_address);

sint32 sub_800D0454(uint32 actor_address);

sint32 sub_800D0658(uint32 actor_address);

sint32 sub_800D0158(uint32 actor_address);

sint32 sub_800D02DC(uint32 actor_address);

sint32 sub_800CFFC8(uint32 actor_address);



sint32 sub_800CE914(uint32 actor_address);

sint32 sub_800CE790(uint32 actor_address);

sint32 sub_800CE82C(uint32 actor_address);

sint32 sub_800CDD00(uint32 actor_address);

sint32 sub_800CE11C(uint32 actor_address);

sint32 sub_800CEA6C(uint32 actor_address);

sint32 sub_800CF9B8(uint32 actor_address);

sint32 sub_800CEB10(uint32 actor_address);

sint32 sub_800CEC38(uint32 actor_address);

uint32 sub_800CEC78(uint32 actor_address);

uint32 sub_800CEDEC(uint32 actor_address);

uint32 sub_800CE95C(uint32 actor_address);

uint32 sub_800CF81C(uint32 actor_address);

uint32 sub_800CDB7C(uint32 actor_address);

uint32 sub_800D1370(uint32 actor_address);

uint32 sub_800CF988(uint32 actor_address);

uint32 sub_800CFB24(uint32 actor_address);

uint32 sub_800CD6B8(uint32 actor_address, uint32 incoming_result);

uint32 sub_800CD760(uint32 actor_address);

uint32 sub_800CDC98(uint32 actor_address);

uint32 sub_800D1658(uint32 *output);

uint32 sub_800D1664(uint32 *output);

uint32 sub_800D1670(uint32 *output);

uint32 sub_800D167C(uint32 *output);

uint32 sub_800D16D8(uint32 *output);

uint32 sub_800D3BCC(uint32 *output);

uint32 sub_800D3C28(uint32 *output);

sint32 sub_800D3B38(sint32 divisor);

uint32 sub_800D8B0C(uint32 packet_address, sint32 intensity);

uint32 sub_800D8D80(uint32 actor_address, uint32 descriptor, uint16 first_component, uint16 second_component, uint16 third_component);

uint32 sub_800D992C(uint8 *point, uint32 first_delta, uint32 second_delta);

sint32 sub_800D9220(uint32 actor_address);

uint32 sub_800D8B28(uint32 packet_address, uint32 count, uint32 texture_address, uint32 incoming_result);

uint32 sub_800D9160(uint32 actor_address);

uint32 sub_800D8BC0(uint32 actor_address);

uint32 sub_800D9858(uint32 actor_address);

uint32 sub_800CDA38(uint32 destination_address, uint16 first_component, uint16 second_component, uint16 third_component, uint32 incoming_result);

uint32 sub_800D9C34(uint32 destination_address, uint32 descriptor);

uint32 sub_800D6C04(uint32 destination_address, uint32 descriptor);

uint32 sub_800CC6E8(uint32 destination_address);

uint32 sub_800CF150(uint32 destination_address, uint32 incoming_result);

uint32 sub_800CF32C(uint32 destination_address);

uint32 sub_800CCF1C(uint32 actor_address);

uint32 sub_800CDCEC(uint32 actor_address);

uint32 sub_800CE1F0(uint32 actor_address);

uint32 sub_800CD890(uint32 actor_address);

uint32 sub_800D44C8(uint32 actor_address);

uint32 sub_800CD56C(uint32 actor_address);

uint32 sub_800DB484(uint32 actor_address);

uint32 sub_800DD4E0(uint32 first_address, uint32 second_address, uint32 count, uint8 shade, uint32 incoming_result);

uint32 sub_800C9CEC(uint32 packed_color);

uint32 sub_800C75B8(uint32 packet_address, uint32 texture_address, uint8 shade);

uint32 sub_800DDF98(uint32 packet_address, uint32 count, uint8 shade, uint32 incoming_result);

uint32 sub_800D87D0(uint32 actor_address);

uint32 sub_800CD9D4(uint32 actor_address);

uint32 sub_800D58EC(uint32 actor_address);

uint32 sub_800D86D4(uint32 actor_address);

uint32 sub_800D88BC(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CDAC0(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D59D8(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CD4F4(uint32 actor_address);

uint32 sub_800D540C(uint32 actor_address);

uint32 sub_800D5C0C(uint32 argument, uint32 context);

uint32 sub_800D8ACC(uint32 argument, uint32 context);

uint32 sub_800D8468(uint32 actor_address);

uint32 sub_800C729C(uint32 actor_address);

uint32 sub_8001C788(uint32 vector_address, uint32 incoming_result);

uint32 sub_800CF8B8(uint32 actor_address);

uint32 sub_800D8F18(uint32 message_id, uint32 candidate_count, uint32 codes_address);

uint32 sub_800CFA1C(uint32 actor_address);

uint32 sub_800CFAAC(uint32 actor_address);

uint32 sub_800CFB88(uint32 actor_address);

uint32 sub_800E3B7C(uint32 resource, uint32 model_context);

uint32 sub_800D2750(uint32 resource, uint32 model_context);

uint32 sub_800D1A20(uint32 resource, uint32 model_context);

uint32 sub_800D83A0(uint32 position_address);

uint32 sub_800D95E0(uint32 position_address);

uint32 sub_800CFEE0(uint32 position_address);

uint32 sub_800CFF20(uint32 position_address);

uint32 sub_800D4FAC(uint32 actor_address);
uint32 sub_800D4F60(uint32 actor_address);
uint32 sub_800D5024(uint32 packet_address, uint32 texture_address, uint32 actor_address);

uint32 sub_80021B60(XportMemoryRef destination);

uint32 sub_800D55D4(uint32 actor_address);

uint32 sub_800D9CC8(uint32 actor_address);

uint32 sub_800C7B28(uint32 actor_address);

uint32 sub_800C9024(uint32 actor_address);

uint32 sub_800D9DFC(uint32 actor_address);

uint32 sub_800C8F04(uint32 actor_address);

uint32 sub_800C7C5C(uint32 actor_address);

uint32 sub_800D9EC0(uint32 actor_address);

uint32 sub_800C7D20(uint32 actor_address);

uint32 sub_80027864(uint32 argument, uint32 message_id, uint32 code);

uint32 sub_800D9F18(uint32 actor_address);

uint32 sub_800C9020(uint32 actor_address);

uint32 sub_800C88C0(uint32 actor_address);

uint32 sub_800C9274(uint32 actor_address);

uint32 sub_800D9F60(uint32 actor_address, XportMemoryRef position_ref, XportMemoryRef rotation_ref, sint32 mode, uint32 context);

uint32 sub_800C9068(uint32 actor_address, XportMemoryRef position_ref, XportMemoryRef rotation_ref, sint32 mode, uint32 context);

uint32 sub_800C7DC0(uint32 actor_address, XportMemoryRef position_ref, XportMemoryRef rotation_ref, sint32 mode, uint32 context);

uint32 sub_800C92BC(uint32 actor_address, XportMemoryRef position_ref, XportMemoryRef rotation_ref, sint32 mode, uint32 context);

uint32 sub_80033518(uint32 object_address);

sint32 sub_800DA3F4(void);

sint32 sub_800C9C74(void);

sint32 sub_800C9EC8(void);

sint32 sub_800D601C(void);

sint32 sub_800CB174(void);

uint32 sub_800DA474(uint32 actor_address);

uint32 sub_800C9F48(uint32 actor_address);

uint32 sub_800D609C(uint32 actor_address);

uint32 sub_800C9EB0(uint32 actor_address);

uint32 initialize_actor_option_tables(uint32 actor_address);

uint32 sub_800CA104(uint32 actor_address);

uint32 sub_800D6258(uint32 actor_address);

uint32 sub_800CA128(void);

uint32 sub_800C8E80(void);

uint32 sub_800CA37C(void);

uint32 sub_800D64D0(void);

uint32 sub_800CA114(uint32 pixel);

uint32 sub_800E5ED0(void);

uint32 sub_800D3AF4(void);

uint32 sub_800E5FD0(void);

uint32 sub_800D3BF4(void);

uint32 sub_800C9EF4(uint32 actor_address);

uint32 sub_800E6000(void);

uint32 sub_800D3C24(void);

uint32 sub_800C5C7C(uint32 actor_address);

uint32 sub_800C8474(uint32 actor_address);

uint32 sub_800C7878(uint32 actor_address);

uint32 sub_800C83B8(uint32 actor_address);

uint32 sub_800C858C(void);

uint32 sub_800C6234(uint32 packet_address, uint32 count, uint32 texture_address, uint32 colors_address, uint32 incoming_result);

uint32 sub_800C9AFC(uint32 packet_address, uint32 count, uint32 texture_address, uint32 colors_address, uint32 incoming_result);

uint32 initialize_sound_table_actor(uint32 actor_address);

uint32 sub_800DA8A8(void);

uint32 sub_800E5A98(void);

uint32 sub_800D36BC(void);

uint32 link_strip_packets(uint32 actor_address);

uint32 sub_800E5C78(uint32 actor_address, uint32 red, uint32 green, uint32 blue);

uint32 initialize_strip_packets(uint32 actor_address, uint32 red, uint32 green, uint32 blue);

uint32 sub_800E5D80(uint32 red, uint32 green, uint32 blue);

uint32 sub_800D39A4(uint32 red, uint32 green, uint32 blue);

uint32 sub_800E5E30(void);

uint32 create_default_strip_actor(void);

uint32 sub_800CDB04(uint32 actor_address);

uint32 sub_800CE4C0(uint32 actor_address);

uint32 sub_800CE4D4(uint32 actor_address);

uint32 sub_800CBE60(uint32 actor_address);

uint32 sub_800CBF00(uint32 actor_address);

uint32 advance_actor_motion_state(uint32 actor_address);

uint32 sub_800CB400(uint32 actor_address);

uint32 sub_800CBEB0(uint32 actor_address);

uint32 update_actor_action_state(uint32 actor_address);

uint32 sub_800CDD24(uint32 actor_address);

uint32 sub_800CDDC8(uint32 actor_address, sint32 distance_limit);

uint32 sub_800CBB78(uint32 actor_address);

uint32 sub_800CB890(uint32 actor_address);

uint32 poll_actor_route_ready(uint32 actor_address);

uint32 sub_800CBA50(uint32 actor_address);

uint32 sub_800CB5A0(uint32 actor_address);

uint32 sub_800CB824(uint32 actor_address);

uint32 sub_800CE0A0(uint32 actor_address, uint32 procedure_index, uint32 incoming_result);

uint32 sub_800CB760(uint32 actor_address, uint32 voice_command);

uint32 sub_800CF62C(uint32 actor_address);
uint32 sub_800D1014(uint32 actor_address);
uint32 sub_800D12A0(uint32 actor_address);
uint32 sub_800D1404(uint32 actor_address);

uint32 sub_800D0FA0(uint32 argument, uint32 context);
uint32 sub_800D4FA0(uint32 argument, uint32 context);
uint32 sub_800D71C8(uint32 argument, uint32 context);

uint32 sub_800D0DF0_s17a_s17ar(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800D4E64(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800D6E98(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CEE1C_vr01(uint32 actor_address);
uint32 sub_800CEEB4(uint32 actor_address);
uint32 sub_800CF39C(uint32 actor_address);
uint32 sub_800CF474(uint32 actor_address);
uint32 sub_800D0804_s02c(uint32 actor_address);
uint32 sub_800D089C_s02c(uint32 actor_address);
uint32 sub_800D0A88_s02c(uint32 actor_address);
uint32 sub_800D0CD0_s02c(uint32 actor_address);
uint32 sub_800D0D84(uint32 actor_address);
uint32 sub_800D0E5C(uint32 actor_address);
uint32 sub_800D1204_s02c(uint32 actor_address);
uint32 sub_800D1494_s02c(uint32 actor_address);
uint32 sub_800D150C_s02c(uint32 actor_address);
uint32 sub_800D1570_s02c(uint32 actor_address);
uint32 sub_800D5A04(uint32 packets_address, uint32 position_address, uint32 unused_texture_name_address, uint32 y_offset);

sint32 sub_800D68B0(uint32 actor_address, uint32 context);
sint32 sub_800DBC30(uint32 actor_address, uint32 context);
uint32 sub_800C8DD0_s04b(uint32 actor_address);
uint32 sub_800C8FC8(uint32 actor_address);
uint32 sub_800C9158_s17a(uint32 actor_address);
uint32 sub_800C921C(uint32 actor_address);
uint32 sub_800D0AB4(uint32 actor_address);
uint32 sub_800D0BC8(uint32 packets_address, uint32 position_address, uint32 unused_texture_name_address, uint32 y_offset);
uint32 sub_800D58F0(uint32 actor_address);
uint32 sub_800D6C2C(uint32 unused_argument, uint32 script_address);
uint32 sub_800DBCEC_vr01(uint32 unused_argument, uint32 script_address);
uint32 sub_800DC054(uint32 unused_argument, uint32 script_address);

sint32 sub_800C89CC_s10a(void);
uint32 sub_800C8A4C(uint32 actor_address);
uint32 sub_800C9CF4_s04b(uint32 actor_address);
uint32 sub_800E05C8_vr01(void);
uint32 sub_800E0BC0(uint32 record_address);
uint32 sub_800E1EE4(uint32 actor_address);
uint32 sub_800E2154_vr01(uint32 actor_address);
uint32 sub_800E25D4(uint32 actor_address, uint32 script_address);
uint32 sub_800E2748(uint32 owner_address, uint32 script_address);

sint32 sub_800D2150_vr01(sint32 divisor);
uint32 sub_800D1C08(void);
uint32 sub_800D1DCC(void);
uint32 sub_800D1E98(void);
uint32 sub_800D2190(uint32 *output);
uint32 sub_800D21E4(uint32 *output);
uint32 sub_800D2240(uint32 *output);
uint32 sub_800D35F0(void);
uint32 sub_800D37B4(void);
uint32 sub_800D3880(void);
uint32 sub_800D3B78(uint32 *output);
void sub_800D1BE8(uint32 value);
void sub_800D35D0_s02c(uint32 value);

uint32 sub_800CDCF4_s04b(uint32 argument, uint32 context);
uint32 sub_800D1C6C(void);
uint32 sub_800D3654(void);
uint32 sub_800D5C94(uint32 actor_address, uint32 position_address, uint32 direction_address, uint32 parameter);
uint32 sub_800D5D24(uint32 position_address, uint32 direction_address, uint32 parameter);
uint32 sub_800D9B90(uint32 actor_address);

uint32 sub_800C6D74(uint32 actor_address);
uint32 sub_800C6F94(uint32 actor_address);
uint32 sub_800C8600_s02c(uint32 actor_address);
uint32 sub_800C8820_s02c(uint32 actor_address);
uint32 sub_800CC6AC_s10a(uint32 actor_address);
uint32 sub_800CC724_s10a(uint32 actor_address);
void sub_800DAA24(uint32 actor_address);
void sub_800DAA84(uint32 actor_address);
void sub_800DAAA4(uint32 actor_address);
void sub_800DDC88(uint32 actor_address);
void sub_800DEC44(uint32 actor_address);
void sub_800DFFD8(uint32 actor_address);
void sub_800E0060_s10a(uint32 actor_address);
void sub_800E0080_s10a(uint32 actor_address);
void sub_800E0334(uint32 actor_address);
void sub_800E08E8(uint32 actor_address);

uint32 sub_800D0AB4_s10a(uint32 actor_address);
uint32 sub_800D1B90(uint32 value);
uint32 sub_800D3578(uint32 value);
uint32 sub_800D58F0_s02c(uint32 actor_address);
uint32 sub_800D5C94_s17a(uint32 actor_address, uint32 matrix_address, uint32 flags, uint32 duration);

uint32 sub_800D471C(void);
uint32 sub_800D6104(void);
uint32 sub_800DA948(uint32 actor_address, uint32 control_address, uint32 parent_address);
uint32 sub_800DD734_s04b(uint32 control_address, uint32 parent_address);

uint32 sub_800C6E30(uint32 actor_address);
uint32 sub_800CB390(uint32 actor_address);
uint32 sub_800D31D4(uint32 actor_address);
uint32 sub_800D5300(uint32 actor_address);
uint32 sub_800D7700(void);
uint32 sub_800D8C74(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800DA094(uint32 value, uint32 lower, uint32 upper);
uint32 sub_800DA40C(uint32 actor_address);
uint32 sub_800DC4E4(uint32 packets_address, uint32 intensity, uint32 index);
void sub_800CE1AC(uint32 actor_address, uint32 value);
void sub_800D1B78(uint32 index, uint32 value);
void sub_800D3560(uint32 index, uint32 value);
void sub_800D6D24(uint32 record_address, uint32 value);

uint32 actor_low_five_bits(uint32 actor_address);
uint32 advance_actor_flagged_counter_variant(uint32 actor_address);
uint32 sub_800C6C08(void);
uint32 sub_800CA66C(uint32 actor_address);
uint32 sub_800CD068(uint32 actor_address);
uint32 sub_800CD64C(uint32 actor_address);
uint32 sub_800CDF70(uint32 actor_address);
uint32 sub_800CE1A0(uint32 actor_address);
uint32 sub_800CF378(uint32 actor_address);
uint32 sub_800D3178(uint32 actor_address);
uint32 sub_800D32E8(uint32 actor_address);

uint32 parse_gcl_byte_array(uint32 unused_argument, uint32 output_address);
uint32 sub_800C77E8(uint32 unused_argument, uint32 output_address);
uint32 sub_800C7844(uint32 unused_argument, uint32 output_address);
uint32 sub_800C90B0(uint32 unused_argument, uint32 output_address);
uint32 sub_800C90D0(uint32 unused_argument, uint32 output_address);
uint32 sub_800C910C(uint32 unused_argument, uint32 output_address);
uint32 sub_800C9E40(uint32 unused_argument, uint32 output_address);
uint32 sub_800C9E9C(uint32 unused_argument, uint32 output_address);
uint32 sub_800CC7E8(uint32 unused_argument, uint32 output_address);
uint32 sub_800D0F0C(uint32 unused_argument, uint32 output_address);
uint32 sub_800D5048(uint32 unused_argument, uint32 output_address);

uint32 sub_800C78A0(uint32 unused_argument, uint32 output_address);
uint32 sub_800C9168(uint32 unused_argument, uint32 output_address);
uint32 sub_800C9EF8(uint32 unused_argument, uint32 output_address);
uint32 sub_800CC844(uint32 unused_argument, uint32 output_address);

uint32 sub_800C7744(uint32 actor_address);

uint32 create_initialized_actor_800C72C8(void);
uint32 create_initialized_actor_800C77E8(void);
uint32 create_initialized_actor_800C95D4(void);
uint32 create_initialized_actor_800CD81C(uint32 actor_address, uint32 record_address);
uint32 create_initialized_actor_800CEE4C(void);
uint32 create_initialized_actor_800D2DE4(uint32 actor_address, uint32 record_address);
uint32 create_initialized_actor_800D44C8(void);
uint32 create_initialized_actor_800D55F4(uint32 first_argument, uint32 second_argument);
uint32 create_initialized_actor_800D5D4C(void);
uint32 create_initialized_actor_800D5ED8(uint32 argument);
uint32 create_initialized_actor_800D67E8(void);
uint32 create_initialized_actor_800E509C(uint32 first_argument, uint32 second_argument);
uint32 initialize_created_actor_800C7A48(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 initialize_created_actor_800C92D4(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 initialize_created_actor_800D373C(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 initialize_created_actor_800D4E20(uint32 actor_address);
uint32 initialize_created_actor_800D5CC8(uint32 actor_address);
uint32 initialize_created_actor_800D65EC(uint32 actor_address);
uint32 sub_800C7244(uint32 actor_address);
uint32 sub_800C7764(uint32 actor_address);
uint32 sub_800C79DC(uint32 actor_address);
uint32 sub_800C7A60(void);
uint32 sub_800C7F08(uint32 first_argument, uint32 second_argument);
uint32 sub_800C85C0(uint32 actor_address);
uint32 sub_800C85CC(uint32 actor_address);
uint32 sub_800C8644(void);
uint32 sub_800C8650(void);
uint32 sub_800C9550(uint32 actor_address);
uint32 sub_800C9794(uint32 first_argument, uint32 second_argument);
uint32 sub_800C9CD4(uint32 actor_address);
uint32 sub_800C9D58(void);
uint32 sub_800CA27C(uint32 actor_address);
uint32 sub_800CA300(void);
uint32 sub_800CC97C(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800CCD88(uint32 first_argument, uint32 second_argument);
uint32 sub_800CEDC8(uint32 actor_address);
uint32 sub_800CF204(uint32 actor_address, uint32 record_address);
uint32 sub_800D097C(uint32 actor_address, uint32 argument);
uint32 sub_800D0B34(uint32 argument);
uint32 sub_800D1480(uint32 actor_address, uint32 argument);
uint32 sub_800D1638(uint32 argument);
uint32 sub_800D1888(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800D1B3C(uint32 first_argument, uint32 second_argument);
uint32 sub_800D1E34(uint32 actor_address);
uint32 sub_800D1EB8(void);
uint32 sub_800D2880(uint32 actor_address);
uint32 sub_800D2904(void);
uint32 sub_800D3C0C(uint32 first_argument, uint32 second_argument);
uint32 sub_800D4010(uint32 actor_address);
uint32 sub_800D4094(void);
uint32 sub_800D4210(uint32 actor_address);
uint32 sub_800D4220(uint32 actor_address);
uint32 sub_800D4294(void);
uint32 sub_800D42A4(void);
uint32 sub_800D442C(uint32 actor_address);
uint32 sub_800D4444(uint32 actor_address);
uint32 sub_800D44B0(void);
uint32 sub_800D4680(uint32 actor_address);
uint32 sub_800D4704(void);
uint32 sub_800D47CC(uint32 actor_address, uint32 record_address);
uint32 sub_800D4A88(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800D4AA0(uint32 actor_address);
uint32 sub_800D4B24(void);
uint32 sub_800D4B3C(uint32 actor_address);
uint32 sub_800D4BC0(void);
uint32 sub_800D4C24(uint32 actor_address);
uint32 sub_800D4CA8(void);
uint32 sub_800D4D08(uint32 first_argument, uint32 second_argument);
uint32 sub_800D4D7C(uint32 actor_address);
uint32 sub_800D4D8C(uint32 actor_address);
uint32 sub_800D4E00(void);
uint32 sub_800D4E10(void);
uint32 sub_800D4EA4(void);
uint32 sub_800D4F48(uint32 actor_address);
uint32 sub_800D4FCC(void);
uint32 sub_800D5124(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800D5480(uint32 actor_address);
uint32 sub_800D5504(void);
uint32 sub_800D5E3C(uint32 actor_address, uint32 argument);
uint32 sub_800D5FF4(uint32 actor_address);
uint32 sub_800D6078(void);
uint32 sub_800D62D8(uint32 actor_address);
uint32 sub_800D635C(void);
uint32 sub_800D6468(uint32 actor_address);
uint32 sub_800D64EC(void);
uint32 sub_800D6670(void);
uint32 sub_800D6764(uint32 actor_address);
uint32 sub_800D6770(uint32 actor_address);
uint32 sub_800D67F4(void);
uint32 sub_800D6968(uint32 actor_address);
uint32 sub_800D69AC(uint32 actor_address);
uint32 sub_800D69EC(void);
uint32 sub_800D6A30(void);
uint32 sub_800D73D4(uint32 actor_address);
uint32 sub_800D7458(void);
uint32 sub_800D9C44(uint32 argument);
uint32 sub_800DC564(uint32 actor_address, uint32 argument);
uint32 sub_800DC71C(uint32 argument);
uint32 sub_800DEC2C(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800DED2C(uint32 first_argument, uint32 second_argument);
uint32 sub_800DF708(uint32 actor_address, uint32 argument);
uint32 sub_800DF8C0(uint32 argument);
uint32 sub_800DFD50(uint32 actor_address, uint32 unused_first, uint32 unused_second);
uint32 sub_800DFE18(uint32 first_argument, uint32 second_argument);
uint32 sub_800E0914(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800E0A14(uint32 first_argument, uint32 second_argument);
uint32 sub_800E19B0(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800E19C4(uint32 actor_address, uint32 argument);
uint32 sub_800E1B00(uint32 first_argument, uint32 second_argument);
uint32 sub_800E1B7C(uint32 argument);
uint32 sub_800E1E88(uint32 first_argument, uint32 second_argument);
uint32 sub_800E2B0C(uint32 actor_address, uint32 unused_first, uint32 unused_second);
uint32 sub_800E2BD4(uint32 first_argument, uint32 second_argument);
uint32 sub_800E4D70(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800E4E40(uint32 first_argument, uint32 second_argument);
uint32 sub_800E5038(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800E6100(uint32 actor_address, uint32 argument);
uint32 sub_800E61DC(uint32 argument);

uint32 sub_800C6E28(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue);
uint32 sub_800CA348(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue);
uint32 sub_800D41C8(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue);
uint32 sub_800D5BB0(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue);

uint32 insert_actor_callback_slot_800CC744(uint32 actor_address, uint32 selector);
uint32 sub_800C9F40(uint32 actor_address);
uint32 sub_800CAF40(uint32 flags);
uint32 sub_800CC790(uint32 actor_address, uint32 callback);
uint32 sub_800CDE88(uint32 actor_address, uint32 selector);
uint32 sub_800CDED4(uint32 actor_address, uint32 callback);
uint32 sub_800CDFD0(uint32 actor_address, uint32 selector);
uint32 sub_800CE01C(uint32 actor_address, uint32 callback);
uint32 sub_800CE780(uint32 actor_address);
uint32 sub_800CE810(uint32 actor_address);
uint32 sub_800CF458(uint32 actor_address);
uint32 sub_800CFD44(uint32 actor_address);
uint32 sub_800CFDD8(uint32 actor_address);
uint32 sub_800CFE48(uint32 actor_address);
uint32 sub_800D0168(uint32 actor_address);
uint32 sub_800D01F8(uint32 actor_address);
uint32 sub_800D172C(uint32 actor_address);
uint32 sub_800D17C0(uint32 actor_address);
uint32 sub_800D1830(uint32 actor_address);
uint32 sub_800D6544(uint32 actor_address);
uint32 sub_800DA91C(uint32 actor_address);

uint32 find_code_region_800D6284(uint32 container_address, uint32 point_address, uint32 identifier);
uint32 find_dual_code_region_800C75E0(uint32 container_address, uint32 point_address);
uint32 find_dual_code_region_800D4980(uint32 container_address, uint32 point_address);
uint32 sub_800C74FC(uint32 container_address, uint32 point_address, uint32 identifier);
uint32 sub_800D489C(uint32 container_address, uint32 point_address, uint32 identifier);
uint32 sub_800D6368(uint32 container_address, uint32 point_address);

uint32 copy_actor_player_positions_800D3ACC(uint32 actor_address);
uint32 sub_800CBBB4(uint32 actor_address);
uint32 sub_800CC850(uint32 actor_address);
uint32 sub_800CCD58(uint32 actor_address);
uint32 sub_800CE0DC(uint32 actor_address);
uint32 sub_800CE5E4(uint32 actor_address);
uint32 sub_800D342C(void);
uint32 sub_800D3674(void);
uint32 sub_800D4E14(void);
uint32 sub_800D505C(void);

uint32 actor_contains_unsigned_identifier_800CA790(uint32 actor_address, uint32 identifier);
uint32 sub_800C900C(uint32 actor_address);
uint32 sub_800CABA4(uint32 actor_address);
uint32 sub_800D5CFC(uint32 actor_address);
uint32 sub_800DD314(uint32 owner_address, uint32 selector_address, uint32 identifier_address);
uint32 sub_800DF658(uint32 packet_address, uint32 frame);

uint32 sub_80076DC8(uint32 packet_address, uint32 texture_address, uint32 red, uint32 green, uint32 blue);
uint32 sub_800C6270(uint32 actor_address);
uint32 sub_800E33D4(uint32 actor_address, uint32 cycle_address);
uint32 sub_800E3450(uint32 actor_address);

uint32 sub_800C64A4(void);
uint32 sub_800CB1A8(uint32 first_packet, uint32 second_packet, uint32 count, uint32 texture_address, uint32 mode);
uint32 sub_800CB65C(uint32 first_packet, uint32 second_packet, uint32 count, uint32 texture_address, uint32 mode);
uint32 sub_800D870C(uint32 actor_address, uint32 source_address, uint32 first_value, uint32 second_value, uint32 third_value);
uint32 sub_800DD6C0(uint32 actor_address, uint32 rectangle_address);
uint32 sub_800E10F0(uint32 first_packet, uint32 second_packet, uint32 count, uint32 texture_address, uint32 mode);

uint32 copy_active_object_state_800D5ABC(uint32 actor_address);
uint32 interpolate_packed_pair_800D72CC(uint32 actor_address, uint32 index, uint32 first_packed, uint32 second_packed);
uint32 sub_800CAB78(uint32 packet_address, uint32 count, uint32 texture_address, uint32 color);
uint32 sub_800DACF8(uint32 packet_address);
uint32 sub_800DC578(uint32 output_address, uint32 first_address, uint32 second_address, uint32 weight);
uint32 sub_800DE1B0(uint32 rectangle_address);
uint32 test_wrapped_screen_coordinates_800DCEC4(uint32 coordinate_address);
uint32 write_two_decimal_digits_800DA138(sint32 value, uint32 output_address);

uint32 append_screen_fade_packets_800E17E8(uint32 actor_address, uint32 ordering_table, uint32 color);
uint32 initialize_actor_vector_state_800D0A28(uint32 actor_address, uint32 first_value, uint32 second_value, uint32 third_value, uint32 position_address, uint32 rotation_address, uint32 velocity_address, uint32 red, uint32 green, uint32 blue);
uint32 round_coordinate_pair_to_grid_800DAAAC(uint32 coordinate_address);
uint32 sub_800D0D4C(void);
uint32 sub_800DCE1C(uint32 actor_address);
uint32 sub_800DD620(uint32 bounds_address, uint32 point_address);

uint32 sub_8001543C(uint32 actor_address);
uint32 sub_80036ED8(uint32 object_address, sint32 action, uint32 flags, uint32 mode, uint32 blend);
uint32 sub_800CA9D0(uint32 actor_address, uint32 frame);
uint32 sub_800CA9E0(uint32 actor_address, uint32 frame);
uint32 sub_800CAA90(uint32 actor_address, uint32 frame);
uint32 sub_800CABFC(uint32 actor_address, uint32 frame);
uint32 sub_800CAC0C(uint32 actor_address, uint32 frame);
uint32 sub_800CAD98(uint32 actor_address, uint32 frame);
uint32 sub_800CADA8(uint32 actor_address, uint32 frame);
uint32 sub_800CB3AC(uint32 actor_address, uint32 frame);
uint32 sub_800CB54C(uint32 actor_address, uint32 frame);
uint32 sub_800CB5FC(uint32 actor_address, uint32 frame);
uint32 sub_800CB6C4(uint32 actor_address, uint32 frame);
uint32 sub_800CB778(uint32 actor_address, uint32 frame);
uint32 sub_800CB914(uint32 actor_address, uint32 frame);
uint32 sub_800CCDC8(uint32 actor_address, uint32 frame);
uint32 sub_800CCE78(uint32 actor_address, uint32 frame);
uint32 sub_800CCFF4(uint32 actor_address, uint32 frame);
uint32 sub_800CD190(uint32 actor_address, uint32 frame);
uint32 update_actor_delayed_action_800CAA80(uint32 actor_address, uint32 frame);
uint32 update_actor_delayed_action_800CB2FC(uint32 actor_address, uint32 frame);
uint32 update_actor_sound_action_800CB528(uint32 actor_address, uint32 frame);

uint32 sub_800D412C(uint32 actor_address);
uint32 sub_800E513C(uint32 actor_address);
uint32 sub_800E51DC(uint32 actor_address);

uint32 create_initialized_actor_800C8038(uint32 first_argument, uint32 second_argument);
uint32 initialize_created_actor_800C81D0(uint32 actor_address, uint32 second_argument, uint32 first_argument, uint32 columns, uint32 rows);
uint32 sub_800C66A4(uint32 actor_address, uint32 second_argument, uint32 first_argument, uint32 columns, uint32 rows);
uint32 sub_800C68E4(uint32 first_argument, uint32 second_argument);
uint32 sub_800C7DF8(uint32 actor_address, uint32 second_argument, uint32 first_argument, uint32 columns, uint32 rows);
uint32 sub_800C8410(uint32 first_argument, uint32 second_argument);
uint32 sub_800C85B8(uint32 actor_address, uint32 second_argument, uint32 first_argument, uint32 columns, uint32 rows);
uint32 sub_800C87F8(uint32 first_argument, uint32 second_argument);

uint32 create_initialized_actor_800C6B84(uint32 first_argument, uint32 second_argument);
uint32 create_initialized_actor_800C6CC8(uint32 first_argument, uint32 second_argument);
uint32 sub_800C6B18(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800C6C5C(uint32 actor_address, uint32 first_argument, uint32 second_argument);

uint32 find_tagged_actor_record_800C8114(uint32 actor_address, uint32 identifier);
uint32 sub_800C6200(uint32 actor_address, uint32 identifier);
uint32 sub_800C7954(uint32 actor_address, uint32 identifier);
uint32 sub_800C7D2C(uint32 actor_address, uint32 identifier);

uint32 select_actor_tagged_record_800C7DB0(uint32 actor_address, uint32 identifier);
uint32 sub_800C6284(uint32 actor_address, uint32 identifier);
uint32 sub_800C79D8(uint32 actor_address, uint32 identifier);
uint32 sub_800C8198(uint32 actor_address, uint32 identifier);

uint32 actor_record_step_800C6390(uint32 actor_address);
uint32 sub_800C62C0(uint32 actor_address);
uint32 sub_800C7A14(uint32 actor_address);
uint32 sub_800C7AE4(uint32 actor_address);
uint32 sub_800C7C78(uint32 actor_address);
uint32 sub_800C7DEC(uint32 actor_address);
uint32 sub_800C7EBC(uint32 actor_address);
uint32 sub_800C8050(uint32 actor_address);
uint32 sub_800C81D4(uint32 actor_address);
uint32 sub_800C82A4(uint32 actor_address);
uint32 update_actor_record_800C6524(uint32 actor_address);
uint32 update_actor_record_800C8438(uint32 actor_address);

uint32 load_actor_signed_selected_coordinates_800CC744(uint32 actor_address);
uint32 lookup_grouped_halfword_value_800D0E28(uint32 group, uint32 identifier);
uint32 sub_800CA260(uint32 actor_address);
uint32 sub_800CDAB0(uint32 actor_address);
uint32 sub_800CEF54(uint32 actor_address);
uint32 sub_800CF020(uint32 actor_address);
uint32 sub_800D15CC(void);
uint32 sub_800D45E8(uint32 index, uint32 output_address);
uint32 sub_800D846C(uint32 bounds_address, uint32 point_address);
uint32 sub_800E38EC(uint32 actor_address);

uint32 sub_800CE5EC(uint32 actor_address, uint32 first_value, uint32 second_value, uint32 third_value, uint32 first_source, uint32 second_source);
uint32 sub_800D2B28(uint32 indices_address, uint32 output_address, uint32 count);
uint32 sub_800D4C04(void);
uint32 sub_800D5BFC(uint32 actor_address);
uint32 sub_800D6E50(uint32 actor_address);
uint32 sub_800DAB8C(uint32 actor_address);
uint32 sub_800DABE8(uint32 actor_address);
uint32 sub_800DECAC(uint32 identifier);

uint32 sub_800189C0(uint32 primitive_address);
uint32 sub_8001C50C(uint32 mode, uint32 count, uint32 channel, uint32 vertices_address, uint32 parameter_address);
uint32 sub_8001E310(uint32 texture_code);
uint32 sub_800C770C(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800D4AAC(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800D6494(uint32 actor_address, uint32 first_argument, uint32 second_argument);

uint32 actor_record_message_step_800C7EBC(uint32 actor_address, uint32 identifier);
uint32 sub_800C76FC(uint32 actor_address, uint32 identifier);
uint32 sub_800C7AD4(uint32 actor_address, uint32 identifier);

uint32 sub_800C7180(uint32 pose_address, uint32 selector, sint32 identifier, sint32 index, uint32 resource_address);
uint32 sub_800C77D4(uint32 actor_address);
uint32 sub_800C7864(void);
uint32 sub_800C78FC(uint32 actor_address);
uint32 sub_800D4520(uint32 pose_address, uint32 selector, sint32 identifier, sint32 index, uint32 resource_address);
uint32 sub_800D4B74(uint32 actor_address);
uint32 sub_800D4C9C_shared(uint32 actor_address);
uint32 sub_800D5F08(uint32 pose_address, uint32 selector, sint32 identifier, sint32 index, uint32 resource_address);
uint32 sub_800D655C(uint32 actor_address);
uint32 sub_800D65EC_shared(void);
uint32 sub_800D6684(uint32 actor_address);


uint32 sub_80017664(uint32 first_angle, uint32 second_angle);
uint32 sub_80017684(uint32 first_angle, uint32 second_angle);
uint32 sub_800C8708(sint32 first_angle, sint32 second_angle);
uint32 sub_800C9F94(sint32 first_angle, sint32 second_angle);
uint32 sub_800CCE14(sint32 first_angle, sint32 second_angle);
uint32 sub_800CE024(uint32 actor_address);
uint32 update_timed_actor_angle_800CE0B0(uint32 actor_address);

uint32 actor_record_message_step_800D42C8(uint32 actor_address, uint32 pose_address, uint32 selector, uint32 identifier);
uint32 sub_800C6F28(uint32 actor_address, uint32 pose_address, uint32 selector, uint32 identifier);
uint32 sub_800D5CB0(uint32 actor_address, uint32 pose_address, uint32 selector, uint32 identifier);

uint32 sub_800D4138(uint32 actor_address);
uint32 update_footprint_fade_800C6D98(uint32 actor_address);
uint32 update_footprint_fade_800D5B20(uint32 actor_address);

uint32 initialize_actor_control_800C86BC(uint32 actor_address);
uint32 sub_8002ED58(uint32 target_address, uint32 position_address);
uint32 sub_8002F0C8(uint32 control_address);
uint32 sub_8002F614(uint32 target_address, uint32 first, uint32 second, uint32 third, uint32 fourth, uint32 vector_address);
uint32 sub_800C7A34(uint32 actor_address);
uint32 sub_800C7D90(uint32 actor_address);
uint32 sub_800C7DA0(uint32 actor_address);
uint32 sub_800C9CFC(uint32 actor_address);
uint32 sub_800CA188(uint32 actor_address);

uint32 sub_800C820C(uint32 actor_address);
uint32 sub_800C84F4(uint32 actor_address);
uint32 sub_800C94B4(uint32 actor_address);
uint32 sub_800C96E4(uint32 actor_address);
uint32 sub_800C9708(uint32 actor_address);
uint32 sub_800C979C(uint32 actor_address);
uint32 sub_800C99F0(uint32 actor_address);

uint32 sub_800CB204(uint32 actor_address);
uint32 sub_800CCA90(uint32 actor_address);
uint32 sub_800CCD00_shared(uint32 actor_address);
uint32 sub_800CCE58(uint32 actor_address);
uint32 sub_800CD078_shared(uint32 actor_address);
uint32 sub_800CD8CC_shared(uint32 actor_address);
uint32 sub_800CE054(uint32 actor_address);
uint32 sub_800CE3D8(uint32 actor_address);
uint32 sub_800CE430(uint32 actor_address);
uint32 sub_800CE514(uint32 actor_address);
uint32 sub_800CE58C(uint32 actor_address);
uint32 sub_800CE6E4(uint32 actor_address);
uint32 sub_800CE6F0(uint32 actor_address);
uint32 sub_800CE904(uint32 actor_address);
uint32 sub_800D07A8(uint32 actor_address);
uint32 sub_800D1A78_shared(uint32 actor_address);
uint32 sub_800D3460_shared(uint32 actor_address);

uint32 sub_800176AC(uint32 mask_size);
uint32 sub_800CF58C_shared(uint32 packets_address, uint32 actor_address, uint32 enabled, uint32 side, uint32 mode, uint32 count);
uint32 sub_800CFCE0(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument);
uint32 sub_800D05DC(uint32 packets_address, uint32 actor_address, uint32 enabled, uint32 side, uint32 mode, uint32 count);
uint32 sub_800D0D30_shared(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument);
uint32 sub_800D80B8(uint32 packets_address, uint32 actor_address, uint32 enabled, uint32 side, uint32 mode, uint32 count);
uint32 sub_800D880C(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument);

uint32 sub_800CFDFC(uint32 first_argument, uint32 second_argument, uint32 third_argument);
uint32 sub_800D0E4C(uint32 first_argument, uint32 second_argument, uint32 third_argument);
uint32 sub_800D8928(uint32 first_argument, uint32 second_argument, uint32 third_argument);

uint32 sub_800219DC(uint32 parameter_address);
uint32 sub_800CFEAC(uint32 saved_argument);
uint32 sub_800D0EFC(uint32 saved_argument);
uint32 sub_800D89D8(uint32 saved_argument);

uint32 sub_800CB4D0(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument, uint32 fourth_argument);
uint32 sub_800CB53C(uint32 first_argument, uint32 second_argument, uint32 third_argument, uint32 fourth_argument);
uint32 sub_800CB984(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument, uint32 fourth_argument);
uint32 sub_800CB9F0(uint32 first_argument, uint32 second_argument, uint32 third_argument, uint32 fourth_argument);
uint32 sub_800CCA50(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument, uint32 fourth_argument);
uint32 sub_800CCD30(uint32 first_argument, uint32 second_argument, uint32 third_argument, uint32 fourth_argument);
uint32 sub_800D00A8(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument, uint32 fourth_argument);
uint32 sub_800D0388(uint32 first_argument, uint32 second_argument, uint32 third_argument, uint32 fourth_argument);
uint32 sub_800DF750(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument, uint32 fourth_argument);
uint32 sub_800DF9D0(uint32 first_argument, uint32 second_argument, uint32 third_argument, uint32 fourth_argument);
uint32 sub_800E1418(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument, uint32 fourth_argument);
uint32 sub_800E1484(uint32 first_argument, uint32 second_argument, uint32 third_argument, uint32 fourth_argument);

uint32 sub_800C76D4(uint32 container_address, uint32 point_address);
uint32 sub_800D4A74(uint32 container_address, uint32 point_address);
uint32 sub_800D645C_shared(uint32 container_address, uint32 point_address);

uint32 sub_800C85BC_shared(uint32 actor_address, uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue);
uint32 sub_800C9864_shared(uint32 actor_address, uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue);
uint32 sub_800C9AB8(uint32 actor_address, uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue);

uint32 sub_800C8800(uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue, uint32 unused_argument);
uint32 sub_800C9AA8(uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue, uint32 unused_argument);
uint32 sub_800C9CFC_shared(uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue, uint32 unused_argument);

uint32 sub_800D53DC(uint32 actor_address, uint32 parent_address, sint32 joint_index);
uint32 sub_800D6DC4(uint32 actor_address, uint32 parent_address, sint32 joint_index);

uint32 sub_800371C4(uint32 object_address, uint32 value);
uint32 sub_800C7F8C(uint32 actor_address);
uint32 sub_800C9818(uint32 actor_address);

uint32 create_grenade_actor_800D5450(uint32 reference_value, uint32 parent_address, sint32 joint_index, uint32 mode, uint32 unused_argument, uint32 source_address, uint32 configuration);
uint32 create_grenade_actor_800D6E38(uint32 reference_value, uint32 parent_address, sint32 joint_index, uint32 mode, uint32 unused_argument, uint32 source_address, uint32 configuration);

void sub_800D2808(uint32 target_value, uint32 record_address);
void sub_800D41F0(uint32 target_value, uint32 record_address);

uint32 actor_dispatch_step_800D0F78(uint32 actor_address);
uint32 actor_dispatch_step_800D2C84(uint32 actor_address);
uint32 sub_800CE428(uint32 actor_address);
uint32 sub_800CF264(uint32 actor_address);
uint32 sub_800CFE10(uint32 actor_address);
uint32 sub_800D0198(uint32 actor_address);
uint32 sub_800D0294(uint32 actor_address);
uint32 sub_800D0498(uint32 actor_address);
uint32 sub_800D058C(uint32 actor_address);
uint32 sub_800D06EC(uint32 actor_address);
uint32 sub_800D0E60(uint32 actor_address);
uint32 sub_800D1178(uint32 actor_address);
uint32 sub_800D129C(uint32 actor_address);
uint32 sub_800D1850(uint32 actor_address);
uint32 sub_800D2848(uint32 actor_address);
uint32 sub_800D2960(uint32 actor_address);
uint32 sub_800D2B60(uint32 actor_address);
uint32 sub_800D3238(uint32 actor_address);
uint32 sub_800DF950(uint32 actor_address, uint32 packet_address);
uint32 sub_800DFFC4(uint32 actor_address);
uint32 sub_800E2D80(uint32 actor_address);

uint32 create_gas_effect_actor_800E2C74(uint32 source_address, uint32 value, uint32 mode);
uint32 sub_800DFEB8(uint32 source_address, uint32 value, uint32 mode);


uint32 actor_dispatch_step_800D22A8(uint32 selected_sound);
uint32 sub_800D1FFC(void);
uint32 sub_800D256C(uint32 actor_address);
uint32 sub_800D2654(uint32 record_address);
uint32 sub_800D39E4(void);
uint32 sub_800D3C90(uint32 selected_sound);
uint32 sub_800D3F54(uint32 actor_address);
uint32 sub_800D403C(uint32 record_address);

uint32 blur_packet_step_800CF3EC(void);
uint32 blur_packet_step_800CF58C(uint32 packet_address, uint32 actor_address, uint32 value, uint32 buffer_index, uint32 first_mode, uint32 second_mode);
uint32 blur_packet_step_800D043C(void);
uint32 sub_800CFB44(uint32 actor_address);
uint32 sub_800D7F18(void);
uint32 sub_800D8670(uint32 actor_address);
uint32 update_blur_actor_800D0B94(uint32 actor_address);

uint32 sub_800931A4(uint32 packet_address, uint32 mode);
uint32 sub_800E0AC4(uint32 packet_address);

uint32 refresh_object_from_record_800D27D0(uint32 object_address, uint32 record_address);
uint32 sub_800CC598(uint32 actor_address);
uint32 sub_800D1AA0(uint32 object_address, uint32 record_address);
uint32 sub_800D29BC(void);
uint32 sub_800D33A4(uint32 actor_address);
uint32 sub_800E3BFC(uint32 object_address, uint32 record_address);
uint32 trigger_effect_when_state_two_800CDE24(uint32 actor_address);
uint32 update_periodic_effect_clock_800D2368(void);
uint32 update_periodic_effect_clock_800D3D50(void);

uint32 activate_record_if_requested_800C8304(uint32 actor_address);
uint32 actor_dispatch_step_800D5FD0(uint32 index, uint32 output_address);
uint32 initialize_actor_state_five_800CFB88(uint32 actor_address);
uint32 initialize_actor_state_five_800D0014(uint32 actor_address);
uint32 refresh_actor_hazard_snapshot_800CFB98(uint32 actor_address);
uint32 sub_800C8074(void);
uint32 sub_800C8248(uint32 actor_address);
uint32 sub_800C9900(void);
uint32 sub_800C9AD4(uint32 actor_address);
uint32 sub_800C9B90(uint32 actor_address);
uint32 sub_800CE1B0(uint32 actor_address);
uint32 sub_800CE62C(uint32 actor_address);
uint32 sub_800CF70C(uint32 actor_address);
uint32 sub_800D5B44(uint32 index, uint32 output_address);

sint32 sub_8005E8C4(uint32 object_address, uint32 current_zone, uint32 destination_zone);
uint32 actor_dispatch_step_800CDD84(uint32 actor_address);
uint32 actor_dispatch_step_800CF498(void);
uint32 advance_actor_in_linked_hazard_800CFC0C(uint32 actor_address);
uint32 advance_actor_in_linked_hazard_800D15F4(uint32 actor_address);
uint32 sub_800CED88(uint32 actor_address);
uint32 sub_800CF76C(uint32 actor_address);
uint32 sub_800CFCA8(uint32 actor_address);
uint32 sub_800D0120(uint32 actor_address);
uint32 sub_800D0770(uint32 actor_address);
uint32 sub_800D1690(uint32 actor_address);
uint32 sub_800D1B08(uint32 actor_address);

uint32 actor_dispatch_step_800D472C(uint32 container_address, uint32 point_address, sint32 first_value, sint32 second_value, sint32 third_value);
uint32 apply_record_orientation_request_800CD0E8(uint32 actor_address);
uint32 sub_800CCC58(uint32 actor_address);
uint32 sub_800CE974(uint32 actor_address);
uint32 sub_800D5C88(uint32 container_address, uint32 point_address, sint32 first_value, sint32 second_value, sint32 third_value);
uint32 sub_800D5FD0(uint32 container_address, uint32 point_address);
uint32 sub_800D6114(uint32 container_address, uint32 point_address, sint32 first_value, sint32 second_value, sint32 third_value);
uint32 update_actor_spatial_request_800CE058(uint32 actor_address);
uint32 update_actor_spatial_request_800CE4E4(uint32 actor_address);

uint32 actor_dispatch_step_800CFEEC(uint32 actor_address);
uint32 dispatch_actor_state_requests_800D1420(uint32 actor_address);
uint32 dispatch_actor_substate_requests_800D01F4(uint32 actor_address);
uint32 dispatch_actor_substate_requests_800D1BDC(uint32 actor_address);
uint32 sub_800CC8D4(void);
uint32 sub_800CCA94(uint32 actor_address);
uint32 sub_800CE160(void);
uint32 sub_800CE320(uint32 actor_address);
uint32 sub_800CE504(uint32 actor_address);
uint32 sub_800D2E08(uint32 actor_address);

void initialize_packet_colors_800E24B8(uint32 packet_address, sint32 packet_count);
void sub_800D82E8(uint32 packet_address, sint32 packet_count);
void sub_800E6318(uint32 packet_address);

uint32 sub_80036E78(uint32 object_address, sint32 motion, uint32 mode, uint32 blend);
uint32 sub_800C9A58(uint32 actor_address, sint32 state);
uint32 sub_800CA628(uint32 actor_address, sint32 state);
uint32 sub_800CB2E4(uint32 actor_address, sint32 state);
uint32 sub_800CBEB4(uint32 actor_address, sint32 state);

uint32 sub_800D8B00(uint32 actor_address, uint32 owner_value, uint32 source_value, uint32 side_length, uint32 mode);
uint32 sub_800E2CD0(uint32 actor_address, uint32 owner_value, uint32 source_value, uint32 side_length, uint32 mode);

uint32 sub_800D8BCC(uint32 owner_value, uint32 source_value, uint32 side_length, uint32 mode);
uint32 sub_800E2D9C(uint32 owner_value, uint32 source_value, uint32 side_length, uint32 mode);

uint32 alert_factory_step_800CFE68(uint32 actor_address, uint32 first_word, uint32 second_word, uint32 third_word, uint32 fourth_word, uint32 fifth_word, uint32 sixth_word);
uint32 create_alert_actor_800CD914(uint32 first_word, uint32 second_word, uint32 third_word, uint32 fourth_word, uint32 fifth_word, uint32 sixth_word);
uint32 create_alert_actor_800D77E0(uint32 first_word, uint32 second_word, uint32 third_word, uint32 fourth_word, uint32 fifth_word, uint32 sixth_word);
uint32 sub_800CC810(uint32 actor_address, uint32 first_word, uint32 second_word, uint32 third_word, uint32 fourth_word, uint32 fifth_word, uint32 sixth_word);
uint32 sub_800CCBB8(uint32 first_word, uint32 second_word, uint32 third_word, uint32 fourth_word, uint32 fifth_word, uint32 sixth_word);
uint32 sub_800CD638(uint32 actor_address, uint32 first_word, uint32 second_word, uint32 third_word, uint32 fourth_word, uint32 fifth_word, uint32 sixth_word);
uint32 sub_800D0210(uint32 first_word, uint32 second_word, uint32 third_word, uint32 fourth_word, uint32 fifth_word, uint32 sixth_word);
uint32 sub_800D7504(uint32 actor_address, uint32 first_word, uint32 second_word, uint32 third_word, uint32 fourth_word, uint32 fifth_word, uint32 sixth_word);

uint32 sub_800CA2B0(uint32 actor_address, sint32 state);
uint32 sub_800CBB3C(uint32 actor_address, sint32 state);

uint32 initialize_direction_options_800C78FC(uint32 actor_address);

uint32 select_actor_mode_state_800CE2E8(uint32 actor_address);
uint32 sub_800CE668(uint32 actor_address);
uint32 sub_800CF9C4(uint32 actor_address);
uint32 sub_800CFCD0(uint32 actor_address);
uint32 sub_800D0050(uint32 actor_address);
uint32 zone_state_step_800CDFDC(uint32 actor_address);

uint32 prepare_record_motion_branch_800C9158(uint32 actor_address, sint32 state);
uint32 prepare_record_motion_branch_800CA9E4(uint32 actor_address, sint32 state);
uint32 state_progress_step_800CF498(uint32 actor_address);
uint32 sub_800CE248(uint32 actor_address);
uint32 sub_800CFC30(uint32 actor_address);
uint32 sub_800D0094(uint32 actor_address);
uint32 sub_800D1A7C(uint32 actor_address);

uint32 motion_dispatch_step_800CFEEC(uint32 actor_address);
uint32 sub_800CB458(uint32 actor_address, sint32 state);
uint32 sub_800CCCE4(uint32 actor_address, sint32 state);
uint32 sub_800D1604(uint32 actor_address);
uint32 sub_800D2FEC(uint32 actor_address);

uint32 sub_800C875C(uint32 actor_address);
uint32 sub_800C94BC(uint32 actor_address, sint32 state);
uint32 sub_800C9FE8(uint32 actor_address);
uint32 sub_800CAD48(uint32 actor_address, sint32 state);

uint32 read_actor_byte_options_800C79D8(uint32 actor_address);
uint32 select_actor_followup_substate_800CE38C(uint32 actor_address);
uint32 select_actor_followup_substate_800CFD74(uint32 actor_address);
uint32 sub_800C9078(uint32 actor_address, sint32 state);
uint32 sub_800C9264(uint32 actor_address);
uint32 sub_800CA904(uint32 actor_address, sint32 state);

uint32 select_actor_global_mode_800CFEEC(uint32 actor_address);
uint32 sub_800C964C(uint32 actor_address, sint32 state);
uint32 sub_800CAED8(uint32 actor_address, sint32 state);
uint32 sub_800CDB38(uint32 actor_address);
uint32 sub_800CF520(uint32 actor_address);

uint32 sub_800C7044(uint32 actor_address);
uint32 sub_800C88D0(uint32 actor_address);
uint32 visibility_route_step_800CF498(uint32 actor_address);

uint32 sub_8005F178(uint32 object_address, uint32 point_address);

#endif
