extern void sprite_set_active_resource(s32);
static inline void set_render_flag(u8 flag){sprite_set_active_resource(flag);}
extern void sprite_draw_id_at(u16,s16,s16,s32,s32);
extern void texture_bind_direct(void*,s32,s32);
extern s32 snapshot_get_last_index(s32);
extern void snapshot_bank_panel_noop(s32,s32,s32,s32);
extern void ui_counter_step_wrap_or_bounce(void*);
extern void *sprite_resource_table[];
typedef struct {s16 x,y;} Pair;
extern Pair D_0893EE18[];
typedef struct {u8 pad[2];u8 selected;u8 z3;u8 flags[8];u8 zC[2];u8 current[2];u8 mode;u8 z11[13];u16 alpha;u8 z20[2];u16 pending;u8 z24[4];s32 motion;} State;
extern State D_08ACF9F0;
extern u8 D_00FFFFFF[],D_08AD082C[],D_08AD794C[];
extern void (*snapshot_preview_draw_callbacks[])(s32,s32,s32,s32);
#define M2C_FIELD(expr,type,off) (*(type)((u8*)(expr)+(off)))
static inline s32 adjust(s32 id){if(id==20){id=D_08ACF9F0.mode==0?23:24;return (id<<16)>>16;}return (id<<16)>>16;}
void snapshot_draw_bank_panel(u8 arg0, s16 arg1, s16 arg2, u32 arg3) {
    void (*temp_8)(s32,s32,s32,s32);
    s32 i;
    u32 var_19;
    s8 var_16_2;
    s32 temp_4;
    u8 temp_21_3;
    s32 var_5;
    u8 *temp_21_2;

    var_19 = arg3;
    set_render_flag(1);
    texture_bind_direct((u8 *)sprite_resource_table[4] + 12, 0, 0);
    if (arg0 != M2C_FIELD(&D_08ACF9F0, u8 *, 2)) {
        var_19 = (((u32) (((u32) (var_19 & 0xFF000000) >> 0x18) * 0x8C) / 255U) << 0x18) | (arg3 & (u32) D_00FFFFFF);
    } else {
        var_5 = M2C_FIELD(&D_08ACF9F0, u8 *, 0x10);
        if (var_5 == 1) {
            var_5 = M2C_FIELD(&D_08ACF9F0, u16 *, 0x22);
            if ((var_5 != 0) && (arg0 != M2C_FIELD(&D_08ACF9F0, u8 *, 2))) {
                temp_4 = M2C_FIELD(&D_08ACF9F0, u16 *, 0x1E) - 0x20;
                M2C_FIELD(&D_08ACF9F0, u16 *, 0x1E) = temp_4;
                if ((temp_4 & 0xFFFF) < 0x8C) {
                    M2C_FIELD(&D_08ACF9F0, u16 *, 0x1E) = 0x8CU;
                }
                var_19 = (M2C_FIELD(&D_08ACF9F0, u16 *, 0x1E) << 0x18) | (arg3 & (u32) D_00FFFFFF);
            }
        }
        ui_counter_step_wrap_or_bounce(&D_08ACF9F0.motion);
        sprite_draw_id_at(0x12, (s16) ((arg1 - M2C_FIELD(&D_08ACF9F0, s32 *, 0x28)) + 0x16), (s16)(arg2 + 0x3E), 0xFFFF, var_19);
        sprite_draw_id_at(0x13, (s16) (arg1 + M2C_FIELD(&D_08ACF9F0, s32 *, 0x28) + 0x1B6), (s16)(arg2 + 0x3E), 0xFFFF, var_19);
    }
    for (i = 0; i < 9; i++) {
        sprite_draw_id_at(i + 3, (s16) (arg1 + D_0893EE18[i].x), (s16) (arg2 + D_0893EE18[i].y), 0xFFFF, var_19);
    }
    sprite_draw_id_at((u16)(s32)arg0, (s16) (arg1 + 0x30), (s16)(arg2 + 0x38), 0xFFFF, var_19);
    sprite_draw_id_at(2, (s16) (arg1 + 0x5C), (s16)(arg2 + 0x38), 0xFFFF, var_19);
    if (arg0 < 2) {
        temp_21_2 = (u8*)((u32)arg0+(u32)&D_08ACF9F0);
        if (temp_21_2[0xE] < 3) {
        var_16_2 = snapshot_get_last_index(arg0);
        for (i = 0; i < 3; i++) {
            if (arg0 == 1) {
                s32 sp = adjust(M2C_FIELD(temp_21_2,u8*,14)==var_16_2?20:21);
                sprite_draw_id_at(sp,(s16)(arg1 + 0xC0 + i * 8),(s16)(arg2 + 0x38),0xffff,var_19);
                var_16_2 -= 1;
                if (var_16_2 < 0) {
                    var_16_2 = 2;
                }
            } else {
                s32 sp = adjust(M2C_FIELD(temp_21_2,u8*,14)==i?20:21);
                sprite_draw_id_at(sp,(s16)(arg1 + 0xC0 + i * 8),(s16)(arg2 + 0x38),0xffff,var_19);
            }
        }
        if(M2C_FIELD((arg0*4+M2C_FIELD(temp_21_2,u8*,14)+(u32)&D_08ACF9F0),u8*,4)!=1)goto fail;
        if(M2C_FIELD((arg0*0x3800+M2C_FIELD(temp_21_2,u8*,14)*0xe00+(u32)D_08AD082C),u8*,0xdfd)==1)goto ready;
fail:
        {s32 x=((arg1+216)<<16)>>16,y=((arg2+96)<<16)>>16;sprite_draw_id_at(12,(s16)x,(s16)y,65535,var_19);}
        goto done;
ready:
                snapshot_bank_panel_noop(arg0, arg1, arg2, var_19);
                temp_21_3 = M2C_FIELD(((arg0 * 0x480) + (M2C_FIELD(temp_21_2, u8 *, 0xE) * 0x120) + (u32)D_08AD794C), u8 *, 0x104);
                if ((s32) temp_21_3 < 2) {
                    temp_8 = snapshot_preview_draw_callbacks[temp_21_3];
                    temp_8(arg0,arg1,arg2,var_19);
                }
        }
    }
done:;
}