#ifndef ROLL_H
#define ROLL_H

#include "common.h"

typedef struct ROLL_MOVIE_SOURCE
{
    uint32 movie_id;
    uint32 frames;
    uint32 original_position;
    const char *path;
    const char *control_path;
    const char *stream_path;
} ROLL_MOVIE_SOURCE;

typedef struct ROLL_MOVIE_PRESENTATION
{
    uint32 actor_address;
    uint32 packet_storage;
    uint32 frame_count;
    uint32 number;
    uint32 next_page;
    uint32 next_word_x;
    uint32 shade;
    uint32 position;
    uint32 size;
    uint8 *frame_rgb;
    uint32 *frame_pixels;
    sint32 visible;
    sint32 uploading;
    sint32 interrupted;
    sint32 audio_applied;
    sint16 master_volume[2];
    sint16 master_mode[2];
    sint32 cd_reverb;
} ROLL_MOVIE_PRESENTATION;

const ROLL_MOVIE_SOURCE *roll_resolve_movie_source(uint32 descriptor_address);
sint32 roll_load_movie_control(uint32 actor_address, const ROLL_MOVIE_SOURCE *source);
void roll_update_movie_subtitle(uint32 actor_address);
sint32 roll_compose_movie_strip(uint8 *rgb, uint32 rows, uint32 shade);
sint32 roll_prepare_movie_subtitle_frame(uint32 packet_storage, uint32 *position, uint32 *size, sint32 *visible);
sint32 roll_bind_movie_presentation(ROLL_MOVIE_PRESENTATION *context, XportFmvPresentation *presentation, uint32 actor_address, uint32 packet_storage, const ROLL_MOVIE_SOURCE *source);
sint32 roll_play_native_movie(uint32 actor_address);
sint32 roll_run_native_movie_actor(uint32 actor_address);
uint32 roll_finish_native_movie_actor(uint32 actor_address);

uint32 roll_clear_scanline_buffer(void);
uint32 roll_create_movie_actor(uint32 movie_id);
uint32 roll_create_movie_from_script(uint32 movie_id);
uint32 roll_finish_movie_actor(uint32 actor_address);
uint32 roll_link_frame_sprites(uint32 packets_address, uint32 draw_modes_address, uint32 ordering_address, uint32 brightness);
uint32 roll_option_integer(uint32 option);
uint32 roll_finish_telop(uint32 actor_address, uint32 incoming_result);
uint32 roll_initialize_telop(uint32 actor_address);
uint32 roll_create_telop(uint32 message_id);
uint32 roll_update_telop(uint32 actor_address);
uint32 roll_decode_telop_frame(uint32 frame_address);
uint32 roll_match_message_codes(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 roll_decode_byte_runs(uint32 destination_address, uint32 source_address, uint32 byte_count);
uint32 roll_decode_row(uint32 destination_address, uint32 source_address, uint32 byte_count);
uint32 roll_expand_palette_pairs(uint32 destination_address, uint32 packed_address, uint32 palette_address, uint32 pixel_count, uint32 incoming_result);
uint32 roll_option_u16_or(uint32 option, uint32 default_value);
uint32 roll_option_u16(uint32 option);
uint32 roll_option_vector_or(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 roll_option_vector(uint32 option, uint32 vector_address);
uint32 roll_build_dynamic_segment(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 roll_destroy_actors_for_arrays(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
uint32 roll_prepare_background_movie(uint32 movie_id);
uint32 roll_begin_background_movie(uint32 actor_address);
uint32 roll_end_background_movie(uint32 actor_address);
uint32 roll_poll_background_movie(uint32 actor_address);
uint32 roll_start_background_movie(void);
uint32 roll_stop_background_movie(void);
uint32 roll_seek_background_movie(uint32 sector);
uint32 roll_decode_next_background_frame(void);
void roll_movie_output_callback(void);
uint32 roll_run_background_movie(void);
uint32 roll_decode_next_row(uint32 destination_address, uint32 source_address, uint32 byte_count);
uint32 roll_clear_scanline_span(uint32 pixel_offset, uint32 pixel_count);
uint32 roll_upload_scrolling_scanline(uint32 actor_address);
uint32 roll_advance_credit_frame(uint32 actor_address);
uint32 roll_link_credit_strips(uint32 packets_address, uint32 draw_modes_address, uint32 ordering_address);
uint32 roll_link_scrolling_strips(uint32 packets_address, uint32 draw_modes_address, uint32 vertical_offset, uint32 ordering_address, uint32 brightness);
uint32 roll_expand_credit_palette(uint32 destination_address, uint32 packed_address, uint32 palette_address, uint32 pixel_count, uint32 incoming_result);
uint32 roll_update_credits(uint32 actor_address);
uint32 roll_initialize_credits(uint32 actor_address, uint32 movie_id);
uint32 roll_finish_credits(uint32 actor_address);
uint32 roll_create_credits(uint32 movie_id);

#endif
