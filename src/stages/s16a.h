#ifndef S16A_H
#define S16A_H

#include "../common.h"
#include "../batch.h"

uint32 sub_800D0DC8(uint32 option);
uint32 sub_800D0DEC(uint32 option, uint32 default_value);
uint32 sub_800D0E34(uint32 option);
uint32 sub_800D0E58(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800D0ED8(uint32 option, uint32 vector_address);
uint32 sub_800D0F08(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800D0FB8(void);
uint32 sub_800D0FF8(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800D12B8(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800D2EDC(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800D2C50(uint32 actor_address);
uint32 sub_800D3008(uint32 flags, uint32 duration);
uint32 sub_800D30A8(uint32 message_id);
sint32 sub_800D3524(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800D37F0(uint32 time_value, uint32 enable_value);
uint32 sub_800D389C(uint32 message_id);
uint32 sub_800D3154(uint32 actor_address);
uint32 sub_800C81E4(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800CB1F4(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800CE1A4(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800CF038(uint32 unused_parameter, uint32 vector_address);
sint32 sub_800CE1FC(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800CE6A0(uint32 argument, uint32 context);
uint32 sub_800CE16C(uint32 actor_address, uint32 incoming_result);
uint32 sub_800CDCA0(uint32 actor_address);

uint32 sub_800D3ED8(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D3FE8(uint32 argument, uint32 context);

uint32 sub_800CFC50(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CFD6C(uint32 argument, uint32 context);

uint32 sub_800CF8E4(uint32 vertices_address, uint32 count, uint32 context);

uint32 sub_800C7A7C(uint32 actor_address);

uint32 sub_800CF090(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CF188(uint32 argument, uint32 context);

uint32 sub_800C9F14(uint32 actor_address);

uint32 sub_800CA000(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800C9A34(uint32 actor_address);

uint32 sub_800CA234(uint32 argument, uint32 context);

uint32 sub_800C7390(uint32 actor_address);

uint32 sub_800C74C4(uint32 actor_address);

uint32 sub_800C7588(uint32 actor_address);

uint32 sub_800C75E0(uint32 actor_address);

uint32 sub_800C7628(uint32 actor_address, XportMemoryRef position_ref, XportMemoryRef rotation_ref, sint32 mode, uint32 context);

sint32 sub_800C7ABC(void);

uint32 sub_800C7B3C(uint32 actor_address);

uint32 sub_800C7CF8(uint32 actor_address);

uint32 sub_800C7F70(void);

uint32 sub_800D451C(void);

uint32 sub_800D461C(void);

uint32 sub_800D464C(void);

uint32 sub_800D40E4(void);

static uint32 sub_800D42C4(uint32 actor_address, uint32 red, uint32 green, uint32 blue);

uint32 sub_800D43CC(uint32 red, uint32 green, uint32 blue);

uint32 sub_800D447C(void);

static uint32 sub_800CF6A8_s16a(uint32 actor_address, uint32 argument);
static uint32 sub_800CF860(uint32 argument);
static uint32 sub_800D1B7C_s16a(uint32 actor_address, uint32 first_argument, uint32 second_argument);
static uint32 sub_800D1C7C(uint32 first_argument, uint32 second_argument);
static uint32 sub_800D2148_s16a(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800CFF88(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800D0088(uint32 first_argument, uint32 second_argument);
uint32 sub_800D07F0(uint32 actor_address, uint32 unused_first, uint32 unused_second);
uint32 sub_800D08B8(uint32 first_argument, uint32 second_argument);
uint32 sub_800D2298(uint32 first_argument, uint32 second_argument);
uint32 sub_800D3CE8(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800D3DB8(uint32 first_argument, uint32 second_argument);

uint32 sub_800C6690(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue);

uint32 sub_800C6D64(uint32 container_address, uint32 point_address, uint32 identifier);
uint32 sub_800C6E48(uint32 container_address, uint32 point_address);

uint32 sub_800C80F4(uint32 actor_address);

uint32 sub_800D3E58(uint32 actor_address);

static uint32 sub_800C6290_s16a(uint32 actor_address, uint32 second_argument, uint32 first_argument, uint32 columns, uint32 rows);
uint32 sub_800C64D0(uint32 first_argument, uint32 second_argument);

uint32 sub_800C5DEC(uint32 actor_address, uint32 identifier);

uint32 sub_800C5E70(uint32 actor_address, uint32 identifier);

static uint32 sub_800C5EAC_s16a(uint32 actor_address);
uint32 sub_800C5F7C(uint32 actor_address);
uint32 sub_800C6110(uint32 actor_address);

uint32 sub_800C6F74(uint32 actor_address, uint32 first_argument, uint32 second_argument);

uint32 sub_800C5B94(uint32 actor_address, uint32 identifier);

uint32 sub_800C69E8(uint32 pose_address, uint32 selector, sint32 identifier, sint32 index, uint32 resource_address);
uint32 sub_800C703C(uint32 actor_address);
uint32 sub_800C70CC(void);
uint32 sub_800C7164(uint32 actor_address);


static uint32 sub_800C6790_s16a(uint32 actor_address, uint32 pose_address, uint32 selector, uint32 identifier);

uint32 sub_800C6600(uint32 actor_address);

uint32 sub_800D03F0(uint32 actor_address, uint32 packet_address);
uint32 sub_800D0A64(uint32 actor_address);

uint32 sub_800D0958(uint32 source_address, uint32 value, uint32 mode);


uint32 sub_800CE458(uint32 actor_address, uint32 first_word, uint32 second_word, uint32 third_word, uint32 fourth_word, uint32 fifth_word, uint32 sixth_word);
uint32 sub_800CE734(uint32 first_word, uint32 second_word, uint32 third_word, uint32 fourth_word, uint32 fifth_word, uint32 sixth_word);

#endif
