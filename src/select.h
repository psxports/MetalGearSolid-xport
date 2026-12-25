#ifndef SELECT_H
#define SELECT_H

#include "common.h"

uint32 select_change_selection(uint32 actor_address, uint32 delta, uint32 incoming_s2, uint32 incoming_s3);
uint32 select_act(uint32 actor_address, uint32 incoming_s3);
sint32 select_initialize_actor(uint32 actor_address, uint32 incoming_s2, uint32 incoming_s3);
uint32 select_create_actor(uint32 actor_code, uint32 unused_context, uint32 incoming_s3);
uint32 select_remove_record(uint32 records_address, uint32 index);
uint32 select_insert_record(uint32 records_address, uint32 index);
uint32 select_swap_record_forward(uint32 records_address, uint32 index);
uint32 select_copy_record_bank(uint32 actor_address, uint32 bank_index);
uint32 select_initialize_draw_packets(uint32 actor_address);
uint32 select_draw_record_graphs(uint32 actor_address);
uint32 select_print_record_banks(uint32 actor_address);
uint32 select_restore_record_bank(uint32 actor_address, uint32 bank_index);
uint32 select_copy_records(uint32 source_address, uint32 destination_address);
uint32 select_destroy_editor(uint32 actor_address);
uint32 select_swap_record_backward(uint32 records_address, uint32 index, uint32 incoming_result);
uint32 select_update_editor(uint32 actor_address);
uint32 select_option_integer(uint32 option);
uint32 select_initialize_editor(uint32 actor_address);
uint32 select_create_editor(uint32 unused_argument, uint32 unused_context);
uint32 select_option_u16_or(uint32 option, uint32 default_value);
uint32 select_option_u16(uint32 option);
uint32 select_option_vector_or(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 select_option_vector(uint32 option, uint32 vector_address);
uint32 select_match_message_codes(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 select_build_dynamic_segment(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 select_destroy_actors_for_arrays(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);

#endif
