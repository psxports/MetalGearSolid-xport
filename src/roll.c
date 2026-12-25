#include "roll.h"
#include "psx.h"
#include "psx_gpu.h"
#include "psx_stream.h"
#include "psx_spu.h"
#include <string.h>
#include <stdlib.h>

/* Native asset adapter for the reviewed original movie directory records */
const ROLL_MOVIE_SOURCE *roll_resolve_movie_source(uint32 descriptor_address)
{
    static const ROLL_MOVIE_SOURCE sources[] = {
        {0x97ED, 414, 263309, "DATA/1/MGS/MOVIES/97ED.VIDEO.STR", "DATA/1/MGS/MOVIES/97ED.DAT", "DATA/1/MGS/MOVIES/97ED.STR"},
        {0x6137, 390, 268486, "DATA/1/MGS/MOVIES/6137.VIDEO.STR", "DATA/1/MGS/MOVIES/6137.DAT", "DATA/1/MGS/MOVIES/6137.STR"},
        {0x38D0, 784, 272391, "DATA/1/MGS/MOVIES/38D0.VIDEO.STR", "DATA/1/MGS/MOVIES/38D0.DAT", "DATA/1/MGS/MOVIES/38D0.STR"},
        {0x2302, 627, 280232, "DATA/1/MGS/MOVIES/2302.VIDEO.STR", "DATA/1/MGS/MOVIES/2302.DAT", "DATA/1/MGS/MOVIES/2302.STR"},
        {0xE80C, 482, 228307, "DATA/2/MGS/MOVIES/E80C.VIDEO.STR", "DATA/2/MGS/MOVIES/E80C.DAT", "DATA/2/MGS/MOVIES/E80C.STR"},
        {0x9CD7, 1112, 233140, "DATA/2/MGS/MOVIES/9CD7.VIDEO.STR", "DATA/2/MGS/MOVIES/9CD7.DAT", "DATA/2/MGS/MOVIES/9CD7.STR"},
        {0xEE52, 241, 244261, "DATA/2/MGS/MOVIES/EE52.VIDEO.STR", "DATA/2/MGS/MOVIES/EE52.DAT", "DATA/2/MGS/MOVIES/EE52.STR"},
        {0x22B4, 5100, 246686, "DATA/2/MGS/MOVIES/22B4.STR", NULL, "DATA/2/MGS/MOVIES/22B4.STR"}
    };
    uint32 movie_id;
    uint32 frames;
    uint32 position;
    uint32 index;

    if (!descriptor_address)
        return NULL;
    movie_id = r_u16(descriptor_address);
    frames = r_u16(descriptor_address + 2);
    position = r_u32(descriptor_address + 4);
    for (index = 0; index < sizeof(sources) / sizeof(sources[0]); ++index)
    {
        if (sources[index].movie_id == movie_id && sources[index].frames == frames && sources[index].original_position == position)
            return &sources[index];
    }
    return NULL;
}

/* Keep control data in the original heap and owner field */
sint32 roll_load_movie_control(uint32 actor_address, const ROLL_MOVIE_SOURCE *source)
{
    uint8 payload[2016];
    uint8 extra;
    FILE *file;
    size_t bytes;
    sint32 failed;
    sint32 initial_offset;
    uint32 auxiliary_offset;
    uint32 buffer_address;
    uint32 record_address;
    uint32 record_offset;
    uint32 text_end;
    uint32 next;
    uint32 clock;

    if (!source)
        return 0;
    if (!source->control_path)
        return 1;
    if (r_u32(actor_address + 0x48))
        return 0;
    file = xport_fopen(source->control_path, "rb");
    if (!file)
        return 0;
    bytes = xport_fread(payload, 1, sizeof(payload), file);
    failed = bytes != sizeof(payload);
    if (!failed && xport_fread(&extra, 1, 1, file) != 0)
        failed = 1;
    if (ferror(file))
        failed = 1;
    if (fclose(file) != 0)
        failed = 1;
    if (failed)
        return 0;
    initial_offset = (sint16)xport_load_le16(payload + 10);
    auxiliary_offset = xport_load_le32(payload + 12);
    if (initial_offset < 0 || initial_offset > (sint32)sizeof(payload) - 12 || auxiliary_offset >= sizeof(payload))
        return 0;
    record_offset = (uint32)initial_offset;
    if ((record_offset & 3) != 0)
        return 0;
    if (xport_load_le32(payload + record_offset) || xport_load_le32(payload + record_offset + 4) || xport_load_le32(payload + record_offset + 8))
    {
        for (;;)
        {
            if (record_offset > sizeof(payload) - 16)
                return 0;
            for (text_end = record_offset + 16; text_end < sizeof(payload) && payload[text_end]; ++text_end)
            {
            }
            if (text_end == sizeof(payload))
                return 0;
            next = xport_load_le32(payload + record_offset);
            if (!next)
                break;
            if ((next & 3) != 0 || next > sizeof(payload) - record_offset - 16 || text_end >= record_offset + next)
                return 0;
            record_offset += next;
        }
    }
    buffer_address = allocate_heap_block_with_owner(0, sizeof(payload), actor_address + 0x48);
    if (!buffer_address)
        return 0;
    if (!xport_guest_copy(xport_guest_ref(buffer_address), xport_host_ref(payload), sizeof(payload)))
    {
        free_heap_block(0, buffer_address);
        w_u32(actor_address + 0x48, 0);
        return 0;
    }
    record_address = buffer_address + (uint32)r_s16(buffer_address + 10);
    if (!r_u32(record_address) && !r_u32(record_address + 4) && !r_u32(record_address + 8))
        record_address = 0;
    w_u32(actor_address + 0x4C, record_address);
    w_u32(actor_address + 0x50, 0);
    auxiliary_offset = r_u32(buffer_address + 12);
    font_set_bank(3, buffer_address + auxiliary_offset);
    clock = get_frame_clock();
    w_u32(actor_address + 0x30, clock);
    return 1;
}

/* Game subtitle events retained for the native fullscreen presentation hooks */
void roll_update_movie_subtitle(uint32 actor_address)
{
    uint32 clock;
    uint32 elapsed;
    uint32 record_address;
    uint32 ending;
    uint32 start;
    uint32 duration;
    uint32 next;
    sint32 subtitle_time;

    clock = get_frame_clock();
    elapsed = (clock - r_u32(actor_address + 0x30)) * 105;
    subtitle_time = (sint32)elapsed / 256;
    record_address = r_u32(actor_address + 0x4C);
    if (!record_address)
        return;
    ending = r_u32(actor_address + 0x50);
    if (!ending)
    {
        if (subtitle_time >= r_s32(record_address + 4))
        {
            set_subtitle_text(record_address + 16, 0);
            start = r_u32(record_address + 4);
            duration = r_u32(record_address + 8);
            w_u32(actor_address + 0x50, start + duration);
        }
    }
    else if (subtitle_time >= (sint32)ending)
    {
        hide_subtitle();
        w_u32(actor_address + 0x50, 0);
        next = r_u32(record_address);
        record_address = next ? record_address + next : 0;
        w_u32(actor_address + 0x4C, record_address);
    }
}

/* Adapt the original five-bit movie image and subtractive shade to RGB24 */
sint32 roll_compose_movie_strip(uint8 *rgb, uint32 rows, uint32 shade)
{
    uint32 index;
    uint32 component;
    uint32 subtraction;

    if (!rgb || rows > 256)
        return 0;
    if ((sint32)shade >= 256)
        shade = 255;
    if ((sint32)shade < 0)
        shade = 0;
    subtraction = shade >> 3;
    for (index = 0; index < rows * 48; ++index)
    {
        component = ((uint32)rgb[index] + 4) >> 3;
        if (component > 31)
            component = 31;
        component = component > subtraction ? component - subtraction : 0;
        rgb[index] = (uint8)((component << 3) | (component >> 2));
    }
    return 1;
}

/* Borrow an owned guest packet arena while retaining the original font phase */
sint32 roll_prepare_movie_subtitle_frame(uint32 packet_storage, uint32 *position, uint32 *size, sint32 *visible)
{
    uint32 cursor_address;
    uint32 end_address;
    uint32 saved_descriptor;
    uint32 mode;
    uint32 flags;

    if (!packet_storage || !position || !size || !visible)
        return 0;
    *visible = 0;
    *position = 0;
    *size = 0;
    flags = r_u8(0x800BFAD0 + 0x2B) & 0xFE;
    if (!flags && r_u8(0x800C01E0) == 1)
    {
        mode = r_u8(0x800C01E1);
        if (r_s16(0x800C01E2) == -1)
            return 0;
        if (mode || !(r_u16(0x800B751C) & 0x4000))
        {
            *position = r_u32(0x800C01E4);
            *size = r_u32(0x800C01E8);
            *visible = 1;
        }
    }
    cursor_address = packet_storage + 12;
    end_address = cursor_address + 8192;
    w_u32(packet_storage, cursor_address);
    w_u32(packet_storage + 4, packet_storage + 8);
    w_u32(packet_storage + 8, 0x00FFFFFF);
    saved_descriptor = r_u32(0x800BFAD0 + 0x20);
    w_u32(0x800BFAD0 + 0x20, packet_storage);
    update_subtitle_packets(0x800BFAD0, packet_storage + 8);
    w_u32(0x800BFAD0 + 0x20, saved_descriptor);
    cursor_address = r_u32(packet_storage);
    return cursor_address >= packet_storage + 12 && cursor_address <= end_address;
}

/* Render the real UI packets inside the FMV-owned page before RGB24 upload */
static sint32 roll_render_movie_packet_frame(ROLL_MOVIE_PRESENTATION *context, uint8 *last_strip)
{
    GpuRasterState previous;
    PSX_RECT rectangle;
    uint32 drawing[7];
    uint32 restore[7];
    uint32 page_y;
    uint32 index;
    uint32 pixel;
    uint32 channel;
    uint32 component;
    uint32 row;
    sint32 result = 0;

    if (!context || !context->frame_rgb || !context->frame_pixels || !last_strip || context->next_page > 1 || !gpu_get_raster())
        return 0;
    page_y = context->next_page * 224;
    for (index = 0; index < 320 * 224; ++index)
    {
        pixel = (uint32)(context->frame_rgb[index * 3] >> 3);
        pixel |= (uint32)(context->frame_rgb[index * 3 + 1] >> 3) << 5;
        pixel |= (uint32)(context->frame_rgb[index * 3 + 2] >> 3) << 10;
        xport_store_le16((uint8 *)context->frame_pixels + index * 2, pixel);
    }
    rectangle.x = 0;
    rectangle.y = (sint16)page_y;
    rectangle.w = 320;
    rectangle.h = 224;
    DrawSync(0);
    gpu_export_raster(&previous);
    restore[0] = 0x06000000;
    restore[1] = 0xE1000000 | previous.draw_mode | (previous.draw_flags & 0x600);
    restore[2] = 0xE2000000 | previous.texture_window;
    restore[3] = 0xE3000000 | previous.area[0] | (previous.area[1] << 10);
    restore[4] = 0xE4000000 | previous.area[2] | (previous.area[3] << 10);
    restore[5] = 0xE5000000 | ((uint32)previous.offset[0] & 0x7FF) | (((uint32)previous.offset[1] & 0x7FF) << 11);
    restore[6] = 0xE6000000 | ((previous.draw_flags >> 11) & 3);
    if (LoadImagePSX(&rectangle, context->frame_pixels) < 0)
        goto restore_state;
    drawing[0] = 0x06000000;
    drawing[1] = 0xE100041F;
    drawing[2] = 0xE2000000;
    drawing[3] = 0xE3000000 | (page_y << 10);
    drawing[4] = 0xE4000000 | 319 | ((page_y + 223) << 10);
    drawing[5] = 0xE5000000 | (page_y << 11);
    drawing[6] = 0xE6000000;
    DrawPrim(drawing);
    DrawOTag((uint32 *)psx_addr(context->packet_storage + 8, 4));
    DrawSync(0);
    if (StoreImage(&rectangle, context->frame_pixels) < 0)
        goto restore_state;
    for (index = 0; index < 320 * 224; ++index)
    {
        pixel = xport_load_le16((uint8 *)context->frame_pixels + index * 2);
        for (channel = 0; channel < 3; ++channel)
        {
            component = (pixel >> (channel * 5)) & 31;
            context->frame_rgb[index * 3 + channel] = (uint8)((component << 3) | (component >> 2));
        }
    }
    rectangle.w = 480;
    if (LoadImagePSX(&rectangle, (uint32 *)context->frame_rgb) < 0)
        goto restore_state;
    for (row = 0; row < 200; ++row)
        memcpy(last_strip + row * 48, context->frame_rgb + ((row + 24) * 320 + 304) * 3, 48);
    result = 1;
restore_state:
    DrawPrim(restore);
    DrawSync(0);
    return result;
}

static uint32 roll_movie_shade_level(uint32 actor_address)
{
    sint32 start;
    sint32 current;
    sint32 end;
    uint32 descriptor;
    uint32 numerator;
    uint32 denominator;
    uint32 quotient;

    start = r_s16(actor_address + 0x40);
    current = r_s16(actor_address + 0x3E);
    if (current < start)
    {
        numerator = (uint32)(start - current) * 255;
        denominator = (uint32)start;
    }
    else
    {
        end = r_s16(actor_address + 0x42);
        if (current <= end)
            return 0;
        descriptor = r_u32(actor_address + 0x20);
        denominator = r_u16(descriptor + 2) - 1 - (uint32)end;
        numerator = (uint32)(current - end) * 255;
    }
    if (!denominator)
    {
        quotient = (sint32)numerator < 0 ? 1 : 0xFFFFFFFF;
        trap(7);
        return quotient;
    }
    if (denominator == 0xFFFFFFFF && numerator == 0x80000000)
    {
        trap(6);
        return 0x80000000;
    }
    return (uint32)((sint32)numerator / (sint32)denominator);
}

static sint32 roll_movie_presentation_frame(void *user, uint32 number)
{
    ROLL_MOVIE_PRESENTATION *context = (ROLL_MOVIE_PRESENTATION *)user;

    if (!context || !context->frame_rgb || !context->frame_pixels || context->uploading || number != context->number + 1 || number > context->frame_count - 2)
        return 0;
    w_u32(0x800A64A8, (uint32)VSync(-1));
    if (!roll_prepare_movie_subtitle_frame(context->packet_storage, &context->position, &context->size, &context->visible))
        return 0;
    w_u16(context->actor_address + 0x3E, number + 1);
    roll_update_movie_subtitle(context->actor_address);
    context->shade = roll_movie_shade_level(context->actor_address);
    context->number = number;
    memset(context->frame_rgb, 0, 320 * 224 * 3);
    context->next_word_x = 0;
    context->uploading = 1;
    return 1;
}

static sint32 roll_movie_presentation_strip(void *user, uint32 word_x, uint8 *rgb, uint32 rows)
{
    ROLL_MOVIE_PRESENTATION *context = (ROLL_MOVIE_PRESENTATION *)user;
    uint32 row;
    uint32 pixel_x;

    if (!context || !context->frame_rgb || !context->uploading || rows != 200 || word_x != context->next_word_x || word_x > 456)
        return 0;
    if (!roll_compose_movie_strip(rgb, 160, context->shade))
        return 0;
    pixel_x = word_x / 3 * 2;
    for (row = 0; row < 160; ++row)
        memcpy(context->frame_rgb + ((row + 24) * 320 + pixel_x) * 3, rgb + row * 48, 48);
    if (word_x == 456)
    {
        if (!roll_render_movie_packet_frame(context, rgb))
            return 0;
        context->next_page ^= 1;
        context->next_word_x = 0;
        context->uploading = 0;
    }
    else
    {
        context->next_word_x += 24;
    }
    return 1;
}

/* Preserve the captured master state through the existing public SPU API */
static void roll_apply_movie_sound(const ROLL_MOVIE_PRESENTATION *context, sint32 playing)
{
    SpuCommonAttr sound = {0};

    sound.mask = SPU_COMMON_MVOLL | SPU_COMMON_MVOLR | SPU_COMMON_MVOLMODEL | SPU_COMMON_MVOLMODER | SPU_COMMON_CDREV;
    sound.mvol.left = context->master_volume[0];
    sound.mvol.right = context->master_volume[1];
    sound.mvolmode.left = context->master_mode[0];
    sound.mvolmode.right = context->master_mode[1];
    sound.cd.reverb = context->cd_reverb;
    if (playing)
    {
        sound.mask |= SPU_COMMON_CDVOLL | SPU_COMMON_CDVOLR | SPU_COMMON_CDMIX;
        sound.cd.volume.left = 0x7FFF;
        sound.cd.volume.right = 0x7FFF;
        sound.cd.mix = SPU_ON;
    }
    SpuSetCommonAttr(&sound);
}

static sint32 roll_movie_presentation_tick(void *user)
{
    ROLL_MOVIE_PRESENTATION *context = (ROLL_MOVIE_PRESENTATION *)user;
    uint32 buttons;

    if (!context)
        return 0;
    if (!context->audio_applied)
    {
        roll_apply_movie_sound(context, 1);
        context->audio_applied = 1;
    }
    w_u32(0x800A64A8, (uint32)VSync(-1));
    buttons = xport_input_read(0) & 0xFFFF;
    if (!buttons)
        buttons = xport_input_read(1) & 0xFFFF;
    if (buttons & 0x40)
    {
        context->interrupted = 1;
        return 0;
    }
    return 1;
}

/* Bind only the reviewed source geometry and existing shared playback hooks */
sint32 roll_bind_movie_presentation(ROLL_MOVIE_PRESENTATION *context, XportFmvPresentation *presentation, uint32 actor_address, uint32 packet_storage, const ROLL_MOVIE_SOURCE *source)
{
    DISPENV display;
    SpuCommonAttr sound = {0};
    uint32 channel;
    uint32 raw;

    if (!context || !presentation || !actor_address || !packet_storage || !source || source->frames < 3 || source->frames > 65535)
        return 0;
    if (!gpu_get_display_env(&display) || display.screen.w < 0 || display.screen.h < 0)
        return 0;
    memset(context, 0, sizeof(*context));
    memset(presentation, 0, sizeof(*presentation));
    sound.mask = SPU_COMMON_MVOLL | SPU_COMMON_MVOLR | SPU_COMMON_CDREV;
    SpuGetCommonAttr(&sound);
    for (channel = 0; channel < 2; ++channel)
    {
        raw = (uint16)(channel ? sound.mvol.right : sound.mvol.left);
        if (raw & 0x8000)
        {
            if ((raw & 0x0F80) || (raw >> 12) == 15)
                return 0;
            context->master_volume[channel] = (sint16)(raw & 0x7F);
            context->master_mode[channel] = (sint16)((raw >> 12) - 7);
        }
        else
        {
            context->master_volume[channel] = (sint16)raw;
            context->master_mode[channel] = 0;
        }
    }
    context->cd_reverb = sound.cd.reverb;
    context->actor_address = actor_address;
    context->packet_storage = packet_storage;
    context->frame_count = source->frames;
    presentation->width = 320;
    presentation->height = 224;
    presentation->bottom_rows = 40;
    presentation->video_y = 24;
    presentation->screen_x = display.screen.x;
    presentation->screen_y = display.screen.y;
    presentation->screen_width = (uint32)display.screen.w;
    presentation->screen_height = (uint32)display.screen.h;
    presentation->interlace = display.isinter != 0;
    presentation->context = context;
    presentation->frame = roll_movie_presentation_frame;
    presentation->strip = roll_movie_presentation_strip;
    presentation->tick = roll_movie_presentation_tick;
    return 1;
}

/* Own native presentation inputs for one synchronous shared-player call */
sint32 roll_play_native_movie(uint32 actor_address)
{
    ROLL_MOVIE_PRESENTATION context;
    XportFmvPresentation presentation;
    const ROLL_MOVIE_SOURCE *source;
    uint32 descriptor;
    uint32 packet_storage;
    sint32 result;

    if (!actor_address)
        return -1;
    descriptor = r_u32(actor_address + 0x20);
    source = roll_resolve_movie_source(descriptor);
    if (!source)
        return -1;
    packet_storage = allocate_heap2_block(8204);
    if (!packet_storage)
        return -1;
    if (!roll_bind_movie_presentation(&context, &presentation, actor_address, packet_storage, source))
    {
        free_heap2_block(packet_storage);
        return -1;
    }
    context.frame_rgb = (uint8 *)malloc(320 * 224 * 3);
    context.frame_pixels = (uint32 *)malloc(320 * 224 * 2);
    if (!context.frame_rgb || !context.frame_pixels)
    {
        free(context.frame_rgb);
        free(context.frame_pixels);
        free_heap2_block(packet_storage);
        return -1;
    }
    enable_cd_audio();
    function_80014ca8();
    w_u16(actor_address + 0x3A, 0);
    w_u16(actor_address + 0x3C, 0);
    w_u32(0x8009FBB0, 1);
    w_u32(0x800A64A8, (uint32)VSync(-1));
    w_u32(actor_address + 0x30, get_frame_clock());
    if (!roll_load_movie_control(actor_address, source))
    {
        disable_cd_audio();
        free(context.frame_rgb);
        free(context.frame_pixels);
        free_heap2_block(packet_storage);
        return -1;
    }
    result = xport_fmv_play_presented(source->path, source->frames - 2, 0, &presentation);
    roll_apply_movie_sound(&context, 0);
    disable_cd_audio();
    free(context.frame_rgb);
    free(context.frame_pixels);
    free_heap2_block(packet_storage);
    if (result < 0 && context.interrupted)
        return 2;
    if (result == 1 && (context.uploading || context.number != source->frames - 2))
        return -1;
    return result;
}

/* Return service status after scheduling the original deferred destruction */
sint32 roll_run_native_movie_actor(uint32 actor_address)
{
    uint32 remaining;
    sint32 result;

    if (!actor_address)
        return -1;
    remaining = r_u32(actor_address + 0x2C);
    w_u32(actor_address + 0x2C, remaining - 1);
    if ((sint32)remaining > 0)
    {
        function_80018bac();
        return 0;
    }
    result = roll_play_native_movie(actor_address);
    request_actor_destruction(actor_address);
    return result;
}

/* Keep game teardown after the shared player has restored its device owners */
uint32 roll_finish_native_movie_actor(uint32 actor_address)
{
    uint32 flags;
    uint32 procedure;
    uint32 result;

    function_80014ca8();
    flags = r_u32(0x800AE0A8);
    w_u32(0x800AE0A8, flags & 0xFFFFFFFE);
    function_80018c28();
    w_u32(0x8009FBB0, 2);
    w_u32(actor_address + 0x20, 0);
    hide_subtitle();
    w_u32(0x800ADAB8, 0x7FFF0000);
    flags = r_u32(0x800ADB44);
    procedure = r_u32(actor_address + 0x44);
    result = flags & 0x7FFFFFFF;
    w_u32(0x800ADB44, result);
    if ((sint32)procedure >= 0)
        return gcl_exec_procedure(procedure, 0, NULL);
    return result;
}

uint32 roll_finish_movie_actor(uint32 actor_address)
{
    uint32 flags;
    uint32 procedure;
    uint32 result;

    FUNCTION_MARKER(0x800C7340, "roll");
    DecDCToutCallback(NULL);
    StUnSetRing();
    CdControlB(CdlPause, NULL, NULL);
    function_80014ca8();
    flags = r_u32(0x800AE0A8);
    w_u32(0x800AE0A8, flags & 0xFFFFFFFE);
    function_80018c28();
    w_u32(0x8009FBB0, 2);
    w_u32(actor_address + 0x20, 0);
    hide_subtitle();
    w_u32(0x800ADAB8, 0x7FFF0000);
    flags = r_u32(0x800ADB44);
    procedure = r_u32(actor_address + 0x44);
    result = flags & 0x7FFFFFFF;
    w_u32(0x800ADB44, result);
    if ((sint32)procedure >= 0)
        return gcl_exec_procedure(procedure, 0, NULL);
    return result;
}

uint32 roll_create_movie_actor(uint32 movie_id)
{
    uint32 flags;
    uint32 descriptor_address;
    uint32 frames;

    FUNCTION_MARKER(0x800C73FC, "roll");
    flags = r_u32(0x800ADB44);
    descriptor_address = r_u32(0x800CC1F0);
    w_u32(0x800ADB44, flags | 0x80000000);
    if (descriptor_address != 0)
        return 0;
    function_80016768(0x800CC1D0, 108);
    diagnostic_print(0x800CC0E4, movie_id);
    descriptor_address = find_movie_descriptor(movie_id);
    if (descriptor_address == 0)
    {
        diagnostic_print(0x800CC0F0);
        return 0;
    }
    actor_link(1, 0x800CC1D0, 0);
    actor_set_named(0x800CC1D0, 0x800C71C0, 0x800C7340, 0x800CC0FC);
    w_u32(0x800CC1F0, descriptor_address);
    w_u32(0x800CC1FC, 1);
    w_u32(0x800ADAB8, 1);
    w_u16(0x800CC210, 1);
    frames = r_u16(descriptor_address + 2);
    w_u32(0x800CC214, 0xFFFFFFFF);
    flags = r_u32(0x800AE0A8);
    w_u16(0x800CC210, 11);
    w_u32(0x800AE0A8, flags | 1);
    w_u16(0x800CC212, frames - 1);
    w_u16(0x800CC212, frames - 11);
    return 0x800CC1D0;
}

uint32 roll_create_movie_from_script(uint32 movie_id)
{
    uint32 actor_address;
    uint32 parameter_address;
    uint32 value;
    uint32 frame;

    FUNCTION_MARKER(0x800C7544, "roll");
    actor_address = roll_create_movie_actor(movie_id);
    if (actor_address == 0)
        return 0;
    if (gcl_get_option(105))
    {
        parameter_address = gcl_next_parameter();
        value = gcl_parameter_to_int(parameter_address);
        frame = r_u16(actor_address + 0x40);
        w_u16(actor_address + 0x40, frame + value);
    }
    if (gcl_get_option(111))
    {
        parameter_address = gcl_next_parameter();
        value = gcl_parameter_to_int(parameter_address);
        frame = r_u16(actor_address + 0x42);
        w_u16(actor_address + 0x42, frame - value);
    }
    if (gcl_get_option(112))
    {
        parameter_address = gcl_next_parameter();
        value = gcl_parameter_to_int(parameter_address);
        w_u32(actor_address + 0x44, value);
    }
    return actor_address;
}

void roll_movie_output_callback(void)
{
    uint32 continuation;
    uint32 buffer_address;
    uint32 previous_index;
    uint32 next_index;
    uint32 *pixels;
    PSX_RECT *rectangle;
    sint32 buffer_index;
    sint32 x;
    sint32 end_x;
    sint32 height;

    FUNCTION_MARKER(0x800C89E0, "roll");
    w_u16(0x800CC950, r_u16(0x800CC950) + 16);
    continuation = BreakDraw();
    buffer_index = r_s16(0x800CC978);
    buffer_address = r_u32(0x800CC98C + ((uint32)buffer_index << 2));
    rectangle = (PSX_RECT *)psx_addr(0x800CC950, 8);
    pixels = (uint32 *)psx_addr(buffer_address, 7680);
    if (!rectangle || !pixels)
        abort();
    LoadImagePSX(rectangle, pixels);
    if (continuation)
        gpu_resume_linked_draw(continuation);
    previous_index = r_u16(0x800CC978);
    x = r_s16(0x800CC950);
    end_x = r_s16(0x800CC974);
    next_index = 1u - previous_index;
    w_u16(0x800CC978, (uint16)next_index);
    if (x < end_x)
    {
        buffer_index = (sint16)(uint16)next_index;
        height = r_s16(0x800CC972);
        buffer_address = r_u32(0x800CC98C + ((uint32)buffer_index << 2));
        pixels = (uint32 *)psx_addr(buffer_address, 7680);
        if (!pixels)
            abort();
        DecDCTout(pixels, (sint32)((uint32)height << 3));
    }
    else
        w_u32(0x800CC958, 1);
}

uint32 roll_decode_next_background_frame(void)
{
    uint32 *payload;
    uint32 *header;
    uint32 started;
    uint32 elapsed;
    uint32 result;
    uint32 frame_number;
    uint32 descriptor_address;
    uint32 frame_limit;
    uint32 width;
    uint32 height;
    uint32 previous_index;
    uint32 next_index;
    uint32 destination_address;
    uint32 table_address;

    FUNCTION_MARKER(0x800C88D8, "roll");
    result = 0xFFFFFFFF;
    started = (uint32)VSync(-1);
    while (StGetNext(&payload, &header) != 0)
    {
        elapsed = (uint32)VSync(-1) - started;
        if ((sint32)elapsed >= 301)
            return 0;
    }
    if (xport_load_le16((uint8 *)header + 2) == 0x8001)
    {
        frame_number = xport_load_le32((uint8 *)header + 8);
        descriptor_address = r_u32(0x800CC94C);
        w_u16(0x800CC97A, frame_number);
        frame_limit = r_u16(descriptor_address + 2);
        frame_number = xport_load_le32((uint8 *)header + 8);
        if (frame_number >= frame_limit - 1)
            return 0;
        width = xport_load_le16((uint8 *)header + 16);
        previous_index = r_u16(0x800CC976);
        table_address = r_u32(0x800CC97C);
        w_u16(0x800CC970, width);
        height = xport_load_le16((uint8 *)header + 18);
        next_index = 1 - previous_index;
        w_u16(0x800CC976, next_index);
        w_u16(0x800CC972, height);
        destination_address = r_u32(0x800CC984 + ((uint32)(sint16)(uint16)next_index << 2));
        DecDCTvlc2(payload, (uint32 *)psx_addr(destination_address, 96256), (uint16 *)psx_addr(table_address, 69632));
        result = 1;
    }
    StFreeRing(payload);
    return result;
}

uint32 roll_run_background_movie(void)
{
    uint32 result;
    uint32 frame;
    uint32 rectangle_address;
    uint32 first_word;
    uint32 second_word;
    uint32 height;
    sint32 compared_height;
    uint32 x;
    uint32 width;
    uint32 enabled;
    uint32 buffer_index;
    uint32 buffer_address;
    uint32 updated_frame;
    uint32 previous_frame;

    FUNCTION_MARKER(0x800C8AB8, "roll");
    ensure_task_vblank_control();
    w_u16(0x800CC976, 0);
    w_u16(0x800CC978, 0);
    w_u32(0x800CC95C, 0);
    w_u32(0x800CC960, 2);
    do
    {
        result = roll_decode_next_background_frame();
    } while ((sint32)result < 0);
    if (result == 0)
    {
        disable_cd_audio();
        w_u32(0x800CC948, 0xFFFFFFFF);
        return 0xFFFFFFFF;
    }
    result = get_frame_clock();
    w_u32(0x800CC96C, result);
    w_u32(0x800CC948, 2);
    for (;;)
    {
        frame = r_u32(0x800CC95C);
        rectangle_address = 0x800C59B4 + frame * 8;
        r_u32(rectangle_address);
        first_word = r_u32(rectangle_address);
        r_u32(rectangle_address + 4);
        second_word = r_u32(rectangle_address + 4);
        w_u32(0x800CC950, first_word);
        w_u32(0x800CC950, first_word);
        w_u32(0x800CC954, second_word);
        w_u32(0x800CC954, second_word);
        height = r_u16(0x800CC972);
        w_u16(0x800CC954, 16);
        x = r_u16(0x800CC950);
        compared_height = r_s16(0x800CC972);
        w_u16(0x800CC950, x - 16);
        if (compared_height >= 161)
            height = 160;
        x = r_u16(0x800CC950);
        width = r_u16(0x800CC970);
        w_u16(0x800CC956, height);
        enabled = r_u32(0x800CC964);
        w_u16(0x800CC974, x + width);
        if (enabled)
        {
            buffer_index = (uint32)r_s16(0x800CC978);
            height = (uint32)r_s16(0x800CC972);
            w_u32(0x800CC958, 0);
            buffer_address = r_u32(0x800CC98C + (buffer_index << 2));
            DecDCTout((uint32 *)psx_addr(buffer_address, 7680), (sint32)(height << 3));
            buffer_index = (uint32)r_s16(0x800CC976);
            buffer_address = r_u32(0x800CC984 + (buffer_index << 2));
            DecDCTin((uint32 *)psx_addr(buffer_address, 96256), 2);
            do
            {
                result = roll_decode_next_background_frame();
            } while ((sint32)result < 0);
            while (r_u32(0x800CC958) == 0)
            {
            }
        }
        else
        {
            result = 1;
        }
        if (result == 0 || r_u32(0x800CC968) != 0)
        {
            disable_cd_audio();
            w_u32(0x800CC948, 0xFFFFFFFF);
            exit_current_task();
        }
        updated_frame = r_u32(0x800CC95C) + 1;
        previous_frame = r_u32(0x800CC95C);
        w_u32(0x800CC95C, updated_frame);
        w_u32(0x800CC960, previous_frame);
        if ((sint32)updated_frame >= 3)
            w_u32(0x800CC95C, 0);
        wait_task(1);
    }
}

/* Replace absolute disc addressing with the exact extracted clip */
uint32 roll_seek_background_movie(uint32 sector)
{
    const ROLL_MOVIE_SOURCE *source;
    CdlLOC position;
    sint32 result;

    source = roll_resolve_movie_source(r_u32(0x800CC94C));
    if (!source || source->original_position != sector || !cd_mount_stream_file(source->stream_path))
        abort();
    CdIntToPos(0, &position);
    if (!CdControlB(CdlSetloc, (uint8 *)&position, NULL))
    {
        cd_unmount_image();
        abort();
    }
    stream_set_read_mode(0x1E0);
    result = CdRead2(0x1E0);
    if (!result)
    {
        cd_unmount_image();
        abort();
    }
    return (uint32)result;
}

uint32 roll_start_background_movie(void)
{
    uint32 remaining;
    uint32 index;
    uint32 table_address;
    uint32 *stream_ring;
    uint32 descriptor_address;
    uint32 sector;

    FUNCTION_MARKER(0x800C8CD4, "roll");
    remaining = r_u32(0x800CC958);
    w_u32(0x800CC958, remaining - 1);
    if ((sint32)remaining > 0)
        return function_80018bac();
    enable_cd_audio();
    function_80014ca8();
    allocate_heap_block_with_owner(0, 69632, 0x800CC97C);
    allocate_heap_block_with_owner(0, 65536, 0x800CC980);
    for (index = 0; index < 2; ++index)
    {
        allocate_heap_block_with_owner(1, 96256, 0x800CC984 + index * 4);
        allocate_heap_block_with_owner(0, 7680, 0x800CC98C + index * 4);
    }
    DecDCTReset(0);
    DecDCToutCallback(roll_movie_output_callback);
    table_address = r_u32(0x800CC980);
    stream_ring = (uint32 *)psx_addr(table_address, 65536);
    if (!stream_ring)
        abort();
    StSetRing(stream_ring, 32);
    StSetStream(0, 0, 0xFFFFFFFF, NULL, NULL);
    table_address = r_u32(0x800CC97C);
    DecDCTvlcBuild((uint16 *)psx_addr(table_address, 69632));
    descriptor_address = r_u32(0x800CC94C);
    sector = r_u32(descriptor_address + 4);
    roll_seek_background_movie(sector);
    w_u32(0x800CC948, 1);
    w_u32(0x800CC964, 0);
    w_u32(0x800CC968, 0);
    configure_task_stack(6, 0x800CC948, 1024);
    return start_task(6, 0x800C8AB8, 0x800CC948);
}

uint32 roll_stop_background_movie(void)
{
    FUNCTION_MARKER(0x800C8E54, "roll");
    while (function_8008e0ac(6) != 0)
    {
        w_u32(0x800CC968, 1);
        wait_task(1);
    }
    DecDCToutCallback(NULL);
    StUnSetRing();
    CdControlB(CdlPause, NULL, NULL);
    function_80014ca8();
    function_80018c28();
    w_u32(0x800CC94C, 0);
    w_u32(0x800ADAB8, 0x7FFF0000);
    return 0x7FFF0000;
}

uint32 roll_initialize_credits(uint32 actor_address, uint32 movie_id)
{
    PSX_RECT rectangle;
    DRAWENV environment;
    uint32 words[4];
    uint32 word;
    uint32 index;
    uint32 address;
    uint32 value;
    sint32 destination_x;
    sint32 destination_y;
    uint32 flags;
    uint32 data_address;
    uint32 frame_address;
    uint32 count;
    uint32 x;
    uint32 y;
    uint32 common_mode;
    uint32 first_mode;
    uint32 second_mode;
    sint32 height;
    sint32 width;
    uint32 frame;
    uint32 group;

    FUNCTION_MARKER(0x800C9BAC, "roll");
    w_u32(actor_address + 0x44, movie_id);
    rectangle.x = 0;
    rectangle.y = 256;
    rectangle.w = 960;
    rectangle.h = 256;
    ClearImage(&rectangle, 0, 0, 0);
    DrawSync(0);
    /* Preserve aligned LWL/LWR and SWL/SWR access pairs */
    for (index = 0; index < 4; ++index)
    {
        r_u32(0x800B2D80 + index * 4);
        words[index] = r_u32(0x800B2D80 + index * 4);
    }
    for (index = 0; index < 4; ++index)
    {
        w_u32(actor_address + 0x13A0 + index * 4, words[index]);
        w_u32(actor_address + 0x13A0 + index * 4, words[index]);
    }
    r_u32(0x800B2D90);
    word = r_u32(0x800B2D90);
    w_u32(actor_address + 0x13B0, word);
    w_u32(actor_address + 0x13B0, word);
    y = r_u16(0x800B2D8A);
    w_u16(0x800B2D86, 160);
    w_u16(0x800B2D8E, 160);
    w_u16(0x800B2D8A, y + 24);
    function_80092b28(0x800B2D80);
    SetDefDrawEnv(&environment, 0, 0, 320, 160);
    environment.isbg = 1;
    set_channel_draw_environment(0xFFFFFFFF, xport_host_ref(&environment));
    rectangle.w = 320;
    rectangle.h = 40;
    destination_x = r_s16(0x800C59B4);
    x = r_u16(0x800C59C4);
    destination_y = r_s16(0x800C59B6);
    y = r_u16(0x800C59C6);
    rectangle.x = (sint16)x;
    rectangle.y = (sint16)y;
    MoveImage(&rectangle, destination_x, destination_y - 40);
    destination_x = r_s16(0x800C59B4);
    destination_y = r_s16(0x800C59B6);
    rectangle.y = (sint16)((uint32)(uint16)rectangle.y + 40);
    MoveImage(&rectangle, destination_x, destination_y + 216);
    destination_x = r_s16(0x800C59BC);
    destination_y = r_s16(0x800C59BE);
    rectangle.y = (sint16)((uint32)(uint16)rectangle.y + 40);
    MoveImage(&rectangle, destination_x, destination_y - 40);
    destination_x = r_s16(0x800C59BC);
    destination_y = r_s16(0x800C59BE);
    rectangle.y = (sint16)((uint32)(uint16)rectangle.y + 40);
    MoveImage(&rectangle, destination_x, destination_y + 216);
    DrawSync(0);
    ClearImage((PSX_RECT *)psx_addr(0x800C59C4, 8), 0, 0, 0);
    flags = r_u32(0x800ADB44);
    w_u32(0x800ADAB8, 1);
    w_u32(0x8009FBB0, 1);
    w_u32(0x800ADB44, flags | 0x104A2000);
    value = resource_key(60136, 114);
    value = find_resource_buffer(value);
    w_u32(actor_address + 0x54, value);
    if (value == 0)
        report_assertion(0x800CC154, 1018);
    data_address = r_u32(actor_address + 0x54);
    w_u32(actor_address + 0x20, 3);
    frame_address = r_u32(actor_address + 0x54);
    w_u32(actor_address + 0x24, 0);
    w_u32(actor_address + 0x2C, 0);
    count = r_u32(data_address);
    w_u32(actor_address + 0x4C, frame_address + 4);
    w_u32(actor_address + 0x50, frame_address + 44);
    w_u32(actor_address + 0x28, count);
    y = r_u16(0x800C59AE);
    x = r_u16(0x800C59AC);
    common_mode = ((y >> 4) & 16) | 0x100 | ((y & 0x200) << 2);
    first_mode = 0xE1000000 | common_mode | ((x & 0x3FF) >> 6);
    second_mode = 0xE1000000 | common_mode | (((x + 256) & 0x3FF) >> 6);
    data_address = r_u32(actor_address + 0x4C);
    frame_address = r_u32(actor_address + 0x4C);
    height = r_s16(data_address + 2);
    width = r_s16(frame_address);
    w_u32(0x800CC994, (uint32)height);
    w_u32(0x800C59CC, (uint32)width);
    address = actor_address;
    for (frame = 0; frame < 2; ++frame)
    {
        w_u8(address + 0x63, 1);
        w_u32(address + 0x64, first_mode);
        w_u8(address + 0x6B, 1);
        w_u32(address + 0x6C, second_mode);
        address += 2464;
    }
    for (frame = 0; frame < 2; ++frame)
    {
        address = actor_address + frame * 2464;
        for (group = 0; group < 3; ++group)
        {
            y = r_u16(0x800C59B6 + group * 8);
            x = r_u16(0x800C59B4 + group * 8);
            w_u8(address + 0x6B3, 1);
            w_u8(address + 0x6BB, 1);
            common_mode = ((y >> 4) & 16) | 0x100 | ((y & 0x200) << 2);
            first_mode = 0xE1000000 | common_mode | ((x & 0x3FF) >> 6);
            second_mode = 0xE1000000 | common_mode | (((x + 256) & 0x3FF) >> 6);
            w_u32(address + 0x6B4, first_mode);
            w_u32(address + 0x6BC, second_mode);
            address += 16;
        }
    }
    movie_id = 0;
    if (r_u32(actor_address + 0x3C) == 0)
        movie_id = r_u32(actor_address + 0x44);
    return roll_prepare_background_movie(movie_id);
}

uint32 roll_create_credits(uint32 movie_id)
{
    uint32 actor_address;
    uint32 value;

    FUNCTION_MARKER(0x800C9FA4, "roll");
    actor_address = actor_new(5, 5044);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800C9630, 0x800C999C, 0x800CC154);
    value = roll_option_integer(112);
    w_u32(actor_address + 0x58, value);
    value = gcl_option_integer_or(119, 660);
    w_u32(actor_address + 0x30, value);
    value = roll_option_integer(118);
    w_u32(actor_address + 0x48, value);
    w_u32(actor_address + 0x3C, value != 0);
    roll_initialize_credits(actor_address, movie_id);
    return actor_address;
}

uint32 roll_expand_credit_palette(uint32 destination_address, uint32 packed_address, uint32 palette_address, uint32 pixel_count, uint32 incoming_result)
{
    FUNCTION_MARKER(0x800C90C8, "roll");
    return roll_expand_palette_pairs(destination_address, packed_address, palette_address, pixel_count, incoming_result);
}

uint32 roll_update_credits(uint32 actor_address)
{
    uint32 status;
    uint32 clock;
    uint32 frame;
    uint32 elapsed;
    uint32 state;
    uint32 index;
    uint32 frame_address;
    sint32 width;
    uint32 source_address;
    uint32 rows;
    uint32 pixel_count;
    uint32 counter;
    uint32 brightness;
    uint32 product;
    uint32 frame_base;
    uint32 ordering_address;
    uint32 vertical_offset;
    uint32 mode_index;
    uint32 phase;
    uint32 result;

    FUNCTION_MARKER(0x800C9630, "roll");
    brightness = 128;
    status = roll_poll_background_movie(actor_address);
    if (status == 1)
    {
        clock = get_frame_clock();
        w_u32(actor_address + 0x40, clock);
        return clock;
    }
    if (status == 0)
        return roll_begin_background_movie(actor_address);
    counter = r_u32(actor_address + 0x34);
    w_u32(actor_address + 0x34, counter + 1);
    clock = get_frame_clock();
    frame = r_u32(0x800AE0A0);
    elapsed = clock - r_u32(actor_address + 0x40);
    roll_clear_scanline_span(frame * 320, 320);
    state = r_u32(actor_address + 0x20);
    switch (state)
    {
    case 0:
        index = r_u32(actor_address + 0x2C);
        if (r_s32(0x800C59D0 + index * 4) < (sint32)elapsed)
            w_u32(actor_address + 0x20, 1);
        roll_upload_scrolling_scanline(actor_address);
        break;
    case 1:
        frame_address = r_u32(actor_address + 0x4C);
        width = (sint16)r_u16(frame_address);
        source_address = r_u32(actor_address + 0x50);
        source_address = roll_decode_next_row(0x1F800000, source_address, (uint32)(width / 2));
        rows = r_u32(0x800CC994);
        w_u32(actor_address + 0x50, source_address);
        --rows;
        w_u32(0x800CC994, rows);
        if ((sint32)rows <= 0 && roll_advance_credit_frame(actor_address) == 0)
        {
            w_u32(actor_address + 0x20, 2);
            w_u32(actor_address + 0x30, 0);
            break;
        }
        frame = r_u32(0x800AE0A0);
        pixel_count = r_u32(0x800C59CC);
        frame_address = r_u32(actor_address + 0x4C);
        roll_expand_credit_palette(0x800CC9A8 + frame * 640, 0x1F800000, frame_address + 4, pixel_count, 0x800CC9A8);
        roll_upload_scrolling_scanline(actor_address);
        break;
    case 2:
        counter = r_u32(actor_address + 0x30);
        w_u32(0x800C59CC, 320);
        --counter;
        w_u32(actor_address + 0x30, counter);
        if ((sint32)counter < 0 && r_u32(0x800CC948) == 0xFFFFFFFF)
        {
            w_u32(actor_address + 0x20, 4);
            w_u32(actor_address + 0x30, 40);
        }
        break;
    case 3:
        counter = r_u32(actor_address + 0x30) - 1;
        w_u32(actor_address + 0x30, counter);
        if ((sint32)counter > 0)
            return counter;
        w_u32(actor_address + 0x20, 0);
        w_u32(0x800CC964, 1);
        return 1;
    case 4:
        counter = r_u32(actor_address + 0x30);
        product = counter * 128;
        --counter;
        w_u32(actor_address + 0x30, counter);
        w_u32(0x800C59CC, 320);
        brightness = (uint32)((sint32)product / 40);
        if ((sint32)counter < 0)
            return request_actor_destruction(actor_address);
        break;
    default:
        break;
    }
    frame = r_u32(0x800AE0A0);
    frame_base = actor_address + 0x60 + frame * 2464;
    ordering_address = r_u32(0x800B4358 + frame * 4);
    vertical_offset = r_u32(actor_address + 0x24);
    roll_link_scrolling_strips(frame_base + 16, frame_base, vertical_offset, ordering_address, brightness);
    mode_index = r_u32(0x800CC960);
    roll_link_credit_strips(frame_base + 0x680, frame_base + 0x650 + (mode_index << 4), ordering_address);
    state = r_u32(actor_address + 0x20);
    if (state != 2 && state != 4)
    {
        vertical_offset = r_u32(actor_address + 0x24);
        w_u32(actor_address + 0x24, (vertical_offset + 1) & 0xFF);
    }
    phase = r_u32(actor_address + 0x38);
    w_u32(0x8009FBB0, phase == 0 || phase == 3 ? 2 : 1);
    phase = r_u32(actor_address + 0x38) + 1;
    w_u32(actor_address + 0x38, phase);
    result = (sint32)phase < 5;
    if (!result)
        w_u32(actor_address + 0x38, 0);
    return result;
}

uint32 roll_link_scrolling_strips(uint32 packets_address, uint32 draw_modes_address, uint32 vertical_offset, uint32 ordering_address, uint32 brightness)
{
    uint32 x;
    uint32 u;
    uint32 split;
    uint32 split_height;
    uint32 first_height;
    uint32 second_height;
    uint32 tag;
    uint32 color;
    uint32 position;
    uint32 texture;
    uint32 size;
    uint32 head;
    uint32 result;

    FUNCTION_MARKER(0x800C9410, "roll");
    split = (sint32)(vertical_offset + 160) >= 257;
    split_height = 256 - vertical_offset;
    w_u8(0x1F800003, 4);
    w_u8(0x1F800007, 100);
    w_u16(0x1F800010, 8);
    w_u16(0x1F800008, 0);
    w_u16(0x1F80000A, 0);
    w_u8(0x1F80000C, 0);
    w_u8(0x1F80000D, 0);
    w_u16(0x1F800012, 224);
    w_u8(0x1F800004, brightness);
    w_u8(0x1F800005, brightness);
    w_u8(0x1F800006, brightness);
    x = 0;
    u = 0;
    do
    {
        w_u16(0x1F800008, x);
        w_u8(0x1F80000C, u);
        if (split)
        {
            w_u16(0x1F80000A, 0);
            w_u8(0x1F80000D, vertical_offset);
            w_u16(0x1F800012, split_height);
            tag = r_u32(0x1F800000);
            color = r_u32(0x1F800004);
            position = r_u32(0x1F800008);
            texture = r_u32(0x1F80000C);
            w_u32(packets_address, tag);
            w_u32(packets_address + 4, color);
            w_u32(packets_address + 8, position);
            w_u32(packets_address + 12, texture);
            size = r_u32(0x1F800010);
            w_u32(packets_address + 16, size);
            tag = r_u32(packets_address);
            head = r_u32(ordering_address);
            w_u32(packets_address, (tag & 0xFF000000) | (head & 0xFFFFFF));
            head = r_u32(ordering_address);
            w_u32(ordering_address, (head & 0xFF000000) | (packets_address & 0xFFFFFF));
            first_height = r_u16(0x1F800012);
            second_height = r_u16(0x1F800012);
            packets_address += 20;
            w_u8(0x1F80000D, 0);
            w_u16(0x1F80000A, first_height);
            w_u16(0x1F800012, 160 - second_height);
        }
        else
        {
            w_u16(0x1F80000A, 0);
            w_u8(0x1F80000D, vertical_offset);
            w_u16(0x1F800012, 160);
        }
        tag = r_u32(0x1F800000);
        color = r_u32(0x1F800004);
        position = r_u32(0x1F800008);
        texture = r_u32(0x1F80000C);
        w_u32(packets_address, tag);
        w_u32(packets_address + 4, color);
        w_u32(packets_address + 8, position);
        w_u32(packets_address + 12, texture);
        size = r_u32(0x1F800010);
        w_u32(packets_address + 16, size);
        tag = r_u32(packets_address);
        head = r_u32(ordering_address);
        w_u32(packets_address, (tag & 0xFF000000) | (head & 0xFFFFFF));
        head = r_u32(ordering_address);
        result = (head & 0xFF000000) | (packets_address & 0xFFFFFF);
        packets_address += 20;
        w_u32(ordering_address, result);
        u += 8;
        x += 8;
        if (u >= 256)
        {
            u -= 256;
            tag = r_u32(draw_modes_address);
            head = r_u32(ordering_address);
            w_u32(draw_modes_address, (tag & 0xFF000000) | (head & 0xFFFFFF));
            head = r_u32(ordering_address);
            w_u32(ordering_address, (head & 0xFF000000) | (draw_modes_address & 0xFFFFFF));
            draw_modes_address += 8;
        }
    } while (x < 320);
    tag = r_u32(draw_modes_address);
    head = r_u32(ordering_address);
    w_u32(draw_modes_address, (tag & 0xFF000000) | (head & 0xFFFFFF));
    head = r_u32(ordering_address);
    result = (head & 0xFF000000) | (draw_modes_address & 0xFFFFFF);
    w_u32(ordering_address, result);
    return result;
}

uint32 roll_upload_scrolling_scanline(uint32 actor_address)
{
    uint32 position;
    uint32 biased;
    uint32 remainder;
    uint32 frame;
    uint32 rectangle_address;
    uint32 first_word;
    uint32 second_word;
    uint32 y;
    uint32 result;

    FUNCTION_MARKER(0x800C9138, "roll");
    position = r_u32(actor_address + 0x24);
    biased = position + 160;
    remainder = biased - ((uint32)((sint32)biased / 256) << 8);
    frame = r_u32(0x800AE0A0);
    rectangle_address = 0x800CC538 + frame * 8;
    /* Preserve the original full-word access pairs */
    r_u32(0x800C59AC);
    first_word = r_u32(0x800C59AC);
    r_u32(0x800C59B0);
    second_word = r_u32(0x800C59B0);
    w_u32(rectangle_address, first_word);
    w_u32(rectangle_address, first_word);
    w_u32(rectangle_address + 4, second_word);
    w_u32(rectangle_address + 4, second_word);
    frame = r_u32(0x800AE0A0);
    rectangle_address = 0x800CC538 + frame * 8;
    w_u16(rectangle_address + 4, 320);
    y = r_u16(rectangle_address + 2);
    w_u16(rectangle_address + 6, 1);
    w_u16(rectangle_address + 2, y + remainder);
    disable_frame_interrupts();
    frame = r_u32(0x800AE0A0);
    result = (uint32)LoadImagePSX((PSX_RECT *)psx_addr(0x800CC538 + frame * 8, 8), (uint32 *)psx_addr(0x800CC9A8 + frame * 640, 640));
    enable_frame_interrupts();
    return result;
}

uint32 roll_advance_credit_frame(uint32 actor_address)
{
    uint32 frame_address;
    uint32 bytes;
    sint32 height;
    sint32 width;
    uint32 frame_index;
    uint32 frame_count;

    FUNCTION_MARKER(0x800C9244, "roll");
    frame_address = r_u32(actor_address + 0x4C);
    bytes = r_u32(frame_address + 36);
    frame_address += bytes + 40;
    w_u32(actor_address + 0x4C, frame_address);
    w_u32(actor_address + 0x50, frame_address + 40);
    height = r_s16(frame_address + 2);
    width = r_s16(frame_address);
    frame_index = r_u32(actor_address + 0x2C);
    frame_count = r_u32(actor_address + 0x28);
    w_u32(actor_address + 0x20, 0);
    ++frame_index;
    w_u32(actor_address + 0x2C, frame_index);
    w_u32(0x800CC994, (uint32)height);
    w_u32(0x800C59CC, (uint32)width);
    return (sint32)frame_index < (sint32)frame_count;
}

uint32 roll_link_credit_strips(uint32 packets_address, uint32 draw_modes_address, uint32 ordering_address)
{
    uint32 x;
    uint32 u;
    uint32 tag;
    uint32 color;
    uint32 position;
    uint32 texture;
    uint32 size;
    uint32 head;
    uint32 linked;
    uint32 result;

    FUNCTION_MARKER(0x800C929C, "roll");
    w_u8(0x1F800003, 4);
    w_u8(0x1F800007, 100);
    w_u8(0x1F800004, 80);
    w_u8(0x1F800005, 80);
    w_u8(0x1F800006, 80);
    w_u16(0x1F800010, 8);
    w_u16(0x1F800008, 0);
    w_u16(0x1F80000A, 0);
    w_u8(0x1F80000C, 0);
    w_u8(0x1F80000D, 0);
    w_u16(0x1F800012, 160);
    x = 0;
    u = 0;
    do
    {
        w_u16(0x1F800008, x);
        w_u8(0x1F80000C, u);
        tag = r_u32(0x1F800000);
        color = r_u32(0x1F800004);
        position = r_u32(0x1F800008);
        texture = r_u32(0x1F80000C);
        w_u32(packets_address, tag);
        w_u32(packets_address + 4, color);
        w_u32(packets_address + 8, position);
        w_u32(packets_address + 12, texture);
        size = r_u32(0x1F800010);
        w_u32(packets_address + 16, size);
        x += 8;
        u += 8;
        tag = r_u32(packets_address);
        head = r_u32(ordering_address);
        w_u32(packets_address, (tag & 0xFF000000) | (head & 0xFFFFFF));
        head = r_u32(ordering_address);
        linked = (head & 0xFF000000) | (packets_address & 0xFFFFFF);
        packets_address += 20;
        w_u32(ordering_address, linked);
        if (u >= 256)
        {
            u -= 256;
            tag = r_u32(draw_modes_address);
            w_u32(draw_modes_address, (tag & 0xFF000000) | (linked & 0xFFFFFF));
            head = r_u32(ordering_address);
            w_u32(ordering_address, (head & 0xFF000000) | (draw_modes_address & 0xFFFFFF));
            draw_modes_address += 8;
        }
    } while (x < 320);
    tag = r_u32(draw_modes_address);
    head = r_u32(ordering_address);
    w_u32(draw_modes_address, (tag & 0xFF000000) | (head & 0xFFFFFF));
    head = r_u32(ordering_address);
    result = (head & 0xFF000000) | (draw_modes_address & 0xFFFFFF);
    w_u32(ordering_address, result);
    return result;
}

uint32 roll_prepare_background_movie(uint32 movie_id)
{
    uint32 descriptor_address;

    FUNCTION_MARKER(0x800C8EE4, "roll");
    descriptor_address = r_u32(0x800CC94C);
    if (descriptor_address)
        return descriptor_address;
    function_80016768(0x800CC948, 76);
    diagnostic_print(0x800CC128, movie_id);
    descriptor_address = find_movie_descriptor(movie_id);
    if (!descriptor_address)
        return diagnostic_print(0x800CC134);
    w_u32(0x800CC94C, descriptor_address);
    w_u32(0x800CC948, 0);
    w_u32(0x800CC958, 1);
    return 1;
}

uint32 roll_begin_background_movie(uint32 actor_address)
{
    uint32 stream;

    FUNCTION_MARKER(0x800C8F7C, "roll");
    if (!r_u32(actor_address + 0x3C))
        return roll_start_background_movie();
    stream = r_u32(actor_address + 0x48);
    function_8003a10c(stream, 0x40000000);
    w_u32(0x800CC948, 1);
    return 1;
}

uint32 roll_end_background_movie(uint32 actor_address)
{
    FUNCTION_MARKER(0x800C8FCC, "roll");
    if (r_u32(actor_address + 0x3C))
        return function_8003a020();
    return roll_stop_background_movie();
}

uint32 roll_poll_background_movie(uint32 actor_address)
{
    sint32 status;
    uint32 state;

    FUNCTION_MARKER(0x800C900C, "roll");
    if (r_u32(actor_address + 0x3C))
    {
        status = stream_playback_status();
        state = r_u32(0x800CC948);
        if (state == 1)
        {
            if (status == 1)
            {
                function_80039fd4();
                w_u32(0x800CC948, 2);
            }
        }
        else if (state == 2 && status == -1)
            w_u32(0x800CC948, 0xFFFFFFFF);
    }
    return r_u32(0x800CC948);
}

uint32 roll_decode_next_row(uint32 destination_address, uint32 source_address, uint32 byte_count)
{
    FUNCTION_MARKER(0x800C90A8, "roll");
    return roll_decode_row(destination_address, source_address, byte_count);
}

uint32 roll_clear_scanline_span(uint32 pixel_offset, uint32 pixel_count)
{
    uint32 address;
    uint32 remaining;

    FUNCTION_MARKER(0x800C90E8, "roll");
    address = 0x800CC9A8 + (pixel_offset << 1);
    remaining = (uint32)((sint32)pixel_count / 2);
    while ((sint32)remaining > 0)
    {
        w_u32(address + 12, 0);
        w_u32(address + 8, 0);
        w_u32(address + 4, 0);
        w_u32(address, 0);
        remaining -= 4;
        address += 16;
    }
    return remaining;
}

uint32 roll_option_vector_or(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address)
{
    uint32 parameter_address;

    FUNCTION_MARKER(0x800C7E34, "roll");
    if (gcl_get_option(option & 0xFF))
    {
        parameter_address = gcl_next_parameter();
        return gcl_parameter_to_vector(parameter_address, vector_address);
    }
    w_u16(vector_address, default_x);
    w_u16(vector_address + 2, default_y);
    w_u16(vector_address + 4, default_z);
    return 0;
}

uint32 roll_option_vector(uint32 option, uint32 vector_address)
{
    FUNCTION_MARKER(0x800C7EB4, "roll");
    return roll_option_vector_or(option & 0xFF, 0, 0, 0, vector_address);
}

uint32 roll_decode_byte_runs(uint32 destination_address, uint32 source_address, uint32 byte_count)
{
    uint32 produced;
    uint32 token;
    uint32 length;
    uint32 offset;
    uint32 copy_address;
    uint32 index;
    uint32 value;

    FUNCTION_MARKER(0x800C861C, "roll");
    produced = 0;
    while ((sint32)produced < (sint32)byte_count)
    {
        token = r_u8(source_address);
        ++source_address;
        length = token & 0x7F;
        if (token & 0x80)
        {
            offset = r_u8(source_address);
            ++source_address;
            copy_address = destination_address - offset;
            for (index = 0; index < length; ++index)
            {
                value = r_u8(copy_address);
                ++copy_address;
                w_u8(destination_address, value);
                ++destination_address;
            }
        }
        else
        {
            for (index = 0; index < length; ++index)
            {
                value = r_u8(source_address);
                ++source_address;
                w_u8(destination_address, value);
                ++destination_address;
            }
        }
        produced += length;
    }
    return source_address;
}

uint32 roll_decode_row(uint32 destination_address, uint32 source_address, uint32 byte_count)
{
    uint32 flags;
    uint32 index;

    FUNCTION_MARKER(0x800C86BC, "roll");
    flags = r_u8(source_address);
    ++source_address;
    if (!(flags & 0x80))
        return roll_decode_byte_runs(destination_address, source_address, byte_count);
    for (index = 0; (sint32)index < (sint32)byte_count; ++index)
    {
        w_u8(destination_address, 0);
        ++destination_address;
    }
    return source_address;
}

uint32 roll_expand_palette_pairs(uint32 destination_address, uint32 packed_address, uint32 palette_address, uint32 pixel_count, uint32 incoming_result)
{
    uint32 pixels;
    uint32 packed;
    uint32 color;

    FUNCTION_MARKER(0x800C8714, "roll");
    if ((sint32)pixel_count <= 0)
        return incoming_result;
    pixels = 0;
    do
    {
        packed = r_u8(packed_address);
        ++packed_address;
        pixels += 2;
        color = r_u16(palette_address + (packed & 15) * 2);
        w_u16(destination_address, color);
        color = r_u16(palette_address + (packed >> 4) * 2);
        destination_address += 2;
        w_u16(destination_address, color);
        destination_address += 2;
    } while ((sint32)pixels < (sint32)pixel_count);
    return 0;
}

uint32 roll_option_u16_or(uint32 option, uint32 default_value)
{
    uint32 parameter_address;

    FUNCTION_MARKER(0x800C7DC8, "roll");
    parameter_address = gcl_get_option(option & 0xFF);
    if (parameter_address)
        return gcl_parameter_to_int(parameter_address) & 0xFFFF;
    return default_value & 0xFFFF;
}

uint32 roll_option_u16(uint32 option)
{
    FUNCTION_MARKER(0x800C7E10, "roll");
    return roll_option_u16_or(option & 0xFF, 0) & 0xFFFF;
}

uint32 roll_match_message_codes(uint32 message_id, uint32 candidate_count, uint32 codes_address)
{
    uint32 message_storage;
    uint32 message_address;
    uint32 remaining;
    uint32 code;
    uint32 index;
    uint32 result;

    FUNCTION_MARKER(0x800C7EE4, "roll");
    remaining = find_current_message(message_id & 0xFFFF, xport_host_ref(&message_storage));
    if (remaining)
        message_address = xport_load_le32(&message_storage);
    result = 0xFFFFFFFF;
    while ((sint32)remaining > 0)
    {
        code = r_u16(message_address + 4);
        for (index = 0; (sint32)index < (sint32)candidate_count; ++index)
        {
            if (code == r_u16(codes_address + index * 2))
            {
                result = index;
                w_u32(0x800CC530, r_u16(message_address + 6));
            }
        }
        --remaining;
        message_address += 20;
    }
    return result;
}

uint32 roll_update_telop(uint32 actor_address)
{
    uint32 frame;
    uint32 draw_modes_address;
    uint32 ordering_address;
    uint32 state;
    uint32 value;
    uint32 duration;
    uint32 remaining;
    uint32 numerator;
    uint32 quotient;
    uint32 done;
    uint32 header_address;

    FUNCTION_MARKER(0x800C78C4, "roll");
    frame = r_u32(0x800AE0A0);
    draw_modes_address = 0x800CC240 + frame * 56;
    state = r_u32(actor_address + 0x24);
    ordering_address = r_u32(0x800B4358 + frame * 4);
    if (state + 1 >= 6)
        return 0;
    switch (state)
    {
    case 0xFFFFFFFF:
        ClearImage((PSX_RECT *)psx_addr(0x800C5998, 8), 0, 0, 0);
        return request_actor_destruction(actor_address);
    case 0:
        value = roll_decode_telop_frame(r_u32(actor_address + 0x40));
        duration = r_u32(actor_address + 0x30);
        w_u32(actor_address + 0x40, value);
        w_u32(actor_address + 0x24, 1);
        w_u32(actor_address + 0x2C, duration);
        return 1;
    case 1:
    case 3:
        remaining = r_u32(actor_address + 0x2C);
        duration = r_u32(actor_address + 0x30);
        --remaining;
        numerator = remaining * 192;
        if (!duration)
        {
            quotient = (sint32)numerator < 0 ? 1 : 0xFFFFFFFF;
            trap(7);
        }
        else if (duration == 0xFFFFFFFF && numerator == 0x80000000)
        {
            quotient = 0x80000000;
            trap(6);
        }
        else
            quotient = (uint32)((sint32)numerator / (sint32)duration);
        w_u32(actor_address + 0x2C, remaining);
        roll_link_frame_sprites(draw_modes_address + 16, draw_modes_address, ordering_address, state == 1 ? 192 - quotient : quotient);
        remaining = r_u32(actor_address + 0x2C);
        if (state == 1)
        {
            if ((sint32)remaining > 0)
                return 2;
            duration = r_u32(actor_address + 0x34);
            w_u32(actor_address + 0x24, 2);
            w_u32(actor_address + 0x2C, duration);
            return 2;
        }
        if ((sint32)remaining > 0)
            return remaining;
        value = r_u32(actor_address + 0x28);
        header_address = r_u32(actor_address + 0x3C);
        ++value;
        w_u32(actor_address + 0x28, value);
        if ((sint32)value < r_s32(header_address))
        {
            w_u32(actor_address + 0x24, 4);
            w_u32(actor_address + 0x2C, 15);
            return 15;
        }
        w_u32(actor_address + 0x24, 0xFFFFFFFF);
        return 0xFFFFFFFF;
    case 2:
        remaining = r_u32(actor_address + 0x2C);
        w_u32(actor_address + 0x2C, remaining - 1);
        roll_link_frame_sprites(draw_modes_address + 16, draw_modes_address, ordering_address, 192);
        done = 0;
        remaining = r_u32(actor_address + 0x2C);
        if ((sint32)remaining <= 0 && r_u32(actor_address + 0x34) != 0xFFFFFFFF)
            done = 1;
        if (!roll_match_message_codes(r_u16(actor_address + 0x20), 1, 0x800C59A0))
            done = 1;
        if (done)
        {
            duration = r_u32(actor_address + 0x30);
            w_u32(actor_address + 0x24, 3);
            w_u32(actor_address + 0x2C, duration);
        }
        return 3;
    case 4:
        remaining = r_u32(actor_address + 0x2C) - 1;
        w_u32(actor_address + 0x2C, remaining);
        if ((sint32)remaining <= 0)
            w_u32(actor_address + 0x24, 0);
        return remaining;
    }
    return 0;
}

uint32 roll_option_integer(uint32 option)
{
    FUNCTION_MARKER(0x800C7DA4, "roll");
    return gcl_option_integer_or(option & 0xFF, 0);
}

uint32 roll_finish_telop(uint32 actor_address, uint32 incoming_result)
{
    uint32 procedure;

    FUNCTION_MARKER(0x800C7B38, "roll");
    procedure = r_u32(actor_address + 0x44);
    if (procedure)
        return gcl_exec_procedure(procedure, 0, NULL);
    return incoming_result;
}

uint32 roll_initialize_telop(uint32 actor_address)
{
    uint32 hash;
    uint32 flags;
    uint32 key;
    uint32 data_address;
    uint32 x;
    uint32 y;
    uint32 common_mode;
    uint32 first_mode;
    uint32 second_mode;
    uint32 address;
    uint32 index;

    FUNCTION_MARKER(0x800C7B68, "roll");
    ClearImage((PSX_RECT *)psx_addr(0x800C5998, 8), 0, 0, 0);
    hash = r_u32(actor_address + 0x38);
    flags = r_u32(0x800ADB44);
    w_u32(0x800ADAB8, 1);
    w_u32(0x800ADB44, flags | 0x104A2000);
    key = resource_key(hash, 114);
    data_address = find_resource_buffer(key);
    w_u32(actor_address + 0x3C, data_address);
    if (!data_address)
        report_assertion(0x800CC11C, 222);
    data_address = r_u32(actor_address + 0x3C);
    w_u32(actor_address + 0x28, 0);
    w_u32(actor_address + 0x40, data_address + 4);
    y = r_u16(0x800C5992);
    x = r_u16(0x800C5990);
    common_mode = 0xE1000100 | ((y >> 4) & 16) | ((y & 0x200) << 2);
    first_mode = common_mode | ((x & 0x3FF) >> 6);
    second_mode = common_mode | (((x + 256) & 0x3FF) >> 6);
    address = 0x800CC240;
    for (index = 0; index < 2; ++index)
    {
        w_u8(address + 3, 1);
        w_u32(address + 4, first_mode);
        w_u8(address + 11, 1);
        w_u32(address + 12, second_mode);
        address += 56;
    }
    return 0;
}

uint32 roll_create_telop(uint32 message_id)
{
    uint32 actor_address;
    uint32 value;

    FUNCTION_MARKER(0x800C7CB4, "roll");
    actor_address = actor_new(5, 72);
    if (!actor_address)
        return 0;
    actor_set_named(actor_address, 0x800C78C4, 0x800C7B38, 0x800CC11C);
    w_u32(actor_address + 0x20, message_id);
    value = roll_option_integer(112);
    w_u32(actor_address + 0x44, value);
    value = gcl_option_integer_or(102, 30);
    w_u32(actor_address + 0x30, value);
    value = gcl_option_integer_or(100, 150);
    w_u32(actor_address + 0x34, value);
    value = roll_option_integer(116);
    w_u32(actor_address + 0x38, value);
    roll_initialize_telop(actor_address);
    return actor_address;
}

uint32 roll_decode_telop_frame(uint32 frame_address)
{
    uint16 rectangle[4];
    uint32 source_address;
    uint32 first_word;
    uint32 second_word;
    uint32 row_address;
    sint32 width;
    sint32 height;
    sint32 remaining;

    FUNCTION_MARKER(0x800C7634, "roll");
    ClearImage((PSX_RECT *)psx_addr(0x800C5998, 8), 0, 0, 0);
    source_address = frame_address + 40;
    roll_clear_scanline_buffer();
    width = r_s16(frame_address);
    height = r_s16(frame_address + 2);
    (void)r_masked_u32(0x800C5990, 15);
    first_word = r_masked_u32(0x800C5990, 15);
    (void)r_masked_u32(0x800C5994, 15);
    second_word = r_masked_u32(0x800C5994, 15);
    rectangle[0] = (uint16)first_word;
    rectangle[1] = (uint16)((first_word >> 16) + (160 - height) / 2);
    rectangle[2] = (uint16)second_word;
    rectangle[3] = (uint16)(second_word >> 16);
    remaining = r_s16(frame_address + 2);
    row_address = 0x800CC2B0 + (uint32)((320 - width) / 2) * 2;
    while (remaining > 0)
    {
        width = r_s16(frame_address);
        source_address = roll_decode_row(0x1F800000, source_address, (uint32)(width / 2));
        width = r_s16(frame_address);
        roll_expand_palette_pairs(row_address, 0x1F800000, frame_address + 4, (uint32)width, source_address);
        DrawSync(0);
        function_80094b20(xport_host_ref(rectangle), 0x800CC2B0);
        --remaining;
        rectangle[1] = (uint16)(rectangle[1] + 1);
    }
    return frame_address + 40 + r_u32(frame_address + 36);
}

uint32 roll_clear_scanline_buffer(void)
{
    uint32 address;
    uint32 index;

    FUNCTION_MARKER(0x800C75FC, "roll");
    address = 0x800CC2B0;
    for (index = 0; index < 40; ++index)
    {
        w_u32(address + 12, 0);
        w_u32(address + 8, 0);
        w_u32(address + 4, 0);
        w_u32(address, 0);
        address += 16;
    }
    return address + 4;
}

uint32 roll_link_frame_sprites(uint32 packets_address, uint32 draw_modes_address, uint32 ordering_address, uint32 brightness)
{
    uint32 index;
    uint32 packet_address;
    uint32 draw_mode_address;
    uint32 tag;
    uint32 head;
    uint32 linked;
    uint32 result;

    FUNCTION_MARKER(0x800C7794, "roll");
    for (index = 0; index < 2; ++index)
    {
        packet_address = packets_address + index * 20;
        draw_mode_address = draw_modes_address + index * 8;
        w_u8(packet_address + 3, 4);
        tag = r_u32(packet_address);
        w_u8(packet_address + 7, 100);
        w_u8(packet_address + 4, brightness);
        w_u8(packet_address + 5, brightness);
        w_u8(packet_address + 6, brightness);
        w_u16(packet_address + 8, index ? 256 : 0);
        w_u16(packet_address + 10, 24);
        w_u8(packet_address + 12, 0);
        w_u8(packet_address + 13, 0);
        w_u16(packet_address + 16, index ? 64 : 256);
        w_u16(packet_address + 18, 160);
        head = r_u32(ordering_address);
        w_u32(packet_address, (tag & 0xFF000000) | (head & 0xFFFFFF));
        head = r_u32(ordering_address);
        linked = (head & 0xFF000000) | (packet_address & 0xFFFFFF);
        w_u32(ordering_address, linked);
        tag = r_u32(draw_mode_address);
        w_u32(draw_mode_address, (tag & 0xFF000000) | (linked & 0xFFFFFF));
        head = r_u32(ordering_address);
        result = (head & 0xFF000000) | (draw_mode_address & 0xFFFFFF);
        w_u32(ordering_address, result);
    }
    return result;
}

uint32 roll_build_dynamic_segment(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address)
{
    uint16 first[4];
    uint16 second[4];
    uint16 *vector;
    uint32 group;
    uint32 word;
    uint32 address;
    uint32 left_address;
    uint32 lane;
    uint32 value;
    uint32 right;
    uint32 mask;
    sint32 first_y;
    sint32 second_y;
    sint32 height;
    sint32 y;

    FUNCTION_MARKER(0x800C7FD4, "roll");
    if (matrix_address)
    {
        set_transform_matrix(xport_guest_ref(matrix_address));
        transform_short_vectors(xport_guest_ref(first_address), xport_host_ref(first), 1);
        transform_short_vectors(xport_guest_ref(second_address), xport_host_ref(second), 1);
    }
    else
    {
        for (group = 0; group < 2; ++group)
        {
            vector = group ? second : first;
            for (word = 0; word < 2; ++word)
            {
                address = (group ? second_address : first_address) + word * 4;
                left_address = address + 3;
                lane = left_address & 3;
                value = r_masked_u32(left_address & 0xFFFFFFFC, (1 << (lane + 1)) - 1);
                value <<= (3 - lane) * 8;
                lane = address & 3;
                right = r_masked_u32(address & 0xFFFFFFFC, (0xF << lane) & 0xF);
                mask = 0xFFFFFFFF >> (lane * 8);
                value = (value & ~mask) | (right >> (lane * 8));
                vector[word * 2] = (uint16)value;
                vector[word * 2 + 1] = (uint16)(value >> 16);
            }
        }
    }
    first_y = (sint16)first[1];
    second_y = (sint16)second[1];
    height = first_y - second_y;
    y = second_y;
    if (height <= 0)
    {
        y = first_y;
        height = -height;
    }
    w_u16(destination_address, first[0]);
    w_u16(destination_address + 2, first[2]);
    w_u16(destination_address + 8, second[0]);
    w_u16(destination_address + 12, (uint32)y);
    w_u16(destination_address + 4, (uint32)y);
    w_u16(destination_address + 14, (uint32)height);
    w_u16(destination_address + 6, (uint32)height);
    w_u16(destination_address + 10, second[2]);
    return normalize_dynamic_segment(destination_address, destination_address);
}

uint32 roll_destroy_actors_for_arrays(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result)
{
    uint32 entry_address;
    uint32 index;
    uint32 resource_address;
    uint32 result;

    FUNCTION_MARKER(0x800C8294, "roll");
    if (incoming_result)
    {
        entry_address = 0x800C04EC;
        for (index = 0; index < 16; ++index)
        {
            if (r_u32(entry_address))
            {
                resource_address = r_u32(entry_address + 8);
                if (resource_address & 0x80000000)
                    result = address_in_stride16_array(resource_address, stride16_count, stride16_first);
                else
                    result = cached_address_in_stride48_array(resource_address, stride48_count, stride48_first);
                if (result)
                    request_actor_destruction(r_u32(entry_address));
            }
            entry_address += 16;
        }
    }
    result = r_u32(0x800A1B98);
    if (result)
    {
        entry_address = 0x800C05EC;
        for (index = 0; index < 8; ++index)
        {
            result = r_u32(entry_address);
            if (result)
            {
                resource_address = r_u32(entry_address + 8);
                result = cached_address_in_stride48_array(resource_address, stride48_count, stride48_first);
                if (result)
                    result = request_actor_destruction(r_u32(entry_address));
            }
            entry_address += 16;
        }
    }
    return result;
}
