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
uint32 sub_800D8A18(uint32 message_id, uint32 candidate_count, XportMemoryRef codes);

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

uint32 sub_800CA0A4(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CA1AC(uint32 argument, uint32 context);

uint32 sub_800D66A8(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D67B0(uint32 argument, uint32 context);

uint32 sub_800DAA80(uint32 actor_address, uint32 argument, uint32 context);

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

uint32 sub_8001C6F0(uint32 position_address, uint32 rotation_address);

uint32 sub_80036B50(uint32 objects_address);

uint32 sub_800355A8(uint32 packet, uint32 texture);

uint32 sub_80033364(uint32 context);

uint32 sub_800369B8(uint32 object_address, uint32 resource_hash, uint32 flags, uint32 configuration);

uint32 sub_80036DD0(uint32 object_address);

uint32 sub_800E3304(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E3654(uint32 argument, uint32 context);

uint32 sub_80072340(uint32 context_address, uint32 segment_address);

uint32 sub_8007254C(uint32 context_address, uint32 floor_address);

uint32 sub_800E0E00(uint32 object_address);

uint32 sub_800E28F8(uint32 actor_address);

uint32 sub_800E2AA0(uint32 actor_address);

uint32 sub_8002ECBC(uint32 target_address, uint32 incoming_result);

uint32 sub_800E325C(uint32 actor_address);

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

uint32 sub_800D1A00(uint32 resource, uint32 model_context);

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

uint32 sub_800CC77C(uint32 actor_address, uint32 argument, uint32 context);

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

uint32 sub_800DB1D4(uint32 actor_address);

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

#endif
