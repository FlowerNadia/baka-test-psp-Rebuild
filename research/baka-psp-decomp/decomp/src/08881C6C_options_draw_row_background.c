/* m2c draft; pspsnc-1.2.7503 -O2 -G0. */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

M2C_UNK sprite_set_active_resource(M2C_UNK);                     /* extern */
M2C_UNK sprite_draw_prepared_tile();                            /* extern */
M2C_UNK sprite_set_pos_color(s16, s16, M2C_UNK, s32);      /* extern */
M2C_UNK sprite_set_packed_uv(s32);                         /* extern */
M2C_UNK sprite_prepare_x_advance(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK sprite_draw_id_at(u16, s16, s16, M2C_UNK, s32); /* extern */
M2C_UNK sprite_draw_id_uv_offset_at(u16, M2C_UNK, s16, s16, M2C_UNK, s32); /* extern */
M2C_UNK sprite_draw_x_advance_at(M2C_UNK, M2C_UNK, s16, s16, M2C_UNK, s32); /* extern */
s32 sprite_get_packed_uv(M2C_UNK);                         /* extern */
s32 sprite_get_width(u16);                             /* extern */
M2C_UNK texture_bind_with_offsets(void*, M2C_UNK, M2C_UNK);       /* extern */
typedef struct {u8 pad[0xc0];u8 *ptr;} Table;extern Table sprite_resource_table;
typedef struct {s16 a,b,x,y;u8 pad[8];} Entry;extern Entry options_row_layouts[];
typedef struct {u8 pad[0xb2];u8 selected;} State;extern State options_scene_state;

void options_draw_row_background(u8 arg0, u8 arg1, s16 arg2, s16 arg3, s32 arg4) {
    s16 temp_17_2;
    s16 temp_20;
    s16 temp_6;
    s16 temp_7;
    s16 temp_17;
    s32 temp_17_3;
    s32 temp_23;
    void *temp_4;

    temp_23 = arg0;
    sprite_set_active_resource(0xC);
    texture_bind_with_offsets(sprite_resource_table.ptr + 0xC, 0, 0);
    temp_17 = temp_23 + 0x40;
    temp_4 = &options_row_layouts[temp_23];
    temp_20 = ((Entry*)temp_4)->x;
    temp_6 = arg2 + temp_20;
    temp_7 = arg3 + ((Entry*)temp_4)->y;
    if (temp_23 == options_scene_state.selected) {
        if (arg1 == 1) {
            sprite_draw_id_at(0x4A, temp_6, temp_7, 0xFFFF, arg4);
            {s16 dx=temp_20+sprite_get_width(temp_17);s16 px=arg2+dx;sprite_draw_x_advance_at(0x4B,0x18A,px,temp_7,0xFFFF,arg4);}
        } else {
        sprite_draw_id_at(temp_17, temp_6, temp_7, 0xFFFF, arg4);
        {s16 dx=temp_20+sprite_get_width(temp_17);s16 px=arg2+dx;sprite_draw_x_advance_at(0x49,0x18A,px,temp_7,0xFFFF,arg4);}
        }
    } else {
    sprite_draw_id_uv_offset_at(temp_17, 0x140000, temp_6, temp_7, 0xFFFF, arg4);
    temp_17_2 = temp_20 + sprite_get_width(temp_17);
    temp_17_3 = sprite_get_packed_uv(0x49) + 0x140000;
    sprite_set_pos_color((s16) (arg2 + temp_17_2), temp_7, 0xFFFF, arg4);
    sprite_set_packed_uv(temp_17_3);
    sprite_prepare_x_advance(0x49, 0x18A);
    sprite_draw_prepared_tile();
    }
}
