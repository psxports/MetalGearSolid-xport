#include "common.h"
#include "batch.h"
#include "psx.h"
#include <string.h>
#include <stdlib.h>
#include <stdarg.h>

typedef struct FORMAT_STRING_ARGUMENTS
{
    va_list values;
} FORMAT_STRING_ARGUMENTS;

static sint32 format_string_read_argument(void *context, PsxFormatArgumentKind kind,
    PsxFormatArgument *argument)
{
    FORMAT_STRING_ARGUMENTS *arguments = (FORMAT_STRING_ARGUMENTS *)context;
    switch (kind)
    {
    case PSX_FORMAT_SIGNED_WORD:
        argument->value = (uint32)va_arg(arguments->values, sint32);
        return 1;
    case PSX_FORMAT_UNSIGNED_WORD:
    case PSX_FORMAT_POINTER_WORD:
        argument->value = va_arg(arguments->values, uint32);
        return 1;
    case PSX_FORMAT_STRING_REFERENCE:
        argument->reference = xport_host_ref((void *)va_arg(arguments->values, const char *));
        return 1;
    case PSX_FORMAT_COUNT16_REFERENCE:
        argument->reference = xport_host_ref(va_arg(arguments->values, sint16 *));
        return 1;
    case PSX_FORMAT_COUNT32_REFERENCE:
        argument->reference = xport_host_ref(va_arg(arguments->values, sint32 *));
        return 1;
    default:
        return 0;
    }
}

uint32 format_string(char *destination, const char *format, ...)
{
    FORMAT_STRING_ARGUMENTS arguments;
    uint32 result;
    va_start(arguments.values, format);
    result = psx_format_arguments(xport_host_ref(destination), xport_host_ref((void *)format),
        xport_guest_ref(0x800A68B0), format_string_read_argument, &arguments);
    va_end(arguments.values);
    return result;
}

typedef struct GUEST_FORMAT_ARGUMENTS
{
    const uint32 *words;
    uint32 count;
    uint32 next;
} GUEST_FORMAT_ARGUMENTS;

static sint32 guest_format_read_argument(void *context, PsxFormatArgumentKind kind,
    PsxFormatArgument *argument)
{
    GUEST_FORMAT_ARGUMENTS *arguments = (GUEST_FORMAT_ARGUMENTS *)context;
    uint32 word;

    if (!arguments->words || arguments->next >= arguments->count)
        return 0;
    switch (kind)
    {
    case PSX_FORMAT_SIGNED_WORD:
    case PSX_FORMAT_UNSIGNED_WORD:
    case PSX_FORMAT_POINTER_WORD:
        word = arguments->words[arguments->next++];
        argument->value = word;
        return 1;
    case PSX_FORMAT_STRING_REFERENCE:
    case PSX_FORMAT_COUNT16_REFERENCE:
    case PSX_FORMAT_COUNT32_REFERENCE:
        word = arguments->words[arguments->next++];
        argument->reference = xport_guest_ref(word);
        return 1;
    default:
        return 0;
    }
}

uint32 draw_ui_text(uint32 format_address, const uint32 *argument_words, uint32 argument_count)
{
    GUEST_FORMAT_ARGUMENTS arguments;
    arguments.words = argument_words;
    arguments.count = argument_count;
    arguments.next = 0;
    return draw_ui_text_arguments(xport_guest_ref(format_address), guest_format_read_argument, &arguments);
}

sint32 mesh_primitive_offset(uint32 mesh_resource_address)
{
    uint32 flags;
    sint32 offset;

    /* Original occurrences
     * SLUS_005.94:0x800335D8
     * s03c:0x800D07B8
     * s07b:0x800D5778
     * s11d:0x800D0C5C
     */
    flags = r_u32(mesh_resource_address);
    if ((flags & 0x300) == 0)
        return 0;
    offset = 250 * (4 - ((flags >> 12) & 3));
    return (flags & 0x100) ? offset : -offset;
}

uint32 get_sprite_resource(uint32 index)
{
    uint32 table_address;

    /* Original occurrences
     * SLUS_005.94:0x800401F4
     * SLUS_005.94:0x8004020C
     */
    table_address = r_u32(0x800AE264);
    return r_u32(table_address + (index << 2));
}

/* Native font references are handles, never guest or narrowed host addresses */
typedef struct FONT_RECTANGLE_REFERENCE
{
    uint32 reference;
    uint8 bytes[8];
    struct FONT_RECTANGLE_REFERENCE *next;
} FONT_RECTANGLE_REFERENCE;

static FONT_RECTANGLE_REFERENCE *font_rectangles;
static uint32 next_font_rectangle_reference = 0x40000000;

uint32 retain_font_rectangle(const uint32 rectangle_words[2])
{
    FONT_RECTANGLE_REFERENCE *entry;

    if (next_font_rectangle_reference >= 0x80000000)
        abort();
    entry = (FONT_RECTANGLE_REFERENCE *)malloc(sizeof(*entry));
    if (!entry)
        abort();
    entry->reference = next_font_rectangle_reference++;
    xport_store_le32(entry->bytes, rectangle_words[0]);
    xport_store_le32(entry->bytes + 4, rectangle_words[1]);
    entry->next = font_rectangles;
    font_rectangles = entry;
    return entry->reference;
}

const uint8 *find_native_font_rectangle(uint32 reference)
{
    FONT_RECTANGLE_REFERENCE *entry;

    for (entry = font_rectangles; entry; entry = entry->next)
    {
        if (entry->reference == reference)
            return entry->bytes;
    }
    return NULL;
}

void release_font_rectangle(uint32 reference)
{
    FONT_RECTANGLE_REFERENCE **link;
    FONT_RECTANGLE_REFERENCE *entry;

    link = &font_rectangles;
    while (*link)
    {
        entry = *link;
        if (entry->reference == reference)
        {
            *link = entry->next;
            free(entry);
            return;
        }
        link = &entry->next;
    }
}

sint32 clear_nine_panel_flags(uint32 actor_address)
{
    uint32 address;
    sint32 index;

    /* Original occurrences
     * preope:0x800C8120
     * preope:0x800CA37C
     */
    address = actor_address + 0x60;
    for (index = 8; index >= 0; --index)
    {
        w_u32(address, 0);
        address -= 4;
    }
    return index;
}

void destroy_actor_primitive_pair(uint32 actor_address)
{
    uint32 primitive_address;

    /* Original occurrences
     * demosel:0x800C7FF4
     * preope:0x800C6D80
     */
    primitive_address = r_u32(actor_address + 0x24);
    if (primitive_address)
    {
        graphics_dequeue_primitive(primitive_address);
        graphics_free_primitive(primitive_address);
    }
    primitive_address = r_u32(actor_address + 0x28);
    if (primitive_address)
    {
        graphics_dequeue_primitive(primitive_address);
        graphics_free_primitive(primitive_address);
    }
}

uint32 copy_card_directory_suffix(uint32 destination_address, uint32 record_address)
{
    uint32 source_address;

    /* Original occurrences
     * SLUS_005.94:0x8004E0A4
     * camera:0x800C919C
     */
    source_address = record_address + 12;
    if (!destination_address || !source_address)
        return 0;
    strcpy((char *)psx_addr(destination_address, 32), (const char *)psx_addr(source_address, 16));
    return destination_address;
}

uint32 set_quad_texture(uint32 texture_hash, uint32 packet_address)
{
    uint32 texture_address;
    uint32 u;
    uint32 v;
    uint32 width;
    uint32 height;
    uint32 right;
    uint32 bottom;
    uint32 texture_page;
    uint32 palette;

    /* Original occurrences
     * option:0x800C7164
     * rank:0x800C9D20
     * title:0x800C6CB4
     */
    texture_address = find_texture(texture_hash);
    u = r_u8(texture_address + 8);
    width = r_u8(texture_address + 0x0A);
    v = r_u8(texture_address + 9);
    height = r_u8(texture_address + 0x0B);
    right = u + width + 1;
    w_u8(packet_address + 0x0D, v);
    w_u8(packet_address + 0x15, v);
    bottom = v + height + 1;
    w_u8(packet_address + 0x0C, u);
    w_u8(packet_address + 0x14, right);
    w_u8(packet_address + 0x1C, u);
    w_u8(packet_address + 0x1D, bottom);
    w_u8(packet_address + 0x24, right);
    w_u8(packet_address + 0x25, bottom);
    texture_page = r_u16(texture_address + 4);
    w_u16(packet_address + 0x16, texture_page);
    palette = r_u16(texture_address + 6);
    w_u16(packet_address + 0x0E, palette);
    return palette;
}

uint32 draw_textured_sprite(uint32 packet_address, uint32 x, uint32 y, uint32 texture_hash, uint32 color, uint32 ordering_address)
{
    uint32 texture_address;
    uint32 palette;
    uint32 packet_tag;
    uint32 head_tag;
    uint32 texture_page;

    /* Original occurrences
     * SLUS_005.94:0x80038C0C
     * abst:0x800D0EF8
     * change:0x800C6C88
     * demosel:0x800C89E4
     * s01a:0x800C67D4
     * s03d:0x800C8604
     * title:0x800D5620
     * vr01:0x800E1084
     * vr02:0x800E1084
     * vr03:0x800E1084
     * vr04:0x800E1084
     * vr05:0x800E1BA0
     * vr06:0x800E1FD0
     * vr07:0x800E1084
     * vr08:0x800E1084
     * vr09:0x800E3EC8
     * vr10:0x800E74EC
     */
    texture_address = find_texture(texture_hash);
    w_u16(packet_address + 8, x);
    w_u16(packet_address + 0x0A, y);
    w_u8(packet_address + 0x0C, r_u8(texture_address + 8));
    w_u8(packet_address + 0x0D, r_u8(texture_address + 9));
    w_u16(packet_address + 0x10, r_u8(texture_address + 0x0A) + 1);
    w_u16(packet_address + 0x12, r_u8(texture_address + 0x0B) + 1);
    palette = r_u16(texture_address + 6);
    w_u8(packet_address + 3, 4);
    packet_tag = r_u32(packet_address);
    w_u32(packet_address + 4, color);
    w_u8(packet_address + 7, 0x64);
    w_u16(packet_address + 0x0E, palette);
    head_tag = r_u32(ordering_address);
    w_u32(packet_address, (packet_tag & 0xFF000000) | (head_tag & 0x00FFFFFF));
    head_tag = r_u32(ordering_address);
    w_u32(ordering_address, (head_tag & 0xFF000000) | (packet_address & 0x00FFFFFF));
    w_u8(packet_address + 0x17, 1);
    texture_page = r_u16(texture_address + 4);
    packet_tag = r_u32(packet_address + 0x14);
    w_u32(packet_address + 0x18, (texture_page & 0x09FF) | 0xE1000400);
    head_tag = r_u32(ordering_address);
    w_u32(packet_address + 0x14, (packet_tag & 0xFF000000) | (head_tag & 0x00FFFFFF));
    head_tag = r_u32(ordering_address);
    w_u32(ordering_address, (head_tag & 0xFF000000) | ((packet_address + 0x14) & 0x00FFFFFF));
    return packet_address + 0x1C;
}


uint32 request_demo_from_script(void)
{
    uint32 request_id;
    uint32 script_address;

    /* Original occurrences
     * abst:0x800C6CC4
     * rank:0x800C5A94
     */
    request_id = gcl_next_integer();
    script_address = gcl_next_parameter();
    queue_demo_request(request_id, script_address, 1);
    return script_address;
}

uint32 update_demo_loader(uint32 actor_address)
{
    uint32 flags;

    /* Original occurrences
     * abst:0x800C6D10
     * rank:0x800C5AE0
     */
    flags = r_u32(0x800ADB48);
    w_u32(0x800AE168, 0);
    if (flags)
    {
        return request_actor_destruction(actor_address);
    }
    return 0;
}

uint32 finish_logo_actor(void)
{
    /* Original occurrences
     * abst:0x800D1810
     * change:0x800C75A0
     * demosel:0x800C92FC
     * title:0x800D5F38
     */
    w_u32(0x8009FBB0, 2);
    return 2;
}

uint32 link_fullscreen_shade(uint32 actor_address, uint32 ordering_address, uint32 color)
{
    uint32 packet_address;
    uint32 mode_address;
    uint32 packet_tag;
    uint32 head_tag;
    uint32 frame;
    uint32 result;

    /* Original occurrences
     * abst:0x800D159C
     * change:0x800C732C
     * demosel:0x800C9088
     * title:0x800D5CC4
     */
    frame = r_u32(0x800AE0A0);
    packet_address = actor_address + (frame << 4) + 0x1478;
    w_u8(packet_address + 3, 3);
    w_u32(packet_address + 4, (color << 16) | (color << 8) | color);
    w_u8(packet_address + 7, 0x62);
    w_u16(packet_address + 0x0C, 320);
    packet_tag = r_u32(packet_address);
    w_u16(packet_address + 8, 0);
    w_u16(packet_address + 0x0A, 0);
    w_u16(packet_address + 0x0E, 240);
    head_tag = r_u32(ordering_address);
    w_u32(packet_address, (packet_tag & 0xFF000000) | (head_tag & 0x00FFFFFF));
    head_tag = r_u32(ordering_address);
    frame = r_u32(0x800AE0A0);
    mode_address = actor_address + (frame << 3) + 0x1498;
    w_u32(ordering_address, (head_tag & 0xFF000000) | (packet_address & 0x00FFFFFF));
    w_u8(mode_address + 3, 1);
    packet_tag = r_u32(mode_address);
    w_u32(mode_address + 4, 0xE1000640);
    head_tag = r_u32(ordering_address);
    w_u32(mode_address, (packet_tag & 0xFF000000) | (head_tag & 0x00FFFFFF));
    head_tag = r_u32(ordering_address);
    result = (head_tag & 0xFF000000) | (mode_address & 0x00FFFFFF);
    w_u32(ordering_address, result);
    return result;
}

uint32 initialize_black_textured_quad(uint32 packet_address, uint32 x0, uint32 y0, uint32 x1, uint32 y1, uint32 semi_transparent)
{
    /* Original occurrences
     * abst:0x800C946C
     * abst:0x800CCF74
     * abst:0x800D036C
     */
    w_u8(packet_address + 3, 9);
    w_u8(packet_address + 7, 0x2C);
    w_u8(packet_address + 4, 0);
    w_u8(packet_address + 5, 0);
    w_u8(packet_address + 6, 0);
    w_u16(packet_address + 8, x0);
    w_u16(packet_address + 0x0A, y0);
    w_u16(packet_address + 0x12, y0);
    w_u16(packet_address + 0x18, x0);
    w_u16(packet_address + 0x10, x1);
    w_u16(packet_address + 0x1A, y1);
    w_u16(packet_address + 0x20, x1);
    w_u16(packet_address + 0x22, y1);
    SetSemiTrans(psx_addr(packet_address, 8), semi_transparent);
    return semi_transparent ? 0x2E : 0x2C;
}
#include <stdlib.h>
#include <string.h>

uint32 set_font_array_28_palette(uint32 actor_address, uint32 font_index, uint32 color)
{
    uint32 font_address;

    /* Original occurrences
     * abst:0x800CA47C
     * change:0x800C6208
     */
    font_address = actor_address + font_index * 44u + 0x28;
    font_set_palette(xport_guest_ref(font_address), 0, color, 0);
    return font_upload_palette(xport_guest_ref(font_address));
}

uint32 set_font_array_2d0_palette(uint32 actor_address, uint32 font_index, uint32 color)
{
    uint32 font_address;

    /* Original occurrences
     * preope:0x800C80C0
     * preope:0x800CA31C
     */
    font_address = actor_address + font_index * 44u + 0x2D0;
    font_set_palette(xport_guest_ref(font_address), 0, color, 0);
    return font_upload_palette(xport_guest_ref(font_address));
}

uint32 set_font_array_324_palette(uint32 actor_address, uint32 font_index, uint32 color)
{
    uint32 font_address;

    /* Original occurrences
     * abst:0x800CE738
     * demosel:0x800C6238
     */
    font_address = actor_address + font_index * 44u + 0x324;
    font_set_palette(xport_guest_ref(font_address), 0, color, 0);
    return font_upload_palette(xport_guest_ref(font_address));
}

uint32 build_texture_quad(uint32 unused_argument, uint32 texture_address, uint32 packet_address, uint32 u, uint32 v, uint32 width, uint32 height, uint32 x, uint32 y)
{
    /* Original occurrences
     * selectvr:0x800CC368
     * vr01:0x800DB9E0
     * vr02:0x800DB9E0
     * vr03:0x800DB9E0
     * vr04:0x800DB9E0
     * vr05:0x800DC4FC
     * vr06:0x800DC92C
     * vr07:0x800DB9E0
     * vr08:0x800DB9E0
     * vr09:0x800DE824
     * vr10:0x800E1E48
     * vrdemo:0x800C84F0
     */
    uint32 texture_u;
    uint32 texture_v;
    uint32 value;

    (void)unused_argument;
    w_u8(packet_address + 3, 9);
    w_u8(packet_address + 7, 0x2C);
    value = r_u8(texture_address + 8) + u;
    w_u8(packet_address + 0x1C, value);
    w_u8(packet_address + 0x0C, value);
    value = r_u8(texture_address + 9) + v;
    w_u8(packet_address + 0x15, value);
    w_u8(packet_address + 0x0D, value);
    texture_u = r_u8(texture_address + 8);
    texture_v = r_u8(texture_address + 9);
    w_u8(packet_address + 4, 0);
    w_u8(packet_address + 5, 0);
    w_u8(packet_address + 6, 0);
    w_u16(packet_address + 0x18, x);
    w_u16(packet_address + 8, x);
    w_u16(packet_address + 0x12, y);
    w_u16(packet_address + 0x0A, y);
    w_u16(packet_address + 0x20, x + 160);
    w_u16(packet_address + 0x10, x + 160);
    w_u16(packet_address + 0x22, y + 112);
    w_u16(packet_address + 0x1A, y + 112);
    value = u + texture_u + width;
    w_u8(packet_address + 0x24, value);
    w_u8(packet_address + 0x14, value);
    value = v + texture_v + height;
    w_u8(packet_address + 0x25, value);
    w_u8(packet_address + 0x1D, value);
    value = r_u16(texture_address + 6);
    w_u16(packet_address + 0x0E, value);
    value = r_u16(texture_address + 4);
    w_u16(packet_address + 0x16, value);
    value = r_u8(packet_address + 7) | 2;
    w_u8(packet_address + 7, value);
    return value;
}

uint32 initialize_menu_texture_pair(uint32 record_address, const uint32 *availability_override, uint32 flags)
{
    /* Original occurrences
     * selectvr:0x800CD9F4
     * vr01:0x800E0F20
     * vr02:0x800E0F20
     * vr03:0x800E0F20
     * vr04:0x800E0F20
     * vr05:0x800E1A3C
     * vr06:0x800E1E6C
     * vr07:0x800E0F20
     * vr08:0x800E0F20
     * vr09:0x800E3D64
     * vr10:0x800E7388
     * vrdemo:0x800C9B7C
     */
    uint32 texture_hash;
    uint32 texture_address;
    uint32 page_texture;
    uint32 clut_texture;
    uint32 u;
    uint32 v;
    uint32 width;
    uint32 height;
    uint32 right;
    uint32 bottom;
    uint32 page;
    uint32 clut;
    uint32 code;
    uint32 availability;
    uint32 override_value;

    texture_hash = r_u32(record_address + 0x10);
    w_u8(record_address + 0x22, flags);
    w_u16(record_address + 0x20, 0);
    texture_address = find_texture(texture_hash);
    w_u32(record_address + 0x24, texture_address);
    w_u8(record_address + 0x2B, 9);
    w_u8(record_address + 0x53, 9);
    texture_address = r_u32(record_address + 0x24);
    w_u8(record_address + 0x2F, 0x2C);
    w_u8(record_address + 0x57, 0x2C);
    w_u8(record_address + 0x2C, 74);
    w_u8(record_address + 0x2D, 118);
    w_u8(record_address + 0x2E, 100);
    w_u8(record_address + 0x54, 74);
    w_u8(record_address + 0x55, 118);
    w_u8(record_address + 0x56, 100);
    u = r_u8(texture_address + 8);
    width = r_u8(texture_address + 10);
    v = r_u8(texture_address + 9);
    height = r_u8(texture_address + 11);
    texture_address = r_u32(record_address + 0x24);
    right = u + width;
    w_u8(record_address + 0x35, v);
    w_u8(record_address + 0x3D, v);
    bottom = v + height;
    w_u8(record_address + 0x34, u);
    w_u8(record_address + 0x3C, right);
    w_u8(record_address + 0x44, u);
    w_u8(record_address + 0x45, bottom);
    w_u8(record_address + 0x4C, right);
    w_u8(record_address + 0x4D, bottom);
    page = r_u16(texture_address + 4);
    texture_address = r_u32(record_address + 0x24);
    w_u16(record_address + 0x3E, page);
    clut = r_u16(texture_address + 6);
    texture_address = r_u32(record_address + 0x24);
    w_u16(record_address + 0x36, clut);
    u = r_u8(texture_address + 8);
    width = r_u8(texture_address + 10);
    v = r_u8(texture_address + 9);
    height = r_u8(texture_address + 11);
    w_u8(record_address + 0x5C, u);
    page_texture = r_u32(record_address + 0x24);
    w_u8(record_address + 0x5D, v);
    w_u8(record_address + 0x65, v);
    bottom = v + height;
    w_u8(record_address + 0x6D, bottom);
    w_u8(record_address + 0x75, bottom);
    clut_texture = r_u32(record_address + 0x24);
    right = u + width;
    w_u8(record_address + 0x64, right);
    w_u8(record_address + 0x6C, u);
    w_u8(record_address + 0x74, right);
    page = r_u16(page_texture + 4);
    w_u16(record_address + 0x66, page);
    code = r_u8(record_address + 0x2F);
    clut = r_u16(clut_texture + 6);
    availability = r_u32(record_address + 0x14);
    w_u8(record_address + 0x2F, code | 2);
    code = r_u8(record_address + 0x57);
    w_u16(record_address + 0x5E, clut);
    w_u8(record_address + 0x57, code | 2);
    if ((sint32)availability > 0 && availability_override != 0)
    {
        override_value = *availability_override;
        if (override_value != 0)
            w_u32(record_address + 0x14, override_value);
    }
    return r_s32(record_address + 0x14) > 0;
}

uint32 execute_menu_record(uint32 record_address, uint32 incoming_result)
{
    /* Original occurrences
     * selectvr:0x800CD664
     * vr01:0x800E0B90
     * vr02:0x800E0B90
     * vr03:0x800E0B90
     * vr04:0x800E0B90
     * vr05:0x800E16AC
     * vr06:0x800E1ADC
     * vr07:0x800E0B90
     * vr08:0x800E0B90
     * vr09:0x800E39D4
     * vr10:0x800E6FF8
     * vrdemo:0x800C97EC
     */
    uint32 procedure;

    procedure = r_u32(record_address + 0x14);
    if (procedure)
        return gcl_exec_procedure(procedure, 0, NULL);
    return incoming_result;
}

uint32 update_menu_quad_rectangle(uint32 actor_address, XportMemoryRef rectangle)
{
    /* Original occurrences
     * selectvr:0x800CD5B8
     * vr01:0x800E0AE4
     * vr02:0x800E0AE4
     * vr03:0x800E0AE4
     * vr04:0x800E0AE4
     * vr05:0x800E1600
     * vr06:0x800E1A30
     * vr07:0x800E0AE4
     * vr08:0x800E0AE4
     * vr09:0x800E3928
     * vr10:0x800E6F4C
     * vrdemo:0x800C9740
     */
    const uint16 *local_rectangle;
    uint32 packet_address;
    uint32 frame;
    uint32 first;
    uint32 second;
    uint32 result;

    local_rectangle = (const uint16 *)rectangle.host_pointer;
    frame = r_u32(0x800AE0A0);
    packet_address = actor_address + frame * 40;
    first = rectangle.kind == XPORT_MEMORY_REF_GUEST ? r_u16(rectangle.guest_address) : local_rectangle[0];
    w_u16(packet_address + 48, first);
    first = rectangle.kind == XPORT_MEMORY_REF_GUEST ? r_u16(rectangle.guest_address + 2) : local_rectangle[1];
    w_u16(packet_address + 50, first);
    first = rectangle.kind == XPORT_MEMORY_REF_GUEST ? r_u16(rectangle.guest_address) : local_rectangle[0];
    second = rectangle.kind == XPORT_MEMORY_REF_GUEST ? r_u16(rectangle.guest_address + 4) : local_rectangle[2];
    w_u16(packet_address + 56, first + second - 1);
    first = rectangle.kind == XPORT_MEMORY_REF_GUEST ? r_u16(rectangle.guest_address + 2) : local_rectangle[1];
    w_u16(packet_address + 58, first);
    first = rectangle.kind == XPORT_MEMORY_REF_GUEST ? r_u16(rectangle.guest_address) : local_rectangle[0];
    w_u16(packet_address + 64, first);
    first = rectangle.kind == XPORT_MEMORY_REF_GUEST ? r_u16(rectangle.guest_address + 2) : local_rectangle[1];
    second = rectangle.kind == XPORT_MEMORY_REF_GUEST ? r_u16(rectangle.guest_address + 6) : local_rectangle[3];
    w_u16(packet_address + 66, first + second - 1);
    first = rectangle.kind == XPORT_MEMORY_REF_GUEST ? r_u16(rectangle.guest_address) : local_rectangle[0];
    second = rectangle.kind == XPORT_MEMORY_REF_GUEST ? r_u16(rectangle.guest_address + 4) : local_rectangle[2];
    w_u16(packet_address + 72, first + second - 1);
    first = rectangle.kind == XPORT_MEMORY_REF_GUEST ? r_u16(rectangle.guest_address + 2) : local_rectangle[1];
    second = rectangle.kind == XPORT_MEMORY_REF_GUEST ? r_u16(rectangle.guest_address + 6) : local_rectangle[3];
    result = first + second - 1;
    w_u16(packet_address + 74, result);
    return result;
}

uint32 advance_menu_rectangle(uint32 destination_address, uint32 current_address, uint32 target_address)
{
    /* Original occurrences
     * selectvr:0x800CD48C
     * selectvr:0x800D3530
     * vr01:0x800E09B8
     * vr02:0x800E09B8
     * vr03:0x800E09B8
     * vr04:0x800E09B8
     * vr05:0x800E14D4
     * vr06:0x800E1904
     * vr07:0x800E09B8
     * vr08:0x800E09B8
     * vr09:0x800E37FC
     * vr10:0x800E6E20
     * vrdemo:0x800C9614
     * vrdemo:0x800CB178
     */
    uint32 index;
    sint32 current;
    sint32 target;
    sint32 result;

    for (index = 0; index < 4; ++index)
    {
        current = r_s16(current_address + index * 2);
        target = r_s16(target_address + index * 2);
        result = (current + target) / 2;
        if (current == target - 1)
            ++result;
        w_u16(destination_address + index * 2, (uint32)result);
    }
    return (uint32)result;
}

uint32 draw_menu_frame(uint32 packets_address, uint32 panel_address, uint32 x, uint32 y, uint32 width, uint32 height)
{
    /* Original occurrences
     * selectvr:0x800CD148
     * vr01:0x800E0674
     * vr02:0x800E0674
     * vr03:0x800E0674
     * vr04:0x800E0674
     * vr05:0x800E1190
     * vr06:0x800E15C0
     * vr07:0x800E0674
     * vr08:0x800E0674
     * vr09:0x800E34B8
     * vr10:0x800E6ADC
     * vrdemo:0x800C92D0
     */
    uint32 frame;
    uint32 slot_address;
    uint32 ordering_address;
    uint32 ordering_tag;
    uint32 packet_address;
    uint32 packet_tag;
    uint32 result;
    uint32 index;
    uint32 u;
    uint32 v;
    uint32 right;
    uint32 bottom;
    uint32 corner_x;
    uint32 corner_y;

    w_u16(panel_address + 8, x);
    x += 3;
    w_u16(panel_address + 10, y);
    y += 3;
    frame = r_u32(0x800AE0A0);
    packet_tag = r_u32(panel_address);
    slot_address = 0x800B4358 + (frame << 2);
    w_u16(panel_address + 12, width);
    w_u16(panel_address + 14, height);
    ordering_address = r_u32(slot_address);
    ordering_tag = r_u32(ordering_address);
    width -= 7;
    w_u32(panel_address, (packet_tag & 0xFF000000) | (ordering_tag & 0xFFFFFF));
    ordering_address = r_u32(slot_address);
    height -= 7;
    ordering_tag = r_u32(ordering_address);
    result = (ordering_tag & 0xFF000000) | (panel_address & 0xFFFFFF);
    w_u32(ordering_address, result);
    if ((sint32)width < 0)
        return result;
    right = x + width;
    bottom = y + height;
    for (index = 0; index < 8; ++index)
    {
        packet_address = packets_address + index * 40;
        if (index < 4)
        {
            u = (index % 2) * 10;
            v = (index / 2) * 10;
            w_u8(packet_address + 12, u - 64);
            w_u8(packet_address + 13, v - 80);
            w_u8(packet_address + 20, u - 55);
            w_u8(packet_address + 21, v - 80);
            w_u8(packet_address + 28, u - 64);
            w_u8(packet_address + 29, v - 71);
            w_u8(packet_address + 36, u - 55);
            w_u8(packet_address + 37, v - 71);
        }
        frame = r_u32(0x800AE0A0);
        slot_address = 0x800B4358 + (frame << 2);
        ordering_address = r_u32(slot_address);
        packet_tag = r_u32(packet_address);
        ordering_tag = r_u32(ordering_address);
        w_u32(packet_address, (packet_tag & 0xFF000000) | (ordering_tag & 0xFFFFFF));
        ordering_address = r_u32(slot_address);
        ordering_tag = r_u32(ordering_address);
        w_u32(ordering_address, (ordering_tag & 0xFF000000) | (packet_address & 0xFFFFFF));
    }
    w_u16(packets_address + 88, x - 9);
    w_u16(packets_address + 8, x - 9);
    w_u16(packets_address + 128, right);
    w_u16(packets_address + 48, right);
    w_u16(packets_address + 50, y - 9);
    w_u16(packets_address + 10, y - 9);
    w_u16(packets_address + 130, bottom);
    w_u16(packets_address + 90, bottom);
    for (index = 0; index < 4; ++index)
    {
        packet_address = packets_address + index * 40;
        corner_x = (uint32)r_s16(packet_address + 8);
        corner_y = (uint32)r_s16(packet_address + 10);
        w_u16(packet_address + 18, corner_y);
        w_u16(packet_address + 16, corner_x + 9);
        w_u16(packet_address + 24, corner_x);
        w_u16(packet_address + 26, corner_y + 9);
        w_u16(packet_address + 32, corner_x + 9);
        w_u16(packet_address + 34, corner_y + 9);
    }
    w_u8(packets_address + 173, 0xB0);
    w_u8(packets_address + 181, 0xB0);
    w_u16(packets_address + 170, y - 9);
    w_u16(packets_address + 178, y - 9);
    w_u16(packets_address + 186, y);
    w_u16(packets_address + 194, y);
    w_u8(packets_address + 229, 0xC3);
    w_u8(packets_address + 237, 0xC3);
    w_u16(packets_address + 226, bottom + 9);
    w_u16(packets_address + 234, bottom + 9);
    w_u8(packets_address + 172, 0xC9);
    w_u8(packets_address + 180, 0xCA);
    w_u8(packets_address + 188, 0xC9);
    w_u8(packets_address + 189, 0xB9);
    w_u8(packets_address + 196, 0xCA);
    w_u8(packets_address + 197, 0xB9);
    w_u16(packets_address + 168, x);
    w_u16(packets_address + 176, right);
    w_u16(packets_address + 184, x);
    w_u16(packets_address + 192, right);
    w_u8(packets_address + 212, 0xC9);
    w_u8(packets_address + 213, 0xBA);
    w_u8(packets_address + 220, 0xCA);
    w_u8(packets_address + 221, 0xBA);
    w_u8(packets_address + 228, 0xC9);
    w_u8(packets_address + 236, 0xCA);
    w_u16(packets_address + 208, x);
    w_u16(packets_address + 210, bottom);
    w_u16(packets_address + 216, right);
    w_u16(packets_address + 218, bottom);
    w_u16(packets_address + 224, x);
    w_u16(packets_address + 232, right);
    w_u8(packets_address + 252, 0xC0);
    w_u8(packets_address + 253, 0xB9);
    w_u8(packets_address + 268, 0xC0);
    w_u8(packets_address + 260, 0xC9);
    w_u8(packets_address + 276, 0xC9);
    w_u16(packets_address + 248, x - 9);
    w_u16(packets_address + 264, x - 9);
    w_u8(packets_address + 300, 0xD3);
    w_u8(packets_address + 316, 0xD3);
    w_u8(packets_address + 261, 0xB9);
    w_u8(packets_address + 269, 0xBA);
    w_u8(packets_address + 277, 0xBA);
    w_u16(packets_address + 250, y);
    w_u16(packets_address + 256, x);
    w_u16(packets_address + 258, y);
    w_u16(packets_address + 266, bottom);
    w_u16(packets_address + 272, x);
    w_u16(packets_address + 274, bottom);
    w_u8(packets_address + 292, 0xCA);
    w_u8(packets_address + 293, 0xB9);
    w_u8(packets_address + 301, 0xB9);
    w_u8(packets_address + 308, 0xCA);
    w_u8(packets_address + 309, 0xBA);
    w_u8(packets_address + 317, 0xBA);
    w_u16(packets_address + 288, right);
    w_u16(packets_address + 290, y);
    w_u16(packets_address + 296, right + 9);
    w_u16(packets_address + 298, y);
    w_u16(packets_address + 304, right);
    w_u16(packets_address + 306, bottom);
    w_u16(packets_address + 312, right + 9);
    w_u16(packets_address + 314, bottom);
    return right + 9;
}

uint32 initialize_menu_frame_packets(uint32 packets_address, uint32 panels_address, uint32 clut)
{
    /* Original occurrences
     * selectvr:0x800CD008
     * vr01:0x800E0534
     * vr02:0x800E0534
     * vr03:0x800E0534
     * vr04:0x800E0534
     * vr05:0x800E1050
     * vr06:0x800E1480
     * vr07:0x800E0534
     * vr08:0x800E0534
     * vr09:0x800E3378
     * vr10:0x800E699C
     * vrdemo:0x800C9190
     */
    uint32 frame;
    uint32 index;
    uint32 packet_address;
    uint32 panel_address;

    for (frame = 0; frame < 2; ++frame)
    {
        for (index = 0; index < 8; ++index)
        {
            packet_address = packets_address + frame * 320 + index * 40;
            w_u32(packet_address + 4, 0x80FFFFFF);
            w_u8(packet_address + 3, 9);
            w_u8(packet_address + 7, 0x2E);
            w_u16(packet_address + 22, 63);
            w_u16(packet_address + 14, clut);
        }
        panel_address = panels_address + frame * 16;
        w_u8(panel_address + 4, 82);
        w_u8(panel_address + 5, 164);
        w_u8(panel_address + 6, 114);
        w_u8(panel_address + 3, 3);
        w_u8(panel_address + 7, 96);
    }
    return 0;
}

uint32 execute_menu_item(uint32 record_address, uint32 incoming_result)
{
    /* Original occurrences
     * selectvr:0x800CDB58
     * vrdemo:0x800C9CE0
     */
    uint32 procedure;

    procedure = r_u32(record_address + 0x2C);
    if (procedure)
        return gcl_exec_procedure(procedure, 0, NULL);
    return incoming_result;
}

uint32 initialize_embedded_menu_packets(uint32 object_address, uint32 clut)
{
    uint32 frame;
    uint32 packet;
    uint32 address;
    uint32 panel_address;

    /* Original occurrences
     * selectvr:0x800D307C
     * vrdemo:0x800CACC4
     */
    for (frame = 0; frame < 2; ++frame)
    {
        for (packet = 0; packet < 8; ++packet)
        {
            address = object_address + frame * 320 + packet * 40;
            w_u32(address + 40, 0x80FFFFFF);
            w_u8(address + 39, 9);
            w_u8(address + 43, 0x2E);
            w_u16(address + 58, 63);
            w_u16(address + 50, clut);
        }
        panel_address = object_address + frame * 16;
        w_u8(panel_address + 680, 0x52);
        w_u8(panel_address + 681, 0xA4);
        w_u8(panel_address + 682, 0x72);
        w_u8(panel_address + 679, 3);
        w_u8(panel_address + 683, 0x60);
    }
    return 0;
}

uint32 draw_animated_text(uint32 output_address, uint32 control_address)
{
    /* Original occurrences
     * selectvr:0x800CFF08
     * SLUS_005.94:0x8004CCC4
     */
    uint32 phase;
    uint32 data_address;
    uint32 text_address;
    uint32 layout[4];

    phase = r_u32(control_address);
    data_address = r_u32(control_address + 12);
    if (phase == 1)
    {
        advance_value_delta_pairs(data_address + 8, 2);
        w_u32(data_address + 24, 0x003D482E);
    }
    layout[0] = (uint32)r_s16(data_address + 10);
    layout[1] = (uint32)r_s16(data_address + 18);
    layout[2] = 18;
    layout[3] = r_u32(data_address + 24) | 0x66000000;
    text_address = r_u32(data_address + 4);
    return draw_small_text(output_address, xport_host_ref(layout), xport_guest_ref(text_address));
}

uint32 draw_animated_line(uint32 output_address, uint32 control_address)
{
    /* Original occurrences
     * selectvr:0x800CFF94
     * SLUS_005.94:0x8004CD50
     */
    uint32 phase;
    uint32 data_address;
    uint32 current;
    uint32 endpoint;
    uint32 packet_address;
    uint32 value;
    uint32 last_y;
    uint32 packet_tag;
    uint32 ordering_address;
    uint32 ordering_tag;
    uint32 result;

    phase = r_u32(control_address);
    data_address = r_u32(control_address + 12);
    if (phase == 1)
        advance_value_delta_pairs(data_address + 4, 4);
    current = r_u32(data_address + 4);
    endpoint = r_u32(data_address + 20);
    if (current == endpoint)
    {
        current = r_u32(data_address + 12);
        endpoint = r_u32(data_address + 28);
        if (current == endpoint)
            return endpoint;
    }
    packet_address = r_u32(output_address);
    w_u32(output_address, packet_address + 16);
    value = r_u32(data_address + 36);
    w_u32(packet_address + 4, value);
    value = (uint32)r_s16(data_address + 6);
    w_u16(packet_address + 8, value);
    value = (uint32)r_s16(data_address + 14);
    w_u16(packet_address + 10, value);
    value = (uint32)r_s16(data_address + 22);
    w_u16(packet_address + 12, value);
    last_y = (uint32)r_s16(data_address + 30);
    w_u8(packet_address + 3, 3);
    packet_tag = r_u32(packet_address);
    w_u8(packet_address + 7, 0x40);
    w_u16(packet_address + 14, last_y);
    ordering_address = r_u32(output_address + 4);
    ordering_tag = r_u32(ordering_address);
    w_u32(packet_address, (packet_tag & 0xFF000000) | (ordering_tag & 0xFFFFFF));
    ordering_address = r_u32(output_address + 4);
    ordering_tag = r_u32(ordering_address);
    result = (ordering_tag & 0xFF000000) | (packet_address & 0xFFFFFF);
    w_u32(ordering_address, result);
    return result;
}

uint32 draw_animated_panel(uint32 output_address, uint32 control_address)
{
    /* Original occurrences
     * selectvr:0x800D0098
     * SLUS_005.94:0x8004CE54
     */
    uint32 phase;
    uint32 data_address;
    sint32 x;
    sint32 y;
    sint32 width;
    sint32 height;
    uint32 packet_address;
    uint32 code;
    uint32 ordering_address;
    uint32 packet_tag;
    uint32 ordering_tag;
    uint32 result;

    phase = r_u32(control_address);
    data_address = r_u32(control_address + 12);
    if (phase == 1)
        advance_value_delta_pairs(data_address + 4, 4);
    x = r_s16(data_address + 6);
    width = r_s32(data_address + 20) >> 16;
    y = r_s16(data_address + 14);
    packet_address = r_u32(output_address);
    x -= width / 2;
    height = r_s32(data_address + 28) >> 16;
    w_u32(output_address, packet_address + 16);
    w_u32(packet_address + 4, 0x0072A452);
    y -= height / 2;
    w_u8(packet_address + 7, 0x60);
    code = r_u8(packet_address + 7);
    w_u8(packet_address + 3, 3);
    w_u16(packet_address + 8, (uint32)x);
    w_u16(packet_address + 12, (uint32)width);
    w_u16(packet_address + 10, (uint32)y);
    w_u16(packet_address + 14, (uint32)height);
    w_u8(packet_address + 7, code & 0xFD);
    ordering_address = r_u32(output_address + 4);
    packet_tag = r_u32(packet_address);
    ordering_tag = r_u32(ordering_address);
    w_u32(packet_address, (packet_tag & 0xFF000000) | (ordering_tag & 0xFFFFFF));
    ordering_address = r_u32(output_address + 4);
    ordering_tag = r_u32(ordering_address);
    result = (ordering_tag & 0xFF000000) | (packet_address & 0xFFFFFF);
    w_u32(ordering_address, result);
    result = draw_panel_border(output_address, (uint32)x, (uint32)y, (uint32)width, (uint32)height, result);
    return draw_panel_border(output_address, (uint32)x, (uint32)y, (uint32)width, (uint32)height, result);
}

uint32 read_record_word_28(uint32 record_address)
{
    /* Original occurrences
     * abst:0x800C7AA0
     * abst:0x800CBB68
     * abst:0x800CE78C
     * change:0x800C625C
     * option:0x800C62D4
     * preope:0x800C8114
     * preope:0x800CA370
     * rank:0x800C60FC
     * title:0x800C6450
     * SLUS_005.94:0x80047628
     */
    return r_u32(record_address + 0x28);
}

uint32 brighten_graph_packet_pair(uint32 actor_address, uint32 first_packet, uint32 second_packet)
{
    uint32 color;
    uint32 result;

    /* Original occurrences
     * brf:0x800D79C0
     * brf:0x800D89E4
     * brf:0x800DA4FC
     */
    color = r_u32(actor_address + 0xAD30) << 2;
    w_u8(first_packet + 4, color);
    w_u8(first_packet + 5, color);
    w_u8(first_packet + 6, color);
    w_u8(second_packet + 4, color);
    w_u8(second_packet + 5, color);
    w_u8(second_packet + 6, color);
    result = r_u32(actor_address + 0xAD30) + 1;
    w_u32(actor_address + 0xAD30, result);
    return result;
}

uint32 crossfade_three_to_one_graph_quads(uint32 actor_address)
{
    sint32 phase;
    uint32 incoming;
    uint32 outgoing;
    uint32 result;

    /* Original occurrences
     * brf:0x800DA404
     * brf:0x800DB2EC
     * brf:0x800DD360
     */
    phase = r_s32(actor_address + 0xAD30);
    if (phase < 17)
    {
        incoming = (uint32)phase << 3;
        outgoing = 128 - incoming;
        w_u8(actor_address + 0x290, outgoing);
        w_u8(actor_address + 0x291, outgoing);
        w_u8(actor_address + 0x292, outgoing);
        w_u8(actor_address + 0x2B8, outgoing);
        w_u8(actor_address + 0x2B9, outgoing);
        w_u8(actor_address + 0x2BA, outgoing);
        w_u8(actor_address + 0x2E0, outgoing);
        w_u8(actor_address + 0x2E1, outgoing);
        w_u8(actor_address + 0x2E2, outgoing);
        w_u8(actor_address + 0x308, incoming);
        w_u8(actor_address + 0x309, incoming);
        w_u8(actor_address + 0x30A, incoming);
    }
    result = r_u32(actor_address + 0xAD30) + 1;
    w_u32(actor_address + 0xAD30, result);
    return result;
}

uint32 crossfade_one_to_three_graph_quads(uint32 actor_address)
{
    sint32 phase;
    uint32 incoming;
    uint32 outgoing;
    uint32 result;

    /* Original occurrences
     * brf:0x800DA480
     * brf:0x800DB368
     */
    phase = r_s32(actor_address + 0xAD30);
    if (phase < 17)
    {
        incoming = (uint32)phase << 3;
        outgoing = 128 - incoming;
        w_u8(actor_address + 0x308, outgoing);
        w_u8(actor_address + 0x309, outgoing);
        w_u8(actor_address + 0x30A, outgoing);
        w_u8(actor_address + 0x330, incoming);
        w_u8(actor_address + 0x331, incoming);
        w_u8(actor_address + 0x332, incoming);
        w_u8(actor_address + 0x358, incoming);
        w_u8(actor_address + 0x359, incoming);
        w_u8(actor_address + 0x35A, incoming);
        w_u8(actor_address + 0x380, incoming);
        w_u8(actor_address + 0x381, incoming);
        w_u8(actor_address + 0x382, incoming);
    }
    result = r_u32(actor_address + 0xAD30) + 1;
    w_u32(actor_address + 0xAD30, result);
    return result;
}

void actor_set_named(uint32 actor_address, uint32 act_address, uint32 destroy_address, uint32 name_address)
{
    FUNCTION_MARKER(0x80015338, "SLUS_005.94");
    w_u32(actor_address + 8, act_address);
    w_u32(actor_address + 0x0C, destroy_address);
    w_u32(actor_address + 0x14, name_address);
    w_u32(actor_address + 0x1C, 0);
    w_u32(actor_address + 0x18, 0);
}

uint32 initialize_quad(uint32 unused_actor, uint32 packet_address, uint32 x0, uint32 y0, uint32 x1, uint32 y1, uint32 semi_transparent)
{
    /* Original occurrences
     * brf:0x800CC168
     * brf:0x800E356C
     * camera:0x800D102C
     * demosel:0x800C8060
     * option:0x800C9F0C
     * preope:0x800C6DEC
     * preope:0x800C906C
     * preope:0x800CB2C8
     * title:0x800D305C
     */
    (void)unused_actor;
    w_u8(packet_address + 3, 9);
    w_u8(packet_address + 7, 0x2C);
    w_u8(packet_address + 4, 0x80);
    w_u8(packet_address + 5, 0x80);
    w_u8(packet_address + 6, 0x80);
    w_u16(packet_address + 8, x0);
    w_u16(packet_address + 0x0A, y0);
    w_u16(packet_address + 0x12, y0);
    w_u16(packet_address + 0x18, x0);
    w_u16(packet_address + 0x10, x1);
    w_u16(packet_address + 0x1A, y1);
    w_u16(packet_address + 0x20, x1);
    w_u16(packet_address + 0x22, y1);
    SetSemiTrans(psx_addr(packet_address, 8), semi_transparent);
    return semi_transparent ? 0x2E : 0x2C;
}


void destroy_actor_primitive(uint32 actor_address)
{
    uint32 primitive_address;

    /* Original occurrences
     * SLUS_005.94:0x80075288
     * brf:0x800E5F20
     * d00a:0x800C6000
     * d00a:0x800D44F4
     * d00a:0x800D5384
     * d00a:0x800D63F0
     * d00a:0x800D7E34
     * d00aa:0x800C5FF0
     * d00aa:0x800D44E4
     * d00aa:0x800D5374
     * d00aa:0x800D63E0
     * d00aa:0x800D7E24
     * d01a:0x800C6D54
     * d01a:0x800C7504
     * d01a:0x800CD1D8
     * d03a:0x800C62E0
     * d11c:0x800C5FA0
     * d16e:0x800CC734
     * d18a:0x800CB460
     * ending:0x800C83E0
     * s00a:0x800C6460
     * s00a:0x800D4954
     * s00a:0x800D57E4
     * s00a:0x800D66C0
     * s00aa:0x800C6224
     * s00aa:0x800D4718
     * s00aa:0x800D55A8
     * s00aa:0x800D6484
     * s01a:0x800C8EDC
     * s01a:0x800D76A8
     * s01a:0x800DDE4C
     * s01a:0x800DED28
     * s01a:0x800E1DC4
     * s02a:0x800C7CD4
     * s02a:0x800D6A44
     * s02a:0x800DAFF0
     * s02b:0x800C7F10
     * s02b:0x800D6C80
     * s02b:0x800DB22C
     * s02c:0x800C7CC8
     * s02c:0x800D6A38
     * s02c:0x800DA9B8
     * s02d:0x800C7ECC
     * s02d:0x800D6C3C
     * s02d:0x800DAA70
     * s02e:0x800C7CC8
     * s02e:0x800D6A38
     * s02e:0x800DA9B8
     * s03a:0x800C7D58
     * s03a:0x800CAD6C
     * s03a:0x800CCFEC
     * s03b:0x800C61F8
     * s03b:0x800CF238
     * s03c:0x800C6228
     * s03c:0x800D1E84
     * s03c:0x800D2248
     * s03d:0x800C81A0
     * s03d:0x800CBE3C
     * s03d:0x800D5754
     * s03d:0x800D8964
     * s03e:0x800C795C
     * s03e:0x800C9048
     * s04a:0x800C7BB4
     * s04a:0x800C80EC
     * s04a:0x800D673C
     * s04a:0x800D7E98
     * s04b:0x800C80A0
     * s04b:0x800CAEC0
     * s04b:0x800DF710
     * s04br:0x800C80A0
     * s04br:0x800CAEC0
     * s04br:0x800DF710
     * s04c:0x800C7EEC
     * s04c:0x800DBB00
     * s05a:0x800C6814
     * s05a:0x800C8BDC
     * s06a:0x800C7D38
     * s06a:0x800C8270
     * s06a:0x800D68C0
     * s06a:0x800DA6F4
     * s06a:0x800DF43C
     * s07a:0x800C7D10
     * s07a:0x800D65AC
     * s07a:0x800D7D08
     * s07b:0x800C66A4
     * s07b:0x800DE498
     * s07c:0x800C7AB4
     * s08a:0x800C7EA8
     * s08a:0x800CA154
     * s08b:0x800C7F24
     * s08b:0x800D8AD0
     * s08b:0x800D8D98
     * s08br:0x800C7F1C
     * s08br:0x800D8AC8
     * s08br:0x800D8D90
     * s08c:0x800C6528
     * s08c:0x800C9070
     * s08c:0x800CB7AC
     * s08c:0x800CC430
     * s08c:0x800CFEC0
     * s08cr:0x800C64F8
     * s08cr:0x800C9040
     * s08cr:0x800CB77C
     * s08cr:0x800CC400
     * s08cr:0x800CF84C
     * s09a:0x800C62FC
     * s09a:0x800C9D64
     * s09a:0x800D5758
     * s10a:0x800C6574
     * s10a:0x800C9FDC
     * s10a:0x800CED84
     * s10a:0x800D6868
     * s10a:0x800E0954
     * s10ar:0x800C6574
     * s10ar:0x800C9FDC
     * s10ar:0x800CED84
     * s10ar:0x800D6868
     * s10ar:0x800E0954
     * s11a:0x800C6758
     * s11a:0x800CCD70
     * s11a:0x800D2B54
     * s11b:0x800C62A8
     * s11b:0x800C7F44
     * s11c:0x800C7A54
     * s11d:0x800C60C8
     * s11d:0x800D28C4
     * s11e:0x800C665C
     * s11e:0x800D4EF8
     * s11e:0x800D5FE8
     * s11g:0x800C62DC
     * s11g:0x800C81C0
     * s11h:0x800C6308
     * s11h:0x800C7FA4
     * s11i:0x800C63E4
     * s11i:0x800C9FD0
     * s11i:0x800CC068
     * s11i:0x800D2108
     * s12a:0x800C7EF8
     * s12a:0x800D68C4
     * s12b:0x800C6248
     * s12b:0x800CC59C
     * s12c:0x800C623C
     * s12c:0x800CC590
     * s13a:0x800C64D8
     * s13a:0x800D4D74
     * s13a:0x800D64D0
     * s14e:0x800C6600
     * s14e:0x800C9090
     * s14e:0x800CF09C
     * s15a:0x800C62C4
     * s15a:0x800C8BCC
     * s15a:0x800C9850
     * s15b:0x800C60DC
     * s15c:0x800C634C
     * s15c:0x800D4E10
     * s15c:0x800D656C
     * s15c:0x800D6870
     * s16a:0x800C6160
     * s16c:0x800D42E4
     * s16c:0x800D8264
     * s16d:0x800D4700
     * s16d:0x800D8DF8
     * s17a:0x800C8488
     * s17a:0x800CAA0C
     * s17ar:0x800C8488
     * s17ar:0x800CAA0C
     * s18a:0x800D5F18
     * s19a:0x800C6DDC
     * s19a:0x800CD74C
     * s19a:0x800D62C8
     * s20a:0x800C6120
     * selectvr:0x800CBD08
     * selectvr:0x800CC328
     * vr01:0x800D5050
     * vr01:0x800D65E0
     * vr01:0x800DB380
     * vr01:0x800DB9A0
     * vr02:0x800D5050
     * vr02:0x800D65E0
     * vr02:0x800DB380
     * vr02:0x800DB9A0
     * vr03:0x800D5050
     * vr03:0x800D65E0
     * vr03:0x800DB380
     * vr03:0x800DB9A0
     * vr04:0x800D5050
     * vr04:0x800D65E0
     * vr04:0x800DB380
     * vr04:0x800DB9A0
     * vr05:0x800D5060
     * vr05:0x800D65F0
     * vr05:0x800DBE9C
     * vr05:0x800DC4BC
     * vr06:0x800D5F9C
     * vr06:0x800D752C
     * vr06:0x800DC2CC
     * vr06:0x800DC8EC
     * vr07:0x800D5050
     * vr07:0x800D65E0
     * vr07:0x800DB380
     * vr07:0x800DB9A0
     * vr08:0x800D5050
     * vr08:0x800D65E0
     * vr08:0x800DB380
     * vr08:0x800DB9A0
     * vr09:0x800D50F4
     * vr09:0x800D8D5C
     * vr09:0x800DE1C4
     * vr09:0x800DE7E4
     * vr10:0x800D521C
     * vr10:0x800DB4EC
     * vr10:0x800E17E8
     * vr10:0x800E1E08
     * vrdemo:0x800C7E90
     * vrdemo:0x800C84B0
     */
    primitive_address = r_u32(actor_address + 0x20);
    if (primitive_address)
    {
        graphics_dequeue_primitive(primitive_address);
        graphics_free_primitive(primitive_address);
    }
}

/* Native file boundary for the identical briefing archive on both discs */
sint32 load_briefing_archive_extent(uint32 sector, uint32 requested_bytes, uint32 destination_address)
{
    FILE *file;
    uint64 offset;
    uint32 bytes;
    long length;
    void *destination;

    bytes = ((requested_bytes ? requested_bytes : 0x7FFF0000) + 3) & 0xFFFFFFFC;
    if (!bytes)
        return 0;
    offset = (uint64)sector * 2048;
    file = xport_fopen("DATA/1/MGS/BRF.DAT", "rb");
    if (!file)
        goto failed;
    if (fseek(file, 0, SEEK_END) != 0)
        goto failed;
    length = ftell(file);
    if (length < 0 || offset > (uint64)length || bytes > (uint64)length - offset)
        goto failed;
    if (fseek(file, (long)offset, SEEK_SET) != 0)
        goto failed;
    destination = psx_addr(destination_address, bytes);
    if (!destination || xport_fread(destination, 1, bytes, file) != bytes)
        goto failed;
    fclose(file);
    return 0;
failed:
    if (file)
        fclose(file);
    xport_message_error("Metal Gear Solid", "Cannot read the requested extent from DATA/1/MGS/BRF.DAT");
    abort();
}

void advance_value_delta_pairs(uint32 pair_address, sint32 count)
{
    sint32 index;
    uint32 value;
    uint32 delta;

    /* Original occurrences
     * SLUS_005.94:0x8004CC8C
     * camera:0x800C7C2C
     */
    for (index = 0; index < count; ++index)
    {
        value = r_u32(pair_address);
        delta = r_u32(pair_address + 4);
        w_u32(pair_address, value + delta);
        pair_address += 8;
    }
}

uint32 initialize_sprite(uint32 packet_address)
{
    /* Original occurrences
     * SLUS_005.94:0x8004D63C
     * camera:0x800C8600
     * selectvr:0x800D08A4
     */
    w_u32(packet_address + 4, 0x80808080);
    w_u8(packet_address + 3, 4);
    w_u8(packet_address + 7, 0x64);
    w_u16(packet_address + 0x0E, 0x7FBC);
    return 0x7FBC;
}

uint32 draw_actor_text(uint32 actor_address, uint32 text_address)
{
    uint32 font_address;
    sint32 saved_height;

    /* Original occurrences
     * SLUS_005.94:0x8004D664
     * camera:0x800C87AC
     * selectvr:0x800D08CC
     */
    font_address = r_u32(actor_address + 0x214);
    saved_height = r_s16(font_address + 0x1C);
    w_u16(font_address + 0x1C, 14);
    font_clear_buffer(font_address);
    w_u16(font_address + 0x1C, (uint32)saved_height);
    font_draw_string(font_address, 0, 0, xport_guest_ref(text_address), 0);
    return font_upload_buffer(font_address);
}

uint32 draw_filled_panel(uint32 output_address, uint32 x, uint32 y, uint32 width, uint32 height)
{
    uint32 packet_address;
    uint32 code;
    uint32 head_address;
    uint32 packet_tag;
    uint32 head_tag;
    uint32 result;

    /* Original occurrences
     * abst:0x800C7EC4
     * abst:0x800CBF8C
     * abst:0x800CEBB0
     * camera:0x800CFB68
     */
    packet_address = r_u32(output_address);
    w_u32(output_address, packet_address + 16);
    w_u8(packet_address + 3, 3);
    w_u32(packet_address + 4, 0x0072A452);
    w_u8(packet_address + 7, 0x60);
    code = r_u8(packet_address + 7);
    w_u16(packet_address + 8, x);
    w_u16(packet_address + 0x0A, y);
    w_u16(packet_address + 0x0C, width);
    w_u16(packet_address + 0x0E, height);
    w_u8(packet_address + 7, code & 0xFD);
    head_address = r_u32(output_address + 4);
    packet_tag = r_u32(packet_address);
    head_tag = r_u32(head_address);
    w_u32(packet_address, (packet_tag & 0xFF000000) | (head_tag & 0x00FFFFFF));
    head_address = r_u32(output_address + 4);
    head_tag = r_u32(head_address);
    result = (head_tag & 0xFF000000) | (packet_address & 0x00FFFFFF);
    w_u32(head_address, result);
    result = draw_panel_border(output_address, x, y, width, height, result);
    return draw_panel_border(output_address, x, y, width, height, result);
}


uint32 build_confirmation_choices(uint32 actor_address, uint32 names_address, sint32 count, uint32 selected, uint32 title_address, uint32 info_address)
{
    uint32 index;
    uint32 text_address;
    uint32 source_address;
    uint32 font_address;
    uint32 difference;
    uint32 item_count;

    /* Original occurrences
     * camera:0x800C992C
     * SLUS_005.94:0x8004E7FC
     */
    index = 0;
    text_address = info_address + 36;
    while ((sint32)index < count)
    {
        source_address = r_u32(names_address);
        names_address += 4;
        strcpy((char *)psx_addr(text_address, 4), (const char *)psx_addr(source_address, 4));
        w_u32(text_address + 32, index);
        ++index;
        text_address += 36;
    }
    difference = text_address - 36 - info_address;
    item_count = (uint32)((sint32)(difference * 0x38E38E39) >> 2);
    font_address = r_u32(actor_address + 0x214);
    w_u16(info_address, 160);
    w_u16(info_address + 2, 128);
    w_u8(info_address + 8, item_count);
    w_u16(info_address + 0x10, 64);
    w_u16(info_address + 4, selected);
    w_u16(info_address + 6, 0);
    w_u32(info_address + 0x20, title_address);
    w_u16(info_address + 0x0E, 1);
    w_u16(info_address + 0x0A, 0);
    w_u16(info_address + 0x12, 32);
    w_u16(info_address + 0x14, 1);
    w_u32(info_address + 0x1C, font_address);
    return 32;
}

uint32 return_zero(void)
{
    /* Original occurrences
     * SLUS_005.94:0x80014BE8
     * SLUS_005.94:0x80014BF0
     * SLUS_005.94:0x80014BF8
     * SLUS_005.94:0x8006F9D4
     * d16e:0x800CE00C
     * d18a:0x800CCD38
     * d18a:0x800D86E8
     * s01a:0x800E14F0
     * s03a:0x800CC644
     * s03b:0x800D09B4
     * s03d:0x800CD714
     * s06a:0x800DCEBC
     * s07a:0x800DFE40
     * s07b:0x800D8284
     * s07b:0x800D9A98
     * s07b:0x800DA1B0
     * s07b:0x800DFD70
     * s08a:0x800CBA2C
     * s08b:0x800CB964
     * s08br:0x800CB95C
     * s08c:0x800CA948
     * s08cr:0x800CA918
     * s09a:0x800CB4E0
     * s10a:0x800CB758
     * s10a:0x800CCE0C
     * s10a:0x800D14B4
     * s10ar:0x800CB758
     * s10ar:0x800CCE0C
     * s10ar:0x800D14B4
     * s13a:0x800DF280
     * s16c:0x800DAA2C
     * s16d:0x800DB5C0
     * s18a:0x800D77F0
     * s18a:0x800E31A0
     * s19a:0x800CF024
     * s19a:0x800DA130
     */
    return 0;
}

uint32 gcl_option_integer_or(uint32 option, uint32 default_value)
{
    uint32 parameter_address;

    /* Original occurrences
     * d00a:0x800E0440
     * d00aa:0x800DFDEC
     * d01a:0x800D08A4
     * d03a:0x800C8738
     * d11c:0x800C7B7C
     * d16e:0x800D1EC4
     * d18a:0x800DA2C8
     * ending:0x800CBA48
     * opening:0x800CC42C
     * roll:0x800C7D60
     * s00a:0x800DB610
     * s00aa:0x800DC8F0
     * s01a:0x800E308C
     * s02a:0x800DEF20
     * s02b:0x800DE248
     * s02c:0x800DF094
     * s02d:0x800DE7AC
     * s02e:0x800DF094
     * s03a:0x800D3494
     * s03b:0x800D3AAC
     * s03c:0x800D80C8
     * s03d:0x800DA97C
     * s03e:0x800CD110
     * s04a:0x800DA44C
     * s04b:0x800D1DD8
     * s04br:0x800D1DD8
     * s04c:0x800CE9FC
     * s05a:0x800D0EB4
     * s06a:0x800DFD70
     * s07a:0x800E2624
     * s07b:0x800E4560
     * s07c:0x800D3548
     * s08a:0x800D6CE4
     * s08b:0x800E0520
     * s08br:0x800E0518
     * s08c:0x800D1360
     * s08cr:0x800D0CEC
     * s09a:0x800E156C
     * s10a:0x800E30A0
     * s10ar:0x800E30A0
     * s11a:0x800D8BDC
     * s11b:0x800CF924
     * s11c:0x800CC5CC
     * s11d:0x800D38A0
     * s11e:0x800DE6E0
     * s11g:0x800D1B54
     * s11h:0x800CD748
     * s11i:0x800D5664
     * s12a:0x800D7DA0
     * s12b:0x800D6F84
     * s12c:0x800D6F78
     * s13a:0x800E117C
     * s14e:0x800D881C
     * s15a:0x800D7C24
     * s15b:0x800CC674
     * s15c:0x800E2540
     * s16a:0x800D0D84
     * s16b:0x800C6B38
     * s16c:0x800DD538
     * s16d:0x800DF518
     * s17a:0x800D10A8
     * s17ar:0x800D10A8
     * s18a:0x800E4834
     * s19a:0x800DB7D8
     * s19b:0x800CD198
     * s20a:0x800CA264
     * select:0x800C702C
     * selectvr:0x800CB178
     * vr01:0x800D8D94
     * vr02:0x800D8D94
     * vr03:0x800D8D94
     * vr04:0x800D8D94
     * vr05:0x800D98B0
     * vr06:0x800D9CE0
     * vr07:0x800D8D94
     * vr08:0x800D8D94
     * vr09:0x800DBBD8
     * vr10:0x800DE368
     * vrdemo:0x800C7300
     */
    if (!gcl_get_option(option & 0xFF))
        return default_value;
    parameter_address = gcl_next_parameter();
    return gcl_parameter_to_int(parameter_address);
}

uint32 address_in_stride16_array(uint32 address, uint32 count, uint32 first_address)
{
    /* Original occurrences
     * d00a:0x800E0918
     * d00aa:0x800E02C4
     * d01a:0x800D0D7C
     * d03a:0x800C8C10
     * d11c:0x800C8054
     * d16e:0x800D239C
     * d18a:0x800DA7A0
     * ending:0x800CBF20
     * opening:0x800CC904
     * roll:0x800C8238
     * s00a:0x800DBAE8
     * s00aa:0x800DCDC8
     * s01a:0x800E3564
     * s02a:0x800DF3F8
     * s02b:0x800DE720
     * s02c:0x800DF56C
     * s02d:0x800DEC84
     * s02e:0x800DF56C
     * s03a:0x800D396C
     * s03b:0x800D3F84
     * s03c:0x800D85A0
     * s03d:0x800DAE54
     * s03e:0x800CD5E8
     * s04a:0x800DA924
     * s04b:0x800D22B0
     * s04br:0x800D22B0
     * s04c:0x800CEED4
     * s05a:0x800D138C
     * s06a:0x800E0248
     * s07a:0x800E2AFC
     * s07b:0x800E4A38
     * s07c:0x800D3A20
     * s08a:0x800D71BC
     * s08b:0x800E09F8
     * s08br:0x800E09F0
     * s08c:0x800D1838
     * s08cr:0x800D11C4
     * s09a:0x800E1A44
     * s10a:0x800E3578
     * s10ar:0x800E3578
     * s11a:0x800D90B4
     * s11b:0x800CFDFC
     * s11c:0x800CCAA4
     * s11d:0x800D3D78
     * s11e:0x800DEBB8
     * s11g:0x800D202C
     * s11h:0x800CDC20
     * s11i:0x800D5B3C
     * s12a:0x800D8278
     * s12b:0x800D745C
     * s12c:0x800D7450
     * s13a:0x800E1654
     * s14e:0x800D8CF4
     * s15a:0x800D80FC
     * s15b:0x800CCB4C
     * s15c:0x800E2A18
     * s16a:0x800D125C
     * s16b:0x800C7010
     * s16c:0x800DDA10
     * s16d:0x800DF9F0
     * s17a:0x800D1580
     * s17ar:0x800D1580
     * s18a:0x800E4D0C
     * s19a:0x800DBCB0
     * s19b:0x800CD670
     * s20a:0x800CA73C
     * select:0x800C7504
     * selectvr:0x800CB650
     * vr01:0x800D926C
     * vr02:0x800D926C
     * vr03:0x800D926C
     * vr04:0x800D926C
     * vr05:0x800D9D88
     * vr06:0x800DA1B8
     * vr07:0x800D926C
     * vr08:0x800D926C
     * vr09:0x800DC0B0
     * vr10:0x800DE840
     * vrdemo:0x800C77D8
     */
    while ((sint32)count > 0)
    {
        if (first_address == address)
            return 1;
        --count;
        first_address += 16;
    }
    return 0;
}

uint32 cached_address_in_stride48_array(uint32 address, uint32 count, uint32 first_address)
{
    /* Original occurrences
     * d00a:0x800E0940
     * d00aa:0x800E02EC
     * d01a:0x800D0DA4
     * d03a:0x800C8C38
     * d11c:0x800C807C
     * d16e:0x800D23C4
     * d18a:0x800DA7C8
     * ending:0x800CBF48
     * opening:0x800CC92C
     * roll:0x800C8260
     * s00a:0x800DBB10
     * s00aa:0x800DCDF0
     * s01a:0x800E358C
     * s02a:0x800DF420
     * s02b:0x800DE748
     * s02c:0x800DF594
     * s02d:0x800DECAC
     * s02e:0x800DF594
     * s03a:0x800D3994
     * s03b:0x800D3FAC
     * s03c:0x800D85C8
     * s03d:0x800DAE7C
     * s03e:0x800CD610
     * s04a:0x800DA94C
     * s04b:0x800D22D8
     * s04br:0x800D22D8
     * s04c:0x800CEEFC
     * s05a:0x800D13B4
     * s06a:0x800E0270
     * s07a:0x800E2B24
     * s07b:0x800E4A60
     * s07c:0x800D3A48
     * s08a:0x800D71E4
     * s08b:0x800E0A20
     * s08br:0x800E0A18
     * s08c:0x800D1860
     * s08cr:0x800D11EC
     * s09a:0x800E1A6C
     * s10a:0x800E35A0
     * s10ar:0x800E35A0
     * s11a:0x800D90DC
     * s11b:0x800CFE24
     * s11c:0x800CCACC
     * s11d:0x800D3DA0
     * s11e:0x800DEBE0
     * s11g:0x800D2054
     * s11h:0x800CDC48
     * s11i:0x800D5B64
     * s12a:0x800D82A0
     * s12b:0x800D7484
     * s12c:0x800D7478
     * s13a:0x800E167C
     * s14e:0x800D8D1C
     * s15a:0x800D8124
     * s15b:0x800CCB74
     * s15c:0x800E2A40
     * s16a:0x800D1284
     * s16b:0x800C7038
     * s16c:0x800DDA38
     * s16d:0x800DFA18
     * s17a:0x800D15A8
     * s17ar:0x800D15A8
     * s18a:0x800E4D34
     * s19a:0x800DBCD8
     * s19b:0x800CD698
     * s20a:0x800CA764
     * select:0x800C752C
     * selectvr:0x800CB678
     * vr01:0x800D9294
     * vr02:0x800D9294
     * vr03:0x800D9294
     * vr04:0x800D9294
     * vr05:0x800D9DB0
     * vr06:0x800DA1E0
     * vr07:0x800D9294
     * vr08:0x800D9294
     * vr09:0x800DC0D8
     * vr10:0x800DE868
     * vrdemo:0x800C7800
     */
    address |= 0x80000000;
    while ((sint32)count > 0)
    {
        if (first_address == address)
            return 1;
        --count;
        first_address += 48;
    }
    return 0;
}

uint32 draw_movie_shade(uint32 level)
{
    uint32 mode_packet[2] = {0x01000000, 0xE1000440};
    uint32 tile_packet[4];

    /* Original occurrences
     * d18a:0x800C7678
     * ending:0x800C6F98
     * roll:0x800C6E84
     * s04b:0x800C735C
     * s04br:0x800C735C
     * s04c:0x800C71A8
     * s08b:0x800C71E0
     * s08br:0x800C71D8
     * s12a:0x800C71B4
     */
    DrawPrim(mode_packet);
    if ((sint32)level >= 256)
        level = 255;
    if ((sint32)level < 0)
        level = 0;
    tile_packet[0] = 0x03000000;
    tile_packet[1] = 0x62000000 | (level << 16) | (level << 8) | level;
    tile_packet[2] = 0x00180000;
    tile_packet[3] = 0x00A00140;
    DrawPrim(tile_packet);
    return (uint32)DrawSync(0);
}

uint32 preserve_result(uint32 incoming_result)
{
    /* Original occurrences
     * SLUS_005.94:0x80014B70
     * SLUS_005.94:0x80020A98
     * SLUS_005.94:0x8002310C
     * SLUS_005.94:0x80023228
     * SLUS_005.94:0x800251BC
     * SLUS_005.94:0x8002533C
     * SLUS_005.94:0x80036CF0
     * SLUS_005.94:0x8003A2D4
     * SLUS_005.94:0x800446BC
     * SLUS_005.94:0x80044F1C
     * SLUS_005.94:0x800553E8
     * SLUS_005.94:0x800637BC
     * SLUS_005.94:0x80075054
     * SLUS_005.94:0x80084528
     * SLUS_005.94:0x800852BC
     * SLUS_005.94:0x8008645C
     * SLUS_005.94:0x8008998C
     * SLUS_005.94:0x8008A1E0
     * SLUS_005.94:0x8008A1E8
     * SLUS_005.94:0x8008A1F0
     * SLUS_005.94:0x8008A514
     * SLUS_005.94:0x8008E62C
     * SLUS_005.94:0x8008E634
     * SLUS_005.94:0x8008E63C
     * SLUS_005.94:0x8008F03C
     * SLUS_005.94:0x8008F044
     * abst:0x800CAD80
     * d00a:0x800C8514
     * d00a:0x800C8BBC
     * d00a:0x800C9AC4
     * d00a:0x800CF9CC
     * d00a:0x800D29B4
     * d00a:0x800D4218
     * d00a:0x800DB7D0
     * d00a:0x800DD948
     * d00aa:0x800C8504
     * d00aa:0x800C8BAC
     * d00aa:0x800C9AB4
     * d00aa:0x800CF9BC
     * d00aa:0x800D29A4
     * d00aa:0x800D4208
     * d00aa:0x800DD2F4
     * d01a:0x800CBA60
     * d03a:0x800C7C48
     * d03a:0x800CA284
     * d16e:0x800CA278
     * d16e:0x800CB358
     * d16e:0x800CD1CC
     * d16e:0x800CD3B8
     * d16e:0x800CF960
     * d16e:0x800D0A20
     * d16e:0x800D3D60
     * d18a:0x800C9BD0
     * d18a:0x800C9FC0
     * d18a:0x800CBEF8
     * d18a:0x800CC0E4
     * d18a:0x800CEA3C
     * d18a:0x800D13D0
     * d18a:0x800D86F0
     * d18a:0x800D9C24
     * ending:0x800C9548
     * ending:0x800CA830
     * opening:0x800C7F74
     * s00a:0x800C6128
     * s00a:0x800C8974
     * s00a:0x800C901C
     * s00a:0x800C9F24
     * s00a:0x800CFE2C
     * s00a:0x800D2E14
     * s00a:0x800D4678
     * s00a:0x800D6330
     * s00a:0x800DAF68
     * s00a:0x800DB46C
     * s00a:0x800DDC48
     * s00a:0x800E22E4
     * s00a:0x800E2DC0
     * s00a:0x800E3068
     * s00aa:0x800C5EEC
     * s00aa:0x800C8738
     * s00aa:0x800C8DE0
     * s00aa:0x800C9CE8
     * s00aa:0x800CFBF0
     * s00aa:0x800D2BD8
     * s00aa:0x800D443C
     * s00aa:0x800D60F4
     * s00aa:0x800DAD2C
     * s00aa:0x800DD7D4
     * s00aa:0x800E1E70
     * s00aa:0x800E294C
     * s00aa:0x800E2BF4
     * s01a:0x800C757C
     * s01a:0x800CB6C8
     * s01a:0x800CBD70
     * s01a:0x800CCC78
     * s01a:0x800D2B80
     * s01a:0x800D5B68
     * s01a:0x800D73CC
     * s01a:0x800DE998
     * s01a:0x800E080C
     * s01a:0x800E09F8
     * s01a:0x800E5B10
     * s01a:0x800E63C4
     * s01a:0x800E6F14
     * s02a:0x800C82E0
     * s02a:0x800CA908
     * s02a:0x800CAFB0
     * s02a:0x800CBEB8
     * s02a:0x800D1F1C
     * s02a:0x800D4F04
     * s02a:0x800D6768
     * s02a:0x800DAC60
     * s02a:0x800DEAB0
     * s02a:0x800E0798
     * s02a:0x800E3E80
     * s02b:0x800C851C
     * s02b:0x800CAB44
     * s02b:0x800CB1EC
     * s02b:0x800CC0F4
     * s02b:0x800D2158
     * s02b:0x800D5140
     * s02b:0x800D69A4
     * s02b:0x800DAE9C
     * s02b:0x800DC494
     * s02b:0x800DDDD8
     * s02b:0x800DFAC0
     * s02b:0x800E3F1C
     * s02c:0x800C82D4
     * s02c:0x800CA8FC
     * s02c:0x800CAFA4
     * s02c:0x800CBEAC
     * s02c:0x800D1F10
     * s02c:0x800D4EF8
     * s02c:0x800D675C
     * s02c:0x800D9C2C
     * s02c:0x800DA628
     * s02c:0x800DEC24
     * s02c:0x800E090C
     * s02c:0x800E4D68
     * s02c:0x800E5A84
     * s02d:0x800C84D8
     * s02d:0x800CAB00
     * s02d:0x800CB1A8
     * s02d:0x800CC0B0
     * s02d:0x800D2114
     * s02d:0x800D50FC
     * s02d:0x800D6960
     * s02d:0x800DA6E0
     * s02d:0x800DE33C
     * s02d:0x800E0024
     * s02d:0x800E3C8C
     * s02e:0x800C82D4
     * s02e:0x800CA8FC
     * s02e:0x800CAFA4
     * s02e:0x800CBEAC
     * s02e:0x800D1F10
     * s02e:0x800D4EF8
     * s02e:0x800D675C
     * s02e:0x800D9C2C
     * s02e:0x800DA628
     * s02e:0x800DEC24
     * s02e:0x800E090C
     * s02e:0x800E4D68
     * s02e:0x800E5A84
     * s03a:0x800C858C
     * s03a:0x800C9990
     * s03a:0x800CB804
     * s03a:0x800CB9F0
     * s03a:0x800D1AF8
     * s03a:0x800D7D10
     * s03b:0x800CD2C8
     * s03b:0x800CFCD0
     * s03b:0x800CFEBC
     * s03b:0x800D5F80
     * s03c:0x800D0AEC
     * s03c:0x800D1AF4
     * s03c:0x800D5D98
     * s03c:0x800DA468
     * s03d:0x800C965C
     * s03d:0x800CAA60
     * s03d:0x800CC8D4
     * s03d:0x800CCAC0
     * s03d:0x800D5478
     * s03d:0x800D96A8
     * s03d:0x800DE008
     * s03e:0x800C7F68
     * s03e:0x800C8BF4
     * s04a:0x800CA600
     * s04a:0x800CACA8
     * s04a:0x800CBBB0
     * s04a:0x800D1C14
     * s04a:0x800D4BFC
     * s04a:0x800D6460
     * s04a:0x800D7B08
     * s04b:0x800C9EA8
     * s04b:0x800D4F10
     * s04b:0x800D5C0C
     * s04br:0x800C9EA8
     * s04br:0x800D4F10
     * s04br:0x800D5C0C
     * s04c:0x800C9584
     * s04c:0x800CCF04
     * s04c:0x800D12D8
     * s04c:0x800D1AF8
     * s04c:0x800D1FFC
     * s05a:0x800C74D0
     * s05a:0x800C9CCC
     * s05a:0x800CAEF8
     * s05a:0x800CE5E4
     * s05a:0x800CEBF8
     * s05a:0x800CFCB8
     * s05a:0x800D4414
     * s05a:0x800D5454
     * s05a:0x800DEF88
     * s05a:0x800DF260
     * s06a:0x800CA784
     * s06a:0x800CAE2C
     * s06a:0x800CBD34
     * s06a:0x800D1D98
     * s06a:0x800D4D80
     * s06a:0x800D65E4
     * s06a:0x800DA364
     * s06a:0x800DC1D8
     * s06a:0x800DC3C4
     * s06a:0x800E3B9C
     * s06a:0x800E41F8
     * s06a:0x800E44A4
     * s07a:0x800CA470
     * s07a:0x800CAB18
     * s07a:0x800CBA20
     * s07a:0x800D1A84
     * s07a:0x800D4A6C
     * s07a:0x800D62D0
     * s07a:0x800D7978
     * s07a:0x800E106C
     * s07b:0x800CEBD0
     * s07b:0x800D33A0
     * s07b:0x800D34F8
     * s07b:0x800D3644
     * s07b:0x800DD0BC
     * s07b:0x800DEF30
     * s07b:0x800DF11C
     * s07b:0x800E2EB8
     * s07b:0x800E7488
     * s07c:0x800C9110
     * s07c:0x800CDF30
     * s07c:0x800CDF38
     * s07c:0x800CE41C
     * s07c:0x800D2EFC
     * s07c:0x800D33EC
     * s08a:0x800C8D78
     * s08a:0x800CABEC
     * s08a:0x800CADD8
     * s08a:0x800D2BB4
     * s08a:0x800D39FC
     * s08a:0x800D79D4
     * s08a:0x800D9C0C
     * s08a:0x800DA130
     * s08b:0x800C9750
     * s08br:0x800C9748
     * s08c:0x800C758C
     * s08c:0x800C9B08
     * s08c:0x800C9CF4
     * s08c:0x800CC470
     * s08c:0x800CCD60
     * s08c:0x800CDE20
     * s08c:0x800D2CAC
     * s08c:0x800D3C10
     * s08cr:0x800C755C
     * s08cr:0x800C9AD8
     * s08cr:0x800C9CC4
     * s08cr:0x800CC440
     * s08cr:0x800CD7AC
     * s08cr:0x800D2638
     * s09a:0x800C6880
     * s09a:0x800C775C
     * s09a:0x800C8988
     * s09a:0x800CA7FC
     * s09a:0x800CA9E8
     * s09a:0x800D0854
     * s09a:0x800D085C
     * s09a:0x800D0D40
     * s09a:0x800D56C4
     * s09a:0x800E024C
     * s10a:0x800C6C54
     * s10a:0x800C79D4
     * s10a:0x800C8C00
     * s10a:0x800CAA74
     * s10a:0x800CAC60
     * s10a:0x800CD570
     * s10a:0x800CD658
     * s10a:0x800CD8B4
     * s10a:0x800CD8BC
     * s10a:0x800CD8C4
     * s10a:0x800CDA58
     * s10a:0x800CDA60
     * s10a:0x800CDA68
     * s10a:0x800CDA70
     * s10a:0x800CDA78
     * s10a:0x800CDA80
     * s10a:0x800CDA88
     * s10a:0x800CDA90
     * s10a:0x800CDA98
     * s10a:0x800CDAA0
     * s10a:0x800CDAA8
     * s10a:0x800D14AC
     * s10a:0x800D1838
     * s10a:0x800D68A8
     * s10a:0x800D7DBC
     * s10a:0x800D8C88
     * s10a:0x800E1D80
     * s10a:0x800E5FC8
     * s10a:0x800E6218
     * s10ar:0x800C6C54
     * s10ar:0x800C79D4
     * s10ar:0x800C8C00
     * s10ar:0x800CAA74
     * s10ar:0x800CAC60
     * s10ar:0x800CD570
     * s10ar:0x800CD658
     * s10ar:0x800CD8B4
     * s10ar:0x800CD8BC
     * s10ar:0x800CD8C4
     * s10ar:0x800CDA58
     * s10ar:0x800CDA60
     * s10ar:0x800CDA68
     * s10ar:0x800CDA70
     * s10ar:0x800CDA78
     * s10ar:0x800CDA80
     * s10ar:0x800CDA88
     * s10ar:0x800CDA90
     * s10ar:0x800CDA98
     * s10ar:0x800CDAA0
     * s10ar:0x800CDAA8
     * s10ar:0x800D14AC
     * s10ar:0x800D1838
     * s10ar:0x800D68A8
     * s10ar:0x800D7DBC
     * s10ar:0x800D8C88
     * s10ar:0x800E1D80
     * s10ar:0x800E5FC8
     * s10ar:0x800E6218
     * s11a:0x800CB004
     * s11a:0x800CBA78
     * s11a:0x800CBD6C
     * s11a:0x800CDED4
     * s11a:0x800D2878
     * s11a:0x800D6034
     * s11a:0x800D81D4
     * s11a:0x800D96A0
     * s11b:0x800C6988
     * s11b:0x800C950C
     * s11b:0x800CA678
     * s11b:0x800CA964
     * s11b:0x800CBCAC
     * s11b:0x800CCD6C
     * s11c:0x800C8818
     * s11c:0x800CBE68
     * s11c:0x800CE648
     * s11c:0x800D09E4
     * s11c:0x800D0DF0
     * s11c:0x800D47CC
     * s11d:0x800D0980
     * s11d:0x800D30A8
     * s11e:0x800C8DBC
     * s11e:0x800C9464
     * s11e:0x800CA36C
     * s11e:0x800D03D0
     * s11e:0x800D33B8
     * s11e:0x800D4C1C
     * s11e:0x800D5C58
     * s11e:0x800D624C
     * s11e:0x800D7FFC
     * s11e:0x800E125C
     * s11g:0x800C6860
     * s11g:0x800C9788
     * s11g:0x800CA9E0
     * s11g:0x800CB664
     * s11g:0x800D0600
     * s11g:0x800D0C14
     * s11h:0x800C688C
     * s11h:0x800C956C
     * s11h:0x800CA6D8
     * s11h:0x800CB768
     * s11h:0x800CF2E0
     * s11h:0x800DC194
     * s11i:0x800C6968
     * s11i:0x800CAE20
     * s11i:0x800CB114
     * s11i:0x800CD13C
     * s11i:0x800D1E2C
     * s11i:0x800D4BBC
     * s11i:0x800D7F48
     * s12a:0x800C85D8
     * s12a:0x800CA274
     * s12a:0x800CB4A0
     * s12a:0x800CF43C
     * s12a:0x800D8828
     * s12a:0x800DDBCC
     * s12b:0x800C67CC
     * s12b:0x800C85C4
     * s12b:0x800C9078
     * s12b:0x800D7A0C
     * s12b:0x800DBB4C
     * s12c:0x800C67C0
     * s12c:0x800C85B8
     * s12c:0x800C906C
     * s12c:0x800D7A00
     * s12c:0x800DB814
     * s12c:0x800DBAC0
     * s13a:0x800C8C38
     * s13a:0x800C92E0
     * s13a:0x800CA1E8
     * s13a:0x800D024C
     * s13a:0x800D3234
     * s13a:0x800D4A98
     * s13a:0x800D6140
     * s13a:0x800DF288
     * s13a:0x800E3CC4
     * s13a:0x800E458C
     * s13a:0x800E48B0
     * s14e:0x800C6B84
     * s14e:0x800C7EC0
     * s14e:0x800C81B4
     * s14e:0x800CA274
     * s14e:0x800CEDC0
     * s14e:0x800D1E34
     * s14e:0x800DB7D4
     * s14e:0x800DEC8C
     * s14e:0x800DEF34
     * s14e:0x800DF130
     * s15a:0x800C70DC
     * s15a:0x800C82BC
     * s15a:0x800C9890
     * s15a:0x800CADA4
     * s15a:0x800CBE64
     * s15a:0x800DA508
     * s15b:0x800C6EA0
     * s15b:0x800CA4C4
     * s15b:0x800CE59C
     * s15c:0x800C68D0
     * s15c:0x800C8E30
     * s15c:0x800C94D8
     * s15c:0x800CA3E0
     * s15c:0x800D02E8
     * s15c:0x800D32D0
     * s15c:0x800D4B34
     * s15c:0x800D61DC
     * s15c:0x800D68B0
     * s16a:0x800C723C
     * s16a:0x800C7CF0
     * s16a:0x800CB188
     * s16a:0x800CB190
     * s16a:0x800CED10
     * s16a:0x800CFF80
     * s16a:0x800D1B74
     * s16a:0x800D3CE0
     * s16a:0x800D4614
     * s16b:0x800C6340
     * s16b:0x800C7BB0
     * s16c:0x800C81A8
     * s16c:0x800C8850
     * s16c:0x800C9758
     * s16c:0x800CF7BC
     * s16c:0x800D27A4
     * s16c:0x800D4008
     * s16c:0x800D74D8
     * s16c:0x800D7ED4
     * s16c:0x800D9D48
     * s16c:0x800D9F34
     * s16c:0x800DC380
     * s16c:0x800DFD54
     * s16d:0x800C85C4
     * s16d:0x800C8C6C
     * s16d:0x800C9B74
     * s16d:0x800CFBD8
     * s16d:0x800D2BC0
     * s16d:0x800D4424
     * s16d:0x800D78F4
     * s16d:0x800D8A68
     * s16d:0x800DA8DC
     * s16d:0x800DAAC8
     * s16d:0x800DCF14
     * s16d:0x800E1E50
     * s16d:0x800E2DB4
     * s17a:0x800CA0FC
     * s17a:0x800CDC5C
     * s17a:0x800CDF48
     * s17a:0x800CF290
     * s17a:0x800D0350
     * s17a:0x800D33CC
     * s17a:0x800D3BEC
     * s17a:0x800DE914
     * s17ar:0x800CA0FC
     * s17ar:0x800CDC5C
     * s17ar:0x800CDF48
     * s17ar:0x800CF290
     * s17ar:0x800D0350
     * s17ar:0x800D33CC
     * s17ar:0x800D3BEC
     * s17ar:0x800DE914
     * s18a:0x800C7390
     * s18a:0x800C98A0
     * s18a:0x800CECF0
     * s18a:0x800D399C
     * s18a:0x800D437C
     * s18a:0x800D69B0
     * s18a:0x800D6B9C
     * s18a:0x800D94F4
     * s18a:0x800DBE88
     * s18a:0x800E31A8
     * s18a:0x800E5E7C
     * s19a:0x800C6754
     * s19a:0x800CB8FC
     * s19a:0x800CC370
     * s19a:0x800CE1E4
     * s19a:0x800CE3D0
     * s19a:0x800D18AC
     * s19a:0x800D5FEC
     * s19a:0x800D8228
     * s19a:0x800DA128
     * s19a:0x800DA440
     * s19a:0x800E0DA0
     * s19a:0x800E11B0
     * s19b:0x800C6914
     * s19b:0x800C6D28
     * s19b:0x800CDE50
     * s19b:0x800DEF30
     * s19b:0x800DF5E8
     * s20a:0x800C83C8
     * s20a:0x800C9488
     * s20a:0x800CBEDC
     * selectvr:0x800CCDE0
     * selectvr:0x800CE7E4
     * selectvr:0x800D2334
     * selectvr:0x800D3BA4
     * vr01:0x800C6B10
     * vr01:0x800C9070
     * vr01:0x800C9718
     * vr01:0x800CA620
     * vr01:0x800D0528
     * vr01:0x800D3510
     * vr01:0x800D4D74
     * vr01:0x800D6250
     * vr01:0x800DACF0
     * vr01:0x800DFE18
     * vr01:0x800E25CC
     * vr02:0x800C6B10
     * vr02:0x800C9070
     * vr02:0x800C9718
     * vr02:0x800CA620
     * vr02:0x800D0528
     * vr02:0x800D3510
     * vr02:0x800D4D74
     * vr02:0x800D6250
     * vr02:0x800DACF0
     * vr02:0x800DFE18
     * vr02:0x800E25CC
     * vr03:0x800C6B10
     * vr03:0x800C9070
     * vr03:0x800C9718
     * vr03:0x800CA620
     * vr03:0x800D0528
     * vr03:0x800D3510
     * vr03:0x800D4D74
     * vr03:0x800D6250
     * vr03:0x800DACF0
     * vr03:0x800DFE18
     * vr03:0x800E25CC
     * vr04:0x800C6B10
     * vr04:0x800C9070
     * vr04:0x800C9718
     * vr04:0x800CA620
     * vr04:0x800D0528
     * vr04:0x800D3510
     * vr04:0x800D4D74
     * vr04:0x800D6250
     * vr04:0x800DACF0
     * vr04:0x800DFE18
     * vr04:0x800E25CC
     * vr05:0x800C6B20
     * vr05:0x800C9080
     * vr05:0x800C9728
     * vr05:0x800CA630
     * vr05:0x800D0538
     * vr05:0x800D3520
     * vr05:0x800D4D84
     * vr05:0x800D6260
     * vr05:0x800D8478
     * vr05:0x800DB80C
     * vr05:0x800E0934
     * vr05:0x800E30E8
     * vr06:0x800C6B40
     * vr06:0x800C9FBC
     * vr06:0x800CA664
     * vr06:0x800CB56C
     * vr06:0x800D1474
     * vr06:0x800D445C
     * vr06:0x800D5CC0
     * vr06:0x800D719C
     * vr06:0x800DBC3C
     * vr06:0x800E0D64
     * vr06:0x800E3518
     * vr07:0x800C6B10
     * vr07:0x800C9070
     * vr07:0x800C9718
     * vr07:0x800CA620
     * vr07:0x800D0528
     * vr07:0x800D3510
     * vr07:0x800D4D74
     * vr07:0x800D6250
     * vr07:0x800DACF0
     * vr07:0x800DFE18
     * vr07:0x800E25CC
     * vr08:0x800C6B10
     * vr08:0x800C9070
     * vr08:0x800C9718
     * vr08:0x800CA620
     * vr08:0x800D0528
     * vr08:0x800D3510
     * vr08:0x800D4D74
     * vr08:0x800D6250
     * vr08:0x800DACF0
     * vr08:0x800DFE18
     * vr08:0x800E25CC
     * vr09:0x800C6BB4
     * vr09:0x800C9114
     * vr09:0x800C97BC
     * vr09:0x800CA6C4
     * vr09:0x800D05CC
     * vr09:0x800D35B4
     * vr09:0x800D4E18
     * vr09:0x800D89CC
     * vr09:0x800DDB34
     * vr09:0x800E2C5C
     * vr09:0x800E5410
     * vr10:0x800C6CDC
     * vr10:0x800C923C
     * vr10:0x800C98E4
     * vr10:0x800CA7EC
     * vr10:0x800D06F4
     * vr10:0x800D36DC
     * vr10:0x800D4F40
     * vr10:0x800DB15C
     * vr10:0x800E1158
     * vr10:0x800E6280
     * vr10:0x800E8A34
     * vrdemo:0x800C8F68
     * vrdemo:0x800CA908
     * vrdemo:0x800CB630
     */
    return incoming_result;
}

uint32 free_record_word_24(uint32 record_address, uint32 incoming_result)
{
    uint32 block_address;

    /* Original occurrences
     * d00a:0x800DC1F0
     * d00a:0x800E1C1C
     * d00aa:0x800DBB9C
     * d00aa:0x800E15C8
     * d01a:0x800D00AC
     * d01a:0x800D05FC
     * d03a:0x800C9250
     * d11c:0x800C8694
     * d16e:0x800D0380
     * d16e:0x800D1C1C
     * d18a:0x800D9584
     * d18a:0x800DA020
     * ending:0x800CB250
     * ending:0x800CB7A0
     * opening:0x800C8994
     * opening:0x800CD8D8
     * s00a:0x800E0C54
     * s00aa:0x800E07E0
     * s01a:0x800E4B90
     * s02a:0x800DC634
     * s02a:0x800E304C
     * s02b:0x800E30E8
     * s02c:0x800E3F34
     * s02d:0x800E364C
     * s02e:0x800E3F34
     * s03a:0x800D2518
     * s03a:0x800D53EC
     * s03b:0x800D32B4
     * s03b:0x800D3804
     * s03c:0x800D67B8
     * s03c:0x800D8BE0
     * s03d:0x800DA0C8
     * s03d:0x800DBF40
     * s03e:0x800CDC28
     * s04a:0x800DBC28
     * s04b:0x800D0D00
     * s04b:0x800D2B08
     * s04br:0x800D0D00
     * s04br:0x800D2B08
     * s04c:0x800CD924
     * s04c:0x800CF72C
     * s05a:0x800CF618
     * s05a:0x800D2740
     * s06a:0x800E2A3C
     * s07a:0x800E4AB4
     * s07b:0x800E38D8
     * s07b:0x800E5078
     * s07c:0x800D58C0
     * s08a:0x800D8DD8
     * s08b:0x800DBA34
     * s08b:0x800E19CC
     * s08br:0x800DBA2C
     * s08br:0x800E19C4
     * s08c:0x800CD780
     * s08c:0x800D1E78
     * s08cr:0x800CD10C
     * s08cr:0x800D1804
     * s09a:0x800E2084
     * s10a:0x800D87DC
     * s10a:0x800E3BB8
     * s10ar:0x800D87DC
     * s10ar:0x800E3BB8
     * s11a:0x800D990C
     * s11b:0x800CC6CC
     * s11b:0x800CF67C
     * s11c:0x800D3984
     * s11d:0x800D35F8
     * s11e:0x800E0638
     * s11g:0x800CA340
     * s11g:0x800D18AC
     * s11h:0x800CB0C8
     * s11h:0x800CD4A0
     * s11i:0x800D6394
     * s12a:0x800CFE5C
     * s12a:0x800DAE7C
     * s12b:0x800DA060
     * s12c:0x800DA054
     * s13a:0x800E30D4
     * s14e:0x800D5778
     * s14e:0x800DDE28
     * s15a:0x800CB7C4
     * s15a:0x800D8954
     * s15b:0x800CD3A4
     * s15c:0x800E3D1C
     * s16a:0x800D2EAC
     * s16b:0x800C6890
     * s16c:0x800DEAFC
     * s16d:0x800DD934
     * s16d:0x800E101C
     * s17a:0x800CFCB0
     * s17a:0x800D23A0
     * s17ar:0x800CFCB0
     * s17ar:0x800D23A0
     * s18a:0x800E403C
     * s18a:0x800E458C
     * s19a:0x800DFD74
     * s19b:0x800D46DC
     * s19b:0x800DDBB0
     * s20a:0x800C8DE8
     * s20a:0x800C9FBC
     * selectvr:0x800CAED0
     * vr01:0x800D9DEC
     * vr02:0x800D9DEC
     * vr03:0x800D9DEC
     * vr04:0x800D9DEC
     * vr05:0x800DA908
     * vr06:0x800DAD38
     * vr07:0x800D9DEC
     * vr08:0x800D9DEC
     * vr09:0x800DCC30
     * vr10:0x800DF3C0
     * vrdemo:0x800C7058
     */
    block_address = r_u32(record_address + 0x24);
    if (block_address != 0)
        return defer_heap2_block_free(block_address);
    return incoming_result;
}

uint32 build_background_sprite(uint32 actor_address, uint32 texture_hash, uint32 packet_address, uint32 x, uint32 y)
{
    uint32 texture_address;
    uint32 page;
    uint32 coordinate;
    uint32 color_index;
    uint32 color;
    uint32 blue;
    uint32 palette;

    /* Original occurrences
     * selectvr:0x800CBA34
     * vrdemo:0x800C7BBC
     */
    texture_address = find_texture(texture_hash);
    page = r_u16(texture_address + 4);
    w_u32(packet_address, 0x05000000);
    w_u8(packet_address + 11, 0x64);
    w_u32(packet_address + 4, (page & 0x9FF) | 0xE1000200);
    coordinate = r_u8(texture_address + 8);
    w_u8(packet_address + 16, coordinate);
    coordinate = r_u8(texture_address + 9);
    w_u8(packet_address + 17, coordinate);
    color_index = r_u32(actor_address + 0x80);
    color = r_u32(0x800C59A4 + color_index * 12);
    w_u8(packet_address + 8, color);
    color_index = r_u32(actor_address + 0x80);
    color = r_u32(0x800C59A8 + color_index * 12);
    w_u8(packet_address + 9, color);
    color_index = r_u32(actor_address + 0x80);
    blue = r_u32(0x800C59AC + color_index * 12);
    w_u16(packet_address + 20, 160);
    w_u16(packet_address + 12, x);
    w_u16(packet_address + 14, y);
    w_u16(packet_address + 22, 224);
    w_u8(packet_address + 10, blue);
    palette = r_u16(texture_address + 6);
    w_u16(packet_address + 18, palette);
    return palette;
}

uint32 draw_selection_panel(uint32 actor_address, uint32 x, uint32 y, uint32 width, uint32 height)
{
    uint32 frame;
    uint32 panel_address;
    uint32 packets_address;
    uint32 packet_address;
    uint32 slot_address;
    uint32 ordering_address;
    uint32 packet_tag;
    uint32 ordering_tag;
    uint32 result;
    uint32 index;
    uint32 u;
    uint32 v;
    uint32 right;
    uint32 bottom;
    uint32 left;
    uint32 top;
    uint32 corner_x;
    uint32 corner_y;

    /* Original occurrences
     * selectvr:0x800D31D8
     * vrdemo:0x800CAE20
     */
    frame = r_u32(0x800AE0A0);
    panel_address = actor_address + frame * 16 + 0x2A4;
    w_u16(panel_address + 8, x);
    x += 3;
    w_u16(panel_address + 10, y);
    y += 3;
    slot_address = 0x800B4358 + frame * 4;
    w_u16(panel_address + 12, width);
    width -= 7;
    w_u16(panel_address + 14, height);
    height -= 7;
    ordering_address = r_u32(slot_address);
    packet_tag = r_u32(panel_address);
    ordering_tag = r_u32(ordering_address);
    w_u32(panel_address, (packet_tag & 0xFF000000) | (ordering_tag & 0xFFFFFF));
    ordering_address = r_u32(slot_address);
    ordering_tag = r_u32(ordering_address);
    packets_address = actor_address + frame * 320 + 36;
    result = (ordering_tag & 0xFF000000) | (panel_address & 0xFFFFFF);
    w_u32(ordering_address, result);
    if ((sint32)width < 0)
        return result;
    right = x + width;
    bottom = y + height;
    packet_address = packets_address;
    for (index = 0; index < 8; ++index)
    {
        if (index < 4)
        {
            u = (index % 2) * 10;
            v = (index / 2) * 10;
            w_u8(packet_address + 12, u - 64);
            w_u8(packet_address + 13, v - 80);
            w_u8(packet_address + 20, u - 55);
            w_u8(packet_address + 21, v - 80);
            w_u8(packet_address + 28, u - 64);
            w_u8(packet_address + 29, v - 71);
            w_u8(packet_address + 36, u - 55);
            w_u8(packet_address + 37, v - 71);
        }
        frame = r_u32(0x800AE0A0);
        slot_address = 0x800B4358 + frame * 4;
        ordering_address = r_u32(slot_address);
        packet_tag = r_u32(packet_address);
        ordering_tag = r_u32(ordering_address);
        w_u32(packet_address, (packet_tag & 0xFF000000) | (ordering_tag & 0xFFFFFF));
        ordering_address = r_u32(slot_address);
        ordering_tag = r_u32(ordering_address);
        w_u32(ordering_address, (ordering_tag & 0xFF000000) | (packet_address & 0xFFFFFF));
        packet_address += 40;
    }
    left = x - 9;
    top = y - 9;
    w_u16(packets_address + 0x58, left);
    w_u16(packets_address + 0x08, left);
    w_u16(packets_address + 0x80, right);
    w_u16(packets_address + 0x30, right);
    w_u16(packets_address + 0x32, top);
    w_u16(packets_address + 0x0A, top);
    w_u16(packets_address + 0x82, bottom);
    w_u16(packets_address + 0x5A, bottom);
    packet_address = packets_address;
    for (index = 0; index < 4; ++index)
    {
        corner_x = (uint32)r_s16(packet_address + 8);
        corner_y = (uint32)r_s16(packet_address + 10);
        w_u16(packet_address + 18, corner_y);
        corner_y += 9;
        w_u16(packet_address + 16, corner_x + 9);
        w_u16(packet_address + 24, corner_x);
        w_u16(packet_address + 26, corner_y);
        w_u16(packet_address + 32, corner_x + 9);
        w_u16(packet_address + 34, corner_y);
        packet_address += 40;
    }
    w_u8(packets_address + 0xAD, 0xB0);
    w_u8(packets_address + 0xB5, 0xB0);
    w_u16(packets_address + 0xAA, top);
    w_u16(packets_address + 0xB2, top);
    w_u16(packets_address + 0xBA, top + 9);
    w_u16(packets_address + 0xC2, top + 9);
    w_u8(packets_address + 0xE5, 0xC3);
    w_u8(packets_address + 0xED, 0xC3);
    w_u16(packets_address + 0xE2, bottom + 9);
    w_u16(packets_address + 0xEA, bottom + 9);
    w_u8(packets_address + 0xAC, 0xC9);
    w_u8(packets_address + 0xB4, 0xCA);
    w_u8(packets_address + 0xBC, 0xC9);
    w_u8(packets_address + 0xBD, 0xB9);
    w_u8(packets_address + 0xC4, 0xCA);
    w_u8(packets_address + 0xC5, 0xB9);
    w_u16(packets_address + 0xA8, x);
    w_u16(packets_address + 0xB0, x + width);
    w_u16(packets_address + 0xB8, x);
    w_u16(packets_address + 0xC0, x + width);
    w_u8(packets_address + 0xD4, 0xC9);
    w_u8(packets_address + 0xD5, 0xBA);
    w_u8(packets_address + 0xDC, 0xCA);
    w_u8(packets_address + 0xDD, 0xBA);
    w_u8(packets_address + 0xE4, 0xC9);
    w_u8(packets_address + 0xEC, 0xCA);
    w_u16(packets_address + 0xD0, x);
    w_u16(packets_address + 0xD2, bottom);
    w_u16(packets_address + 0xD8, x + width);
    w_u16(packets_address + 0xDA, bottom);
    w_u16(packets_address + 0xE0, x);
    w_u16(packets_address + 0xE8, x + width);
    w_u8(packets_address + 0xFC, 0xC0);
    w_u8(packets_address + 0xFD, 0xB9);
    w_u8(packets_address + 0x10C, 0xC0);
    w_u8(packets_address + 0x104, 0xC9);
    w_u8(packets_address + 0x114, 0xC9);
    w_u16(packets_address + 0xF8, left);
    w_u16(packets_address + 0x108, left);
    w_u8(packets_address + 0x12C, 0xD3);
    w_u8(packets_address + 0x13C, 0xD3);
    result = right + 9;
    w_u8(packets_address + 0x105, 0xB9);
    w_u8(packets_address + 0x10D, 0xBA);
    w_u8(packets_address + 0x115, 0xBA);
    w_u16(packets_address + 0xFA, y);
    w_u16(packets_address + 0x100, left + 9);
    w_u16(packets_address + 0x102, y);
    w_u16(packets_address + 0x10A, y + height);
    w_u16(packets_address + 0x110, left + 9);
    w_u16(packets_address + 0x112, y + height);
    w_u8(packets_address + 0x124, 0xCA);
    w_u8(packets_address + 0x125, 0xB9);
    w_u8(packets_address + 0x12D, 0xB9);
    w_u8(packets_address + 0x134, 0xCA);
    w_u8(packets_address + 0x135, 0xBA);
    w_u8(packets_address + 0x13D, 0xBA);
    w_u16(packets_address + 0x120, right);
    w_u16(packets_address + 0x122, y);
    w_u16(packets_address + 0x128, result);
    w_u16(packets_address + 0x12A, y);
    w_u16(packets_address + 0x130, right);
    w_u16(packets_address + 0x132, y + height);
    w_u16(packets_address + 0x138, result);
    w_u16(packets_address + 0x13A, y + height);
    return result;
}


/* Original file positions are metadata keys for extracted assets */
typedef struct
{
    const char *path;
    uint32 sector;
    uint32 bytes;
    uint32 sector_bytes;
} DISC_RESOURCE;

static const DISC_RESOURCE disc_resources[2][7] = {
    {
        {"DATA/1/MGS/STAGE.DIR", 132494, 71892992, 2048},
        {"DATA/1/MGS/RADIO.DAT", 131308, 1776851, 2048},
        {"DATA/1/MGS/FACE.DAT", 129595, 3508224, 2048},
        {"DATA/1/MGS/ZMOVIE.STR", 263308, 54559344, 2352},
        {"DATA/1/MGS/VOX.DAT", 167598, 196014080, 2048},
        {"DATA/1/MGS/DEMO.DAT", 3324, 258603008, 2048},
        {"DATA/1/MGS/BRF.DAT", 493, 5797888, 2048}
    },
    {
        {"DATA/2/MGS/STAGE.DIR", 100951, 71888896, 2048},
        {"DATA/2/MGS/RADIO.DAT", 99765, 1776851, 2048},
        {"DATA/2/MGS/FACE.DAT", 98052, 3508224, 2048},
        {"DATA/2/MGS/ZMOVIE.STR", 228306, 163181760, 2352},
        {"DATA/2/MGS/VOX.DAT", 136053, 188934144, 2048},
        {"DATA/2/MGS/DEMO.DAT", 3324, 194002944, 2048},
        {"DATA/2/MGS/BRF.DAT", 493, 5797888, 2048}
    }
};

static uint32 native_disc;

const char *resolve_native_resource_sector(uint32 sector, uint32 *byte_offset, uint32 *sector_bytes)
{
    const DISC_RESOURCE *resource;
    uint32 index;
    uint32 relative;

    if (!native_disc || !byte_offset || !sector_bytes)
        return NULL;
    for (index = 0; index < 7; ++index)
    {
        resource = &disc_resources[native_disc - 1][index];
        if (sector < resource->sector)
            continue;
        relative = sector - resource->sector;
        if (relative >= (resource->bytes + resource->sector_bytes - 1) / resource->sector_bytes)
            continue;
        *byte_offset = relative * resource->sector_bytes;
        *sector_bytes = resource->sector_bytes;
        return resource->path;
    }
    return NULL;
}

/* Read a bounded extracted-file range through the shared opener */
static sint32 read_native_file_extent(const char *path, uint32 offset, void *destination, uint32 bytes)
{
    FILE *stream;
    size_t length;
    size_t actual;
    sint32 failed;

    if (!path || (!destination && bytes) || offset > 0x7FFFFFFF)
        return -1;
    if (!xport_file_size(path, &length) || offset > length || bytes > length - offset)
        return -1;
    stream = xport_fopen(path, "rb");
    if (!stream)
        return -1;
    if (fseek(stream, (long)offset, SEEK_SET) != 0)
    {
        fclose(stream);
        return -1;
    }
    actual = xport_fread(destination, 1, bytes, stream);
    failed = ferror(stream);
    failed |= fclose(stream) != 0;
    return !failed && actual == bytes ? 1 : -1;
}

/* Ordinary resource reads retain the selected disc and exact byte bounds */
sint32 read_native_resource_extent(uint32 sector, uint32 destination_address, uint32 bytes)
{
    const char *path;
    const DISC_RESOURCE *resource;
    void *destination;
    uint32 offset;
    uint32 sector_bytes;
    uint32 index;

    path = resolve_native_resource_sector(sector, &offset, &sector_bytes);
    if (!path || sector_bytes != 2048)
        return -1;
    resource = NULL;
    for (index = 0; index < 7; ++index)
    {
        if (disc_resources[native_disc - 1][index].path == path)
        {
            resource = &disc_resources[native_disc - 1][index];
            break;
        }
    }
    if (!resource || offset > resource->bytes || bytes > resource->bytes - offset)
        return -1;
    if (!bytes)
        return 1;
    destination = psx_addr(destination_address, bytes);
    if (!destination)
        return -1;
    return read_native_file_extent(path, offset, destination, bytes);
}

/* Native file boundary for resident disc discovery and table initialization */
sint32 load_native_disc_resources(uint32 disc)
{
    static const char *movie_indices[2] = {"DATA/1/MGS/MOVIES/INDEX.TBL", "DATA/2/MGS/MOVIES/INDEX.TBL"};
    const DISC_RESOURCE *resources;
    uint8 stage[2048];
    uint8 movie[68];
    uint8 *table;
    size_t bytes;
    void *stage_storage;
    void *movie_storage;
    uint32 stage_bytes;
    uint32 stage_address;
    uint32 movie_address;
    uint32 count;
    uint32 index;
    uint32 sector;

    if (!disc)
        disc = native_disc;
    if (disc < 1 || disc > 2)
        return -1;
    resources = disc_resources[disc - 1];
    for (index = 0; index < 7; ++index)
    {
        if (index == 3)
            continue;
        if (!xport_file_size(resources[index].path, &bytes) || bytes != resources[index].bytes)
            return -1;
    }
    if (read_native_file_extent(resources[0].path, 0, stage, sizeof(stage)) != 1)
        return -1;
    stage_bytes = (uint32)stage[0] | ((uint32)stage[1] << 8) |
        ((uint32)stage[2] << 16) | ((uint32)stage[3] << 24);
    if (!stage_bytes || stage_bytes > sizeof(stage) - 4 || stage_bytes % 12)
        return -1;
    for (index = 0; index < stage_bytes; index += 12)
    {
        table = stage + 4 + index;
        sector = (uint32)table[8] | ((uint32)table[9] << 8) |
            ((uint32)table[10] << 16) | ((uint32)table[11] << 24);
        if ((uint64)sector * 2048 >= resources[0].bytes)
            return -1;
    }
    if (!xport_file_size(movie_indices[disc - 1], &bytes) || bytes != sizeof(movie))
        return -1;
    if (read_native_file_extent(movie_indices[disc - 1], 0, movie, sizeof(movie)) != 1)
        return -1;
    table = movie;
    count = (uint32)table[0] | ((uint32)table[1] << 8) |
        ((uint32)table[2] << 16) | ((uint32)table[3] << 24);
    if (count > 8)
        return -1;
    for (index = 0; index < count; ++index)
    {
        table = movie + 4 + index * 8;
        sector = (uint32)table[4] | ((uint32)table[5] << 8) |
            ((uint32)table[6] << 16) | ((uint32)table[7] << 24);
        if ((uint64)sector * 2352 >= resources[3].bytes)
            return -1;
    }
    stage_address = r_u32(0x8009FC48);
    if (stage_address && r_u32(0x8009FC40) != stage_bytes)
    {
        report_assertion(0x8001073C, 73);
        return -1;
    }
    if (!stage_address)
        stage_address = allocate_resident_block(stage_bytes);
    if (!stage_address)
        return -1;
    movie_address = r_u32(0x8009FC60);
    if (!movie_address)
        movie_address = allocate_resident_block(68);
    if (!movie_address)
        return -1;
    stage_storage = psx_addr(stage_address, stage_bytes);
    movie_storage = psx_addr(movie_address, 68);
    if (!stage_storage || !movie_storage)
        return -1;
    memcpy(stage_storage, stage + 4, stage_bytes);
    memcpy(movie_storage, movie, 68);
    for (index = 0; index < count; ++index)
    {
        sector = r_u32(movie_address + 8 + index * 8);
        w_u32(movie_address + 8 + index * 8, sector + resources[3].sector);
    }
    for (index = 0; index < 7; ++index)
        w_u32(0x8009FBF4 + index * 8, resources[index].sector);
    w_u32(0x8009FC3C, resources[0].sector);
    w_u32(0x8009FC40, stage_bytes);
    w_u32(0x8009FC44, stage_bytes / 12);
    w_u32(0x8009FC48, stage_address);
    w_u32(0x8009FC60, movie_address);
    native_disc = disc;
    return (sint32)disc - 1;
}

/* Native sector service preserves the original callback-visible request fields */
sint32 step_native_resource_request(RESOURCE_READ_CALLBACK dispatch)
{
    uint8 discarded[2048];
    const char *path;
    uint32 offset;
    uint32 sector_bytes;
    uint32 sector;
    uint32 words;
    uint32 destination;
    uint32 callback;
    uint32 result;
    uint32 remaining;
    uint32 processed;
    uint32 stopped;

    if (r_u32(0x8009FC38))
    {
        w_u32(0x8009FC38, 0);
        w_u32(0x8009FC30, 0);
    }
    if (r_s32(0x8009FC30) >= 0)
    {
        result = r_u32(0x8009FC30);
        w_u32(0x800B75D8, result);
        w_u32(0x8009FC30, 0xFFFFFFFF);
    }
    if (r_u32(0x8009FC34))
    {
        w_u32(0x800B75D8, 1);
        w_u32(0x8009FC34, 0);
        w_u32(0x8009FC38, 0);
        w_u32(0x8009FC30, 0xFFFFFFFF);
    }
    result = r_u32(0x800B75D8);
    if (result == 1)
    {
        w_u32(0x800B75E8, 0);
        w_u32(0x800B75D8, 2);
    }
    else if (result != 2)
        return result == 3 ? -1 : 0;
    callback = r_u32(0x800B75F8);
    if (callback && !dispatch)
        return -1;
    words = r_u32(0x800B75F4);
    if (words > 512)
        words = 512;
    sector = r_u32(0x800B75DC);
    destination = r_u32(0x800B75E0);
    if (destination)
    {
        if (read_native_resource_extent(sector, destination, words * 4) != 1)
            return -1;
    }
    else
    {
        path = resolve_native_resource_sector(sector, &offset, &sector_bytes);
        if (!path || sector_bytes != 2048 ||
            read_native_file_extent(path, offset, discarded, words * 4) != 1)
            return -1;
    }
    remaining = r_u32(0x800B75F4);
    callback = r_u32(0x800B75F8);
    if (callback && !dispatch)
        return -1;
    w_u32(0x800B75E4, words);
    w_u32(0x800B75F4, remaining - words);
    stopped = 0;
    if (callback)
    {
        result = dispatch(callback, 0x800B75D8);
        if (!result)
        {
            w_u32(0x8009FC30, 0);
            stopped = 1;
        }
        else if (result == 2)
            words = 0;
    }
    destination = r_u32(0x800B75E0);
    if (destination)
        w_u32(0x800B75E0, destination + words * 4);
    sector = r_u32(0x800B75DC);
    remaining = r_u32(0x800B75F4);
    w_u32(0x800B75DC, sector + 1);
    processed = r_u32(0x800B75EC);
    w_u32(0x800B75E8, 0);
    w_u32(0x800B75EC, processed + 1);
    if ((sint32)remaining <= 0)
    {
        w_u32(0x8009FC30, 0);
        stopped = 1;
    }
    return stopped ? 2 : 1;
}

/* Original callback tokens identify resident handlers with one guest-state argument */
uint32 dispatch_resource_read_callback(uint32 callback_address, uint32 request_address)
{
    switch (callback_address)
    {
    case 0x80023E88:
        return update_stage_index_read(request_address);
    case 0x800244C4:
        return update_stage_header_read(request_address);
    case 0x800243E4:
        return update_stage_resource_read(request_address);
    case 0x80024CB0:
        return update_demo_resource_read(request_address);
    default:
        abort();
    }
}

enum
{
    SAVE_ARCHIVE_CAPACITY = 1048576,
    SAVE_ARCHIVE_MAGIC = 0x5653474D,
    SAVE_GAME_RECORD = 0x454D4147
};

static sint32 read_save_archive(uint8 **archive, uint32 *size)
{
    uint8 *storage;
    uint32 count;
    uint32 offset;
    uint32 bytes;
    uint32 checksum;
    sint32 loaded;

    *archive = 0;
    *size = 0;
    storage = (uint8 *)malloc(SAVE_ARCHIVE_CAPACITY);
    if (!storage)
        return -1;
    loaded = xport_load(storage, SAVE_ARCHIVE_CAPACITY);
    if (loaded <= 0)
    {
        free(storage);
        return loaded;
    }
    if (loaded < 16 || xport_load_le32(storage) != SAVE_ARCHIVE_MAGIC ||
        xport_load_le32(storage + 4) != 1 || xport_load_le32(storage + 8) != (uint32)loaded)
        goto invalid;
    count = xport_load_le32(storage + 12);
    offset = 16;
    while (count)
    {
        if ((uint32)loaded - offset < 16)
            goto invalid;
        bytes = xport_load_le32(storage + offset + 8);
        if (bytes == 0 || bytes > (uint32)loaded - offset - 16)
            goto invalid;
        checksum = saved_game_checksum(bytes, xport_host_ref(storage + offset + 16));
        if (checksum != xport_load_le32(storage + offset + 12))
            goto invalid;
        offset += 16 + bytes;
        --count;
    }
    if (offset != (uint32)loaded)
        goto invalid;
    *archive = storage;
    *size = loaded;
    return 1;
invalid:
    free(storage);
    return -1;
}

sint32 save_record(uint32 kind, uint32 index, const void *data, uint32 bytes)
{
    uint8 *archive;
    uint8 *replacement;
    uint32 size;
    uint32 offset;
    uint32 old_record = 0;
    uint32 old_bytes = 0;
    uint32 record_bytes;
    uint32 next_size;
    uint32 count;
    uint32 checksum;
    sint32 result;

    if (!data || bytes == 0 || bytes > SAVE_ARCHIVE_CAPACITY - 32)
        return -1;
    result = read_save_archive(&archive, &size);
    if (result < 0)
        return -1;
    count = size ? xport_load_le32(archive + 12) : 0;
    for (offset = 16; offset < size; offset += 16 + record_bytes)
    {
        record_bytes = xport_load_le32(archive + offset + 8);
        if (xport_load_le32(archive + offset) == kind &&
            xport_load_le32(archive + offset + 4) == index)
        {
            if (old_record)
            {
                free(archive);
                return -1;
            }
            old_record = offset;
            old_bytes = 16 + record_bytes;
        }
    }
    if (size == 0)
        size = 16;
    next_size = size - old_bytes;
    if (next_size > SAVE_ARCHIVE_CAPACITY - 16 ||
        bytes > SAVE_ARCHIVE_CAPACITY - next_size - 16)
    {
        free(archive);
        return -1;
    }
    next_size += 16 + bytes;
    replacement = (uint8 *)malloc(next_size);
    if (!replacement)
    {
        free(archive);
        return -1;
    }
    xport_store_le32(replacement, SAVE_ARCHIVE_MAGIC);
    xport_store_le32(replacement + 4, 1);
    xport_store_le32(replacement + 8, next_size);
    xport_store_le32(replacement + 12, count + (old_record ? 0 : 1));
    if (old_record)
    {
        memcpy(replacement + 16, archive + 16, old_record - 16);
        memcpy(replacement + old_record + 16 + bytes, archive + old_record + old_bytes,
            size - old_record - old_bytes);
        offset = old_record;
    }
    else
    {
        if (archive)
            memcpy(replacement + 16, archive + 16, size - 16);
        offset = size;
    }
    checksum = saved_game_checksum(bytes, xport_host_ref((void *)data));
    xport_store_le32(replacement + offset, kind);
    xport_store_le32(replacement + offset + 4, index);
    xport_store_le32(replacement + offset + 8, bytes);
    xport_store_le32(replacement + offset + 12, checksum);
    memcpy(replacement + offset + 16, data, bytes);
    result = xport_save(replacement, next_size);
    free(replacement);
    free(archive);
    return result;
}

sint32 load_record(uint32 kind, uint32 index, void *data, uint32 capacity)
{
    uint8 *archive;
    uint32 size;
    uint32 offset;
    uint32 bytes;
    uint32 found = 0;
    sint32 result;

    if (!data || !capacity)
        return -1;
    result = read_save_archive(&archive, &size);
    if (result <= 0)
        return result;
    for (offset = 16; offset < size; offset += 16 + bytes)
    {
        bytes = xport_load_le32(archive + offset + 8);
        if (xport_load_le32(archive + offset) == kind &&
            xport_load_le32(archive + offset + 4) == index)
        {
            if (found || bytes > capacity)
            {
                free(archive);
                return -1;
            }
            found = offset;
        }
    }
    result = 0;
    if (found)
    {
        bytes = xport_load_le32(archive + found + 8);
        memcpy(data, archive + found + 16, bytes);
        result = bytes;
    }
    free(archive);
    return result;
}

static int compare_save_indices(const void *left, const void *right)
{
    uint32 first = *(const uint32 *)left;
    uint32 second = *(const uint32 *)right;

    return (first > second) - (first < second);
}

sint32 list_save_records(uint32 kind, uint32 *indices, uint32 capacity)
{
    uint8 *archive;
    uint32 *keys;
    uint32 size;
    uint32 offset;
    uint32 bytes;
    uint32 count = 0;
    uint32 index;
    sint32 result;

    if (!indices && capacity)
        return -1;
    result = read_save_archive(&archive, &size);
    if (result <= 0)
        return result;
    for (offset = 16; offset < size; offset += 16 + bytes)
    {
        bytes = xport_load_le32(archive + offset + 8);
        if (xport_load_le32(archive + offset) == kind)
            ++count;
    }
    if (!count)
    {
        free(archive);
        return 0;
    }
    if (indices && count > capacity)
    {
        free(archive);
        return -1;
    }
    keys = (uint32 *)malloc(count * sizeof(*keys));
    if (!keys)
    {
        free(archive);
        return -1;
    }
    index = 0;
    for (offset = 16; offset < size; offset += 16 + bytes)
    {
        bytes = xport_load_le32(archive + offset + 8);
        if (xport_load_le32(archive + offset) == kind)
            keys[index++] = xport_load_le32(archive + offset + 4);
    }
    qsort(keys, count, sizeof(*keys), compare_save_indices);
    result = count;
    for (index = 1; index < count; ++index)
    {
        if (keys[index] == keys[index - 1])
        {
            result = -1;
            break;
        }
    }
    if (result > 0 && indices)
        memcpy(indices, keys, count * sizeof(*keys));
    free(keys);
    free(archive);
    return result;
}

sint32 delete_save_record(uint32 kind, uint32 index)
{
    uint8 *archive;
    uint32 size;
    uint32 offset;
    uint32 bytes;
    uint32 found = 0;
    uint32 removed;
    sint32 result;

    result = read_save_archive(&archive, &size);
    if (result <= 0)
        return result;
    for (offset = 16; offset < size; offset += 16 + bytes)
    {
        bytes = xport_load_le32(archive + offset + 8);
        if (xport_load_le32(archive + offset) == kind &&
            xport_load_le32(archive + offset + 4) == index)
        {
            if (found)
            {
                free(archive);
                return -1;
            }
            found = offset;
        }
    }
    if (!found)
    {
        free(archive);
        return 0;
    }
    removed = 16 + xport_load_le32(archive + found + 8);
    memmove(archive + found, archive + found + removed, size - found - removed);
    size -= removed;
    xport_store_le32(archive + 8, size);
    xport_store_le32(archive + 12, xport_load_le32(archive + 12) - 1);
    result = xport_save(archive, size);
    free(archive);
    return result;
}

sint32 save_captured_picture(uint32 picture_index, uint32 picture_number)
{
    uint8 *record;
    uint8 digits[5];
    char title[23];
    uint32 stream_address;
    uint32 stream_bytes;
    uint32 packed;
    sint32 result;

    stream_address = r_u32(0x800C0438);
    stream_bytes = r_u32(0x800C043C);
    if (picture_number < 1 || picture_number > 17 || stream_bytes > 16124 ||
        (stream_bytes && !stream_address))
        return -1;
    digits[0] = 0x82;
    digits[1] = 0x4F + picture_number / 10;
    digits[2] = 0x82;
    digits[3] = 0x4F + picture_number % 10;
    digits[4] = 0;
    sprintf(title, "%s%s%s%s", (const char *)psx_addr(0x80012A64, 7),
        (const char *)psx_addr(0x80012A6C, 3), (const char *)psx_addr(0x80012A70, 11),
        (const char *)digits);
    record = (uint8 *)malloc(16163);
    if (!record)
        return -1;
    memset(record, 0, 16163);
    xport_store_le32(record, 1);
    xport_store_le32(record + 4, 23);
    packed = r_u8(0x800C0440) | 0x80808000;
    w_u32(0x800C0440, packed);
    xport_store_le32(record + 8, packed);
    xport_store_le32(record + 12, 16124);
    memcpy(record + 16, title, 23);
    if (stream_bytes)
        memcpy(record + 39, psx_addr(stream_address, stream_bytes), stream_bytes);
    w_u32(0x800ADB6C, 1);
    result = save_record(0x544F4850, picture_index, record, 16163);
    w_u32(0x800ADB6C, 0);
    free(record);
    return result;
}

sint32 save_game(uint32 heap_index)
{
    uint32 buffer_address;
    uint32 name_bytes;
    sint32 result;

    /* Native game-state action, without card metadata or slot selection */
    for (name_bytes = 0; name_bytes < 16; ++name_bytes)
    {
        if (!r_u8(0x800B7508 + name_bytes))
            break;
    }
    if (name_bytes == 16)
        return -1;
    w_u32(0x800ADB6C, 1);
    buffer_address = allocate_heap_block(heap_index, 8192);
    if (!buffer_address)
    {
        w_u32(0x800ADB6C, 0);
        return -1;
    }
    function_80016768(buffer_address, 8192);
    write_game_save_payload(buffer_address + 256);
    result = save_record(SAVE_GAME_RECORD, 0, psx_addr(buffer_address + 256, 7872), 7872);
    free_heap_block(heap_index, buffer_address);
    w_u32(0x800ADB6C, 0);
    return result;
}

sint32 load_game(void)
{
    uint8 *payload;
    uint32 buffer_address = 0;
    uint32 old_flags;
    uint32 flags;
    uint32 checksum;
    uint32 command;
    sint32 result = -1;
    sint32 bytes;

    /* Validate the native input before applying any saved gameplay state */
    w_u32(0x800ADB6C, 1);
    payload = (uint8 *)malloc(7872);
    if (!payload)
        goto finished;
    bytes = load_record(SAVE_GAME_RECORD, 0, payload, 7872);
    if (bytes == 0)
    {
        result = 0;
        goto finished;
    }
    if (bytes != 7872)
        goto finished;
    if (xport_load_le32(payload) != 2624 || xport_load_le32(payload + 8) != 95 ||
        xport_load_le32(payload + 12) != 2048 || !memchr(payload + 32, 0, 16))
        goto finished;
    checksum = saved_game_checksum(2616, xport_host_ref(payload + 8));
    if (xport_load_le32(payload + 4) != checksum)
        goto finished;
    buffer_address = allocate_heap_block(0, 8192);
    if (!buffer_address)
        goto finished;
    memcpy(psx_addr(buffer_address + 256, 7872), payload, 7872);
    old_flags = r_u16(0x800B751C) & 0xF7FF;
    if (!restore_game_state(buffer_address + 256))
        goto finished;
    if (old_flags & 0x10)
    {
        flags = r_u16(0x800B751C);
        w_u16(0x800B751C, (flags & 0x1FFF) | (old_flags & 0xE000));
    }
    if (old_flags & 8)
    {
        flags = r_u16(0x800B751C);
        w_u16(0x800B751C, (flags & 0xEFF8) | (old_flags & 0x1007));
    }
    flags = r_u16(0x800B751C);
    w_u16(0x800B751C, flags & 0xFFE7);
    commit_backup_state_halfword(0x800B751C);
    command = (r_s16(0x800B751C) & 0x8000) ? 0xFF000005 : 0xFF000006;
    function_80034b24(command, 0);
    result = 1;
finished:
    if (buffer_address)
        free_heap_block(0, buffer_address);
    free(payload);
    w_u32(0x800ADB6C, 0);
    return result;
}


uint32 sub_800D102C(uint32 target, uint32 phase_bits)
{
    /* original occurrences
     * abst:0x800D102C
     * change:0x800C6DBC
     * demosel:0x800C8B18
     * s01a:0x800C6908
     * s03d:0x800C8738
     * title:0x800D5754
     * vr01:0x800E11B8
     * vr02:0x800E11B8
     * vr03:0x800E11B8
     * vr04:0x800E11B8
     * vr05:0x800E1CD4
     * vr06:0x800E2104
     * vr07:0x800E11B8
     * vr08:0x800E11B8
     * vr09:0x800E3FFC
     * vr10:0x800E7620
     * SLUS_005.94:0x80038D40
     */
    sint32 phase = (sint32)phase_bits;
    uint32 step;
    uint32 product;
    uint32 red;
    uint32 color;

    if (phase < 8)
        return 0x00FFFF80;
    step = (uint32)phase - 8;
    if (step >= 9)
        step = 8;
    product = (255 - target) * step;
    red = 128 - (step << 4);
    color = 255 - (uint32)((sint32)product / 8);
    return red | (color << 8) | (color << 16);
}


uint32 sub_800CBF0C(uint32 actor_address)
{
    /* original occurrences
     * selectvr:0x800CBF0C
     * vrdemo:0x800C8094
     */
    uint32 sequence;
    uint32 next;
    uint32 current_color;
    uint32 next_color;
    uint32 current_offset;
    uint32 next_offset;
    uint32 component;
    uint32 palette;
    uint32 phase;
    uint32 table_address;
    uint32 first;
    uint32 second;
    uint32 weighted;
    uint32 color;
    uint32 frame;
    uint32 result;

    sequence = r_u32(actor_address + 0xE4);
    next = sequence + 1;
    current_color = r_u32(0x800C5A64 + (sequence << 2));
    next = (uint32)((sint32)next % 4);
    next_color = r_u32(0x800C5A64 + (next << 2));
    current_offset = current_color * 12;
    next_offset = next_color * 12;
    for (component = 0; component < 3; ++component)
    {
        palette = r_u32(actor_address + 0xD4);
        phase = r_u32(actor_address + 0xD0);
        table_address = 0x800C59D4 + palette * 36;
        first = r_u32(table_address + current_offset + component * 4);
        first *= 900 - phase;
        second = r_u32(table_address + next_offset + component * 4);
        weighted = first + second * phase;
        color = (uint32)((sint32)weighted / 900);
        w_u32(actor_address + 0xD8 + component * 4, color);
        frame = r_u32(actor_address + 0xCC);
        if ((sint32)frame < 30)
        {
            weighted = color * frame;
            w_u32(actor_address + 0xD8 + component * 4, (uint32)((sint32)weighted / 30));
        }
        else if ((sint32)frame >= 148)
        {
            weighted = color * (177 - frame);
            w_u32(actor_address + 0xD8 + component * 4, (uint32)((sint32)weighted / 30));
        }
    }
    phase = r_u32(actor_address + 0xD0) + 1;
    w_u32(actor_address + 0xD0, phase);
    if ((sint32)phase < 901)
        return 1;
    sequence = r_u32(actor_address + 0xE4);
    w_u32(actor_address + 0xD0, 0);
    result = (uint32)((sint32)(sequence + 1) % 4);
    w_u32(actor_address + 0xE4, result);
    return result;
}

uint32 sub_80022DD4(uint32 block_address, uint32 incoming_result)
{
    /* original occurrences
     * SLUS_005.94:0x80022DD4
     * SLUS_005.94:0x8003F5B8
     */
    if (block_address)
        return free_heap2_block(block_address);
    return incoming_result;
}

uint32 sub_800DF0D8(uint32 option)
{
    /* original occurrences
     * s02c:0x800DF0D8
     * s02e:0x800DF0D8
     */
    return gcl_option_integer_or(option & 0xFF, 0);
}

uint32 sub_800D1E1C(uint32 option)
{
    /* original occurrences
     * s04b:0x800D1E1C
     * s04br:0x800D1E1C
     */
    return gcl_option_integer_or(option & 0xFF, 0);
}

uint32 sub_800E30E4(uint32 option)
{
    /* original occurrences
     * s10a:0x800E30E4
     * s10ar:0x800E30E4
     */
    return gcl_option_integer_or(option & 0xFF, 0);
}

uint32 sub_800D10EC(uint32 option)
{
    /* original occurrences
     * s17a:0x800D10EC
     * s17ar:0x800D10EC
     */
    return gcl_option_integer_or(option & 0xFF, 0);
}

uint32 sub_800D8DD8(uint32 option)
{
    /* original occurrences
     * vr01:0x800D8DD8
     * vr02:0x800D8DD8
     * vr03:0x800D8DD8
     * vr04:0x800D8DD8
     * vr07:0x800D8DD8
     * vr08:0x800D8DD8
     */
    return gcl_option_integer_or(option & 0xFF, 0);
}

uint32 sub_800DF0FC(uint32 option, uint32 default_value)
{
    uint32 parameter_address;

    /* original occurrences
     * s02c:0x800DF0FC
     * s02e:0x800DF0FC
     */
    parameter_address = gcl_get_option(option & 0xFF);
    if (parameter_address)
        return gcl_parameter_to_int(parameter_address) & 0xFFFF;
    return default_value & 0xFFFF;
}

uint32 sub_800DF144(uint32 option)
{
    /* original occurrences
     * s02c:0x800DF144
     * s02e:0x800DF144
     */
    return sub_800DF0FC(option & 0xFF, 0) & 0xFFFF;
}

uint32 sub_800DF168(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address)
{
    uint32 parameter_address;

    /* original occurrences
     * s02c:0x800DF168
     * s02e:0x800DF168
     */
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

uint32 sub_800DF1E8(uint32 option, uint32 vector_address)
{
    /* original occurrences
     * s02c:0x800DF1E8
     * s02e:0x800DF1E8
     */
    return sub_800DF168(option & 0xFF, 0, 0, 0, vector_address);
}

uint32 sub_800D1E40(uint32 option, uint32 default_value)
{
    uint32 parameter_address;

    /* original occurrences
     * s04b:0x800D1E40
     * s04br:0x800D1E40
     */
    parameter_address = gcl_get_option(option & 0xFF);
    if (parameter_address)
        return gcl_parameter_to_int(parameter_address) & 0xFFFF;
    return default_value & 0xFFFF;
}

uint32 sub_800D1E88(uint32 option)
{
    /* original occurrences
     * s04b:0x800D1E88
     * s04br:0x800D1E88
     */
    return sub_800D1E40(option & 0xFF, 0) & 0xFFFF;
}

uint32 sub_800D1EAC(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address)
{
    uint32 parameter_address;

    /* original occurrences
     * s04b:0x800D1EAC
     * s04br:0x800D1EAC
     */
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

uint32 sub_800D1F2C(uint32 option, uint32 vector_address)
{
    /* original occurrences
     * s04b:0x800D1F2C
     * s04br:0x800D1F2C
     */
    return sub_800D1EAC(option & 0xFF, 0, 0, 0, vector_address);
}

uint32 sub_800E3108(uint32 option, uint32 default_value)
{
    uint32 parameter_address;

    /* original occurrences
     * s10a:0x800E3108
     * s10ar:0x800E3108
     */
    parameter_address = gcl_get_option(option & 0xFF);
    if (parameter_address)
        return gcl_parameter_to_int(parameter_address) & 0xFFFF;
    return default_value & 0xFFFF;
}

uint32 sub_800E3150(uint32 option)
{
    /* original occurrences
     * s10a:0x800E3150
     * s10ar:0x800E3150
     */
    return sub_800E3108(option & 0xFF, 0) & 0xFFFF;
}

uint32 sub_800E3174(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address)
{
    uint32 parameter_address;

    /* original occurrences
     * s10a:0x800E3174
     * s10ar:0x800E3174
     */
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

uint32 sub_800E31F4(uint32 option, uint32 vector_address)
{
    /* original occurrences
     * s10a:0x800E31F4
     * s10ar:0x800E31F4
     */
    return sub_800E3174(option & 0xFF, 0, 0, 0, vector_address);
}

uint32 sub_800D1110(uint32 option, uint32 default_value)
{
    uint32 parameter_address;

    /* original occurrences
     * s17a:0x800D1110
     * s17ar:0x800D1110
     */
    parameter_address = gcl_get_option(option & 0xFF);
    if (parameter_address)
        return gcl_parameter_to_int(parameter_address) & 0xFFFF;
    return default_value & 0xFFFF;
}

uint32 sub_800D1158(uint32 option)
{
    /* original occurrences
     * s17a:0x800D1158
     * s17ar:0x800D1158
     */
    return sub_800D1110(option & 0xFF, 0) & 0xFFFF;
}

uint32 sub_800D117C(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address)
{
    uint32 parameter_address;

    /* original occurrences
     * s17a:0x800D117C
     * s17ar:0x800D117C
     */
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

uint32 sub_800D11FC(uint32 option, uint32 vector_address)
{
    /* original occurrences
     * s17a:0x800D11FC
     * s17ar:0x800D11FC
     */
    return sub_800D117C(option & 0xFF, 0, 0, 0, vector_address);
}

uint32 sub_800D8DFC(uint32 option, uint32 default_value)
{
    uint32 parameter_address;

    /* original occurrences
     * vr01:0x800D8DFC
     * vr02:0x800D8DFC
     * vr03:0x800D8DFC
     * vr04:0x800D8DFC
     * vr07:0x800D8DFC
     * vr08:0x800D8DFC
     */
    parameter_address = gcl_get_option(option & 0xFF);
    if (parameter_address)
        return gcl_parameter_to_int(parameter_address) & 0xFFFF;
    return default_value & 0xFFFF;
}

uint32 sub_800D8E44(uint32 option)
{
    /* original occurrences
     * vr01:0x800D8E44
     * vr02:0x800D8E44
     * vr03:0x800D8E44
     * vr04:0x800D8E44
     * vr07:0x800D8E44
     * vr08:0x800D8E44
     */
    return sub_800D8DFC(option & 0xFF, 0) & 0xFFFF;
}

uint32 sub_800D8E68(uint32 option, uint32 default_x, uint32 default_y, uint32 default_z, uint32 vector_address)
{
    uint32 parameter_address;

    /* original occurrences
     * vr01:0x800D8E68
     * vr02:0x800D8E68
     * vr03:0x800D8E68
     * vr04:0x800D8E68
     * vr07:0x800D8E68
     * vr08:0x800D8E68
     */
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

uint32 sub_800D8EE8(uint32 option, uint32 vector_address)
{
    /* original occurrences
     * vr01:0x800D8EE8
     * vr02:0x800D8EE8
     * vr03:0x800D8EE8
     * vr04:0x800D8EE8
     * vr07:0x800D8EE8
     * vr08:0x800D8EE8
     */
    return sub_800D8E68(option & 0xFF, 0, 0, 0, vector_address);
}

uint32 sub_800D6110(void)
{
    /* original occurrences
     * s02a:0x800D6110
     * s02b:0x800DE47C
     */
    return r_u32(0x800E7138);
}

uint32 sub_800DF218(uint32 message_id, uint32 candidate_count, uint32 codes_address)
{
    uint32 message_storage;
    uint32 message_address;
    uint32 remaining;
    uint32 code;
    uint32 index;
    uint32 result;

    /* original occurrences
     * s02c:0x800DF218
     * s02e:0x800DF218
     */
    remaining = find_current_message(message_id & 0xFFFF, xport_host_ref(&message_storage));
    result = 0xFFFFFFFF;
    if ((sint32)remaining <= 0)
        return result;
    memcpy(&message_address, &message_storage, sizeof(message_address));
    while ((sint32)remaining > 0)
    {
        code = r_u16(message_address + 4);
        for (index = 0; (sint32)index < (sint32)candidate_count; ++index)
        {
            if (code == r_u16(codes_address + index * 2))
            {
                result = index;
                w_u32(0x800E7BB0, r_u16(message_address + 6));
            }
        }
        --remaining;
        message_address += 20;
    }
    return result;
}

uint32 sub_800DF2C8(void)
{
    /* original occurrences
     * s02c:0x800DF2C8
     * s02e:0x800DF2C8
     */
    return r_u32(0x800E7BB0);
}

uint32 sub_800DF308(uint32 destination_address, XportMemoryRef matrix, XportMemoryRef first_input, XportMemoryRef second_input)
{
    uint16 first[4];
    uint16 second[4];
    uint16 *vector;
    XportMemoryRef input;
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

    /* original occurrences
     * s02c:0x800DF308
     * s02e:0x800DF308
     */
    if (matrix.kind == XPORT_MEMORY_REF_GUEST ? matrix.guest_address != 0 : matrix.host_pointer != 0)
    {
        set_transform_matrix(matrix);
        transform_short_vectors(first_input, xport_host_ref(first), 1);
        transform_short_vectors(second_input, xport_host_ref(second), 1);
    }
    else
    {
        for (group = 0; group < 2; ++group)
        {
            input = group ? second_input : first_input;
            vector = group ? second : first;
            for (word = 0; word < 2; ++word)
            {
                if (input.kind == XPORT_MEMORY_REF_GUEST)
                {
                    address = input.guest_address + word * 4;
                    left_address = address + 3;
                    lane = left_address & 3;
                    value = r_masked_u32(left_address & 0xFFFFFFFC, (1 << (lane + 1)) - 1);
                    value <<= (3 - lane) * 8;
                    lane = address & 3;
                    right = r_masked_u32(address & 0xFFFFFFFC, (0xF << lane) & 0xF);
                    mask = 0xFFFFFFFF >> (lane * 8);
                    value = (value & ~mask) | (right >> (lane * 8));
                }
                else
                    memcpy(&value, (const uint8 *)input.host_pointer + word * 4, sizeof(value));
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

uint32 sub_800D1F5C(uint32 message_id, uint32 candidate_count, uint32 codes_address)
{
    uint32 message_storage;
    uint32 message_address;
    uint32 remaining;
    uint32 code;
    uint32 index;
    uint32 result;

    /* original occurrences
     * s04b:0x800D1F5C
     * s04br:0x800D1F5C
     */
    remaining = find_current_message(message_id & 0xFFFF, xport_host_ref(&message_storage));
    result = 0xFFFFFFFF;
    if ((sint32)remaining <= 0)
        return result;
    memcpy(&message_address, &message_storage, sizeof(message_address));
    while ((sint32)remaining > 0)
    {
        code = r_u16(message_address + 4);
        for (index = 0; (sint32)index < (sint32)candidate_count; ++index)
        {
            if (code == r_u16(codes_address + index * 2))
            {
                result = index;
                w_u32(0x800E29AC, r_u16(message_address + 6));
            }
        }
        --remaining;
        message_address += 20;
    }
    return result;
}

uint32 sub_800D204C(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address)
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

    /* original occurrences
     * s04b:0x800D204C
     * s04br:0x800D204C
     */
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

uint32 sub_800D5C78(void)
{
    /* original occurrences
     * s07a:0x800D5C78
     * s13a:0x800E13B0
     */
    return r_u32(0x800E7218);
}

uint32 sub_800C737C(void)
{
    /* original occurrences
     * s10a:0x800C737C
     * s10ar:0x800C737C
     */
    return r_u32(0x800E7638);
}

uint32 sub_800E3224(uint32 message_id, uint32 candidate_count, uint32 codes_address)
{
    uint32 message_storage;
    uint32 message_address;
    uint32 remaining;
    uint32 code;
    uint32 index;
    uint32 result;

    /* original occurrences
     * s10a:0x800E3224
     * s10ar:0x800E3224
     */
    remaining = find_current_message(message_id & 0xFFFF, xport_host_ref(&message_storage));
    result = 0xFFFFFFFF;
    if ((sint32)remaining <= 0)
        return result;
    memcpy(&message_address, &message_storage, sizeof(message_address));
    while ((sint32)remaining > 0)
    {
        code = r_u16(message_address + 4);
        for (index = 0; (sint32)index < (sint32)candidate_count; ++index)
        {
            if (code == r_u16(codes_address + index * 2))
            {
                result = index;
                w_u32(0x800E7BA8, r_u16(message_address + 6));
            }
        }
        --remaining;
        message_address += 20;
    }
    return result;
}

uint32 sub_800E32D4(void)
{
    /* original occurrences
     * s10a:0x800E32D4
     * s10ar:0x800E32D4
     */
    return r_u32(0x800E7BA8);
}

uint32 sub_800E3314(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address)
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

    /* original occurrences
     * s10a:0x800E3314
     * s10ar:0x800E3314
     */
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

uint32 sub_800D122C(uint32 message_id, uint32 candidate_count, uint32 codes_address)
{
    uint32 message_storage;
    uint32 message_address;
    uint32 remaining;
    uint32 code;
    uint32 index;
    uint32 result;

    /* original occurrences
     * s17a:0x800D122C
     * s17ar:0x800D122C
     */
    remaining = find_current_message(message_id & 0xFFFF, xport_host_ref(&message_storage));
    result = 0xFFFFFFFF;
    if ((sint32)remaining <= 0)
        return result;
    memcpy(&message_address, &message_storage, sizeof(message_address));
    while ((sint32)remaining > 0)
    {
        code = r_u16(message_address + 4);
        for (index = 0; (sint32)index < (sint32)candidate_count; ++index)
        {
            if (code == r_u16(codes_address + index * 2))
            {
                result = index;
                w_u32(0x800E9130, r_u16(message_address + 6));
            }
        }
        --remaining;
        message_address += 20;
    }
    return result;
}

uint32 sub_800D131C(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address)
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

    /* original occurrences
     * s17a:0x800D131C
     * s17ar:0x800D131C
     */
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

uint32 sub_800D9008(uint32 destination_address, uint32 matrix_address, uint32 first_address, uint32 second_address)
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

    /* original occurrences
     * vr01:0x800D9008
     * vr02:0x800D9008
     * vr03:0x800D9008
     * vr04:0x800D9008
     * vr07:0x800D9008
     * vr08:0x800D9008
     */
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

uint32 sub_800DF5C8(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result)
{
    uint32 entry_address;
    uint32 index;
    uint32 resource_address;
    uint32 result;

    /* original occurrences
     * s02c:0x800DF5C8
     * s02e:0x800DF5C8
     */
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

uint32 sub_800D230C(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result)
{
    uint32 entry_address;
    uint32 index;
    uint32 resource_address;
    uint32 result;

    /* original occurrences
     * s04b:0x800D230C
     * s04br:0x800D230C
     */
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

uint32 sub_800E35D4(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result)
{
    uint32 entry_address;
    uint32 index;
    uint32 resource_address;
    uint32 result;

    /* original occurrences
     * s10a:0x800E35D4
     * s10ar:0x800E35D4
     */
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

uint32 sub_800D92C8(uint32 stride16_count, uint32 stride16_first, uint32 stride48_count, uint32 stride48_first, uint32 incoming_result)
{
    uint32 entry_address;
    uint32 index;
    uint32 resource_address;
    uint32 result;

    /* original occurrences
     * vr01:0x800D92C8
     * vr02:0x800D92C8
     * vr03:0x800D92C8
     * vr04:0x800D92C8
     * vr07:0x800D92C8
     * vr08:0x800D92C8
     */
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

sint32 sub_800E3F64(uint32 actor_address, uint32 flags, uint32 duration)
{
    uint32 packets_address;
    uint32 draw_mode;
    uint32 first_word;
    uint32 second_word;
    uint32 third_word;
    uint32 fourth_word;
    uint32 brightness;

    /* original occurrences
     * s02c:0x800E3F64
     * s02e:0x800E3F64
     */
    packets_address = allocate_heap2_block(48);
    w_u32(actor_address + 0x24, packets_address);
    if (packets_address == 0)
        return -1;
    draw_mode = (flags & 2) ? 0xE1000220 : 0xE1000240;
    w_u8(packets_address + 3, 1);
    w_u32(packets_address + 4, draw_mode);
    w_u8(packets_address + 11, 1);
    w_u32(packets_address + 12, draw_mode);
    w_u8(packets_address + 19, 3);
    w_u8(packets_address + 23, 0x62);
    w_u16(packets_address + 28, 320);
    w_u16(packets_address + 24, 0);
    w_u16(packets_address + 26, 0);
    w_u16(packets_address + 30, 224);
    first_word = r_u32(packets_address + 16);
    second_word = r_u32(packets_address + 20);
    third_word = r_u32(packets_address + 24);
    fourth_word = r_u32(packets_address + 28);
    w_u32(packets_address + 32, first_word);
    w_u32(packets_address + 36, second_word);
    w_u32(packets_address + 40, third_word);
    w_u32(packets_address + 44, fourth_word);
    brightness = (flags & 1) ? 255 : 0;
    w_u8(packets_address + 20, brightness);
    w_u8(packets_address + 21, brightness);
    w_u8(packets_address + 22, brightness);
    w_u8(packets_address + 36, brightness);
    w_u8(packets_address + 37, brightness);
    w_u8(packets_address + 38, brightness);
    w_u32(actor_address + 0x30, brightness);
    w_u32(actor_address + 0x34, flags);
    w_u32(actor_address + 0x28, duration);
    w_u32(actor_address + 0x2C, 1);
    return 0;
}

sint32 sub_800D2B38(uint32 actor_address, uint32 flags, uint32 duration)
{
    uint32 packets_address;
    uint32 draw_mode;
    uint32 first_word;
    uint32 second_word;
    uint32 third_word;
    uint32 fourth_word;
    uint32 brightness;

    /* original occurrences
     * s04b:0x800D2B38
     * s04br:0x800D2B38
     */
    packets_address = allocate_heap2_block(48);
    w_u32(actor_address + 0x24, packets_address);
    if (packets_address == 0)
        return -1;
    draw_mode = (flags & 2) ? 0xE1000220 : 0xE1000240;
    w_u8(packets_address + 3, 1);
    w_u32(packets_address + 4, draw_mode);
    w_u8(packets_address + 11, 1);
    w_u32(packets_address + 12, draw_mode);
    w_u8(packets_address + 19, 3);
    w_u8(packets_address + 23, 0x62);
    w_u16(packets_address + 28, 320);
    w_u16(packets_address + 24, 0);
    w_u16(packets_address + 26, 0);
    w_u16(packets_address + 30, 224);
    first_word = r_u32(packets_address + 16);
    second_word = r_u32(packets_address + 20);
    third_word = r_u32(packets_address + 24);
    fourth_word = r_u32(packets_address + 28);
    w_u32(packets_address + 32, first_word);
    w_u32(packets_address + 36, second_word);
    w_u32(packets_address + 40, third_word);
    w_u32(packets_address + 44, fourth_word);
    brightness = (flags & 1) ? 255 : 0;
    w_u8(packets_address + 20, brightness);
    w_u8(packets_address + 21, brightness);
    w_u8(packets_address + 22, brightness);
    w_u8(packets_address + 36, brightness);
    w_u8(packets_address + 37, brightness);
    w_u8(packets_address + 38, brightness);
    w_u32(actor_address + 0x30, brightness);
    w_u32(actor_address + 0x34, flags);
    w_u32(actor_address + 0x28, duration);
    w_u32(actor_address + 0x2C, 1);
    return 0;
}

sint32 sub_800E3BE8(uint32 actor_address, uint32 flags, uint32 duration)
{
    uint32 packets_address;
    uint32 draw_mode;
    uint32 first_word;
    uint32 second_word;
    uint32 third_word;
    uint32 fourth_word;
    uint32 brightness;

    /* original occurrences
     * s10a:0x800E3BE8
     * s10ar:0x800E3BE8
     */
    packets_address = allocate_heap2_block(48);
    w_u32(actor_address + 0x24, packets_address);
    if (packets_address == 0)
        return -1;
    draw_mode = (flags & 2) ? 0xE1000220 : 0xE1000240;
    w_u8(packets_address + 3, 1);
    w_u32(packets_address + 4, draw_mode);
    w_u8(packets_address + 11, 1);
    w_u32(packets_address + 12, draw_mode);
    w_u8(packets_address + 19, 3);
    w_u8(packets_address + 23, 0x62);
    w_u16(packets_address + 28, 320);
    w_u16(packets_address + 24, 0);
    w_u16(packets_address + 26, 0);
    w_u16(packets_address + 30, 224);
    first_word = r_u32(packets_address + 16);
    second_word = r_u32(packets_address + 20);
    third_word = r_u32(packets_address + 24);
    fourth_word = r_u32(packets_address + 28);
    w_u32(packets_address + 32, first_word);
    w_u32(packets_address + 36, second_word);
    w_u32(packets_address + 40, third_word);
    w_u32(packets_address + 44, fourth_word);
    brightness = (flags & 1) ? 255 : 0;
    w_u8(packets_address + 20, brightness);
    w_u8(packets_address + 21, brightness);
    w_u8(packets_address + 22, brightness);
    w_u8(packets_address + 36, brightness);
    w_u8(packets_address + 37, brightness);
    w_u8(packets_address + 38, brightness);
    w_u32(actor_address + 0x30, brightness);
    w_u32(actor_address + 0x34, flags);
    w_u32(actor_address + 0x28, duration);
    w_u32(actor_address + 0x2C, 1);
    return 0;
}

sint32 sub_800D23D0(uint32 actor_address, uint32 flags, uint32 duration)
{
    uint32 packets_address;
    uint32 draw_mode;
    uint32 first_word;
    uint32 second_word;
    uint32 third_word;
    uint32 fourth_word;
    uint32 brightness;

    /* original occurrences
     * s17a:0x800D23D0
     * s17ar:0x800D23D0
     */
    packets_address = allocate_heap2_block(48);
    w_u32(actor_address + 0x24, packets_address);
    if (packets_address == 0)
        return -1;
    draw_mode = (flags & 2) ? 0xE1000220 : 0xE1000240;
    w_u8(packets_address + 3, 1);
    w_u32(packets_address + 4, draw_mode);
    w_u8(packets_address + 11, 1);
    w_u32(packets_address + 12, draw_mode);
    w_u8(packets_address + 19, 3);
    w_u8(packets_address + 23, 0x62);
    w_u16(packets_address + 28, 320);
    w_u16(packets_address + 24, 0);
    w_u16(packets_address + 26, 0);
    w_u16(packets_address + 30, 224);
    first_word = r_u32(packets_address + 16);
    second_word = r_u32(packets_address + 20);
    third_word = r_u32(packets_address + 24);
    fourth_word = r_u32(packets_address + 28);
    w_u32(packets_address + 32, first_word);
    w_u32(packets_address + 36, second_word);
    w_u32(packets_address + 40, third_word);
    w_u32(packets_address + 44, fourth_word);
    brightness = (flags & 1) ? 255 : 0;
    w_u8(packets_address + 20, brightness);
    w_u8(packets_address + 21, brightness);
    w_u8(packets_address + 22, brightness);
    w_u8(packets_address + 36, brightness);
    w_u8(packets_address + 37, brightness);
    w_u8(packets_address + 38, brightness);
    w_u32(actor_address + 0x30, brightness);
    w_u32(actor_address + 0x34, flags);
    w_u32(actor_address + 0x28, duration);
    w_u32(actor_address + 0x2C, 1);
    return 0;
}

sint32 sub_800D9E1C(uint32 actor_address, uint32 flags, uint32 duration)
{
    uint32 packets_address;
    uint32 draw_mode;
    uint32 first_word;
    uint32 second_word;
    uint32 third_word;
    uint32 fourth_word;
    uint32 brightness;

    /* original occurrences
     * vr01:0x800D9E1C
     * vr02:0x800D9E1C
     * vr03:0x800D9E1C
     * vr04:0x800D9E1C
     * vr07:0x800D9E1C
     * vr08:0x800D9E1C
     */
    packets_address = allocate_heap2_block(48);
    w_u32(actor_address + 0x24, packets_address);
    if (packets_address == 0)
        return -1;
    draw_mode = (flags & 2) ? 0xE1000220 : 0xE1000240;
    w_u8(packets_address + 3, 1);
    w_u32(packets_address + 4, draw_mode);
    w_u8(packets_address + 11, 1);
    w_u32(packets_address + 12, draw_mode);
    w_u8(packets_address + 19, 3);
    w_u8(packets_address + 23, 0x62);
    w_u16(packets_address + 28, 320);
    w_u16(packets_address + 24, 0);
    w_u16(packets_address + 26, 0);
    w_u16(packets_address + 30, 224);
    first_word = r_u32(packets_address + 16);
    second_word = r_u32(packets_address + 20);
    third_word = r_u32(packets_address + 24);
    fourth_word = r_u32(packets_address + 28);
    w_u32(packets_address + 32, first_word);
    w_u32(packets_address + 36, second_word);
    w_u32(packets_address + 40, third_word);
    w_u32(packets_address + 44, fourth_word);
    brightness = (flags & 1) ? 255 : 0;
    w_u8(packets_address + 20, brightness);
    w_u8(packets_address + 21, brightness);
    w_u8(packets_address + 22, brightness);
    w_u8(packets_address + 36, brightness);
    w_u8(packets_address + 37, brightness);
    w_u8(packets_address + 38, brightness);
    w_u32(actor_address + 0x30, brightness);
    w_u32(actor_address + 0x34, flags);
    w_u32(actor_address + 0x28, duration);
    w_u32(actor_address + 0x2C, 1);
    return 0;
}

uint32 sub_800E3CD8(uint32 actor_address)
{
    uint32 message;
    uint32 flags;
    uint32 frame;
    uint32 packets_address;
    uint32 packet_address;
    uint32 ordering_address;
    uint32 packet_tag;
    uint32 ordering_tag;
    uint32 linked_tag;
    uint32 progress;
    uint32 duration;
    uint32 numerator;
    uint32 brightness;
    uint32 carry;
    uint32 elapsed;
    uint32 updated_progress;
    uint32 remaining_carry;

    /* original occurrences
     * s02c:0x800E3CD8
     * s02e:0x800E3CD8
     */
    if (r_u32(0x800AE0A8) == 0)
    {
        message = sub_800DF218(r_u16(actor_address + 0x20), 2, 0x800C5E88);
        if (message == 0)
            return request_actor_destruction(actor_address);
        if (message == 1)
        {
            flags = r_u32(actor_address + 0x34);
            w_u32(actor_address + 0x2C, 0);
            w_u32(actor_address + 0x34, flags | 1);
        }
    }
    frame = r_u32(0x800AE0A0);
    packets_address = r_u32(actor_address + 0x24);
    packet_address = packets_address + (frame << 4) + 16;
    ordering_address = r_u32(0x800B4358 + (frame << 2));
    packet_tag = r_u32(packet_address);
    ordering_tag = r_u32(ordering_address);
    w_u32(packet_address, (packet_tag & 0xFF000000) | (ordering_tag & 0xFFFFFF));
    ordering_tag = r_u32(ordering_address);
    packets_address = r_u32(actor_address + 0x24);
    linked_tag = (ordering_tag & 0xFF000000) | ((packets_address + (frame << 4) + 16) & 0xFFFFFF);
    w_u32(ordering_address, linked_tag);
    packets_address = r_u32(actor_address + 0x24);
    packet_address = packets_address + (frame << 3);
    packet_tag = r_u32(packet_address);
    w_u32(packet_address, (packet_tag & 0xFF000000) | (linked_tag & 0xFFFFFF));
    ordering_tag = r_u32(ordering_address);
    packets_address = r_u32(actor_address + 0x24);
    w_u32(ordering_address, (ordering_tag & 0xFF000000) | ((packets_address + (frame << 3)) & 0xFFFFFF));
    progress = r_u32(actor_address + 0x2C);
    duration = r_u32(actor_address + 0x28);
    if ((sint32)duration < (sint32)progress)
        w_u32(actor_address + 0x2C, duration);
    progress = r_u32(actor_address + 0x2C);
    duration = r_u32(actor_address + 0x28);
    flags = r_u32(actor_address + 0x34);
    numerator = (progress << 8) - progress;
    if (duration == 0 || (duration == 0xFFFFFFFF && numerator == 0x80000000))
        abort();
    brightness = (uint32)((sint32)numerator / (sint32)duration);
    if (flags & 1)
        brightness = 255 - brightness;
    if (r_u32(0x800AE0A8) == 0)
    {
        if (r_s32(0x800ADB44) < 0)
        {
            carry = r_u32(actor_address + 0x38);
            elapsed = r_u32(0x800AE0A4);
            carry += elapsed;
            w_u32(actor_address + 0x38, carry);
            updated_progress = r_u32(actor_address + 0x2C);
            remaining_carry = r_u32(actor_address + 0x38);
            updated_progress += (uint32)((sint32)carry >> 1);
            w_u32(actor_address + 0x2C, updated_progress);
            w_u32(actor_address + 0x38, remaining_carry & 1);
        }
        else
        {
            w_u32(actor_address + 0x2C, progress + 1);
        }
    }
    frame = r_u32(0x800AE0A0);
    packets_address = r_u32(actor_address + 0x24);
    w_u32(actor_address + 0x30, brightness);
    w_u8(packets_address + (frame << 4) + 20, brightness);
    frame = r_u32(0x800AE0A0);
    packets_address = r_u32(actor_address + 0x24);
    w_u8(packets_address + (frame << 4) + 21, brightness);
    frame = r_u32(0x800AE0A0);
    packets_address = r_u32(actor_address + 0x24);
    w_u8(packets_address + (frame << 4) + 22, brightness);
    flags = r_u32(actor_address + 0x34) & 1;
    if (flags)
    {
        progress = r_u32(actor_address + 0x2C);
        duration = r_u32(actor_address + 0x28);
        if ((sint32)progress >= (sint32)duration)
            return request_actor_destruction(actor_address);
        return 1;
    }
    return 0;
}

uint32 sub_800D28AC(uint32 actor_address)
{
    uint32 message;
    uint32 flags;
    uint32 frame;
    uint32 packets_address;
    uint32 packet_address;
    uint32 ordering_address;
    uint32 packet_tag;
    uint32 ordering_tag;
    uint32 linked_tag;
    uint32 progress;
    uint32 duration;
    uint32 numerator;
    uint32 brightness;
    uint32 carry;
    uint32 elapsed;
    uint32 updated_progress;
    uint32 remaining_carry;

    /* original occurrences
     * s04b:0x800D28AC
     * s04br:0x800D28AC
     */
    if (r_u32(0x800AE0A8) == 0)
    {
        message = sub_800D1F5C(r_u16(actor_address + 0x20), 2, 0x800C5D58);
        if (message == 0)
            return request_actor_destruction(actor_address);
        if (message == 1)
        {
            flags = r_u32(actor_address + 0x34);
            w_u32(actor_address + 0x2C, 0);
            w_u32(actor_address + 0x34, flags | 1);
        }
    }
    frame = r_u32(0x800AE0A0);
    packets_address = r_u32(actor_address + 0x24);
    packet_address = packets_address + (frame << 4) + 16;
    ordering_address = r_u32(0x800B4358 + (frame << 2));
    packet_tag = r_u32(packet_address);
    ordering_tag = r_u32(ordering_address);
    w_u32(packet_address, (packet_tag & 0xFF000000) | (ordering_tag & 0xFFFFFF));
    ordering_tag = r_u32(ordering_address);
    packets_address = r_u32(actor_address + 0x24);
    linked_tag = (ordering_tag & 0xFF000000) | ((packets_address + (frame << 4) + 16) & 0xFFFFFF);
    w_u32(ordering_address, linked_tag);
    packets_address = r_u32(actor_address + 0x24);
    packet_address = packets_address + (frame << 3);
    packet_tag = r_u32(packet_address);
    w_u32(packet_address, (packet_tag & 0xFF000000) | (linked_tag & 0xFFFFFF));
    ordering_tag = r_u32(ordering_address);
    packets_address = r_u32(actor_address + 0x24);
    w_u32(ordering_address, (ordering_tag & 0xFF000000) | ((packets_address + (frame << 3)) & 0xFFFFFF));
    progress = r_u32(actor_address + 0x2C);
    duration = r_u32(actor_address + 0x28);
    if ((sint32)duration < (sint32)progress)
        w_u32(actor_address + 0x2C, duration);
    progress = r_u32(actor_address + 0x2C);
    duration = r_u32(actor_address + 0x28);
    flags = r_u32(actor_address + 0x34);
    numerator = (progress << 8) - progress;
    if (duration == 0 || (duration == 0xFFFFFFFF && numerator == 0x80000000))
        abort();
    brightness = (uint32)((sint32)numerator / (sint32)duration);
    if (flags & 1)
        brightness = 255 - brightness;
    if (r_u32(0x800AE0A8) == 0)
    {
        if (r_s32(0x800ADB44) < 0)
        {
            carry = r_u32(actor_address + 0x38);
            elapsed = r_u32(0x800AE0A4);
            carry += elapsed;
            w_u32(actor_address + 0x38, carry);
            updated_progress = r_u32(actor_address + 0x2C);
            remaining_carry = r_u32(actor_address + 0x38);
            updated_progress += (uint32)((sint32)carry >> 1);
            w_u32(actor_address + 0x2C, updated_progress);
            w_u32(actor_address + 0x38, remaining_carry & 1);
        }
        else
        {
            w_u32(actor_address + 0x2C, progress + 1);
        }
    }
    frame = r_u32(0x800AE0A0);
    packets_address = r_u32(actor_address + 0x24);
    w_u32(actor_address + 0x30, brightness);
    w_u8(packets_address + (frame << 4) + 20, brightness);
    frame = r_u32(0x800AE0A0);
    packets_address = r_u32(actor_address + 0x24);
    w_u8(packets_address + (frame << 4) + 21, brightness);
    frame = r_u32(0x800AE0A0);
    packets_address = r_u32(actor_address + 0x24);
    w_u8(packets_address + (frame << 4) + 22, brightness);
    flags = r_u32(actor_address + 0x34) & 1;
    if (flags)
    {
        progress = r_u32(actor_address + 0x2C);
        duration = r_u32(actor_address + 0x28);
        if ((sint32)progress >= (sint32)duration)
            return request_actor_destruction(actor_address);
        return 1;
    }
    return 0;
}

uint32 sub_800E395C(uint32 actor_address)
{
    uint32 message;
    uint32 flags;
    uint32 frame;
    uint32 packets_address;
    uint32 packet_address;
    uint32 ordering_address;
    uint32 packet_tag;
    uint32 ordering_tag;
    uint32 linked_tag;
    uint32 progress;
    uint32 duration;
    uint32 numerator;
    uint32 brightness;
    uint32 carry;
    uint32 elapsed;
    uint32 updated_progress;
    uint32 remaining_carry;

    /* original occurrences
     * s10a:0x800E395C
     * s10ar:0x800E395C
     */
    if (r_u32(0x800AE0A8) == 0)
    {
        message = sub_800E3224(r_u16(actor_address + 0x20), 2, 0x800C5F74);
        if (message == 0)
            return request_actor_destruction(actor_address);
        if (message == 1)
        {
            flags = r_u32(actor_address + 0x34);
            w_u32(actor_address + 0x2C, 0);
            w_u32(actor_address + 0x34, flags | 1);
        }
    }
    frame = r_u32(0x800AE0A0);
    packets_address = r_u32(actor_address + 0x24);
    packet_address = packets_address + (frame << 4) + 16;
    ordering_address = r_u32(0x800B4358 + (frame << 2));
    packet_tag = r_u32(packet_address);
    ordering_tag = r_u32(ordering_address);
    w_u32(packet_address, (packet_tag & 0xFF000000) | (ordering_tag & 0xFFFFFF));
    ordering_tag = r_u32(ordering_address);
    packets_address = r_u32(actor_address + 0x24);
    linked_tag = (ordering_tag & 0xFF000000) | ((packets_address + (frame << 4) + 16) & 0xFFFFFF);
    w_u32(ordering_address, linked_tag);
    packets_address = r_u32(actor_address + 0x24);
    packet_address = packets_address + (frame << 3);
    packet_tag = r_u32(packet_address);
    w_u32(packet_address, (packet_tag & 0xFF000000) | (linked_tag & 0xFFFFFF));
    ordering_tag = r_u32(ordering_address);
    packets_address = r_u32(actor_address + 0x24);
    w_u32(ordering_address, (ordering_tag & 0xFF000000) | ((packets_address + (frame << 3)) & 0xFFFFFF));
    progress = r_u32(actor_address + 0x2C);
    duration = r_u32(actor_address + 0x28);
    if ((sint32)duration < (sint32)progress)
        w_u32(actor_address + 0x2C, duration);
    progress = r_u32(actor_address + 0x2C);
    duration = r_u32(actor_address + 0x28);
    flags = r_u32(actor_address + 0x34);
    numerator = (progress << 8) - progress;
    if (duration == 0 || (duration == 0xFFFFFFFF && numerator == 0x80000000))
        abort();
    brightness = (uint32)((sint32)numerator / (sint32)duration);
    if (flags & 1)
        brightness = 255 - brightness;
    if (r_u32(0x800AE0A8) == 0)
    {
        if (r_s32(0x800ADB44) < 0)
        {
            carry = r_u32(actor_address + 0x38);
            elapsed = r_u32(0x800AE0A4);
            carry += elapsed;
            w_u32(actor_address + 0x38, carry);
            updated_progress = r_u32(actor_address + 0x2C);
            remaining_carry = r_u32(actor_address + 0x38);
            updated_progress += (uint32)((sint32)carry >> 1);
            w_u32(actor_address + 0x2C, updated_progress);
            w_u32(actor_address + 0x38, remaining_carry & 1);
        }
        else
        {
            w_u32(actor_address + 0x2C, progress + 1);
        }
    }
    frame = r_u32(0x800AE0A0);
    packets_address = r_u32(actor_address + 0x24);
    w_u32(actor_address + 0x30, brightness);
    w_u8(packets_address + (frame << 4) + 20, brightness);
    frame = r_u32(0x800AE0A0);
    packets_address = r_u32(actor_address + 0x24);
    w_u8(packets_address + (frame << 4) + 21, brightness);
    frame = r_u32(0x800AE0A0);
    packets_address = r_u32(actor_address + 0x24);
    w_u8(packets_address + (frame << 4) + 22, brightness);
    flags = r_u32(actor_address + 0x34) & 1;
    if (flags)
    {
        progress = r_u32(actor_address + 0x2C);
        duration = r_u32(actor_address + 0x28);
        if ((sint32)progress >= (sint32)duration)
            return request_actor_destruction(actor_address);
        return 1;
    }
    return 0;
}

uint32 sub_800D2144(uint32 actor_address)
{
    uint32 message;
    uint32 flags;
    uint32 frame;
    uint32 packets_address;
    uint32 packet_address;
    uint32 ordering_address;
    uint32 packet_tag;
    uint32 ordering_tag;
    uint32 linked_tag;
    uint32 progress;
    uint32 duration;
    uint32 numerator;
    uint32 brightness;
    uint32 carry;
    uint32 elapsed;
    uint32 updated_progress;
    uint32 remaining_carry;

    /* original occurrences
     * s17a:0x800D2144
     * s17ar:0x800D2144
     */
    if (r_u32(0x800AE0A8) == 0)
    {
        message = sub_800D122C(r_u16(actor_address + 0x20), 2, 0x800C5CD8);
        if (message == 0)
            return request_actor_destruction(actor_address);
        if (message == 1)
        {
            flags = r_u32(actor_address + 0x34);
            w_u32(actor_address + 0x2C, 0);
            w_u32(actor_address + 0x34, flags | 1);
        }
    }
    frame = r_u32(0x800AE0A0);
    packets_address = r_u32(actor_address + 0x24);
    packet_address = packets_address + (frame << 4) + 16;
    ordering_address = r_u32(0x800B4358 + (frame << 2));
    packet_tag = r_u32(packet_address);
    ordering_tag = r_u32(ordering_address);
    w_u32(packet_address, (packet_tag & 0xFF000000) | (ordering_tag & 0xFFFFFF));
    ordering_tag = r_u32(ordering_address);
    packets_address = r_u32(actor_address + 0x24);
    linked_tag = (ordering_tag & 0xFF000000) | ((packets_address + (frame << 4) + 16) & 0xFFFFFF);
    w_u32(ordering_address, linked_tag);
    packets_address = r_u32(actor_address + 0x24);
    packet_address = packets_address + (frame << 3);
    packet_tag = r_u32(packet_address);
    w_u32(packet_address, (packet_tag & 0xFF000000) | (linked_tag & 0xFFFFFF));
    ordering_tag = r_u32(ordering_address);
    packets_address = r_u32(actor_address + 0x24);
    w_u32(ordering_address, (ordering_tag & 0xFF000000) | ((packets_address + (frame << 3)) & 0xFFFFFF));
    progress = r_u32(actor_address + 0x2C);
    duration = r_u32(actor_address + 0x28);
    if ((sint32)duration < (sint32)progress)
        w_u32(actor_address + 0x2C, duration);
    progress = r_u32(actor_address + 0x2C);
    duration = r_u32(actor_address + 0x28);
    flags = r_u32(actor_address + 0x34);
    numerator = (progress << 8) - progress;
    if (duration == 0 || (duration == 0xFFFFFFFF && numerator == 0x80000000))
        abort();
    brightness = (uint32)((sint32)numerator / (sint32)duration);
    if (flags & 1)
        brightness = 255 - brightness;
    if (r_u32(0x800AE0A8) == 0)
    {
        if (r_s32(0x800ADB44) < 0)
        {
            carry = r_u32(actor_address + 0x38);
            elapsed = r_u32(0x800AE0A4);
            carry += elapsed;
            w_u32(actor_address + 0x38, carry);
            updated_progress = r_u32(actor_address + 0x2C);
            remaining_carry = r_u32(actor_address + 0x38);
            updated_progress += (uint32)((sint32)carry >> 1);
            w_u32(actor_address + 0x2C, updated_progress);
            w_u32(actor_address + 0x38, remaining_carry & 1);
        }
        else
        {
            w_u32(actor_address + 0x2C, progress + 1);
        }
    }
    frame = r_u32(0x800AE0A0);
    packets_address = r_u32(actor_address + 0x24);
    w_u32(actor_address + 0x30, brightness);
    w_u8(packets_address + (frame << 4) + 20, brightness);
    frame = r_u32(0x800AE0A0);
    packets_address = r_u32(actor_address + 0x24);
    w_u8(packets_address + (frame << 4) + 21, brightness);
    frame = r_u32(0x800AE0A0);
    packets_address = r_u32(actor_address + 0x24);
    w_u8(packets_address + (frame << 4) + 22, brightness);
    flags = r_u32(actor_address + 0x34) & 1;
    if (flags)
    {
        progress = r_u32(actor_address + 0x2C);
        duration = r_u32(actor_address + 0x28);
        if ((sint32)progress >= (sint32)duration)
            return request_actor_destruction(actor_address);
        return 1;
    }
    return 0;
}

uint32 sub_800E4090(uint32 flags, uint32 duration)
{
    uint32 actor_address;

    /* original occurrences
     * s02c:0x800E4090
     * s02e:0x800E4090
     */
    actor_address = actor_new(3, 60);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E3CD8, 0x800E3F34, 0x800E7698);
    if (sub_800E3F64(actor_address, flags, duration) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, 0x62FE);
    return actor_address;
}

uint32 sub_800E4130(uint32 message_id)
{
    uint32 actor_address;
    uint32 flags;
    uint32 duration;

    /* original occurrences
     * s02c:0x800E4130
     * s02e:0x800E4130
     */
    actor_address = actor_new(3, 60);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E3CD8, 0x800E3F34, 0x800E7698);
    flags = sub_800DF0D8(109);
    duration = sub_800DF0D8(115);
    if (sub_800E3F64(actor_address, flags, duration) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, message_id);
    return actor_address;
}

uint32 sub_800D2C64(uint32 flags, uint32 duration)
{
    uint32 actor_address;

    /* original occurrences
     * s04b:0x800D2C64
     * s04br:0x800D2C64
     */
    actor_address = actor_new(3, 60);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800D28AC, 0x800D2B08, 0x800E266C);
    if (sub_800D2B38(actor_address, flags, duration) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, 0x62FE);
    return actor_address;
}

uint32 sub_800D2D04(uint32 message_id)
{
    uint32 actor_address;
    uint32 flags;
    uint32 duration;

    /* original occurrences
     * s04b:0x800D2D04
     * s04br:0x800D2D04
     */
    actor_address = actor_new(3, 60);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800D28AC, 0x800D2B08, 0x800E266C);
    flags = sub_800D1E1C(109);
    duration = sub_800D1E1C(115);
    if (sub_800D2B38(actor_address, flags, duration) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, message_id);
    return actor_address;
}

uint32 sub_800E3D14(uint32 flags, uint32 duration)
{
    uint32 actor_address;

    /* original occurrences
     * s10a:0x800E3D14
     * s10ar:0x800E3D14
     */
    actor_address = actor_new(3, 60);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E395C, 0x800E3BB8, 0x800E75A4);
    if (sub_800E3BE8(actor_address, flags, duration) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, 0x62FE);
    return actor_address;
}

uint32 sub_800E3DB4(uint32 message_id)
{
    uint32 actor_address;
    uint32 flags;
    uint32 duration;

    /* original occurrences
     * s10a:0x800E3DB4
     * s10ar:0x800E3DB4
     */
    actor_address = actor_new(3, 60);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E395C, 0x800E3BB8, 0x800E75A4);
    flags = sub_800E30E4(109);
    duration = sub_800E30E4(115);
    if (sub_800E3BE8(actor_address, flags, duration) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, message_id);
    return actor_address;
}

uint32 sub_800D24FC(uint32 flags, uint32 duration)
{
    uint32 actor_address;

    /* original occurrences
     * s17a:0x800D24FC
     * s17ar:0x800D24FC
     */
    actor_address = actor_new(3, 60);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800D2144, 0x800D23A0, 0x800E8D8C);
    if (sub_800D23D0(actor_address, flags, duration) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, 0x62FE);
    return actor_address;
}

uint32 sub_800D259C(uint32 message_id)
{
    uint32 actor_address;
    uint32 flags;
    uint32 duration;

    /* original occurrences
     * s17a:0x800D259C
     * s17ar:0x800D259C
     */
    actor_address = actor_new(3, 60);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800D2144, 0x800D23A0, 0x800E8D8C);
    flags = sub_800D10EC(109);
    duration = sub_800D10EC(115);
    if (sub_800D23D0(actor_address, flags, duration) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, message_id);
    return actor_address;
}

uint32 sub_800D9F48(uint32 flags, uint32 duration)
{
    uint32 actor_address;

    /* original occurrences
     * vr01:0x800D9F48
     * vr02:0x800D9F48
     * vr03:0x800D9F48
     * vr04:0x800D9F48
     * vr07:0x800D9F48
     * vr08:0x800D9F48
     */
    actor_address = actor_new(3, 60);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800D9B90, 0x800D9DEC, 0x800E3880);
    if (sub_800D9E1C(actor_address, flags, duration) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, 0x62FE);
    return actor_address;
}

uint32 sub_800D9FE8(uint32 message_id)
{
    uint32 actor_address;
    uint32 flags;
    uint32 duration;

    /* original occurrences
     * vr01:0x800D9FE8
     * vr02:0x800D9FE8
     * vr03:0x800D9FE8
     * vr04:0x800D9FE8
     * vr07:0x800D9FE8
     * vr08:0x800D9FE8
     */
    actor_address = actor_new(3, 60);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800D9B90, 0x800D9DEC, 0x800E3880);
    flags = sub_800D8DD8(109);
    duration = sub_800D8DD8(115);
    if (sub_800D9E1C(actor_address, flags, duration) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, message_id);
    return actor_address;
}

sint32 sub_800E45AC(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 packets_address;
    uint32 source_address;
    uint32 destination_address;
    uint32 first_word, second_word, third_word, fourth_word;
    uint32 color;

    /* original occurrences
     * s02c:0x800E45AC
     * s02e:0x800E45AC
     */
    packets_address = allocate_heap2_block(224);
    w_u32(actor_address + 0x30, packets_address);
    if (packets_address == 0)
        report_assertion(0x800E76A4, 195);

    w_u8(packets_address + 3, 1);
    w_u32(packets_address + 4, 0xE1000240);
    first_word = r_u32(packets_address);
    second_word = r_u32(packets_address + 4);
    w_u32(packets_address + 8, first_word);
    w_u32(packets_address + 12, second_word);
    w_u8(packets_address + 0x17, 0x3A);
    color = r_u32(packets_address + 0x14);
    w_u8(packets_address + 0x13, 8);
    w_u16(packets_address + 0x20, 320);
    w_u16(packets_address + 0x30, 320);
    w_u16(packets_address + 0x18, 0);
    w_u16(packets_address + 0x1A, 0);
    w_u16(packets_address + 0x22, 0);
    w_u16(packets_address + 0x28, 0);
    w_u16(packets_address + 0x2A, 24);
    w_u16(packets_address + 0x32, 24);
    color &= 0xFF000000;
    w_u32(packets_address + 0x14, color);
    w_u32(packets_address + 0x1C, color);
    w_u32(packets_address + 0x24, color);
    w_u32(packets_address + 0x2C, color);

    source_address = packets_address + 0x10;
    destination_address = packets_address + 0x34;
    do
    {
        first_word = r_u32(source_address);
        second_word = r_u32(source_address + 4);
        third_word = r_u32(source_address + 8);
        fourth_word = r_u32(source_address + 12);
        w_u32(destination_address, first_word);
        w_u32(destination_address + 4, second_word);
        w_u32(destination_address + 8, third_word);
        w_u32(destination_address + 12, fourth_word);
        source_address += 16;
        destination_address += 16;
    } while (source_address != packets_address + 0x30);
    w_u32(destination_address, r_u32(source_address));
    w_u16(packets_address + 0x3E, 224);
    w_u16(packets_address + 0x46, 224);
    w_u16(packets_address + 0x4E, 184);
    w_u16(packets_address + 0x56, 184);

    source_address = packets_address + 0x10;
    destination_address = packets_address + 0x58;
    do
    {
        first_word = r_u32(source_address);
        second_word = r_u32(source_address + 4);
        third_word = r_u32(source_address + 8);
        fourth_word = r_u32(source_address + 12);
        w_u32(destination_address, first_word);
        w_u32(destination_address + 4, second_word);
        w_u32(destination_address + 8, third_word);
        w_u32(destination_address + 12, fourth_word);
        source_address += 16;
        destination_address += 16;
    } while (source_address != packets_address + 0x30);
    w_u32(destination_address, r_u32(source_address));

    source_address = packets_address + 0x34;
    destination_address = packets_address + 0x7C;
    do
    {
        first_word = r_u32(source_address);
        second_word = r_u32(source_address + 4);
        third_word = r_u32(source_address + 8);
        fourth_word = r_u32(source_address + 12);
        w_u32(destination_address, first_word);
        w_u32(destination_address + 4, second_word);
        w_u32(destination_address + 8, third_word);
        w_u32(destination_address + 12, fourth_word);
        source_address += 16;
        destination_address += 16;
    } while (source_address != packets_address + 0x54);
    w_u32(destination_address, r_u32(source_address));

    w_u8(packets_address + 0xA3, 3);
    w_u8(packets_address + 0xA7, 0x60);
    w_u16(packets_address + 0xA8, 0);
    w_u16(packets_address + 0xAA, 0);
    w_u16(packets_address + 0xAC, 320);
    w_u16(packets_address + 0xAE, 24);
    w_u8(packets_address + 0xA4, 0);
    w_u8(packets_address + 0xA5, 0);
    w_u8(packets_address + 0xA6, 0);
    first_word = r_u32(packets_address + 0xA0);
    second_word = r_u32(packets_address + 0xA4);
    third_word = r_u32(packets_address + 0xA8);
    fourth_word = r_u32(packets_address + 0xAC);
    w_u32(packets_address + 0xB0, first_word);
    w_u32(packets_address + 0xB4, second_word);
    w_u32(packets_address + 0xB8, third_word);
    w_u32(packets_address + 0xBC, fourth_word);
    w_u16(packets_address + 0xBA, 184);
    w_u16(packets_address + 0xBE, 40);
    first_word = r_u32(packets_address + 0xA0);
    second_word = r_u32(packets_address + 0xA4);
    third_word = r_u32(packets_address + 0xA8);
    fourth_word = r_u32(packets_address + 0xAC);
    w_u32(packets_address + 0xC0, first_word);
    w_u32(packets_address + 0xC4, second_word);
    w_u32(packets_address + 0xC8, third_word);
    w_u32(packets_address + 0xCC, fourth_word);
    first_word = r_u32(packets_address + 0xB0);
    second_word = r_u32(packets_address + 0xB4);
    third_word = r_u32(packets_address + 0xB8);
    fourth_word = r_u32(packets_address + 0xBC);
    w_u32(packets_address + 0xD0, first_word);
    w_u32(packets_address + 0xD4, second_word);
    w_u32(packets_address + 0xD8, third_word);
    w_u32(packets_address + 0xDC, fourth_word);

    w_u32(actor_address + 0x34, 60);
    w_u32(actor_address + 0x44, 60);
    w_u32(actor_address + 0x38, 0);
    w_u32(actor_address + 0x3C, 0);
    w_u32(actor_address + 0x40, 384);
    w_u32(actor_address + 0x48, 0);
    w_u32(actor_address + 0x4C, 0xFFFFFF80);
    w_u32(actor_address + 0x50, 384);
    if (context != 0)
    {
        first_word = r_u32(actor_address + 0x34);
        second_word = r_u32(actor_address + 0x44);
        w_u32(actor_address + 0x38, first_word);
        w_u32(actor_address + 0x48, second_word);
    }
    w_u32(actor_address + 0x28, argument);
    return 0;
}

sint32 sub_800D3D08(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 packets_address;
    uint32 source_address;
    uint32 destination_address;
    uint32 first_word, second_word, third_word, fourth_word;
    uint32 color;

    /* original occurrences
     * s04b:0x800D3D08
     * s04br:0x800D3D08
     */
    packets_address = allocate_heap2_block(224);
    w_u32(actor_address + 0x30, packets_address);
    if (packets_address == 0)
        report_assertion(0x800E26A0, 195);

    w_u8(packets_address + 3, 1);
    w_u32(packets_address + 4, 0xE1000240);
    first_word = r_u32(packets_address);
    second_word = r_u32(packets_address + 4);
    w_u32(packets_address + 8, first_word);
    w_u32(packets_address + 12, second_word);
    w_u8(packets_address + 0x17, 0x3A);
    color = r_u32(packets_address + 0x14);
    w_u8(packets_address + 0x13, 8);
    w_u16(packets_address + 0x20, 320);
    w_u16(packets_address + 0x30, 320);
    w_u16(packets_address + 0x18, 0);
    w_u16(packets_address + 0x1A, 0);
    w_u16(packets_address + 0x22, 0);
    w_u16(packets_address + 0x28, 0);
    w_u16(packets_address + 0x2A, 24);
    w_u16(packets_address + 0x32, 24);
    color &= 0xFF000000;
    w_u32(packets_address + 0x14, color);
    w_u32(packets_address + 0x1C, color);
    w_u32(packets_address + 0x24, color);
    w_u32(packets_address + 0x2C, color);

    source_address = packets_address + 0x10;
    destination_address = packets_address + 0x34;
    do
    {
        first_word = r_u32(source_address);
        second_word = r_u32(source_address + 4);
        third_word = r_u32(source_address + 8);
        fourth_word = r_u32(source_address + 12);
        w_u32(destination_address, first_word);
        w_u32(destination_address + 4, second_word);
        w_u32(destination_address + 8, third_word);
        w_u32(destination_address + 12, fourth_word);
        source_address += 16;
        destination_address += 16;
    } while (source_address != packets_address + 0x30);
    w_u32(destination_address, r_u32(source_address));
    w_u16(packets_address + 0x3E, 224);
    w_u16(packets_address + 0x46, 224);
    w_u16(packets_address + 0x4E, 184);
    w_u16(packets_address + 0x56, 184);

    source_address = packets_address + 0x10;
    destination_address = packets_address + 0x58;
    do
    {
        first_word = r_u32(source_address);
        second_word = r_u32(source_address + 4);
        third_word = r_u32(source_address + 8);
        fourth_word = r_u32(source_address + 12);
        w_u32(destination_address, first_word);
        w_u32(destination_address + 4, second_word);
        w_u32(destination_address + 8, third_word);
        w_u32(destination_address + 12, fourth_word);
        source_address += 16;
        destination_address += 16;
    } while (source_address != packets_address + 0x30);
    w_u32(destination_address, r_u32(source_address));

    source_address = packets_address + 0x34;
    destination_address = packets_address + 0x7C;
    do
    {
        first_word = r_u32(source_address);
        second_word = r_u32(source_address + 4);
        third_word = r_u32(source_address + 8);
        fourth_word = r_u32(source_address + 12);
        w_u32(destination_address, first_word);
        w_u32(destination_address + 4, second_word);
        w_u32(destination_address + 8, third_word);
        w_u32(destination_address + 12, fourth_word);
        source_address += 16;
        destination_address += 16;
    } while (source_address != packets_address + 0x54);
    w_u32(destination_address, r_u32(source_address));

    w_u8(packets_address + 0xA3, 3);
    w_u8(packets_address + 0xA7, 0x60);
    w_u16(packets_address + 0xA8, 0);
    w_u16(packets_address + 0xAA, 0);
    w_u16(packets_address + 0xAC, 320);
    w_u16(packets_address + 0xAE, 24);
    w_u8(packets_address + 0xA4, 0);
    w_u8(packets_address + 0xA5, 0);
    w_u8(packets_address + 0xA6, 0);
    first_word = r_u32(packets_address + 0xA0);
    second_word = r_u32(packets_address + 0xA4);
    third_word = r_u32(packets_address + 0xA8);
    fourth_word = r_u32(packets_address + 0xAC);
    w_u32(packets_address + 0xB0, first_word);
    w_u32(packets_address + 0xB4, second_word);
    w_u32(packets_address + 0xB8, third_word);
    w_u32(packets_address + 0xBC, fourth_word);
    w_u16(packets_address + 0xBA, 184);
    w_u16(packets_address + 0xBE, 40);
    first_word = r_u32(packets_address + 0xA0);
    second_word = r_u32(packets_address + 0xA4);
    third_word = r_u32(packets_address + 0xA8);
    fourth_word = r_u32(packets_address + 0xAC);
    w_u32(packets_address + 0xC0, first_word);
    w_u32(packets_address + 0xC4, second_word);
    w_u32(packets_address + 0xC8, third_word);
    w_u32(packets_address + 0xCC, fourth_word);
    first_word = r_u32(packets_address + 0xB0);
    second_word = r_u32(packets_address + 0xB4);
    third_word = r_u32(packets_address + 0xB8);
    fourth_word = r_u32(packets_address + 0xBC);
    w_u32(packets_address + 0xD0, first_word);
    w_u32(packets_address + 0xD4, second_word);
    w_u32(packets_address + 0xD8, third_word);
    w_u32(packets_address + 0xDC, fourth_word);

    w_u32(actor_address + 0x34, 60);
    w_u32(actor_address + 0x44, 60);
    w_u32(actor_address + 0x38, 0);
    w_u32(actor_address + 0x3C, 0);
    w_u32(actor_address + 0x40, 384);
    w_u32(actor_address + 0x48, 0);
    w_u32(actor_address + 0x4C, 0xFFFFFF80);
    w_u32(actor_address + 0x50, 384);
    if (context != 0)
    {
        first_word = r_u32(actor_address + 0x34);
        second_word = r_u32(actor_address + 0x44);
        w_u32(actor_address + 0x38, first_word);
        w_u32(actor_address + 0x48, second_word);
    }
    w_u32(actor_address + 0x28, argument);
    return 0;
}

sint32 sub_800E4DB8(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 packets_address;
    uint32 source_address;
    uint32 destination_address;
    uint32 first_word, second_word, third_word, fourth_word;
    uint32 color;

    /* original occurrences
     * s10a:0x800E4DB8
     * s10ar:0x800E4DB8
     */
    packets_address = allocate_heap2_block(224);
    w_u32(actor_address + 0x30, packets_address);
    if (packets_address == 0)
        report_assertion(0x800E75D8, 195);

    w_u8(packets_address + 3, 1);
    w_u32(packets_address + 4, 0xE1000240);
    first_word = r_u32(packets_address);
    second_word = r_u32(packets_address + 4);
    w_u32(packets_address + 8, first_word);
    w_u32(packets_address + 12, second_word);
    w_u8(packets_address + 0x17, 0x3A);
    color = r_u32(packets_address + 0x14);
    w_u8(packets_address + 0x13, 8);
    w_u16(packets_address + 0x20, 320);
    w_u16(packets_address + 0x30, 320);
    w_u16(packets_address + 0x18, 0);
    w_u16(packets_address + 0x1A, 0);
    w_u16(packets_address + 0x22, 0);
    w_u16(packets_address + 0x28, 0);
    w_u16(packets_address + 0x2A, 24);
    w_u16(packets_address + 0x32, 24);
    color &= 0xFF000000;
    w_u32(packets_address + 0x14, color);
    w_u32(packets_address + 0x1C, color);
    w_u32(packets_address + 0x24, color);
    w_u32(packets_address + 0x2C, color);

    source_address = packets_address + 0x10;
    destination_address = packets_address + 0x34;
    do
    {
        first_word = r_u32(source_address);
        second_word = r_u32(source_address + 4);
        third_word = r_u32(source_address + 8);
        fourth_word = r_u32(source_address + 12);
        w_u32(destination_address, first_word);
        w_u32(destination_address + 4, second_word);
        w_u32(destination_address + 8, third_word);
        w_u32(destination_address + 12, fourth_word);
        source_address += 16;
        destination_address += 16;
    } while (source_address != packets_address + 0x30);
    w_u32(destination_address, r_u32(source_address));
    w_u16(packets_address + 0x3E, 224);
    w_u16(packets_address + 0x46, 224);
    w_u16(packets_address + 0x4E, 184);
    w_u16(packets_address + 0x56, 184);

    source_address = packets_address + 0x10;
    destination_address = packets_address + 0x58;
    do
    {
        first_word = r_u32(source_address);
        second_word = r_u32(source_address + 4);
        third_word = r_u32(source_address + 8);
        fourth_word = r_u32(source_address + 12);
        w_u32(destination_address, first_word);
        w_u32(destination_address + 4, second_word);
        w_u32(destination_address + 8, third_word);
        w_u32(destination_address + 12, fourth_word);
        source_address += 16;
        destination_address += 16;
    } while (source_address != packets_address + 0x30);
    w_u32(destination_address, r_u32(source_address));

    source_address = packets_address + 0x34;
    destination_address = packets_address + 0x7C;
    do
    {
        first_word = r_u32(source_address);
        second_word = r_u32(source_address + 4);
        third_word = r_u32(source_address + 8);
        fourth_word = r_u32(source_address + 12);
        w_u32(destination_address, first_word);
        w_u32(destination_address + 4, second_word);
        w_u32(destination_address + 8, third_word);
        w_u32(destination_address + 12, fourth_word);
        source_address += 16;
        destination_address += 16;
    } while (source_address != packets_address + 0x54);
    w_u32(destination_address, r_u32(source_address));

    w_u8(packets_address + 0xA3, 3);
    w_u8(packets_address + 0xA7, 0x60);
    w_u16(packets_address + 0xA8, 0);
    w_u16(packets_address + 0xAA, 0);
    w_u16(packets_address + 0xAC, 320);
    w_u16(packets_address + 0xAE, 24);
    w_u8(packets_address + 0xA4, 0);
    w_u8(packets_address + 0xA5, 0);
    w_u8(packets_address + 0xA6, 0);
    first_word = r_u32(packets_address + 0xA0);
    second_word = r_u32(packets_address + 0xA4);
    third_word = r_u32(packets_address + 0xA8);
    fourth_word = r_u32(packets_address + 0xAC);
    w_u32(packets_address + 0xB0, first_word);
    w_u32(packets_address + 0xB4, second_word);
    w_u32(packets_address + 0xB8, third_word);
    w_u32(packets_address + 0xBC, fourth_word);
    w_u16(packets_address + 0xBA, 184);
    w_u16(packets_address + 0xBE, 40);
    first_word = r_u32(packets_address + 0xA0);
    second_word = r_u32(packets_address + 0xA4);
    third_word = r_u32(packets_address + 0xA8);
    fourth_word = r_u32(packets_address + 0xAC);
    w_u32(packets_address + 0xC0, first_word);
    w_u32(packets_address + 0xC4, second_word);
    w_u32(packets_address + 0xC8, third_word);
    w_u32(packets_address + 0xCC, fourth_word);
    first_word = r_u32(packets_address + 0xB0);
    second_word = r_u32(packets_address + 0xB4);
    third_word = r_u32(packets_address + 0xB8);
    fourth_word = r_u32(packets_address + 0xBC);
    w_u32(packets_address + 0xD0, first_word);
    w_u32(packets_address + 0xD4, second_word);
    w_u32(packets_address + 0xD8, third_word);
    w_u32(packets_address + 0xDC, fourth_word);

    w_u32(actor_address + 0x34, 60);
    w_u32(actor_address + 0x44, 60);
    w_u32(actor_address + 0x38, 0);
    w_u32(actor_address + 0x3C, 0);
    w_u32(actor_address + 0x40, 384);
    w_u32(actor_address + 0x48, 0);
    w_u32(actor_address + 0x4C, 0xFFFFFF80);
    w_u32(actor_address + 0x50, 384);
    if (context != 0)
    {
        first_word = r_u32(actor_address + 0x34);
        second_word = r_u32(actor_address + 0x44);
        w_u32(actor_address + 0x38, first_word);
        w_u32(actor_address + 0x48, second_word);
    }
    w_u32(actor_address + 0x28, argument);
    return 0;
}

sint32 sub_800D2A18(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 packets_address;
    uint32 source_address;
    uint32 destination_address;
    uint32 first_word, second_word, third_word, fourth_word;
    uint32 color;

    /* original occurrences
     * s17a:0x800D2A18
     * s17ar:0x800D2A18
     */
    packets_address = allocate_heap2_block(224);
    w_u32(actor_address + 0x30, packets_address);
    if (packets_address == 0)
        report_assertion(0x800E8D98, 195);

    w_u8(packets_address + 3, 1);
    w_u32(packets_address + 4, 0xE1000240);
    first_word = r_u32(packets_address);
    second_word = r_u32(packets_address + 4);
    w_u32(packets_address + 8, first_word);
    w_u32(packets_address + 12, second_word);
    w_u8(packets_address + 0x17, 0x3A);
    color = r_u32(packets_address + 0x14);
    w_u8(packets_address + 0x13, 8);
    w_u16(packets_address + 0x20, 320);
    w_u16(packets_address + 0x30, 320);
    w_u16(packets_address + 0x18, 0);
    w_u16(packets_address + 0x1A, 0);
    w_u16(packets_address + 0x22, 0);
    w_u16(packets_address + 0x28, 0);
    w_u16(packets_address + 0x2A, 24);
    w_u16(packets_address + 0x32, 24);
    color &= 0xFF000000;
    w_u32(packets_address + 0x14, color);
    w_u32(packets_address + 0x1C, color);
    w_u32(packets_address + 0x24, color);
    w_u32(packets_address + 0x2C, color);

    source_address = packets_address + 0x10;
    destination_address = packets_address + 0x34;
    do
    {
        first_word = r_u32(source_address);
        second_word = r_u32(source_address + 4);
        third_word = r_u32(source_address + 8);
        fourth_word = r_u32(source_address + 12);
        w_u32(destination_address, first_word);
        w_u32(destination_address + 4, second_word);
        w_u32(destination_address + 8, third_word);
        w_u32(destination_address + 12, fourth_word);
        source_address += 16;
        destination_address += 16;
    } while (source_address != packets_address + 0x30);
    w_u32(destination_address, r_u32(source_address));
    w_u16(packets_address + 0x3E, 224);
    w_u16(packets_address + 0x46, 224);
    w_u16(packets_address + 0x4E, 184);
    w_u16(packets_address + 0x56, 184);

    source_address = packets_address + 0x10;
    destination_address = packets_address + 0x58;
    do
    {
        first_word = r_u32(source_address);
        second_word = r_u32(source_address + 4);
        third_word = r_u32(source_address + 8);
        fourth_word = r_u32(source_address + 12);
        w_u32(destination_address, first_word);
        w_u32(destination_address + 4, second_word);
        w_u32(destination_address + 8, third_word);
        w_u32(destination_address + 12, fourth_word);
        source_address += 16;
        destination_address += 16;
    } while (source_address != packets_address + 0x30);
    w_u32(destination_address, r_u32(source_address));

    source_address = packets_address + 0x34;
    destination_address = packets_address + 0x7C;
    do
    {
        first_word = r_u32(source_address);
        second_word = r_u32(source_address + 4);
        third_word = r_u32(source_address + 8);
        fourth_word = r_u32(source_address + 12);
        w_u32(destination_address, first_word);
        w_u32(destination_address + 4, second_word);
        w_u32(destination_address + 8, third_word);
        w_u32(destination_address + 12, fourth_word);
        source_address += 16;
        destination_address += 16;
    } while (source_address != packets_address + 0x54);
    w_u32(destination_address, r_u32(source_address));

    w_u8(packets_address + 0xA3, 3);
    w_u8(packets_address + 0xA7, 0x60);
    w_u16(packets_address + 0xA8, 0);
    w_u16(packets_address + 0xAA, 0);
    w_u16(packets_address + 0xAC, 320);
    w_u16(packets_address + 0xAE, 24);
    w_u8(packets_address + 0xA4, 0);
    w_u8(packets_address + 0xA5, 0);
    w_u8(packets_address + 0xA6, 0);
    first_word = r_u32(packets_address + 0xA0);
    second_word = r_u32(packets_address + 0xA4);
    third_word = r_u32(packets_address + 0xA8);
    fourth_word = r_u32(packets_address + 0xAC);
    w_u32(packets_address + 0xB0, first_word);
    w_u32(packets_address + 0xB4, second_word);
    w_u32(packets_address + 0xB8, third_word);
    w_u32(packets_address + 0xBC, fourth_word);
    w_u16(packets_address + 0xBA, 184);
    w_u16(packets_address + 0xBE, 40);
    first_word = r_u32(packets_address + 0xA0);
    second_word = r_u32(packets_address + 0xA4);
    third_word = r_u32(packets_address + 0xA8);
    fourth_word = r_u32(packets_address + 0xAC);
    w_u32(packets_address + 0xC0, first_word);
    w_u32(packets_address + 0xC4, second_word);
    w_u32(packets_address + 0xC8, third_word);
    w_u32(packets_address + 0xCC, fourth_word);
    first_word = r_u32(packets_address + 0xB0);
    second_word = r_u32(packets_address + 0xB4);
    third_word = r_u32(packets_address + 0xB8);
    fourth_word = r_u32(packets_address + 0xBC);
    w_u32(packets_address + 0xD0, first_word);
    w_u32(packets_address + 0xD4, second_word);
    w_u32(packets_address + 0xD8, third_word);
    w_u32(packets_address + 0xDC, fourth_word);

    w_u32(actor_address + 0x34, 60);
    w_u32(actor_address + 0x44, 60);
    w_u32(actor_address + 0x38, 0);
    w_u32(actor_address + 0x3C, 0);
    w_u32(actor_address + 0x40, 384);
    w_u32(actor_address + 0x48, 0);
    w_u32(actor_address + 0x4C, 0xFFFFFF80);
    w_u32(actor_address + 0x50, 384);
    if (context != 0)
    {
        first_word = r_u32(actor_address + 0x34);
        second_word = r_u32(actor_address + 0x44);
        w_u32(actor_address + 0x38, first_word);
        w_u32(actor_address + 0x48, second_word);
    }
    w_u32(actor_address + 0x28, argument);
    return 0;
}

uint32 sub_800E4878(uint32 time_value, uint32 enable_value)
{
    uint32 actor_address;

    /* original occurrences
     * s02c:0x800E4878
     * s02e:0x800E4878
     */
    actor_address = actor_new(3, 84);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E41DC, 0x800E457C, 0x800E76A4);
    if (sub_800E45AC(actor_address, time_value, enable_value) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, 0x7A05);
    return actor_address;
}

uint32 sub_800E4924(uint32 message_id)
{
    uint32 actor_address;
    uint32 time_value;
    uint32 enable_value;

    /* original occurrences
     * s02c:0x800E4924
     * s02e:0x800E4924
     */
    actor_address = actor_new(3, 84);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E41DC, 0x800E457C, 0x800E76A4);
    time_value = sub_800DF0D8(116);
    enable_value = sub_800DF0D8(101);
    if (sub_800E45AC(actor_address, time_value, enable_value) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, message_id);
    return actor_address;
}

uint32 sub_800D3FD4(uint32 time_value, uint32 enable_value)
{
    uint32 actor_address;

    /* original occurrences
     * s04b:0x800D3FD4
     * s04br:0x800D3FD4
     */
    actor_address = actor_new(3, 84);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800D3938, 0x800D3CD8, 0x800E26A0);
    if (sub_800D3D08(actor_address, time_value, enable_value) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, 0x7A05);
    return actor_address;
}

uint32 sub_800D4080(uint32 message_id)
{
    uint32 actor_address;
    uint32 time_value;
    uint32 enable_value;

    /* original occurrences
     * s04b:0x800D4080
     * s04br:0x800D4080
     */
    actor_address = actor_new(3, 84);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800D3938, 0x800D3CD8, 0x800E26A0);
    time_value = sub_800D1E1C(116);
    enable_value = sub_800D1E1C(101);
    if (sub_800D3D08(actor_address, time_value, enable_value) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, message_id);
    return actor_address;
}

uint32 sub_800E5084(uint32 time_value, uint32 enable_value)
{
    uint32 actor_address;

    /* original occurrences
     * s10a:0x800E5084
     * s10ar:0x800E5084
     */
    actor_address = actor_new(3, 84);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E49E8, 0x800E4D88, 0x800E75D8);
    if (sub_800E4DB8(actor_address, time_value, enable_value) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, 0x7A05);
    return actor_address;
}

uint32 sub_800E5130(uint32 message_id)
{
    uint32 actor_address;
    uint32 time_value;
    uint32 enable_value;

    /* original occurrences
     * s10a:0x800E5130
     * s10ar:0x800E5130
     */
    actor_address = actor_new(3, 84);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E49E8, 0x800E4D88, 0x800E75D8);
    time_value = sub_800E30E4(116);
    enable_value = sub_800E30E4(101);
    if (sub_800E4DB8(actor_address, time_value, enable_value) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, message_id);
    return actor_address;
}

uint32 sub_800D2CE4(uint32 time_value, uint32 enable_value)
{
    uint32 actor_address;

    /* original occurrences
     * s17a:0x800D2CE4
     * s17ar:0x800D2CE4
     */
    actor_address = actor_new(3, 84);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800D2648, 0x800D29E8, 0x800E8D98);
    if (sub_800D2A18(actor_address, time_value, enable_value) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, 0x7A05);
    return actor_address;
}

uint32 sub_800D2D90(uint32 message_id)
{
    uint32 actor_address;
    uint32 time_value;
    uint32 enable_value;

    /* original occurrences
     * s17a:0x800D2D90
     * s17ar:0x800D2D90
     */
    actor_address = actor_new(3, 84);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800D2648, 0x800D29E8, 0x800E8D98);
    time_value = sub_800D10EC(116);
    enable_value = sub_800D10EC(101);
    if (sub_800D2A18(actor_address, time_value, enable_value) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(actor_address + 0x20, message_id);
    return actor_address;
}

uint32 sub_800E2AC0(uint32 record_address, uint32 incoming_result)
{
    uint32 block_address;

    /* original occurrences
     * d00a:0x800E2AC0
     * d00aa:0x800E246C
     * d01a:0x800D1500
     * d03a:0x800C9898
     * d11c:0x800C8CDC
     * d16e:0x800D2B20
     * d18a:0x800DAF24
     * ending:0x800CC6A4
     * opening:0x800CE77C
     * s00a:0x800E1AF8
     * s00aa:0x800E1684
     * s01a:0x800E51D8
     * s02a:0x800E3694
     * s02b:0x800E3730
     * s02c:0x800E457C
     * s02e:0x800E457C
     * s03a:0x800D6AD0
     * s03b:0x800D4F64
     * s03c:0x800D9228
     * s03d:0x800DCDC8
     * s03e:0x800CE270
     * s04b:0x800D3CD8
     * s04br:0x800D3CD8
     * s04c:0x800D00A0
     * s05a:0x800D35E4
     * s06a:0x800E33B0
     * s07a:0x800E50FC
     * s07b:0x800E6248
     * s07c:0x800D6764
     * s08a:0x800D9420
     * s08b:0x800E2B9C
     * s08br:0x800E2B94
     * s08c:0x800D24C0
     * s08cr:0x800D1E4C
     * s09a:0x800E26CC
     * s10a:0x800E4D88
     * s10ar:0x800E4D88
     * s11a:0x800D9F54
     * s11b:0x800D0580
     * s11c:0x800D3FCC
     * s11d:0x800D44FC
     * s11e:0x800E0C80
     * s11g:0x800D27B0
     * s11h:0x800CE6D0
     * s11i:0x800D69DC
     * s12a:0x800DC030
     * s12b:0x800DB214
     * s12c:0x800DAEDC
     * s14e:0x800DE470
     * s15a:0x800D92C8
     * s15c:0x800E4690
     * s16a:0x800D34F4
     * s16c:0x800DF144
     * s16d:0x800E1664
     * s17a:0x800D29E8
     * s17ar:0x800D29E8
     * s18a:0x800E5490
     * s19a:0x800E03BC
     * s19b:0x800DE1F8
     * s20a:0x800CAEC0
     */
    block_address = r_u32(record_address + 0x30);
    if (block_address != 0)
        return defer_heap2_block_free(block_address);
    return incoming_result;
}

uint32 sub_800E41DC(uint32 actor_address)
{
    uint32 message, state, ordering_address, frame, packets_address;
    uint32 field_address, threshold, progress, product, divisor, brightness;
    uint32 colors[2];
    uint32 index, packet_address, packet_tag, head, linked, color, frame_offset;
    uint32 result, remaining;

    /* original occurrences
     * s02c:0x800E41DC
     * s02e:0x800E41DC
     */
    if (r_u32(0x800AE0A8) == 0)
    {
        message = sub_800DF218(r_u16(actor_address + 0x20), 2, 0x800C5E8C);
        if (message == 0 || message == 1)
        {
            w_u32(actor_address + 0x24, message + 1);
            w_u32(actor_address + 0x28, 0);
        }
    }
    state = r_u32(actor_address + 0x24);
    if (state == 2)
        return request_actor_destruction(actor_address);

    frame = r_u32(0x800AE0A0);
    ordering_address = r_u32(0x800B4358 + (frame << 2));
    for (index = 0; index < 2; ++index)
    {
        state = r_u32(actor_address + 0x24);
        field_address = actor_address + 0x34 + (index << 4);
        if (state == 0)
        {
            threshold = r_u32(field_address);
            progress = r_u32(field_address + 4);
            if ((sint32)progress < (sint32)threshold)
                w_u32(field_address + 4, progress + 1);
        }
        else if (state == 1)
        {
            progress = r_u32(field_address + 4);
            w_u32(field_address + 4, progress - 1);
        }
        else
        {
            w_u32(field_address + 4, 0);
            w_u32(field_address + 8, 0);
        }
        product = r_u32(field_address + 12);
        progress = r_u32(field_address + 4);
        product *= progress;
        divisor = r_u32(field_address);
        if (divisor == 0 || (divisor == 0xFFFFFFFF && product == 0x80000000))
            abort();
        brightness = (uint32)((sint32)product / (sint32)divisor);
        brightness += r_u32(field_address + 8);
        if ((sint32)brightness >= 256)
            brightness = 255;
        else if ((sint32)brightness < 0)
            brightness = 0;
        colors[index] = brightness | (brightness << 8) | (brightness << 16);
    }

    if (colors[0] == 0xFFFFFF && colors[1] == 0xFFFFFF)
    {
        frame = r_u32(0x800AE0A0);
        packets_address = r_u32(actor_address + 0x30);
        packet_address = packets_address + (frame << 5) + 0xA0;
        packet_tag = r_u32(packet_address);
        head = r_u32(ordering_address);
        w_u32(packet_address, (packet_tag & 0xFF000000) | (head & 0xFFFFFF));
        head = r_u32(ordering_address);
        linked = (head & 0xFF000000) | (packet_address & 0xFFFFFF);
        w_u32(ordering_address, linked);
        packet_tag = r_u32(packet_address + 0x10);
        w_u32(packet_address + 0x10, (packet_tag & 0xFF000000) | (linked & 0xFFFFFF));
        packet_address += 0x10;
    }
    else
    {
        frame = r_u32(0x800AE0A0);
        packets_address = r_u32(actor_address + 0x30);
        packet_address = packets_address + frame * 72 + 0x10;
        color = r_u32(packet_address + 4);
        packet_tag = r_u32(packet_address);
        color = colors[0] | (color & 0xFF000000);
        w_u32(packet_address + 4, color);
        w_u32(packet_address + 12, color);
        w_u32(packet_address + 40, color);
        w_u32(packet_address + 48, color);
        w_u32(packet_address + 20, colors[1]);
        w_u32(packet_address + 28, colors[1]);
        w_u32(packet_address + 56, colors[1]);
        w_u32(packet_address + 64, colors[1]);
        head = r_u32(ordering_address);
        w_u32(packet_address, (packet_tag & 0xFF000000) | (head & 0xFFFFFF));
        head = r_u32(ordering_address);
        linked = (head & 0xFF000000) | (packet_address & 0xFFFFFF);
        w_u32(ordering_address, linked);
        packet_tag = r_u32(packet_address + 0x24);
        w_u32(packet_address + 0x24, (packet_tag & 0xFF000000) | (linked & 0xFFFFFF));
        packet_address += 0x24;
    }
    head = r_u32(ordering_address);
    w_u32(ordering_address, (head & 0xFF000000) | (packet_address & 0xFFFFFF));
    frame_offset = r_u32(0x800AE0A0) << 3;
    packets_address = r_u32(actor_address + 0x30);
    head = r_u32(ordering_address);
    packet_address = packets_address + frame_offset;
    packet_tag = r_u32(packet_address);
    w_u32(packet_address, (packet_tag & 0xFF000000) | (head & 0xFFFFFF));
    head = r_u32(ordering_address);
    packets_address = r_u32(actor_address + 0x30);
    w_u32(ordering_address, (head & 0xFF000000) | ((packets_address + frame_offset) & 0xFFFFFF));

    state = r_u32(actor_address + 0x24);
    result = 1;
    if (state == 0)
    {
        remaining = r_u32(actor_address + 0x28);
        if ((sint32)remaining < 30000)
            w_u32(actor_address + 0x28, remaining - 1);
        result = r_u32(actor_address + 0x28);
        if ((sint32)result < 0)
        {
            result = r_u32(actor_address + 0x2C) != 0 ? 2 : 1;
            w_u32(actor_address + 0x24, result);
        }
    }
    else if (state == 1)
    {
        result = colors[0];
        if (result == 0)
        {
            result = 2;
            if (colors[1] == 0)
                w_u32(actor_address + 0x24, result);
        }
    }
    return result;
}

uint32 sub_800D3938(uint32 actor_address)
{
    uint32 message, state, ordering_address, frame, packets_address;
    uint32 field_address, threshold, progress, product, divisor, brightness;
    uint32 colors[2];
    uint32 index, packet_address, packet_tag, head, linked, color, frame_offset;
    uint32 result, remaining;

    /* original occurrences
     * s04b:0x800D3938
     * s04br:0x800D3938
     */
    if (r_u32(0x800AE0A8) == 0)
    {
        message = sub_800D1F5C(r_u16(actor_address + 0x20), 2, 0x800C5D5C);
        if (message == 0 || message == 1)
        {
            w_u32(actor_address + 0x24, message + 1);
            w_u32(actor_address + 0x28, 0);
        }
    }
    state = r_u32(actor_address + 0x24);
    if (state == 2)
        return request_actor_destruction(actor_address);

    frame = r_u32(0x800AE0A0);
    ordering_address = r_u32(0x800B4358 + (frame << 2));
    for (index = 0; index < 2; ++index)
    {
        state = r_u32(actor_address + 0x24);
        field_address = actor_address + 0x34 + (index << 4);
        if (state == 0)
        {
            threshold = r_u32(field_address);
            progress = r_u32(field_address + 4);
            if ((sint32)progress < (sint32)threshold)
                w_u32(field_address + 4, progress + 1);
        }
        else if (state == 1)
        {
            progress = r_u32(field_address + 4);
            w_u32(field_address + 4, progress - 1);
        }
        else
        {
            w_u32(field_address + 4, 0);
            w_u32(field_address + 8, 0);
        }
        product = r_u32(field_address + 12);
        progress = r_u32(field_address + 4);
        product *= progress;
        divisor = r_u32(field_address);
        if (divisor == 0 || (divisor == 0xFFFFFFFF && product == 0x80000000))
            abort();
        brightness = (uint32)((sint32)product / (sint32)divisor);
        brightness += r_u32(field_address + 8);
        if ((sint32)brightness >= 256)
            brightness = 255;
        else if ((sint32)brightness < 0)
            brightness = 0;
        colors[index] = brightness | (brightness << 8) | (brightness << 16);
    }

    if (colors[0] == 0xFFFFFF && colors[1] == 0xFFFFFF)
    {
        frame = r_u32(0x800AE0A0);
        packets_address = r_u32(actor_address + 0x30);
        packet_address = packets_address + (frame << 5) + 0xA0;
        packet_tag = r_u32(packet_address);
        head = r_u32(ordering_address);
        w_u32(packet_address, (packet_tag & 0xFF000000) | (head & 0xFFFFFF));
        head = r_u32(ordering_address);
        linked = (head & 0xFF000000) | (packet_address & 0xFFFFFF);
        w_u32(ordering_address, linked);
        packet_tag = r_u32(packet_address + 0x10);
        w_u32(packet_address + 0x10, (packet_tag & 0xFF000000) | (linked & 0xFFFFFF));
        packet_address += 0x10;
    }
    else
    {
        frame = r_u32(0x800AE0A0);
        packets_address = r_u32(actor_address + 0x30);
        packet_address = packets_address + frame * 72 + 0x10;
        color = r_u32(packet_address + 4);
        packet_tag = r_u32(packet_address);
        color = colors[0] | (color & 0xFF000000);
        w_u32(packet_address + 4, color);
        w_u32(packet_address + 12, color);
        w_u32(packet_address + 40, color);
        w_u32(packet_address + 48, color);
        w_u32(packet_address + 20, colors[1]);
        w_u32(packet_address + 28, colors[1]);
        w_u32(packet_address + 56, colors[1]);
        w_u32(packet_address + 64, colors[1]);
        head = r_u32(ordering_address);
        w_u32(packet_address, (packet_tag & 0xFF000000) | (head & 0xFFFFFF));
        head = r_u32(ordering_address);
        linked = (head & 0xFF000000) | (packet_address & 0xFFFFFF);
        w_u32(ordering_address, linked);
        packet_tag = r_u32(packet_address + 0x24);
        w_u32(packet_address + 0x24, (packet_tag & 0xFF000000) | (linked & 0xFFFFFF));
        packet_address += 0x24;
    }
    head = r_u32(ordering_address);
    w_u32(ordering_address, (head & 0xFF000000) | (packet_address & 0xFFFFFF));
    frame_offset = r_u32(0x800AE0A0) << 3;
    packets_address = r_u32(actor_address + 0x30);
    head = r_u32(ordering_address);
    packet_address = packets_address + frame_offset;
    packet_tag = r_u32(packet_address);
    w_u32(packet_address, (packet_tag & 0xFF000000) | (head & 0xFFFFFF));
    head = r_u32(ordering_address);
    packets_address = r_u32(actor_address + 0x30);
    w_u32(ordering_address, (head & 0xFF000000) | ((packets_address + frame_offset) & 0xFFFFFF));

    state = r_u32(actor_address + 0x24);
    result = 1;
    if (state == 0)
    {
        remaining = r_u32(actor_address + 0x28);
        if ((sint32)remaining < 30000)
            w_u32(actor_address + 0x28, remaining - 1);
        result = r_u32(actor_address + 0x28);
        if ((sint32)result < 0)
        {
            result = r_u32(actor_address + 0x2C) != 0 ? 2 : 1;
            w_u32(actor_address + 0x24, result);
        }
    }
    else if (state == 1)
    {
        result = colors[0];
        if (result == 0)
        {
            result = 2;
            if (colors[1] == 0)
                w_u32(actor_address + 0x24, result);
        }
    }
    return result;
}

uint32 sub_800E49E8(uint32 actor_address)
{
    uint32 message, state, ordering_address, frame, packets_address;
    uint32 field_address, threshold, progress, product, divisor, brightness;
    uint32 colors[2];
    uint32 index, packet_address, packet_tag, head, linked, color, frame_offset;
    uint32 result, remaining;

    /* original occurrences
     * s10a:0x800E49E8
     * s10ar:0x800E49E8
     */
    if (r_u32(0x800AE0A8) == 0)
    {
        message = sub_800E3224(r_u16(actor_address + 0x20), 2, 0x800C5F78);
        if (message == 0 || message == 1)
        {
            w_u32(actor_address + 0x24, message + 1);
            w_u32(actor_address + 0x28, 0);
        }
    }
    state = r_u32(actor_address + 0x24);
    if (state == 2)
        return request_actor_destruction(actor_address);

    frame = r_u32(0x800AE0A0);
    ordering_address = r_u32(0x800B4358 + (frame << 2));
    for (index = 0; index < 2; ++index)
    {
        state = r_u32(actor_address + 0x24);
        field_address = actor_address + 0x34 + (index << 4);
        if (state == 0)
        {
            threshold = r_u32(field_address);
            progress = r_u32(field_address + 4);
            if ((sint32)progress < (sint32)threshold)
                w_u32(field_address + 4, progress + 1);
        }
        else if (state == 1)
        {
            progress = r_u32(field_address + 4);
            w_u32(field_address + 4, progress - 1);
        }
        else
        {
            w_u32(field_address + 4, 0);
            w_u32(field_address + 8, 0);
        }
        product = r_u32(field_address + 12);
        progress = r_u32(field_address + 4);
        product *= progress;
        divisor = r_u32(field_address);
        if (divisor == 0 || (divisor == 0xFFFFFFFF && product == 0x80000000))
            abort();
        brightness = (uint32)((sint32)product / (sint32)divisor);
        brightness += r_u32(field_address + 8);
        if ((sint32)brightness >= 256)
            brightness = 255;
        else if ((sint32)brightness < 0)
            brightness = 0;
        colors[index] = brightness | (brightness << 8) | (brightness << 16);
    }

    if (colors[0] == 0xFFFFFF && colors[1] == 0xFFFFFF)
    {
        frame = r_u32(0x800AE0A0);
        packets_address = r_u32(actor_address + 0x30);
        packet_address = packets_address + (frame << 5) + 0xA0;
        packet_tag = r_u32(packet_address);
        head = r_u32(ordering_address);
        w_u32(packet_address, (packet_tag & 0xFF000000) | (head & 0xFFFFFF));
        head = r_u32(ordering_address);
        linked = (head & 0xFF000000) | (packet_address & 0xFFFFFF);
        w_u32(ordering_address, linked);
        packet_tag = r_u32(packet_address + 0x10);
        w_u32(packet_address + 0x10, (packet_tag & 0xFF000000) | (linked & 0xFFFFFF));
        packet_address += 0x10;
    }
    else
    {
        frame = r_u32(0x800AE0A0);
        packets_address = r_u32(actor_address + 0x30);
        packet_address = packets_address + frame * 72 + 0x10;
        color = r_u32(packet_address + 4);
        packet_tag = r_u32(packet_address);
        color = colors[0] | (color & 0xFF000000);
        w_u32(packet_address + 4, color);
        w_u32(packet_address + 12, color);
        w_u32(packet_address + 40, color);
        w_u32(packet_address + 48, color);
        w_u32(packet_address + 20, colors[1]);
        w_u32(packet_address + 28, colors[1]);
        w_u32(packet_address + 56, colors[1]);
        w_u32(packet_address + 64, colors[1]);
        head = r_u32(ordering_address);
        w_u32(packet_address, (packet_tag & 0xFF000000) | (head & 0xFFFFFF));
        head = r_u32(ordering_address);
        linked = (head & 0xFF000000) | (packet_address & 0xFFFFFF);
        w_u32(ordering_address, linked);
        packet_tag = r_u32(packet_address + 0x24);
        w_u32(packet_address + 0x24, (packet_tag & 0xFF000000) | (linked & 0xFFFFFF));
        packet_address += 0x24;
    }
    head = r_u32(ordering_address);
    w_u32(ordering_address, (head & 0xFF000000) | (packet_address & 0xFFFFFF));
    frame_offset = r_u32(0x800AE0A0) << 3;
    packets_address = r_u32(actor_address + 0x30);
    head = r_u32(ordering_address);
    packet_address = packets_address + frame_offset;
    packet_tag = r_u32(packet_address);
    w_u32(packet_address, (packet_tag & 0xFF000000) | (head & 0xFFFFFF));
    head = r_u32(ordering_address);
    packets_address = r_u32(actor_address + 0x30);
    w_u32(ordering_address, (head & 0xFF000000) | ((packets_address + frame_offset) & 0xFFFFFF));

    state = r_u32(actor_address + 0x24);
    result = 1;
    if (state == 0)
    {
        remaining = r_u32(actor_address + 0x28);
        if ((sint32)remaining < 30000)
            w_u32(actor_address + 0x28, remaining - 1);
        result = r_u32(actor_address + 0x28);
        if ((sint32)result < 0)
        {
            result = r_u32(actor_address + 0x2C) != 0 ? 2 : 1;
            w_u32(actor_address + 0x24, result);
        }
    }
    else if (state == 1)
    {
        result = colors[0];
        if (result == 0)
        {
            result = 2;
            if (colors[1] == 0)
                w_u32(actor_address + 0x24, result);
        }
    }
    return result;
}

uint32 sub_800D2648(uint32 actor_address)
{
    uint32 message, state, ordering_address, frame, packets_address;
    uint32 field_address, threshold, progress, product, divisor, brightness;
    uint32 colors[2];
    uint32 index, packet_address, packet_tag, head, linked, color, frame_offset;
    uint32 result, remaining;

    /* original occurrences
     * s17a:0x800D2648
     * s17ar:0x800D2648
     */
    if (r_u32(0x800AE0A8) == 0)
    {
        message = sub_800D122C(r_u16(actor_address + 0x20), 2, 0x800C5CDC);
        if (message == 0 || message == 1)
        {
            w_u32(actor_address + 0x24, message + 1);
            w_u32(actor_address + 0x28, 0);
        }
    }
    state = r_u32(actor_address + 0x24);
    if (state == 2)
        return request_actor_destruction(actor_address);

    frame = r_u32(0x800AE0A0);
    ordering_address = r_u32(0x800B4358 + (frame << 2));
    for (index = 0; index < 2; ++index)
    {
        state = r_u32(actor_address + 0x24);
        field_address = actor_address + 0x34 + (index << 4);
        if (state == 0)
        {
            threshold = r_u32(field_address);
            progress = r_u32(field_address + 4);
            if ((sint32)progress < (sint32)threshold)
                w_u32(field_address + 4, progress + 1);
        }
        else if (state == 1)
        {
            progress = r_u32(field_address + 4);
            w_u32(field_address + 4, progress - 1);
        }
        else
        {
            w_u32(field_address + 4, 0);
            w_u32(field_address + 8, 0);
        }
        product = r_u32(field_address + 12);
        progress = r_u32(field_address + 4);
        product *= progress;
        divisor = r_u32(field_address);
        if (divisor == 0 || (divisor == 0xFFFFFFFF && product == 0x80000000))
            abort();
        brightness = (uint32)((sint32)product / (sint32)divisor);
        brightness += r_u32(field_address + 8);
        if ((sint32)brightness >= 256)
            brightness = 255;
        else if ((sint32)brightness < 0)
            brightness = 0;
        colors[index] = brightness | (brightness << 8) | (brightness << 16);
    }

    if (colors[0] == 0xFFFFFF && colors[1] == 0xFFFFFF)
    {
        frame = r_u32(0x800AE0A0);
        packets_address = r_u32(actor_address + 0x30);
        packet_address = packets_address + (frame << 5) + 0xA0;
        packet_tag = r_u32(packet_address);
        head = r_u32(ordering_address);
        w_u32(packet_address, (packet_tag & 0xFF000000) | (head & 0xFFFFFF));
        head = r_u32(ordering_address);
        linked = (head & 0xFF000000) | (packet_address & 0xFFFFFF);
        w_u32(ordering_address, linked);
        packet_tag = r_u32(packet_address + 0x10);
        w_u32(packet_address + 0x10, (packet_tag & 0xFF000000) | (linked & 0xFFFFFF));
        packet_address += 0x10;
    }
    else
    {
        frame = r_u32(0x800AE0A0);
        packets_address = r_u32(actor_address + 0x30);
        packet_address = packets_address + frame * 72 + 0x10;
        color = r_u32(packet_address + 4);
        packet_tag = r_u32(packet_address);
        color = colors[0] | (color & 0xFF000000);
        w_u32(packet_address + 4, color);
        w_u32(packet_address + 12, color);
        w_u32(packet_address + 40, color);
        w_u32(packet_address + 48, color);
        w_u32(packet_address + 20, colors[1]);
        w_u32(packet_address + 28, colors[1]);
        w_u32(packet_address + 56, colors[1]);
        w_u32(packet_address + 64, colors[1]);
        head = r_u32(ordering_address);
        w_u32(packet_address, (packet_tag & 0xFF000000) | (head & 0xFFFFFF));
        head = r_u32(ordering_address);
        linked = (head & 0xFF000000) | (packet_address & 0xFFFFFF);
        w_u32(ordering_address, linked);
        packet_tag = r_u32(packet_address + 0x24);
        w_u32(packet_address + 0x24, (packet_tag & 0xFF000000) | (linked & 0xFFFFFF));
        packet_address += 0x24;
    }
    head = r_u32(ordering_address);
    w_u32(ordering_address, (head & 0xFF000000) | (packet_address & 0xFFFFFF));
    frame_offset = r_u32(0x800AE0A0) << 3;
    packets_address = r_u32(actor_address + 0x30);
    head = r_u32(ordering_address);
    packet_address = packets_address + frame_offset;
    packet_tag = r_u32(packet_address);
    w_u32(packet_address, (packet_tag & 0xFF000000) | (head & 0xFFFFFF));
    head = r_u32(ordering_address);
    packets_address = r_u32(actor_address + 0x30);
    w_u32(ordering_address, (head & 0xFF000000) | ((packets_address + frame_offset) & 0xFFFFFF));

    state = r_u32(actor_address + 0x24);
    result = 1;
    if (state == 0)
    {
        remaining = r_u32(actor_address + 0x28);
        if ((sint32)remaining < 30000)
            w_u32(actor_address + 0x28, remaining - 1);
        result = r_u32(actor_address + 0x28);
        if ((sint32)result < 0)
        {
            result = r_u32(actor_address + 0x2C) != 0 ? 2 : 1;
            w_u32(actor_address + 0x24, result);
        }
    }
    else if (state == 1)
    {
        result = colors[0];
        if (result == 0)
        {
            result = 2;
            if (colors[1] == 0)
                w_u32(actor_address + 0x24, result);
        }
    }
    return result;
}

uint32 sub_800D8AB4(uint32 unused_parameter, uint32 vector_address)
{
    uint32 count;
    uint32 parameter_address;

    /* original occurrences
     * d00a:0x800D8AB4
     * s11i:0x800D8AB4
     */
    count = 0;
    while ((parameter_address = gcl_next_parameter()) != 0)
    {
        gcl_parameter_to_vector(parameter_address, vector_address);
        vector_address += 8;
        ++count;
    }
    return count;
}

uint32 sub_800D6FD0(uint32 unused_parameter, uint32 vector_address)
{
    uint32 count;
    uint32 parameter_address;

    /* original occurrences
     * s02c:0x800D6FD0
     * s02e:0x800D6FD0
     */
    count = 0;
    while ((parameter_address = gcl_next_parameter()) != 0)
    {
        gcl_parameter_to_vector(parameter_address, vector_address);
        vector_address += 8;
        ++count;
    }
    return count;
}

uint32 sub_800DAC2C(uint32 unused_parameter, uint32 vector_address)
{
    uint32 count;
    uint32 parameter_address;

    /* original occurrences
     * s02c:0x800DAC2C
     * s02e:0x800DAC2C
     */
    count = 0;
    while ((parameter_address = gcl_next_parameter()) != 0)
    {
        gcl_parameter_to_vector(parameter_address, vector_address);
        vector_address += 8;
        ++count;
    }
    return count;
}

uint32 sub_800CBCA4(uint32 unused_parameter, uint32 vector_address)
{
    uint32 count;
    uint32 parameter_address;

    /* original occurrences
     * s04b:0x800CBCA4
     * s04br:0x800CBCA4
     */
    count = 0;
    while ((parameter_address = gcl_next_parameter()) != 0)
    {
        gcl_parameter_to_vector(parameter_address, vector_address);
        vector_address += 8;
        ++count;
    }
    return count;
}

uint32 sub_800CEC48(uint32 unused_parameter, uint32 vector_address)
{
    uint32 count;
    uint32 parameter_address;

    /* original occurrences
     * s04b:0x800CEC48
     * s04br:0x800CEC48
     */
    count = 0;
    while ((parameter_address = gcl_next_parameter()) != 0)
    {
        gcl_parameter_to_vector(parameter_address, vector_address);
        vector_address += 8;
        ++count;
    }
    return count;
}

uint32 sub_800D22A8(uint32 unused_parameter, uint32 vector_address)
{
    uint32 count;
    uint32 parameter_address;

    /* original occurrences
     * s10a:0x800D22A8
     * s10ar:0x800D22A8
     * s14e:0x800D22A8
     */
    count = 0;
    while ((parameter_address = gcl_next_parameter()) != 0)
    {
        gcl_parameter_to_vector(parameter_address, vector_address);
        vector_address += 8;
        ++count;
    }
    return count;
}

uint32 sub_800D3BBC(uint32 unused_parameter, uint32 vector_address)
{
    uint32 count;
    uint32 parameter_address;

    /* original occurrences
     * s10a:0x800D3BBC
     * s10ar:0x800D3BBC
     */
    count = 0;
    while ((parameter_address = gcl_next_parameter()) != 0)
    {
        gcl_parameter_to_vector(parameter_address, vector_address);
        vector_address += 8;
        ++count;
    }
    return count;
}

uint32 sub_800D67C8(uint32 unused_parameter, uint32 vector_address)
{
    uint32 count;
    uint32 parameter_address;

    /* original occurrences
     * s10a:0x800D67C8
     * s10ar:0x800D67C8
     */
    count = 0;
    while ((parameter_address = gcl_next_parameter()) != 0)
    {
        gcl_parameter_to_vector(parameter_address, vector_address);
        vector_address += 8;
        ++count;
    }
    return count;
}

uint32 sub_800D7250(uint32 unused_parameter, uint32 vector_address)
{
    uint32 count;
    uint32 parameter_address;

    /* original occurrences
     * s10a:0x800D7250
     * s10ar:0x800D7250
     */
    count = 0;
    while ((parameter_address = gcl_next_parameter()) != 0)
    {
        gcl_parameter_to_vector(parameter_address, vector_address);
        vector_address += 8;
        ++count;
    }
    return count;
}

uint32 sub_800D96A0(uint32 unused_parameter, uint32 vector_address)
{
    uint32 count;
    uint32 parameter_address;

    /* original occurrences
     * s10a:0x800D96A0
     * s10ar:0x800D96A0
     */
    count = 0;
    while ((parameter_address = gcl_next_parameter()) != 0)
    {
        gcl_parameter_to_vector(parameter_address, vector_address);
        vector_address += 8;
        ++count;
    }
    return count;
}

uint32 sub_800DF38C(uint32 unused_parameter, uint32 vector_address)
{
    uint32 count;
    uint32 parameter_address;

    /* original occurrences
     * s10a:0x800DF38C
     * s10ar:0x800DF38C
     */
    count = 0;
    while ((parameter_address = gcl_next_parameter()) != 0)
    {
        gcl_parameter_to_vector(parameter_address, vector_address);
        vector_address += 8;
        ++count;
    }
    return count;
}

uint32 sub_800CB5F0(uint32 unused_parameter, uint32 vector_address)
{
    uint32 count;
    uint32 parameter_address;

    /* original occurrences
     * s17a:0x800CB5F0
     * s17ar:0x800CB5F0
     */
    count = 0;
    while ((parameter_address = gcl_next_parameter()) != 0)
    {
        gcl_parameter_to_vector(parameter_address, vector_address);
        vector_address += 8;
        ++count;
    }
    return count;
}

uint32 sub_800CD384(uint32 unused_parameter, uint32 vector_address)
{
    uint32 count;
    uint32 parameter_address;

    /* original occurrences
     * s17a:0x800CD384
     * s17ar:0x800CD384
     */
    count = 0;
    while ((parameter_address = gcl_next_parameter()) != 0)
    {
        gcl_parameter_to_vector(parameter_address, vector_address);
        vector_address += 8;
        ++count;
    }
    return count;
}

uint32 sub_800D6844(uint32 unused_parameter, uint32 vector_address)
{
    uint32 count;
    uint32 parameter_address;

    /* original occurrences
     * vr01:0x800D6844
     * vr02:0x800D6844
     * vr03:0x800D6844
     * vr04:0x800D6844
     * vr07:0x800D6844
     * vr08:0x800D6844
     */
    count = 0;
    while ((parameter_address = gcl_next_parameter()) != 0)
    {
        gcl_parameter_to_vector(parameter_address, vector_address);
        vector_address += 8;
        ++count;
    }
    return count;
}

sint32 sub_800D72A8(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 parameter_address, value, packets_address, mode;
    uint32 first_word, second_word, third_word, fourth_word;

    /* original occurrences
     * s10a:0x800D72A8
     * s10ar:0x800D72A8
     */
    w_u32(actor_address + 0x6C, 0);
    w_u32(actor_address + 0x58, argument);
    w_u32(actor_address + 0x54, context);
    w_u32(0x800AE130, context);
    parameter_address = gcl_get_option(116);
    if (parameter_address != 0)
    {
        value = gcl_parameter_to_int(parameter_address);
        w_u32(actor_address + 0x60, value);
        if ((sint32)value < 2)
            w_u32(actor_address + 0x60, 1);
    }
    else
        w_u32(actor_address + 0x60, 64);
    parameter_address = gcl_get_option(99);
    if (parameter_address != 0)
        sub_800D7250(parameter_address, actor_address + 0x44);
    else
    {
        w_u16(actor_address + 0x44, 0);
        w_u16(actor_address + 0x46, 0);
        w_u16(actor_address + 0x48, 0);
        w_u16(actor_address + 0x4C, 255);
        w_u16(actor_address + 0x4E, 0);
        w_u16(actor_address + 0x50, 0);
    }
    parameter_address = gcl_get_option(115);
    mode = parameter_address != 0 ? (uint32)((sint32)gcl_parameter_to_int(parameter_address) % 3) : 1;
    w_u32(actor_address + 0x64, mode);
    if (r_u32(actor_address + 0x64) == 2)
    {
        first_word = r_u16(actor_address + 0x44);
        second_word = r_u16(actor_address + 0x46);
        w_u16(actor_address + 0x44, 255 - first_word);
        first_word = r_u16(actor_address + 0x48);
        w_u16(actor_address + 0x46, 255 - second_word);
        second_word = r_u16(actor_address + 0x4C);
        w_u16(actor_address + 0x48, 255 - first_word);
        first_word = r_u16(actor_address + 0x4E);
        w_u16(actor_address + 0x4C, 255 - second_word);
        second_word = r_u16(actor_address + 0x50);
        w_u16(actor_address + 0x4E, 255 - first_word);
        w_u16(actor_address + 0x50, 255 - second_word);
    }
    packets_address = allocate_heap2_block(48);
    w_u32(actor_address + 0x20, packets_address);
    if (packets_address == 0)
        return -1;

    w_u8(packets_address + 3, 1);
    mode = r_u32(actor_address + 0x64);
    w_u8(packets_address + 11, 1);
    w_u32(packets_address + 4, ((mode << 5) & 0x9FF) | 0xE1000200);
    mode = r_u32(actor_address + 0x64);
    w_u8(packets_address + 0x13, 3);
    w_u8(packets_address + 0x17, 0x62);
    w_u16(packets_address + 0x18, 0xFF60);
    w_u16(packets_address + 0x1A, 0xFF90);
    w_u16(packets_address + 0x1C, 320);
    w_u16(packets_address + 0x1E, 224);
    w_u32(packets_address + 12, ((mode << 5) & 0x9FF) | 0xE1000200);
    first_word = r_u32(packets_address + 0x10);
    second_word = r_u32(packets_address + 0x14);
    third_word = r_u32(packets_address + 0x18);
    fourth_word = r_u32(packets_address + 0x1C);
    w_u32(packets_address + 0x20, first_word);
    w_u32(packets_address + 0x24, second_word);
    w_u32(packets_address + 0x28, third_word);
    w_u32(packets_address + 0x2C, fourth_word);
    w_u8(packets_address + 0x14, 0);
    w_u8(packets_address + 0x15, 0);
    w_u8(packets_address + 0x16, 0);
    w_u8(packets_address + 0x24, 0);
    w_u8(packets_address + 0x25, 0);
    w_u8(packets_address + 0x26, 0);

    /* aligned actor ABI makes each original packed pair two complete accesses */
    (void)r_u32(0x800ADAF4);
    first_word = r_u32(0x800ADAF4);
    (void)r_u32(0x800ADAF8);
    second_word = r_u32(0x800ADAF8);
    w_u32(actor_address + 0x30, first_word);
    w_u32(actor_address + 0x30, first_word);
    w_u32(actor_address + 0x34, second_word);
    w_u32(actor_address + 0x34, second_word);
    value = r_u32(actor_address + 0x60);
    w_u16(actor_address + 0x38, 0);
    w_u16(actor_address + 0x3A, 0);
    w_u16(actor_address + 0x3C, 0);
    w_u32(actor_address + 0x28, 1);
    w_u32(actor_address + 0x40, 0);
    w_u32(actor_address + 0x5C, 0);
    w_u32(actor_address + 0x24, value);
    return 0;
}

sint32 sub_800CD3DC(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 parameter_address, value, packets_address, mode;
    uint32 first_word, second_word, third_word, fourth_word;

    /* original occurrences
     * s17a:0x800CD3DC
     * s17ar:0x800CD3DC
     */
    w_u32(actor_address + 0x6C, 0);
    w_u32(actor_address + 0x58, argument);
    w_u32(actor_address + 0x54, context);
    w_u32(0x800AE130, context);
    parameter_address = gcl_get_option(116);
    if (parameter_address != 0)
    {
        value = gcl_parameter_to_int(parameter_address);
        w_u32(actor_address + 0x60, value);
        if ((sint32)value < 2)
            w_u32(actor_address + 0x60, 1);
    }
    else
        w_u32(actor_address + 0x60, 64);
    parameter_address = gcl_get_option(99);
    if (parameter_address != 0)
        sub_800CD384(parameter_address, actor_address + 0x44);
    else
    {
        w_u16(actor_address + 0x44, 0);
        w_u16(actor_address + 0x46, 0);
        w_u16(actor_address + 0x48, 0);
        w_u16(actor_address + 0x4C, 255);
        w_u16(actor_address + 0x4E, 0);
        w_u16(actor_address + 0x50, 0);
    }
    parameter_address = gcl_get_option(115);
    mode = parameter_address != 0 ? (uint32)((sint32)gcl_parameter_to_int(parameter_address) % 3) : 1;
    w_u32(actor_address + 0x64, mode);
    if (r_u32(actor_address + 0x64) == 2)
    {
        first_word = r_u16(actor_address + 0x44);
        second_word = r_u16(actor_address + 0x46);
        w_u16(actor_address + 0x44, 255 - first_word);
        first_word = r_u16(actor_address + 0x48);
        w_u16(actor_address + 0x46, 255 - second_word);
        second_word = r_u16(actor_address + 0x4C);
        w_u16(actor_address + 0x48, 255 - first_word);
        first_word = r_u16(actor_address + 0x4E);
        w_u16(actor_address + 0x4C, 255 - second_word);
        second_word = r_u16(actor_address + 0x50);
        w_u16(actor_address + 0x4E, 255 - first_word);
        w_u16(actor_address + 0x50, 255 - second_word);
    }
    packets_address = allocate_heap2_block(48);
    w_u32(actor_address + 0x20, packets_address);
    if (packets_address == 0)
        return -1;

    w_u8(packets_address + 3, 1);
    mode = r_u32(actor_address + 0x64);
    w_u8(packets_address + 11, 1);
    w_u32(packets_address + 4, ((mode << 5) & 0x9FF) | 0xE1000200);
    mode = r_u32(actor_address + 0x64);
    w_u8(packets_address + 0x13, 3);
    w_u8(packets_address + 0x17, 0x62);
    w_u16(packets_address + 0x18, 0xFF60);
    w_u16(packets_address + 0x1A, 0xFF90);
    w_u16(packets_address + 0x1C, 320);
    w_u16(packets_address + 0x1E, 224);
    w_u32(packets_address + 12, ((mode << 5) & 0x9FF) | 0xE1000200);
    first_word = r_u32(packets_address + 0x10);
    second_word = r_u32(packets_address + 0x14);
    third_word = r_u32(packets_address + 0x18);
    fourth_word = r_u32(packets_address + 0x1C);
    w_u32(packets_address + 0x20, first_word);
    w_u32(packets_address + 0x24, second_word);
    w_u32(packets_address + 0x28, third_word);
    w_u32(packets_address + 0x2C, fourth_word);
    w_u8(packets_address + 0x14, 0);
    w_u8(packets_address + 0x15, 0);
    w_u8(packets_address + 0x16, 0);
    w_u8(packets_address + 0x24, 0);
    w_u8(packets_address + 0x25, 0);
    w_u8(packets_address + 0x26, 0);

    /* aligned actor ABI makes each original packed pair two complete accesses */
    (void)r_u32(0x800ADAF4);
    first_word = r_u32(0x800ADAF4);
    (void)r_u32(0x800ADAF8);
    second_word = r_u32(0x800ADAF8);
    w_u32(actor_address + 0x30, first_word);
    w_u32(actor_address + 0x30, first_word);
    w_u32(actor_address + 0x34, second_word);
    w_u32(actor_address + 0x34, second_word);
    value = r_u32(actor_address + 0x60);
    w_u16(actor_address + 0x38, 0);
    w_u16(actor_address + 0x3A, 0);
    w_u16(actor_address + 0x3C, 0);
    w_u32(actor_address + 0x28, 1);
    w_u32(actor_address + 0x40, 0);
    w_u32(actor_address + 0x5C, 0);
    w_u32(actor_address + 0x24, value);
    return 0;
}

uint32 sub_800D774C(uint32 argument, uint32 context)
{
    uint32 actor_address;

    /* original occurrences
     * s10a:0x800D774C
     * s10ar:0x800D774C
     */
    actor_address = actor_new(3, 0x70);
    if (!actor_address)
        return 0;
    actor_set_named(actor_address, 0x800D6F24, 0x800D7218, 0x800E72C8);
    if (sub_800D72A8(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800CD880(uint32 argument, uint32 context)
{
    uint32 actor_address;

    /* original occurrences
     * s17a:0x800CD880
     * s17ar:0x800CD880
     */
    actor_address = actor_new(3, 0x70);
    if (!actor_address)
        return 0;
    actor_set_named(actor_address, 0x800CD058, 0x800CD34C, 0x800E8B50);
    if (sub_800CD3DC(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D7218(uint32 actor_address, uint32 incoming_result)
{
    uint32 block_address;
    uint32 result;

    /* original occurrences
     * s10a:0x800D7218
     * s10ar:0x800D7218
     * s16c:0x800DB7DC
     */
    block_address = r_u32(actor_address + 0x20);
    result = incoming_result;
    if (block_address != 0)
        result = defer_heap2_block_free(block_address);
    w_u32(0x800C5E74, 0);
    return result;
}

uint32 sub_800CD34C(uint32 actor_address, uint32 incoming_result)
{
    uint32 block_address;
    uint32 result;

    /* original occurrences
     * s17a:0x800CD34C
     * s17ar:0x800CD34C
     */
    block_address = r_u32(actor_address + 0x20);
    result = incoming_result;
    if (block_address != 0)
        result = defer_heap2_block_free(block_address);
    w_u32(0x800C5C2C, 0);
    return result;
}

uint32 sub_800DA920(uint32 actor_address, uint32 duration, uint32 red, uint32 green, uint32 blue)
{
    uint32 result;

    /* original occurrences
     * d00a:0x800DA920
     * d00aa:0x800DA910
     * d03a:0x800C6D98
     * d16e:0x800CEAB0
     * s03a:0x800D0C48
     * s07b:0x800E2008
     * s08a:0x800D1EC0
     * s10a:0x800D6F0C
     * s10ar:0x800D6F0C
     * s11b:0x800C9A5C
     * s11g:0x800CF9E4
     * s11h:0x800C9ABC
     * s15a:0x800C9EF4
     * s16a:0x800CDE60
     * s16c:0x800DB4D0
     * s16d:0x800DC064
     * s17a:0x800CD040
     * s17ar:0x800CD040
     * s20a:0x800C7518
     */
    result = blue & 0xFFFF;
    w_u32(actor_address + 0x28, duration);
    w_u16(actor_address + 0x38, red);
    w_u16(actor_address + 0x3A, green);
    w_u16(actor_address + 0x3C, result);
    return result;
}

uint32 sub_800D6D4C(uint32 actor_address)
{
    uint32 result, elapsed, duration, index, progress, divisor, product;
    uint32 frame, packets_address;
    sint32 target, start;
    uint16 colors[3];

    /* original occurrences
     * s10a:0x800D6D4C
     * s10ar:0x800D6D4C
     */
    result = r_u32(0x800AE0A8);
    if (result != 0)
        return result;
    elapsed = r_u32(actor_address + 0x2C);
    duration = r_u32(actor_address + 0x28);
    ++elapsed;
    w_u32(actor_address + 0x2C, elapsed);
    if ((sint32)duration < (sint32)elapsed)
    {
        colors[0] = r_u16(actor_address + 0x38);
        colors[1] = r_u16(actor_address + 0x3A);
        colors[2] = r_u16(actor_address + 0x3C);
    }
    else
    {
        for (index = 0; index < 3; ++index)
        {
            target = r_s16(actor_address + 0x38 + index * 2);
            start = r_s16(actor_address + 0x30 + index * 2);
            progress = index == 0 ? elapsed : r_u32(actor_address + 0x2C);
            product = (uint32)(target - start) * progress;
            divisor = index == 0 ? duration : r_u32(actor_address + 0x28);
            if (divisor == 0 || (divisor == 0xFFFFFFFF && product == 0x80000000))
                abort();
            colors[index] = (uint16)((uint32)start + (uint32)((sint32)product / (sint32)divisor));
        }
    }
    for (index = 0; index < 3; ++index)
    {
        frame = r_u32(0x800AE0A0);
        packets_address = r_u32(actor_address + 0x20);
        result = (frame << 4) + packets_address;
        w_u8(result + 0x14 + index, colors[index]);
    }
    return result;
}

uint32 sub_800CCE80(uint32 actor_address)
{
    uint32 result, elapsed, duration, index, progress, divisor, product;
    uint32 frame, packets_address;
    sint32 target, start;
    uint16 colors[3];

    /* original occurrences
     * s17a:0x800CCE80
     * s17ar:0x800CCE80
     */
    result = r_u32(0x800AE0A8);
    if (result != 0)
        return result;
    elapsed = r_u32(actor_address + 0x2C);
    duration = r_u32(actor_address + 0x28);
    ++elapsed;
    w_u32(actor_address + 0x2C, elapsed);
    if ((sint32)duration < (sint32)elapsed)
    {
        colors[0] = r_u16(actor_address + 0x38);
        colors[1] = r_u16(actor_address + 0x3A);
        colors[2] = r_u16(actor_address + 0x3C);
    }
    else
    {
        for (index = 0; index < 3; ++index)
        {
            target = r_s16(actor_address + 0x38 + index * 2);
            start = r_s16(actor_address + 0x30 + index * 2);
            progress = index == 0 ? elapsed : r_u32(actor_address + 0x2C);
            product = (uint32)(target - start) * progress;
            divisor = index == 0 ? duration : r_u32(actor_address + 0x28);
            if (divisor == 0 || (divisor == 0xFFFFFFFF && product == 0x80000000))
                abort();
            colors[index] = (uint16)((uint32)start + (uint32)((sint32)product / (sint32)divisor));
        }
    }
    for (index = 0; index < 3; ++index)
    {
        frame = r_u32(0x800AE0A0);
        packets_address = r_u32(actor_address + 0x20);
        result = (frame << 4) + packets_address;
        w_u8(result + 0x14 + index, colors[index]);
    }
    return result;
}

uint32 sub_800D8A18(uint32 message_id, uint32 candidate_count, XportMemoryRef codes)
{
    uint32 message_storage, message_address, remaining, code, index, result;
    uint16 candidate;

    /* original occurrences
     * d00a:0x800D8A18
     * d00a:0x800DA6C4
     * d00aa:0x800D8A08
     * d00aa:0x800DA6B4
     * d01a:0x800CDB3C
     * d03a:0x800C6B3C
     * d16e:0x800CE854
     * opening:0x800C5DE0
     * s00a:0x800D84F0
     * s00a:0x800D8C20
     * s00aa:0x800D82B4
     * s00aa:0x800D89E4
     * s02a:0x800DB640
     * s02b:0x800DB87C
     * s02c:0x800DB008
     * s02d:0x800DB0C0
     * s02e:0x800DB008
     * s03a:0x800CD848
     * s03a:0x800D09EC
     * s03b:0x800D1254
     * s03c:0x800D2AA4
     * s03e:0x800C98A4
     * s04b:0x800CBAA4
     * s04b:0x800CECA0
     * s04br:0x800CBAA4
     * s04br:0x800CECA0
     * s04c:0x800C9878
     * s05a:0x800CB1EC
     * s06a:0x800DD704
     * s07b:0x800E0610
     * s07b:0x800E1DAC
     * s08a:0x800CC274
     * s08a:0x800D04C8
     * s08a:0x800D1C64
     * s08a:0x800D354C
     * s08b:0x800D99D4
     * s08br:0x800D99CC
     * s08c:0x800CDACC
     * s08c:0x800CE6CC
     * s08cr:0x800CD458
     * s08cr:0x800CE058
     * s09a:0x800D68D0
     * s10a:0x800D39BC
     * s10a:0x800D6CB0
     * s10a:0x800D8AD0
     * s10ar:0x800D39BC
     * s10ar:0x800D6CB0
     * s10ar:0x800D8AD0
     * s11b:0x800C9800
     * s11b:0x800D4048
     * s11c:0x800C8B0C
     * s11c:0x800CBCB0
     * s11g:0x800CB310
     * s11g:0x800CB7D8
     * s11g:0x800CCFDC
     * s11g:0x800CF788
     * s11g:0x800D61A4
     * s11h:0x800C9860
     * s11h:0x800CC0A8
     * s11h:0x800D3488
     * s12a:0x800CBDB0
     * s12b:0x800C936C
     * s12b:0x800CCD84
     * s12c:0x800C9360
     * s12c:0x800CCD78
     * s13a:0x800D9F68
     * s13a:0x800DBC14
     * s14e:0x800D20A8
     * s15a:0x800C9C98
     * s15b:0x800C7194
     * s16a:0x800C7FE4
     * s16a:0x800CDC04
     * s16a:0x800CEE6C
     * s16c:0x800DB274
     * s16d:0x800DBE08
     * s17a:0x800CB648
     * s17a:0x800CCDE4
     * s17ar:0x800CB648
     * s17ar:0x800CCDE4
     * s20a:0x800C72BC
     */
    remaining = find_current_message(message_id & 0xFFFF, xport_host_ref(&message_storage));
    result = 0xFFFFFFFF;
    if ((sint32)remaining <= 0)
        return result;
    message_address = message_storage;
    while ((sint32)remaining > 0)
    {
        code = r_u16(message_address + 4);
        for (index = 0; (sint32)index < (sint32)candidate_count; ++index)
        {
            if (codes.kind == XPORT_MEMORY_REF_GUEST)
                candidate = r_u16(codes.guest_address + index * 2);
            else
                memcpy(&candidate, (const uint8 *)codes.host_pointer + index * 2, sizeof(candidate));
            if (code == candidate)
                result = index;
        }
        --remaining;
        message_address += 20;
    }
    return result;
}

uint32 sub_800D4A28(void)
{
    /* original occurrences
     * s04b:0x800D4A28
     * s04br:0x800D4A28
     */
    w_u32(0x800E29D8, 1);
    return 1;
}

uint32 sub_800D4A3C(void)
{
    /* original occurrences
     * s04b:0x800D4A3C
     * s04br:0x800D4A3C
     */
    w_u32(0x800E29D8, 2);
    return 2;
}

uint32 sub_800D2EE4(void)
{
    /* original occurrences
     * s17a:0x800D2EE4
     * s17ar:0x800D2EE4
     */
    w_u32(0x800E915C, 1);
    return 1;
}

uint32 sub_800D2EF8(void)
{
    /* original occurrences
     * s17a:0x800D2EF8
     * s17ar:0x800D2EF8
     */
    w_u32(0x800E915C, 2);
    return 2;
}

void sub_800E1CF0(uint32 actor_address)
{
    uint32 previous_address;
    uint32 current_address;
    uint32 output_address;
    uint32 first;
    uint32 second;
    sint32 count;
    sint32 value;

    /* original occurrences
     * vr01:0x800E1CF0
     * vr02:0x800E1CF0
     * vr03:0x800E1CF0
     * vr04:0x800E1CF0
     * vr07:0x800E1CF0
     * vr08:0x800E1CF0
     */
    previous_address = 0x800C6306;
    count = r_s16(0x800C6304);
    w_u16(0x1F800004, 0);
    output_address = actor_address + 0x1CF8;
    current_address = 0x800C630C;
    while (count > 0)
    {
        first = r_u16(previous_address);
        second = r_u16(current_address - 2);
        w_u16(0x1F800000, first - second);
        first = r_u16(current_address - 4);
        second = r_u16(current_address);
        w_u16(0x1F800002, first - second);
        VectorNormalSS((SVECTOR *)psx_addr(0x1F800000, 8), (SVECTOR *)psx_addr(0x1F800008, 8));
        value = -r_s16(0x1F800008);
        w_u16(output_address, (uint32)(value / 8));
        value = -r_s16(0x1F80000A);
        w_u16(output_address + 2, (uint32)(value / 8));
        current_address += 8;
        previous_address += 8;
        --count;
        output_address += 4;
    }
}

uint32 sub_800D0D2C(uint32 value, uint32 incoming_result)
{
    /* original occurrences
     * s10a:0x800D0D2C
     * s10ar:0x800D0D2C
     */
    w_u32(0x800E7AFC, value);
    return incoming_result;
}

uint32 sub_800C8900(void)
{
    uint32 flags;

    /* original occurrences
     * d18a:0x800C8900
     * s18a:0x800C6838
     */
    flags = r_u32(0x800AE1D0) & 0xFFFF7FFF;
    w_u32(0x800AE1D0, flags);
    return flags;
}

uint32 sub_800D2F24(void)
{
    uint32 flags;

    /* original occurrences
     * s04b:0x800D2F24
     * s04br:0x800D2F24
     * s04c:0x800CFB48
     * s06a:0x800E2E58
     * s07b:0x800E5494
     * s08b:0x800E1DE8
     * s08br:0x800E1DE0
     * s10a:0x800E3FD4
     * s10ar:0x800E3FD4
     * s11h:0x800CE178
     * s12a:0x800DBAD8
     * s12b:0x800DACBC
     * s15a:0x800D8D70
     * s15c:0x800E4138
     */
    flags = r_u32(0x800ADB44) & 0xEFFF7FFF;
    w_u32(0x800ADB44, flags);
    return flags;
}

uint32 sub_800C9EAC(uint32 argument, uint32 context)
{
    uint32 actor_address;

    /* original occurrences
     * s10a:0x800C9EAC
     * s10ar:0x800C9EAC
     */
    actor_address = actor_new(4, 0xE84);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800C8F7C, 0x800C9A10, 0x800E6A90);
    if ((sint32)sub_800C9BCC(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800DAB88(uint32 argument, uint32 context)
{
    uint32 actor_address;

    /* original occurrences
     * s02c:0x800DAB88
     * s02e:0x800DAB88
     */
    actor_address = actor_new(5, 0x2C);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800DA91C, 0x800DA9B8, 0x800E7544);
    if ((sint32)sub_800DAA80(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800CA1AC(uint32 argument, uint32 context)
{
    uint32 actor_address;

    /* original occurrences
     * s10a:0x800CA1AC
     * s10ar:0x800CA1AC
     */
    actor_address = actor_new(5, 0x2C);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800C9F40, 0x800C9FDC, 0x800E6AA0);
    if ((sint32)sub_800CA0A4(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D67B0(uint32 argument, uint32 context)
{
    uint32 actor_address;

    /* original occurrences
     * vr01:0x800D67B0
     * vr02:0x800D67B0
     * vr03:0x800D67B0
     * vr04:0x800D67B0
     * vr07:0x800D67B0
     * vr08:0x800D67B0
     */
    actor_address = actor_new(5, 0x2C);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800D6544, 0x800D65E0, 0x800E3804);
    if ((sint32)sub_800D66A8(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800E52CC(uint32 argument, uint32 context)
{
    uint32 actor_address;

    /* original occurrences
     * s02c:0x800E52CC
     * s02e:0x800E52CC
     */
    actor_address = actor_new(5, 0x3C);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E513C, 0x800E5194, 0x800E76C8);
    if ((sint32)sub_800E51BC(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D42BC(uint32 argument, uint32 context)
{
    uint32 actor_address;

    /* original occurrences
     * s04b:0x800D42BC
     * s04br:0x800D42BC
     */
    actor_address = actor_new(5, 0x3C);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800D412C, 0x800D4184, 0x800E26AC);
    if ((sint32)sub_800D41AC(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800E536C(uint32 argument, uint32 context)
{
    uint32 actor_address;

    /* original occurrences
     * s10a:0x800E536C
     * s10ar:0x800E536C
     */
    actor_address = actor_new(5, 0x3C);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E51DC, 0x800E5234, 0x800E75E4);
    if ((sint32)sub_800E525C(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D48EC(uint32 argument, uint32 context)
{
    uint32 actor_address;

    /* original occurrences
     * s04b:0x800D48EC
     * s04br:0x800D48EC
     */
    actor_address = actor_new(7, 0x40);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800D4350, 0x800D4658, 0x800E26C4);
    if ((sint32)sub_800D4688(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800E599C(uint32 argument, uint32 context)
{
    uint32 actor_address;

    /* original occurrences
     * s10a:0x800E599C
     * s10ar:0x800E599C
     */
    actor_address = actor_new(7, 0x40);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E5400, 0x800E5708, 0x800E75FC);
    if ((sint32)sub_800E5738(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D9AE8(uint32 argument, uint32 context)
{
    uint32 actor_address;

    /* original occurrences
     * s02c:0x800D9AE8
     * s02e:0x800D9AE8
     */
    actor_address = actor_new(4, 0xBC);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800D967C, 0x800D98B4, 0x800E74A8);
    if ((sint32)sub_800D995C(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D5A28(uint32 argument, uint32 context)
{
    uint32 actor_address;

    /* original occurrences
     * vr01:0x800D5A28
     * vr02:0x800D5A28
     * vr03:0x800D5A28
     * vr04:0x800D5A28
     * vr07:0x800D5A28
     * vr08:0x800D5A28
     */
    actor_address = actor_new(4, 0xBC);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800D55BC, 0x800D57F4, 0x800E3788);
    if ((sint32)sub_800D589C(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800E5A8C(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 value, previous;

    /* original occurrences
     * s02c:0x800E5A8C
     * s02e:0x800E5A8C
     */
    w_u32(actor_address + 0x24, argument);
    w_u32(actor_address + 0x20, context);
    sub_800DF1E8(0x70, actor_address + 0x28);
    value = sub_800DF0D8(0x72);
    w_u32(actor_address + 0x30, value);
    value = sub_800DF0D8(0x73);
    w_u32(actor_address + 0x34, value);
    value = sub_800DF0D8(0x6C);
    w_u32(actor_address + 0x38, value);
    value = sub_800DF0D8(0x74);
    previous = r_u32(actor_address + 0x38);
    w_u32(actor_address + 0x3C, value);
    w_u32(actor_address + 0x40, previous);
    return 0;
}

uint32 sub_800E5B00(uint32 argument, uint32 context)
{
    uint32 actor_address;

    /* original occurrences
     * s02c:0x800E5B00
     * s02e:0x800E5B00
     */
    actor_address = actor_new(5, 0x48);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E58FC, 0x800E5A84, 0x800E76E0);
    if ((sint32)sub_800E5A8C(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800E58FC(uint32 actor_address)
{
    uint32 timer, context, squared, distance, radius, amplitude, duration;
    uint32 product, quotient, random_value, result;
    sint32 x, y, z;

    /* original occurrences
     * s02c:0x800E58FC
     * s02e:0x800E58FC
     */
    timer = r_u32(actor_address + 0x40);
    context = r_u32(actor_address + 0x20);
    --timer;
    w_u32(0x800AE130, context);
    w_u32(actor_address + 0x40, timer);
    if ((sint32)timer < 0)
        return request_actor_destruction(actor_address);
    x = r_s16(0x800AE190);
    x = (x - r_s16(actor_address + 0x28)) >> 2;
    y = r_s16(0x800AE192);
    y = (y - r_s16(actor_address + 0x2A)) >> 2;
    z = r_s16(actor_address + 0x2C);
    z = (r_s16(0x800AE194) - z) >> 2;
    squared = (uint32)x * (uint32)x + (uint32)y * (uint32)y + (uint32)z * (uint32)z;
    distance = SquareRoot0PSX(squared, 0x800A7330) << 2;
    radius = r_u32(actor_address + 0x30);
    if ((sint32)radius < (sint32)distance)
        return 1;
    timer = r_u32(actor_address + 0x40);
    amplitude = r_u32(actor_address + 0x34);
    product = timer * amplitude;
    duration = r_u32(actor_address + 0x38);
    if (duration == 0)
        xport_mips_break(7);
    if (duration == 0xFFFFFFFF && product == 0x80000000)
        xport_mips_break(6);
    quotient = (uint32)((sint32)product / (sint32)duration);
    product = (radius - distance) * quotient;
    if (radius == 0)
        xport_mips_break(7);
    if (radius == 0xFFFFFFFF && product == 0x80000000)
        xport_mips_break(6);
    quotient = (uint32)((sint32)product / (sint32)radius);
    random_value = sub_8009114C();
    product = random_value * quotient;
    result = r_u32(0x800AE218);
    result += (uint32)((sint32)product >> 15);
    w_u32(0x800AE218, result);
    return result;
}

uint32 sub_800D2F48(uint32 actor_address)
{
    uint32 parameter, value, flags, count;

    /* original occurrences
     * s04b:0x800D2F48
     * s04br:0x800D2F48
     */
    if (gcl_get_option(0x6D))
    {
        parameter = gcl_next_parameter();
        value = gcl_parameter_to_int(parameter);
        w_u32(actor_address + 0x20, value);
    }
    if (gcl_get_option(0x65))
    {
        parameter = gcl_next_parameter();
        value = gcl_parameter_to_int(parameter);
        w_u32(actor_address + 0x2C, value);
    }
    if (gcl_get_option(0x63))
    {
        parameter = gcl_next_parameter();
        value = gcl_parameter_to_int(parameter);
    }
    else
        value = 8;
    w_u32(actor_address + 0x24, value);
    if (gcl_get_option(0x6C))
    {
        parameter = gcl_next_parameter();
        value = gcl_parameter_to_int(parameter);
    }
    else
    {
        value = (uint32)r_s16(0x800B752E);
        parameter = r_u32(actor_address + 0x20);
        value = parameter - value;
    }
    w_u32(actor_address + 0x34, value);
    flags = r_u32(0x800ADB44);
    count = r_u32(actor_address + 0x24);
    w_u32(actor_address + 0x28, count);
    w_u32(0x800ADB44, flags | 0x10008000);
    return 0;
}

uint32 sub_800E3FF8(uint32 actor_address)
{
    uint32 parameter, value, flags, count;

    /* original occurrences
     * s10a:0x800E3FF8
     * s10ar:0x800E3FF8
     */
    if (gcl_get_option(0x6D))
    {
        parameter = gcl_next_parameter();
        value = gcl_parameter_to_int(parameter);
        w_u32(actor_address + 0x20, value);
    }
    if (gcl_get_option(0x65))
    {
        parameter = gcl_next_parameter();
        value = gcl_parameter_to_int(parameter);
        w_u32(actor_address + 0x2C, value);
    }
    if (gcl_get_option(0x63))
    {
        parameter = gcl_next_parameter();
        value = gcl_parameter_to_int(parameter);
    }
    else
        value = 8;
    w_u32(actor_address + 0x24, value);
    if (gcl_get_option(0x6C))
    {
        parameter = gcl_next_parameter();
        value = gcl_parameter_to_int(parameter);
    }
    else
    {
        value = (uint32)r_s16(0x800B752E);
        parameter = r_u32(actor_address + 0x20);
        value = parameter - value;
    }
    w_u32(actor_address + 0x34, value);
    flags = r_u32(0x800ADB44);
    count = r_u32(actor_address + 0x24);
    w_u32(actor_address + 0x28, count);
    w_u32(0x800ADB44, flags | 0x10008000);
    return 0;
}

uint32 sub_800D3048(uint32 unused_argument, uint32 unused_context)
{
    uint32 actor_address;

    /* original occurrences
     * s04b:0x800D3048
     * s04br:0x800D3048
     */
    actor_address = actor_new(2, 0x3C);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800D2DB0, 0x800D2F24, 0x800E2678);
    if ((sint32)sub_800D2F48(actor_address) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800E40F8(uint32 unused_argument, uint32 unused_context)
{
    uint32 actor_address;

    /* original occurrences
     * s10a:0x800E40F8
     * s10ar:0x800E40F8
     */
    actor_address = actor_new(2, 0x3C);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E3E60, 0x800E3FD4, 0x800E75B0);
    if ((sint32)sub_800E3FF8(actor_address) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D2DB0(uint32 actor_address)
{
    uint32 flags, remaining, increment, value, target, step, counter, delta, procedure;
    sint32 maximum, health;

    /* original occurrences
     * s04b:0x800D2DB0
     * s04br:0x800D2DB0
     * s04c:0x800CF9D4
     * s06a:0x800E2CE4
     * s07b:0x800E5320
     * s08b:0x800E1C74
     * s08br:0x800E1C6C
     * s10a:0x800E3E60
     * s10ar:0x800E3E60
     * s11h:0x800CE004
     * s12a:0x800DB964
     * s12b:0x800DAB48
     * s15a:0x800D8BFC
     * s15c:0x800E3FC4
     */
    flags = r_u32(0x800ADB44);
    remaining = r_u32(actor_address + 0x34);
    w_u32(0x800ADB44, flags | 0x8000);
    if ((sint32)remaining <= 0)
    {
        increment = r_u32(actor_address + 0x28);
        value = r_u16(0x800B7530);
        value += increment;
        w_u16(0x800B7530, value);
        target = r_u32(actor_address + 0x20);
        health = (sint16)(uint16)value;
        if ((sint32)target < health)
            w_u16(0x800B7530, target);
    }
    remaining = r_u32(actor_address + 0x34);
    step = r_u32(actor_address + 0x24);
    if ((sint32)remaining < (sint32)step)
        w_u32(actor_address + 0x24, remaining);
    step = r_u32(actor_address + 0x24);
    value = r_u16(0x800B752E);
    w_u16(0x800B752E, value + step);
    remaining = r_u32(actor_address + 0x34);
    step = r_u32(actor_address + 0x24);
    w_u32(actor_address + 0x34, remaining - step);
    maximum = r_s16(0x800B752E);
    target = r_u32(actor_address + 0x20);
    if ((sint32)target < maximum)
        w_u16(0x800B752E, target);
    maximum = r_s16(0x800B752E);
    health = r_s16(0x800B7530);
    if (health < maximum)
        w_u16(0x800B7530, maximum);
    counter = r_u32(actor_address + 0x38);
    delta = r_u32(0x800AE0A4);
    counter += delta;
    w_u32(actor_address + 0x38, counter);
    if ((sint32)counter >= 12)
    {
        w_u32(actor_address + 0x38, counter - 12);
        sub_8003472C(0, 0x7E);
    }
    health = r_s16(0x800B7530);
    target = r_u32(actor_address + 0x20);
    if ((uint32)health != target)
        return target;
    procedure = r_u32(actor_address + 0x2C);
    if (procedure)
        gcl_exec_procedure_ref(procedure, xport_guest_ref(0));
    return request_actor_destruction(actor_address);
}

uint32 sub_800D359C(uint32 actor_address, uint32 unused_argument, uint32 unused_context)
{
    uint32 count, allocation_size, records, cursor, remaining, parameter;
    uint32 x, y, value, texture;

    /* original occurrences
     * s04b:0x800D359C
     * s04br:0x800D359C
     */
    count = gcl_option_integer_or(0x6E, 1);
    allocation_size = ((count << 5) + count) << 2;
    w_u32(actor_address + 0x24, count);
    records = allocate_heap2_block(allocation_size);
    w_u32(actor_address + 0x20, records);
    if (records == 0)
        return 0xFFFFFFFF;
    if (gcl_get_option(0x64) == 0)
        return 0xFFFFFFFF;
    remaining = r_u32(actor_address + 0x24);
    if ((sint32)remaining <= 0)
        return 0;
    cursor = records + 0x78;
    do
    {
        --remaining;
        parameter = gcl_next_parameter();
        x = gcl_parameter_to_int(parameter);
        parameter = gcl_next_parameter();
        y = gcl_parameter_to_int(parameter);
        parameter = gcl_next_parameter();
        value = gcl_parameter_to_int(parameter);
        w_u32(cursor - 4, value << 1);
        parameter = gcl_next_parameter();
        value = gcl_parameter_to_int(parameter);
        w_u32(cursor, value - 0x10);
        parameter = gcl_next_parameter();
        value = gcl_parameter_to_int(parameter);
        texture = find_texture(value);
        sub_800D30DC(records, x, y, texture, texture);
        cursor += 0x84;
        records += 0x84;
    } while ((sint32)remaining > 0);
    return 0;
}

uint32 sub_800E464C(uint32 actor_address, uint32 unused_argument, uint32 unused_context)
{
    uint32 count, allocation_size, records, cursor, remaining, parameter;
    uint32 x, y, value, texture;

    /* original occurrences
     * s10a:0x800E464C
     * s10ar:0x800E464C
     */
    count = gcl_option_integer_or(0x6E, 1);
    allocation_size = ((count << 5) + count) << 2;
    w_u32(actor_address + 0x24, count);
    records = allocate_heap2_block(allocation_size);
    w_u32(actor_address + 0x20, records);
    if (records == 0)
        return 0xFFFFFFFF;
    if (gcl_get_option(0x64) == 0)
        return 0xFFFFFFFF;
    remaining = r_u32(actor_address + 0x24);
    if ((sint32)remaining <= 0)
        return 0;
    cursor = records + 0x78;
    do
    {
        --remaining;
        parameter = gcl_next_parameter();
        x = gcl_parameter_to_int(parameter);
        parameter = gcl_next_parameter();
        y = gcl_parameter_to_int(parameter);
        parameter = gcl_next_parameter();
        value = gcl_parameter_to_int(parameter);
        w_u32(cursor - 4, value << 1);
        parameter = gcl_next_parameter();
        value = gcl_parameter_to_int(parameter);
        w_u32(cursor, value - 0x10);
        parameter = gcl_next_parameter();
        value = gcl_parameter_to_int(parameter);
        texture = find_texture(value);
        sub_800E418C(records, x, y, texture, texture);
        cursor += 0x84;
        records += 0x84;
    } while ((sint32)remaining > 0);
    return 0;
}

uint32 sub_800D36C0(uint32 argument, uint32 context)
{
    uint32 actor_address;

    /* original occurrences
     * s04b:0x800D36C0
     * s04br:0x800D36C0
     */
    actor_address = actor_new(3, 0x28);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800D34B0, 0x800D356C, 0x800E2698);
    if ((sint32)sub_800D359C(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800E4770(uint32 argument, uint32 context)
{
    uint32 actor_address;

    /* original occurrences
     * s10a:0x800E4770
     * s10ar:0x800E4770
     */
    actor_address = actor_new(3, 0x28);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E4560, 0x800E461C, 0x800E75D0);
    if ((sint32)sub_800E464C(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D30DC(uint32 record_address, uint32 x, uint32 y, uint32 first_texture, uint32 second_texture)
{
    uint32 a, b, c, d, texture_page, offset;

    /* original occurrences
     * s04b:0x800D30DC
     * s04br:0x800D30DC
     */
    SetSprt(psx_addr(record_address + 8, 20));
    SetSemiTrans(psx_addr(record_address + 8, 20), 1);
    w_u8(record_address + 0xC, 0);
    w_u8(record_address + 0xD, 0);
    w_u8(record_address + 0xE, 0);
    w_u16(record_address + 0x10, x);
    w_u16(record_address + 0x12, y);
    w_u8(record_address + 0x14, r_u8(second_texture + 8));
    w_u8(record_address + 0x15, r_u8(second_texture + 9));
    w_u16(record_address + 0x18, r_u8(second_texture + 0xA) + 1);
    w_u16(record_address + 0x1A, r_u8(second_texture + 0xB) + 1);
    w_u16(record_address + 0x16, r_u16(second_texture + 6));
    a = r_u32(record_address + 8);
    b = r_u32(record_address + 0xC);
    c = r_u32(record_address + 0x10);
    d = r_u32(record_address + 0x14);
    w_u32(record_address + 0x24, a);
    w_u32(record_address + 0x28, b);
    w_u32(record_address + 0x2C, c);
    w_u32(record_address + 0x30, d);
    a = r_u32(record_address + 0x18);
    w_u32(record_address + 0x34, a);
    w_u8(record_address + 0x30, r_u8(first_texture + 8));
    w_u8(record_address + 0x31, r_u8(first_texture + 9));
    w_u16(record_address + 0x34, r_u8(first_texture + 0xA) + 1);
    w_u16(record_address + 0x36, r_u8(first_texture + 0xB) + 1);
    w_u16(record_address + 0x32, r_u16(first_texture + 6));
    texture_page = (r_u16(first_texture + 4) & 0xFF9F) | 0x20;
    SetDrawMode1(psx_addr(record_address + 0x1C, 8), 0, 1, texture_page);
    texture_page = (r_u16(second_texture + 4) & 0xFF9F) | 0x40;
    SetDrawMode1(psx_addr(record_address, 8), 0, 1, texture_page);
    MargePrim(record_address, record_address + 8);
    MargePrim(record_address + 0x1C, record_address + 0x24);
    MargePrim(record_address, record_address + 0x1C);
    for (offset = 0; offset != 0x30; offset += 0x10)
    {
        a = r_u32(record_address + offset);
        b = r_u32(record_address + offset + 4);
        c = r_u32(record_address + offset + 8);
        d = r_u32(record_address + offset + 0xC);
        w_u32(record_address + offset + 0x38, a);
        w_u32(record_address + offset + 0x3C, b);
        w_u32(record_address + offset + 0x40, c);
        w_u32(record_address + offset + 0x44, d);
    }
    a = r_u32(record_address + 0x30);
    b = r_u32(record_address + 0x34);
    w_u32(record_address + 0x68, a);
    w_u32(record_address + 0x6C, b);
    w_u32(record_address + 0x70, 0);
    w_u32(record_address + 0x80, 0);
    w_u32(record_address + 0x7C, 0);
    return a;
}

uint32 sub_800E418C(uint32 record_address, uint32 x, uint32 y, uint32 first_texture, uint32 second_texture)
{
    uint32 a, b, c, d, texture_page, offset;

    /* original occurrences
     * s10a:0x800E418C
     * s10ar:0x800E418C
     */
    SetSprt(psx_addr(record_address + 8, 20));
    SetSemiTrans(psx_addr(record_address + 8, 20), 1);
    w_u8(record_address + 0xC, 0);
    w_u8(record_address + 0xD, 0);
    w_u8(record_address + 0xE, 0);
    w_u16(record_address + 0x10, x);
    w_u16(record_address + 0x12, y);
    w_u8(record_address + 0x14, r_u8(second_texture + 8));
    w_u8(record_address + 0x15, r_u8(second_texture + 9));
    w_u16(record_address + 0x18, r_u8(second_texture + 0xA) + 1);
    w_u16(record_address + 0x1A, r_u8(second_texture + 0xB) + 1);
    w_u16(record_address + 0x16, r_u16(second_texture + 6));
    a = r_u32(record_address + 8);
    b = r_u32(record_address + 0xC);
    c = r_u32(record_address + 0x10);
    d = r_u32(record_address + 0x14);
    w_u32(record_address + 0x24, a);
    w_u32(record_address + 0x28, b);
    w_u32(record_address + 0x2C, c);
    w_u32(record_address + 0x30, d);
    a = r_u32(record_address + 0x18);
    w_u32(record_address + 0x34, a);
    w_u8(record_address + 0x30, r_u8(first_texture + 8));
    w_u8(record_address + 0x31, r_u8(first_texture + 9));
    w_u16(record_address + 0x34, r_u8(first_texture + 0xA) + 1);
    w_u16(record_address + 0x36, r_u8(first_texture + 0xB) + 1);
    w_u16(record_address + 0x32, r_u16(first_texture + 6));
    texture_page = (r_u16(first_texture + 4) & 0xFF9F) | 0x20;
    SetDrawMode1(psx_addr(record_address + 0x1C, 8), 0, 1, texture_page);
    texture_page = (r_u16(second_texture + 4) & 0xFF9F) | 0x40;
    SetDrawMode1(psx_addr(record_address, 8), 0, 1, texture_page);
    MargePrim(record_address, record_address + 8);
    MargePrim(record_address + 0x1C, record_address + 0x24);
    MargePrim(record_address, record_address + 0x1C);
    for (offset = 0; offset != 0x30; offset += 0x10)
    {
        a = r_u32(record_address + offset);
        b = r_u32(record_address + offset + 4);
        c = r_u32(record_address + offset + 8);
        d = r_u32(record_address + offset + 0xC);
        w_u32(record_address + offset + 0x38, a);
        w_u32(record_address + offset + 0x3C, b);
        w_u32(record_address + offset + 0x40, c);
        w_u32(record_address + offset + 0x44, d);
    }
    a = r_u32(record_address + 0x30);
    b = r_u32(record_address + 0x34);
    w_u32(record_address + 0x68, a);
    w_u32(record_address + 0x6C, b);
    w_u32(record_address + 0x70, 0);
    w_u32(record_address + 0x80, 0);
    w_u32(record_address + 0x7C, 0);
    return a;
}

uint32 sub_800D34B0(uint32 actor_address)
{
    uint32 records, index, remaining, ordering_table, finished, state, count;

    /* original occurrences
     * s04b:0x800D34B0
     * s04br:0x800D34B0
     */
    records = r_u32(actor_address + 0x20);
    index = r_u32(0x800AE0A0);
    remaining = r_u32(actor_address + 0x24);
    ordering_table = r_u32(0x800B4358 + (index << 2));
    finished = 0;
    while ((sint32)remaining > 0)
    {
        sub_800D32C0(ordering_table, records);
        state = r_u32(records + 0x70);
        if (state == 4)
            ++finished;
        --remaining;
        records += 0x84;
    }
    count = r_u32(actor_address + 0x24);
    if (finished == count)
        return request_actor_destruction(actor_address);
    return count;
}

uint32 sub_800E4560(uint32 actor_address)
{
    uint32 records, index, remaining, ordering_table, finished, state, count;

    /* original occurrences
     * s10a:0x800E4560
     * s10ar:0x800E4560
     */
    records = r_u32(actor_address + 0x20);
    index = r_u32(0x800AE0A0);
    remaining = r_u32(actor_address + 0x24);
    ordering_table = r_u32(0x800B4358 + (index << 2));
    finished = 0;
    while ((sint32)remaining > 0)
    {
        sub_800E4370(ordering_table, records);
        state = r_u32(records + 0x70);
        if (state == 4)
            ++finished;
        --remaining;
        records += 0x84;
    }
    count = r_u32(actor_address + 0x24);
    if (finished == count)
        return request_actor_destruction(actor_address);
    return count;
}

uint32 sub_800D32C0(uint32 ordering_table, uint32 record_address)
{
    uint32 color, intensity, state, timer, delta, duration;
    uint32 index, packet, packet_color, tag, table_tag, result;

    /* original occurrences
     * s04b:0x800D32C0
     * s04br:0x800D32C0
     */
    color = 0;
    if (r_u32(0x800AE0A8) != 0)
    {
        intensity = r_u32(record_address + 0x80);
        color = intensity | (intensity << 8) | (intensity << 16);
    }
    else
    {
        state = r_u32(record_address + 0x70);
        switch (state)
        {
        case 0:
            timer = r_u32(record_address + 0x74);
            delta = r_u32(0x800AE0A4);
            timer -= delta;
            w_u32(record_address + 0x74, timer);
            if ((sint32)timer <= 0)
            {
                w_u32(record_address + 0x74, 0x10);
                state = r_u32(record_address + 0x70);
                w_u32(record_address + 0x80, 0);
                w_u32(record_address + 0x7C, 1);
                w_u32(record_address + 0x70, state + 1);
            }
            break;
        case 1:
            intensity = r_u32(record_address + 0x80);
            timer = r_u32(record_address + 0x74);
            intensity += 8;
            --timer;
            w_u32(record_address + 0x74, timer);
            if ((sint32)intensity > 0x80)
                intensity = 0x80;
            timer = r_u32(record_address + 0x74);
            w_u32(record_address + 0x80, intensity);
            color = intensity | (intensity << 8) | (intensity << 16);
            if ((sint32)timer <= 0)
            {
                duration = r_u32(record_address + 0x78);
                state = r_u32(record_address + 0x70);
                w_u32(record_address + 0x74, duration << 1);
                w_u32(record_address + 0x70, state + 1);
            }
            break;
        case 2:
            color = 0x808080;
            timer = r_u32(record_address + 0x74);
            delta = r_u32(0x800AE0A4);
            timer -= delta;
            w_u32(record_address + 0x74, timer);
            if ((sint32)timer <= 0)
            {
                w_u32(record_address + 0x74, 0x10);
                state = r_u32(record_address + 0x70);
                w_u32(record_address + 0x80, 0x80);
                w_u32(record_address + 0x70, state + 1);
            }
            break;
        case 3:
            intensity = r_u32(record_address + 0x80);
            timer = r_u32(record_address + 0x74);
            intensity -= 8;
            --timer;
            w_u32(record_address + 0x74, timer);
            if ((sint32)intensity < 0)
                intensity = 0;
            timer = r_u32(record_address + 0x74);
            w_u32(record_address + 0x80, intensity);
            color = intensity | (intensity << 8) | (intensity << 16);
            if ((sint32)timer <= 0)
            {
                state = r_u32(record_address + 0x70);
                w_u32(record_address + 0x7C, 0);
                w_u32(record_address + 0x70, state + 1);
            }
            break;
        default:
            break;
        }
    }
    result = r_u32(record_address + 0x7C);
    if (result == 0)
        return result;
    index = r_u32(0x800AE0A0);
    packet = record_address + (((index << 3) - index) << 3);
    packet_color = r_u32(packet + 0xC);
    tag = r_u32(packet);
    color |= packet_color & 0xFF000000;
    w_u32(packet + 0xC, color);
    w_u32(packet + 0x28, color);
    table_tag = r_u32(ordering_table);
    tag = (tag & 0xFF000000) | (table_tag & 0xFFFFFF);
    w_u32(packet, tag);
    table_tag = r_u32(ordering_table);
    result = (table_tag & 0xFF000000) | (packet & 0xFFFFFF);
    w_u32(ordering_table, result);
    return result;
}

uint32 sub_800E4370(uint32 ordering_table, uint32 record_address)
{
    uint32 color, intensity, state, timer, delta, duration;
    uint32 index, packet, packet_color, tag, table_tag, result;

    /* original occurrences
     * s10a:0x800E4370
     * s10ar:0x800E4370
     */
    color = 0;
    if (r_u32(0x800AE0A8) != 0)
    {
        intensity = r_u32(record_address + 0x80);
        color = intensity | (intensity << 8) | (intensity << 16);
    }
    else
    {
        state = r_u32(record_address + 0x70);
        switch (state)
        {
        case 0:
            timer = r_u32(record_address + 0x74);
            delta = r_u32(0x800AE0A4);
            timer -= delta;
            w_u32(record_address + 0x74, timer);
            if ((sint32)timer <= 0)
            {
                w_u32(record_address + 0x74, 0x10);
                state = r_u32(record_address + 0x70);
                w_u32(record_address + 0x80, 0);
                w_u32(record_address + 0x7C, 1);
                w_u32(record_address + 0x70, state + 1);
            }
            break;
        case 1:
            intensity = r_u32(record_address + 0x80);
            timer = r_u32(record_address + 0x74);
            intensity += 8;
            --timer;
            w_u32(record_address + 0x74, timer);
            if ((sint32)intensity > 0x80)
                intensity = 0x80;
            timer = r_u32(record_address + 0x74);
            w_u32(record_address + 0x80, intensity);
            color = intensity | (intensity << 8) | (intensity << 16);
            if ((sint32)timer <= 0)
            {
                duration = r_u32(record_address + 0x78);
                state = r_u32(record_address + 0x70);
                w_u32(record_address + 0x74, duration << 1);
                w_u32(record_address + 0x70, state + 1);
            }
            break;
        case 2:
            color = 0x808080;
            timer = r_u32(record_address + 0x74);
            delta = r_u32(0x800AE0A4);
            timer -= delta;
            w_u32(record_address + 0x74, timer);
            if ((sint32)timer <= 0)
            {
                w_u32(record_address + 0x74, 0x10);
                state = r_u32(record_address + 0x70);
                w_u32(record_address + 0x80, 0x80);
                w_u32(record_address + 0x70, state + 1);
            }
            break;
        case 3:
            intensity = r_u32(record_address + 0x80);
            timer = r_u32(record_address + 0x74);
            intensity -= 8;
            --timer;
            w_u32(record_address + 0x74, timer);
            if ((sint32)intensity < 0)
                intensity = 0;
            timer = r_u32(record_address + 0x74);
            w_u32(record_address + 0x80, intensity);
            color = intensity | (intensity << 8) | (intensity << 16);
            if ((sint32)timer <= 0)
            {
                state = r_u32(record_address + 0x70);
                w_u32(record_address + 0x7C, 0);
                w_u32(record_address + 0x70, state + 1);
            }
            break;
        default:
            break;
        }
    }
    result = r_u32(record_address + 0x7C);
    if (result == 0)
        return result;
    index = r_u32(0x800AE0A0);
    packet = record_address + (((index << 3) - index) << 3);
    packet_color = r_u32(packet + 0xC);
    tag = r_u32(packet);
    color |= packet_color & 0xFF000000;
    w_u32(packet + 0xC, color);
    w_u32(packet + 0x28, color);
    table_tag = r_u32(ordering_table);
    tag = (tag & 0xFF000000) | (table_tag & 0xFFFFFF);
    w_u32(packet, tag);
    table_tag = r_u32(ordering_table);
    result = (table_tag & 0xFF000000) | (packet & 0xFFFFFF);
    w_u32(ordering_table, result);
    return result;
}

uint32 sub_800E2354(uint32 actor_address, uint32 incoming_result)
{
    uint32 block_address;

    /* original occurrences
     * d00a:0x800E2354
     * d00a:0x800E25A4
     * d00aa:0x800E1D00
     * d00aa:0x800E1F50
     * d01a:0x800D1C5C
     * d16e:0x800D34A0
     * ending:0x800CD43C
     * opening:0x800CE010
     * opening:0x800CE260
     * opening:0x800CEED8
     * s00a:0x800E138C
     * s00a:0x800E15DC
     * s00aa:0x800E0F18
     * s00aa:0x800E1168
     * s02a:0x800E4524
     * s02b:0x800E439C
     * s03a:0x800D6364
     * s03a:0x800D65B4
     * s03a:0x800D7450
     * s03b:0x800D47F8
     * s03b:0x800D4A48
     * s03b:0x800D56C0
     * s03c:0x800D9BA8
     * s03d:0x800DD748
     * s04b:0x800D356C
     * s04b:0x800D37BC
     * s04b:0x800D4658
     * s04br:0x800D356C
     * s04br:0x800D37BC
     * s04br:0x800D4658
     * s04c:0x800D0A20
     * s05a:0x800D2E78
     * s05a:0x800D30C8
     * s05a:0x800D3F64
     * s07b:0x800E5ADC
     * s07b:0x800E5D2C
     * s07b:0x800E6BC8
     * s07c:0x800D5FF8
     * s07c:0x800D6248
     * s07c:0x800D70E4
     * s08b:0x800E2430
     * s08b:0x800E2680
     * s08b:0x800E351C
     * s08br:0x800E2428
     * s08br:0x800E2678
     * s08br:0x800E3514
     * s08c:0x800D3350
     * s08cr:0x800D2CDC
     * s10a:0x800E461C
     * s10a:0x800E486C
     * s10a:0x800E5708
     * s10ar:0x800E461C
     * s10ar:0x800E486C
     * s10ar:0x800E5708
     * s11g:0x800D3130
     * s12a:0x800DC9B0
     * s15a:0x800D9C48
     * s16d:0x800E24F4
     * s20a:0x800CB61C
     * SLUS_005.94:0x80077940
     * SLUS_005.94:0x8007B0E0
     */
    block_address = r_u32(actor_address + 0x20);
    if (block_address != 0)
        return defer_heap2_block_free(block_address);
    return incoming_result;
}

uint32 sub_800D3754(uint32 actor_address)
{
    uint32 index, record_address, ordering_table, state;

    /* original occurrences
     * s04b:0x800D3754
     * s04br:0x800D3754
     */
    index = r_u32(0x800AE0A0);
    record_address = r_u32(actor_address + 0x20);
    ordering_table = r_u32(0x800B4358 + (index << 2));
    sub_800D32C0(ordering_table, record_address);
    state = r_u32(record_address + 0x70);
    if (state == 4)
        return request_actor_destruction(actor_address);
    return 4;
}

uint32 sub_800E4804(uint32 actor_address)
{
    uint32 index, record_address, ordering_table, state;

    /* original occurrences
     * s10a:0x800E4804
     * s10ar:0x800E4804
     */
    index = r_u32(0x800AE0A0);
    record_address = r_u32(actor_address + 0x20);
    ordering_table = r_u32(0x800B4358 + (index << 2));
    sub_800E4370(ordering_table, record_address);
    state = r_u32(record_address + 0x70);
    if (state == 4)
        return request_actor_destruction(actor_address);
    return 4;
}

uint32 sub_800D37EC(uint32 x, uint32 y, uint32 delay, uint32 duration, uint32 first_texture, uint32 second_texture)
{
    uint32 actor_address, record_address;

    /* original occurrences
     * s04b:0x800D37EC
     * s04br:0x800D37EC
     */
    actor_address = actor_new(3, 0x24);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800D3754, 0x800D37BC, 0x800E2698);
    record_address = allocate_heap2_block(0x84);
    w_u32(actor_address + 0x20, record_address);
    if (record_address == 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(record_address + 0x74, delay << 1);
    w_u32(record_address + 0x78, duration - 0x10);
    if ((first_texture & 0xFFFF0000) == 0)
    {
        first_texture = find_texture(first_texture);
        second_texture = find_texture(second_texture);
    }
    sub_800D30DC(record_address, x, y, first_texture, second_texture);
    return actor_address;
}

uint32 sub_800E489C(uint32 x, uint32 y, uint32 delay, uint32 duration, uint32 first_texture, uint32 second_texture)
{
    uint32 actor_address, record_address;

    /* original occurrences
     * s10a:0x800E489C
     * s10ar:0x800E489C
     */
    actor_address = actor_new(3, 0x24);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E4804, 0x800E486C, 0x800E75D0);
    record_address = allocate_heap2_block(0x84);
    w_u32(actor_address + 0x20, record_address);
    if (record_address == 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    w_u32(record_address + 0x74, delay << 1);
    w_u32(record_address + 0x78, duration - 0x10);
    if ((first_texture & 0xFFFF0000) == 0)
    {
        first_texture = find_texture(first_texture);
        second_texture = find_texture(second_texture);
    }
    sub_800E418C(record_address, x, y, first_texture, second_texture);
    return actor_address;
}

uint32 sub_800D3910(uint32 x, uint32 y, uint32 delay, uint32 duration, uint32 texture)
{
    /* original occurrences
     * s04b:0x800D3910
     * s04br:0x800D3910
     */
    return sub_800D37EC(x, y, delay, duration, texture, texture);
}

uint32 sub_800E49C0(uint32 x, uint32 y, uint32 delay, uint32 duration, uint32 texture)
{
    /* original occurrences
     * s10a:0x800E49C0
     * s10ar:0x800E49C0
     */
    return sub_800E489C(x, y, delay, duration, texture, texture);
}

uint32 sub_800DDB80(uint32 argument, uint32 context)
{
    uint32 actor_address;

    /* original occurrences
     * s02c:0x800DDB80
     * s02e:0x800DDB80
     */
    actor_address = actor_new(5, 0x14C);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800DD970, 0x800DDA24, 0x800E75D8);
    if ((sint32)sub_800DDA64(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800E2678(uint32 argument, uint32 context)
{
    uint32 actor_address;

    /* original occurrences
     * s10a:0x800E2678
     * s10ar:0x800E2678
     */
    actor_address = actor_new(5, 0x14C);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E2468, 0x800E251C, 0x800E758C);
    if ((sint32)sub_800E255C(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800DD404(uint32 first_packet, uint32 second_packet, uint32 count, uint32 texture, uint32 incoming_result)
{
    uint32 x, width, y, height, right, bottom, page, result;

    /* original occurrences
     * d00a:0x800DD404
     * d00aa:0x800DCDB0
     * d01a:0x800D21F8
     * opening:0x800CAB08
     * s00a:0x800DAA24
     * s00aa:0x800DA7E8
     * s02a:0x800DE56C
     * s02b:0x800DD894
     * s02c:0x800DD850
     * s02d:0x800DCF68
     * s02e:0x800DD850
     * s05a:0x800DFE90
     * s08b:0x800E3AB8
     * s08br:0x800E3AB0
     * s09a:0x800E0814
     * s10a:0x800E2348
     * s10ar:0x800E2348
     * s11b:0x800D0E6C
     * s11g:0x800D36CC
     * s16a:0x800CFA3C
     * s17a:0x800D3F0C
     * s17ar:0x800D3F0C
     * s19b:0x800D2F64
     * vr05:0x800D8A40
     */
    --count;
    if ((sint32)count < 0)
        return incoming_result;
    first_packet += 0xE;
    second_packet += 0xE;
    do
    {
        w_u8(first_packet - 0xB, 9);
        w_u8(first_packet - 7, 0x2E);
        w_u8(second_packet - 0xB, 9);
        w_u8(second_packet - 7, 0x2E);
        x = r_u8(texture + 8);
        width = r_u8(texture + 0xA);
        y = r_u8(texture + 9);
        height = r_u8(texture + 0xB);
        right = x + width;
        w_u8(first_packet - 1, y);
        w_u8(first_packet + 7, y);
        bottom = y + height;
        w_u8(first_packet - 2, x);
        w_u8(first_packet + 6, right);
        w_u8(first_packet + 0xE, x);
        w_u8(first_packet + 0xF, bottom);
        w_u8(first_packet + 0x16, right);
        w_u8(first_packet + 0x17, bottom);
        page = r_u16(texture + 4);
        w_u16(first_packet + 8, page);
        result = r_u16(texture + 6);
        w_u16(first_packet, result);
        x = r_u8(texture + 8);
        width = r_u8(texture + 0xA);
        y = r_u8(texture + 9);
        height = r_u8(texture + 0xB);
        right = x + width;
        w_u8(second_packet - 1, y);
        w_u8(second_packet + 7, y);
        bottom = y + height;
        w_u8(second_packet - 2, x);
        w_u8(second_packet + 6, right);
        w_u8(second_packet + 0xE, x);
        w_u8(second_packet + 0xF, bottom);
        w_u8(second_packet + 0x16, right);
        w_u8(second_packet + 0x17, bottom);
        page = r_u16(texture + 4);
        --count;
        w_u16(second_packet + 8, page);
        result = r_u16(texture + 6);
        first_packet += 0x28;
        w_u16(second_packet, result);
        second_packet += 0x28;
    } while ((sint32)count >= 0);
    return result;
}

uint32 sub_800DDA64(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 value, primitive_address, hash, texture, first_packet, second_packet;
    uint32 a, b, c, d;

    /* original occurrences
     * s02c:0x800DDA64
     * s02e:0x800DDA64
     */
    value = r_u32(0x800AE130);
    w_u32(actor_address + 0x20, value);
    sub_800DD6F8(actor_address + 0x28, 8, context);
    primitive_address = graphics_new_primitive(0x12, 8, 0, actor_address + 0x28, 0);
    if (primitive_address != 0)
    {
        graphics_queue_primitive(primitive_address);
        value = r_u32(0x800AE130);
        w_u16(primitive_address + 0x28, value);
    }
    w_u32(actor_address + 0x24, primitive_address);
    if (primitive_address == 0)
        return 0xFFFFFFFF;
    hash = string_code(0x800E75D0);
    texture = find_texture(hash);
    if (texture == 0)
        return 0xFFFFFFFF;
    first_packet = r_u32(primitive_address + 0x40);
    second_packet = r_u32(primitive_address + 0x44);
    sub_800DD404(first_packet, second_packet, 8, texture, texture);
    a = r_u32(argument);
    b = r_u32(argument + 4);
    c = r_u32(argument + 8);
    d = r_u32(argument + 0xC);
    w_u32(actor_address + 0x128, a);
    w_u32(actor_address + 0x12C, b);
    w_u32(actor_address + 0x130, c);
    w_u32(actor_address + 0x134, d);
    a = r_u32(argument + 0x10);
    b = r_u32(argument + 0x14);
    c = r_u32(argument + 0x18);
    d = r_u32(argument + 0x1C);
    w_u32(actor_address + 0x138, a);
    w_u32(actor_address + 0x13C, b);
    w_u32(actor_address + 0x140, c);
    w_u32(actor_address + 0x144, d);
    w_u32(actor_address + 0x148, 0x40);
    return 0;
}

uint32 sub_800E255C(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 value, primitive_address, hash, texture, first_packet, second_packet;
    uint32 a, b, c, d;

    /* original occurrences
     * s10a:0x800E255C
     * s10ar:0x800E255C
     */
    value = r_u32(0x800AE130);
    w_u32(actor_address + 0x20, value);
    sub_800E21F0(actor_address + 0x28, 8, context);
    primitive_address = graphics_new_primitive(0x12, 8, 0, actor_address + 0x28, 0);
    if (primitive_address != 0)
    {
        graphics_queue_primitive(primitive_address);
        value = r_u32(0x800AE130);
        w_u16(primitive_address + 0x28, value);
    }
    w_u32(actor_address + 0x24, primitive_address);
    if (primitive_address == 0)
        return 0xFFFFFFFF;
    hash = string_code(0x800E7584);
    texture = find_texture(hash);
    if (texture == 0)
        return 0xFFFFFFFF;
    first_packet = r_u32(primitive_address + 0x40);
    second_packet = r_u32(primitive_address + 0x44);
    sub_800DD404(first_packet, second_packet, 8, texture, texture);
    a = r_u32(argument);
    b = r_u32(argument + 4);
    c = r_u32(argument + 8);
    d = r_u32(argument + 0xC);
    w_u32(actor_address + 0x128, a);
    w_u32(actor_address + 0x12C, b);
    w_u32(actor_address + 0x130, c);
    w_u32(actor_address + 0x134, d);
    a = r_u32(argument + 0x10);
    b = r_u32(argument + 0x14);
    c = r_u32(argument + 0x18);
    d = r_u32(argument + 0x1C);
    w_u32(actor_address + 0x138, a);
    w_u32(actor_address + 0x13C, b);
    w_u32(actor_address + 0x140, c);
    w_u32(actor_address + 0x144, d);
    w_u32(actor_address + 0x148, 0x40);
    return 0;
}

uint32 sub_800DF420(uint32 first_packet, uint32 second_packet, uint32 count, uint32 texture, uint32 incoming_result)
{
    uint32 x, width, y, height, right, bottom, page, result;

    /* original occurrences
     * s08b:0x800DF420
     * s08br:0x800DF418
     */
    --count;
    if ((sint32)count < 0)
        return incoming_result;
    first_packet += 0xE;
    second_packet += 0xE;
    do
    {
        w_u8(first_packet - 0xB, 9);
        w_u8(first_packet - 7, 0x2C);
        w_u8(second_packet - 0xB, 9);
        w_u8(second_packet - 7, 0x2C);
        x = r_u8(texture + 8);
        width = r_u8(texture + 0xA);
        y = r_u8(texture + 9);
        height = r_u8(texture + 0xB);
        right = x + width;
        w_u8(first_packet - 1, y);
        w_u8(first_packet + 7, y);
        bottom = y + height;
        w_u8(first_packet - 2, x);
        w_u8(first_packet + 6, right);
        w_u8(first_packet + 0xE, x);
        w_u8(first_packet + 0xF, bottom);
        w_u8(first_packet + 0x16, right);
        w_u8(first_packet + 0x17, bottom);
        page = r_u16(texture + 4);
        w_u16(first_packet + 8, page);
        result = r_u16(texture + 6);
        w_u16(first_packet, result);
        x = r_u8(texture + 8);
        width = r_u8(texture + 0xA);
        y = r_u8(texture + 9);
        height = r_u8(texture + 0xB);
        right = x + width;
        w_u8(second_packet - 1, y);
        w_u8(second_packet + 7, y);
        bottom = y + height;
        w_u8(second_packet - 2, x);
        w_u8(second_packet + 6, right);
        w_u8(second_packet + 0xE, x);
        w_u8(second_packet + 0xF, bottom);
        w_u8(second_packet + 0x16, right);
        w_u8(second_packet + 0x17, bottom);
        page = r_u16(texture + 4);
        --count;
        w_u16(second_packet + 8, page);
        result = r_u16(texture + 6);
        first_packet += 0x28;
        w_u16(second_packet, result);
        second_packet += 0x28;
    } while ((sint32)count >= 0);
    return result;
}

uint32 sub_800DB6A4(uint32 argument, uint32 context)
{
    uint32 actor_address;

    /* original occurrences
     * s02c:0x800DB6A4
     * s02e:0x800DB6A4
     */
    actor_address = actor_new(4, 0xC8);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800DB0A4, 0x800DB410, 0x800E7570);
    if ((sint32)sub_800DB594(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800DB594(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 parameter, first, second, result;

    /* original occurrences
     * s02c:0x800DB594
     * s02e:0x800DB594
     */
    w_u32(actor_address + 0xC4, 0);
    w_u32(actor_address + 0x24, argument);
    w_u32(actor_address + 0x20, context);
    w_u32(0x800AE130, context);
    parameter = gcl_get_option(0x62);
    if (parameter != 0)
    {
        w_u32(actor_address + 0xB0, 1);
        sub_800DAC2C(parameter, actor_address + 0xB4);
    }
    else
        w_u32(actor_address + 0xB0, 0);
    parameter = gcl_get_option(0x72);
    if (parameter != 0)
        result = gcl_parameter_to_int(parameter);
    else
        result = 0;
    w_u32(actor_address + 0xAC, result);
    parameter = gcl_get_option(0x73);
    if (parameter != 0)
        sub_800DAC2C(parameter, actor_address + 0x78);
    else
    {
        /* retain the paired word loads and stores */
        (void)r_u32(0x800ADAF4);
        first = r_u32(0x800ADAF4);
        (void)r_u32(0x800ADAF8);
        second = r_u32(0x800ADAF8);
        w_u32(actor_address + 0x78, first);
        w_u32(actor_address + 0x78, first);
        w_u32(actor_address + 0x7C, second);
        w_u32(actor_address + 0x7C, second);
    }
    result = sub_800DB478(actor_address);
    if ((sint32)result < 0)
        return 0xFFFFFFFF;
    w_u32(actor_address + 0xA8, 0);
    w_u32(actor_address + 0xA4, 0);
    w_u32(actor_address + 0x8C, 0);
    w_u32(actor_address + 0x88, 0);
    w_u32(actor_address + 0x84, 0);
    w_u32(actor_address + 0x80, 0);
    return 0;
}

uint32 sub_800D816C(uint32 packet, uint32 count, uint32 texture, uint32 incoming_result)
{
    uint32 x, width, y, height, right, bottom, page, clut;

    /* original occurrences
     * s00a:0x800D816C
     * s00aa:0x800D7F30
     * s02a:0x800DB2BC
     * s02b:0x800DB4F8
     * s02c:0x800DAC84
     * s02d:0x800DAD3C
     * s02e:0x800DAC84
     * vr01:0x800D6E04
     * vr02:0x800D6E04
     * vr03:0x800D6E04
     * vr04:0x800D6E04
     * vr05:0x800D6E14
     * vr06:0x800D7D50
     * vr07:0x800D6E04
     * vr08:0x800D6E04
     * vr09:0x800D9580
     * vr10:0x800DBD10
     */
    --count;
    if ((sint32)count < 0)
        return incoming_result;
    packet += 0x16;
    do
    {
        w_u8(packet - 0x13, 9);
        w_u8(packet - 0xF, 0x2E);
        w_u8(packet - 0x12, 0);
        w_u8(packet - 0x11, 0);
        w_u8(packet - 0x10, 0);
        x = r_u8(texture + 8);
        width = r_u8(texture + 0xA);
        y = r_u8(texture + 9);
        height = r_u8(texture + 0xB);
        right = x + width;
        w_u8(packet - 9, y);
        w_u8(packet - 1, y);
        bottom = y + height;
        w_u8(packet - 0xA, x);
        w_u8(packet - 2, right);
        w_u8(packet + 6, x);
        w_u8(packet + 7, bottom);
        w_u8(packet + 0xE, right);
        w_u8(packet + 0xF, bottom);
        page = r_u16(texture + 4);
        --count;
        w_u16(packet, page);
        page = r_u16(packet);
        clut = r_u16(texture + 6);
        page |= 0x20;
        w_u16(packet - 8, clut);
        w_u16(packet, page);
        packet += 0x28;
    } while ((sint32)count >= 0);
    return page;
}

uint32 sub_800DB478(uint32 actor_address)
{
    uint32 hash, texture, index, primitive, value, packet, result;

    /* original occurrences
     * s02c:0x800DB478
     * s02e:0x800DB478
     */
    hash = string_code(0x800E7568);
    texture = find_texture(hash);
    if (texture == 0)
        return 0xFFFFFFFF;
    index = 0;
    do
    {
        primitive = graphics_new_primitive(0x412, 1, 0, actor_address + 0x58 + index * 8, actor_address + 0x38 + index * 8);
        if (primitive != 0)
        {
            graphics_queue_primitive(primitive);
            value = r_u32(0x800AE130);
            w_u16(primitive + 0x28, value);
        }
        w_u32(actor_address + 0x28 + index * 4, primitive);
        if (primitive == 0)
        {
            if (index != 0)
                sub_800D88B0(actor_address, index, primitive);
            return 0xFFFFFFFF;
        }
        ++index;
        packet = r_u32(primitive + 0x40);
        w_u16(primitive + 0x2E, 0x64);
        result = sub_800D816C(packet, 1, texture, 0x64);
        packet = r_u32(primitive + 0x44);
        sub_800D816C(packet, 1, texture, result);
    } while (index < 4);
    return 0;
}

uint32 sub_800D88B0(uint32 actor_address, uint32 index, uint32 incoming_result)
{
    uint32 primitive, result;

    /* original occurrences
     * s00a:0x800D88B0
     * s00aa:0x800D8674
     * s02a:0x800DBA00
     * s02b:0x800DBC3C
     * s02c:0x800DB3C8
     * s02d:0x800DB480
     * s02e:0x800DB3C8
     */
    primitive = r_u32(actor_address + 0x28 + (index << 2));
    if (primitive == 0)
        return incoming_result;
    result = sub_80018A6C(primitive);
    return sub_8001C65C(primitive, result);
}

uint32 sub_800E62A4(uint32 argument, uint32 context)
{
    uint32 actor_address;

    /* original occurrences
     * s10a:0x800E62A4
     * s10ar:0x800E62A4
     */
    actor_address = actor_new(5, 0x48);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E6074, 0x800E6218, 0x800E7620);
    if ((sint32)sub_800E6220(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800E6220(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 value;

    /* original occurrences
     * s10a:0x800E6220
     * s10ar:0x800E6220
     */
    w_u32(actor_address + 0x24, argument);
    w_u32(actor_address + 0x20, context);
    sub_800E31F4(0x70, actor_address + 0x2C);
    value = sub_800E30E4(0x72);
    w_u16(actor_address + 0x34, value);
    value = sub_800E30E4(0x6E);
    w_u16(actor_address + 0x36, value);
    value = sub_800E30E4(0x74);
    w_u16(actor_address + 0x38, value);
    value = sub_800E30E4(0x69);
    w_u16(actor_address + 0x3A, value);
    value = sub_800E30E4(0x63);
    w_u16(actor_address + 0x3C, value);
    value = sub_800E30E4(0x73);
    w_u32(actor_address + 0x28, value);
    return 0;
}

uint32 sub_800E6074(uint32 actor_address)
{
    uint32 message_id, context, delta, selection, value, countdown, result, mode;
    sint32 effect, range;

    /* original occurrences
     * s10a:0x800E6074
     * s10ar:0x800E6074
     */
    message_id = r_u16(actor_address + 0x24);
    context = r_u32(actor_address + 0x20);
    delta = r_u32(0x800AE0A4);
    w_u32(0x800AE130, context);
    selection = sub_800E3224(message_id, 4, 0x800C5FA0);
    sub_800E32D4();
    if (selection == 0)
        w_u32(actor_address + 0x28, 0);
    else if (selection == 1)
    {
        value = r_u16(actor_address + 0x3C);
        w_u32(actor_address + 0x28, 1);
        w_u32(actor_address + 0x40, 0);
        w_u16(actor_address + 0x3E, value);
    }
    value = r_u32(actor_address + 0x28);
    if (value == 0)
        return value;
    countdown = r_u32(actor_address + 0x40);
    result = countdown - delta;
    if ((sint32)countdown <= 0)
    {
        mode = r_s16(actor_address + 0x38);
        switch (mode)
        {
        case 1:
            effect = r_s16(actor_address + 0x36);
            sub_80034898(actor_address + 0x2C, effect, 0);
            break;
        case 2:
            effect = r_s16(actor_address + 0x36);
            sub_80034898(actor_address + 0x2C, effect, 3);
            break;
        case 3:
            effect = r_s16(actor_address + 0x36);
            sub_80034898(actor_address + 0x2C, effect, 2);
            break;
        case 4:
            effect = r_s16(actor_address + 0x36);
            sub_80034898(actor_address + 0x2C, effect, 1);
            break;
        default:
            effect = r_s16(actor_address + 0x36);
            range = r_s16(actor_address + 0x34);
            sub_80034AA0(actor_address + 0x2C, effect, range);
            break;
        }
        value = r_s16(actor_address + 0x3C);
        if ((sint32)value >= 0)
        {
            value = r_u16(actor_address + 0x3E);
            --value;
            w_u16(actor_address + 0x3E, value);
            result = value << 16;
            if (result == 0)
            {
                w_u32(actor_address + 0x28, 0);
                return result;
            }
        }
        value = r_s16(actor_address + 0x3A);
        value <<= 1;
        w_u32(actor_address + 0x40, value);
        value = r_u32(actor_address + 0x40);
        result = value - delta;
    }
    w_u32(actor_address + 0x40, result);
    return result;
}

uint32 sub_800D9AFC(uint32 argument, uint32 context)
{
    uint32 actor_address;

    /* original occurrences
     * vr01:0x800D9AFC
     * vr02:0x800D9AFC
     * vr03:0x800D9AFC
     * vr04:0x800D9AFC
     * vr07:0x800D9AFC
     * vr08:0x800D9AFC
     */
    actor_address = actor_new(1, 0x48);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800D9868, 0x800D993C, 0x800E3874);
    if ((sint32)sub_800D9988(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800E5F18(uint32 argument, uint32 context)
{
    uint32 actor_address;

    /* original occurrences
     * s02c:0x800E5F18
     * s02e:0x800E5F18
     */
    actor_address = actor_new(5, 0x34);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E5D1C, 0x800E5D94, 0x800E76EC);
    if ((sint32)sub_800E5E48(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D551C(uint32 argument, uint32 context)
{
    uint32 actor_address;

    /* original occurrences
     * s04b:0x800D551C
     * s04br:0x800D551C
     */
    actor_address = actor_new(5, 0x34);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800D5320, 0x800D5398, 0x800E26D8);
    if ((sint32)sub_800D544C(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800E66BC(uint32 argument, uint32 context)
{
    uint32 actor_address;

    /* original occurrences
     * s10a:0x800E66BC
     * s10ar:0x800E66BC
     */
    actor_address = actor_new(5, 0x34);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E64C0, 0x800E6538, 0x800E762C);
    if ((sint32)sub_800E65EC(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800E3178(uint32 actor_address)
{
    uint32 duration, flags, state, holder, object_address, value, mode, destination;

    /* original occurrences
     * s00a:0x800E3178
     * s00aa:0x800E2D04
     * s01a:0x800E7024
     * s02a:0x800E4DE8
     * s02b:0x800E4C60
     * s02c:0x800E5B94
     * s02d:0x800E45FC
     * s02e:0x800E5B94
     * s03a:0x800D7DBC
     * s03d:0x800DE0B4
     * s03e:0x800CE6C4
     * s04a:0x800DC6E0
     * s04b:0x800D5198
     * s04br:0x800D5198
     * s04c:0x800D1BA4
     * s06a:0x800E45B4
     * s07a:0x800E5774
     * s07b:0x800E7534
     * s08b:0x800E4030
     * s08br:0x800E4028
     * s08c:0x800D3CBC
     * s08cr:0x800D3004
     * s10a:0x800E6338
     * s10ar:0x800E6338
     * s11a:0x800DA5CC
     * s11b:0x800D13E4
     * s11c:0x800D48DC
     * s11e:0x800E136C
     * s11g:0x800D3C44
     * s11h:0x800CF38C
     * s11i:0x800D7054
     * s12a:0x800DCCD8
     * s12b:0x800DBC70
     * s12c:0x800DBBD0
     * s13a:0x800E3DD4
     * s15a:0x800DA5B4
     * s15b:0x800CE6BC
     * s15c:0x800E4D08
     * s16d:0x800E2E60
     * s19a:0x800E12C0
     * s19b:0x800DFE5C
     */
    duration = r_u32(actor_address + 0x30);
    sub_8001791C(0x800B416C, actor_address + 0x20, actor_address + 0x28, duration);
    flags = r_u32(0x800ADB44);
    w_u32(0x800ADB44, flags | 0x40);
    state = r_u32(0x800AE1D0);
    holder = r_u32(0x800AE1A0);
    w_u32(0x800AE1D0, state | 0x4000000);
    if (holder != 0)
    {
        object_address = r_u32(holder);
        value = r_u32(object_address + 0x28);
        w_u32(object_address + 0x28, value & 0xFFFFFF7F);
    }
    mode = r_u32(actor_address + 0x34);
    if (mode != 1)
        return 1;
    value = r_u8(0x800B2D42);
    if (value != 0)
    {
        destination = r_u32(actor_address + 0x38);
        w_u32(destination, 0);
    }
    w_u16(0x800B2D40, 0);
    w_u16(0x800B2D42, 0);
    w_u16(0x800B2D44, 0);
    w_u16(0x800B2D46, 0);
    w_u16(0x800B2D48, 0xFFFFFFFF);
    w_u16(0x800B2D4A, 0);
    return 0xFFFFFFFF;
}

uint32 sub_800E326C(uint32 actor_address)
{
    uint32 destination;

    /* original occurrences
     * s00a:0x800E326C
     * s00aa:0x800E2DF8
     * s01a:0x800E7118
     * s02a:0x800E4EDC
     * s02b:0x800E4D54
     * s02c:0x800E5C88
     * s02d:0x800E46F0
     * s02e:0x800E5C88
     * s03a:0x800D7EB0
     * s03d:0x800DE1A8
     * s03e:0x800CE7B8
     * s04a:0x800DC7D4
     * s04b:0x800D528C
     * s04br:0x800D528C
     * s04c:0x800D1C98
     * s06a:0x800E46A8
     * s07a:0x800E5868
     * s07b:0x800E7628
     * s08b:0x800E4124
     * s08br:0x800E411C
     * s08c:0x800D3DB0
     * s08cr:0x800D30F8
     * s10a:0x800E642C
     * s10ar:0x800E642C
     * s11a:0x800DA6C0
     * s11b:0x800D14D8
     * s11c:0x800D49D0
     * s11e:0x800E1460
     * s11g:0x800D3D38
     * s11h:0x800CF480
     * s11i:0x800D7148
     * s12a:0x800DCDCC
     * s12b:0x800DBD64
     * s12c:0x800DBCC4
     * s13a:0x800E3EC8
     * s15a:0x800DA6A8
     * s15b:0x800CE7B0
     * s15c:0x800E4DFC
     * s16d:0x800E2F54
     * s19a:0x800E13B4
     * s19b:0x800DFF50
     */
    destination = r_u32(actor_address + 0x3C);
    w_u32(destination, 1);
    return 1;
}

uint32 sub_800E5C98(uint32 actor_address)
{
    uint32 parameter, value;

    /* original occurrences
     * s02c:0x800E5C98
     * s02e:0x800E5C98
     */
    parameter = gcl_get_option(0x63);
    if (parameter == 0)
        return 0xFFFFFFFF;
    parameter = gcl_next_parameter();
    gcl_parameter_to_vector(parameter, actor_address + 0x20);
    parameter = gcl_next_parameter();
    gcl_parameter_to_vector(parameter, actor_address + 0x28);
    value = gcl_option_integer_or(0x61, 0x140);
    w_u32(actor_address + 0x30, value);
    value = sub_800DF0D8(0x6D);
    w_u32(actor_address + 0x34, value);
    return 0;
}

uint32 sub_800D529C(uint32 actor_address)
{
    uint32 parameter, value;

    /* original occurrences
     * s04b:0x800D529C
     * s04br:0x800D529C
     */
    parameter = gcl_get_option(0x63);
    if (parameter == 0)
        return 0xFFFFFFFF;
    parameter = gcl_next_parameter();
    gcl_parameter_to_vector(parameter, actor_address + 0x20);
    parameter = gcl_next_parameter();
    gcl_parameter_to_vector(parameter, actor_address + 0x28);
    value = gcl_option_integer_or(0x61, 0x140);
    w_u32(actor_address + 0x30, value);
    value = sub_800D1E1C(0x6D);
    w_u32(actor_address + 0x34, value);
    return 0;
}

uint32 sub_800E643C(uint32 actor_address)
{
    uint32 parameter, value;

    /* original occurrences
     * s10a:0x800E643C
     * s10ar:0x800E643C
     */
    parameter = gcl_get_option(0x63);
    if (parameter == 0)
        return 0xFFFFFFFF;
    parameter = gcl_next_parameter();
    gcl_parameter_to_vector(parameter, actor_address + 0x20);
    parameter = gcl_next_parameter();
    gcl_parameter_to_vector(parameter, actor_address + 0x28);
    value = gcl_option_integer_or(0x61, 0x140);
    w_u32(actor_address + 0x30, value);
    value = sub_800E30E4(0x6D);
    w_u32(actor_address + 0x34, value);
    return 0;
}

uint32 sub_800E5E48(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 value, child;

    /* original occurrences
     * s02c:0x800E5E48
     * s02e:0x800E5E48
     */
    (void)context;
    w_u32(actor_address + 0x20, argument);
    w_u32(actor_address + 0x28, 1);
    value = sub_800DF0D8(0x74);
    w_u32(actor_address + 0x2C, value);
    value = sub_800DF0D8(0x65);
    w_u32(actor_address + 0x30, value);
    child = actor_new(2, 0x40);
    w_u32(actor_address + 0x24, child);
    if (child == 0)
        return 0xFFFFFFFF;
    actor_set_named(child, 0x800E5B94, 0x800E5C88, 0x800E76EC);
    sub_800E5C98(child);
    w_u32(child + 0x38, actor_address + 0x2C);
    w_u32(child + 0x3C, actor_address + 0x28);
    w_u32(actor_address + 0x28, 0);
    return 0;
}

uint32 sub_800D544C(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 value, child;

    /* original occurrences
     * s04b:0x800D544C
     * s04br:0x800D544C
     */
    (void)context;
    w_u32(actor_address + 0x20, argument);
    w_u32(actor_address + 0x28, 1);
    value = sub_800D1E1C(0x74);
    w_u32(actor_address + 0x2C, value);
    value = sub_800D1E1C(0x65);
    w_u32(actor_address + 0x30, value);
    child = actor_new(2, 0x40);
    w_u32(actor_address + 0x24, child);
    if (child == 0)
        return 0xFFFFFFFF;
    actor_set_named(child, 0x800D5198, 0x800D528C, 0x800E26D8);
    sub_800D529C(child);
    w_u32(child + 0x38, actor_address + 0x2C);
    w_u32(child + 0x3C, actor_address + 0x28);
    w_u32(actor_address + 0x28, 0);
    return 0;
}

uint32 sub_800E65EC(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 value, child;

    /* original occurrences
     * s10a:0x800E65EC
     * s10ar:0x800E65EC
     */
    (void)context;
    w_u32(actor_address + 0x20, argument);
    w_u32(actor_address + 0x28, 1);
    value = sub_800E30E4(0x74);
    w_u32(actor_address + 0x2C, value);
    value = sub_800E30E4(0x65);
    w_u32(actor_address + 0x30, value);
    child = actor_new(2, 0x40);
    w_u32(actor_address + 0x24, child);
    if (child == 0)
        return 0xFFFFFFFF;
    actor_set_named(child, 0x800E6338, 0x800E642C, 0x800E762C);
    sub_800E643C(child);
    w_u32(child + 0x38, actor_address + 0x2C);
    w_u32(child + 0x3C, actor_address + 0x28);
    w_u32(actor_address + 0x28, 0);
    return 0;
}

uint32 sub_800E5D94(uint32 actor_address)
{
    uint32 owned, child, flags, state, holder, object_address, value, result;

    /* original occurrences
     * s02c:0x800E5D94
     * s02e:0x800E5D94
     */
    owned = r_u32(actor_address + 0x28);
    if (owned == 0)
    {
        child = r_u32(actor_address + 0x24);
        sub_80015350(child);
    }
    flags = r_u32(0x800ADB44);
    flags &= 0xFFFFFFBF;
    state = r_u32(0x800AE1D0);
    w_u32(0x800ADB44, flags);
    holder = r_u32(0x800AE1A0);
    w_u32(0x800AE1D0, state & 0xFBFFFFFF);
    result = state & 0x4000;
    if (holder != 0)
    {
        object_address = r_u32(holder);
        if (result != 0)
        {
            result = r_u32(object_address + 0x28);
            result |= 0x80;
            w_u32(object_address + 0x28, result);
        }
        else
        {
            value = r_u32(object_address + 0x28);
            w_u32(object_address + 0x28, value & 0xFFFFFF7F);
            result = object_address;
        }
    }
    return result;
}

uint32 sub_800D5398(uint32 actor_address)
{
    uint32 owned, child, flags, state, holder, object_address, value, result;

    /* original occurrences
     * s04b:0x800D5398
     * s04br:0x800D5398
     */
    owned = r_u32(actor_address + 0x28);
    if (owned == 0)
    {
        child = r_u32(actor_address + 0x24);
        sub_80015350(child);
    }
    flags = r_u32(0x800ADB44);
    flags &= 0xFFFFFFBF;
    state = r_u32(0x800AE1D0);
    w_u32(0x800ADB44, flags);
    holder = r_u32(0x800AE1A0);
    w_u32(0x800AE1D0, state & 0xFBFFFFFF);
    result = state & 0x4000;
    if (holder != 0)
    {
        object_address = r_u32(holder);
        if (result != 0)
        {
            result = r_u32(object_address + 0x28);
            result |= 0x80;
            w_u32(object_address + 0x28, result);
        }
        else
        {
            value = r_u32(object_address + 0x28);
            w_u32(object_address + 0x28, value & 0xFFFFFF7F);
            result = object_address;
        }
    }
    return result;
}

uint32 sub_800E6538(uint32 actor_address)
{
    uint32 owned, child, flags, state, holder, object_address, value, result;

    /* original occurrences
     * s10a:0x800E6538
     * s10ar:0x800E6538
     */
    owned = r_u32(actor_address + 0x28);
    if (owned == 0)
    {
        child = r_u32(actor_address + 0x24);
        sub_80015350(child);
    }
    flags = r_u32(0x800ADB44);
    flags &= 0xFFFFFFBF;
    state = r_u32(0x800AE1D0);
    w_u32(0x800ADB44, flags);
    holder = r_u32(0x800AE1A0);
    w_u32(0x800AE1D0, state & 0xFBFFFFFF);
    result = state & 0x4000;
    if (holder != 0)
    {
        object_address = r_u32(holder);
        if (result != 0)
        {
            result = r_u32(object_address + 0x28);
            result |= 0x80;
            w_u32(object_address + 0x28, result);
        }
        else
        {
            value = r_u32(object_address + 0x28);
            w_u32(object_address + 0x28, value & 0xFFFFFF7F);
            result = object_address;
        }
    }
    return result;
}

uint32 sub_800E5D1C(uint32 actor_address)
{
    uint32 message_id, selection, result, procedure;

    /* original occurrences
     * s02c:0x800E5D1C
     * s02e:0x800E5D1C
     */
    message_id = r_u16(actor_address + 0x20);
    selection = sub_800DF218(message_id, 1, 0x800C5E94);
    if (selection == 0)
        w_u32(actor_address + 0x2C, 0xFFFFFFFF);
    result = r_u32(actor_address + 0x2C);
    --result;
    w_u32(actor_address + 0x2C, result);
    if ((sint32)result < 0)
    {
        procedure = r_u32(actor_address + 0x30);
        if (procedure != 0)
            gcl_exec_procedure_ref(procedure, xport_guest_ref(0));
        return request_actor_destruction(actor_address);
    }
    return result;
}

uint32 sub_800D5320(uint32 actor_address)
{
    uint32 message_id, selection, result, procedure;

    /* original occurrences
     * s04b:0x800D5320
     * s04br:0x800D5320
     */
    message_id = r_u16(actor_address + 0x20);
    selection = sub_800D1F5C(message_id, 1, 0x800C5D64);
    if (selection == 0)
        w_u32(actor_address + 0x2C, 0xFFFFFFFF);
    result = r_u32(actor_address + 0x2C);
    --result;
    w_u32(actor_address + 0x2C, result);
    if ((sint32)result < 0)
    {
        procedure = r_u32(actor_address + 0x30);
        if (procedure != 0)
            gcl_exec_procedure_ref(procedure, xport_guest_ref(0));
        return request_actor_destruction(actor_address);
    }
    return result;
}

uint32 sub_800E64C0(uint32 actor_address)
{
    uint32 message_id, selection, result, procedure;

    /* original occurrences
     * s10a:0x800E64C0
     * s10ar:0x800E64C0
     */
    message_id = r_u16(actor_address + 0x20);
    selection = sub_800E3224(message_id, 1, 0x800C5FA4);
    if (selection == 0)
        w_u32(actor_address + 0x2C, 0xFFFFFFFF);
    result = r_u32(actor_address + 0x2C);
    --result;
    w_u32(actor_address + 0x2C, result);
    if ((sint32)result < 0)
    {
        procedure = r_u32(actor_address + 0x30);
        if (procedure != 0)
            gcl_exec_procedure_ref(procedure, xport_guest_ref(0));
        return request_actor_destruction(actor_address);
    }
    return result;
}

uint32 sub_800DD9B4(uint32 actor_address, uint32 incoming_result)
{
    uint32 primitive, result;

    /* original occurrences
     * s02a:0x800DD9B4
     * s02b:0x800DCCDC
     */
    result = release_character_object(actor_address + 0x20, incoming_result);
    primitive = r_u32(actor_address + 0x144);
    if (primitive != 0)
    {
        result = sub_80018A6C(primitive);
        return sub_8001C65C(primitive, result);
    }
    return result;
}

uint32 sub_800355A8(uint32 packet, uint32 texture)
{
    uint32 x, width, y, height, right, bottom, page, result;

    /* original occurrences
     * s02a:0x800DD534
     * s02b:0x800DC85C
     * s09a:0x800DF030
     * s10a:0x800DF5B4
     * s10ar:0x800DF5B4
     * s12b:0x800D54E4
     * s12c:0x800D54D8
     * s15a:0x800CC314
     * s15c:0x800DBD98
     * s16a:0x800CC198
     * SLUS_005.94:0x800355A8
     * SLUS_005.94:0x80068D14
     */
    w_u8(packet + 3, 9);
    w_u8(packet + 7, 0x2E);
    x = r_u8(texture + 8);
    width = r_u8(texture + 0xA);
    y = r_u8(texture + 9);
    height = r_u8(texture + 0xB);
    right = x + width;
    w_u8(packet + 0xD, y);
    w_u8(packet + 0x15, y);
    bottom = y + height;
    w_u8(packet + 0xC, x);
    w_u8(packet + 0x14, right);
    w_u8(packet + 0x1C, x);
    w_u8(packet + 0x1D, bottom);
    w_u8(packet + 0x24, right);
    w_u8(packet + 0x25, bottom);
    page = r_u16(texture + 4);
    w_u16(packet + 0x16, page);
    result = r_u16(texture + 6);
    w_u16(packet + 0xE, result);
    return result;
}

uint32 sub_800E3654(uint32 argument, uint32 context)
{
    uint32 actor_address;

    /* original occurrences
     * s02c:0x800E3654
     * s02e:0x800E3654
     */
    actor_address = actor_new(5, 0x1C8);
    if (actor_address == 0)
        return 0;
    actor_set_named(actor_address, 0x800E2F64, 0x800E325C, 0x800E768C);
    if ((sint32)sub_800E3304(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800E2AA0(uint32 actor_address)
{
    /* original occurrences
     * s02b:0x800E2AA0
     * s02c:0x800E38EC
     * s02d:0x800E3004
     * s02e:0x800E38EC
     * s05a:0x800D20F8
     * s06a:0x800E23F4
     */
    return sub_8007254C(r_u32(actor_address + 0x10C), actor_address + 0x110);
}

uint32 sub_800E28F8(uint32 actor_address)
{
    /* original occurrences
     * s02b:0x800E28F8
     * s02c:0x800E3744
     * s02d:0x800E2E5C
     * s02e:0x800E3744
     * s05a:0x800D1F50
     * s06a:0x800E224C
     */
    sub_80072340(r_u32(actor_address + 0x10C), actor_address + 0x140);
    return sub_80072340(r_u32(actor_address + 0x10C), actor_address + 0x150);
}

uint32 sub_800E0E00(uint32 object_address)
{
    uint32 result;

    /* original occurrences
     * d00a:0x800E0E00
     * d00aa:0x800E07AC
     * s00a:0x800DF8F8
     * s00aa:0x800DF484
     * s02b:0x800E2D78
     * s02c:0x800E3BC4
     * s02d:0x800E32DC
     * s02e:0x800E3BC4
     * s04a:0x800DAE0C
     * s04b:0x800D2798
     * s04br:0x800D2798
     * s04c:0x800CF3BC
     * s05a:0x800D23D0
     * s06a:0x800E26CC
     * s08a:0x800D8A68
     * s08b:0x800E4B10
     * s08br:0x800E4B08
     * s11a:0x800D959C
     * s11c:0x800D08E0
     * s11g:0x800D153C
     * s11h:0x800CD130
     * s11i:0x800D6024
     * s14e:0x800DB2C4
     * s15a:0x800D85E4
     * s15b:0x800CD034
     * s15c:0x800E2F00
     * s17a:0x800D1A68
     * s17ar:0x800D1A68
     * s19a:0x800DFA04
     * s19b:0x800D4EB4
     */
    result = graphics_dequeue_object(object_address);
    result = graphics_release_auxiliary_buffer(object_address, result);
    return graphics_destroy_object(object_address, result);
}

uint32 sub_800E325C(uint32 actor_address)
{
    uint32 result;

    /* original occurrences
     * s02c:0x800E325C
     * s02e:0x800E325C
     */
    sub_800E2AA0(actor_address);
    result = sub_800E28F8(actor_address);
    sub_8002ECBC(r_u32(actor_address + 0x178), result);
    return sub_800E0E00(r_u32(actor_address + 0x28));
}

uint32 sub_800E289C(uint32 actor_address)
{
    /* original occurrences
     * s02b:0x800E289C
     * s02c:0x800E36E8
     * s02d:0x800E2E00
     * s02e:0x800E36E8
     * s05a:0x800D1EF4
     * s06a:0x800E21F0
     */
    sub_800722D4(r_u32(actor_address + 0x10C), actor_address + 0x140, 0x110);
    return sub_800722D4(r_u32(actor_address + 0x10C), actor_address + 0x150, 0x110);
}

uint32 sub_800E2950(uint32 actor_address)
{
    uint32 first, second, point, index, value;
    sint32 x, y, minimum_x, minimum_y, maximum_x, maximum_y;

    /* original occurrences
     * s02b:0x800E2950
     * s02c:0x800E379C
     * s02d:0x800E2EB4
     * s02e:0x800E379C
     * s05a:0x800D1FA8
     * s06a:0x800E22A4
     */
    first = r_u32(actor_address + 0x140);
    second = r_u32(actor_address + 0x144);
    w_u32(actor_address + 0x120, first);
    w_u32(actor_address + 0x124, second);
    first = r_u32(actor_address + 0x148);
    second = r_u32(actor_address + 0x14C);
    w_u32(actor_address + 0x128, first);
    w_u32(actor_address + 0x12C, second);
    first = r_u32(actor_address + 0x158);
    second = r_u32(actor_address + 0x15C);
    w_u32(actor_address + 0x130, first);
    w_u32(actor_address + 0x134, second);
    first = r_u32(actor_address + 0x150);
    second = r_u32(actor_address + 0x154);
    w_u32(actor_address + 0x138, first);
    w_u32(actor_address + 0x13C, second);
    maximum_x = -32000;
    maximum_y = -32000;
    minimum_x = 32000;
    minimum_y = 32000;
    w_u16(actor_address + 0x126, 0);
    w_u16(actor_address + 0x12E, 0);
    w_u16(actor_address + 0x136, 0x100);
    point = actor_address + 0x120;
    for (index = 0; index < 4; ++index)
    {
        x = r_s16(point);
        if (maximum_x < x)
            maximum_x = x;
        y = r_s16(point + 2);
        if (maximum_y < y)
            maximum_y = y;
        if (x < minimum_x)
            minimum_x = x;
        if (y < minimum_y)
            minimum_y = y;
        point += 8;
    }
    w_u16(actor_address + 0x110, minimum_x);
    w_u16(actor_address + 0x112, minimum_y);
    w_u16(actor_address + 0x118, maximum_x);
    w_u16(actor_address + 0x11A, maximum_y);
    value = r_u16(actor_address + 0x144);
    w_u16(actor_address + 0x114, value - 100);
    value = r_u16(actor_address + 0x144) + 100;
    w_u16(actor_address + 0x11C, value);
    return value;
}

uint32 sub_800E2A48(uint32 actor_address)
{
    /* original occurrences
     * s02b:0x800E2A48
     * s02c:0x800E3894
     * s02d:0x800E2FAC
     * s02e:0x800E3894
     * s05a:0x800D20A0
     * s06a:0x800E239C
     */
    return sub_800724FC(r_u32(actor_address + 0x10C), actor_address + 0x110);
}

uint32 sub_800E3A58(uint32 object_address, uint32 resource, uint32 flags)
{
    uint32 context, map, object;

    /* original occurrences
     * s02c:0x800E3A58
     * s02e:0x800E3A58
     */
    function_80016768(object_address, 0xE4);
    context = r_u32(0x800AE130);
    w_u32(object_address + 4, flags);
    w_u16(object_address + 0xC, context);
    map = sub_80033364(context);
    object = sub_800E3B5C(resource, r_u32(map + 0xC));
    w_u32(object_address, object);
    return object;
}

uint32 sub_800E3304(uint32 actor_address, uint32 argument, uint32 context)
{
    MATRIX matrix;
    uint16 first_point[4], second_point[4];
    uint32 map, value, parameter, hash, object, bounds, first, second, index, flag;
    sint32 half;

    /* original occurrences
     * s02c:0x800E3304
     * s02e:0x800E3304
     */
    w_u32(0x800AE130, context);
    w_u32(actor_address + 0x20, context);
    w_u32(actor_address + 0x24, argument);
    w_u32(actor_address + 0x198, 0);
    map = sub_80033364(context);
    value = r_u32(map + 8);
    w_u32(actor_address + 0x10C, value);
    sub_800DF1E8(0x70, actor_address + 0x160);
    sub_800DF1E8(0x64, actor_address + 0x170);
    value = sub_800DF0D8(0x61);
    w_u32(actor_address + 0x1AC, value);
    value = sub_800DF0D8(0x72);
    w_u32(actor_address + 0x1A0, value);
    value = gcl_option_integer_or(0x73, 20);
    w_u32(actor_address + 0x194, value);
    value = sub_800DF0D8(0x68);
    w_u32(actor_address + 0x190, value);
    value = sub_800DF0D8(0x6F);
    w_u32(actor_address + 0x1A8, value);
    parameter = gcl_get_option(0x65);
    if (parameter != 0)
    {
        parameter = gcl_next_parameter();
        value = gcl_parameter_to_int(parameter);
        w_u32(actor_address + 0x1BC, value);
        parameter = gcl_next_parameter();
        value = gcl_parameter_to_int(parameter);
        w_u32(actor_address + 0x1C0, value);
    }
    sub_8001C6F0(actor_address + 0x160, actor_address + 0x170);
    hash = sub_800DF144(0x6D) & 0xFFFF;
    if (hash == 0)
        return 0xFFFFFFFF;
    sub_800E3A58(actor_address + 0x28, hash, 0x57);
    object = r_u32(actor_address + 0x28);
    bounds = r_u32(object + 0x24);
    first = r_u32(bounds + 0x38);
    second = r_u32(bounds + 0x2C);
    w_u32(actor_address + 0x18C, first - second);
    value = r_u32(bounds + 0x28);
    first_point[0] = (uint16)value;
    value = r_u32(bounds + 0x2C);
    first_point[1] = (uint16)value;
    value = r_u32(bounds + 0x34);
    second_point[0] = (uint16)value;
    value = r_u32(bounds + 0x38);
    second_point[1] = (uint16)value;
    sub_8001C6F0(actor_address + 0x160, actor_address + 0x170);
    ReadRotMatrix(&matrix);
    value = (uint32)(sint32)matrix.m[2][2];
    memcpy((uint8 *)&matrix + 16, &value, sizeof(value));
    first_point[3] = 0;
    second_point[3] = 0;
    value = r_u16(bounds + 0x3C);
    second_point[2] = (uint16)value;
    first_point[2] = (uint16)value;
    sub_800DF308(actor_address + 0x140, xport_host_ref(&matrix), xport_host_ref(first_point), xport_host_ref(second_point));
    value = r_u16(bounds + 0x30);
    second_point[2] = (uint16)value;
    first_point[2] = (uint16)value;
    sub_800DF308(actor_address + 0x150, xport_host_ref(&matrix), xport_host_ref(first_point), xport_host_ref(second_point));
    for (index = 0; index < 3; ++index)
    {
        first = r_u32(bounds + 0x34 + index * 4);
        second = r_u32(bounds + 0x28 + index * 4);
        half = (sint32)(first + second);
        w_u16(actor_address + 0x1B0 + index * 2, half / 2);
    }
    transform_short_vectors(xport_guest_ref(actor_address + 0x1B0), xport_guest_ref(actor_address + 0x1B0), 1);
    first = r_u32(bounds + 0x34);
    second = r_u32(bounds + 0x28);
    half = (sint32)(first - second);
    w_u16(actor_address + 0x17C, half / 2);
    first = r_u32(bounds + 0x3C);
    second = r_u32(bounds + 0x30);
    w_u16(actor_address + 0x17E, 200);
    half = (sint32)(first - second);
    flag = r_u32(actor_address + 0x1AC);
    w_u16(actor_address + 0x180, half / 2 - 100);
    if (flag != 0)
    {
        first = r_u16(actor_address + 0x146);
        second = r_u16(actor_address + 0x14E);
        w_u16(actor_address + 0x146, first - 250);
        first = r_u16(actor_address + 0x156);
        w_u16(actor_address + 0x14E, second - 250);
        second = r_u16(actor_address + 0x15E);
        w_u16(actor_address + 0x156, first - 250);
        w_u16(actor_address + 0x15E, second - 250);
    }
    sub_800E2950(actor_address);
    sub_800E2A48(actor_address);
    sub_800E289C(actor_address);
    (void)r_u32(actor_address + 0x160);
    first = r_u32(actor_address + 0x160);
    (void)r_u32(actor_address + 0x164);
    second = r_u32(actor_address + 0x164);
    w_u32(actor_address + 0x168, first);
    w_u32(actor_address + 0x168, first);
    w_u32(actor_address + 0x16C, second);
    w_u32(actor_address + 0x16C, second);
    value = r_u32(actor_address + 0x190);
    w_u32(actor_address + 0x184, 0);
    w_u32(actor_address + 0x19C, 0);
    w_u32(actor_address + 0x1C4, 0);
    if (value == 0)
    {
        value = r_u32(actor_address + 0x18C);
        w_u32(actor_address + 0x190, value);
    }
    value = r_u32(actor_address + 0x1A8);
    if (value != 0)
    {
        value = r_u32(actor_address + 0x190);
        w_u32(actor_address + 0x188, value);
    }
    else
        w_u32(actor_address + 0x188, 0);
    sub_800E32A4(actor_address);
    object = r_u32(actor_address + 0x28);
    value = r_u32(actor_address + 0x1A0);
    w_u16(object + 0x98, value);
    return 0;
}

uint32 sub_800E3944(uint32 actor_address)
{
    uint32 position[2];
    uint16 delta[4];
    uint32 first, second, shift, value, result;

    /* original occurrences
     * s02c:0x800E3944
     * s02e:0x800E3944
     */
    (void)r_u32(actor_address + 0x160);
    first = r_u32(actor_address + 0x160);
    (void)r_u32(actor_address + 0x164);
    second = r_u32(actor_address + 0x164);
    shift = r_u32(actor_address + 0x188);
    position[0] = (first & 0xFFFF) | ((((first >> 16) + shift) & 0xFFFF) << 16);
    position[1] = second;
    subtract_short_vectors(xport_host_ref(position), xport_guest_ref(actor_address + 0x168), xport_host_ref(delta));
    w_u32(actor_address + 0x168, position[0]);
    w_u32(actor_address + 0x168, position[0]);
    w_u32(actor_address + 0x16C, position[1]);
    w_u32(actor_address + 0x16C, position[1]);
    value = r_u16(actor_address + 0x144);
    w_u16(actor_address + 0x144, value + delta[1]);
    value = r_u16(actor_address + 0x14C);
    w_u16(actor_address + 0x14C, value + delta[1]);
    value = r_u16(actor_address + 0x154);
    w_u16(actor_address + 0x154, value + delta[1]);
    value = r_u16(actor_address + 0x15C);
    shift = r_u32(actor_address + 0x188);
    w_u16(actor_address + 0x15C, value + delta[1]);
    if (shift - 751 < 499)
        result = r_s16(actor_address + 0x162) + 1250;
    else
        result = r_s16(actor_address + 0x162) + shift;
    w_u16(actor_address + 0x124, result);
    w_u16(actor_address + 0x12C, result);
    w_u16(actor_address + 0x134, result);
    w_u16(actor_address + 0x13C, result);
    w_u16(actor_address + 0x114, result);
    w_u16(actor_address + 0x11C, result);
    return result;
}

uint32 sub_800E2F64(uint32 actor_address)
{
    uint32 message, context, state, flag, value, result, target, step, timer;
    uint32 automatic_closed, reached, in_progress, procedure, span, offset;
    sint32 half;

    /* original occurrences
     * s02c:0x800E2F64
     * s02e:0x800E2F64
     */
    automatic_closed = 0;
    reached = 0;
    in_progress = 0;
    value = r_u16(actor_address + 0x24);
    context = r_u32(actor_address + 0x20);
    w_u32(0x800AE130, context);
    message = sub_800DF218(value, 2, 0x800C5E84);
    if (message == 0)
    {
        state = r_u32(actor_address + 0x1A8);
        if (state != 1)
        {
            if (state == 0)
                w_u32(actor_address + 0x1C4, 1);
            w_u32(actor_address + 0x1A8, 1);
            w_u32(actor_address + 0x1A4, 5);
            value = sub_80034AA0(actor_address + 0x1B0, 124, 2000);
            preserve_result(value);
        }
    }
    if (message == 1)
    {
        state = r_u32(actor_address + 0x1A8);
        if (state != 0)
        {
            if (state == 1)
                w_u32(actor_address + 0x1C4, state);
            w_u32(actor_address + 0x1A8, 0);
            w_u32(actor_address + 0x1A4, 5);
            value = sub_80034AA0(actor_address + 0x1B0, 124, 2000);
            preserve_result(value);
        }
    }
    flag = r_u32(actor_address + 0x1AC);
    if (flag != 0)
    {
        value = r_u32(0x800AE180);
        if (value == 3)
        {
            state = r_u32(actor_address + 0x1A8);
            if (state == 1)
            {
                w_u32(actor_address + 0x1A8, 0);
                w_u32(actor_address + 0x1C4, state);
                w_u32(actor_address + 0x1A4, 5);
                sub_80034AA0(actor_address + 0x1B0, 124, 2000);
                automatic_closed = 1;
            }
        }
        if (automatic_closed == 0)
        {
            value = r_u32(0x800AE180);
            if (value == 0)
            {
                state = r_u32(actor_address + 0x1A8);
                if (state == 0)
                {
                    w_u32(actor_address + 0x1A8, 1);
                    w_u32(actor_address + 0x1C4, 1);
                    w_u32(actor_address + 0x1A4, 5);
                    sub_80034AA0(actor_address + 0x1B0, 124, 2000);
                }
            }
        }
    }
    value = r_u32(actor_address + 0x1A4);
    if (value != 0)
        w_u32(actor_address + 0x1A4, value - 1);
    else
    {
        state = r_u32(actor_address + 0x1A8);
        if (state == 0)
        {
            value = r_u32(actor_address + 0x188);
            step = r_u32(actor_address + 0x194);
            result = sub_800279B8(value, 0, step);
            w_u32(actor_address + 0x188, result);
            reached = result == 0;
            in_progress = result != 0;
        }
        else if (state == 1)
        {
            value = r_u32(actor_address + 0x188);
            target = r_u32(actor_address + 0x190);
            step = r_u32(actor_address + 0x194);
            result = sub_800279B8(value, target, step);
            target = r_u32(actor_address + 0x190);
            w_u32(actor_address + 0x188, result);
            reached = result == target;
            in_progress = result != target;
        }
        if (reached != 0)
        {
            flag = r_u32(actor_address + 0x1C4);
            if (flag != 0)
            {
                procedure = r_u32(actor_address + (state == 0 ? 0x1BC : 0x1C0));
                if (procedure != 0)
                    gcl_exec_procedure_ref(procedure, xport_guest_ref(0));
                sub_80034AA0(actor_address + 0x1B0, 110, 2000);
                w_u32(actor_address + 0x1C4, 0);
            }
        }
        else if (in_progress != 0)
        {
            flag = r_u32(actor_address + 0x1C4);
            if (flag != 0)
            {
                timer = r_u32(actor_address + 0x1B8) + 1;
                w_u32(actor_address + 0x1B8, timer);
                if ((sint32)timer >= 14)
                    w_u32(actor_address + 0x1B8, 0);
                timer = r_u32(actor_address + 0x1B8);
                if (timer == 0)
                    sub_80034AA0(actor_address + 0x1B0, 111, 2000);
            }
        }
    }
    sub_800E3944(actor_address);
    sub_8001C6F0(actor_address + 0x168, actor_address + 0x170);
    sub_80036B50(actor_address + 0x28);
    target = r_u32(actor_address + 0x178);
    value = r_u16(actor_address + 0x1B0);
    w_u16(target + 8, value);
    target = r_u32(actor_address + 0x178);
    value = r_u16(actor_address + 0x1B4);
    w_u16(target + 0xC, value);
    span = r_u32(actor_address + 0x18C);
    offset = r_u32(actor_address + 0x188);
    value = r_u16(actor_address + 0x1B2);
    half = (sint32)span / 2;
    result = value - (uint32)half + offset;
    target = r_u32(actor_address + 0x178);
    result += 250;
    w_u16(target + 0xA, result);
    return result;
}

uint32 sub_800E32A4(uint32 actor_address)
{
    uint32 target_address;

    /* original occurrences
     * s02c:0x800E32A4
     * s02e:0x800E32A4
     */
    target_address = sub_8002EBF4();
    w_u32(actor_address + 0x178, target_address);
    if (!target_address)
        report_assertion(0x800E768C, 253);
    return sub_8002F564(target_address, 8, 0, actor_address + 0x17C);
}

uint32 sub_800E3AC0(uint32 resource, uint32 model_context, uint32 flags)
{
    uint32 key, resource_address, object_address;

    /* original occurrences
     * s02c:0x800E3AC0
     * s02e:0x800E3AC0
     */
    key = resource_key(resource, 0x6B);
    resource_address = find_resource_buffer(key);
    object_address = graphics_create_object(resource_address, flags, 0);
    sub_8001C824(object_address);
    if (model_context)
        sub_80033DE8(object_address, model_context + 4, r_u32(model_context));
    else
        sub_80033DE8(object_address, 0, 0);
    graphics_enqueue_object(object_address);
    w_u16(object_address + 0x2C, r_u32(0x800AE130));
    return object_address;
}

uint32 sub_800E3B5C(uint32 resource, uint32 model_context)
{
    /* original occurrences
     * s02c:0x800E3B5C
     * s02e:0x800E3B5C
     */
    return sub_800E3AC0(resource, model_context, 0x57);
}

uint32 sub_800D2694(uint32 resource, uint32 model_context, uint32 flags)
{
    uint32 key, resource_address, object_address;

    /* original occurrences
     * s04b:0x800D2694
     * s04br:0x800D2694
     */
    key = resource_key(resource, 0x6B);
    resource_address = find_resource_buffer(key);
    object_address = graphics_create_object(resource_address, flags, 0);
    sub_8001C824(object_address);
    if (model_context)
        sub_80033DE8(object_address, model_context + 4, r_u32(model_context));
    else
        sub_80033DE8(object_address, 0, 0);
    graphics_enqueue_object(object_address);
    w_u16(object_address + 0x2C, r_u32(0x800AE130));
    return object_address;
}

uint32 sub_800D1964(uint32 resource, uint32 model_context, uint32 flags)
{
    uint32 key, resource_address, object_address;

    /* original occurrences
     * s17a:0x800D1964
     * s17ar:0x800D1964
     */
    key = resource_key(resource, 0x6B);
    resource_address = find_resource_buffer(key);
    object_address = graphics_create_object(resource_address, flags, 0);
    sub_8001C824(object_address);
    if (model_context)
        sub_80033DE8(object_address, model_context + 4, r_u32(model_context));
    else
        sub_80033DE8(object_address, 0, 0);
    graphics_enqueue_object(object_address);
    w_u16(object_address + 0x2C, r_u32(0x800AE130));
    return object_address;
}

uint32 sub_800D2730(uint32 resource, uint32 model_context)
{
    /* original occurrences
     * s04b:0x800D2730
     * s04br:0x800D2730
     */
    return sub_800D2694(resource, model_context, 0x57);
}

uint32 sub_800D1A00(uint32 resource, uint32 model_context)
{
    /* original occurrences
     * s17a:0x800D1A00
     * s17ar:0x800D1A00
     */
    return sub_800D1964(resource, model_context, 0x57);
}

uint32 sub_800D5B18(void)
{
    uint32 value;

    /* original occurrences
     * s03a:0x800D5B18
     * s03d:0x800DC66C
     * s12a:0x800DB5A8
     * s12b:0x800DA78C
     * s12c:0x800DA780
     */
    value = r_u32(0x800ADB44) & 0xBFFFFFFF;
    w_u32(0x800ADB44, value);
    value = r_u32(0x800B9F70) & 0xFFFFFDFF;
    w_u32(0x800B9F70, value);
    return value;
}

uint32 sub_800D5104(uint32 argument, uint32 context)
{
    uint32 actor_address;

    /* original occurrences
     * s04b:0x800D5104
     * s04br:0x800D5104
     */
    (void)context;
    actor_address = actor_new(0x3, 0x28);
    if (!actor_address)
        return 0;
    actor_set_named(actor_address, 0x800D4F18, 0x800D5038, 0x800E26CC);
    if ((sint32)sub_800D5058(actor_address, argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D35C0(uint32 argument, uint32 context)
{
    uint32 actor_address;

    /* original occurrences
     * s17a:0x800D35C0
     * s17ar:0x800D35C0
     */
    (void)context;
    actor_address = actor_new(0x3, 0x28);
    if (!actor_address)
        return 0;
    actor_set_named(actor_address, 0x800D33D4, 0x800D34F4, 0x800E8DA4);
    if ((sint32)sub_800D3514(actor_address, argument) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800CDAA0(uint32 vector_address, sint32 effect)
{
    /* original occurrences
     * s11b:0x800CDAA0
     * s11b:0x800D5414
     * s11g:0x800CE3B0
     * s11g:0x800D7570
     * s11h:0x800D4854
     */
    return sub_80034898(vector_address, effect, 1);
}

uint32 sub_800D336C(uint32 actor_address, uint32 incoming_result)
{
    uint32 primitive_address;
    uint32 result = incoming_result;

    /* original occurrences
     * d00a:0x800D336C
     * d00a:0x800DC810
     * d00aa:0x800D335C
     * d00aa:0x800DC1BC
     * opening:0x800C8FB4
     * s00a:0x800D37CC
     * s00aa:0x800D3590
     * s01a:0x800D6520
     * s02a:0x800D58BC
     * s02b:0x800D5AF8
     * s02c:0x800D58B0
     * s02c:0x800DD3B4
     * s02d:0x800D5AB4
     * s02d:0x800DCACC
     * s02e:0x800D58B0
     * s02e:0x800DD3B4
     * s03a:0x800D2C74
     * s03c:0x800D6F14
     * s03d:0x800D6AF0
     * s03d:0x800DA824
     * s04a:0x800D55B4
     * s04a:0x800D8D10
     * s06a:0x800D5738
     * s07a:0x800D5424
     * s08a:0x800D4510
     * s08b:0x800DD0D0
     * s08br:0x800DD0C8
     * s10a:0x800D0A74
     * s10ar:0x800D0A74
     * s11a:0x800D4BB0
     * s11e:0x800D3D70
     * s13a:0x800D3BEC
     * s14e:0x800D0970
     * s15c:0x800D3C88
     * s16c:0x800D315C
     * s16d:0x800D3578
     * s19b:0x800D94CC
     * vr01:0x800D3EC8
     * vr01:0x800D8178
     * vr02:0x800D3EC8
     * vr02:0x800D8178
     * vr03:0x800D3EC8
     * vr03:0x800D8178
     * vr04:0x800D3EC8
     * vr04:0x800D8178
     * vr05:0x800D3ED8
     * vr05:0x800D8188
     * vr06:0x800D4E14
     * vr06:0x800D90C4
     * vr07:0x800D3EC8
     * vr07:0x800D8178
     * vr08:0x800D3EC8
     * vr08:0x800D8178
     * vr09:0x800D3F6C
     * vr09:0x800DA8F4
     * vr10:0x800D4094
     * vr10:0x800DD084
     */
    primitive_address = r_u32(actor_address + 0x28);
    if (primitive_address)
    {
        result = sub_80018A6C(primitive_address);
        result = sub_8001C65C(primitive_address, result);
    }
    return result;
}

uint32 sub_800D4980(void)
{
    /* original occurrences
     * s04b:0x800D4980
     * s04br:0x800D4980
     */
    function_80016768(0x800E29B4, 0xB0);
    w_u32(0x800E29B4 + 0x0C, 0);
    w_u32(0x800E29B4 + 0x10, 0);
    w_u32(0x800E29B4 + 0x14, 0xFFFFFFFF);
    w_u32(0x800E29B4 + 0x2C, 0xFFFFFFFF);
    w_u32(0x800E29B4 + 0x24, 0);
    w_u32(0x800E29B4 + 0x08, 5);
    sub_8003A020();
    return 0x800E29B4 + 0x2C;
}

uint32 sub_800D4D20(uint32 index)
{
    uint32 status, value, result;

    /* original occurrences
     * s04b:0x800D4D20
     * s04br:0x800D4D20
     */
    status = sub_80039F48();
    result = status;
    if (!r_u32(0x800E29B4 + 0x28))
    {
        w_u32(0x800E29B4 + 0x0C, 0);
        w_u32(0x800E29B4 + 0x10, index);
        value = r_u32(0x800E29B4 + 0x2C + (index << 2));
        w_u32(0x800E29B4 + 0x14, value);
        result = 2;
        if (status != 2)
            result = sub_8003A020();
    }
    return result;
}

uint32 sub_800D5058(uint32 actor_address, uint32 argument)
{
    uint32 list_address, parameter_address, value, remaining;

    /* original occurrences
     * s04b:0x800D5058
     * s04br:0x800D5058
     */
    if (gcl_get_option(0x76))
    {
        list_address = sub_800D4980();
        remaining = 32;
        while (remaining)
        {
            parameter_address = gcl_next_parameter();
            if (!parameter_address)
            {
                w_u32(list_address, 0xFFFFFFFF);
                break;
            }
            value = sub_800219DC(parameter_address);
            w_u32(list_address, value);
            --remaining;
            list_address += 4;
        }
    }
    sub_800D4D20(0);
    w_u32(actor_address + 0x20, argument);
    return 0;
}

uint32 sub_800D2E3C(void)
{
    /* original occurrences
     * s17a:0x800D2E3C
     * s17ar:0x800D2E3C
     */
    function_80016768(0x800E9138, 0xB0);
    w_u32(0x800E9138 + 0x0C, 0);
    w_u32(0x800E9138 + 0x10, 0);
    w_u32(0x800E9138 + 0x14, 0xFFFFFFFF);
    w_u32(0x800E9138 + 0x2C, 0xFFFFFFFF);
    w_u32(0x800E9138 + 0x24, 0);
    w_u32(0x800E9138 + 0x08, 5);
    sub_8003A020();
    return 0x800E9138 + 0x2C;
}

uint32 sub_800D31DC(uint32 index)
{
    uint32 status, value, result;

    /* original occurrences
     * s17a:0x800D31DC
     * s17ar:0x800D31DC
     */
    status = sub_80039F48();
    result = status;
    if (!r_u32(0x800E9138 + 0x28))
    {
        w_u32(0x800E9138 + 0x0C, 0);
        w_u32(0x800E9138 + 0x10, index);
        value = r_u32(0x800E9138 + 0x2C + (index << 2));
        w_u32(0x800E9138 + 0x14, value);
        result = 2;
        if (status != 2)
            result = sub_8003A020();
    }
    return result;
}

uint32 sub_800D3514(uint32 actor_address, uint32 argument)
{
    uint32 list_address, parameter_address, value, remaining;

    /* original occurrences
     * s17a:0x800D3514
     * s17ar:0x800D3514
     */
    if (gcl_get_option(0x76))
    {
        list_address = sub_800D2E3C();
        remaining = 32;
        while (remaining)
        {
            parameter_address = gcl_next_parameter();
            if (!parameter_address)
            {
                w_u32(list_address, 0xFFFFFFFF);
                break;
            }
            value = sub_800219DC(parameter_address);
            w_u32(list_address, value);
            --remaining;
            list_address += 4;
        }
    }
    sub_800D31DC(0);
    w_u32(actor_address + 0x20, argument);
    return 0;
}

uint32 sub_800D4F18(uint32 actor_address)
{
    uint32 count, message_address, code, value;

    /* original occurrences
     * s04b:0x800D4F18
     * s04br:0x800D4F18
     */
    if (r_s32(0x800ADB4C) > 0)
    {
        w_u32(actor_address + 0x24, 1);
        return 1;
    }
    count = find_current_message(r_u32(actor_address + 0x20), xport_host_ref(&message_address));
    while ((sint32)count > 0)
    {
        code = r_u16(message_address + 4);
        if (code == 0x8298)
            sub_800D49F4();
        else if (code == 0x4B0D)
            sub_800D4D98(r_u16(message_address + 6), 1);
        else if (code == 0xF7E9)
            sub_800D4A28();
        else if (code == 0x3223)
        {
            sub_8003A020();
            return request_actor_destruction(actor_address);
        }
        --count;
        message_address += 0x14;
    }
    value = r_u32(actor_address + 0x24);
    if (value)
        return value;
    return sub_800D4A60();
}

uint32 sub_800D49F4(void)
{
    uint32 value;

    /* original occurrences
     * s04b:0x800D49F4
     * s04br:0x800D49F4
     */
    value = r_u32(0x800E29B4 + 0x28);
    if (!value)
    {
        value = r_u32(0x800E29B4 + 0x0C) + 1;
        w_u32(0x800E29B4 + 0x0C, value);
    }
    return value;
}

uint32 sub_800D4D98(uint32 index, uint32 repeat)
{
    uint32 status, value, result;

    /* original occurrences
     * s04b:0x800D4D98
     * s04br:0x800D4D98
     */
    status = sub_80039F48();
    result = status;
    if (!r_u32(0x800E29B4 + 0x28))
    {
        w_u32(0x800E29B4 + 0x1C, index);
        value = r_u32(0x800E29B4 + 0x2C + (index << 2));
        w_u32(0x800E29B4 + 0x18, repeat);
        w_u32(0x800E29B4 + 0x20, value);
        if (status != 2)
        {
            sub_8003A020();
            w_u32(0x800E29B4 + 0x08, 5);
        }
        result = r_u32(0x800E29B4) | 2;
        w_u32(0x800E29B4, result);
    }
    return result;
}

uint32 sub_800D4A60(void)
{
    uint32 value, status, flags, next, index, result;

    /* original occurrences
     * s04b:0x800D4A60
     * s04br:0x800D4A60
     */
    value = r_u32(0x800E29B4 + 0x08);
    if (value)
    {
        --value;
        w_u32(0x800E29B4 + 0x08, value);
        return value;
    }
    status = sub_80039F48();
    if (status == 0)
    {
        result = 2;
        if (r_u32(0x800E29B4 + 0x24) == 2)
        {
            result = sub_8003A020();
            w_u32(0x800E29B4 + 0x08, 1);
        }
    }
    else if (status == 1)
    {
        if (r_u32(0x800AE0A8))
            return 2;
        if (r_u32(0x800E29B4 + 0x24) == 2)
        {
            sub_8003A020();
            w_u32(0x800E29B4 + 0x08, 0);
        }
        flags = r_u32(0x800E29B4);
        if (flags & 2)
        {
            value = r_u32(0x800E29B4 + 0x18);
            result = value - 1;
            if (value)
            {
                w_u32(0x800E29B4 + 0x18, result);
                result = sub_80039FD4();
            }
        }
        else
        {
            value = r_u32(0x800E29B4 + 0x0C);
            result = value - 1;
            if (value)
            {
                w_u32(0x800E29B4 + 0x0C, result);
                sub_80039FD4();
                result = 0xFFFFFFFF;
                w_u32(0x800E29B4 + 0x04, result);
            }
        }
    }
    else if (status == 2)
    {
        value = r_u32(0x800E29B4 + 0x24);
        if (value)
        {
            sub_8003A020();
            result = 5;
            w_u32(0x800E29B4 + 0x08, result);
        }
        else
        {
            result = r_u32(0x800E29B4 + 0x28);
            if (result == 1)
                w_u32(0x800E29B4 + 0x28, 2);
        }
    }
    else
    {
        value = r_u32(0x800E29B4 + 0x28);
        result = 2;
        if (value != 2)
        {
            flags = r_u32(0x800E29B4);
            if (!(flags & 2))
            {
                next = r_u32(0x800E29B4 + 0x14);
                result = 0xFFFFFFFF;
                if (next != 0xFFFFFFFF)
                {
                    sub_8003A10C(next, 0x40000000);
                    flags = r_u32(0x800E29B4);
                    result = flags & 1;
                    w_u32(0x800E29B4 + 0x04, next);
                    if (!result)
                    {
                        index = r_u32(0x800E29B4 + 0x10) + 1;
                        w_u32(0x800E29B4 + 0x10, index);
                        index = r_u32(0x800E29B4 + 0x10);
                        result = r_u32(0x800E29B4 + 0x2C + (index << 2));
                        w_u32(0x800E29B4 + 0x14, result);
                    }
                }
            }
            else
            {
                value = r_u32(0x800E29B4 + 0x18);
                result = 0xFFFFFFFF;
                if ((sint32)value <= 0)
                {
                    next = r_u32(0x800E29B4 + 0x04);
                    w_u32(0x800E29B4, flags & 0xFFFFFFFD);
                    if (next != 0xFFFFFFFF)
                        result = sub_8003A10C(next, 0x40000000);
                }
                else
                {
                    next = r_u32(0x800E29B4 + 0x20);
                    if (next != 0xFFFFFFFF)
                    {
                        sub_8003A10C(next, 0x40000000);
                        index = r_u32(0x800E29B4 + 0x1C) + 1;
                        w_u32(0x800E29B4 + 0x1C, index);
                        result = r_u32(0x800E29B4 + 0x2C + (index << 2));
                        w_u32(0x800E29B4 + 0x20, result);
                    }
                }
            }
        }
    }
    w_u32(0x800E29B4 + 0x24, 0);
    return result;
}

uint32 sub_800D33D4(uint32 actor_address)
{
    uint32 count, message_address, code, value;

    /* original occurrences
     * s17a:0x800D33D4
     * s17ar:0x800D33D4
     */
    if (r_s32(0x800ADB4C) > 0)
    {
        w_u32(actor_address + 0x24, 1);
        return 1;
    }
    count = find_current_message(r_u32(actor_address + 0x20), xport_host_ref(&message_address));
    while ((sint32)count > 0)
    {
        code = r_u16(message_address + 4);
        if (code == 0x8298)
            sub_800D2EB0();
        else if (code == 0x4B0D)
            sub_800D3254(r_u16(message_address + 6), 1);
        else if (code == 0xF7E9)
            sub_800D2EE4();
        else if (code == 0x3223)
        {
            sub_8003A020();
            return request_actor_destruction(actor_address);
        }
        --count;
        message_address += 0x14;
    }
    value = r_u32(actor_address + 0x24);
    if (value)
        return value;
    return sub_800D2F1C();
}

uint32 sub_800D2EB0(void)
{
    uint32 value;

    /* original occurrences
     * s17a:0x800D2EB0
     * s17ar:0x800D2EB0
     */
    value = r_u32(0x800E9138 + 0x28);
    if (!value)
    {
        value = r_u32(0x800E9138 + 0x0C) + 1;
        w_u32(0x800E9138 + 0x0C, value);
    }
    return value;
}

uint32 sub_800D3254(uint32 index, uint32 repeat)
{
    uint32 status, value, result;

    /* original occurrences
     * s17a:0x800D3254
     * s17ar:0x800D3254
     */
    status = sub_80039F48();
    result = status;
    if (!r_u32(0x800E9138 + 0x28))
    {
        w_u32(0x800E9138 + 0x1C, index);
        value = r_u32(0x800E9138 + 0x2C + (index << 2));
        w_u32(0x800E9138 + 0x18, repeat);
        w_u32(0x800E9138 + 0x20, value);
        if (status != 2)
        {
            sub_8003A020();
            w_u32(0x800E9138 + 0x08, 5);
        }
        result = r_u32(0x800E9138) | 2;
        w_u32(0x800E9138, result);
    }
    return result;
}

uint32 sub_800D2F1C(void)
{
    uint32 value, status, flags, next, index, result;

    /* original occurrences
     * s17a:0x800D2F1C
     * s17ar:0x800D2F1C
     */
    value = r_u32(0x800E9138 + 0x08);
    if (value)
    {
        --value;
        w_u32(0x800E9138 + 0x08, value);
        return value;
    }
    status = sub_80039F48();
    if (status == 0)
    {
        result = 2;
        if (r_u32(0x800E9138 + 0x24) == 2)
        {
            result = sub_8003A020();
            w_u32(0x800E9138 + 0x08, 1);
        }
    }
    else if (status == 1)
    {
        if (r_u32(0x800AE0A8))
            return 2;
        if (r_u32(0x800E9138 + 0x24) == 2)
        {
            sub_8003A020();
            w_u32(0x800E9138 + 0x08, 0);
        }
        flags = r_u32(0x800E9138);
        if (flags & 2)
        {
            value = r_u32(0x800E9138 + 0x18);
            result = value - 1;
            if (value)
            {
                w_u32(0x800E9138 + 0x18, result);
                result = sub_80039FD4();
            }
        }
        else
        {
            value = r_u32(0x800E9138 + 0x0C);
            result = value - 1;
            if (value)
            {
                w_u32(0x800E9138 + 0x0C, result);
                sub_80039FD4();
                result = 0xFFFFFFFF;
                w_u32(0x800E9138 + 0x04, result);
            }
        }
    }
    else if (status == 2)
    {
        value = r_u32(0x800E9138 + 0x24);
        if (value)
        {
            sub_8003A020();
            result = 5;
            w_u32(0x800E9138 + 0x08, result);
        }
        else
        {
            result = r_u32(0x800E9138 + 0x28);
            if (result == 1)
                w_u32(0x800E9138 + 0x28, 2);
        }
    }
    else
    {
        value = r_u32(0x800E9138 + 0x28);
        result = 2;
        if (value != 2)
        {
            flags = r_u32(0x800E9138);
            if (!(flags & 2))
            {
                next = r_u32(0x800E9138 + 0x14);
                result = 0xFFFFFFFF;
                if (next != 0xFFFFFFFF)
                {
                    sub_8003A10C(next, 0x40000000);
                    flags = r_u32(0x800E9138);
                    result = flags & 1;
                    w_u32(0x800E9138 + 0x04, next);
                    if (!result)
                    {
                        index = r_u32(0x800E9138 + 0x10) + 1;
                        w_u32(0x800E9138 + 0x10, index);
                        index = r_u32(0x800E9138 + 0x10);
                        result = r_u32(0x800E9138 + 0x2C + (index << 2));
                        w_u32(0x800E9138 + 0x14, result);
                    }
                }
            }
            else
            {
                value = r_u32(0x800E9138 + 0x18);
                result = 0xFFFFFFFF;
                if ((sint32)value <= 0)
                {
                    next = r_u32(0x800E9138 + 0x04);
                    w_u32(0x800E9138, flags & 0xFFFFFFFD);
                    if (next != 0xFFFFFFFF)
                        result = sub_8003A10C(next, 0x40000000);
                }
                else
                {
                    next = r_u32(0x800E9138 + 0x20);
                    if (next != 0xFFFFFFFF)
                    {
                        sub_8003A10C(next, 0x40000000);
                        index = r_u32(0x800E9138 + 0x1C) + 1;
                        w_u32(0x800E9138 + 0x1C, index);
                        result = r_u32(0x800E9138 + 0x2C + (index << 2));
                        w_u32(0x800E9138 + 0x20, result);
                    }
                }
            }
        }
    }
    w_u32(0x800E9138 + 0x24, 0);
    return result;
}

uint32 sub_800D4E40(void)
{
    /* original occurrences
     * s04b:0x800D4E40
     * s04br:0x800D4E40
     */
    return (r_u32(0x800E29B4) & 2) != 0;
}

uint32 sub_800D4E58(uint32 request_next)
{
    uint32 result, status;

    /* original occurrences
     * s04b:0x800D4E58
     * s04br:0x800D4E58
     */
    result = r_u32(0x800E29B4 + 0x28);
    if (result)
        return result;
    result = r_u32(0x800E29B4) & 2;
    if (!result)
        return 0;
    w_u32(0x800E29B4 + 0x18, 0);
    status = sub_80039F48();
    if (status != 2)
    {
        sub_8003A020();
        w_u32(0x800E29B4 + 0x08, 5);
        return 5;
    }
    if (request_next == 1)
        return sub_800D4A28();
    return 1;
}

uint32 sub_800D4EEC(void)
{
    /* original occurrences
     * s04b:0x800D4EEC
     * s04br:0x800D4EEC
     */
    if (!r_u32(0x800E29B4 + 0x28))
        w_u32(0x800E29B4 + 0x28, 1);
    return 1;
}

uint32 sub_800D3314(uint32 request_next)
{
    uint32 result, status;

    /* original occurrences
     * s17a:0x800D3314
     * s17ar:0x800D3314
     */
    result = r_u32(0x800E9138 + 0x28);
    if (result)
        return result;
    result = r_u32(0x800E9138) & 2;
    if (!result)
        return 0;
    w_u32(0x800E9138 + 0x18, 0);
    status = sub_80039F48();
    if (status != 2)
    {
        sub_8003A020();
        w_u32(0x800E9138 + 0x08, 5);
        return 5;
    }
    if (request_next == 1)
        return sub_800D2EE4();
    return 1;
}

uint32 sub_800D017C(uint32 argument, uint32 context)
{
    uint32 actor_address;

    /* original occurrences
     * s04b:0x800D017C
     * s04br:0x800D017C
     */
    actor_address = actor_new(4, 0x3C0);
    if (!actor_address)
        return 0;
    actor_set_named(actor_address, 0x800CF6C8, 0x800CFCC4, 0x800E2638);
    if ((sint32)sub_800CFDD4(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800CFDD4(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 parameter_address, value;

    /* original occurrences
     * s04b:0x800CFDD4
     * s04br:0x800CFDD4
     */
    w_u32(actor_address + 0x3B0, 0);
    w_u32(actor_address + 0x48, 0);
    w_u32(actor_address + 0x3AC, 0xFF);
    w_u32(actor_address + 0x24, argument);
    w_u32(actor_address + 0x20, context);
    w_u32(0x800AE130, context);
    parameter_address = gcl_get_option(0x62);
    if (!parameter_address)
        return 0xFFFFFFFF;
    sub_800CEC48(parameter_address, actor_address + 0x34);
    parameter_address = gcl_get_option(0x68);
    if (parameter_address)
        value = sub_800219DC(parameter_address);
    else
        value = 0;
    w_u32(actor_address + 0x44, value);
    value = sub_800CFD04(actor_address);
    return (sint32)value < 0 ? 0xFFFFFFFF : 0;
}

uint32 sub_800CCB24(uint32 argument, uint32 context)
{
    uint32 actor_address;

    /* original occurrences
     * s17a:0x800CCB24
     * s17ar:0x800CCB24
     */
    actor_address = actor_new(4, 0x3C0);
    if (!actor_address)
        return 0;
    actor_set_named(actor_address, 0x800CC070, 0x800CC66C, 0x800E8B08);
    if ((sint32)sub_800CC77C(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800CC77C(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 parameter_address, value;

    /* original occurrences
     * s17a:0x800CC77C
     * s17ar:0x800CC77C
     */
    w_u32(actor_address + 0x3B0, 0);
    w_u32(actor_address + 0x48, 0);
    w_u32(actor_address + 0x3AC, 0xFF);
    w_u32(actor_address + 0x24, argument);
    w_u32(actor_address + 0x20, context);
    w_u32(0x800AE130, context);
    parameter_address = gcl_get_option(0x62);
    if (!parameter_address)
        return 0xFFFFFFFF;
    sub_800CB5F0(parameter_address, actor_address + 0x34);
    parameter_address = gcl_get_option(0x68);
    if (parameter_address)
        value = sub_800219DC(parameter_address);
    else
        value = 0;
    w_u32(actor_address + 0x44, value);
    value = sub_800CC6AC(actor_address);
    return (sint32)value < 0 ? 0xFFFFFFFF : 0;
}

uint32 sub_800CED4C(uint32 actor_address, uint32 packet_address, uint32 count, uint32 texture_address, uint32 incoming_result)
{
    uint32 remaining, x, width, y, height, right, bottom, clut, result;

    /* original occurrences
     * s04b:0x800CED4C
     * s04br:0x800CED4C
     */
    remaining = count - 1;
    if ((sint32)remaining < 0)
        return incoming_result;
    do
    {
        w_u8(packet_address + 3, 9);
        w_u8(packet_address + 7, 0x2E);
        if (r_u32(actor_address + 0x3BC) == 1)
        {
            w_u8(packet_address + 4, 150);
            w_u8(packet_address + 5, 150);
            w_u8(packet_address + 6, 250);
        }
        else
        {
            w_u8(packet_address + 4, 80);
            w_u8(packet_address + 5, 80);
            w_u8(packet_address + 6, 80);
        }
        x = r_u8(texture_address + 8);
        width = r_u8(texture_address + 10);
        y = r_u8(texture_address + 9);
        height = r_u8(texture_address + 11);
        right = x + width;
        w_u8(packet_address + 13, y);
        w_u8(packet_address + 21, y);
        bottom = y + height;
        w_u8(packet_address + 12, x);
        w_u8(packet_address + 20, right);
        w_u8(packet_address + 28, x);
        w_u8(packet_address + 29, bottom);
        w_u8(packet_address + 36, right);
        w_u8(packet_address + 37, bottom);
        result = r_u16(texture_address + 4);
        --remaining;
        w_u16(packet_address + 22, result);
        result = r_u16(packet_address + 22);
        clut = r_u16(texture_address + 6);
        result |= 0x20;
        w_u16(packet_address + 14, clut);
        w_u16(packet_address + 22, result);
        packet_address += 0x28;
    } while ((sint32)remaining >= 0);
    return result;
}

uint32 sub_800CB6F4(uint32 actor_address, uint32 packet_address, uint32 count, uint32 texture_address, uint32 incoming_result)
{
    uint32 remaining, x, width, y, height, right, bottom, clut, result;

    /* original occurrences
     * s17a:0x800CB6F4
     * s17ar:0x800CB6F4
     */
    remaining = count - 1;
    if ((sint32)remaining < 0)
        return incoming_result;
    do
    {
        w_u8(packet_address + 3, 9);
        w_u8(packet_address + 7, 0x2E);
        if (r_u32(actor_address + 0x3BC) == 1)
        {
            w_u8(packet_address + 4, 150);
            w_u8(packet_address + 5, 150);
            w_u8(packet_address + 6, 250);
        }
        else
        {
            w_u8(packet_address + 4, 80);
            w_u8(packet_address + 5, 80);
            w_u8(packet_address + 6, 80);
        }
        x = r_u8(texture_address + 8);
        width = r_u8(texture_address + 10);
        y = r_u8(texture_address + 9);
        height = r_u8(texture_address + 11);
        right = x + width;
        w_u8(packet_address + 13, y);
        w_u8(packet_address + 21, y);
        bottom = y + height;
        w_u8(packet_address + 12, x);
        w_u8(packet_address + 20, right);
        w_u8(packet_address + 28, x);
        w_u8(packet_address + 29, bottom);
        w_u8(packet_address + 36, right);
        w_u8(packet_address + 37, bottom);
        result = r_u16(texture_address + 4);
        --remaining;
        w_u16(packet_address + 22, result);
        result = r_u16(packet_address + 22);
        clut = r_u16(texture_address + 6);
        result |= 0x20;
        w_u16(packet_address + 14, clut);
        w_u16(packet_address + 22, result);
        packet_address += 0x28;
    } while ((sint32)remaining >= 0);
    return result;
}

uint32 sub_800CFD04(uint32 actor_address)
{
    uint32 texture_address, primitive_address, packet_address, result;

    /* original occurrences
     * s04b:0x800CFD04
     * s04br:0x800CFD04
     */
    texture_address = sub_8001E310(string_code(0x800E2630));
    if (!texture_address)
        return 0xFFFFFFFF;
    primitive_address = sub_8001C50C(18, 17, 0, actor_address + 0xD4, 0);
    if (primitive_address)
    {
        sub_800189C0(primitive_address);
        w_u16(primitive_address + 0x28, r_u32(0x800AE130));
    }
    w_u32(actor_address + 0x30, primitive_address);
    if (!primitive_address)
        return 0xFFFFFFFF;
    packet_address = r_u32(primitive_address + 0x40);
    w_u16(primitive_address + 0x2E, 200);
    result = sub_800CED4C(actor_address, packet_address, 17, texture_address, 200);
    packet_address = r_u32(primitive_address + 0x44);
    sub_800CED4C(actor_address, packet_address, 17, texture_address, result);
    return 0;
}

uint32 sub_800CC6AC(uint32 actor_address)
{
    uint32 texture_address, primitive_address, packet_address, result;

    /* original occurrences
     * s17a:0x800CC6AC
     * s17ar:0x800CC6AC
     */
    texture_address = sub_8001E310(string_code(0x800E8B00));
    if (!texture_address)
        return 0xFFFFFFFF;
    primitive_address = sub_8001C50C(18, 17, 0, actor_address + 0xD4, 0);
    if (primitive_address)
    {
        sub_800189C0(primitive_address);
        w_u16(primitive_address + 0x28, r_u32(0x800AE130));
    }
    w_u32(actor_address + 0x30, primitive_address);
    if (!primitive_address)
        return 0xFFFFFFFF;
    packet_address = r_u32(primitive_address + 0x40);
    w_u16(primitive_address + 0x2E, 200);
    result = sub_800CB6F4(actor_address, packet_address, 17, texture_address, 200);
    packet_address = r_u32(primitive_address + 0x44);
    sub_800CB6F4(actor_address, packet_address, 17, texture_address, result);
    return 0;
}

uint32 sub_800D2278(uint32 actor_address, uint32 incoming_result)
{
    uint32 primitive_address;
    uint32 result = incoming_result;

    /* original occurrences
     * s03b:0x800D2278
     * s04b:0x800CFCC4
     * s04br:0x800CFCC4
     * s07b:0x800E1634
     * s08a:0x800D14EC
     * s08b:0x800DA9F8
     * s08br:0x800DA9F0
     * s08c:0x800CF6F0
     * s08cr:0x800CF07C
     * s11g:0x800CC7FC
     * s17a:0x800CC66C
     * s17ar:0x800CC66C
     */
    primitive_address = r_u32(actor_address + 0x30);
    if (primitive_address)
    {
        result = sub_80018A6C(primitive_address);
        result = sub_8001C65C(primitive_address, result);
    }
    return result;
}

uint32 sub_800D1BE4(uint32 actor_address, uint32 index, uint32 radius)
{
    uint32 left = index - radius, right = index + radius;
    uint32 left_half = actor_address + (left << 1);
    uint32 right_half = actor_address + (right << 1);
    uint32 node_half = actor_address + (index << 1);
    uint32 upper_word, lower_word, delta_word;
    sint32 upper, lower, delta;

    /* original occurrences
     * s03b:0x800D1BE4
     * s04b:0x800CF630
     * s04br:0x800CF630
     * s07b:0x800E0FA0
     * s08a:0x800D0E58
     * s08b:0x800DA364
     * s08br:0x800DA35C
     * s08c:0x800CF05C
     * s08cr:0x800CE9E8
     * s11g:0x800CC168
     * s17a:0x800CBFD8
     * s17ar:0x800CBFD8
     */
    upper = r_s16(right_half + 0x33E);
    lower = r_s16(left_half + 0x33E);
    delta = ((upper - lower) * 3) >> 2;
    w_u16(node_half + 0x33E, lower + delta);
    upper_word = r_u32(actor_address + (right << 2) + 0x360);
    lower_word = r_u32(actor_address + (left << 2) + 0x360);
    delta_word = upper_word - lower_word;
    delta = (sint32)delta_word >> 1;
    w_u32(actor_address + (index << 2) + 0x360, lower_word + delta);
    upper = r_s16(right_half + 0x31C);
    lower = r_s16(left_half + 0x31C);
    delta = (upper - lower) >> 1;
    w_u16(node_half + 0x31C, lower + delta);
    return delta;
}

uint32 sub_800D170C(uint32 actor_address)
{
    uint32 index, value, result;
    sint32 upper, lower;

    /* original occurrences
     * s03b:0x800D170C
     * s04b:0x800CF158
     * s04br:0x800CF158
     * s07b:0x800E0AC8
     * s08a:0x800D0980
     * s08b:0x800D9E8C
     * s08br:0x800D9E84
     * s08c:0x800CEB84
     * s08cr:0x800CE510
     * s11g:0x800CBC90
     * s17a:0x800CBB00
     * s17ar:0x800CBB00
     */
    for (index = 0; index < 3; ++index)
    {
        value = sub_800176AC(32);
        value += r_u16(actor_address + 0x324 + index * 8);
        w_u16(actor_address + 0x324 + index * 8, value & 0xFFF);
        value = sub_800176DC(64);
        value += r_u16(actor_address + 0x346 + index * 8);
        w_u16(actor_address + 0x346 + index * 8, value & 0xFFF);
        value = sub_800176DC(128);
        value += r_u32(actor_address + 0x370 + index * 16);
        if (index == 2)
            upper = r_s16(actor_address + 0x34E);
        w_u32(actor_address + 0x370 + index * 16, value & 0x7FF);
    }
    lower = r_s16(actor_address + 0x346);
    if (upper < lower)
        w_u16(actor_address + 0x346, upper);
    upper = r_s16(actor_address + 0x356);
    lower = r_s16(actor_address + 0x346);
    if (upper < lower)
        w_u16(actor_address + 0x346, upper);
    upper = r_s16(actor_address + 0x356);
    lower = r_s16(actor_address + 0x34E);
    result = upper < lower;
    if (result)
        w_u16(actor_address + 0x34E, upper);
    return result;
}

uint32 sub_800CEE0C(uint32 actor_address, uint32 first_address, uint32 second_address)
{
    uint32 mode, index, value, group, word;
    uint32 source_address, destination_address, address, left_address;
    uint32 lane, right, mask, values[2];
    sint32 upper, lower;

    /* original occurrences
     * s04b:0x800CEE0C
     * s04br:0x800CEE0C
     */
    mode = r_u32(actor_address + 0x3BC);
    for (index = 0; index < 5; ++index)
    {
        if (mode == 1)
        {
            value = sub_800176DC(32);
            value += r_u32(actor_address + 0x3B8);
        }
        else
            value = sub_800176AC(4096);
        w_u16(actor_address + 0x31C + index * 8, value);
        value = sub_800176AC(4096);
        w_u16(actor_address + 0x33E + index * 8, value);
        value = sub_800176AC(4096);
        w_u32(actor_address + 0x360 + index * 16, value);
    }
    upper = r_s16(actor_address + 0x34E);
    lower = r_s16(actor_address + 0x346);
    if (upper < lower)
        w_u16(actor_address + 0x346, upper);
    upper = r_s16(actor_address + 0x356);
    lower = r_s16(actor_address + 0x346);
    if (upper < lower)
        w_u16(actor_address + 0x346, upper);
    upper = r_s16(actor_address + 0x356);
    lower = r_s16(actor_address + 0x34E);
    if (upper < lower)
        w_u16(actor_address + 0x34E, upper);
    for (group = 0; group < 4; ++group)
    {
        if (group == 0)
        {
            source_address = first_address;
            destination_address = actor_address + 0x2F4;
        }
        else if (group == 1)
        {
            source_address = second_address;
            destination_address = actor_address + 0x2FC;
        }
        else if (group == 2)
        {
            source_address = actor_address + 0x2F4;
            destination_address = actor_address + 0x4C;
        }
        else
        {
            source_address = actor_address + 0x2FC;
            destination_address = actor_address + 0xCC;
        }
        for (word = 0; word < 2; ++word)
        {
            address = source_address + word * 4;
            left_address = address + 3;
            lane = left_address & 3;
            value = r_masked_u32(left_address & 0xFFFFFFFC, (1 << (lane + 1)) - 1);
            value <<= (3 - lane) * 8;
            lane = address & 3;
            right = r_masked_u32(address & 0xFFFFFFFC, (0xF << lane) & 0xF);
            mask = 0xFFFFFFFF >> (lane * 8);
            values[word] = (value & ~mask) | (right >> (lane * 8));
        }
        for (word = 0; word < 2; ++word)
        {
            address = destination_address + word * 4;
            left_address = address + 3;
            lane = left_address & 3;
            w_masked_u32(left_address & 0xFFFFFFFC, values[word] >> ((3 - lane) * 8), (1 << (lane + 1)) - 1);
            lane = address & 3;
            w_masked_u32(address & 0xFFFFFFFC, values[word] << (lane * 8), (0xF << lane) & 0xF);
        }
    }
    w_u16(actor_address + 0x33E, 0);
    w_u16(actor_address + 0x35E, 0x1000);
    w_u32(actor_address + 0x360, 0);
    w_u32(actor_address + 0x3A0, 0);
    return 0x1000;
}

uint32 sub_800CB7B4(uint32 actor_address, uint32 first_address, uint32 second_address)
{
    uint32 mode, index, value, group, word;
    uint32 source_address, destination_address, address, left_address;
    uint32 lane, right, mask, values[2];
    sint32 upper, lower;

    /* original occurrences
     * s17a:0x800CB7B4
     * s17ar:0x800CB7B4
     */
    mode = r_u32(actor_address + 0x3BC);
    for (index = 0; index < 5; ++index)
    {
        if (mode == 1)
        {
            value = sub_800176DC(32);
            value += r_u32(actor_address + 0x3B8);
        }
        else
            value = sub_800176AC(4096);
        w_u16(actor_address + 0x31C + index * 8, value);
        value = sub_800176AC(4096);
        w_u16(actor_address + 0x33E + index * 8, value);
        value = sub_800176AC(4096);
        w_u32(actor_address + 0x360 + index * 16, value);
    }
    upper = r_s16(actor_address + 0x34E);
    lower = r_s16(actor_address + 0x346);
    if (upper < lower)
        w_u16(actor_address + 0x346, upper);
    upper = r_s16(actor_address + 0x356);
    lower = r_s16(actor_address + 0x346);
    if (upper < lower)
        w_u16(actor_address + 0x346, upper);
    upper = r_s16(actor_address + 0x356);
    lower = r_s16(actor_address + 0x34E);
    if (upper < lower)
        w_u16(actor_address + 0x34E, upper);
    for (group = 0; group < 4; ++group)
    {
        if (group == 0)
        {
            source_address = first_address;
            destination_address = actor_address + 0x2F4;
        }
        else if (group == 1)
        {
            source_address = second_address;
            destination_address = actor_address + 0x2FC;
        }
        else if (group == 2)
        {
            source_address = actor_address + 0x2F4;
            destination_address = actor_address + 0x4C;
        }
        else
        {
            source_address = actor_address + 0x2FC;
            destination_address = actor_address + 0xCC;
        }
        for (word = 0; word < 2; ++word)
        {
            address = source_address + word * 4;
            left_address = address + 3;
            lane = left_address & 3;
            value = r_masked_u32(left_address & 0xFFFFFFFC, (1 << (lane + 1)) - 1);
            value <<= (3 - lane) * 8;
            lane = address & 3;
            right = r_masked_u32(address & 0xFFFFFFFC, (0xF << lane) & 0xF);
            mask = 0xFFFFFFFF >> (lane * 8);
            values[word] = (value & ~mask) | (right >> (lane * 8));
        }
        for (word = 0; word < 2; ++word)
        {
            address = destination_address + word * 4;
            left_address = address + 3;
            lane = left_address & 3;
            w_masked_u32(left_address & 0xFFFFFFFC, values[word] >> ((3 - lane) * 8), (1 << (lane + 1)) - 1);
            lane = address & 3;
            w_masked_u32(address & 0xFFFFFFFC, values[word] << (lane * 8), (0xF << lane) & 0xF);
        }
    }
    w_u16(actor_address + 0x33E, 0);
    w_u16(actor_address + 0x35E, 0x1000);
    w_u32(actor_address + 0x360, 0);
    w_u32(actor_address + 0x3A0, 0);
    return 0x1000;
}

uint32 sub_800CEFEC(uint32 actor_address)
{
    uint32 endpoint, random_fraction, height_fraction, product, z_product;
    uint32 output_address, group, word, source_address, destination_address;
    uint32 address, left_address, lane, value, right, mask, values[2];
    sint32 upper, lower, lower_z, upper_z, delta;

    /* original occurrences
     * s04b:0x800CEFEC
     * s04br:0x800CEFEC
     */
    for (endpoint = 0; endpoint < 2; ++endpoint)
    {
        output_address = actor_address + 0x2F4 + endpoint * 8;
        random_fraction = sub_800176AC(256);
        upper = r_s16(actor_address + 0x3C);
        lower = r_s16(actor_address + 0x34);
        product = (uint32)(upper - lower) * random_fraction;
        delta = (sint32)product >> 8;
        w_u16(output_address, lower + delta);
        height_fraction = sub_800176AC(256);
        product = r_u32(actor_address + 0x44) * height_fraction;
        lower_z = r_s16(actor_address + 0x38);
        upper_z = r_s16(actor_address + 0x40);
        z_product = (uint32)(upper_z - lower_z) * random_fraction;
        value = r_u16(actor_address + 0x36);
        delta = (sint32)product >> 8;
        w_u16(output_address + 2, value + delta);
        delta = (sint32)z_product >> 8;
        w_u16(output_address + 4, lower_z + delta);
    }
    for (group = 0; group < 2; ++group)
    {
        source_address = actor_address + 0x2F4 + group * 8;
        destination_address = actor_address + 0x304 + group * 8;
        for (word = 0; word < 2; ++word)
        {
            address = source_address + word * 4;
            left_address = address + 3;
            lane = left_address & 3;
            value = r_masked_u32(left_address & 0xFFFFFFFC, (1 << (lane + 1)) - 1);
            value <<= (3 - lane) * 8;
            lane = address & 3;
            right = r_masked_u32(address & 0xFFFFFFFC, (0xF << lane) & 0xF);
            mask = 0xFFFFFFFF >> (lane * 8);
            values[word] = (value & ~mask) | (right >> (lane * 8));
        }
        for (word = 0; word < 2; ++word)
        {
            address = destination_address + word * 4;
            left_address = address + 3;
            lane = left_address & 3;
            w_masked_u32(left_address & 0xFFFFFFFC, values[word] >> ((3 - lane) * 8), (1 << (lane + 1)) - 1);
            lane = address & 3;
            w_masked_u32(address & 0xFFFFFFFC, values[word] << (lane * 8), (0xF << lane) & 0xF);
        }
    }
    return sub_800CEE0C(actor_address, actor_address + 0x304, actor_address + 0x30C);
}

uint32 sub_800CB994(uint32 actor_address)
{
    uint32 endpoint, random_fraction, height_fraction, product, z_product;
    uint32 output_address, group, word, source_address, destination_address;
    uint32 address, left_address, lane, value, right, mask, values[2];
    sint32 upper, lower, lower_z, upper_z, delta;

    /* original occurrences
     * s17a:0x800CB994
     * s17ar:0x800CB994
     */
    for (endpoint = 0; endpoint < 2; ++endpoint)
    {
        output_address = actor_address + 0x2F4 + endpoint * 8;
        random_fraction = sub_800176AC(256);
        upper = r_s16(actor_address + 0x3C);
        lower = r_s16(actor_address + 0x34);
        product = (uint32)(upper - lower) * random_fraction;
        delta = (sint32)product >> 8;
        w_u16(output_address, lower + delta);
        height_fraction = sub_800176AC(256);
        product = r_u32(actor_address + 0x44) * height_fraction;
        lower_z = r_s16(actor_address + 0x38);
        upper_z = r_s16(actor_address + 0x40);
        z_product = (uint32)(upper_z - lower_z) * random_fraction;
        value = r_u16(actor_address + 0x36);
        delta = (sint32)product >> 8;
        w_u16(output_address + 2, value + delta);
        delta = (sint32)z_product >> 8;
        w_u16(output_address + 4, lower_z + delta);
    }
    for (group = 0; group < 2; ++group)
    {
        source_address = actor_address + 0x2F4 + group * 8;
        destination_address = actor_address + 0x304 + group * 8;
        for (word = 0; word < 2; ++word)
        {
            address = source_address + word * 4;
            left_address = address + 3;
            lane = left_address & 3;
            value = r_masked_u32(left_address & 0xFFFFFFFC, (1 << (lane + 1)) - 1);
            value <<= (3 - lane) * 8;
            lane = address & 3;
            right = r_masked_u32(address & 0xFFFFFFFC, (0xF << lane) & 0xF);
            mask = 0xFFFFFFFF >> (lane * 8);
            values[word] = (value & ~mask) | (right >> (lane * 8));
        }
        for (word = 0; word < 2; ++word)
        {
            address = destination_address + word * 4;
            left_address = address + 3;
            lane = left_address & 3;
            w_masked_u32(left_address & 0xFFFFFFFC, values[word] >> ((3 - lane) * 8), (1 << (lane + 1)) - 1);
            lane = address & 3;
            w_masked_u32(address & 0xFFFFFFFC, values[word] << (lane * 8), (0xF << lane) & 0xF);
        }
    }
    return sub_800CB7B4(actor_address, actor_address + 0x304, actor_address + 0x30C);
}

uint32 sub_800DCD30(uint32 packet_address, uint32 color, uint32 incoming_result)
{
    /* original occurrences
     * d00a:0x800DCD30
     * d00aa:0x800DC6DC
     * opening:0x800C94D4
     * s00a:0x800D8104
     * s00aa:0x800D7EC8
     * s02a:0x800DB254
     * s02b:0x800DB490
     * s02c:0x800DAC1C
     * s02d:0x800DACD4
     * s02e:0x800DAC1C
     * s03b:0x800D12F0
     * s04b:0x800CED3C
     * s04br:0x800CED3C
     * s07b:0x800E06AC
     * s08a:0x800D0564
     * s08b:0x800D9A70
     * s08br:0x800D9A68
     * s08c:0x800CE768
     * s08cr:0x800CE0F4
     * s11g:0x800CB874
     * s17a:0x800CB6E4
     * s17ar:0x800CB6E4
     */
    w_u8(packet_address + 4, color);
    w_u8(packet_address + 5, color);
    w_u8(packet_address + 6, color);
    return incoming_result;
}

uint32 sub_800CAE2C(uint32 argument, uint32 context)
{
    uint32 actor_address;

    /* original occurrences
     * s04b:0x800CAE2C
     * s04br:0x800CAE2C
     */
    actor_address = actor_new(5, 0x2AC);
    if (!actor_address)
        return 0;
    actor_set_named(actor_address, 0x800CAC54, 0x800CACE0, 0x800E1FE8);
    if ((sint32)sub_800CAD20(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D2148(uint32 argument, uint32 context)
{
    uint32 actor_address;

    /* original occurrences
     * s10a:0x800D2148
     * s10ar:0x800D2148
     */
    actor_address = actor_new(5, 0x2AC);
    if (!actor_address)
        return 0;
    actor_set_named(actor_address, 0x800D1F70, 0x800D1FFC, 0x800E7028);
    if ((sint32)sub_800D203C(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800CA978(uint32 argument, uint32 context)
{
    uint32 actor_address;

    /* original occurrences
     * s17a:0x800CA978
     * s17ar:0x800CA978
     */
    actor_address = actor_new(5, 0x2AC);
    if (!actor_address)
        return 0;
    actor_set_named(actor_address, 0x800CA7A0, 0x800CA82C, 0x800E8AB0);
    if ((sint32)sub_800CA86C(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D5038(uint32 incoming_result)
{
    /* original occurrences
     * s04b:0x800D5038
     * s04br:0x800D5038
     */
    return preserve_result(incoming_result);
}

uint32 sub_800CB064(uint32 actor_address)
{
    uint32 command_address, initial_count, inner_count, command, value;
    uint32 outer, index, slot_address;
    sint32 command_count;

    /* original occurrences
     * d16e:0x800CB064
     * d18a:0x800C98DC
     * s00a:0x800D603C
     * s00aa:0x800D5E00
     * s01a:0x800DE6A4
     * s02a:0x800DA96C
     * s02b:0x800DABA8
     * s02c:0x800DA334
     * s02d:0x800DA3EC
     * s02e:0x800DA334
     * s03a:0x800C969C
     * s03c:0x800D1800
     * s03d:0x800CA76C
     * s03e:0x800C8900
     * s04a:0x800D7814
     * s04b:0x800C9BB4
     * s04br:0x800C9BB4
     * s04c:0x800C9290
     * s05a:0x800CAC04
     * s06a:0x800DA070
     * s07a:0x800D7684
     * s07b:0x800DCDC8
     * s07c:0x800C8E1C
     * s08a:0x800C8A84
     * s08b:0x800C945C
     * s08br:0x800C9454
     * s08c:0x800C7298
     * s08cr:0x800C7268
     * s09a:0x800C8694
     * s10a:0x800C890C
     * s10ar:0x800C890C
     * s11a:0x800CB784
     * s11b:0x800C9218
     * s11c:0x800C8524
     * s11d:0x800D2DB4
     * s11e:0x800D5964
     * s11g:0x800C9494
     * s11h:0x800C9278
     * s11i:0x800CAB2C
     * s12a:0x800CB1AC
     * s12b:0x800C8D84
     * s12c:0x800C8D78
     * s13a:0x800D5E4C
     * s14e:0x800C7BCC
     * s15a:0x800C7FC8
     * s15b:0x800C6BAC
     * s15c:0x800D5EE8
     * s16a:0x800C79FC
     * s16b:0x800C604C
     * s16c:0x800D7BE0
     * s16d:0x800D8774
     * s17a:0x800C9E08
     * s17ar:0x800C9E08
     * s18a:0x800C709C
     * s19a:0x800CC07C
     * s19b:0x800C6A34
     * vr01:0x800D5F5C
     * vr02:0x800D5F5C
     * vr03:0x800D5F5C
     * vr04:0x800D5F5C
     * vr05:0x800D5F6C
     * vr06:0x800D6EA8
     * vr07:0x800D5F5C
     * vr08:0x800D5F5C
     * vr09:0x800D86D8
     * vr10:0x800DAE68
     */
    command_address = r_u32(0x800AE174);
    command_count = r_s16(command_address + 0x16);
    if (command_count <= 0)
        return 0xFFFFFFFF;
    command_address += 0x10;
    initial_count = r_u32(actor_address + 0x30);
    outer = 0;
    do
    {
        if ((sint32)initial_count > 0)
        {
            command = r_u16(command_address + 8);
            inner_count = r_u32(actor_address + 0x30);
            index = 0;
            slot_address = actor_address;
            do
            {
                value = r_u32(slot_address + 0x20);
                if (command == value)
                    return index;
                ++index;
                slot_address += 4;
            } while ((sint32)index < (sint32)inner_count);
        }
        ++outer;
        command_address += 2;
    } while ((sint32)outer < command_count);
    return 0xFFFFFFFF;
}

uint32 sub_800DA3B4(uint32 actor_address)
{
    /* original occurrences
     * s02c:0x800DA3B4
     * s02e:0x800DA3B4
     */
    return sub_800CB064(actor_address);
}

uint32 sub_800C9C34(uint32 actor_address)
{
    /* original occurrences
     * s04b:0x800C9C34
     * s04br:0x800C9C34
     */
    return sub_800CB064(actor_address);
}

uint32 sub_800C898C(uint32 actor_address)
{
    /* original occurrences
     * s10a:0x800C898C
     * s10ar:0x800C898C
     */
    return sub_800CB064(actor_address);
}

uint32 sub_800C9E88(uint32 actor_address)
{
    /* original occurrences
     * s17a:0x800C9E88
     * s17ar:0x800C9E88
     */
    return sub_800CB064(actor_address);
}

uint32 sub_800D5FDC(uint32 actor_address)
{
    /* original occurrences
     * vr01:0x800D5FDC
     * vr02:0x800D5FDC
     * vr03:0x800D5FDC
     * vr04:0x800D5FDC
     * vr07:0x800D5FDC
     * vr08:0x800D5FDC
     */
    return sub_800CB064(actor_address);
}

uint32 sub_800C6B5C(uint32 actor_address, uint32 incoming_result)
{
    uint32 result, pointer;

    /* original occurrences
     * d00a:0x800C6B5C
     * d00aa:0x800C6B4C
     * s00a:0x800C6FBC
     * s00aa:0x800C6D80
     * s01a:0x800C9D10
     * s02a:0x800C8F50
     * s02b:0x800C918C
     * s02c:0x800C8F44
     * s02d:0x800C9148
     * s02e:0x800C8F44
     * s04a:0x800C8C48
     * s06a:0x800C8DCC
     * s07a:0x800C8AB8
     * s07a:0x800D89C0
     * s11e:0x800C7404
     * s13a:0x800C7280
     * s15c:0x800C7478
     * s16c:0x800C67F0
     * s16d:0x800C6C0C
     * vr01:0x800C76B8
     * vr02:0x800C76B8
     * vr03:0x800C76B8
     * vr04:0x800C76B8
     * vr05:0x800C76C8
     * vr06:0x800C8604
     * vr07:0x800C76B8
     * vr08:0x800C76B8
     * vr09:0x800C775C
     * vr10:0x800C7884
     */
    pointer = r_u32(actor_address + 0x9DC);
    sub_80034BDC(pointer, incoming_result);
    result = release_character_control(actor_address + 0x20);
    result = release_character_object(actor_address + 0x9C, result);
    result = release_character_object(actor_address + 0x7A4, result);
    pointer = r_u32(actor_address + 0x900);
    sub_8002ECBC(pointer, result);
    pointer = r_u32(actor_address + 0xAF8);
    sub_8001543C(pointer);
    pointer = r_u32(actor_address + 0xAF0);
    return sub_8001543C(pointer);
}

uint32 sub_800C8FB0(uint32 actor_address, uint32 incoming_result)
{
    /* original occurrences
     * s02c:0x800C8FB0
     * s02e:0x800C8FB0
     */
    return sub_800C6B5C(actor_address, incoming_result);
}

uint32 sub_800C7724(uint32 actor_address, uint32 incoming_result)
{
    /* original occurrences
     * vr01:0x800C7724
     * vr02:0x800C7724
     * vr03:0x800C7724
     * vr04:0x800C7724
     * vr07:0x800C7724
     * vr08:0x800C7724
     */
    return sub_800C6B5C(actor_address, incoming_result);
}

uint32 sub_800C9AB0(uint32 actor_address, uint32 incoming_result)
{
    uint32 result, pointer, procedure, value;
    GCL_ARGUMENTS arguments;

    /* original occurrences
     * s07c:0x800C9AB0
     * s09a:0x800CC3D4
     */
    pointer = r_u32(actor_address + 0x984);
    sub_80034BDC(pointer, incoming_result);
    result = release_character_control(actor_address + 0x20);
    result = release_character_object(actor_address + 0x9C, result);
    result = release_character_object(actor_address + 0x798, result);
    pointer = r_u32(actor_address + 0x8F0);
    sub_8002ECBC(pointer, result);
    pointer = r_u32(actor_address + 0xA8C);
    request_actor_destruction(pointer);
    procedure = r_u32(actor_address + 0xC3C);
    if ((sint32)procedure < 0)
        return 1;
    arguments.count = 1;
    arguments.values = xport_host_ref(&value);
    pointer = r_u32(actor_address + 0x8F0);
    value = r_s16(pointer + 0x26);
    procedure = r_u32(actor_address + 0xC3C);
    return gcl_exec_procedure_unconditionally(procedure, xport_host_ref(&arguments));
}

uint32 sub_800D0CA8(uint32 actor_address)
{
    uint32 index, offset;

    /* original occurrences
     * s10a:0x800D0CA8
     * s10ar:0x800D0CA8
     */
    for (index = 0; index < 8; ++index) {
        offset = index << 4;
        if (r_u32(0x800E7A74 + offset) == 0) {
            w_u32(0x800E7A74 + offset, actor_address);
            w_u32(0x800E7A6C + offset, 2);
            return index;
        }
    }
    return 0xFFFFFFFF;
}

uint32 sub_800D0D04(uint32 index)
{
    uint32 offset;

    /* original occurrences
     * s10a:0x800D0D04
     * s10ar:0x800D0D04
     */
    offset = index << 4;
    w_u32(0x800E7A74 + offset, 0);
    w_u32(0x800E7A6C + offset, 1);
    return 1;
}

uint32 sub_800D26BC(uint32 actor_address)
{
    uint32 index, pointer, record_address, value, result;

    /* original occurrences
     * s11a:0x800D3108
     * s11e:0x800DB934
     * s11i:0x800D26BC
     * s14e:0x800CF650
     */
    index = r_u8(actor_address + 0xB78);
    pointer = r_u32(actor_address + 0x4C);
    pointer = r_u32(pointer + 8);
    pointer = r_u32(pointer);
    pointer = r_u32(pointer + 0x14);
    w_u32(actor_address + 0xBF4, index | (index << 8));
    record_address = pointer + index * 24;
    value = r_u16(record_address);
    w_u16(actor_address + 0xBE0, value);
    value = r_u16(record_address + 4);
    w_u16(actor_address + 0xBE2, value);
    result = r_u32(actor_address + 0xBEC);
    value = r_u16(record_address + 2);
    w_u32(actor_address + 0xBF8, result);
    w_u16(actor_address + 0xBE4, value);
    return result;
}

uint32 sub_800C63C4(uint32 actor_address)
{
    uint32 result, pointer;

    /* original occurrences
     * d00a:0x800C63C4
     * d00aa:0x800C63B4
     * s00a:0x800C6824
     * s00aa:0x800C65E8
     * s01a:0x800C9578
     * s02a:0x800C87B8
     * s02b:0x800C89F4
     * s02c:0x800C87AC
     * s02d:0x800C89B0
     * s02e:0x800C87AC
     * s04a:0x800C84B0
     * s06a:0x800C8634
     * s07a:0x800C8320
     * s07a:0x800D80F8
     * s11e:0x800C6C6C
     * s13a:0x800C6AE8
     * s15c:0x800C6CE0
     * s16c:0x800C6058
     * s16d:0x800C6474
     * vr01:0x800C6F20
     * vr02:0x800C6F20
     * vr03:0x800C6F20
     * vr04:0x800C6F20
     * vr05:0x800C6F30
     * vr06:0x800C7E6C
     * vr07:0x800C6F20
     * vr08:0x800C6F20
     * vr09:0x800C6FC4
     * vr10:0x800C70EC
     */
    result = r_u32(0x800ADB44) & 0x200;
    if (result == 0)
        return 0;
    result = r_s16(actor_address + 0xC2C);
    if (result != 0)
        return result;
    pointer = r_u32(actor_address + 0x9DC);
    w_u32(pointer + 8, 0);
    w_u32(actor_address + 0xB98, 0);
    sub_8002777C(actor_address + 0x20, 0, pointer);
    pointer = r_u32(actor_address + 0x900);
    w_u16(actor_address + 0x9E4, 0);
    w_u16(pointer, 1);
    w_u16(actor_address + 0xC2C, 1);
    w_u32(actor_address + 0xB70, 0x10000000);
    return 0x10000000;
}

uint32 sub_800D1C10(uint32 argument, uint32 context)
{
    uint32 actor_address;

    /* original occurrences
     * s04b:0x800D1C10
     * s04br:0x800D1C10
     */
    actor_address = actor_new(5, 0x1AC);
    if (!actor_address)
        return 0;
    actor_set_named(actor_address, 0x800D16BC, 0x800D1900, 0x800E2660);
    if ((sint32)sub_800D19E8(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D8930(uint32 argument, uint32 context)
{
    uint32 actor_address;

    /* original occurrences
     * s04b:0x800D8930
     * s04br:0x800D8930
     */
    actor_address = actor_new(5, 0x978);
    if (!actor_address)
        return 0;
    actor_set_named(actor_address, 0x800D8124, 0x800D84D4, 0x800E2728);
    if ((sint32)sub_800D85E0(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800DDF68(uint32 argument, uint32 context)
{
    uint32 actor_address;

    /* original occurrences
     * s04b:0x800DDF68
     * s04br:0x800DDF68
     */
    actor_address = actor_new(5, 0x744);
    if (!actor_address)
        return 0;
    actor_set_named(actor_address, 0x800DD9D0, 0x800DDBD0, 0x800E2854);
    if ((sint32)sub_800DDC80(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D8B10(uint32 packet_address, uint32 texture_address)
{
    uint32 code, u, v, width, height, right, bottom, page, clut;

    /* original occurrences
     * s08b:0x800D8B10
     * s08br:0x800D8B08
     */
    w_u8(packet_address + 3, 9);
    w_u8(packet_address + 7, 0x2C);
    code = r_u8(packet_address + 7);
    w_u8(packet_address + 4, 0x80);
    w_u8(packet_address + 5, 0x80);
    w_u8(packet_address + 6, 0x80);
    w_u8(packet_address + 7, code | 2);
    u = r_u8(texture_address + 8);
    width = r_u8(texture_address + 0xA);
    v = r_u8(texture_address + 9);
    height = r_u8(texture_address + 0xB);
    right = u + width;
    w_u8(packet_address + 0xD, v);
    w_u8(packet_address + 0x15, v);
    bottom = v + height;
    w_u8(packet_address + 0xC, u);
    w_u8(packet_address + 0x14, right);
    w_u8(packet_address + 0x1C, u);
    w_u8(packet_address + 0x1D, bottom);
    w_u8(packet_address + 0x24, right);
    w_u8(packet_address + 0x25, bottom);
    page = r_u16(texture_address + 4);
    w_u16(packet_address + 0x16, page);
    page = r_u16(packet_address + 0x16);
    clut = r_u16(texture_address + 6);
    page = (page & 0xFF9F) | 0x20;
    w_u16(packet_address + 0xE, clut);
    w_u16(packet_address + 0x16, page);
    return page;
}

uint32 sub_800C6EB4(uint32 actor_address, uint32 ordering_address, uint32 color)
{
    uint32 packet_address;
    uint32 mode_address;
    uint32 packet_tag;
    uint32 head_tag;
    uint32 frame;
    uint32 result;

    /* original occurrences
     * s01a:0x800C6EB4
     * s03d:0x800C8CE4
     */
    frame = r_u32(0x800AE0A0);
    packet_address = actor_address + (frame << 4) + 0x1D8C;
    w_u8(packet_address + 3, 3);
    w_u32(packet_address + 4, (color << 16) | (color << 8) | color);
    w_u8(packet_address + 7, 0x62);
    w_u16(packet_address + 0x0C, 320);
    packet_tag = r_u32(packet_address);
    w_u16(packet_address + 8, 0);
    w_u16(packet_address + 0x0A, 0);
    w_u16(packet_address + 0x0E, 240);
    head_tag = r_u32(ordering_address);
    w_u32(packet_address, (packet_tag & 0xFF000000) | (head_tag & 0x00FFFFFF));
    head_tag = r_u32(ordering_address);
    frame = r_u32(0x800AE0A0);
    mode_address = actor_address + (frame << 3) + 0x1DAC;
    w_u32(ordering_address, (head_tag & 0xFF000000) | (packet_address & 0x00FFFFFF));
    w_u8(mode_address + 3, 1);
    packet_tag = r_u32(mode_address);
    w_u32(mode_address + 4, 0xE1000640);
    head_tag = r_u32(ordering_address);
    w_u32(mode_address, (packet_tag & 0xFF000000) | (head_tag & 0x00FFFFFF));
    head_tag = r_u32(ordering_address);
    result = (head_tag & 0xFF000000) | (mode_address & 0x00FFFFFF);
    w_u32(ordering_address, result);
    return result;
}

uint32 sub_800C9224(void)
{
    uint32 descriptor[6];
    uint32 pixels_address, first, second, bytes;
    uint32 *pixels;
    sint32 width, height;
    PSX_RECT *texture_rectangle;
    PSX_RECT palette_rectangle;

    /* original occurrences
     * selectvr:0x800CD09C
     * vrdemo:0x800C9224
     */
    lookup_texture_resource(descriptor, 43, 42);
    pixels_address = descriptor[0];
    width = r_s16(0x800C5C58);
    height = r_s16(0x800C5C5A);
    bytes = width > 0 && height > 0 ? (uint32)width * (uint32)height * 2 : 0;
    bytes = (bytes + 3) & ~3u;
    texture_rectangle = (PSX_RECT *)psx_addr(0x800C5C54, 8);
    pixels = (uint32 *)psx_addr(pixels_address, bytes);
    LoadImagePSX(texture_rectangle, pixels);
    first = r_u32(0x800C5C54);
    first = r_u32(0x800C5C54);
    second = r_u32(0x800C5C58);
    second = r_u32(0x800C5C58);
    palette_rectangle.x = (sint16)first;
    palette_rectangle.y = (sint16)(first >> 16);
    palette_rectangle.w = (sint16)second;
    palette_rectangle.h = (sint16)(second >> 16);
    pixels_address = descriptor[1];
    height = r_u16(0x800C5C5A);
    palette_rectangle.w = 16;
    palette_rectangle.h = 1;
    palette_rectangle.y = (sint16)((uint16)palette_rectangle.y + (uint32)height);
    pixels = (uint32 *)psx_addr(pixels_address, 32);
    LoadImagePSX(&palette_rectangle, pixels);
    return ((uint32)(sint32)palette_rectangle.y << 6) | (((uint16)palette_rectangle.x >> 4) & 0x3F);
}

uint64 sub_800E20BC(uint32 actor_address)
{
    uint32 index;
    uint32 first;
    uint32 second;
    uint32 address;
    uint32 lane;

    /* original occurrences
     * vr01:0x800E20BC
     * vr02:0x800E20BC
     * vr03:0x800E20BC
     * vr04:0x800E20BC
     * vr07:0x800E20BC
     * vr08:0x800E20BC
     */
    for (index = 0; index < 4; ++index)
    {
        initialize_menu_texture_pair(0x800C6810 + index * 120, 0, 0);
    }
    w_u16(actor_address + 0x24, 0);
    w_u16(actor_address + 0x22, 3);
    w_u16(actor_address + 0x20, 0);
    first = r_u32(0x800C6828);
    first = r_u32(0x800C6828);
    second = r_u32(0x800C682C);
    second = r_u32(0x800C682C);
    address = actor_address + 0x3B;
    lane = address & 3;
    w_masked_u32(address & 0xFFFFFFFC, first >> ((3 - lane) * 8), (1 << (lane + 1)) - 1);
    address = actor_address + 0x38;
    lane = address & 3;
    w_masked_u32(address & 0xFFFFFFFC, first << (lane * 8), (0xF << lane) & 0xF);
    address = actor_address + 0x3F;
    lane = address & 3;
    w_masked_u32(address & 0xFFFFFFFC, second >> ((3 - lane) * 8), (1 << (lane + 1)) - 1);
    address = actor_address + 0x3C;
    lane = address & 3;
    w_masked_u32(address & 0xFFFFFFFC, second << (lane * 8), (0xF << lane) & 0xF);
    return ((uint64)second << 32) | first;
}

uint32 sub_800DB0AC(uint32 actor_address, uint32 texture_hash, uint32 packet_address, uint32 x, uint32 y)
{
    uint32 texture_address;
    uint32 page;
    uint32 coordinate;
    uint32 color_index;
    uint32 color;
    uint32 blue;
    uint32 palette;

    /* original occurrences
     * vr01:0x800DB0AC
     * vr02:0x800DB0AC
     * vr03:0x800DB0AC
     * vr04:0x800DB0AC
     * vr07:0x800DB0AC
     * vr08:0x800DB0AC
     */
    texture_address = find_texture(texture_hash);
    page = r_u16(texture_address + 4);
    w_u32(packet_address, 0x05000000);
    w_u8(packet_address + 11, 0x64);
    w_u32(packet_address + 4, (page & 0x9FF) | 0xE1000200);
    coordinate = r_u8(texture_address + 8);
    w_u8(packet_address + 16, coordinate);
    coordinate = r_u8(texture_address + 9);
    w_u8(packet_address + 17, coordinate);
    color_index = r_u32(actor_address + 0x80);
    color = r_u32(0x800C5D64 + color_index * 12);
    w_u8(packet_address + 8, color);
    color_index = r_u32(actor_address + 0x80);
    color = r_u32(0x800C5D68 + color_index * 12);
    w_u8(packet_address + 9, color);
    color_index = r_u32(actor_address + 0x80);
    blue = r_u32(0x800C5D6C + color_index * 12);
    w_u16(packet_address + 20, 160);
    w_u16(packet_address + 12, x);
    w_u16(packet_address + 14, y);
    w_u16(packet_address + 22, 224);
    w_u8(packet_address + 10, blue);
    palette = r_u16(texture_address + 6);
    w_u16(packet_address + 18, palette);
    return palette;
}

uint32 sub_800DB1D4(uint32 actor_address)
{
    uint32 index;
    uint32 coordinate_address;
    uint32 coordinate;
    uint32 packet_address;
    uint32 name_address;
    uint32 texture_hash;
    uint32 next;
    uint32 side;
    uint32 quotient;
    uint32 product;

    /* original occurrences
     * vr01:0x800DB1D4
     * vr02:0x800DB1D4
     * vr03:0x800DB1D4
     * vr04:0x800DB1D4
     * vr07:0x800DB1D4
     * vr08:0x800DB1D4
     */
    coordinate_address = actor_address + 0x30;
    for (index = 0; index < 3; ++index)
    {
        coordinate = r_u16(coordinate_address);
        w_u16(coordinate_address, coordinate - 1);
        coordinate_address += 24;
    }
    if (r_u32(actor_address + 0x6C) != 160)
    {
        return 160;
    }
    index = r_u32(actor_address + 0x74);
    side = r_u32(actor_address + 0x70);
    packet_address = actor_address + index * 24 + 0x24;
    name_address = side ? 0x800E38E0 : 0x800E38EC;
    texture_hash = string_code(name_address);
    sub_800DB0AC(actor_address, texture_hash, packet_address, 160, 0xFFFFFF90);
    next = r_u32(actor_address + 0x74) + 1;
    w_u32(actor_address + 0x6C, 0);
    side = r_u32(actor_address + 0x70);
    w_u32(actor_address + 0x70, (side + 1) & 1);
    quotient = (uint32)((sint32)next / 3);
    product = quotient * 3;
    w_u32(actor_address + 0x74, next - product);
    return product;
}

uint32 sub_800DB2D0(uint32 actor_address)
{
    uint32 result;
    uint32 frame;
    uint32 primitive_address;
    uint32 source_address;
    uint32 destination_address;
    uint32 index;
    uint32 word0;
    uint32 word1;
    uint32 word2;
    uint32 word3;

    /* original occurrences
     * vr01:0x800DB2D0
     * vr02:0x800DB2D0
     * vr03:0x800DB2D0
     * vr04:0x800DB2D0
     * vr07:0x800DB2D0
     * vr08:0x800DB2D0
     */
    sub_800DB1D4(actor_address);
    result = r_u32(actor_address + 0x7C);
    if (result != 0)
    {
        return result;
    }
    frame = r_u32(0x800AE0A0);
    primitive_address = r_u32(actor_address + 0x20);
    destination_address = r_u32(primitive_address + (frame << 2) + 0x40);
    source_address = actor_address + 0x24;
    for (index = 0; index < 3; ++index)
    {
        word0 = r_u32(source_address);
        word1 = r_u32(source_address + 4);
        word2 = r_u32(source_address + 8);
        word3 = r_u32(source_address + 12);
        w_u32(destination_address, word0);
        w_u32(destination_address + 4, word1);
        w_u32(destination_address + 8, word2);
        w_u32(destination_address + 12, word3);
        word0 = r_u32(source_address + 16);
        word1 = r_u32(source_address + 20);
        w_u32(destination_address + 16, word0);
        w_u32(destination_address + 20, word1);
        w_u16(destination_address, 0xE800);
        destination_address += 24;
        source_address += 24;
    }
    result = r_u32(actor_address + 0x6C) + 1;
    w_u32(actor_address + 0x6C, result);
    return result;
}

uint32 sub_800DB754(uint32 actor_address)
{
    uint32 step;
    uint32 first_texture;
    uint32 first_v_texture;
    uint32 second_u_texture;
    uint32 texture;
    uint32 red;
    uint32 green;
    uint32 blue;
    uint32 u;
    uint32 v;
    uint32 final_v;
    uint32 frame;

    /* original occurrences
     * vr01:0x800DB754
     * vr02:0x800DB754
     * vr03:0x800DB754
     * vr04:0x800DB754
     * vr07:0x800DB754
     * vr08:0x800DB754
     */
    step = (uint32)(r_s32(actor_address + 0xCC) / 2);
    sub_800DB584(actor_address);
    first_texture = r_u32(actor_address + 0xC4);
    first_v_texture = r_u32(actor_address + 0xC4);
    red = r_u32(actor_address + 0xD8);
    green = r_u32(actor_address + 0xDC);
    blue = r_u32(actor_address + 0xE0);
    u = r_u8(first_texture + 8);
    second_u_texture = r_u32(actor_address + 0xC4);
    w_u8(actor_address + 0x40, u + step);
    w_u8(actor_address + 0x30, u + step);
    v = r_u8(first_v_texture + 9);
    texture = r_u32(actor_address + 0xC4);
    w_u8(actor_address + 0x39, v + step);
    w_u8(actor_address + 0x31, v + step);
    u = r_u8(texture + 8);
    v = r_u8(texture + 9);
    w_u8(actor_address + 0x28, red);
    w_u8(actor_address + 0x29, green);
    w_u8(actor_address + 0x2A, blue);
    w_u8(actor_address + 0x48, u - 97);
    w_u8(actor_address + 0x38, u - 97);
    w_u8(actor_address + 0x49, v + 111);
    w_u8(actor_address + 0x41, v + 111);
    u = r_u8(second_u_texture + 8);
    w_u8(actor_address + 0x61, 112);
    w_u8(actor_address + 0x59, 112);
    texture = r_u32(actor_address + 0xC4);
    w_u8(actor_address + 0x68, u + step);
    w_u8(actor_address + 0x58, u + step);
    u = r_u8(texture + 8);
    w_u8(actor_address + 0x71, 223 - step);
    w_u8(actor_address + 0x69, 223 - step);
    w_u8(actor_address + 0x70, u - 97);
    w_u8(actor_address + 0x60, u - 97);
    w_u8(actor_address + 0x50, red);
    texture = r_u32(actor_address + 0xC8);
    w_u8(actor_address + 0x51, green);
    w_u8(actor_address + 0x52, blue);
    w_u8(actor_address + 0x90, 0);
    w_u8(actor_address + 0x80, 0);
    v = r_u8(texture + 9);
    w_u8(actor_address + 0x89, v + step);
    w_u8(actor_address + 0x81, v + step);
    texture = r_u32(actor_address + 0xC8);
    final_v = r_u8(texture + 9);
    w_u8(actor_address + 0x98, 159 - step);
    w_u8(actor_address + 0x88, 159 - step);
    w_u8(actor_address + 0xC0, 159 - step);
    w_u8(actor_address + 0xB0, 159 - step);
    frame = r_u32(actor_address + 0xCC);
    w_u8(actor_address + 0x78, red);
    w_u8(actor_address + 0x79, green);
    w_u8(actor_address + 0x7A, blue);
    w_u8(actor_address + 0xB8, 0);
    w_u8(actor_address + 0xA8, 0);
    w_u8(actor_address + 0xB1, 0);
    w_u8(actor_address + 0xA9, 0);
    w_u8(actor_address + 0xC1, 111 - step);
    w_u8(actor_address + 0xB9, 111 - step);
    w_u8(actor_address + 0xA0, red);
    w_u8(actor_address + 0xA1, green);
    w_u8(actor_address + 0xA2, blue);
    w_u8(actor_address + 0x99, final_v + 111);
    w_u8(actor_address + 0x91, final_v + 111);
    if (frame == 177)
    {
        w_u32(actor_address + 0xCC, 0);
    }
    return 177;
}

uint32 sub_800DB8E0(uint32 actor_address)
{
    uint32 frame;
    uint32 primitive_address;
    uint32 source_address;
    uint32 destination_address;
    uint32 quad;
    uint32 group;
    uint32 offset;
    uint32 word0;
    uint32 word1;
    uint32 word2;
    uint32 word3;
    uint32 result;

    /* original occurrences
     * vr01:0x800DB8E0
     * vr02:0x800DB8E0
     * vr03:0x800DB8E0
     * vr04:0x800DB8E0
     * vr07:0x800DB8E0
     * vr08:0x800DB8E0
     */
    sub_800DB754(actor_address);
    frame = r_u32(0x800AE0A0);
    primitive_address = r_u32(actor_address + 0x20);
    destination_address = r_u32(primitive_address + (frame << 2) + 0x40);
    source_address = actor_address + 0x24;
    for (quad = 0; quad < 4; ++quad)
    {
        for (group = 0; group < 2; ++group)
        {
            offset = group * 16;
            word0 = r_u32(source_address + offset);
            word1 = r_u32(source_address + offset + 4);
            word2 = r_u32(source_address + offset + 8);
            word3 = r_u32(source_address + offset + 12);
            w_u32(destination_address + offset, word0);
            w_u32(destination_address + offset + 4, word1);
            w_u32(destination_address + offset + 8, word2);
            w_u32(destination_address + offset + 12, word3);
        }
        word0 = r_u32(source_address + 32);
        word1 = r_u32(source_address + 36);
        w_u32(destination_address + 32, word0);
        w_u32(destination_address + 36, word1);
        w_u16(destination_address, 0xE7FF);
        destination_address += 40;
        source_address += 40;
    }
    result = r_u32(actor_address + 0xCC) + 1;
    w_u32(actor_address + 0xCC, result);
    return result;
}

uint32 sub_800DB584(uint32 actor_address)
{
    /* original occurrences
     * vr01:0x800DB584
     * vr02:0x800DB584
     * vr03:0x800DB584
     * vr04:0x800DB584
     * vr07:0x800DB584
     * vr08:0x800DB584
     */
    uint32 sequence;
    uint32 next;
    uint32 current_color;
    uint32 next_color;
    uint32 current_offset;
    uint32 next_offset;
    uint32 component;
    uint32 palette;
    uint32 phase;
    uint32 table_address;
    uint32 first;
    uint32 second;
    uint32 weighted;
    uint32 color;
    uint32 frame;
    uint32 result;

    sequence = r_u32(actor_address + 0xE4);
    next = sequence + 1;
    current_color = r_u32(0x800C5E24 + (sequence << 2));
    next = (uint32)((sint32)next % 4);
    next_color = r_u32(0x800C5E24 + (next << 2));
    current_offset = current_color * 12;
    next_offset = next_color * 12;
    for (component = 0; component < 3; ++component)
    {
        palette = r_u32(actor_address + 0xD4);
        phase = r_u32(actor_address + 0xD0);
        table_address = 0x800C5D94 + palette * 36;
        first = r_u32(table_address + current_offset + component * 4);
        first *= 900 - phase;
        second = r_u32(table_address + next_offset + component * 4);
        weighted = first + second * phase;
        color = (uint32)((sint32)weighted / 900);
        w_u32(actor_address + 0xD8 + component * 4, color);
        frame = r_u32(actor_address + 0xCC);
        if ((sint32)frame < 30)
        {
            weighted = color * frame;
            w_u32(actor_address + 0xD8 + component * 4, (uint32)((sint32)weighted / 30));
        }
        else if ((sint32)frame >= 148)
        {
            weighted = color * (177 - frame);
            w_u32(actor_address + 0xD8 + component * 4, (uint32)((sint32)weighted / 30));
        }
    }
    phase = r_u32(actor_address + 0xD0) + 1;
    w_u32(actor_address + 0xD0, phase);
    if ((sint32)phase < 901)
    {
        return 1;
    }
    sequence = r_u32(actor_address + 0xE4);
    w_u32(actor_address + 0xD0, 0);
    result = (uint32)((sint32)(sequence + 1) % 4);
    w_u32(actor_address + 0xE4, result);
    return result;
}

uint32 sub_800DBAB4(uint32 actor_address, uint32 script_address)
{
    uint32 parameter_address;
    uint32 primitive_address;
    uint32 texture_hash;
    uint32 texture_address;
    uint32 frame;
    uint32 source_address;
    uint32 packet_address;
    uint32 packet;
    uint32 group;
    uint32 offset;
    uint32 first;
    uint32 second;
    uint32 third;
    uint32 fourth;

    /* original occurrences
     * vr01:0x800DBAB4
     * vr02:0x800DBAB4
     * vr03:0x800DBAB4
     * vr04:0x800DBAB4
     * vr07:0x800DBAB4
     * vr08:0x800DBAB4
     */
    w_u32(0x800AE130, script_address);
    parameter_address = gcl_get_option(116);
    if (parameter_address)
    {
        w_u32(actor_address + 0xD4, gcl_parameter_to_int(parameter_address));
    }
    else
    {
        w_u32(actor_address + 0xD4, 0);
    }
    primitive_address = graphics_new_primitive(0x812, 4, 0, 0, 0);
    if (primitive_address)
    {
        graphics_queue_primitive(primitive_address);
        w_u16(primitive_address + 0x28, r_u32(0x800AE130));
    }
    w_u32(actor_address + 0x20, primitive_address);
    texture_hash = string_code(0x800E3904);
    texture_address = find_texture(texture_hash);
    w_u32(actor_address + 0xC4, texture_address);
    texture_hash = string_code(0x800E3910);
    texture_address = find_texture(texture_hash);
    w_u32(actor_address + 0xC8, texture_address);
    texture_address = r_u32(actor_address + 0xC4);
    build_texture_quad(actor_address, texture_address, actor_address + 0x24, 0, 0, 159, 111, 0xFFFFFF60, 0xFFFFFF90);
    texture_address = r_u32(actor_address + 0xC4);
    build_texture_quad(actor_address, texture_address, actor_address + 0x4C, 0, 112, 159, 111, 0xFFFFFF60, 0);
    texture_address = r_u32(actor_address + 0xC8);
    build_texture_quad(actor_address, texture_address, actor_address + 0x74, 0, 0, 159, 111, 0, 0xFFFFFF90);
    texture_address = r_u32(actor_address + 0xC8);
    build_texture_quad(actor_address, texture_address, actor_address + 0x9C, 0, 112, 159, 111, 0, 0);
    frame = r_u32(0x800AE0A0);
    primitive_address = r_u32(actor_address + 0x20);
    w_u32(actor_address + 0xCC, 0);
    packet_address = r_u32(primitive_address + 0x40 + (frame << 2));
    source_address = actor_address + 0x24;
    for (packet = 0; packet < 4; ++packet)
    {
        for (group = 0; group < 2; ++group)
        {
            offset = group * 16;
            first = r_u32(source_address + offset);
            second = r_u32(source_address + offset + 4);
            third = r_u32(source_address + offset + 8);
            fourth = r_u32(source_address + offset + 12);
            w_u32(packet_address + offset, first);
            w_u32(packet_address + offset + 4, second);
            w_u32(packet_address + offset + 8, third);
            w_u32(packet_address + offset + 12, fourth);
        }
        first = r_u32(source_address + 32);
        second = r_u32(source_address + 36);
        w_u32(packet_address + 32, first);
        w_u32(packet_address + 36, second);
        w_u16(packet_address, 0xE7FF);
        packet_address += 40;
        source_address += 40;
    }
    return 0;
}

uint32 sub_800DB3C0(uint32 actor_address, uint32 script_address)
{
    uint32 primitive_address;
    uint32 parameter_address;
    uint32 texture_hash;
    uint32 script;

    /* original occurrences
     * vr01:0x800DB3C0
     * vr02:0x800DB3C0
     * vr03:0x800DB3C0
     * vr04:0x800DB3C0
     * vr07:0x800DB3C0
     * vr08:0x800DB3C0
     */
    w_u32(0x800AE130, script_address);
    configure_custom_primitive(24, 2, 12, 0);
    primitive_address = graphics_new_primitive(0x817, 3, 0, 0, 0);
    if (primitive_address != 0)
    {
        graphics_queue_primitive(primitive_address);
        script = r_u32(0x800AE130);
        w_u16(primitive_address + 0x28, script);
    }
    w_u32(actor_address + 0x20, primitive_address);
    w_u32(actor_address + 0x7C, 0);
    parameter_address = gcl_get_option(116);
    if (parameter_address != 0)
    {
        w_u32(actor_address + 0x80, gcl_parameter_to_int(parameter_address));
    }
    else
    {
        w_u32(actor_address + 0x80, 0);
    }
    texture_hash = string_code(0x800E38EC);
    sub_800DB0AC(actor_address, texture_hash, actor_address + 0x24, 0xFFFFFF60, 0xFFFFFF90);
    texture_hash = string_code(0x800E38E0);
    sub_800DB0AC(actor_address, texture_hash, actor_address + 0x3C, 0, 0xFFFFFF90);
    texture_hash = string_code(0x800E38EC);
    sub_800DB0AC(actor_address, texture_hash, actor_address + 0x54, 160, 0xFFFFFF90);
    return 0;
}

uint32 sub_800DB500(uint32 unused_argument, uint32 script_address)
{
    uint32 actor_address;

    /* original occurrences
     * vr01:0x800DB500
     * vr02:0x800DB500
     * vr03:0x800DB500
     * vr04:0x800DB500
     * vr07:0x800DB500
     * vr08:0x800DB500
     */
    (void)unused_argument;
    actor_address = actor_new(3, 152);
    if (actor_address == 0)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800DB2D0, 0x800DB380, 0x800E38F8);
    if ((sint32)sub_800DB3C0(actor_address, script_address) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800DD63C(uint32 unused_argument, uint32 script_address)
{
    uint32 actor_address;

    /* original occurrences
     * vr01:0x800DD63C
     * vr02:0x800DD63C
     * vr03:0x800DD63C
     * vr04:0x800DD63C
     * vr07:0x800DD63C
     * vr08:0x800DD63C
     */
    (void)unused_argument;
    actor_address = actor_new(5, 3304);
    if (actor_address == 0)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800DD1E8, 0x800DD260, 0x800E3948);
    if ((sint32)sub_800DD524(actor_address, script_address) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800E0A74(uint32 current_address, uint32 target_address, uint32 packets_address, uint32 panel_address)
{
    uint32 x;
    uint32 y;
    uint32 width;
    uint32 height;

    /* original occurrences
     * vr01:0x800E0A74
     * vr02:0x800E0A74
     * vr03:0x800E0A74
     * vr04:0x800E0A74
     * vr07:0x800E0A74
     * vr08:0x800E0A74
     */
    advance_menu_rectangle(current_address, current_address, target_address);
    x = (uint32)r_s16(current_address);
    y = (uint32)r_s16(current_address + 2);
    width = (uint32)r_s16(current_address + 4);
    height = (uint32)r_s16(current_address + 6);
    return draw_menu_frame(packets_address, panel_address, x, y, width, height);
}

uint32 sub_800D9398(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 parameter_address;
    uint32 flags;

    /* original occurrences
     * s10a:0x800D9398
     * s10ar:0x800D9398
     */
    w_u32(actor_address + 0x20, argument);
    w_u32(actor_address + 0x24, context);
    w_u32(0x800AE130, context);
    parameter_address = gcl_get_option(112);
    if (parameter_address)
    {
        w_u32(actor_address + 0x5C, gcl_parameter_to_int(parameter_address));
    }
    w_u16(actor_address + 0x2A, 0x92A0);
    w_u32(actor_address + 0x50, 0);
    w_u16(actor_address + 0x28, 0);
    w_u16(actor_address + 0x2C, 0xA628);
    sub_8006BBF8();
    flags = r_u32(0x800ADB44);
    w_u32(0x800ADB44, flags | 0x104A0000);
    return 0;
}

uint32 sub_800D9428(uint32 argument, uint32 context)
{
    uint32 actor_address;

    /* original occurrences
     * s10a:0x800D9428
     * s10ar:0x800D9428
     */
    actor_address = actor_new(4, 0x60);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D90B8, 0x800D9308, 0x800E7330);
    if ((sint32)sub_800D9398(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D20B0(uint32 argument, uint32 context)
{
    uint32 actor_address;

    /* original occurrences
     * s17a:0x800D20B0
     * s17ar:0x800D20B0
     */
    actor_address = actor_new(5, 0x21C);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D1C5C, 0x800D1E24, 0x800E8D84);
    if ((sint32)sub_800D1F78(actor_address, argument, context) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D1B7C(uint32 model_address, uint32 minimum_address, uint32 maximum_address, uint32 incoming_result)
{
    sint32 remaining;
    sint32 min_x = 32767, min_y = 32767, min_z = 32767;
    sint32 max_x = -32768, max_y = -32768, max_z = -32768;
    sint32 value;
    uint32 record_address;
    uint32 result;

    /* original occurrences
     * s17a:0x800D1B7C
     * s17ar:0x800D1B7C
     */
    result = incoming_result;
    remaining = r_s32(model_address);
    record_address = model_address + 0x28;
    while (remaining > 0)
    {
        value = r_s32(record_address);
        if (value < min_x) { min_x = value; }
        value = r_s32(record_address + 4);
        if (value < min_y) { min_y = value; }
        value = r_s32(record_address + 8);
        if (value < min_z) { min_z = value; }
        value = r_s32(record_address + 12);
        if (max_x < value) { max_x = value; }
        value = r_s32(record_address + 16);
        if (max_y < value) { max_y = value; }
        value = r_s32(record_address + 20);
        result = max_z < value;
        if (result) { max_z = value; }
        --remaining;
        record_address += 0x58;
    }
    w_u16(minimum_address, (uint32)min_x);
    w_u16(minimum_address + 2, (uint32)min_y);
    w_u16(minimum_address + 4, (uint32)min_z);
    w_u16(maximum_address, (uint32)max_x);
    w_u16(maximum_address + 2, (uint32)max_y);
    w_u16(maximum_address + 4, (uint32)max_z);
    return result;
}

uint32 sub_800D1E70(uint32 actor_address)
{
    uint32 target_address;
    sint32 delta_x, delta_y, delta_z;
    sint32 max_y, min_y, max_z, min_z;
    uint32 y_bits, min_bits;
    sint32 signed_y;

    /* original occurrences
     * s17a:0x800D1E70
     * s17ar:0x800D1E70
     */
    target_address = sub_8002EBF4();
    w_u32(actor_address + 0x1CC, target_address);
    if (target_address == 0)
    {
        report_assertion(0x800E8D84, 233);
    }
    delta_x = r_s16(actor_address + 0x210);
    delta_x -= r_s16(actor_address + 0x208);
    max_y = r_s16(actor_address + 0x212);
    min_y = r_s16(actor_address + 0x20A);
    w_u16(actor_address + 0x1C4, (uint32)(delta_x / 4));
    delta_y = max_y - min_y;
    max_z = r_s16(actor_address + 0x214);
    min_z = r_s16(actor_address + 0x20C);
    w_u16(actor_address + 0x1C6, (uint32)(delta_y / 4));
    delta_z = max_z - min_z;
    w_u16(actor_address + 0x1C8, (uint32)(delta_z / 4));
    sub_8002F564(target_address, 28, 0, actor_address + 0x1C4);
    sub_8002F614(target_address, 1, 0xFFFFFFFF, 20, 0, 0x800ADAF4);
    y_bits = r_u16(actor_address + 0x26);
    min_bits = r_u16(actor_address + 0x20A);
    signed_y = r_s16(actor_address + 0x26);
    w_u32(actor_address + 0x200, (uint32)signed_y);
    w_u16(actor_address + 0x26, y_bits - min_bits);
    return sub_8002ED58(target_address, actor_address + 0x24);
}

uint32 sub_800D1F78(uint32 actor_address, uint32 argument, uint32 context)
{
    uint32 control_address;
    uint32 result;
    uint32 position_parameter, direction_parameter;
    uint32 value, object_address, context_address, light_address, light_count, model_address;

    /* original occurrences
     * s17a:0x800D1F78
     * s17ar:0x800D1F78
     */
    control_address = actor_address + 0x24;
    result = sub_80026EC0(control_address, argument, context);
    if ((sint32)result < 0)
    {
        return 0xFFFFFFFF;
    }
    sub_8002776C(control_address, 0xFFFFFFFF, 0xFFFFFFFE, 0xFFFFFFFF, result);
    sub_80027784(control_address, 0, result);
    position_parameter = gcl_get_option(112);
    direction_parameter = gcl_get_option(100);
    sub_800276FC(control_address, position_parameter, direction_parameter);
    value = sub_800D10EC(101);
    w_u32(actor_address + 0x218, value);
    value = gcl_option_integer_or(114, 500);
    w_u32(actor_address + 0x204, value);
    value = sub_800D10EC(109);
    sub_800369B8(actor_address + 0xA0, value, 0x57, 0);
    sub_8001C6F0(control_address, actor_address + 0x2C);
    object_address = r_u32(actor_address + 0xA0);
    sub_8001C824(object_address);
    context_address = r_u32(actor_address + 0x50);
    light_address = r_u32(context_address + 12);
    object_address = r_u32(actor_address + 0xA0);
    light_count = r_u32(light_address);
    sub_80033DE8(object_address, light_address + 4, light_count);
    object_address = r_u32(actor_address + 0xA0);
    model_address = r_u32(object_address + 0x24);
    sub_800D1B7C(model_address, actor_address + 0x208, actor_address + 0x210, object_address);
    sub_800D1E70(actor_address);
    w_u32(actor_address + 0x20, context);
    w_u32(actor_address + 0x1F8, 0);
    w_u32(actor_address + 0x1F4, 0);
    w_u32(actor_address + 0x1FC, 0);
    return 0;
}

uint32 sub_800D1E24(uint32 actor_address)
{
    uint32 result;
    uint32 object_address, target_address;

    /* original occurrences
     * s17a:0x800D1E24
     * s17ar:0x800D1E24
     */
    result = release_character_control(actor_address + 0x24);
    object_address = r_u32(actor_address + 0xA0);
    result = graphics_release_auxiliary_buffer(object_address, result);
    result = release_character_object(actor_address + 0xA0, result);
    target_address = r_u32(actor_address + 0x1CC);
    return sub_8002ECBC(target_address, result);
}

uint32 sub_800D5490(uint32 actor_address, uint32 matrix_address, uint32 flags, uint32 duration)
{
    uint32 context;
    uint32 first, second, third, fourth;

    /* original occurrences
     * s17a:0x800D5490
     * s17ar:0x800D5490
     */
    context = r_u32(0x800AE130);
    w_u32(actor_address + 0x4C, matrix_address);
    w_u32(actor_address + 0x20, context);
    first = r_u32(matrix_address);
    second = r_u32(matrix_address + 4);
    third = r_u32(matrix_address + 8);
    fourth = r_u32(matrix_address + 12);
    w_u32(actor_address + 0x2C, first);
    w_u32(actor_address + 0x30, second);
    w_u32(actor_address + 0x34, third);
    w_u32(actor_address + 0x38, fourth);
    first = r_u32(matrix_address + 16);
    second = r_u32(matrix_address + 20);
    third = r_u32(matrix_address + 24);
    fourth = r_u32(matrix_address + 28);
    w_u32(actor_address + 0x3C, first);
    w_u32(actor_address + 0x40, second);
    w_u32(actor_address + 0x44, third);
    w_u32(actor_address + 0x48, fourth);
    w_u32(actor_address + 0x58, flags);
    w_u32(actor_address + 0x5C, duration);
    sub_800D5770(actor_address);
    w_u32(actor_address + 0x60, 80);
    return 0;
}

uint32 sub_800D5520(uint32 matrix_address, uint32 flags, uint32 duration)
{
    uint32 actor_address;

    /* original occurrences
     * s17a:0x800D5520
     * s17ar:0x800D5520
     */
    actor_address = actor_new(5, 0x1AC);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D536C, 0x800D5450, 0x800E8DE8);
    if ((sint32)sub_800D5490(actor_address, matrix_address, flags, duration) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800DFA68(uint32 actor_address, uint32 matrix_address, uint32 flags, uint32 duration)
{
    uint32 context;
    uint32 first, second, third, fourth;

    /* original occurrences
     * s17a:0x800DFA68
     * s17ar:0x800DFA68
     */
    context = r_u32(0x800AE130);
    w_u32(actor_address + 0x4C, matrix_address);
    w_u32(actor_address + 0x20, context);
    first = r_u32(matrix_address);
    second = r_u32(matrix_address + 4);
    third = r_u32(matrix_address + 8);
    fourth = r_u32(matrix_address + 12);
    w_u32(actor_address + 0x2C, first);
    w_u32(actor_address + 0x30, second);
    w_u32(actor_address + 0x34, third);
    w_u32(actor_address + 0x38, fourth);
    first = r_u32(matrix_address + 16);
    second = r_u32(matrix_address + 20);
    third = r_u32(matrix_address + 24);
    fourth = r_u32(matrix_address + 28);
    w_u32(actor_address + 0x3C, first);
    w_u32(actor_address + 0x40, second);
    w_u32(actor_address + 0x44, third);
    w_u32(actor_address + 0x48, fourth);
    w_u32(actor_address + 0x58, flags);
    w_u32(actor_address + 0x5C, duration);
    sub_800DFD48(actor_address);
    w_u32(actor_address + 0x60, 80);
    return 0;
}

uint32 sub_800DFAF8(uint32 matrix_address, uint32 flags, uint32 duration)
{
    uint32 actor_address;

    /* original occurrences
     * s17a:0x800DFAF8
     * s17ar:0x800DFAF8
     */
    actor_address = actor_new(5, 0x1EC);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800DF944, 0x800DFA28, 0x800E9020);
    if ((sint32)sub_800DFA68(actor_address, matrix_address, flags, duration) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D02E4(uint32 position_address, uint32 direction_address, uint32 parameter)
{
    uint32 actor_address;

    /* original occurrences
     * s04b:0x800D02E4
     * s04br:0x800D02E4
     */
    actor_address = actor_new(4, 0x3C0);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800CF6C8, 0x800CFCC4, 0x800E2638);
    if ((sint32)sub_800CFFDC(actor_address, position_address, direction_address, parameter) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800CCC8C(uint32 position_address, uint32 direction_address, uint32 parameter)
{
    uint32 actor_address;

    /* original occurrences
     * s17a:0x800CCC8C
     * s17ar:0x800CCC8C
     */
    actor_address = actor_new(4, 0x3C0);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800CC070, 0x800CC66C, 0x800E8B08);
    if ((sint32)sub_800CC984(actor_address, position_address, direction_address, parameter) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800E43E0(uint32 matrix_address, uint32 direction_address, uint32 parameter)
{
    uint32 actor_address;

    /* original occurrences
     * s17a:0x800E43E0
     * s17ar:0x800E43E0
     */
    actor_address = actor_new(5, 0x3B8);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800E3BCC, 0x800E41E8, 0x800E909C);
    if ((sint32)sub_800E4234(actor_address, matrix_address, direction_address, parameter) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}

uint32 sub_800D7864(uint32 position_address, uint32 parameter, uint32 mode)
{
    uint32 actor_address;

    /* original occurrences
     * vr01:0x800D7864
     * vr02:0x800D7864
     * vr03:0x800D7864
     * vr04:0x800D7864
     * vr07:0x800D7864
     * vr08:0x800D7864
     */
    actor_address = actor_new(5, 0x108);
    if (!actor_address)
    {
        return 0;
    }
    actor_set_named(actor_address, 0x800D7358, 0x800D7504, 0x800E3830);
    if ((sint32)sub_800D7524(actor_address, position_address, parameter, mode) < 0)
    {
        request_actor_destruction(actor_address);
        return 0;
    }
    return actor_address;
}
