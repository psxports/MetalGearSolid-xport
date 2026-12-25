#ifndef VR06_H
#define VR06_H

#include "../common.h"

uint32 sub_800D9D24(uint32 option);
uint32 sub_800D9D48(uint32 option, uint32 default_value);
uint32 sub_800D9D90(uint32 option);
uint32 sub_800D9DB4(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address);
uint32 sub_800D9E34(uint32 option, uint32 vector_address);
uint32 sub_800D5668(void);
uint32 sub_800D9E64(uint32 message_id, uint32 candidate_count, uint32 codes_address);
uint32 sub_800D9F54(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address);
uint32 sub_800DA214(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result);
sint32 sub_800DAD68(uint32 actor_address, uint32 flags, uint32 duration);
uint32 sub_800DAADC(uint32 actor_address);
uint32 sub_800DAE94(uint32 flags, uint32 duration);
uint32 sub_800DAF34(uint32 message_id);
uint32 sub_800D7790(uint32 unused_parameter, uint32 vector_address);

void sub_800E2C3C(uint32 actor_address);

uint32 sub_800D2B34(uint32 value, uint32 incoming_result);

uint32 sub_800D75F4(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D76FC(uint32 argument, uint32 context);

uint32 sub_800D67E8(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800D6974(uint32 argument, uint32 context);

uint32 sub_800DA8D4(uint32 actor_address, uint32 argument, uint32 context);

uint32 sub_800DAA48(uint32 argument, uint32 context);

uint32 sub_800D6F28(uint32 actor_address);

uint32 sub_800C8670(uint32 actor_address, uint32 incoming_result);

uint32 sub_800C7CC0(uint32 actor_address);

uint32 sub_800C7EE0(uint32 actor_address);

uint32 sub_800E1514(void);

uint64 sub_800E3008(uint32 actor_address);

uint32 sub_800E3694(uint32 owner_address, uint32 script_address);
uint32 sub_800E3520(uint32 actor_address, uint32 script_address);

uint32 sub_800DBFF8(uint32 actor_address, uint32 texture_hash, uint32 packet_address, uint32 x, uint32 y);

uint32 sub_800DC120(uint32 actor_address);

uint32 sub_800DC21C(uint32 actor_address);

uint32 sub_800DC4D0(uint32 actor_address);

uint32 sub_800DC6A0(uint32 actor_address);

uint32 sub_800DC82C(uint32 actor_address);

uint32 sub_800DCA00(uint32 actor_address, uint32 script_address);

uint32 sub_800DC30C(uint32 actor_address, uint32 script_address);

uint32 sub_800DC44C(uint32 unused_argument, uint32 script_address);

uint32 sub_800DCC38(uint32 unused_argument, uint32 script_address);

uint32 sub_800DE470(uint32 actor_address, uint32 script_address);

uint32 sub_800DE588(uint32 unused_argument, uint32 script_address);

uint32 sub_800D8470(uint32 actor_address, uint32 position_address, uint32 parameter, uint32 mode);

uint32 sub_800D87B0(uint32 position_address, uint32 parameter, uint32 mode);

#endif
