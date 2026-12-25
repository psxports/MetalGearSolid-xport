#include "batch.h"
#include "psx.h"
#include <stdlib.h>
#include <string.h>

uint32 compress_captured_picture(uint32 actor_address)
{
    sint16 rectangle[4];
    uint32 quantization = 5;
    uint32 attempt = 1;
    uint32 bytes;

    FUNCTION_MARKER(0x80066624, "SLUS_005.94");
    rectangle[0] = 16;
    rectangle[1] = 16;
    rectangle[2] = 288;
    rectangle[3] = 176;
    w_u32(actor_address + 0x8C, 20000);
    do
    {
        w_u32(actor_address + 0x7C, 0);
        w_u32(actor_address + 0x80, 2);
        w_u32(actor_address + 0x84, 0x801B1000);
        w_u32(actor_address + 0x88, 0x801A1000);
        bytes = compress_picture_region(actor_address, rectangle, quantization);
        w_u32(actor_address + 0x8C, bytes);
        diagnostic_print(0x80012A9C, (sint32)attempt, (sint32)quantization, (sint32)bytes);
        ++attempt;
        bytes = r_u32(actor_address + 0x8C);
        ++quantization;
        if ((sint32)bytes >= 20001)
            ++quantization;
    } while (bytes >= 16125);
    return 1;
}

typedef struct PICTURE_CAPTURE_SAVE
{
    uint32 index;
    uint32 number;
    uint32 index_valid;
    sint32 result;
} PICTURE_CAPTURE_SAVE;

uint32 initialize_photo_capture_heaps(void)
{
    FUNCTION_MARKER(0x80014CF8, "SLUS_005.94");
    initialize_heap(0, 0, 0x80182000, 0x5E000);
    return initialize_heap(1, 0, 0, 0);
}

static PICTURE_CAPTURE_SAVE picture_capture_save;

static sint32 save_current_picture_capture(void)
{
    uint32 indices[64];
    uint32 index;
    uint32 candidate;
    sint32 count;

    if (!picture_capture_save.index_valid)
    {
        count = list_save_records(0x544F4850, indices, 64);
        if (count < 0)
            return -1;
        candidate = 0;
        for (index = 0; index < (uint32)count; ++index)
        {
            if (indices[index] != candidate)
                break;
            ++candidate;
        }
        picture_capture_save.index = candidate;
        picture_capture_save.number = candidate < 16 ? candidate + 1 : 17;
        picture_capture_save.index_valid = 1;
        w_u8(0x800A1A2A, picture_capture_save.number);
    }
    return save_captured_picture(picture_capture_save.index, picture_capture_save.number);
}

void update_picture_capture(uint32 actor_address)
{
    sint32 state = r_s32(actor_address + 0x64);
    uint32 value;
    uint32 stream_address;
    uint32 bytes;
    uint32 input_address;
    uint32 pressed;

    FUNCTION_MARKER(0x80066D98, "SLUS_005.94");
    if (state < 3)
        return;
    if (state == 3)
    {
        function_8003483c(0, 63, 17);
        return;
    }
    if (state == 4)
    {
        value = r_u32(0x800AE0A8);
        w_u32(0x800AE0A8, (value & 0xFFFFFFFB) | 1);
        function_80018bac();
        initialize_photo_capture_heaps();
        w_u32(0x800ADAB8, 1);
        return;
    }
    if (state < 9)
    {
        change_viewport_size(256, (state - 4) * 56);
        w_u32(0x800ADAB8, 1);
        return;
    }
    if (state == 9)
    {
        compress_captured_picture(actor_address);
        if (test_photo_capture_spot() == 1)
            w_u32(0x800C0440, r_u32(0x800AE184));
        else
            w_u32(0x800C0440, 0);
        stream_address = r_u32(actor_address + 0x88);
        bytes = r_u32(actor_address + 0x8C);
        w_u32(0x800ADAB8, 1);
        w_u32(0x800C0438, stream_address);
        w_u32(0x800C043C, bytes);
        picture_capture_save.index_valid = 0;
        picture_capture_save.result = save_current_picture_capture();
        return;
    }
    if (state == 10)
    {
        if (picture_capture_save.result == 1)
            return;
        set_ui_text_position(32, 192, 0);
        set_ui_text_color(192, 192, 192);
        draw_ui_text(0x80012118, NULL, 0);
        input_address = r_u32(actor_address + 0x50);
        pressed = r_u16(input_address + 2);
        if (pressed & 0x40)
        {
            picture_capture_save.result = 0;
            return;
        }
        if (pressed & 0x20)
            picture_capture_save.result = save_current_picture_capture();
        if (picture_capture_save.result != 1)
        {
            value = r_u32(actor_address + 0x64);
            w_u32(actor_address + 0x64, value - 1);
        }
        return;
    }
    if (state != 11)
        return;
    w_u32(actor_address + 0x70, 0);
    value = r_u32(0x800ADB44);
    w_u32(0x800ADB44, value & 0xFFFFFBFF);
    function_80014ca8();
    value = r_u32(0x800AE0A8);
    w_u32(0x800AE0A8, value & 0xFFFFFFFE);
    function_80018c28();
    w_u32(actor_address + 0x64, 0);
    value = create_sight_actor(0xB3CD, 0xEEE9, 0x800B7536, 12, 0);
    w_u32(actor_address + 0x90, value);
    memset(&picture_capture_save, 0, sizeof(picture_capture_save));
}

uint32 test_photo_capture_spot(void)
{
    uint32 result;

    FUNCTION_MARKER(0x80066CE4, "SLUS_005.94");
    diagnostic_print(0x80012ABC);
    if (!r_u32(0x800AE184))
    {
        diagnostic_print(0x80012B24);
        return 0;
    }
    diagnostic_print(0x80012AD8);
    result = r_u32(0x800AE184);
    diagnostic_print(0x80012AF0, (sint32)result);
    result = point_visibility_test(0x800AE1C8);
    diagnostic_print(0x80012B04);
    diagnostic_print(0x80012B14, (sint32)result);
    return result;
}

uint32 act_picture_camera(uint32 actor_address)
{
    uint32 mode;
    uint32 flags;
    uint32 counter;
    uint32 context;
    uint32 sight_address;
    uint32 incoming_result;
    uint32 parent_address;
    uint32 object_address;
    uint32 control_address;
    uint32 context_address;
    uint32 layer;
    uint32 resource_hash;
    uint32 camera_address;
    uint32 address;
    uint32 lane;
    uint32 first_word;
    uint32 second_word;
    uint32 copy;
    sint32 first_angle;
    sint32 second_angle;

    FUNCTION_MARKER(0x80066F84, "SLUS_005.94");
    mode = r_u32(0x800AE1D0);
    w_u32(actor_address + 0x50, mode & 0x08000000 ? 0x800B2D70 : 0x800B2D60);
    counter = r_u32(actor_address + 0x98);
    if ((sint32)counter < 16)
        w_u32(actor_address + 0x98, counter + 1);
    if (!r_u32(actor_address + 0x94))
    {
        parent_address = r_u32(actor_address + 0x24);
        object_address = r_u32(parent_address);
        if (r_u32(object_address + 0x28) & 0x80)
        {
            resource_hash = string_code(0x80012B38);
            initialize_character_object(actor_address + 0x28, resource_hash, 109, 0);
            if (r_u32(actor_address + 0x28))
            {
                incoming_result = attach_character_object_joint(actor_address + 0x28, parent_address, 6);
                context = r_u32(parent_address + 8);
                set_character_object_context(actor_address + 0x28, context, incoming_result);
                prepare_goggle_joint_angles(parent_address, actor_address + 0x4C, actor_address + 0x4E);
                w_u32(actor_address + 0x94, 1);
            }
        }
        if (!r_u32(actor_address + 0x94))
            goto update_camera;
    }
    control_address = r_u32(actor_address + 0x20);
    object_address = r_u32(actor_address + 0x28);
    context_address = r_u32(control_address + 0x2C);
    layer = r_u32(0x800AE0E8);
    context = r_u32(context_address);
    w_u16(object_address + 0x2C, layer);
    mode = r_u32(0x800AE1D0);
    w_u32(0x800AE130, context);
    if (mode & 0x04000000)
    {
        parent_address = r_u32(actor_address + 0x24);
        object_address = r_u32(parent_address);
        if (!(r_u32(object_address + 0x28) & 0x80))
        {
            object_address = r_u32(actor_address + 0x28);
            flags = r_u32(object_address + 0x28);
            w_u32(object_address + 0x28, flags & 0xFFFFFF7F);
        }
        w_u16(0x800B9F78, 320);
        return 320;
    }
    object_address = r_u32(actor_address + 0x28);
    flags = r_u32(object_address + 0x28);
    w_u32(object_address + 0x28, flags | 0x80);

update_camera:
    if (r_u32(0x800ADB48))
    {
        if (r_u32(actor_address + 0x70) == 1 && r_s32(actor_address + 0x64) < 4)
        {
            flags = r_u32(0x800AE0A8);
            w_u32(0x800AE0A8, flags & 0xFFFFFFFB);
        }
        return request_actor_destruction(actor_address);
    }
    flags = r_u32(0x800ADB4C);
    if (flags)
        return flags;
    mode = r_u32(actor_address + 0x70);
    if (!mode)
    {
        flags = r_u32(0x800AE0A8);
        if (flags)
            return flags;
        update_picture_camera_input(actor_address);
        if (r_u32(0x800A1D54) != 0xEEE9)
        {
            create_sight_actor(0xEEE9, 0xEEE9, 0x800B7536, 12, 0);
            sight_address = create_sight_actor(0xB3CD, 0xEEE9, 0x800B7536, 12, 0);
            w_u32(actor_address + 0x90, sight_address);
            function_8003483c(0, 63, 21);
        }
        if (!(r_u32(0x800AE1D0) & 0x04000000))
        {
            set_ui_text_position(200, 25, 0);
            set_ui_text_color(192, 144, 128);
            {
                uint32 text_arguments[1];
                text_arguments[0] = r_s16(0x800B9F78);
                draw_ui_text(0x80012B40, text_arguments, 1);
            }
            first_angle = r_s16(actor_address + 0x5C);
            second_angle = r_s16(actor_address + 0x5E);
            {
                uint32 text_arguments[2];
                text_arguments[0] = -first_angle;
                text_arguments[1] = second_angle;
                draw_ui_text(0x80012B50, text_arguments, 2);
            }
        }
    }
    else if (mode == 1)
    {
        if (r_s32(actor_address + 0x64) < 5 && (r_u32(0x800AE0A8) & 1))
        {
            w_u32(actor_address + 0x64, 0);
            return 1;
        }
        update_picture_capture(actor_address);
    }
    counter = r_u32(actor_address + 0x64);
    camera_address = r_u32(0x800AE174);
    w_u32(actor_address + 0x64, counter + 1);
    for (copy = 0; copy < 2; ++copy)
    {
        if (copy)
            camera_address = r_u32(0x800AE174);
        (void)r_masked_u32(actor_address + 0x5C, 15);
        first_word = r_masked_u32(actor_address + 0x5C, 15);
        (void)r_masked_u32(actor_address + 0x60, 15);
        second_word = r_masked_u32(actor_address + 0x60, 15);
        address = camera_address + (copy ? 0x4C : 8);
        lane = (address + 3) & 3;
        w_masked_u32((address + 3) & 0xFFFFFFFC,
            first_word >> ((3 - lane) << 3), (1 << (lane + 1)) - 1);
        lane = address & 3;
        w_masked_u32(address & 0xFFFFFFFC, first_word << (lane << 3), (15 << lane) & 15);
        address += 4;
        lane = (address + 3) & 3;
        w_masked_u32((address + 3) & 0xFFFFFFFC,
            second_word >> ((3 - lane) << 3), (1 << (lane + 1)) - 1);
        lane = address & 3;
        w_masked_u32(address & 0xFFFFFFFC, second_word << (lane << 3), (15 << lane) & 15);
    }
    return camera_address;
}

uint32 set_character_object_context(uint32 object_address, uint32 context_address, uint32 incoming_result)
{
    uint32 object;
    uint32 result = incoming_result;

    FUNCTION_MARKER(0x80036C7C, "SLUS_005.94");
    object = r_u32(object_address);
    if (!context_address)
        result = report_assertion(0x80010F88, 381);
    if (!object)
        result = report_assertion(0x80010F88, 382);
    w_u32(object_address + 8, context_address);
    w_u32(object + 0x34, context_address);
    return result;
}

uint32 attach_character_object_joint(uint32 object_address, uint32 parent_address, sint32 joint_index)
{
    uint32 object;
    uint32 parent;
    uint32 context;
    uint32 joint_offset;

    FUNCTION_MARKER(0x80036CF8, "SLUS_005.94");
    object = r_u32(object_address);
    if (!object)
        report_assertion(0x80010F88, 405);
    if (!parent_address || joint_index < 0)
    {
        w_u32(object + 0x20, 0);
        context = 0x8009FAD8;
    }
    else
    {
        parent = r_u32(parent_address);
        if (!parent)
            report_assertion(0x80010F88, 411);
        joint_offset = (uint32)joint_index * 92 + 72;
        w_u32(object + 0x20, parent + joint_offset);
        context = r_u32(parent_address + 8);
    }
    w_u32(object_address + 8, context);
    w_u32(object + 0x34, context);
    return context;
}

uint32 prepare_goggle_joint_angles(uint32 object_address, uint32 first_angle_address, uint32 second_angle_address)
{
    uint32 object;
    uint32 angle;

    FUNCTION_MARKER(0x80062F08, "SLUS_005.94");
    object = r_u32(object_address);
    if (r_s16(object + 0x2E) < 7)
        return 1;
    angle = r_u16(object + 0x2C2);
    w_u16(first_angle_address, angle);
    object = r_u32(object_address);
    angle = r_u16(object + 0x2C0);
    w_u16(second_angle_address, angle);
    object = r_u32(object_address);
    release_mesh_packets(object + 0x270, 0);
    object = r_u32(object_address);
    release_mesh_packets(object + 0x270, 1);
    object = r_u32(object_address);
    w_u16(object + 0x2C2, 1);
    object = r_u32(object_address);
    w_u16(object + 0x2C0, 0x8AD0);
    return 0xFFFF8AD0;
}

uint32 restore_goggle_joint_angles(uint32 object_address, uint32 first_angle_address, uint32 second_angle_address)
{
    uint32 object;
    uint32 angle;

    FUNCTION_MARKER(0x80062FA0, "SLUS_005.94");
    object = r_u32(object_address);
    if (r_s16(object + 0x2E) < 7)
        return 1;
    angle = r_u16(first_angle_address);
    w_u16(object + 0x2C2, angle);
    object = r_u32(object_address);
    angle = r_u16(second_angle_address);
    w_u16(object + 0x2C0, angle);
    object = r_u32(object_address);
    release_mesh_packets(object + 0x270, 0);
    object = r_u32(object_address);
    return release_mesh_packets(object + 0x270, 1);
}

uint64 change_viewport_size(sint32 width, sint32 height)
{
    uint32 saved_low;
    uint32 saved_high;

    FUNCTION_MARKER(0x80017E64, "SLUS_005.94");
    (void)r_masked_u32(0x800B2D88, 15);
    saved_low = r_masked_u32(0x800B2D88, 15);
    (void)r_masked_u32(0x800B2D8C, 15);
    saved_high = r_masked_u32(0x800B2D8C, 15);
    w_u16(0x800B2D88, 128 - width / 2);
    w_u16(0x800B2D8C, width);
    w_u16(0x800B2D8A, 120 - height / 2);
    w_u16(0x800B2D8E, height);
    PutDispEnv((DISPENV *)psx_addr(0x800B2D80, 20));
    w_masked_u32(0x800B2D88, saved_low, 15);
    w_masked_u32(0x800B2D88, saved_low, 15);
    w_masked_u32(0x800B2D8C, saved_high, 15);
    w_masked_u32(0x800B2D8C, saved_high, 15);
    return saved_low | ((uint64)saved_high << 32);
}

uint32 create_picture_camera(uint32 control_address, uint32 parent_address)
{
    uint32 actor_address;

    FUNCTION_MARKER(0x80067478, "SLUS_005.94");
    actor_address = actor_new(1, 156);
    if (!actor_address)
        return 0;
    actor_set_named(actor_address, 0x80066F84, 0x8006735C, 0x80012B64);
    if ((sint32)load_picture_camera(actor_address, control_address, parent_address) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, control_address);
    return actor_address;
}

uint32 load_picture_camera(uint32 actor_address, uint32 control_address, uint32 parent_address)
{
    uint32 copy;
    uint32 input_address;
    uint32 output_address;
    uint32 first_word;
    uint32 second_word;
    uint32 context;
    uint32 flags;

    FUNCTION_MARKER(0x800673F4, "SLUS_005.94");
    w_u32(actor_address + 0x24, parent_address);
    w_u32(actor_address + 0x50, 0x800B2D60);
    for (copy = 0; copy < 2; ++copy)
    {
        input_address = copy ? actor_address + 0x54 : control_address + 8;
        output_address = actor_address + (copy ? 0x5C : 0x54);
        (void)r_masked_u32(input_address, 15);
        first_word = r_masked_u32(input_address, 15);
        (void)r_masked_u32(input_address + 4, 15);
        second_word = r_masked_u32(input_address + 4, 15);
        w_masked_u32(output_address, first_word, 15);
        w_masked_u32(output_address, first_word, 15);
        w_masked_u32(output_address + 4, second_word, 15);
        w_masked_u32(output_address + 4, second_word, 15);
    }
    w_u32(actor_address + 0x64, 0);
    w_u32(actor_address + 0x68, 0);
    context = r_u32(control_address + 0x2C);
    flags = r_u32(0x800ADB44);
    w_u32(actor_address + 0x70, 0);
    w_u32(actor_address + 0x98, 0);
    w_u32(0x800ADB44, flags | 0x800);
    w_u32(actor_address + 0x6C, context);
    return 0;
}

uint32 destroy_picture_camera(uint32 actor_address)
{
    uint32 first_word;
    uint32 second_word;
    uint32 flags;
    uint32 ready;
    uint32 parent_address;
    uint32 result;

    FUNCTION_MARKER(0x8006735C, "SLUS_005.94");
    w_u16(0x800B9F78, 320);
    (void)r_masked_u32(actor_address + 0x54, 15);
    first_word = r_masked_u32(actor_address + 0x54, 15);
    (void)r_masked_u32(actor_address + 0x58, 15);
    second_word = r_masked_u32(actor_address + 0x58, 15);
    w_masked_u32(0x800B9F50, first_word, 15);
    w_masked_u32(0x800B9F50, first_word, 15);
    w_masked_u32(0x800B9F54, second_word, 15);
    w_masked_u32(0x800B9F54, second_word, 15);
    flags = r_u32(0x800ADB44);
    ready = r_u32(actor_address + 0x94);
    result = flags & 0xFFFFF3FF;
    w_u32(0x800ADB44, result);
    if (!ready)
        return result;
    parent_address = r_u32(actor_address + 0x24);
    result = restore_goggle_joint_angles(parent_address, actor_address + 0x4C, actor_address + 0x4E);
    return release_character_object(actor_address + 0x28, result);
}

uint32 compress_picture_region(uint32 actor_address, const sint16 rectangle[4], uint32 quantization)
{
    PSX_RECT block;
    uint32 scratch_address;
    uint32 total = 0;
    uint32 units;
    uint32 rounded;
    uint32 adjusted;
    uint32 output_address;
    uint32 output_offset;
    sint32 columns;
    sint32 rows;
    sint32 column;
    sint32 row;

    FUNCTION_MARKER(0x8006646C, "SLUS_005.94");
    scratch_address = r_u32(actor_address + 0x84);
    w_u32(actor_address + 0x84, scratch_address + 1536);
    block.x = 0;
    block.y = 0;
    block.w = 16;
    block.h = 16;
    columns = rectangle[2] / 16;
    rows = rectangle[3] / 16;
    for (column = 0; column < columns; ++column)
    {
        block.x = rectangle[0] + column * 16;
        for (row = 0; row < rows; ++row)
        {
            w_u32(actor_address + 0x84, scratch_address + 1536);
            block.y = rectangle[1] + row * 16;
            StoreImage(&block, (uint32 *)psx_addr(scratch_address + 1024, 512));
            expand_picture_block(scratch_address + 1024, scratch_address);
            total += encode_picture_block(actor_address, scratch_address, quantization);
        }
    }
    units = (sint32)total / 64 + 1;
    rounded = units << 6;
    adjusted = rounded + (rounded >> 31);
    output_address = r_u32(actor_address + 0x88);
    w_u8(output_address, (sint32)adjusted >> 9);
    output_address = r_u32(actor_address + 0x88);
    w_u8(output_address + 1, (sint32)adjusted >> 1);
    output_address = r_u32(actor_address + 0x88);
    output_offset = r_u32(actor_address + 0x80);
    w_u8(output_address + output_offset, 15);
    return units << 7;
}

uint32 expand_picture_block(uint32 input_address, uint32 output_address)
{
    uint32 index;
    uint32 value;

    FUNCTION_MARKER(0x80065C14, "SLUS_005.94");
    for (index = 0; index < 256; ++index)
    {
        value = r_u8(input_address);
        w_u8(output_address + 2, value << 3);
        value = r_u16(input_address);
        w_u8(output_address + 1, (value >> 2) & 0xF8);
        value = r_u16(input_address);
        input_address += 2;
        w_u8(output_address, (value >> 7) & 0xF8);
        output_address += 4;
    }
    return 0;
}

uint32 initialize_picture_transform_table(void)
{
    uint32 column;
    uint32 row;
    uint32 value;

    FUNCTION_MARKER(0x80065BBC, "SLUS_005.94");
    for (column = 0; column < 8; ++column)
    {
        for (row = 0; row < 8; ++row)
        {
            value = r_u8(0x800A1ABC + column * 8 + row);
            w_u8(0x800C0448 + row * 8 + column, value);
        }
    }
    return 0;
}

uint32 prepare_picture_planes(uint32 input_address, uint32 luma_address, uint32 first_chroma_address, uint32 second_chroma_address)
{
    uint32 index;
    sint32 first;
    sint32 second;
    sint32 third;

    FUNCTION_MARKER(0x80065C74, "SLUS_005.94");
    for (index = 0; index < 256; ++index)
    {
        second = r_u8(input_address + 1);
        third = r_u8(input_address + 2);
        first = r_u8(input_address);
        input_address += 4;
        w_u8(luma_address, (299 * first + 587 * second + 114 * third) / 1000 - 128);
        ++luma_address;
        w_u8(first_chroma_address, (-1687 * first - 3313 * second + 5000 * third) / 10000);
        ++first_chroma_address;
        w_u8(second_chroma_address, (5000 * first - 4187 * second - 813 * third) / 10000);
        ++second_chroma_address;
    }
    return 0;
}

uint32 split_picture_luma(uint32 input_address, uint32 top_left_address, uint32 top_right_address, uint32 bottom_left_address, uint32 bottom_right_address)
{
    uint32 row;
    uint32 input_cursor;
    uint32 top_left_cursor;
    uint32 top_right_cursor;
    uint32 bottom_left_cursor;
    uint32 bottom_right_cursor;
    uint32 end;
    uint32 value;

    FUNCTION_MARKER(0x80065E20, "SLUS_005.94");
    for (row = 0; row < 8; ++row)
    {
        input_cursor = input_address;
        top_left_cursor = top_left_address;
        top_right_cursor = top_right_address;
        bottom_left_cursor = bottom_left_address;
        bottom_right_cursor = bottom_right_address;
        end = bottom_right_address + 8;
        do
        {
            value = r_u8(input_cursor);
            w_u8(top_left_cursor++, value);
            value = r_u8(input_cursor + 8);
            w_u8(top_right_cursor++, value);
            value = r_u8(input_cursor + 128);
            w_u8(bottom_left_cursor++, value);
            value = r_u8(input_cursor + 136);
            w_u8(bottom_right_cursor++, value);
            ++input_cursor;
        } while ((sint32)bottom_right_cursor < (sint32)end);
        bottom_right_address += 8;
        bottom_left_address += 8;
        top_right_address += 8;
        input_address += 16;
        top_left_address += 8;
    }
    return 0;
}

uint32 reduce_picture_chroma(uint32 first_input_address, uint32 second_input_address, uint32 first_output_address, uint32 second_output_address)
{
    uint32 row;
    uint32 column;
    uint32 first;
    uint32 second;
    sint32 first_sum;
    sint32 second_sum;

    FUNCTION_MARKER(0x80065EB0, "SLUS_005.94");
    for (row = 0; row < 8; ++row)
    {
        first = first_input_address + row * 16;
        second = second_input_address + row * 16;
        for (column = 0; column < 8; ++column)
        {
            first_sum = r_s8(first);
            first_sum += r_s8(first + 1);
            first_sum += r_s8(first + 16);
            first_sum += r_s8(first + 17);
            second_sum = r_s8(second);
            second_sum += r_s8(second + 1);
            second_sum += r_s8(second + 16);
            second_sum += r_s8(second + 17);
            w_u8(first_output_address, first_sum / 4);
            w_u8(second_output_address, second_sum / 4);
            first += 2;
            second += 2;
            ++first_output_address;
            ++second_output_address;
        }
    }
    return 0;
}

uint32 transform_picture_coefficients(uint32 actor_address, uint32 input_address, uint32 output_address)
{
    uint32 scratch_address;
    uint32 destination_address;
    uint32 row;
    uint32 column;
    uint32 index;
    uint32 total;
    uint32 value;
    sint32 sample;
    sint32 coefficient;
    sint32 product;

    FUNCTION_MARKER(0x80065F70, "SLUS_005.94");
    scratch_address = r_u32(actor_address + 0x84) + 1024;
    destination_address = scratch_address;
    for (row = 0; row < 8; ++row)
    {
        for (column = 0; column < 8; ++column)
        {
            w_u32(destination_address, 0);
            for (index = 0; index < 8; ++index)
            {
                sample = r_s8(input_address + index);
                coefficient = r_s8(0x800C0448 + index * 8 + column);
                product = sample * coefficient;
                value = r_u32(destination_address);
                w_u32(destination_address, value + product);
            }
            destination_address += 4;
        }
        input_address += 8;
    }
    for (row = 0; row < 8; ++row)
    {
        for (column = 0; column < 8; ++column)
        {
            total = 0;
            for (index = 0; index < 8; ++index)
            {
                coefficient = r_s8(0x800A1ABC + row * 8 + index);
                value = r_u32(scratch_address + index * 32 + column * 4);
                total += coefficient * value;
            }
            w_u32(output_address, (sint32)total >> 14);
            output_address += 4;
        }
    }
    return 0;
}

uint32 quantize_picture_coefficients(uint32 input_address, uint32 output_address, uint32 quantization)
{
    uint32 index;
    sint32 selected;
    sint32 weight;
    sint32 dividend;
    sint32 divisor;

    FUNCTION_MARKER(0x8006607C, "SLUS_005.94");
    divisor = r_s8(0x800A1A7C);
    dividend = r_s32(input_address);
    if (!divisor)
        xport_mips_break(7);
    if (divisor == -1 && dividend == (sint32)0x80000000)
        xport_mips_break(6);
    w_u32(output_address, dividend / divisor);
    output_address += 4;
    for (index = 0; index < 63; ++index)
    {
        selected = r_s8(0x800A1A3D + index);
        weight = r_s8(0x800A1A7C + selected);
        divisor = (sint32)(weight * quantization);
        dividend = (sint32)(r_u32(input_address + selected * 4) << 4);
        if (!divisor)
            xport_mips_break(7);
        if (divisor == -1 && dividend == (sint32)0x80000000)
            xport_mips_break(6);
        w_u32(output_address, dividend / divisor);
        output_address += 4;
    }
    return 0;
}

uint32 write_picture_coefficients(uint32 actor_address, uint32 input_address, uint32 quantization)
{
    uint32 current_address;
    uint32 probe_address;
    uint32 index = 1;
    uint32 symbols = 1;
    uint32 zeros;
    uint32 value;
    uint32 encoded;
    uint32 output_offset;
    uint32 output_address;
    uint32 bytes;

    FUNCTION_MARKER(0x80066148, "SLUS_005.94");
    encoded = (r_u32(input_address) & 0x3FF) | (quantization << 10);
    output_offset = r_u32(actor_address + 0x80);
    output_address = r_u32(actor_address + 0x88) + output_offset;
    w_u32(actor_address + 0x80, output_offset + 1);
    w_u8(output_address, encoded >> 8);
    output_offset = r_u32(actor_address + 0x80);
    output_address = r_u32(actor_address + 0x88) + output_offset;
    w_u32(actor_address + 0x80, output_offset + 1);
    w_u8(output_address, encoded);
    bytes = r_u32(actor_address + 0x7C);
    w_u32(actor_address + 0x7C, bytes + 2);
    current_address = input_address + 4;
    do
    {
        value = r_u32(current_address);
        zeros = 0;
        if (!value)
        {
            probe_address = input_address + index * 4;
            while (index < 62)
            {
                ++zeros;
                probe_address += 4;
                current_address += 4;
                value = r_u32(probe_address);
                ++index;
                if (value)
                    break;
            }
        }
        if (index == 62)
            break;
        value = r_u32(current_address);
        if (zeros < 7 && ((value + 8) & 0xFFFF) < 15)
        {
            encoded = value + (zeros << 4) + 8;
            output_offset = r_u32(actor_address + 0x80);
            output_address = r_u32(actor_address + 0x88) + output_offset;
            w_u32(actor_address + 0x80, output_offset + 1);
            w_u8(output_address, encoded);
            bytes = r_u32(actor_address + 0x7C) + 1;
        }
        else
        {
            value += 256;
            if (value & 0x8000)
                value = 0;
            encoded = (zeros << 9) | 0x8000 | (value & 0x1FF);
            output_offset = r_u32(actor_address + 0x80);
            output_address = r_u32(actor_address + 0x88) + output_offset;
            w_u32(actor_address + 0x80, output_offset + 1);
            w_u8(output_address, encoded >> 8);
            output_offset = r_u32(actor_address + 0x80);
            output_address = r_u32(actor_address + 0x88) + output_offset;
            w_u32(actor_address + 0x80, output_offset + 1);
            w_u8(output_address, encoded);
            bytes = r_u32(actor_address + 0x7C) + 2;
        }
        w_u32(actor_address + 0x7C, bytes);
        current_address += 4;
        ++index;
        ++symbols;
    } while (index < 62);
    output_offset = r_u32(actor_address + 0x80);
    output_address = r_u32(actor_address + 0x88) + output_offset;
    w_u32(actor_address + 0x80, output_offset + 1);
    w_u8(output_address, 15);
    bytes = r_u32(actor_address + 0x7C);
    w_u32(actor_address + 0x7C, bytes + 1);
    return symbols + 1;
}

uint32 encode_picture_block(uint32 actor_address, uint32 input_address, uint32 quantization)
{
    uint32 scratch_address;
    uint32 blocks[6];
    uint32 index;
    uint32 total = 0;

    FUNCTION_MARKER(0x800662FC, "SLUS_005.94");
    scratch_address = r_u32(actor_address + 0x84);
    w_u32(actor_address + 0x84, scratch_address + 1664);
    blocks[0] = scratch_address + 1024;
    blocks[1] = scratch_address + 1088;
    blocks[2] = scratch_address + 768;
    blocks[3] = scratch_address + 832;
    blocks[4] = scratch_address + 896;
    blocks[5] = scratch_address + 960;
    prepare_picture_planes(input_address, scratch_address, scratch_address + 256, scratch_address + 512);
    split_picture_luma(scratch_address, blocks[2], blocks[3], blocks[4], blocks[5]);
    reduce_picture_chroma(scratch_address + 256, scratch_address + 512, blocks[0], blocks[1]);
    for (index = 0; index < 6; ++index)
    {
        transform_picture_coefficients(actor_address, blocks[index], scratch_address + 1152);
        quantize_picture_coefficients(scratch_address + 1152, scratch_address + 1408, quantization << 1);
        total += write_picture_coefficients(actor_address, scratch_address + 1408, quantization);
    }
    return total;
}

uint32 dequeue_control(uint32 control_address, uint32 incoming_result)
{
    uint32 result = incoming_result;
    uint32 entry_address = 0x800B7E50;
    uint32 last_index;
    sint32 count;
    sint32 remaining;

    FUNCTION_MARKER(0x80026DE8, "SLUS_005.94");
    if (!control_address)
        result = report_assertion(0x80010BD8, 187);
    count = r_s32(0x800AE134);
    remaining = count;
    while (remaining > 0)
    {
        result = r_u32(entry_address);
        --remaining;
        if (result == control_address)
        {
            if (entry_address == 0x800B7E50)
            {
                result = 0x800B7DD0;
                w_u32(entry_address, result);
                return result;
            }
            last_index = count - 1;
            result = r_u32(0x800B7E50 + (last_index << 2));
            w_u32(entry_address, result);
            w_u32(0x800AE134, last_index);
            return result;
        }
        entry_address += 4;
    }
    return report_memory_error(0x80010BE4, control_address, result);
}

uint32 graphics_dequeue_object(uint32 object_address)
{
    uint32 channel;
    uint32 channel_address;
    uint32 entry_address;
    uint32 result;
    sint32 count;
    sint32 remaining;

    FUNCTION_MARKER(0x800188E0, "SLUS_005.94");
    channel = r_s16(object_address + 0x30) + 1;
    if (channel >= 3)
        report_assertion(0x800ADAC4, 479);
    result = channel * 492;
    channel_address = 0x800B3F80 + result;
    count = r_s16(channel_address + 0x56);
    entry_address = r_u32(channel_address + 0x58);
    remaining = count;
    while (remaining > 0)
    {
        result = r_u32(entry_address);
        if (result == object_address)
        {
            --remaining;
            while (remaining > 0)
            {
                result = r_u32(entry_address + 4);
                --remaining;
                w_u32(entry_address, result);
                entry_address += 4;
            }
            w_u16(channel_address + 0x56, count - 1);
            return result;
        }
        --remaining;
        entry_address += 4;
    }
    return report_memory_error(0x800102AC, object_address, result);
}

uint32 graphics_release_auxiliary_buffer(uint32 object_address, uint32 incoming_result)
{
    uint32 buffer_address;
    uint32 result;

    FUNCTION_MARKER(0x8003401C, "SLUS_005.94");
    buffer_address = r_u32(object_address + 0x8C);
    if (!buffer_address)
        return incoming_result;
    result = free_heap2_block(buffer_address);
    w_u32(object_address + 0x8C, 0);
    return result;
}

uint32 graphics_destroy_object(uint32 object_address, uint32 incoming_result)
{
    uint32 result = incoming_result;
    uint32 mesh_address;
    sint32 count;

    FUNCTION_MARKER(0x800337A4, "SLUS_005.94");
    count = r_s16(object_address + 0x2E);
    mesh_address = object_address + 0x48;
    while (count > 0)
    {
        release_mesh_packets(mesh_address, 0);
        result = release_mesh_packets(mesh_address, 1);
        --count;
        mesh_address += 92;
    }
    graphics_release_auxiliary_buffer(object_address, result);
    return free_heap2_block(object_address);
}

uint32 get_frame_clock(void)
{
    FUNCTION_MARKER(0x8008E644, "SLUS_005.94");
    return r_u32(0x800A64A8);
}

uint32 set_subtitle_text(uint32 text_address, sint32 duration)
{
    FUNCTION_MARKER(0x8004BCE0, "SLUS_005.94");
    w_u16(0x800C01E2, duration);
    w_u8(0x800C01E0, 0);
    w_u32(0x800C0218, text_address);
    w_u8(0x800C01E1, duration < 10001 ? 0 : 2);
    return 2;
}

uint32 hide_subtitle(void)
{
    uint32 flags;

    FUNCTION_MARKER(0x8004BD24, "SLUS_005.94");
    flags = r_u8(0x800C01F2);
    w_u8(0x800C01E0, 0);
    flags &= 0x7F;
    w_u8(0x800C01F2, flags);
    return flags;
}

uint32 saved_game_checksum(uint32 bytes, XportMemoryRef data)
{
    uint32 checksum = 0xFFFFFFFF;
    uint32 offset = 0;
    uint32 value;
    uint32 bit;

    FUNCTION_MARKER(0x80021C1C, "SLUS_005.94");
    while (bytes)
    {
        if (data.kind == XPORT_MEMORY_REF_GUEST)
            value = r_u8(data.guest_address + offset);
        else
        {
            if (!data.host_pointer)
                abort();
            value = xport_load_u8((const uint8 *)data.host_pointer + offset);
        }
        ++offset;
        checksum ^= value;
        for (bit = 8; bit; --bit)
        {
            if (checksum & 1)
                checksum = (checksum >> 1) ^ 0xEDB88320;
            else
                checksum >>= 1;
        }
        --bytes;
    }
    return ~checksum;
}

uint32 write_game_save_payload(uint32 destination_address)
{
    uint32 counter;
    uint32 used_bytes = 0x100;
    uint32 bytes;

    FUNCTION_MARKER(0x8004F9A4, "SLUS_005.94");
    counter = r_u16(0x800B75C8);
    w_u16(0x800B75C8, counter + 1);
    for (;;)
    {
        bytes = serialize_game_state(destination_address);
        used_bytes += bytes;
        if ((sint32)(used_bytes + bytes) >= 0x2001)
            return 0;
        destination_address += bytes;
        (void)preserve_result(1);
    }
}

uint32 write_stage_history_to_save(uint32 destination_address)
{
    uint32 words[3];
    uint32 group;
    uint32 count;
    uint32 offset;
    uint32 index;
    uint32 address;
    uint32 lane;

    FUNCTION_MARKER(0x8002BCDC, "SLUS_005.94");
    for (group = 0; group < 2; ++group)
    {
        offset = group ? 12 : 0;
        count = group ? 1 : 3;
        for (index = 0; index < count; ++index)
        {
            address = 0x800B7FD0 + offset + (index << 2);
            (void)r_masked_u32(address, 15);
            words[index] = r_masked_u32(address, 15);
        }
        for (index = 0; index < count; ++index)
        {
            address = destination_address + offset + (index << 2);
            lane = (address + 3) & 3;
            w_masked_u32((address + 3) & 0xFFFFFFFC,
                words[index] >> ((3 - lane) << 3), (1u << (lane + 1)) - 1);
            lane = address & 3;
            w_masked_u32(address & 0xFFFFFFFC,
                words[index] << (lane << 3), (15u << lane) & 15);
        }
    }
    return words[0];
}

uint32 restore_stage_history(uint32 source_address)
{
    uint32 words[3];
    uint32 group;
    uint32 count;
    uint32 offset;
    uint32 index;
    uint32 address;
    uint32 lane;
    uint32 high;
    uint32 low;

    FUNCTION_MARKER(0x8002BD30, "SLUS_005.94");
    for (group = 0; group < 2; ++group)
    {
        offset = group ? 12 : 0;
        count = group ? 1 : 3;
        for (index = 0; index < count; ++index)
        {
            address = source_address + offset + (index << 2);
            lane = (address + 3) & 3;
            high = r_masked_u32((address + 3) & 0xFFFFFFFC,
                (1u << (lane + 1)) - 1) << ((3 - lane) << 3);
            lane = address & 3;
            low = r_masked_u32(address & 0xFFFFFFFC, (15u << lane) & 15) >> (lane << 3);
            words[index] = lane ? high | low : low;
        }
        for (index = 0; index < count; ++index)
        {
            address = 0x800B7FD0 + offset + (index << 2);
            w_masked_u32(address, words[index], 15);
            w_masked_u32(address, words[index], 15);
        }
    }
    return words[0];
}

uint32 serialize_game_state(uint32 destination_address)
{
    uint32 state;
    uint32 field_ce;
    uint32 field_d0;
    uint32 saves;
    uint32 name_bytes;
    uint32 bank;
    uint32 source_address;
    uint32 output_address;
    uint32 end_address;
    uint32 words[4];
    uint32 index;
    uint32 address;
    uint32 lane;
    uint32 tail;
    sint32 unaligned;

    FUNCTION_MARKER(0x80021C74, "SLUS_005.94");
    w_u32(destination_address + 8, 95);
    state = r_u32(0x800AE168);
    w_u32(destination_address + 12, 2048);
    w_u32(destination_address + 16, state);
    field_ce = r_u16(0x800B75CE);
    field_d0 = r_u16(0x800B75D0);
    saves = r_u16(0x800B75C8);
    w_u16(0x800B75D2, field_ce);
    w_u16(0x800B75D4, field_d0);
    w_u16(0x800B6CF8, saves);
    w_u16(0x800B6D02, field_ce);
    w_u16(0x800B6D04, field_d0);
    w_u32(destination_address + 20, 0);
    w_u32(destination_address + 24, 0);
    w_u32(destination_address + 28, 0);
    /* Establish the complete string span for the native strcpy boundary */
    name_bytes = 1;
    while (r_u8(0x800B7508 + name_bytes - 1))
        ++name_bytes;
    strcpy((char *)psx_addr(destination_address + 32, name_bytes),
        (const char *)psx_addr(0x800B7508, name_bytes));
    write_stage_history_to_save(destination_address + 48);
    for (bank = 0; bank < 3; ++bank)
    {
        if (bank == 0)
        {
            source_address = 0x800B6C48;
            output_address = destination_address + 64;
            end_address = 0x800B6CF8;
        }
        else if (bank == 1)
        {
            source_address = 0x800B6D08;
            output_address = destination_address + 254;
            end_address = 0x800B7508;
        }
        else
        {
            source_address = 0x800C02A8;
            output_address = destination_address + 2302;
            end_address = 0x800C03E8;
        }
        unaligned = (output_address & 3) != 0;
        do
        {
            for (index = 0; index < 4; ++index)
            {
                address = source_address + (index << 2);
                if (unaligned)
                {
                    (void)r_masked_u32(address, 15);
                    words[index] = r_masked_u32(address, 15);
                }
                else
                    words[index] = r_u32(address);
            }
            for (index = 0; index < 4; ++index)
            {
                address = output_address + (index << 2);
                if (unaligned)
                {
                    lane = (address + 3) & 3;
                    w_masked_u32((address + 3) & 0xFFFFFFFC,
                        words[index] >> ((3 - lane) << 3), (1u << (lane + 1)) - 1);
                    lane = address & 3;
                    w_masked_u32(address & 0xFFFFFFFC,
                        words[index] << (lane << 3), (15u << lane) & 15);
                }
                else
                    w_u32(address, words[index]);
            }
            source_address += 16;
            output_address += 16;
        } while (source_address != end_address);
        if (bank == 0)
        {
            for (index = 0; index < 3; ++index)
            {
                address = source_address + (index << 2);
                (void)r_masked_u32(address, 15);
                words[index] = r_masked_u32(address, 15);
            }
            tail = r_s16(source_address + 12);
            for (index = 0; index < 3; ++index)
            {
                address = output_address + (index << 2);
                lane = (address + 3) & 3;
                w_masked_u32((address + 3) & 0xFFFFFFFC,
                    words[index] >> ((3 - lane) << 3), (1u << (lane + 1)) - 1);
                lane = address & 3;
                w_masked_u32(address & 0xFFFFFFFC,
                    words[index] << (lane << 3), (15u << lane) & 15);
            }
            w_u16(output_address + 12, tail);
        }
    }
    w_u32(destination_address, 2624);
    state = saved_game_checksum(2616, xport_guest_ref(destination_address + 8));
    w_u32(destination_address + 4, state);
    return r_u32(destination_address);
}

uint32 restore_game_state(uint32 source_address)
{
    uint32 checksum;
    uint32 state;
    uint32 name_bytes;
    uint32 bank;
    uint32 input_address;
    uint32 output_address;
    uint32 end_address;
    uint32 words[4];
    uint32 index;
    uint32 address;
    uint32 lane;
    uint32 high;
    uint32 low;
    uint32 tail;
    sint32 unaligned;

    FUNCTION_MARKER(0x80021F68, "SLUS_005.94");
    if (r_u32(source_address + 8) != 95)
    {
        (void)preserve_result(95);
        w_u32(1, 0);
    }
    else if (r_u32(source_address + 12) != 2048)
    {
        (void)preserve_result(2048);
        w_u32(1, 0);
    }
    checksum = saved_game_checksum(2616, xport_guest_ref(source_address + 8));
    if (r_u32(source_address + 4) != checksum)
    {
        (void)preserve_result(checksum);
        return 0;
    }
    state = r_u32(source_address + 16);
    w_u32(0x800AE168, state);
    /* Establish the complete string span for the native strcpy boundary */
    name_bytes = 1;
    while (r_u8(source_address + 32 + name_bytes - 1))
        ++name_bytes;
    strcpy((char *)psx_addr(0x800B7508, name_bytes),
        (const char *)psx_addr(source_address + 32, name_bytes));
    restore_stage_history(source_address + 48);
    for (bank = 0; bank < 5; ++bank)
    {
        if (bank == 0 || bank == 2)
        {
            input_address = source_address + 64;
            end_address = source_address + 240;
            output_address = bank == 0 ? 0x800B6C48 : 0x800B7518;
        }
        else if (bank == 1 || bank == 3)
        {
            input_address = source_address + 254;
            end_address = source_address + 2302;
            output_address = bank == 1 ? 0x800B6D08 : 0x800B6448;
        }
        else
        {
            input_address = source_address + 2302;
            end_address = source_address + 2622;
            output_address = 0x800C02A8;
        }
        unaligned = (input_address & 3) != 0;
        do
        {
            for (index = 0; index < 4; ++index)
            {
                address = input_address + (index << 2);
                if (unaligned)
                {
                    lane = (address + 3) & 3;
                    high = r_masked_u32((address + 3) & 0xFFFFFFFC,
                        (1u << (lane + 1)) - 1) << ((3 - lane) << 3);
                    lane = address & 3;
                    low = r_masked_u32(address & 0xFFFFFFFC, (15u << lane) & 15) >> (lane << 3);
                    words[index] = high | low;
                }
                else
                    words[index] = r_u32(address);
            }
            for (index = 0; index < 4; ++index)
            {
                address = output_address + (index << 2);
                if (unaligned)
                {
                    w_masked_u32(address, words[index], 15);
                    w_masked_u32(address, words[index], 15);
                }
                else
                    w_u32(address, words[index]);
            }
            input_address += 16;
            output_address += 16;
        } while (input_address != end_address);
        if (bank == 0 || bank == 2)
        {
            for (index = 0; index < 3; ++index)
            {
                address = input_address + (index << 2);
                lane = (address + 3) & 3;
                high = r_masked_u32((address + 3) & 0xFFFFFFFC,
                    (1u << (lane + 1)) - 1) << ((3 - lane) << 3);
                lane = address & 3;
                low = r_masked_u32(address & 0xFFFFFFFC, (15u << lane) & 15) >> (lane << 3);
                words[index] = lane ? high | low : low;
            }
            tail = r_s16(input_address + 12);
            for (index = 0; index < 3; ++index)
            {
                address = output_address + (index << 2);
                w_masked_u32(address, words[index], 15);
                w_masked_u32(address, words[index], 15);
            }
            w_u16(output_address + 12, tail);
        }
    }
    return 1;
}

uint32 commit_backup_state_halfword(uint32 source_address)
{
    uint32 value;

    FUNCTION_MARKER(0x80021BF8, "SLUS_005.94");
    value = r_u16(source_address);
    w_u16(source_address - 0x8D0, value);
    return 0x800B7518;
}

void function_80016768(uint32 destination_address, uint32 bytes)
{
    uint32 leading;
    uint32 blocks;
    uint32 trailing;

    FUNCTION_MARKER(0x80016768, "SLUS_005.94");
    leading = destination_address & 3;
    bytes -= leading;
    while (leading != 0)
    {
        w_u8(destination_address, 0);
        --leading;
        ++destination_address;
    }
    blocks = bytes >> 4;
    while (blocks != 0)
    {
        w_u32(destination_address, 0);
        w_u32(destination_address + 4, 0);
        w_u32(destination_address + 8, 0);
        w_u32(destination_address + 12, 0);
        destination_address += 16;
        --blocks;
    }
    trailing = bytes & 15;
    while (trailing != 0)
    {
        w_u8(destination_address, 0);
        --trailing;
        ++destination_address;
    }
}

uint32 replace_character_object_resource(uint32 object_address, uint32 resource_hash);

uint32 initialize_character_object(uint32 object_address, uint32 resource_hash,
    uint32 flags, uint32 configuration)
{
    uint32 group;

    FUNCTION_MARKER(0x80036934, "SLUS_005.94");
    /* The existing caller supplies A3, which the original body never reads */
    (void)configuration;
    if (resource_hash == 0)
        (void)report_assertion(0x80010F88, 259);
    function_80016768(object_address, 36);
    group = r_u32(0x800AE130);
    w_u32(object_address + 4, flags);
    w_u32(object_address + 8, 0x8009FAD8);
    w_u16(object_address + 12, group);
    return replace_character_object_resource(object_address, resource_hash);
}

uint32 report_fatal_memory_error(uint32 format_address, uint32 value, uint32 incoming_result)
{
    uint32 result;

    FUNCTION_MARKER(0x80015A64, "SLUS_005.94");
    result = report_memory_error(format_address, value, incoming_result);
    w_u32(1, 0);
    return result;
}

uint32 graphics_enqueue_object(uint32 object_address)
{
    uint32 channel;
    uint32 channel_address;
    uint32 entries_address;
    sint32 count;
    sint32 capacity;

    FUNCTION_MARKER(0x80018834, "SLUS_005.94");
    channel = r_s16(object_address + 0x30) + 1;
    if (channel >= 3)
        (void)report_assertion(0x800ADAC4, 459);
    channel_address = 0x800B3F80 + channel * 492;
    count = r_s16(channel_address + 0x56);
    capacity = r_s16(channel_address + 0x54);
    if (count >= capacity)
        return 0xFFFFFFFF;
    entries_address = r_u32(channel_address + 0x58);
    w_u32(entries_address + ((uint32)count << 2), object_address);
    w_u16(channel_address + 0x56, count + 1);
    return 0;
}

uint32 graphics_create_object(uint32 resource_address, uint32 flags, uint32 channel)
{
    uint32 bytes;
    uint32 object_address;
    uint32 words[3];
    uint32 resource_word;
    uint32 mesh_resource_address;
    uint32 record_address;
    uint32 cursor;
    sint32 parent;
    sint32 count;
    sint32 offset;

    FUNCTION_MARKER(0x80033628, "SLUS_005.94");
    bytes = r_u32(resource_address + 4) * 92 + 72;
    mesh_resource_address = resource_address + 0x20;
    object_address = allocate_heap2_block(bytes);
    if (!object_address)
        return 0;
    function_80016768(object_address, bytes);
    words[0] = r_u32(0x8009FB84);
    words[1] = r_u32(0x8009FB88);
    words[2] = r_u32(0x8009FB8C);
    w_u32(object_address, words[0]);
    w_u32(object_address + 4, words[1]);
    w_u32(object_address + 8, words[2]);
    words[0] = r_u32(0x8009FB90);
    words[1] = r_u32(0x8009FB94);
    words[2] = r_u32(0x8009FB98);
    w_u32(object_address + 12, words[0]);
    w_u32(object_address + 16, words[1]);
    w_u32(object_address + 20, words[2]);
    words[0] = r_u32(0x8009FB9C);
    words[1] = r_u32(0x8009FBA0);
    w_u32(object_address + 24, words[0]);
    w_u32(object_address + 28, words[1]);
    w_u32(object_address + 0x24, resource_address);
    resource_word = r_u32(resource_address);
    w_u32(object_address + 0x28, flags);
    w_u16(object_address + 0x30, channel);
    w_u32(object_address + 0x34, 0x8009FAD8);
    w_u16(object_address + 0x2E, resource_word);
    count = r_s32(resource_address + 4);
    record_address = resource_address + 0x24;
    cursor = object_address + 0x9A;
    while (count > 0)
    {
        w_u32(cursor - 0x12, mesh_resource_address);
        parent = r_s32(record_address + 0x2C);
        w_u32(cursor - 0xA, parent < 0 ? 0 : object_address + (uint32)parent * 92 + 72);
        offset = mesh_primitive_offset(mesh_resource_address);
        w_u16(cursor - 2, offset);
        resource_word = r_u32(record_address);
        record_address += 0x58;
        mesh_resource_address += 0x58;
        --count;
        w_u16(cursor, resource_word);
        cursor += 0x5C;
    }
    return object_address;
}

uint32 replace_character_object_resource(uint32 object_address, uint32 resource_hash)
{
    uint32 old_object;
    uint32 resource_address;
    uint32 new_object;
    uint32 result;
    uint32 context;
    uint32 group;

    FUNCTION_MARKER(0x80036FBC, "SLUS_005.94");
    if (!resource_hash)
        (void)report_assertion(0x80010F88, 524);
    old_object = r_u32(object_address);
    resource_address = find_resource_buffer(resource_key(resource_hash, 107));
    if (!resource_address)
        (void)report_fatal_memory_error(0x80010F94, resource_hash, 0);
    new_object = graphics_create_object(resource_address, r_u32(object_address + 4), 0);
    if (!new_object)
    {
        (void)report_memory_error(0x80010FAC, resource_hash, 0);
        return 0xFFFFFFFF;
    }
    if (old_object)
    {
        result = graphics_dequeue_object(old_object);
        (void)graphics_destroy_object(old_object, result);
    }
    context = r_u32(object_address + 8);
    w_u32(object_address, new_object);
    w_u32(new_object + 0x34, context);
    group = r_u16(object_address + 12);
    w_u16(new_object + 0x2C, group);
    (void)graphics_enqueue_object(new_object);
    return 0;
}

sint32 load_sight_actor(uint32 actor_address, uint32 name_hash, uint32 position_address,
    sint16 parameter, uint32 configuration);

uint32 create_sight_actor(uint32 name_hash, uint32 group_hash, uint32 position_address,
    sint16 parameter, uint32 configuration)
{
    uint32 current_group;
    uint32 actor_address;
    uint32 count;

    FUNCTION_MARKER(0x8007430C, "SLUS_005.94");
    current_group = r_u32(0x800A1D54);
    if (current_group != 0xFFFFFFFF && current_group != group_hash)
        return 0;
    actor_address = actor_new(7, 92);
    if (!actor_address)
        return 0;
    actor_set_named(actor_address, 0x80073AE0, 0x80073FEC, 0x80012F34);
    w_u32(actor_address + 0x54, 0);
    if (load_sight_actor(actor_address, name_hash, position_address, parameter, configuration) < 0)
    {
        (void)request_actor_destruction(actor_address);
        return 0;
    }
    count = r_u32(0x800A1D50);
    w_u32(0x800A1D54, group_hash);
    w_u32(0x800A1D50, count + 1);
    return actor_address;
}

uint32 invert_camera_vertical_buttons(XportMemoryRef buttons)
{
    uint32 result;
    uint32 original;
    uint32 cleared;
    uint8 *local = (uint8 *)buttons.host_pointer;
    sint32 guest = buttons.kind == XPORT_MEMORY_REF_GUEST;

    FUNCTION_MARKER(0x80052350, "SLUS_005.94");
    result = r_u16(0x800B751C) & 0x1000;
    if (!result)
        return result;
    result = r_u32(0x800ADB44) & 0x40000000;
    if (result)
        return result;
    original = guest ? r_u16(buttons.guest_address) : xport_load_le16(local);
    cleared = original & 0xAFFF;
    if (guest)
        w_u16(buttons.guest_address, cleared);
    else
        xport_store_le16(local, cleared);
    if (original & 0x1000)
    {
        if (guest)
            w_u16(buttons.guest_address, cleared | 0x4000);
        else
            xport_store_le16(local, cleared | 0x4000);
    }
    result = original & 0x4000;
    if (result)
    {
        result = (guest ? r_u16(buttons.guest_address) : xport_load_le16(local)) | 0x1000;
        if (guest)
            w_u16(buttons.guest_address, result);
        else
            xport_store_le16(local, result);
    }
    return result;
}

sint32 picture_camera_zoom_limit(uint32 actor_address);

uint32 update_picture_camera_input(uint32 actor_address)
{
    uint32 first_pad;
    uint32 second_pad;
    uint8 buttons[4];
    uint32 held;
    uint32 pressed;
    uint32 parent;
    uint32 object;
    uint32 camera;
    uint32 origin_word;
    uint32 result;
    uint32 flags;
    uint32 pause;
    uint32 sight;
    sint32 zoom;
    sint32 maximum_zoom = 3200;
    sint32 distance;
    sint32 pitch;
    sint32 yaw;
    sint32 lower;
    sint32 upper;
    sint32 bound;
    sint32 step;
    sint32 origin;

    FUNCTION_MARKER(0x80066840, "SLUS_005.94");
    first_pad = r_u32(actor_address + 0x50);
    second_pad = r_u32(actor_address + 0x50);
    held = r_u16(first_pad);
    pressed = r_u16(second_pad + 2);
    xport_store_le16(buttons, held);
    xport_store_le16(buttons + 2, pressed);
    (void)invert_camera_vertical_buttons(xport_host_ref(buttons));
    (void)invert_camera_vertical_buttons(xport_host_ref(buttons + 2));
    held = xport_load_le16(buttons);
    pressed = xport_load_le16(buttons + 2);
    if (r_u32(0x800AE0A8))
        held = pressed = 0;
    parent = r_u32(0x800AE1A0);
    object = r_u32(parent);
    if ((r_u32(object + 0x28) & 0x80) == 0)
        held = pressed = 0;
    if (r_s16(0x800B9F7A) != 1 || (r_u32(0x800B9F70) & 0x100))
        held = pressed = 0;
    if (r_u32(0x800A1D54) != 0xEEE9)
        held = pressed = 0;
    if (r_u32(0x800AE1D0) & 0x20000000)
        held = pressed = 0;
    camera = r_u32(0x800AE174);
    zoom = r_s16(0x800B9F78);
    if (camera)
    {
        pitch = r_s16(actor_address + 0x5C);
        bound = r_s16(0x800AE35C);
        if (pitch < bound)
            pitch = bound;
        else
        {
            bound = r_s16(0x800AE354);
            if (bound < pitch)
                pitch = bound;
        }
        w_u16(actor_address + 0x5C, pitch);
    }
    if (held & 0xF000)
    {
        pitch = r_s16(actor_address + 0x5C);
        yaw = r_s16(actor_address + 0x5E);
        camera = r_u32(0x800AE174);
        (void)r_masked_u32(actor_address + 0x54, 15);
        origin_word = r_masked_u32(actor_address + 0x54, 15);
        (void)r_masked_u32(actor_address + 0x58, 15);
        (void)r_masked_u32(actor_address + 0x58, 15);
        origin = camera ? r_s16(camera + 0x4C) : (sint16)origin_word;
        step = zoom < 1024 ? 16 : (zoom < 2048 ? 4 : 1);
        lower = origin - 512;
        upper = origin + 512;
        if (r_u32(0x800AE174))
        {
            bound = r_s16(0x800AE35C);
            if (lower < bound)
                lower = bound;
            bound = r_s16(0x800AE354);
            if (bound < upper)
                upper = bound;
        }
        if (held & 0x5000)
            pitch += (held & 0x1000) ? -step : step;
        if (pitch < lower)
            pitch = lower;
        if (upper < pitch)
            pitch = upper;
        if (held & 0xA000)
        {
            yaw += (held & 0x2000) ? -step : step;
            yaw &= 0xFFF;
        }
        w_u16(actor_address + 0x5C, pitch);
        w_u16(actor_address + 0x5E, yaw);
    }
    if (held & 0xF060)
    {
        distance = picture_camera_zoom_limit(actor_address);
        if (distance < maximum_zoom)
            maximum_zoom = distance;
        if (distance < 320)
            maximum_zoom = 320;
        if (maximum_zoom < zoom)
            zoom = maximum_zoom;
    }
    if ((held & 0x60) && (((held & 0x20) && zoom != maximum_zoom)
        || ((held & 0x40) && zoom != 320)))
    {
        if ((held & 0x20) && zoom != maximum_zoom)
        {
            zoom += zoom / 32;
            if (zoom >= maximum_zoom)
                zoom = maximum_zoom;
        }
        else if ((held & 0x40) && zoom != 320)
        {
            zoom -= zoom / 32;
            if (zoom < 321)
                zoom = 320;
        }
        if (!r_u32(0x800AE0A8))
        {
            if ((r_u32(actor_address + 0x68) & 3) == 0)
                (void)function_8003483c(0, 63, 0x24);
            w_u32(actor_address + 0x68, r_u32(actor_address + 0x68) + 1);
        }
    }
    result = pressed & 0x80;
    if (result)
    {
        if (r_u32(0x800ADB44) & 0x20)
            result = function_8003483c(0, 63, 0x23);
        else
        {
            w_u32(actor_address + 0x70, 1);
            (void)initialize_picture_transform_table();
            flags = r_u32(0x800ADB44);
            pause = r_u32(0x800AE0A8);
            w_u32(actor_address + 0x64, 0);
            w_u32(actor_address + 0x68, 0);
            w_u32(0x800ADB44, flags | 0x400);
            result = pause | 4;
            if ((pause & 1) == 0)
                w_u32(0x800AE0A8, result);
            sight = r_u32(actor_address + 0x90);
            if (sight)
                result = request_actor_destruction(sight);
        }
    }
    w_u16(0x800B9F78, zoom);
    return result;
}

uint32 point_visibility_test(uint32 point_address)
{
    uint32 first;
    uint32 second;
    uint32 third;
    uint32 screen;
    uint32 depth;
    sint32 x;
    sint32 y;

    FUNCTION_MARKER(0x8001CBF8, "SLUS_005.94");
    first = r_u32(0x800B417C);
    second = r_u32(0x800B4180);
    xport_gte_write_control(0, first);
    xport_gte_write_control(1, second);
    first = r_u32(0x800B4184);
    second = r_u32(0x800B4188);
    third = r_u32(0x800B418C);
    xport_gte_write_control(2, first);
    xport_gte_write_control(3, second);
    xport_gte_write_control(4, third);
    first = r_u32(0x800B4190);
    second = r_u32(0x800B4194);
    xport_gte_write_control(5, first);
    third = r_u32(0x800B4198);
    xport_gte_write_control(6, second);
    xport_gte_write_control(7, third);
    xport_gte_write_data(0, r_u32(point_address));
    xport_gte_write_data(1, r_u32(point_address + 4));
    xport_gte_execute(0x180001);
    screen = xport_gte_read_data(14);
    depth = xport_gte_read_data(19);
    if (!depth)
        return 0;
    x = (sint16)screen;
    if ((uint32)(x + 192) >= 385)
        return 0;
    y = (sint16)(screen >> 16);
    return (uint32)(y + 152) < 305;
}

void set_transform_matrix(XportMemoryRef matrix)
{
    const uint8 *local = (const uint8 *)matrix.host_pointer;
    sint32 guest = matrix.kind == XPORT_MEMORY_REF_GUEST;
    uint32 first;
    uint32 second;
    uint32 third;

    FUNCTION_MARKER(0x8001C6A8, "SLUS_005.94");
    if (guest)
        first = r_u32(matrix.guest_address);
    else
        memcpy(&first, local, sizeof(first));
    if (guest)
        second = r_u32(matrix.guest_address + 4);
    else
        memcpy(&second, local + 4, sizeof(second));
    xport_gte_write_control(0, first);
    xport_gte_write_control(1, second);
    if (guest)
        first = r_u32(matrix.guest_address + 8);
    else
        memcpy(&first, local + 8, sizeof(first));
    if (guest)
        second = r_u32(matrix.guest_address + 12);
    else
        memcpy(&second, local + 12, sizeof(second));
    if (guest)
        third = r_u32(matrix.guest_address + 16);
    else
        memcpy(&third, local + 16, sizeof(third));
    xport_gte_write_control(2, first);
    xport_gte_write_control(3, second);
    xport_gte_write_control(4, third);
    if (guest)
        first = r_u32(matrix.guest_address + 20);
    else
        memcpy(&first, local + 20, sizeof(first));
    if (guest)
        second = r_u32(matrix.guest_address + 24);
    else
        memcpy(&second, local + 24, sizeof(second));
    xport_gte_write_control(5, first);
    if (guest)
        third = r_u32(matrix.guest_address + 28);
    else
        memcpy(&third, local + 28, sizeof(third));
    xport_gte_write_control(6, second);
    xport_gte_write_control(7, third);
}

void transform_short_vectors(XportMemoryRef input, XportMemoryRef output, uint32 count)
{
    const uint8 *local_input = (const uint8 *)input.host_pointer;
    sint32 guest_input = input.kind == XPORT_MEMORY_REF_GUEST;
    uint8 *local = (uint8 *)output.host_pointer;
    sint32 guest = output.kind == XPORT_MEMORY_REF_GUEST;
    uint32 first;
    uint32 second;
    uint32 third;
    uint16 component;

    FUNCTION_MARKER(0x8001C8B4, "SLUS_005.94");
    --count;
    if ((sint32)count < 0)
        return;
    do
    {
        if (guest_input)
            first = r_u32(input.guest_address);
        else
            memcpy(&first, local_input, sizeof(first));
        xport_gte_write_data(0, first);
        if (guest_input)
            second = r_u32(input.guest_address + 4);
        else
            memcpy(&second, local_input + 4, sizeof(second));
        xport_gte_write_data(1, second);
        xport_gte_execute(0x480012);
        first = xport_gte_read_data(9);
        second = xport_gte_read_data(10);
        third = xport_gte_read_data(11);
        if (guest)
        {
            w_u16(output.guest_address, first);
            w_u16(output.guest_address + 2, second);
            w_u16(output.guest_address + 4, third);
        }
        else
        {
            component = (uint16)first;
            memcpy(local, &component, sizeof(component));
            component = (uint16)second;
            memcpy(local + 2, &component, sizeof(component));
            component = (uint16)third;
            memcpy(local + 4, &component, sizeof(component));
        }
        if (guest_input)
            input.guest_address += 8;
        else
            local_input += 8;
        --count;
        if (guest)
            output.guest_address += 8;
        else
            local += 8;
    } while ((sint32)count >= 0);
}

uint32 subtract_short_vectors(XportMemoryRef first, XportMemoryRef second, XportMemoryRef output)
{
    const uint8 *local_first = (const uint8 *)first.host_pointer;
    const uint8 *local_second = (const uint8 *)second.host_pointer;
    uint8 *local_output = (uint8 *)output.host_pointer;
    uint32 left;
    uint32 right;
    uint32 result;
    uint32 offset;
    uint16 component;

    FUNCTION_MARKER(0x80017350, "SLUS_005.94");
    for (offset = 0; offset < 6; offset += 2)
    {
        if (first.kind == XPORT_MEMORY_REF_GUEST)
            left = r_u16(first.guest_address + offset);
        else
        {
            memcpy(&component, local_first + offset, sizeof(component));
            left = component;
        }
        if (second.kind == XPORT_MEMORY_REF_GUEST)
            right = r_u16(second.guest_address + offset);
        else
        {
            memcpy(&component, local_second + offset, sizeof(component));
            right = component;
        }
        result = left - right;
        if (output.kind == XPORT_MEMORY_REF_GUEST)
            w_u16(output.guest_address + offset, result);
        else
        {
            component = (uint16)result;
            memcpy(local_output + offset, &component, sizeof(component));
        }
    }
    return result;
}

uint32 short_vector_length(XportMemoryRef vector)
{
    const uint8 *local = (const uint8 *)vector.host_pointer;
    sint32 guest = vector.kind == XPORT_MEMORY_REF_GUEST;
    VECTOR components;
    uint32 sum;

    FUNCTION_MARKER(0x80017390, "SLUS_005.94");
    components.vx = guest ? r_s16(vector.guest_address) : (sint16)xport_load_le16(local);
    components.vy = guest ? r_s16(vector.guest_address + 2) : (sint16)xport_load_le16(local + 2);
    components.vz = guest ? r_s16(vector.guest_address + 4) : (sint16)xport_load_le16(local + 4);
    (void)Square0(&components, &components);
    sum = (uint32)components.vx + (uint32)components.vy + (uint32)components.vz;
    return SquareRoot0((sint32)sum);
}

uint32 read_collision_point(XportMemoryRef output)
{
    uint8 *local = (uint8 *)output.host_pointer;
    uint32 index;
    uint32 source_offset;
    uint32 result;

    FUNCTION_MARKER(0x80029DB0, "SLUS_005.94");
    for (index = 0; index < 3; ++index)
    {
        source_offset = index == 0 ? 0x54 : (index == 1 ? 0x58 : 0x56);
        result = r_u16(0x1F800000 + source_offset);
        if (output.kind == XPORT_MEMORY_REF_GUEST)
            w_u16(output.guest_address + index * 2, result);
        else
            xport_store_le16(local + index * 2, result);
    }
    return result;
}
