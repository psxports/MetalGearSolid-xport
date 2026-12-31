#ifndef S15C_H
#define S15C_H

#include "../common.h"

uint32 sub_800E2584(uint32 option);
uint32 sub_800E25A8(uint32 option, uint32 default_value);
uint32 sub_800E25F0(uint32 option);
uint32 sub_800E2614(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800E2694(uint32 option, uint32 vector_address);
uint32 sub_800E26C4(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800E2774(void);
uint32 sub_800E27B4(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800E2A74(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800E3D4C(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800E3AC0(uint32 actor_address);
uint32 sub_800E3E78(uint32 flags, uint32 duration);
uint32 sub_800E3F18(uint32 message_id);
sint32 sub_800E46C0(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800E498C(uint32 time_value, uint32 enable_value);
uint32 sub_800E4A38(uint32 message_id);
uint32 sub_800E42F0(uint32 actor_address);
uint32 sub_800D67D0(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800E05E4(uint32 unused_parameter, uint32 vector_address);

uint32 sub_800D6634(uint32 actor_address, uint32 controller, uint32 output_address);

uint32 sub_800D673C(uint32 argument, uint32 context);

uint32 sub_800E4B64(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E4C74(uint32 argument, uint32 context);

uint32 sub_800D565C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D57E8(uint32 argument, uint32 context);

uint32 sub_800E415C(uint32 actor_address);

uint32 sub_800E425C(uint32 unused_argument, uint32 unused_context);

uint32 sub_800E4FBC(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E508C(uint32 argument, uint32 context);

uint32 sub_800E4E0C(uint32 actor_address);

uint32 sub_800E4F08(uint32 actor_address);

uint32 sub_800E4E90(uint32 actor_address);

uint32 sub_800E2DFC(uint32 resource, uint32 model_context, uint32 flags);

uint32 sub_800E2E98(uint32 resource, uint32 model_context);

uint32 sub_800D5F68(uint32 actor_address);

uint32 sub_800C74E4(uint32 actor_address, uint32 incoming_result);

uint32 sub_800E54E0(uint32 argument, uint32 context);

uint32 sub_800E53E8(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D4E50(uint32 actor_address, uint32 color);

uint32 sub_800D4EF0(uint32 first_address, uint32 second_address, uint32 color);

uint32 sub_800D3BF8(uint32 actor_address);

uint32 sub_800D3CC8(uint32 actor_address);

uint32 sub_800D3DDC(uint32 packets_address, uint32 position_address, uint32 unused_texture_name_address, uint32 y_offset);

uint32 sub_800D1C58(void);

uint32 sub_800D1950(uint32 value);

static uint32 sub_800D1BF8(void);

uint32 sub_800D1A2C(void);

uint32 sub_800CC0C8(uint32 actor_address, uint32 mode);

uint32 sub_800CCFAC(uint32 packets_address, uint32 mode);

uint32 sub_800D1B30(uint32 vector_address, uint32 flags);

uint32 sub_800CEE60(uint32 actor_address);

uint32 sub_800CEED4(uint32 actor_address);

uint32 sub_800CE610(uint32 actor_address);

uint32 sub_800CECE8(uint32 actor_address);

uint32 sub_800CF018(uint32 actor_address);

uint32 sub_800CF344(uint32 actor_address);

uint32 sub_800CF0A8(uint32 actor_address);

static uint32 sub_800CF100(uint32 actor_address);

uint32 sub_800CF5DC(uint32 actor_address);

uint32 sub_800CF678(uint32 actor_address);

uint32 sub_800CF748(uint32 actor_address);

uint32 sub_800CF7DC(uint32 actor_address);

uint32 sub_800CF86C(uint32 actor_address);

uint32 sub_800CF8E4(uint32 actor_address);

uint32 sub_800CF3EC(uint32 actor_address);

uint32 sub_800D1FA4(uint32 *output);

uint32 sub_800D2000(uint32 *output);

static sint32 sub_800D1F10(sint32 divisor);

uint32 sub_800CF948(uint32 actor_address);

uint32 sub_800D6CB8(uint32 object_address, uint32 resource, uint32 flags);

uint32 sub_800E2EB8(uint32 resource, uint32 model_context);

uint32 sub_800D587C(uint32 actor_address);

uint32 sub_800D59B0(uint32 actor_address);

uint32 sub_800D5A74(uint32 actor_address);

uint32 sub_800D5ACC(uint32 actor_address);

uint32 sub_800D5B14(uint32 actor_address, XportMemoryRef position_ref, XportMemoryRef rotation_ref, sint32 mode, uint32 context);

sint32 sub_800D5FA8(void);

static uint32 sub_800D6028(uint32 actor_address);

uint32 sub_800D61E4(uint32 actor_address);

uint32 sub_800D645C(void);

static uint32 sub_800CF15C(uint32 actor_address);
uint32 sub_800CEBDC(uint32 actor_address);
uint32 sub_800CEC74(uint32 actor_address);
uint32 sub_800CF234(uint32 actor_address);

sint32 sub_800D68B8(uint32 actor_address, uint32 context);
sint32 sub_800DB80C(uint32 actor_address, uint32 context);
uint32 sub_800D6C34(uint32 unused_argument, uint32 script_address);
uint32 sub_800DBA04(uint32 unused_argument, uint32 script_address);

static uint32 sub_800D1B30(uint32 vector_address, uint32 flags);
uint32 sub_800D19C8(void);
uint32 sub_800D1B8C(void);
uint32 sub_800D1F50(uint32 *output);
void sub_800D19A8(uint32 value);

uint32 sub_800C6B34(uint32 actor_address);
uint32 sub_800C6D54(uint32 actor_address);
void sub_800DC890(uint32 actor_address);
void sub_800E0300(uint32 actor_address);

static uint32 sub_800D44DC_s15c(void);

void sub_800D1938(uint32 index, uint32 value);

uint32 sub_800C75A8(uint32 unused_argument, uint32 output_address);
uint32 sub_800C7604(uint32 unused_argument, uint32 output_address);

uint32 sub_800C7660(uint32 unused_argument, uint32 output_address);

uint32 sub_800C7504(uint32 actor_address);

static uint32 sub_800D34FC_s15c(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800C7808(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800C7CC8(uint32 first_argument, uint32 second_argument);
uint32 sub_800CD5DC(uint32 actor_address, uint32 record_address);
uint32 sub_800D2BA4(uint32 actor_address, uint32 record_address);
uint32 sub_800D39CC(uint32 first_argument, uint32 second_argument);
uint32 sub_800E1FAC(uint32 actor_address, uint32 unused_first, uint32 unused_second);
uint32 sub_800E2074(uint32 first_argument, uint32 second_argument);

uint32 sub_800D3F88(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue);

static uint32 sub_800CFB98(uint32 actor_address);
static uint32 sub_800D64D0_s15c(uint32 actor_address);
uint32 sub_800CC504(uint32 actor_address, uint32 selector);
uint32 sub_800CC550(uint32 actor_address, uint32 callback);
uint32 sub_800CE540(uint32 actor_address);
uint32 sub_800CE5D0(uint32 actor_address);
uint32 sub_800CFB04(uint32 actor_address);
uint32 sub_800CFC08(uint32 actor_address);

static uint32 sub_800D4740(uint32 container_address, uint32 point_address);
uint32 sub_800D465C(uint32 container_address, uint32 point_address, uint32 identifier);

static uint32 sub_800CC610(uint32 actor_address);
uint32 sub_800CCB18(uint32 actor_address);
uint32 sub_800D31EC(void);
uint32 sub_800D3434(void);

static uint32 sub_800E4AE4(uint32 actor_address);
uint32 sub_800E5368(uint32 actor_address);

static uint32 sub_800C647C_s15c(uint32 actor_address, uint32 second_argument, uint32 first_argument, uint32 columns, uint32 rows);
uint32 sub_800C66BC(uint32 first_argument, uint32 second_argument);

static uint32 sub_800C6944(uint32 first_argument, uint32 second_argument);
uint32 sub_800C68D8(uint32 actor_address, uint32 first_argument, uint32 second_argument);

uint32 sub_800C5FD8(uint32 actor_address, uint32 identifier);

static uint32 sub_800C605C(uint32 actor_address, uint32 identifier);

static uint32 sub_800C6098(uint32 actor_address);
uint32 sub_800C6168(uint32 actor_address);
uint32 sub_800C62FC(uint32 actor_address);

uint32 sub_800D486C(uint32 actor_address, uint32 first_argument, uint32 second_argument);

uint32 sub_800C5D80(uint32 actor_address, uint32 identifier);

uint32 sub_800D42E0(uint32 pose_address, uint32 selector, sint32 identifier, sint32 index, uint32 resource_address);
uint32 sub_800D4934(uint32 actor_address);
uint32 sub_800D49C4(void);
uint32 sub_800D4A5C(uint32 actor_address);


uint32 sub_800C84C8(sint32 first_angle, sint32 second_angle);

uint32 sub_800D4088(uint32 actor_address, uint32 pose_address, uint32 selector, uint32 identifier);

static uint32 sub_800D3EF8(uint32 actor_address);

static uint32 sub_800CCE38(uint32 actor_address);
uint32 sub_800CAFC4(uint32 actor_address);
uint32 sub_800CC588(uint32 actor_address);
uint32 sub_800CCAC0(uint32 actor_address);
uint32 sub_800CCC18(uint32 actor_address);
uint32 sub_800D1838(uint32 actor_address);

uint32 sub_800D4834(uint32 container_address, uint32 point_address);

uint32 sub_800D519C(uint32 actor_address, uint32 parent_address, sint32 joint_index);

uint32 sub_800C7D4C(uint32 actor_address);

uint32 sub_800D5210(uint32 reference_value, uint32 parent_address, sint32 joint_index, uint32 mode, uint32 unused_argument, uint32 source_address, uint32 configuration);

void sub_800D25C8(uint32 target_value, uint32 record_address);

uint32 sub_800CE1E8(uint32 actor_address);
uint32 sub_800D0C20(uint32 actor_address);
uint32 sub_800D0D38(uint32 actor_address);
uint32 sub_800D0F38(uint32 actor_address);
uint32 sub_800D105C(uint32 actor_address);
uint32 sub_800D1610(uint32 actor_address);
uint32 sub_800E1BAC(uint32 actor_address, uint32 packet_address);
uint32 sub_800E2220(uint32 actor_address);

uint32 sub_800E2114(uint32 source_address, uint32 value, uint32 mode);


uint32 sub_800D1DBC(void);
uint32 sub_800D2068(uint32 selected_sound);
uint32 sub_800D232C(uint32 actor_address);
uint32 sub_800D2414(uint32 record_address);

static uint32 sub_800CC358(uint32 actor_address);
static uint32 sub_800D3164(uint32 actor_address);
uint32 sub_800D2128(void);
uint32 sub_800E2F38(uint32 object_address, uint32 record_address);

static uint32 sub_800CDF70_s15c(uint32 actor_address);
uint32 sub_800C7E34(void);
uint32 sub_800C8008(uint32 actor_address);
uint32 sub_800C80C4(uint32 actor_address);
uint32 sub_800CE3EC(uint32 actor_address);
uint32 sub_800D43A8(uint32 index, uint32 output_address);

static uint32 sub_800CDB44_s15c(uint32 actor_address);
static uint32 sub_800CF9CC(uint32 actor_address);
static uint32 sub_800CFA68(uint32 actor_address);
static uint32 sub_800CFEE0_s15c(uint32 actor_address);
uint32 sub_800CD870(void);
uint32 sub_800CEB48(uint32 actor_address);

uint32 sub_800CCA18(uint32 actor_address);
uint32 sub_800CCEA8(uint32 actor_address);
uint32 sub_800D44EC(uint32 container_address, uint32 point_address, sint32 first_value, sint32 second_value, sint32 third_value);

uint32 sub_800CC694(void);
uint32 sub_800CC854(uint32 actor_address);
uint32 sub_800CE2C4(uint32 actor_address);
uint32 sub_800CFFB4(uint32 actor_address);
uint32 sub_800D11E0(uint32 actor_address);

static void sub_800E3014(uint32 packet_address, sint32 packet_count);
void sub_800E5574(uint32 packet_address);

static uint32 sub_800C9818_s15c(uint32 actor_address, sint32 state);
static uint32 sub_800CA3E8(uint32 actor_address, sint32 state);

uint32 sub_800E382C(uint32 actor_address, uint32 owner_value, uint32 source_value, uint32 side_length, uint32 mode);

uint32 sub_800E38F8(uint32 owner_value, uint32 source_value, uint32 side_length, uint32 mode);

static uint32 sub_800CA070(uint32 actor_address, sint32 state);

uint32 sub_800C76BC(uint32 actor_address);

static uint32 sub_800CE428_s15c(uint32 actor_address);
uint32 sub_800CDD9C(uint32 actor_address);
uint32 sub_800CE0A8(uint32 actor_address);

uint32 sub_800C8F18(uint32 actor_address, sint32 state);
uint32 sub_800CD870_s15c(uint32 actor_address);
uint32 sub_800CE008(uint32 actor_address);
uint32 sub_800CFE54(uint32 actor_address);

uint32 sub_800CB218(uint32 actor_address, sint32 state);
uint32 sub_800D13C4(uint32 actor_address);

uint32 sub_800C851C(uint32 actor_address);
uint32 sub_800C927C(uint32 actor_address, sint32 state);

static uint32 sub_800C7798(uint32 actor_address);
static uint32 sub_800C8E38(uint32 actor_address, sint32 state);
static uint32 sub_800CE14C(uint32 actor_address);

static uint32 sub_800C851C_s15c(uint32 actor_address);
static uint32 sub_800C940C(uint32 actor_address, sint32 state);
static uint32 sub_800CD8F8_s15c(uint32 actor_address);

static uint32 sub_800CE82C_s15c(uint32 actor_address);
uint32 sub_800C6E04(uint32 actor_address);


#endif
