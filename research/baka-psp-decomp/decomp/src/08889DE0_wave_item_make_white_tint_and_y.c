extern f32 choice_wave_amplitude;void choice_anim_set_amplitude(u32 a){if(a==0xFFFFFFFF)choice_wave_amplitude=148.0f;else choice_wave_amplitude=(f32)a;}
extern s32 resource_get_slice_ptr(s32);
typedef struct{char pad[12];s32 v;}Obj3;typedef struct{char pad[48];Obj3*a;char pad2[12];Obj3*b;}Root3;extern Root3 sprite_resource_table;
s32 dialog_bind_texture_slice(void){sprite_resource_table.a->v=resource_get_slice_ptr(0);sprite_resource_table.b->v=resource_get_slice_ptr(0);return 1;}
extern s32 D_FFFFFF;
u32 wave_item_apply_tint_and_y(void*a,s32*b,s16*c){s32 v=*b;u32 q=(u32)(*(u16*)((char*)a+10)*((u32)(v&0xFF000000)>>24))/255U;*b=(q<<24)|(v&(s32)&D_FFFFFF);*c=*(s16*)((char*)a+8);return q;}
u32 wave_item_make_white_tint_and_y(void*a,s32*b,s16*c){u32 q=(u32)(*(u16*)((char*)a+10)**b)/255U;*b=(q<<24)|(s32)&D_FFFFFF;*c=*(s16*)((char*)a+8);return q;}