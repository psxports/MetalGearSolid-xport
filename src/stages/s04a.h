#ifndef S04A_H
#define S04A_H

#include "../common.h"

uint32 sub_800DA490(uint32 option);
uint32 sub_800DA4B4(uint32 option, uint32 default_value);
uint32 sub_800DA4FC(uint32 option);
uint32 sub_800DA520(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800DA5A0(uint32 option, uint32 vector_address);
uint32 sub_800D5E08(void);
uint32 sub_800DA5D0(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800DA6C0(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
sint32 sub_800DBC58(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800DB9CC(uint32 actor_address);
uint32 sub_800DBD84(uint32 flags, uint32 duration);
uint32 sub_800DBE24(uint32 message_id);
uint32 sub_800C812C(uint32 unused_parameter, uint32 vector_address);

uint32 sub_800D32D4(uint32 value, uint32 incoming_result);

uint32 sub_800D7F60(uint32 actor_address, uint32 controller, uint32 output_address);

uint32 sub_800D8068(uint32 argument, uint32 context);

uint32 sub_800DBF50(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DC060(uint32 argument, uint32 context);

uint32 sub_800D6F88(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D7114(uint32 argument, uint32 context);

uint32 sub_800DC994(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DCA64(uint32 argument, uint32 context);

uint32 sub_800DC7E4(uint32 actor_address);

uint32 sub_800DC8E0(uint32 actor_address);

uint32 sub_800DC868(uint32 actor_address);

uint32 sub_800DAD08(uint32 resource, uint32 model_context, uint32 flags);

uint32 sub_800DADA4(uint32 resource, uint32 model_context);

uint32 sub_800D7894(uint32 actor_address);

uint32 sub_800C8CB4(uint32 actor_address, uint32 incoming_result);

uint32 sub_800C8304(uint32 actor_address);

uint32 sub_800C8524(uint32 actor_address);

uint32 sub_800DA284(uint32 argument, uint32 context);
uint32 sub_800DA05C(uint32 actor_address, uint32 unused_argument, uint32 context);

uint32 sub_800D677C(uint32 actor_address, uint32 color);

uint32 sub_800D681C(uint32 first_address, uint32 second_address, uint32 color);

uint32 sub_800D5524(uint32 actor_address);

uint32 sub_800D55F4(uint32 actor_address);

uint32 sub_800D5708(uint32 packets_address, uint32 position_address, uint32 unused_texture_name_address, uint32 y_offset);

uint32 sub_800D345C(uint32 vector_address, uint32 flags);

uint32 sub_800D34B8(void);

uint32 sub_800D3584(void);

uint32 sub_800D327C(uint32 value);

uint32 sub_800D32F4(void);

static uint32 sub_800D3524(void);

uint32 sub_800D3358(void);

uint32 sub_800CD898(uint32 actor_address, uint32 mode);

uint32 sub_800D0508(uint32 actor_address);

uint32 sub_800CE8D8(uint32 packets_address, uint32 mode);

uint32 sub_800D05A0(uint32 actor_address);

uint32 sub_800D078C(uint32 actor_address);

uint32 sub_800D0800(uint32 actor_address);

uint32 sub_800CFF3C(uint32 actor_address);

uint32 sub_800D0614(uint32 actor_address);

uint32 sub_800D0944(uint32 actor_address);

uint32 sub_800D0C70(uint32 actor_address);

uint32 sub_800D09D4(uint32 actor_address);

uint32 sub_800D0B60(uint32 actor_address);

uint32 sub_800D0A2C(uint32 actor_address);

static uint32 sub_800D0A88(uint32 actor_address);

uint32 sub_800D0FA4(uint32 actor_address);

uint32 sub_800D1074(uint32 actor_address);

uint32 sub_800D1108(uint32 actor_address);

uint32 sub_800D1198(uint32 actor_address);

uint32 sub_800D0D18(uint32 actor_address);

uint32 sub_800D387C(uint32 *output);

uint32 sub_800D38D0(uint32 *output);

uint32 sub_800D392C(uint32 *output);

sint32 sub_800D383C(sint32 divisor);

uint32 sub_800D1274(uint32 actor_address);

uint32 sub_800DADC4(uint32 resource, uint32 model_context);

static uint32 sub_800D71A8(uint32 actor_address);

uint32 sub_800D72DC(uint32 actor_address);

uint32 sub_800D73A0(uint32 actor_address);

static uint32 sub_800D73F8(uint32 actor_address);

uint32 sub_800D7440(uint32 actor_address, XportMemoryRef position_ref, XportMemoryRef rotation_ref, sint32 mode, uint32 context);

sint32 sub_800D78D4(void);

uint32 sub_800D7954(uint32 actor_address);

uint32 sub_800D7B10(uint32 actor_address);

uint32 sub_800D7D88(void);

static uint32 sub_800D0F08(uint32 actor_address);
static uint32 sub_800D1210(uint32 actor_address);

void sub_800D3264(uint32 index, uint32 value);

uint32 sub_800C8D78(uint32 unused_argument, uint32 output_address);
uint32 sub_800C8DD4(uint32 unused_argument, uint32 output_address);

uint32 sub_800C8E30(uint32 unused_argument, uint32 output_address);

uint32 sub_800C8CD4(uint32 actor_address);

uint32 sub_800C8184(uint32 actor_address, uint32 argument, uint32 vector_count);
uint32 sub_800C8268(uint32 unused_argument, uint32 argument);

static uint32 sub_800C8FD8_s04a(uint32 actor_address, uint32 first_argument, uint32 second_argument);
static uint32 sub_800CEF08(uint32 actor_address, uint32 record_address);
uint32 sub_800C9498(uint32 first_argument, uint32 second_argument);
uint32 sub_800D44D0(uint32 actor_address, uint32 record_address);
uint32 sub_800D4E28(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800D52F8(uint32 first_argument, uint32 second_argument);

uint32 sub_800D58B4(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue);

uint32 sub_800CDCD4(uint32 actor_address, uint32 selector);
uint32 sub_800CDD20(uint32 actor_address, uint32 callback);
uint32 sub_800CFE6C(uint32 actor_address);
uint32 sub_800CFEFC(uint32 actor_address);
uint32 sub_800D1430(uint32 actor_address);
uint32 sub_800D14C4(uint32 actor_address);
uint32 sub_800D1534(uint32 actor_address);
uint32 sub_800D7DFC(uint32 actor_address);

static uint32 sub_800D5F88(uint32 container_address, uint32 point_address, uint32 identifier);
uint32 sub_800D606C(uint32 container_address, uint32 point_address);

uint32 sub_800CDDE0(uint32 actor_address);
uint32 sub_800CE2E8(uint32 actor_address);
uint32 sub_800D4B18(void);
uint32 sub_800D4D60(void);

uint32 sub_800C615C(uint32 actor_address);

uint32 sub_800C6390(void);

static uint32 sub_800CCB7C(uint32 actor_address, uint32 frame);
uint32 sub_800CCACC(uint32 actor_address, uint32 frame);
uint32 sub_800CCCF8(uint32 actor_address, uint32 frame);
uint32 sub_800CCE94(uint32 actor_address, uint32 frame);

uint32 sub_800DBED0(uint32 actor_address);

static uint32 sub_800C7CE4_s04a(uint32 actor_address, uint32 second_argument, uint32 first_argument, uint32 columns, uint32 rows);
uint32 sub_800C7F24(uint32 first_argument, uint32 second_argument);

uint32 sub_800C7840(uint32 actor_address, uint32 identifier);

uint32 sub_800C78C4(uint32 actor_address, uint32 identifier);

uint32 sub_800C7900(uint32 actor_address);
uint32 sub_800C79D0(uint32 actor_address);
uint32 sub_800C7B64(uint32 actor_address);

uint32 sub_800D6198(uint32 actor_address, uint32 first_argument, uint32 second_argument);

static uint32 sub_800C75E8_s04a(uint32 actor_address, uint32 identifier);

static uint32 sub_800D5C0C_s04a(uint32 pose_address, uint32 selector, sint32 identifier, sint32 index, uint32 resource_address);
uint32 sub_800D6260(uint32 actor_address);
uint32 sub_800D62F0(void);
uint32 sub_800D6388(uint32 actor_address);


uint32 sub_800C9C98(sint32 first_angle, sint32 second_angle);

uint32 sub_800D59B4(uint32 actor_address, uint32 pose_address, uint32 selector, uint32 identifier);

static uint32 sub_800D5824(uint32 actor_address);

uint32 sub_800C9E8C(uint32 actor_address);

static uint32 sub_800CE290_s04a(uint32 actor_address);
static uint32 sub_800D3164_s04a(uint32 actor_address);
uint32 sub_800CC794(uint32 actor_address);
uint32 sub_800CDD58(uint32 actor_address);
uint32 sub_800CE3E8(uint32 actor_address);
uint32 sub_800CE608(uint32 actor_address);

static uint32 sub_800D6160(uint32 container_address, uint32 point_address);

uint32 sub_800D6AC8(uint32 actor_address, uint32 parent_address, sint32 joint_index);

static uint32 sub_800C951C(uint32 actor_address);

uint32 sub_800D6B3C(uint32 reference_value, uint32 parent_address, sint32 joint_index, uint32 mode, uint32 unused_argument, uint32 source_address, uint32 configuration);

uint32 sub_800D3EF4(uint32 target_value, uint32 record_address);

static uint32 sub_800D2664_s04a(uint32 actor_address);
uint32 sub_800CFB14(uint32 actor_address);
uint32 sub_800D254C(uint32 actor_address);
uint32 sub_800D2864(uint32 actor_address);
uint32 sub_800D2988(uint32 actor_address);
uint32 sub_800D2F3C(uint32 actor_address);

static uint32 sub_800D3D40(uint32 record_address);
uint32 sub_800D36E8(void);
uint32 sub_800D3994(uint32 selected_sound);
uint32 sub_800D3C58(uint32 actor_address);

static uint32 sub_800D3A54(void);
uint32 sub_800CDB28(uint32 actor_address);
uint32 sub_800D4A90(uint32 actor_address);
uint32 sub_800DAE44(uint32 object_address, uint32 record_address);

uint32 sub_800C9604(void);
uint32 sub_800C97D8(uint32 actor_address);
uint32 sub_800C9894(uint32 actor_address);
uint32 sub_800CF89C(uint32 actor_address);
uint32 sub_800CFD18(uint32 actor_address);
uint32 sub_800D5CD4(uint32 index, uint32 output_address);

static uint32 sub_800CF19C_s04a(void);
static uint32 sub_800D1394(uint32 actor_address);
static uint32 sub_800D180C(uint32 actor_address);
uint32 sub_800CF470(uint32 actor_address);
uint32 sub_800D0474(uint32 actor_address);
uint32 sub_800D12F8(uint32 actor_address);

static uint32 sub_800CE1E8(uint32 actor_address);
uint32 sub_800CE678(uint32 actor_address);
uint32 sub_800D5E18(uint32 container_address, uint32 point_address, sint32 first_value, sint32 second_value, sint32 third_value);

static uint32 sub_800CE024_s04a(uint32 actor_address);
static uint32 sub_800D2B0C(uint32 actor_address);
uint32 sub_800CDE64(void);
uint32 sub_800CFBF0(uint32 actor_address);
uint32 sub_800D18E0(uint32 actor_address);

void sub_800DAF20(uint32 packet_address, sint32 packet_count);
void sub_800DCAF8(uint32 packet_address);

uint32 sub_800CAFE8(uint32 actor_address, sint32 state);
uint32 sub_800CBBB8(uint32 actor_address, sint32 state);

uint32 sub_800DB738(uint32 actor_address, uint32 owner_value, uint32 source_value, uint32 side_length, uint32 mode);

uint32 sub_800DB804(uint32 owner_value, uint32 source_value, uint32 side_length, uint32 mode);

uint32 sub_800CB840(uint32 actor_address, sint32 state);

uint32 sub_800C8E8C(uint32 actor_address);

static uint32 sub_800CF9D4(uint32 actor_address);
static uint32 sub_800CFD54(uint32 actor_address);
uint32 sub_800CF6C8(uint32 actor_address);

uint32 sub_800CA6E8(uint32 actor_address, sint32 state);
uint32 sub_800CF934(uint32 actor_address);

static uint32 sub_800CC9E8(uint32 actor_address, sint32 state);
uint32 sub_800D1780(uint32 actor_address);
uint32 sub_800D2CF0(uint32 actor_address);

static uint32 sub_800C9CEC_s04a(uint32 actor_address);
uint32 sub_800CAA4C(uint32 actor_address, sint32 state);

static uint32 sub_800CFA78(uint32 actor_address);
uint32 sub_800C8F68(uint32 actor_address);
uint32 sub_800CA608(uint32 actor_address, sint32 state);

uint32 sub_800CABDC(uint32 actor_address, sint32 state);
uint32 sub_800CF224(uint32 actor_address);

static uint32 sub_800D0158_s04a(uint32 actor_address);
uint32 sub_800C85D4(uint32 actor_address);


#endif
