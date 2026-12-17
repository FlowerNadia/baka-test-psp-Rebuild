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
Slot *adxf_find_free_handle(void){Slot*p=D_08B23230,*r=0;do{Slot*q1=p+1;if(__builtin_expect(!p->active,0)){r=p;break;}Slot*q2=p+2;if(__builtin_expect(!q1->active,0)){r=q1;break;}Slot*q3=p+3;if(__builtin_expect(!q2->active,0)){r=q2;break;}Slot*q4=p+4;if(__builtin_expect(!q3->active,0)){r=q3;break;}Slot*q5=p+5;if(__builtin_expect(!q4->active,0)){r=q4;break;}Slot*q6=p+6;if(__builtin_expect(!q5->active,0)){r=q5;break;}Slot*q7=p+7;if(__builtin_expect(!q6->active,0)){r=q6;break;}if(__builtin_expect(!q7->active,0)){r=q7;break;}p+=8;}while((s32)p<(s32)(D_08B23230+16));return r;}
