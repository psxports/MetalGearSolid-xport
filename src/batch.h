#ifndef BATCH_H
#define BATCH_H

#include "common.h"

uint32 mark_heap_block_for_deferred_free(uint32 heap_index, uint32 block_address);

/* src/batch_6.c */
uint32 sub_8003C0BC(uint32 packet_address, uint32 x, uint32 y, uint32 template_address, uint32 color);
uint32 sub_8003C114(uint32 cursor_address, uint32 sprite_address, uint32 template_address);
uint32 sub_8003CCD4(uint32 cursor_address, sint32 position, uint32 style);

uint32 sub_800411B0(uint32 cursor_address, sint32 x, sint32 y, sint32 lagged, sint32 life, sint32 maximum, uint32 title_address);
uint32 draw_ui_glyphs(uint32 output_address, XportMemoryRef layout, XportMemoryRef text);
uint32 sub_800408F4(uint32 actor_address);
uint32 sub_8003E034(uint32 actor_address);
uint32 sub_80040388(sint32 selection);
uint32 sub_8003DA30(sint32 selection);
uint32 sub_80040AB0(uint32 actor_address, uint32 context_address);
uint32 sub_8003E278(uint32 actor_address, uint32 context_address);
uint32 sub_8003E878(void);
uint32 sub_8003F984(void);
void sub_8003F978(void);
uint32 sub_8003FB1C(uint32 state_address, uint32 pad_address);
uint32 sub_8003E5B0(uint32 state_address, uint32 buttons, uint32 incoming_result);
uint32 sub_8003FEB8(uint32 actor_address, uint32 context_address, uint32 state_address, sint32 x_offset, sint32 y_offset);
uint32 sub_80039F48(void);
uint32 sub_8003AD50(void);
void sub_8003AD64(void);
uint32 sub_8004A4AC(uint32 actor_address);
uint32 sub_80018D20(void);
uint32 sub_80018CF8(void);
uint32 sub_8004A440(uint32 actor_address);
uint32 sub_8003A08C(void);
uint32 sub_8003A020(void);
uint32 sub_80034B24(uint32 command, uint32 argument);
uint32 sub_8004FAB0(uint32 procedure);
uint32 sub_8004FA58(uint32 procedure, uint32 mode);
uint32 sub_80042990(uint32 cursor_address);
uint32 sub_80043AC0(uint32 actor_address, uint32 context_address, uint32 pad_address);
uint32 next_collision_object(uint32 previous_address);
uint32 sub_80017534(uint32 angle, sint32 length, XportMemoryRef vector);
uint32 sub_80017658(uint32 angle, sint32 delta);

/* src/batch_7.c */
uint32 sub_80041124(uint32 state_address);
uint32 sub_80041778(uint32 cursor_address, uint32 state_address);
uint32 sub_800419A0(uint32 actor_address);

/* src/batch_9.c */
uint32 sub_8003FEF4(uint32 state_address, uint32 pad_address);
uint32 sub_8003FF54(uint32 state_address, uint32 pad_address);
uint32 sub_80040DD4(uint32 actor_address, uint32 context_address);
uint32 sub_8003ED5C(uint32 actor_address, uint32 context_address);

/* src/batch_10.c */
uint32 sub_8004468C(uint32 actor_address);
uint32 sub_800446C4(uint32 actor_address, uint32 context_address);

/* src/batch_11.c */
uint32 sub_8009114C(void);
uint32 sub_8003B284(uint32 actor_address, uint32 ordering_address, XportMemoryRef descriptor, uint32 x, uint32 y, uint32 center_color, uint32 edge_color, uint32 scale);

/* src/batch_13.c */
uint32 sub_8003B528(uint32 actor_address, uint32 ordering_address, uint32 options);

/* src/batch_14.c */
uint32 sub_8003C228(uint32 cursor_address, uint32 y, uint32 style);

/* src/batch_15.c */
uint32 sub_8003C630(uint32 cursor_address, uint32 style);

/* src/batch_16.c */
uint32 sub_8003C424(uint32 cursor_address, uint32 style);
uint32 sub_8003C9C4(uint32 cursor_address, uint32 parameter, uint32 style);

/* src/batch_17.c */
uint32 sub_80017298(void);
void sub_800326DC(void);
void sub_8003F29C(void);
uint32 sub_8003F850(uint32 state_address, sint32 direction);
uint32 sub_8003F8A0(uint32 state_address, sint32 direction, sint32 duration);
uint32 sub_8003F924(uint32 state_address);

uint32 sub_8003F610(uint32 state_address);

/* src/batch_18.c */
uint32 sub_8003F798(uint32 state_address, uint32 step, uint32 incoming_result);
uint32 sub_8003F7F4(uint32 state_address, uint32 step, uint32 incoming_result);

/* src/batch_19.c */
uint32 sub_8008ECF0(uint32 port);

/* src/batch_20.c */
uint32 sub_8001C65C(uint32 block_address, uint32 incoming_result);
uint32 sub_8003F554(uint32 count);
void sub_8003F5DC(uint32 record_address, uint32 id, uint32 quantity);
uint32 sub_8003F700(uint32 state_address, sint32 id);
uint32 sub_8003F25C(uint32 pool_address, sint32 count, uint32 incoming_result);

uint32 defer_heap2_block_free(uint32 block_address);

/* src/batch_21.c */
uint32 sub_80041CC0(uint32 style);

/* src/batch_22.c */
uint32 sub_8003F990(void);
uint32 sub_8003F9C0(void);

uint32 sub_8003FE64(uint32 actor_address, uint32 context_address, uint32 state_address);
uint32 sub_8003FC30(uint32 actor_address, uint32 context_address, uint32 state_address);
uint32 sub_80040480(sint32 selection);
uint32 sub_80041E5C(uint32 actor_address, uint32 context_address, uint32 title_address);
uint32 sub_8003D974(sint32 selection);
uint32 sub_8003DAF4(uint32 actor_address, uint32 context_address, sint32 value);

/* src/batch_23.c */
uint32 sub_8003F5EC(uint32 destination_address, uint32 source_address);
uint32 sub_8004197C(void);
uint32 sub_800420CC(void);
uint32 sub_800407E8(uint32 actor_address);

/* src/batch_24.c */
uint32 sub_8003DF44(uint32 actor_address);

/* src/batch_25.c */
uint32 sub_80041E20(uint32 text_address);
uint32 sub_80041928(uint32 cursor_address, sint32 x, sint32 y);
uint32 sub_800456A4(uint32 actor_address, uint32 ordering_address, uint32 x, uint32 y, uint32 text_address, uint32 flags);

/* src/batch_26.c */
uint32 sub_80045528(uint32 actor_address, uint32 ordering_address, uint32 x, uint32 y, sint32 value, uint32 flags);
uint32 sub_80044F24(uint32 cursor_address, XportMemoryRef layout, sint32 value);
uint32 sub_800703F0(XportMemoryRef configuration, XportMemoryRef parameters);

/* src/batch_29.c */
uint32 sub_800703A0(XportMemoryRef parameters, uint32 actor_address, XportMemoryRef configuration, uint32 mode);
uint32 sub_80070120(uint32 actor_address);
uint32 sub_8007019C(uint32 actor_address);
uint32 sub_800701FC(XportMemoryRef parameters, uint32 actor_address, uint32 mode);
uint32 sub_8007BA7C(void);
uint32 sub_8007BAD4(void);
uint32 sub_80070660(uint32 position_address);
uint32 sub_80018A6C(uint32 primitive_address);

/* src/batch_30.c */
uint32 sub_8007B998(uint32 color);
uint32 sub_8007B8BC(void);

/* src/batch_32.c */
uint32 sub_8003F2A8(void);

/* src/batch_33.c */
uint32 sub_8003F9E8(uint32 coordinates_address, sint32 distance, XportMemoryRef output_x, XportMemoryRef output_y);
uint32 sub_8003FA48(uint32 coordinates_address, sint32 distance, XportMemoryRef output_x, XportMemoryRef output_y, uint32 incoming_result);
uint32 sub_8003FAA0(uint32 coordinates_address, sint32 distance, XportMemoryRef output_x, XportMemoryRef output_y, uint32 incoming_result);

/* src/batch_34.c */
uint32 sub_8003F500(uint32 packet_address, uint32 descriptor_address, uint32 x, uint32 y);
uint32 sub_80045AD0(uint32 cursor_address, uint32 x, uint32 y, uint32 descriptor_address);
uint32 sub_80045B84(uint32 cursor_address, uint32 x, uint32 y);
uint32 sub_80045BAC(uint32 cursor_address, uint32 x, uint32 y);

/* src/batch_35.c */
uint32 sub_80040000(uint32 cursor_address, uint32 x, uint32 y, uint32 active);
uint32 sub_80045570(uint32 actor_address, uint32 x, uint32 y, sint32 quantity, sint32 maximum);

uint32 sub_800453EC(uint32 actor_address, uint32 ordering_address, uint32 x, uint32 y, sint32 filled, sint32 count, sint32 tinted_count, uint32 incoming_result);

/* src/batch_36.c */
uint32 sub_8003F31C(uint32 descriptor_address);
uint32 sub_8003DC54(uint32 actor_address, uint32 ordering_address, uint32 x, uint32 y, uint32 entry_address);
uint32 sub_80040524(uint32 actor_address, uint32 ordering_address, uint32 x, uint32 y, uint32 entry_address);

sint32 picture_camera_zoom_limit(uint32 actor_address);

uint32 subtract_short_vectors(XportMemoryRef first, XportMemoryRef second, XportMemoryRef output);

uint32 sub_800279B8(uint32 current, uint32 target, uint32 step);

uint32 sub_8002EBF4(void);

uint32 sub_8002F564(uint32 target_address, uint32 flags, uint32 side, uint32 extent_address);

void sub_8001C824(uint32 object_address);

uint32 sub_80033DE8(uint32 object_address, uint32 light_address, uint32 light_count);

uint32 graphics_create_object(uint32 resource_address, uint32 flags, uint32 channel);

uint32 graphics_enqueue_object(uint32 object_address);


uint32 sub_80028104(uint32 current_address, uint32 target_address, uint32 step, uint32 count);

uint32 sub_80039FD4(void);

uint32 sub_8003A10C(uint32 stream, uint32 flags);




uint32 sub_800176DC(uint32 mask_size);

uint32 sub_80018D4C(uint32 index, uint32 callback_address);

uint32 sub_80034BDC(uint32 block_address, uint32 incoming_result);


uint32 sub_8001B0F0(uint32 object_address, uint32 buffer_index, uint32 incoming_result);

uint32 sub_80027BBC(uint32 current_address, uint32 target_address, uint32 count, uint32 incoming_result);

uint32 sub_80027C14(uint32 current_address, uint32 target_address, uint32 count, uint32 incoming_result);

uint32 sub_80027C74(uint32 current_address, uint32 target_address, uint32 count, uint32 incoming_result);

uint32 sub_80027E58(uint32 current_address, uint32 target_address, uint32 count, uint32 incoming_result);

uint32 sub_80027ED4(uint32 current_address, uint32 target_address, uint32 count, uint32 incoming_result);

uint32 sub_8002777C(uint32 control_address, uint32 attribute, uint32 incoming_result);

uint32 sub_8005E6E8(uint32 object_address, XportMemoryRef position, uint32 prior_indices);

uint32 sub_80026EC0(uint32 control_address, uint32 argument, uint32 context);

uint32 sub_80026FA4(uint32 control_address);

uint32 sub_8002776C(uint32 control_address, uint32 first, uint32 second, uint32 third, uint32 incoming_result);

uint32 sub_800276FC(uint32 control_address, uint32 position_parameter, uint32 direction_parameter);

uint32 sub_80027784(uint32 control_address, uint32 attribute, uint32 incoming_result);



uint32 sub_8007BDA0(uint32 count, uint32 vertices_address);

void sub_8001C904(uint32 input_address, uint32 output_address, uint32 count);

uint32 sub_8001B384(uint32 record_address, uint32 buffer_index, uint32 incoming_result);

uint32 sub_8005F5F0(uint32 sequence_address, uint32 flags);

uint32 sub_80017494(XportMemoryRef first, XportMemoryRef second);

uint32 sub_8001AD44(uint32 position_address, uint32 output_address);

sint32 sub_800278D0(sint32 current, sint32 target);
sint32 sub_80027930(sint32 current, sint32 target);
sint32 sub_800279EC(sint32 current, sint32 target, sint32 factor);

sint32 sub_800278FC(sint32 current, sint32 target);

uint32 sub_80021A2C(uint32 parameter_address, XportMemoryRef destination);

uint32 sub_8007BB34(uint32 setup_callback, uint32 pixel_callback);

uint32 sub_8007BB84(void);

uint32 sub_80034898(uint32 position_address, uint32 sound_code, sint32 mode);

uint32 sub_80017310(XportMemoryRef first, XportMemoryRef second, XportMemoryRef output);


uint32 sub_8003A92C(void);

#endif
