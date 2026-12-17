extern void memset(void*,s32,s32),camera_setup_projection_and_view(s32);
void card_draw_reset(void*p){*(s8*)p=0;*((s8*)p+2)=0;*((s8*)p+3)=0;*(s16*)((s8*)p+4)=0;*((s8*)p+7)=0;*((s8*)p+1)=0;memset((s8*)p+0x564,0,0x74);camera_setup_projection_and_view(0);}
void card_draw_import_id_list(u8*p,u8*src){s32 i;p[7]=0;for(i=0;i<34;i++){u8*q=(u8*)((s32)p+i);q[8]=src[i];if(q[8]!=255)p[7]++;}}
void card_draw_init_id_list(u8*p){s32 i,n;p[7]=34;n=p[7];for(i=0;i<n;i++){u8*q=(u8*)((s32)p+i);q[8]=i;}}