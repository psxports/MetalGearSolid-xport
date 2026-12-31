#ifndef S19A_H
#define S19A_H

#include "../common.h"

uint32 sub_800DB81C(uint32 option);
uint32 sub_800DB840(uint32 option, uint32 default_value);
uint32 sub_800DB888(uint32 option);
uint32 sub_800DB8AC(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800DB92C(uint32 option, uint32 vector_address);
uint32 sub_800DB95C(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800DBA4C(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800DBD0C(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800DFDA4(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800DFB18(uint32 actor_address);
uint32 sub_800DFED0(uint32 flags, uint32 duration);
uint32 sub_800DFF70(uint32 message_id);
sint32 sub_800E03EC(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800E06B8(uint32 time_value, uint32 enable_value);
uint32 sub_800E0764(uint32 message_id);
uint32 sub_800E001C(uint32 actor_address);
uint32 sub_800C7B4C(uint32 unused_parameter, uint32 vector_address);

uint32 sub_800E08B8(void);

uint32 sub_800E08CC(void);

uint32 sub_800CD33C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CD61C(uint32 argument, uint32 context);

uint32 sub_800CD814(uint32 actor_address, uint32 controller, uint32 output_address);

uint32 sub_800CD91C(uint32 argument, uint32 context);

uint32 sub_800E11B8(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E122C(uint32 argument, uint32 context);

uint32 sub_800E1028(uint32 actor_address);

uint32 sub_800E1574(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E1644(uint32 argument, uint32 context);

uint32 sub_800E13C4(uint32 actor_address);

uint32 sub_800E14C0(uint32 actor_address);

uint32 sub_800E1448(uint32 actor_address);

uint32 sub_800DF900(uint32 resource, uint32 model_context, uint32 flags);

uint32 sub_800DF99C(uint32 resource, uint32 model_context);

uint32 sub_800E0EE8(uint32 actor_address, uint32 argument);

uint32 sub_800E0F94(uint32 argument, uint32 context);

uint32 sub_800E0810(void);

uint32 sub_800E0BB0(uint32 index);

uint32 sub_800E0DA8(uint32 actor_address);

uint32 sub_800E0884(void);

uint32 sub_800E0C28(uint32 index, uint32 repeat);

uint32 sub_800E08F0(void);

uint32 sub_800E0CE8(uint32 request_next);

uint32 sub_800E0D7C(void);

uint32 sub_800E0EC8(uint32 incoming_result);

uint32 sub_800CC0FC(uint32 actor_address);

uint32 sub_800DF6C4(uint32 actor_address);

uint32 sub_800DF754(uint32 actor_address, uint32 unused_argument, uint32 context);

uint32 sub_800DF804(uint32 argument, uint32 context);

uint32 sub_800DF898(uint32 object_address, uint32 hash, uint32 flags);

uint32 sub_800E17FC(uint32 actor_address, uint32 matrix_address, uint32 flags, uint32 duration);

uint32 sub_800E188C(uint32 matrix_address, uint32 flags, uint32 duration);

uint32 sub_800E1ADC(uint32 actor_address);

uint32 sub_800E2000(uint32 actor_address, uint32 matrix_address, uint32 flags, uint32 duration);

uint32 sub_800E2090(uint32 matrix_address, uint32 flags, uint32 duration);


uint32 sub_800E2204(uint32 actor_address);


uint32 sub_800E16D8(uint32 actor_address);

uint32 sub_800E1BA4(uint32 actor_address, uint32 spawn);

uint32 sub_800E1EDC(uint32 actor_address);

uint32 sub_800E22CC(uint32 actor_address, uint32 spawn);

uint32 sub_800E1930(uint32 matrix_address, uint32 vector_address, uint32 flags, uint32 duration);

uint32 sub_800CA224(void);

static uint32 sub_800D6308(uint32 actor_address, uint32 color);

uint32 sub_800D63A8(uint32 first_address, uint32 second_address, uint32 color);

static uint32 sub_800D71F8(uint32 actor_address);

uint32 sub_800CA5D0(uint32 *output);

uint32 sub_800CA62C(uint32 *output);

uint32 sub_800D9AB4(uint32 *output);

sint32 sub_800CA53C(sint32 divisor);

sint32 sub_800D97CC(sint32 divisor);

static uint32 sub_800D980C(uint32 *output);

uint32 sub_800D9864(uint32 *output);

uint32 sub_800D98BC(uint32 *output);

uint32 sub_800D9914(uint32 *output);

uint32 sub_800D996C(uint32 *output);

uint32 sub_800D9A5C(uint32 *output);

uint32 sub_800D99C4(uint32 *output);

uint32 sub_800C8CE4(uint32 actor_address);

uint32 sub_800C8BF8(uint32 actor_address);

uint32 sub_800C8DD0(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800C89CC(uint32 actor_address);

uint32 sub_800DF9BC(uint32 resource, uint32 model_context);

sint32 sub_800CC13C(void);

uint32 sub_800CC1BC(uint32 actor_address);

uint32 sub_800CC378(uint32 actor_address);

uint32 sub_800CC5F0(void);

uint32 sub_800C6930(uint32 actor_address);

uint32 sub_800C6874(uint32 actor_address);

uint32 sub_800C6A48(void);

uint32 sub_800C6ABC(uint32 actor_address, uint32 packet_address, sint32 digit, sint32 divisor);

static uint32 sub_800C6B80(uint32 actor_address);

uint32 sub_800C6E1C(uint32 actor_address);

uint32 sub_800C7AAC(void);

uint32 sub_800CF72C(uint32 actor_address);

uint32 sub_800CF7CC(uint32 actor_address);

uint32 sub_800CE9D8(uint32 actor_address);

uint32 sub_800CEB70(uint32 actor_address);

uint32 sub_800CF77C(uint32 actor_address);

uint32 sub_800CF560(uint32 actor_address);

uint32 sub_800CF444(uint32 actor_address);

uint32 sub_800CF15C(uint32 actor_address);

uint32 sub_800CF498(uint32 actor_address);

static uint32 sub_800CF31C(uint32 actor_address);

uint32 sub_800CEE6C(uint32 actor_address);

uint32 sub_800CF0F0(uint32 actor_address);

static uint32 sub_800CF02C(uint32 actor_address, uint32 voice_command);

uint32 sub_800DB554(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800DB744(uint32 argument, uint32 context);
uint32 sub_800DCAFC(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800DCDB8(uint32 argument, uint32 context);


static uint32 sub_800CA1B8(void);
static void sub_800D9498(uint32 value);
uint32 sub_800CA15C(uint32 vector_address, uint32 flags);
uint32 sub_800CA284(void);
uint32 sub_800CA57C(uint32 *output);
void sub_800C9FD4(uint32 value);

uint32 sub_800D9510(void);

void sub_800D0044(uint32 actor_address);
void sub_800D00BC(uint32 actor_address);
void sub_800DE07C(uint32 actor_address);
void sub_800DE15C(uint32 actor_address);
void sub_800DE84C(uint32 actor_address);

static uint32 sub_800C8FB0_s19a(uint32 argument, uint32 context);

uint32 sub_800D5994(void);

uint32 sub_800CEB00(uint32 actor_address);

uint32 sub_800D6EE8(uint32 actor_address);

uint32 sub_800CC820(uint32 unused_argument, uint32 output_address);
uint32 sub_800CC87C(uint32 unused_argument, uint32 output_address);
uint32 sub_800D0180(uint32 unused_argument, uint32 output_address);
uint32 sub_800D9678(uint32 unused_argument, uint32 output_address);

uint32 sub_800CC8D8(uint32 unused_argument, uint32 output_address);
uint32 sub_800D01DC(uint32 unused_argument, uint32 output_address);

static uint32 sub_800CBFF8(uint32 first_argument, uint32 second_argument);
static uint32 sub_800DA490_s19a(uint32 actor_address, uint32 first_argument, uint32 second_argument);
static uint32 sub_800DAC1C_s19a(uint32 actor_address, uint32 argument);
uint32 sub_800CB1D0(uint32 actor_address, uint32 record_address);
uint32 sub_800CBB28(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800D0314(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800D0748(uint32 first_argument, uint32 second_argument);
uint32 sub_800DA70C(uint32 first_argument, uint32 second_argument);
uint32 sub_800DADD4(uint32 argument);

static uint32 sub_800CDAB8_s19a(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue);
uint32 sub_800D5440(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue);

static uint32 sub_800D4898(uint32 actor_address, uint32 callback);
uint32 sub_800CD6B0(uint32 actor_address);
uint32 sub_800CE6B0(uint32 flags);
uint32 sub_800D484C(uint32 actor_address, uint32 selector);
uint32 sub_800D6F04(uint32 actor_address);

static uint32 sub_800D5B14(uint32 container_address, uint32 point_address, uint32 identifier);
uint32 sub_800D5BF8(uint32 container_address, uint32 point_address);

uint32 sub_800CB818(void);

static uint32 sub_800CC77C(uint32 actor_address);
static uint32 sub_800CDF00_s19a(uint32 actor_address, uint32 identifier);
uint32 sub_800CE314(uint32 actor_address);

uint32 sub_800D94B8(void);

uint32 sub_800D00DC(uint32 actor_address);
uint32 sub_800D686C(uint32 actor_address);
uint32 sub_800D6938(uint32 actor_address);
uint32 sub_800D9594(uint32 group, uint32 identifier);
uint32 sub_800DA248(void);

static uint32 sub_800D5D24_s19a(uint32 actor_address, uint32 first_argument, uint32 second_argument);

static uint32 sub_800D5798_s19a(uint32 pose_address, uint32 selector, sint32 identifier, sint32 index, uint32 resource_address);
static uint32 sub_800D5E7C_s19a(void);
uint32 sub_800D5DEC(uint32 actor_address);
uint32 sub_800D5F14(uint32 actor_address);


static uint32 sub_800D0E5C_s19a(sint32 first_angle, sint32 second_angle);

uint32 sub_800D5540(uint32 actor_address, uint32 pose_address, uint32 selector, uint32 identifier);

uint32 sub_800D53B0(uint32 actor_address);

uint32 sub_800D1050(uint32 actor_address);

static uint32 sub_800D3568_s19a(uint32 actor_address);
static uint32 sub_800D50B4(uint32 actor_address);
uint32 sub_800D48D0(uint32 actor_address);
uint32 sub_800D4D9C(uint32 actor_address);
uint32 sub_800D4DF4(uint32 actor_address);
uint32 sub_800D4ED8(uint32 actor_address);
uint32 sub_800D934C(uint32 actor_address);

uint32 sub_800D5CEC(uint32 container_address, uint32 point_address);

static uint32 sub_800D6654(uint32 actor_address, uint32 parent_address, sint32 joint_index);

uint32 sub_800D07CC(uint32 actor_address);

uint32 sub_800D66C8(uint32 reference_value, uint32 parent_address, sint32 joint_index, uint32 mode, uint32 unused_argument, uint32 source_address, uint32 configuration);

void sub_800CABF4(uint32 target_value, uint32 record_address);

static uint32 sub_800D8840_s19a(uint32 actor_address);
static uint32 sub_800D9174(uint32 actor_address);
uint32 sub_800D6BE0(uint32 actor_address);
uint32 sub_800D893C(uint32 actor_address);
uint32 sub_800D8B40(uint32 actor_address);
uint32 sub_800D8C34(uint32 actor_address);

static uint32 sub_800CA3E8_s19a(void);
uint32 sub_800CA694(uint32 selected_sound);
uint32 sub_800CA958(uint32 actor_address);
uint32 sub_800CAA40(uint32 record_address);

uint32 sub_800CA754(void);
uint32 sub_800CB790(uint32 actor_address);
uint32 sub_800DFA3C(uint32 object_address, uint32 record_address);

#endif
