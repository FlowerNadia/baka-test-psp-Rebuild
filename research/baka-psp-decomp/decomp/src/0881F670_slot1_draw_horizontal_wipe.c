typedef struct C3Vertex {u32 uv;union {u32 color;struct{u8 r,g,b,alpha;} c;};s16 x,y,z,pad;} C3Vertex;
typedef struct C3Rect {s16 a,b,c,d;} C3Rect;
typedef struct C3Entry {u8 p[11];u8 flag;u8 pC[16];u32 color;u8 p20[20];s32 mode;u8 p38[72];} C3Entry;
typedef struct C3Data {C3Entry entries[7];u8 p380[0x1E];u16 alpha;u8 p3a0[20];s16 progress;} C3Data;
typedef s32 M2C_UNK;

s32 slot_resolve_vertex_depth(u8);
void render_set_vertex_depth(u16);
void texture_bind_direct(void *,s32,s32);
M2C_UNK draw_textured_tile(C3Vertex *, C3Rect *, s32, s32);
M2C_UNK render_draw_2d_triangle_strip(C3Vertex *,s32);
void render_prepare_untextured_2d(void);
M2C_UNK render_submit_triangle_strip(C3Vertex *,s32);
extern M2C_UNK D_08958030;
extern C3Rect D_089586F8;
extern C3Vertex D_08958700;
extern C3Vertex D_08958710[6];
extern C3Data D_0896AC30;
extern M2C_UNK D_11001E0;
extern M2C_UNK D_FFFFFF;

static inline s32 cap255(s32 v){s32 result=255;if(v<256)result=v;return result;}
void slot1_draw_horizontal_wipe(u8 arg0, u8 arg1, u32 arg2, s16 arg3, s16 arg4, s8 arg5, u8 arg6) {
    s32 temp_4_2;
    s32 temp_4_3;
    s32 temp_5_3;
    s32 temp_5_5;
    s32 temp_5_6;
    s32 var_4_5;
    s32 width; s32 progress;
    s32 temp_11;
    s32 temp_17;
    s32 temp_2;
    s32 temp_5_2;
    s32 temp_5_4;
    s32 var_5_3;
    s32 temp_4;
    s8 var_30;
    s32 var_4;
    s32 var_5;
    s32 var_5_2;
    u32 temp_5;

    var_30 = arg5;
    if (arg0 == 1) {
        temp_2 = slot_resolve_vertex_depth(arg0);
        if (temp_2 != 0) {
            temp_5 = (u32) (arg2 * 0x1E0) >> 8;
            width=(s16)temp_5;
            var_5 = 0;
            if (arg2 == 0x100) {
                var_5 = (D_0896AC30.alpha + 0x10) & 0xFFFF;
            }
            var_4=cap255(var_5);
            temp_5_2 = width * 0xFF;
            temp_4=(u16)(temp_5_2/128);
            var_5_2=cap255(temp_4);
            if (width < 0x80) {
                D_0896AC30.progress = 0;
            } else if (width == 0x1E0) {
                D_0896AC30.progress = (s16) (D_0896AC30.progress + 0x10);
                if (D_0896AC30.progress >= 0x1E1) {
                    D_0896AC30.progress = 0x1E0;
                }
            } else {
                D_0896AC30.progress = (s16) (width - 0x80);
            }
            progress=D_0896AC30.progress;
            if ((D_0896AC30.entries[arg0].mode >= 0) && (D_0896AC30.entries[arg0].mode != 0x100)) {
                var_30 = -var_30;
            }
            if (var_30 >= 0) {
                D_08958710[0].uv = 0;
                D_08958710[1].uv = 0x01100000;
                D_08958710[2].uv = (s32) progress;
                D_08958710[3].uv = (s32) ((s32) progress | 0x01100000);
                D_08958710[4].uv = (s32) width;
                D_08958710[5].uv = (s32) (width | 0x01100000);
                D_08958710[1].x = arg3;
                temp_4_2 = (s32) progress + arg3;
                D_08958710[0].x = arg3;
                D_08958710[3].x = temp_4_2;
                temp_5_3 = width + arg3;
                D_08958710[2].x = temp_4_2;
                D_08958710[5].x = temp_5_3;
                D_08958710[4].x = temp_5_3;
                D_08958710[1].c.alpha = 255;
                D_08958710[0].c.alpha = 255;
                D_08958710[3].c.alpha = var_5_2;
                D_08958710[2].c.alpha = var_5_2;
                D_08958710[5].c.alpha = var_4;
                D_08958710[4].c.alpha = var_4;
            } else {
                temp_11 = 0x1E0 - width;
                D_08958710[0].uv = temp_11;
                temp_5_4 = 0x1E0 - (s32) progress;
                D_08958710[1].uv = (s32) (temp_11 | 0x01100000);
                D_08958710[2].uv = temp_5_4;
                D_08958710[3].uv = (s32) (temp_5_4 | 0x01100000);
                D_08958710[4].uv = 0x1E0;
                D_08958710[5].uv = (s32) &D_11001E0;
                temp_5_5 = (arg3 - width) + 0x1E0;
                D_08958710[1].x = temp_5_5;
                D_08958710[0].x = temp_5_5;
                temp_4_3 = (arg3 - (s32) progress) + 0x1E0;
                D_08958710[3].x = temp_4_3;
                temp_5_6 = arg3 + 0x1E0;
                D_08958710[2].x = temp_4_3;
                D_08958710[5].x = temp_5_6;
                D_08958710[4].x = temp_5_6;
                D_08958710[1].c.alpha = var_4;
                D_08958710[0].c.alpha = var_4;
                D_08958710[3].c.alpha = var_5_2;
                D_08958710[2].c.alpha = var_5_2;
                D_08958710[5].c.alpha = 255;
                D_08958710[4].c.alpha = 255;
            }
            D_0896AC30.alpha = (u16) var_4;
            for(var_5_3=0;var_5_3<6;var_5_3+=2){D_08958710[var_5_3].y=arg4;D_08958710[var_5_3+1].y=arg4+272;}
            if(D_0896AC30.entries[arg0].color!=0){
                for(var_5_3=0;var_5_3<6;var_5_3++)D_08958710[var_5_3].color=(D_08958710[var_5_3].color&0xFF000000)|(D_0896AC30.entries[arg0].color&(u32)&D_FFFFFF);
                D_08958700.color=(D_08958700.color&0xFF000000)|(D_0896AC30.entries[arg0].color&(u32)&D_FFFFFF);
            }else{
                for(var_5_3=0;var_5_3<6;var_5_3++)D_08958710[var_5_3].color|=(u32)&D_FFFFFF;
                D_08958700.color|=(u32)&D_FFFFFF;
            }
            D_089586F8.d = 0x110;
            D_089586F8.b = 0x110;
            D_08958700.c.alpha = 0xFF;
            D_08958700.y = arg4;
            if (arg6 != 0) {
                render_set_vertex_depth(temp_2 & 0xFFFF);
                texture_bind_direct((u8*)&D_08958030+((arg0*0x48)+(arg1*0x24)), 0, 0);
                if (var_30 >= 0) {
                    render_draw_2d_triangle_strip((void*)((u8*)D_08958710+0x20), 4);
                    D_08958700.uv = 0;
                    D_08958700.x = arg3;
                    if (!(width < 0x80)) {
                        D_089586F8.c = 0x40;
                        temp_17 = (s32) progress >> 6;
                        D_089586F8.a = 0x40;
                        for(var_5_3=0;var_5_3<temp_17;var_5_3++){
                                draw_textured_tile(&D_08958700, &D_089586F8, 0, 0);
                                D_08958700.uv = (s32) (D_08958700.uv + 0x40);
                                D_08958700.x = (s16) (D_08958700.x + 0x40);
                        }
                        var_4_5 = progress & 0x3F;
                        D_089586F8.c = var_4_5;
                        D_089586F8.a = var_4_5;
                        draw_textured_tile(&D_08958700, &D_089586F8, 0, 0);
                    }
                } else {
                    render_draw_2d_triangle_strip(D_08958710, 4);
                    D_08958700.uv = (s32) (0x1E0 - (s32) progress);
                    D_08958700.x = (s16) ((arg3 - (s32) progress) + 0x1E0);
                    if (!(width < 0x80)) {
                        D_089586F8.c = 0x40;
                        temp_17 = (s32) progress >> 6;
                        D_089586F8.a = 0x40;
                        for(var_5_3=0;var_5_3<temp_17;var_5_3++){
                                draw_textured_tile(&D_08958700, &D_089586F8, 0, 0);
                                D_08958700.uv = (s32) (D_08958700.uv + 0x40);
                                D_08958700.x = (s16) (D_08958700.x + 0x40);
                        }
                        var_4_5 = progress & 0x3F;
                        D_089586F8.c = var_4_5;
                        D_089586F8.a = var_4_5;
                        draw_textured_tile(&D_08958700, &D_089586F8, 0, 0);
                    }
                }
            } else {
                render_prepare_untextured_2d();
                render_submit_triangle_strip(D_08958710, 6);
            }
            D_0896AC30.entries[arg0].flag = (s8) ((s32) progress < 0x1E0);
        }
    }
}