typedef struct {s32 pad0,pad4,handle;u8 padC[16];s32 *data;} SearchContext;
extern s32 cri_utf_get_s32(s32,s32,s32),cpk_utf_get_u16_by_name(s32,s32,const char*);
extern char D_0895406C[];
s32 cpk_gtoc_find_id_in_range(s32 start,s32 end,SearchContext *context,u16 *key){s32 i;u16 id=*key;for(i=start;i<=end;i++){if(id==cpk_utf_get_u16_by_name(*context->data,cri_utf_get_s32(context->handle,cri_utf_get_s32(context->handle,i,3),2),D_0895406C))return i;}return -1;}