#ifndef S11B_H
#define S11B_H

#include "../common.h"

uint32 sub_800CF968(uint32 option);
uint32 sub_800CF98C(uint32 option, uint32 default_value);
uint32 sub_800CF9D4(uint32 option);
uint32 sub_800CF9F8(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800CFA78(uint32 option, uint32 vector_address);
uint32 sub_800CFAA8(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800CFB98(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800CFE58(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800CF6AC(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800CF420(uint32 actor_address);
uint32 sub_800CF7D8(uint32 flags, uint32 duration);
uint32 sub_800CF878(uint32 message_id);
sint32 sub_800D05B0(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800D087C(uint32 time_value, uint32 enable_value);
uint32 sub_800D0928(uint32 message_id);
uint32 sub_800D01E0(uint32 actor_address);
uint32 sub_800C9DA0(uint32 unused_parameter, uint32 vector_address);
sint32 sub_800C9DF8(uint32 actor_address, uint32 argument, uint32 context);
uint32 sub_800CA29C(uint32 argument, uint32 context);
uint32 sub_800C989C(uint32 actor_address);

uint32 sub_800D0A54(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D0B64(uint32 argument, uint32 context);

uint32 sub_800D1698(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D1768(uint32 argument, uint32 context);

uint32 sub_800D14E8(uint32 actor_address);

uint32 sub_800D15E4(uint32 actor_address);

uint32 sub_800D156C(uint32 actor_address);

uint32 sub_800C9298(uint32 actor_address);

uint32 sub_800C8434(uint32 actor_address);

uint32 sub_800C8568(uint32 actor_address);

uint32 sub_800C862C(uint32 actor_address);

uint32 sub_800C8684(uint32 actor_address);

uint32 sub_800C86CC(uint32 actor_address, XportMemoryRef position_ref, XportMemoryRef rotation_ref, sint32 mode, uint32 context);

sint32 sub_800C92D8(void);

uint32 sub_800C9358(uint32 actor_address);

static uint32 sub_800C9514(uint32 actor_address);

uint32 sub_800C978C(void);

static uint32 sub_800CECC4(uint32 argument, uint32 context);
uint32 sub_800CE718(uint32 actor_address, uint32 argument, uint32 context);


uint32 sub_800C9D68(uint32 actor_address, uint32 incoming_result);

static uint32 sub_800CF39C_s11b(uint32 argument);
uint32 sub_800CF1E4(uint32 actor_address, uint32 argument);

static uint32 sub_800D09D4(uint32 actor_address);

uint32 sub_800C63D8(uint32 actor_address, uint32 second_argument, uint32 first_argument, uint32 columns, uint32 rows);
uint32 sub_800C6618(uint32 first_argument, uint32 second_argument);

uint32 sub_800C6990(uint32 actor_address, uint32 first_argument, uint32 second_argument);
uint32 sub_800C69FC(uint32 first_argument, uint32 second_argument);

uint32 sub_800C5F34(uint32 actor_address, uint32 identifier);

uint32 sub_800C5FB8(uint32 actor_address, uint32 identifier);

uint32 sub_800C5FF4(uint32 actor_address);
uint32 sub_800C60C4(uint32 actor_address);
uint32 sub_800C6258(uint32 actor_address);

uint32 sub_800C5CDC(uint32 actor_address, uint32 identifier);

static uint32 sub_800C8D48_s11b(uint32 actor_address);
uint32 sub_800C8B18(uint32 actor_address);
uint32 sub_800C8E00(uint32 actor_address);

uint32 sub_800CBFA8(uint32 packets_address, uint32 actor_address, uint32 enabled, uint32 side, uint32 mode, uint32 count);
uint32 sub_800CC6FC(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument);

uint32 sub_800CC818(uint32 first_argument, uint32 second_argument, uint32 third_argument);

static uint32 sub_800CC8C8(uint32 saved_argument);

uint32 sub_800DCE54(uint32 actor_address, uint32 first_argument, uint32 second_argument, uint32 third_argument, uint32 fourth_argument);
uint32 sub_800DCEEC(uint32 first_argument, uint32 second_argument, uint32 third_argument, uint32 fourth_argument);

uint32 sub_800C8EC8(uint32 actor_address, uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue);

static uint32 sub_800C910C_s11b(uint32 reference_address, uint32 packed_first, uint32 packed_second, uint32 first_value_address, uint32 second_value_address, uint8 red, uint8 green, uint8 blue, uint32 unused_argument);

uint32 sub_800CBE08(void);
uint32 sub_800CC560(uint32 actor_address);

uint32 sub_800DD828(uint32 packet_address);

uint32 sub_800CA054(uint32 actor_address, uint32 first_word, uint32 second_word, uint32 third_word, uint32 fourth_word, uint32 fifth_word, uint32 sixth_word);
uint32 sub_800CA330(uint32 first_word, uint32 second_word, uint32 third_word, uint32 fourth_word, uint32 fifth_word, uint32 sixth_word);

#endif
