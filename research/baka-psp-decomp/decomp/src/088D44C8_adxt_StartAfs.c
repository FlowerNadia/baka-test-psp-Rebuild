typedef struct {u8 pad0; volatile u8 state,flag;u8 pad3;u32 pad4; s32 enabled;u8 padC[0x54];volatile s16 handle;u8 pad62[0x46];volatile u8 active;u8 padA9[3];s32 afs;volatile s32 source,offset,size,extra;} ADXT;
extern void adxt_stop_player(ADXT*),adxt_set_zero_skip(ADXT*,s32),adx_report_error(char*),adx_report_error_pair(char*,char*);
extern s32 adxf_get_member_info(s32,s32,s32,s32*,s32*,s32*);
extern void adx_format_afs_id_pair(s32,s32,char*,s32);
extern char D_0894FD0C[],D_0894FD30[];
void adxt_StartAfs(ADXT *a,s32 x,s32 y){char text[16];s32 out[3];if(__builtin_expect(!a,0)){adx_report_error(D_0894FD30);return;} {adxt_stop_player(a);if(!adxf_get_member_info(x,y,a->afs,&out[0],&out[1],&out[2])){if(!a->enabled){adx_format_afs_id_pair(x,y,text,16);adx_report_error_pair(D_0894FD0C,text);a->state=6;a->handle=-1;}else{s32 sz=out[1],ex=out[2],of=out[0],src=a->afs;a->flag=1;a->state=1;a->active=1;a->source=src;a->offset=of;a->size=sz;a->extra=ex;adxt_set_zero_skip(a,0);}}}}