extern void adxf_enter(void),adxf_leave(void);
extern s32 *D_08B23570[];
typedef struct {s8 active; char pad[51];} Slot;
extern Slot D_08B23230[16];
extern s32 D_08B23A94,D_08B23A98,D_08B23AA0,D_08AE5AEC;
extern void *D_08B23AA4;
extern s32 adxf_get_status_internal(void*);
extern void adxf_Stop(void*),adxf_close_internal(void*);
extern char D_08B23AC7[];
extern s32 adxf_begin_partition_load(s32,s32,s32,s32,s32,s32,s32,s32,u32,s32,s32);
s32 adxf_get_partition_info_size(s32 a){s32 r;adxf_enter();r=D_08B23570[a][1];adxf_leave();return r;}
Slot *adxf_find_free_handle(void){Slot*p=D_08B23230,*r=0;do{Slot*q1=p+1,*q2=p+2,*q3=p+3,*q4=p+4,*q5=p+5,*q6=p+6,*q7=p+7;if(!p->active){r=p;break;}if(!q1->active){r=q1;break;}if(!q2->active){r=q2;break;}if(!q3->active){r=q3;break;}if(!q4->active){r=q4;break;}if(!q5->active){r=q5;break;}if(!q6->active){r=q6;break;}if(!q7->active){r=q7;break;}p+=8;}while((s32)p<(s32)(D_08B23230+16));return r;}
void adxf_cancel_partition_load(void){adxf_enter();if(D_08B23AA4 && D_08B23A94>=0){if(adxf_get_status_internal(D_08B23AA4)!=1)adxf_Stop(D_08B23AA4);D_08B23A98=1;adxf_close_internal(D_08B23AA4);D_08B23AA4=0;D_08B23AA0=0;D_08AE5AEC=0;}adxf_leave();}
s32 adxf_begin_nested_partition_bytes(s32 a,s32 b,s32 c,s32 d){s32 r;adxf_enter();{union {u32 raw;struct{u32 low:5;u32 high:27;}bits;}v;v.raw=(u32)D_08B23AC7;v.raw=(v.raw>>5)<<5;r=adxf_begin_partition_load(a,b,c,0,0,0,0xfffff,d,v.raw,0x800,1);}adxf_leave();return r;}