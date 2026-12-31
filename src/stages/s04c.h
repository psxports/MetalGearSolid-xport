#ifndef S04C_H
#define S04C_H

#include "../common.h"

uint32 sub_800CEA40(uint32 option);
uint32 sub_800CEA64(uint32 option, uint32 default_value);
uint32 sub_800CEAAC(uint32 option);
uint32 sub_800CEAD0(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800CEB50(uint32 option, uint32 vector_address);
uint32 sub_800CEB80(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800CEC70(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800CEF30(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800CF75C(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800CF4D0(uint32 actor_address);
uint32 sub_800CF888(uint32 flags, uint32 duration);
uint32 sub_800CF928(uint32 message_id);
sint32 sub_800D00D0(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800D039C(uint32 time_value, uint32 enable_value);
uint32 sub_800D0448(uint32 message_id);
uint32 sub_800CFD00(uint32 actor_address);
uint32 sub_800C9A78(uint32 unused_parameter, uint32 vector_address);

uint32 sub_800D0DF0(void);

uint32 sub_800D0E04(void);

uint32 sub_800D0574(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D0684(uint32 argument, uint32 context);

uint32 sub_800D0A50(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D0CB4(uint32 argument, uint32 context);

uint32 sub_800CFB6C(uint32 actor_address);

uint32 sub_800CFC6C(uint32 unused_argument, uint32 unused_context);

uint32 sub_800D1E58(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D1F28(uint32 argument, uint32 context);

uint32 sub_800D1CA8(uint32 actor_address);

uint32 sub_800D1DA4(uint32 actor_address);

uint32 sub_800D1D2C(uint32 actor_address);

uint32 sub_800CF2B8(uint32 resource, uint32 model_context, uint32 flags);

uint32 sub_800CF354(uint32 resource, uint32 model_context);

uint32 sub_800D1420(uint32 actor_address, uint32 argument);

uint32 sub_800D14CC(uint32 argument, uint32 context);

uint32 sub_800D0D48(void);

uint32 sub_800D10E8(uint32 index);

uint32 sub_800D12E0(uint32 actor_address);

uint32 sub_800D0DBC(void);

uint32 sub_800D1160(uint32 index, uint32 repeat);

uint32 sub_800D0E28(void);

uint32 sub_800D1208(void);

uint32 sub_800D1220(uint32 request_next);

uint32 sub_800D12B4(void);

uint32 sub_800D1400(uint32 incoming_result);

uint32 sub_800C9310(uint32 actor_address);

uint32 sub_800CE60C(uint32 actor_address, uint32 unused_argument, uint32 context);

uint32 sub_800CE834(uint32 argument, uint32 context);

uint32 sub_800DA070(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DA358(uint32 argument, uint32 context);

uint32 sub_800CB7A8(uint32 actor_address);

uint32 sub_800CB894(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800CB2C8(uint32 actor_address);

uint32 sub_800CBAC8(uint32 argument, uint32 context);

uint32 sub_800CF374(uint32 resource, uint32 model_context);

uint32 sub_800C84AC(uint32 actor_address);

uint32 sub_800C85E0(uint32 actor_address);

uint32 sub_800C86A4(uint32 actor_address);

uint32 sub_800C86FC(uint32 actor_address);

uint32 sub_800C8744(uint32 actor_address, XportMemoryRef position_ref, XportMemoryRef rotation_ref, sint32 mode, uint32 context);

sint32 sub_800C9350(void);

uint32 sub_800C93D0(uint32 actor_address);

uint32 sub_800C958C(uint32 actor_address);

uint32 sub_800C9804(void);

uint32 sub_800D1B00(void);

static uint32 sub_800D1B30(void);

static uint32 sub_800D1A00(void);

uint32 sub_800D15C8(void);

uint32 sub_800D17A8(uint32 actor_address, uint32 red, uint32 green, uint32 blue);

static uint32 sub_800D18B0(uint32 red, uint32 green, uint32 blue);

static uint32 sub_800D1960(void);

static uint32 sub_800D4D20_s04c(uint32 argument, uint32 context);
uint32 sub_800D49D0(uint32 actor_address, uint32 argument, uint32 context);


static uint32 sub_800D9B24(uint32 control_address, uint32 parent_address);
uint32 sub_800D6D38(uint32 actor_address, uint32 control_address, uint32 parent_address);

uint32 sub_800CE0A4(uint32 actor_address, uint32 argument);
uint32 sub_800CE25C(uint32 argument);

static uint32 sub_800C9988(uint32 actor_address);

uint32 sub_800D04F4(uint32 actor_address);

uint32 sub_800C801C(uint32 actor_address, uint32 second_argument, uint32 first_argument, uint32 columns, uint32 rows);
uint32 sub_800C825C(uint32 first_argument, uint32 second_argument);

uint32 sub_800C7B78(uint32 actor_address, uint32 identifier);

uint32 sub_800C7BFC(uint32 actor_address, uint32 identifier);

uint32 sub_800C7C38(uint32 actor_address);
uint32 sub_800C7D08(uint32 actor_address);
uint32 sub_800C7E9C(uint32 actor_address);

uint32 sub_800C7920(uint32 actor_address, uint32 identifier);

uint32 sub_800C8B90(uint32 actor_address);
uint32 sub_800C8DC0(uint32 actor_address);
uint32 sub_800C8E78(uint32 actor_address);

static uint32 sub_800CD200_s04c(uint32 packets_address, uint32 actor_address, uint32 enabled, uint32 side, uint32 mode, uint32 count);
uint32 sub_800CD954(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument);

uint32 sub_800CDA70(uint32 first_argument, uint32 second_argument, uint32 third_argument);

uint32 sub_800CDB20(uint32 saved_argument);

uint32 sub_800DBB40(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument, uint32 fourth_argument);
uint32 sub_800DBDC0(uint32 first_argument, uint32 second_argument, uint32 third_argument, uint32 fourth_argument);

static uint32 sub_800C8F40(uint32 actor_address, uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue);

static uint32 sub_800C9184(uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue, uint32 unused_argument);

uint32 sub_800CD060(void);
uint32 sub_800CD7B8(uint32 actor_address);

uint32 sub_800DCEB4(uint32 packet_address);

static uint32 sub_800CF3F4(uint32 object_address, uint32 record_address);

#endif
