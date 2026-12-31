#ifndef S19B_H
#define S19B_H

#include "../common.h"

uint32 sub_800CD1DC(uint32 option);
uint32 sub_800CD200(uint32 option, uint32 default_value);
uint32 sub_800CD248(uint32 option);
uint32 sub_800CD26C(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800CD2EC(uint32 option, uint32 vector_address);
uint32 sub_800CD31C(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800CD40C(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800CD6CC(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800DDBE0(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800DD954(uint32 actor_address);
uint32 sub_800DDD0C(uint32 flags, uint32 duration);
uint32 sub_800DDDAC(uint32 message_id);
sint32 sub_800DE228(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800DE4F4(uint32 time_value, uint32 enable_value);
uint32 sub_800DE5A0(uint32 message_id);
uint32 sub_800DDE58(uint32 actor_address);

uint32 sub_800DF100(void);

uint32 sub_800DF114(void);

uint32 sub_800D3E08(uint32 value, uint32 incoming_result);

uint32 sub_800E0110(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800E01E0(uint32 argument, uint32 context);

uint32 sub_800DFF60(uint32 actor_address);

uint32 sub_800E005C(uint32 actor_address);

uint32 sub_800DFFE4(uint32 actor_address);

uint32 sub_800D4DB0(uint32 resource, uint32 model_context, uint32 flags);

uint32 sub_800D4E4C(uint32 resource, uint32 model_context);

uint32 sub_800DF730(uint32 actor_address, uint32 argument);

uint32 sub_800DF7DC(uint32 argument, uint32 context);

uint32 sub_800DF058(void);

uint32 sub_800DF3F8(uint32 index);

uint32 sub_800DF5F0(uint32 actor_address);

uint32 sub_800DF0CC(void);

uint32 sub_800DF470(uint32 index, uint32 repeat);

uint32 sub_800DF138(void);

uint32 sub_800DF530(uint32 request_next);

uint32 sub_800DF5C4(void);

uint32 sub_800CDB14(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CDBF0(uint32 argument, uint32 context);

uint32 sub_800CDC84(uint32 start, uint32 extent);

uint32 sub_800DF710(uint32 incoming_result);

uint32 sub_800D36E0(void);

uint32 sub_800C6AB4(uint32 actor_address);

uint32 sub_800DE878(uint32 current_address, uint32 target_address);

uint32 sub_800DE898(uint32 current_address, uint32 target_address);

uint32 sub_800DE8B8(uint32 current_address, uint32 target_address);

uint32 sub_800DE8F8(uint32 current_address, uint32 target_address);

uint32 sub_800DE918(uint32 current_address, uint32 target_address);

uint32 sub_800CC3B0(uint32 actor_address, uint32 matrix_address, uint32 flags, uint32 duration);

uint32 sub_800CC448(uint32 matrix_address, uint32 flags, uint32 duration);

uint32 sub_800CCB7C(uint32 actor_address, uint32 matrix_address, uint32 flags, uint32 duration);

uint32 sub_800CCC0C(uint32 matrix_address, uint32 flags, uint32 duration);

uint32 sub_800D4BE0(uint32 actor_address, uint32 position_address, uint32 texture_hash);

uint32 sub_800D4D0C(uint32 position_address, uint32 texture_hash);


uint32 sub_800CC5C0(uint32 actor_address);


uint32 sub_800CCD80(uint32 actor_address);

uint32 sub_800CBF54(uint32 actor_address, uint32 incoming_result);
uint32 sub_800D4BA0(uint32 actor_address, uint32 incoming_result);

uint32 sub_800C8618(uint32 actor_address);

uint32 sub_800D4E6C(uint32 resource, uint32 model_context);

sint32 sub_800DE7F8(sint32 current, sint32 target);
sint32 sub_800DE838(sint32 current, sint32 target);
sint32 sub_800DE858(sint32 current, sint32 target, sint32 factor);

static sint32 sub_800DE818(sint32 current, sint32 target);

sint32 sub_800C6AF4(void);

uint32 sub_800C6B74(uint32 actor_address);

uint32 sub_800C6D30(uint32 actor_address);

uint32 sub_800C6FA8(void);

static uint32 sub_800D1020(uint32 argument, uint32 context);
uint32 sub_800C73A0(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800C7658(uint32 argument, uint32 context);
uint32 sub_800CBC98(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800CBE44(uint32 argument, uint32 context);
uint32 sub_800D0C9C(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800D5720(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800D5B20(uint32 argument, uint32 context);
uint32 sub_800D9B50(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800D9F64(uint32 argument, uint32 context);


uint32 sub_800C8638(uint32 object_address, uint32 incoming_result);
uint32 sub_800C86EC(uint32 object_address);
uint32 sub_800C8740(uint32 object_address);
uint32 sub_800C8E10(uint32 object_address, uint32 incoming_result);
uint32 sub_800DC698(uint32 object_address, uint32 incoming_result);
uint32 sub_800DC740(uint32 object_address);
uint32 sub_800DC794(uint32 object_address);
uint32 sub_800DCD74(uint32 object_address, uint32 incoming_result);

uint32 sub_800CAE24(uint32 position_address);
uint32 sub_800CBED8(uint32 actor_address);

uint32 sub_800C8B40(uint32 actor_address);
uint32 sub_800D1588(uint32 source_address, uint32 destination_address);
uint32 sub_800D4AA4(uint32 actor_address, uint32 intensity, uint32 index);
uint32 sub_800DBB50(uint32 actor_address);
uint32 sub_800DBB74(uint32 actor_address);
uint32 sub_800DBB94(uint32 actor_address);

uint32 sub_800D31E8(uint32 actor_address, uint32 argument);
uint32 sub_800D32F0(uint32 argument);
uint32 sub_800D950C(uint32 actor_address, uint32 argument);
uint32 sub_800D9604(uint32 argument);

static uint32 sub_800CDDCC(uint32 value);

uint32 sub_800CFC34(uint32 indices_address, uint32 output_address, uint32 count, uint32 flags_address);

uint32 sub_800D3FB8(uint32 packets_address, uint32 actor_address, uint32 enabled, uint32 side, uint32 mode, uint32 count);
uint32 sub_800D470C(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument);

static uint32 sub_800D4828(uint32 first_argument, uint32 second_argument, uint32 third_argument);

uint32 sub_800D48D8(uint32 saved_argument);

uint32 sub_800D3E18(void);
uint32 sub_800D4570(uint32 actor_address);

uint32 sub_800E0274(uint32 packet_address);

static uint32 sub_800D4EEC_s19b(uint32 object_address, uint32 record_address);

#endif
