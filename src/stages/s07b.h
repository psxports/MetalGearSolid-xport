#ifndef S07B_H
#define S07B_H

#include "../common.h"

uint32 sub_800E45A4(uint32 option);
uint32 sub_800E45C8(uint32 option, uint32 default_value);
uint32 sub_800E4610(uint32 option);
uint32 sub_800E4634(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800E46B4(uint32 option, uint32 vector_address);
uint32 sub_800E46E4(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800E4794(void);
uint32 sub_800E47D4(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800E4A94(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800E50A8(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800E4E1C(uint32 actor_address);
uint32 sub_800E51D4(uint32 flags, uint32 duration);
uint32 sub_800E5274(uint32 message_id);
sint32 sub_800E6278(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800E6544(uint32 time_value, uint32 enable_value);
uint32 sub_800E65F0(uint32 message_id);
uint32 sub_800E5EA8(uint32 actor_address);
uint32 sub_800E05B8(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800E234C(uint32 unused_parameter, uint32 vector_address);
sint32 sub_800E23A4(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800E2848(uint32 argument, uint32 context);
uint32 sub_800E2314(uint32 actor_address, uint32 incoming_result);
uint32 sub_800E1E48(uint32 actor_address);

uint32 sub_800DE088(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DE368(uint32 argument, uint32 context);

uint32 sub_800DE560(uint32 actor_address, uint32 controller, uint32 output_address);

uint32 sub_800DE668(uint32 argument, uint32 context);

uint32 sub_800E671C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E682C(uint32 argument, uint32 context);

uint32 sub_800E6BF8(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E6E5C(uint32 argument, uint32 context);

uint32 sub_800E54B8(uint32 actor_address);

uint32 sub_800E55B8(uint32 unused_argument, uint32 unused_context);

uint32 sub_800E564C(uint32 record_address, uint32 x, uint32 y, uint32 first_texture, uint32 second_texture);

uint32 sub_800E5B0C(uint32 actor_address, uint32 unused_argument, uint32 unused_context);

uint32 sub_800E5C30(uint32 argument, uint32 context);

uint32 sub_800E5830(uint32 ordering_table, uint32 record_address);

uint32 sub_800E5A20(uint32 actor_address);

uint32 sub_800E5CC4(uint32 actor_address);

uint32 sub_800E5D5C(uint32 x, uint32 y, uint32 delay, uint32 duration, uint32 first_texture, uint32 second_texture);

uint32 sub_800E5E80(uint32 x, uint32 y, uint32 delay, uint32 duration, uint32 texture);

uint32 sub_800E77E8(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E78B8(uint32 argument, uint32 context);

uint32 sub_800E7638(uint32 actor_address);

uint32 sub_800E7734(uint32 actor_address);

uint32 sub_800E76BC(uint32 actor_address);

uint32 sub_800E1674(uint32 actor_address);

uint32 sub_800E1744(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E1AEC(uint32 argument, uint32 context);

uint32 sub_800E06BC(uint32 actor_address, uint32 packet_address, uint32 count, uint32 texture_address, uint32 incoming_result);

uint32 sub_800E077C(uint32 actor_address, uint32 first_address, uint32 second_address);

uint32 sub_800E095C(uint32 actor_address);

uint32 sub_800DCE48(uint32 actor_address);

uint32 sub_800E194C(uint32 actor_address, uint32 position_address, uint32 direction_address, uint32 parameter);

uint32 sub_800E1C54(uint32 position_address, uint32 direction_address, uint32 parameter);

uint32 sub_800DBFE4(uint32 actor_address);

uint32 sub_800DC118(uint32 actor_address);

uint32 sub_800DC1DC(uint32 actor_address);

uint32 sub_800DC234(uint32 actor_address);

uint32 sub_800DC27C(uint32 actor_address, XportMemoryRef position_ref, XportMemoryRef rotation_ref, sint32 mode, uint32 context);

sint32 sub_800DCE88(void);

uint32 sub_800DCF08(uint32 actor_address);

static uint32 sub_800DD0C4(uint32 actor_address);

uint32 sub_800DD33C(void);

uint32 sub_800E7390(void);

uint32 sub_800E7490(void);

uint32 sub_800E74C0(void);

uint32 sub_800E6F58(void);

uint32 sub_800E7138(uint32 actor_address, uint32 red, uint32 green, uint32 blue);

uint32 sub_800E7240(uint32 red, uint32 green, uint32 blue);

uint32 sub_800E72F0(void);

uint32 sub_800E0478(uint32 actor_address);

uint32 sub_800E0518(uint32 actor_address);

uint32 sub_800DF724(uint32 actor_address);

uint32 sub_800DF8BC(uint32 actor_address);

uint32 sub_800E04C8(uint32 actor_address);

uint32 sub_800E02AC(uint32 actor_address);

uint32 sub_800E0190(uint32 actor_address);

uint32 sub_800DFEA8(uint32 actor_address);

uint32 sub_800E01E4(uint32 actor_address);

uint32 sub_800E0068(uint32 actor_address);

uint32 sub_800DFBB8(uint32 actor_address);

uint32 sub_800DFE3C(uint32 actor_address);

uint32 sub_800DFD78(uint32 actor_address, uint32 voice_command);

static void sub_800CDA48_s07b(uint32 actor_address);
void sub_800CF2F4(uint32 actor_address);
void sub_800D32A0(uint32 actor_address);
void sub_800D3800(uint32 actor_address);

uint32 sub_800DF84C(uint32 actor_address);

static uint32 sub_800CF0DC(uint32 actor_address, uint32 mode);
uint32 sub_800C7A20(uint32 actor_address, uint32 mode);
uint32 sub_800C7A48(uint32 actor_address);

uint32 sub_800DD56C(uint32 unused_argument, uint32 output_address);
uint32 sub_800DD5C8(uint32 unused_argument, uint32 output_address);

uint32 sub_800DD624(uint32 unused_argument, uint32 output_address);

uint32 sub_800E3FCC(uint32 actor_address, uint32 unused_first, uint32 unused_second);
uint32 sub_800E4094(uint32 first_argument, uint32 second_argument);

uint32 sub_800DE804(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue);

uint32 sub_800DE3FC(uint32 actor_address);
uint32 sub_800DF3FC(uint32 flags);

uint32 sub_800DD4C8(uint32 actor_address);
uint32 sub_800DEC4C(uint32 actor_address, uint32 identifier);
uint32 sub_800DF060(uint32 actor_address);

uint32 sub_800E669C(uint32 actor_address);

uint32 sub_800C67D4(uint32 actor_address, uint32 second_argument, uint32 first_argument, uint32 columns, uint32 rows);
uint32 sub_800C6A14(uint32 first_argument, uint32 second_argument);

static uint32 sub_800D472C_s07b(uint32 actor_address, uint32 first_argument, uint32 second_argument);
static uint32 sub_800DBF50(uint32 first_argument, uint32 second_argument);
uint32 sub_800CCE60(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800CD078(uint32 first_argument, uint32 second_argument);
uint32 sub_800D49B8(uint32 first_argument, uint32 second_argument);
uint32 sub_800DBCB4(uint32 actor_address, uint32 first_argument, uint32 second_argument);

uint32 sub_800C6330(uint32 actor_address, uint32 identifier);

uint32 sub_800C63B4(uint32 actor_address, uint32 identifier);

static uint32 sub_800C64C0_s07b(uint32 actor_address);
static uint32 sub_800C6654(uint32 actor_address);
uint32 sub_800C63F0(uint32 actor_address);


uint32 sub_800C60D8(uint32 actor_address, uint32 identifier);

uint32 sub_800DC6C8(uint32 actor_address);
uint32 sub_800DC8F8(uint32 actor_address);
uint32 sub_800DC9B0(uint32 actor_address);

uint32 sub_800E31B4(uint32 packets_address, uint32 actor_address, uint32 enabled, uint32 side, uint32 mode, uint32 count);
uint32 sub_800E3908(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument);

uint32 sub_800E3A24(uint32 first_argument, uint32 second_argument, uint32 third_argument);

uint32 sub_800E3AD4(uint32 saved_argument);

uint32 sub_800E1A18(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument, uint32 fourth_argument);
uint32 sub_800E1CF8(uint32 first_argument, uint32 second_argument, uint32 third_argument, uint32 fourth_argument);

uint32 sub_800DCA78(uint32 actor_address, uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue);

uint32 sub_800DCCBC(uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue, uint32 unused_argument);

uint32 sub_800E3BCC(uint32 actor_address, uint32 packet_address);
uint32 sub_800E4240(uint32 actor_address);

static uint32 sub_800E4134(uint32 source_address, uint32 value, uint32 mode);


uint32 sub_800E3014(void);
uint32 sub_800E376C(uint32 actor_address);

uint32 sub_800E796C(uint32 packet_address);

static uint32 sub_800E17D8_s07b(uint32 actor_address, uint32 first_word, uint32 second_word, uint32 third_word, uint32 fourth_word, uint32 fifth_word, uint32 sixth_word);
uint32 sub_800E1B80(uint32 first_word, uint32 second_word, uint32 third_word, uint32 fourth_word, uint32 fifth_word, uint32 sixth_word);
uint32 sub_800E2600(uint32 actor_address, uint32 first_word, uint32 second_word, uint32 third_word, uint32 fourth_word, uint32 fifth_word, uint32 sixth_word);
uint32 sub_800E28DC(uint32 first_word, uint32 second_word, uint32 third_word, uint32 fourth_word, uint32 fifth_word, uint32 sixth_word);

#endif
