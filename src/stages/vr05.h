#ifndef VR05_H
#define VR05_H

#include "../common.h"

uint32 sub_800D98F4(uint32 option);
uint32 sub_800D9918(uint32 option, uint32 default_value);
uint32 sub_800D9960(uint32 option);
uint32 sub_800D9984(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800D9A04(uint32 option, uint32 vector_address);
uint32 sub_800D472C(void);
uint32 sub_800D9A34(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800D9B24(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800D9DE4(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800DA938(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800DA6AC(uint32 actor_address);
uint32 sub_800DAA64(uint32 flags, uint32 duration);
uint32 sub_800DAB04(uint32 message_id);
uint32 sub_800D6854(uint32 unused_parameter, uint32 vector_address);

void sub_800E280C(uint32 actor_address);

uint32 sub_800D1BF8(uint32 value, uint32 incoming_result);

uint32 sub_800D66B8(uint32 actor_address, uint32 controller, uint32 output_address);

uint32 sub_800D67C0(uint32 argument, uint32 context);

uint32 sub_800D58AC(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D5A38(uint32 argument, uint32 context);

uint32 sub_800D8C54(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D8D70(uint32 argument, uint32 context);

uint32 sub_800D88E8(uint32 vertices_address, uint32 count, uint32 context);

uint32 sub_800DA4A4(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DA618(uint32 argument, uint32 context);

uint32 sub_800D5FEC(uint32 actor_address);

uint32 sub_800C7734(uint32 actor_address, uint32 incoming_result);

uint32 sub_800C6D84(uint32 actor_address);

uint32 sub_800C6FA4(uint32 actor_address);

uint32 sub_800E10E4(void);

uint64 sub_800E2BD8(uint32 actor_address);

uint32 sub_800E3264(uint32 owner_address, uint32 script_address);
uint32 sub_800E30F0(uint32 actor_address, uint32 script_address);

uint32 sub_800DBBC8(uint32 actor_address, uint32 texture_hash, uint32 packet_address, uint32 x, uint32 y);

uint32 sub_800DBCF0(uint32 actor_address);

uint32 sub_800DBDEC(uint32 actor_address);

uint32 sub_800DC0A0(uint32 actor_address);

uint32 sub_800DC270(uint32 actor_address);

uint32 sub_800DC3FC(uint32 actor_address);

uint32 sub_800DC5D0(uint32 actor_address, uint32 script_address);

uint32 sub_800DBEDC(uint32 actor_address, uint32 script_address);

uint32 sub_800DC01C(uint32 unused_argument, uint32 script_address);

uint32 sub_800DC808(uint32 unused_argument, uint32 script_address);

uint32 sub_800DE040(uint32 actor_address, uint32 script_address);

uint32 sub_800DE158(uint32 unused_argument, uint32 script_address);

uint32 sub_800E1590(uint32 current_address, uint32 target_address, uint32 packets_address, uint32 panel_address);

uint32 sub_800D7534(uint32 actor_address, uint32 position_address, uint32 parameter, uint32 mode);

uint32 sub_800D7874(uint32 position_address, uint32 parameter, uint32 mode);

uint32 sub_800D50A0(uint32 actor_address, uint32 color);

uint32 sub_800D5140(uint32 first_address, uint32 second_address, uint32 color);

uint32 sub_800D3E48(uint32 actor_address);

uint32 sub_800D3F18(uint32 actor_address);

uint32 sub_800D402C(uint32 packets_address, uint32 position_address, uint32 unused_texture_name_address, uint32 y_offset);

uint32 sub_800D1D80(uint32 vector_address, uint32 flags);

uint32 sub_800D1E48(void);

uint32 sub_800D1DDC(void);

uint32 sub_800D1BA0(uint32 value);

static uint32 sub_800D1EA8(void);

static uint32 sub_800D1C18(void);

uint32 sub_800D1C7C(void);

uint32 sub_800CC318(uint32 actor_address, uint32 mode);

uint32 sub_800CEE2C(uint32 actor_address);

uint32 sub_800CD1FC(uint32 packets_address, uint32 mode);

uint32 sub_800CEEC4(uint32 actor_address);

uint32 sub_800CF0B0(uint32 actor_address);

uint32 sub_800CF124(uint32 actor_address);

uint32 sub_800CE860(uint32 actor_address);

uint32 sub_800CEF38(uint32 actor_address);

uint32 sub_800CF268(uint32 actor_address);

uint32 sub_800CF594(uint32 actor_address);

uint32 sub_800CF2F8(uint32 actor_address);

static sint32 sub_800D4644(uint32 object_address, sint32 previous_index, uint32 position_address);

uint32 sub_800CF484(uint32 actor_address);

uint32 sub_800CF3AC(uint32 actor_address);

uint32 sub_800CF82C(uint32 actor_address);

uint32 sub_800CF8C8(uint32 actor_address);

uint32 sub_800CF998(uint32 actor_address);

uint32 sub_800CFABC(uint32 actor_address);

uint32 sub_800CFB34(uint32 actor_address);

uint32 sub_800CF63C(uint32 actor_address);

uint32 sub_800D21A0(uint32 *output);

static uint32 sub_800D21F4(uint32 *output);

uint32 sub_800D2250(uint32 *output);

sint32 sub_800D2160(sint32 divisor);

static uint32 sub_800CFB98(uint32 actor_address);

sint32 sub_800D602C(void);

uint32 sub_800D60AC(uint32 actor_address);

uint32 sub_800D6268(uint32 actor_address);

uint32 sub_800D64E0(void);

static uint32 sub_800CFA2C(uint32 actor_address);

uint32 sub_800D6EA8(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800D71D8(uint32 argument, uint32 context);


static sint32 sub_800CEA7C(uint32 actor_address);
static uint32 sub_800CF350(uint32 actor_address);

static uint32 sub_800E2C70(uint32 actor_address);
uint32 sub_800E16DC(uint32 record_address);
uint32 sub_800E2A00(uint32 actor_address);

void sub_800D1B88(uint32 index, uint32 value);

uint32 sub_800C77F8(uint32 unused_argument, uint32 output_address);
uint32 sub_800C7854(uint32 unused_argument, uint32 output_address);

static uint32 sub_800C78B0(uint32 unused_argument, uint32 output_address);

uint32 sub_800C7754(uint32 actor_address);

uint32 sub_800C7A58(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800C7F18(uint32 first_argument, uint32 second_argument);
uint32 sub_800CD82C(uint32 actor_address, uint32 record_address);
uint32 sub_800D2DF4(uint32 actor_address, uint32 record_address);
uint32 sub_800D374C(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800D3C1C(uint32 first_argument, uint32 second_argument);
uint32 sub_800D5E4C(uint32 actor_address, uint32 argument);
uint32 sub_800D5EE8(uint32 argument);
uint32 sub_800D8480(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800D8580(uint32 first_argument, uint32 second_argument);

uint32 sub_800D41D8(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue);

static uint32 sub_800CC7A0(uint32 actor_address, uint32 callback);
static uint32 sub_800CE790_vr05(uint32 actor_address);
static uint32 sub_800CFD54(uint32 actor_address);
static uint32 sub_800CFE58(uint32 actor_address);
uint32 sub_800CC754(uint32 actor_address, uint32 selector);
uint32 sub_800CE820(uint32 actor_address);
uint32 sub_800CFDE8(uint32 actor_address);
uint32 sub_800D6554(uint32 actor_address);

uint32 sub_800D48AC(uint32 container_address, uint32 point_address, uint32 identifier);
uint32 sub_800D4990(uint32 container_address, uint32 point_address);

uint32 sub_800CC860(uint32 actor_address);
uint32 sub_800CCD68(uint32 actor_address);
uint32 sub_800D343C(void);
uint32 sub_800D3684(void);

uint32 sub_800D5D0C(uint32 actor_address);
uint32 sub_800E0174(uint32 packet_address, uint32 frame);

uint32 sub_800DECCC(uint32 rectangle_address);

uint32 sub_800C6B28(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800C6B94(uint32 first_argument, uint32 second_argument);

uint32 sub_800D4ABC(uint32 actor_address, uint32 first_argument, uint32 second_argument);

uint32 sub_800D4530(uint32 pose_address, uint32 selector, sint32 identifier, sint32 index, uint32 resource_address);
uint32 sub_800D4B84(uint32 actor_address);
uint32 sub_800D4C14(void);
uint32 sub_800D4CAC(uint32 actor_address);


static uint32 sub_800C8718(sint32 first_angle, sint32 second_angle);

uint32 sub_800D42D8(uint32 actor_address, uint32 pose_address, uint32 selector, uint32 identifier);

uint32 sub_800D4148(uint32 actor_address);

uint32 sub_800CB214(uint32 actor_address);
uint32 sub_800CC7D8(uint32 actor_address);
uint32 sub_800CCD10(uint32 actor_address);
uint32 sub_800CCE68(uint32 actor_address);
uint32 sub_800CD088(uint32 actor_address);
uint32 sub_800D1A88(uint32 actor_address);

uint32 sub_800D4A84(uint32 container_address, uint32 point_address);

uint32 sub_800D53EC(uint32 actor_address, uint32 parent_address, sint32 joint_index);

uint32 sub_800C7F9C(uint32 actor_address);

uint32 sub_800D5460(uint32 reference_value, uint32 parent_address, sint32 joint_index, uint32 mode, uint32 unused_argument, uint32 source_address, uint32 configuration);

uint32 sub_800D2818(uint32 target_value, uint32 record_address);

static uint32 sub_800D0E70_vr05(uint32 actor_address);
static uint32 sub_800D0F88_vr05(uint32 actor_address);
static uint32 sub_800D12AC_vr05(uint32 actor_address);
uint32 sub_800CE438(uint32 actor_address);
uint32 sub_800D1188(uint32 actor_address);
uint32 sub_800D1860(uint32 actor_address);

static uint32 sub_800D22B8_vr05(uint32 selected_sound);
static uint32 sub_800D2664(uint32 record_address);
uint32 sub_800D200C(void);
uint32 sub_800D257C(uint32 actor_address);

static uint32 sub_800D2378(void);
uint32 sub_800CC5A8(uint32 actor_address);
uint32 sub_800D33B4(uint32 actor_address);

static uint32 sub_800CE63C_vr05(uint32 actor_address);
uint32 sub_800C8084(void);
uint32 sub_800C8258(uint32 actor_address);
uint32 sub_800C8314(uint32 actor_address);
uint32 sub_800CE1C0(uint32 actor_address);
uint32 sub_800D45F8(uint32 index, uint32 output_address);

static uint32 sub_800CDAC0_vr05(void);
uint32 sub_800CDD94(uint32 actor_address);
uint32 sub_800CED98(uint32 actor_address);
uint32 sub_800CFC1C(uint32 actor_address);
uint32 sub_800CFCB8(uint32 actor_address);
uint32 sub_800D0130(uint32 actor_address);

static uint32 sub_800D473C_vr05(uint32 container_address, uint32 point_address, sint32 first_value, sint32 second_value, sint32 third_value);
uint32 sub_800CCC68(uint32 actor_address);
uint32 sub_800CD0F8(uint32 actor_address);

static uint32 sub_800CCAA4_vr05(uint32 actor_address);
static uint32 sub_800CE514_vr05(uint32 actor_address);
static uint32 sub_800D0204(uint32 actor_address);
static uint32 sub_800D1430(uint32 actor_address);
uint32 sub_800CC8E4(void);

static void sub_800E3380(uint32 packet_address);
void sub_800D8E04(uint32 packet_address, sint32 packet_count);

uint32 sub_800C9A68(uint32 actor_address, sint32 state);
uint32 sub_800CA638(uint32 actor_address, sint32 state);

static uint32 sub_800D961C(uint32 actor_address, uint32 owner_value, uint32 source_value, uint32 side_length, uint32 mode);

uint32 sub_800D96E8(uint32 owner_value, uint32 source_value, uint32 side_length, uint32 mode);

static uint32 sub_800CA2C0(uint32 actor_address, sint32 state);

static uint32 sub_800C790C(uint32 actor_address);

static uint32 sub_800CE678(uint32 actor_address);
uint32 sub_800CDFEC(uint32 actor_address);
uint32 sub_800CE2F8(uint32 actor_address);

static uint32 sub_800C9168_vr05(uint32 actor_address, sint32 state);
static uint32 sub_800CE258(uint32 actor_address);

static uint32 sub_800D00A4_vr05(uint32 actor_address);
uint32 sub_800CB468(uint32 actor_address, sint32 state);
uint32 sub_800D1614(uint32 actor_address);

uint32 sub_800C876C(uint32 actor_address);
uint32 sub_800C94CC(uint32 actor_address, sint32 state);

uint32 sub_800C79E8(uint32 actor_address);
uint32 sub_800C9088(uint32 actor_address, sint32 state);
uint32 sub_800CE39C(uint32 actor_address);

uint32 sub_800C965C(uint32 actor_address, sint32 state);
uint32 sub_800CDB48(uint32 actor_address);

uint32 sub_800C7054(uint32 actor_address);


#endif
