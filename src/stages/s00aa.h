#ifndef S00AA_H
#define S00AA_H

#include "../common.h"

uint32 sub_800DC934(uint32 option);
uint32 sub_800DC958(uint32 option, uint32 default_value);
uint32 sub_800DC9A0(uint32 option);
uint32 sub_800DC9C4(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800DCA44(uint32 option, uint32 vector_address);
uint32 sub_800D3DE4(void);
uint32 sub_800DCA74(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800DCB24(void);
uint32 sub_800DCB64(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800DCE24(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800E0810(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800E0584(uint32 actor_address);
uint32 sub_800E093C(uint32 flags, uint32 duration);
uint32 sub_800E09DC(uint32 message_id);
sint32 sub_800E16B4(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800E1980(uint32 time_value, uint32 enable_value);
uint32 sub_800E1A2C(uint32 message_id);
uint32 sub_800E12E4(uint32 actor_address);
uint32 sub_800C6264(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800D67B4(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800D7ED8(uint32 unused_parameter, uint32 vector_address);
uint32 sub_800D8A80(uint32 unused_parameter, uint32 vector_address);

uint32 sub_800D12B0(uint32 value, uint32 incoming_result);

static uint32 sub_800D654C(uint32 actor_address, uint32 controller, uint32 output_address);

uint32 sub_800D6654(uint32 argument, uint32 context);

uint32 sub_800E2068(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E2178(uint32 argument, uint32 context);

uint32 sub_800D4F64(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D50F0(uint32 argument, uint32 context);

uint32 sub_800E2BFC(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E2C70(uint32 argument, uint32 context);

uint32 sub_800E2A6C(uint32 actor_address);

uint32 sub_800E0A88(uint32 record_address, uint32 x, uint32 y, uint32 first_texture, uint32 second_texture);

uint32 sub_800E0F48(uint32 actor_address, uint32 unused_argument, uint32 unused_context);

uint32 sub_800E106C(uint32 argument, uint32 context);

uint32 sub_800E0C6C(uint32 ordering_table, uint32 record_address);

uint32 sub_800E0E5C(uint32 actor_address);

uint32 sub_800E1100(uint32 actor_address);

uint32 sub_800E1198(uint32 x, uint32 y, uint32 delay, uint32 duration, uint32 first_texture, uint32 second_texture);

uint32 sub_800E12BC(uint32 x, uint32 y, uint32 delay, uint32 duration, uint32 texture);

uint32 sub_800DA5FC(uint32 argument, uint32 context);

uint32 sub_800D9A10(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DA9FC(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DAB18(uint32 argument, uint32 context);

uint32 sub_800DA690(uint32 vertices_address, uint32 count, uint32 context);

uint32 sub_800D8840(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D8950(uint32 argument, uint32 context);

uint32 sub_800D8724(uint32 actor_address);



uint32 sub_800E2954(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E29D8(uint32 argument, uint32 context);

uint32 sub_80034898(uint32 vector_address, sint32 effect, uint32 mode);

uint32 sub_80034AA0(uint32 vector_address, sint32 effect, sint32 range);

uint32 sub_800E27A8(uint32 actor_address);

uint32 sub_800DBBBC(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DC248(uint32 argument, uint32 context);

uint32 sub_800E037C(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E04F0(uint32 argument, uint32 context);

uint32 sub_800E2FB8(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E3088(uint32 argument, uint32 context);

uint32 sub_800E2E08(uint32 actor_address);

uint32 sub_800E2F04(uint32 actor_address);

uint32 sub_800E2E8C(uint32 actor_address);

uint32 sub_800DF380(uint32 resource, uint32 model_context, uint32 flags);

uint32 sub_800DF41C(uint32 resource, uint32 model_context);

uint32 sub_800D5E80(uint32 actor_address);

uint32 sub_800C6DEC(uint32 actor_address, uint32 incoming_result);

uint32 sub_800C643C(uint32 actor_address);

uint32 sub_800C665C(uint32 actor_address);

uint32 sub_800D4758(uint32 actor_address, uint32 color);

uint32 sub_800D3500(uint32 actor_address);

uint32 sub_800D35D0(uint32 actor_address);

uint32 sub_800D36E4(uint32 packets_address, uint32 position_address, uint32 unused_texture_name_address, uint32 y_offset);

uint32 sub_800D1500(void);

uint32 sub_800D1494(void);

uint32 sub_800D1560(void);

uint32 sub_800D1258(uint32 value);

uint32 sub_800D12D0(void);

static uint32 sub_800D1438(uint32 vector_address, uint32 flags);

static uint32 sub_800D47F8(uint32 first_address, uint32 second_address, uint32 color);

uint32 sub_800D1334(void);

uint32 sub_800CB9D0(uint32 actor_address, uint32 mode);

uint32 sub_800CE4E4(uint32 actor_address);

uint32 sub_800CC8B4(uint32 packets_address, uint32 mode);

uint32 sub_800CE57C(uint32 actor_address);

uint32 sub_800CE768(uint32 actor_address);

uint32 sub_800CE7DC(uint32 actor_address);

uint32 sub_800CDF18(uint32 actor_address);

uint32 sub_800CE5F0(uint32 actor_address);

uint32 sub_800CE920(uint32 actor_address);

uint32 sub_800CEC4C(uint32 actor_address);

uint32 sub_800CE9B0(uint32 actor_address);

uint32 sub_800CEB3C(uint32 actor_address);

uint32 sub_800CEA08(uint32 actor_address);

static uint32 sub_800CEA64(uint32 actor_address);

uint32 sub_800CEEE4(uint32 actor_address);

uint32 sub_800CEF80(uint32 actor_address);

uint32 sub_800CF050(uint32 actor_address);

uint32 sub_800CF0E4(uint32 actor_address);

uint32 sub_800CF174(uint32 actor_address);

uint32 sub_800CF1EC(uint32 actor_address);

uint32 sub_800CECF4(uint32 actor_address);

uint32 sub_800D1858(uint32 *output);

uint32 sub_800D18AC(uint32 *output);

uint32 sub_800D1908(uint32 *output);

sint32 sub_800D1818(sint32 divisor);

uint32 sub_800D8D64(uint32 actor_address, uint32 row, uint32 phase, uint32 slot);

uint32 sub_800D9924(uint32 actor_address, uint32 row, uint32 phase, uint32 direction);

uint32 sub_800D926C(uint32 actor_address);

uint32 sub_800CF250(uint32 actor_address);

static uint32 sub_800DC808(uint32 object_address, uint32 resource, uint32 flags);

uint32 sub_800DF43C(uint32 resource, uint32 model_context);

uint32 sub_800D546C(uint32 actor_address);
uint32 sub_800D5588(uint32 actor_address);

uint32 sub_800D5378(uint32 packet_address, uint8 color);

sint32 sub_800D561C(uint32 actor_address, uint32 context);

static uint32 sub_800D5708(uint32 argument, uint32 context);

static uint32 sub_800D5794(uint32 actor_address);

uint32 sub_800D58C8(uint32 actor_address);

uint32 sub_800D598C(uint32 actor_address);

static uint32 sub_800D59E4(uint32 actor_address);

uint32 sub_800D5A2C(uint32 actor_address, XportMemoryRef position_ref, XportMemoryRef rotation_ref, sint32 mode, uint32 context);

sint32 sub_800D5EC0(void);

uint32 sub_800D5F40(uint32 actor_address);

static uint32 sub_800D60FC(uint32 actor_address);

uint32 sub_800D6374(void);

static void sub_800D1240(uint32 index, uint32 value);

uint32 sub_800C6EB0(uint32 unused_argument, uint32 output_address);
uint32 sub_800C6F0C(uint32 unused_argument, uint32 output_address);

uint32 sub_800C6F68(uint32 unused_argument, uint32 output_address);

static uint32 sub_800C6E0C(uint32 actor_address);

uint32 sub_800C62BC(uint32 actor_address, uint32 argument, uint32 vector_count);
uint32 sub_800C63A0(uint32 unused_argument, uint32 argument);

static uint32 sub_800D32D4(uint32 first_argument, uint32 second_argument);
static uint32 sub_800DE878_s00aa(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800C7110(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800C75D0(uint32 first_argument, uint32 second_argument);
uint32 sub_800CCEE4(uint32 actor_address, uint32 record_address);
uint32 sub_800D24AC(uint32 actor_address, uint32 record_address);
uint32 sub_800D2E04(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800DAD34(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800DAE34(uint32 first_argument, uint32 second_argument);
uint32 sub_800DD7DC(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800DD8DC(uint32 first_argument, uint32 second_argument);
uint32 sub_800DE9C8(uint32 first_argument, uint32 second_argument);
uint32 sub_800E1E78(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800E1F48(uint32 first_argument, uint32 second_argument);

uint32 sub_800D3890(uint32 packet_address, uint32 texture_address, uint32 blend_mode, uint32 red, uint32 green, uint32 blue);

uint32 sub_800CBE0C(uint32 actor_address, uint32 selector);
uint32 sub_800CBE58(uint32 actor_address, uint32 callback);
uint32 sub_800CDE48(uint32 actor_address);
uint32 sub_800CDED8(uint32 actor_address);
uint32 sub_800CF40C(uint32 actor_address);
uint32 sub_800CF4A0(uint32 actor_address);
uint32 sub_800CF510(uint32 actor_address);
uint32 sub_800D63E8(uint32 actor_address);

static uint32 sub_800D4048(uint32 container_address, uint32 point_address);
uint32 sub_800D3F64(uint32 container_address, uint32 point_address, uint32 identifier);

uint32 sub_800CBF18(uint32 actor_address);
uint32 sub_800CC420(uint32 actor_address);
uint32 sub_800D2AF4(void);
uint32 sub_800D2D3C(void);

uint32 sub_800E1FE8(uint32 actor_address);

uint32 sub_800C5EF4(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800C5F60(uint32 first_argument, uint32 second_argument);

uint32 sub_800D4174(uint32 actor_address, uint32 first_argument, uint32 second_argument);

static uint32 sub_800D42CC_s00aa(void);
uint32 sub_800D3BE8(uint32 pose_address, uint32 selector, sint32 identifier, sint32 index, uint32 resource_address);
uint32 sub_800D423C(uint32 actor_address);
uint32 sub_800D4364(uint32 actor_address);


uint32 sub_800C7DD0(sint32 first_angle, sint32 second_angle);

uint32 sub_800D3990(uint32 actor_address, uint32 pose_address, uint32 selector, uint32 identifier);

static uint32 sub_800D3800(uint32 actor_address);

static uint32 sub_800CBE90_s00aa(uint32 actor_address);
uint32 sub_800CA8CC(uint32 actor_address);
uint32 sub_800CC3C8(uint32 actor_address);
uint32 sub_800CC520(uint32 actor_address);
uint32 sub_800CC740(uint32 actor_address);
uint32 sub_800D1140(uint32 actor_address);

uint32 sub_800D413C(uint32 container_address, uint32 point_address);

static uint32 sub_800D4AA4(uint32 actor_address, uint32 parent_address, sint32 joint_index);

uint32 sub_800C7654(uint32 actor_address);

static uint32 sub_800D4B18(uint32 reference_value, uint32 parent_address, sint32 joint_index, uint32 mode, uint32 unused_argument, uint32 source_address, uint32 configuration);

uint32 sub_800D1ED0(uint32 target_value, uint32 record_address);

static uint32 sub_800CDAF0_s00aa(uint32 actor_address);
static uint32 sub_800D0F18(uint32 actor_address);
uint32 sub_800D0528(uint32 actor_address);
uint32 sub_800D0640(uint32 actor_address);
uint32 sub_800D0840(uint32 actor_address);
uint32 sub_800D0964(uint32 actor_address);

static uint32 sub_800D1C34(uint32 actor_address);
uint32 sub_800D16C4(void);
uint32 sub_800D1970(uint32 selected_sound);
uint32 sub_800D1D1C(uint32 record_address);

uint32 sub_800CBC60(uint32 actor_address);
uint32 sub_800D1A30(void);
uint32 sub_800D2A6C(uint32 actor_address);
uint32 sub_800DF4BC(uint32 object_address, uint32 record_address);

static uint32 sub_800C7910_s00aa(uint32 actor_address);
static uint32 sub_800CDCF4(uint32 actor_address);
static uint32 sub_800D3CB0_s00aa(uint32 index, uint32 output_address);
uint32 sub_800C773C(void);
uint32 sub_800C79CC(uint32 actor_address);
uint32 sub_800CD878(uint32 actor_address);

static uint32 sub_800CD178_s00aa(void);
static uint32 sub_800CF7E8(uint32 actor_address);
uint32 sub_800CD44C(uint32 actor_address);
uint32 sub_800CE450(uint32 actor_address);
uint32 sub_800CF2D4(uint32 actor_address);
uint32 sub_800CF370(uint32 actor_address);

static uint32 sub_800D3DF4_s00aa(uint32 container_address, uint32 point_address, sint32 first_value, sint32 second_value, sint32 third_value);
uint32 sub_800CC320(uint32 actor_address);
uint32 sub_800CC7B0(uint32 actor_address);

static uint32 sub_800CC15C_s00aa(uint32 actor_address);
static uint32 sub_800CF8BC(uint32 actor_address);
uint32 sub_800CBF9C(void);
uint32 sub_800CDBCC(uint32 actor_address);
uint32 sub_800D0AE8(uint32 actor_address);

static void sub_800DF598(uint32 packet_address, sint32 packet_count);
void sub_800E311C(uint32 packet_address);

static uint32 sub_800C9120(uint32 actor_address, sint32 state);
uint32 sub_800C9CF0(uint32 actor_address, sint32 state);

uint32 sub_800DFDB0(uint32 actor_address, uint32 owner_value, uint32 source_value, uint32 side_length, uint32 mode);

uint32 sub_800DFE7C(uint32 owner_value, uint32 source_value, uint32 side_length, uint32 mode);

uint32 sub_800C9978(uint32 actor_address, sint32 state);

uint32 sub_800C6FC4(uint32 actor_address);

uint32 sub_800CD6A4(uint32 actor_address);
uint32 sub_800CD9B0(uint32 actor_address);
uint32 sub_800CDD30(uint32 actor_address);

static uint32 sub_800C8820(uint32 actor_address, sint32 state);
uint32 sub_800CD910(uint32 actor_address);

static uint32 sub_800CAB20(uint32 actor_address, sint32 state);
static uint32 sub_800CF75C_s00aa(uint32 actor_address);
uint32 sub_800D0CCC(uint32 actor_address);

static uint32 sub_800C7E24_s00aa(uint32 actor_address);
uint32 sub_800C8B84(uint32 actor_address, sint32 state);

static uint32 sub_800C70A0(uint32 actor_address);
static uint32 sub_800C8740(uint32 actor_address, sint32 state);
uint32 sub_800CDA54(uint32 actor_address);

static uint32 sub_800CD200_s00aa(uint32 actor_address);
uint32 sub_800C8D14(uint32 actor_address, sint32 state);

static uint32 sub_800CE134_s00aa(uint32 actor_address);
uint32 sub_800C670C(uint32 actor_address);


#endif
