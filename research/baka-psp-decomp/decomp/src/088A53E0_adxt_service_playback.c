typedef struct Item5 Item5;
typedef struct {void *pad[9];s32 (*query)(Item5*,s32);} Vtable5;
struct Item5 {Vtable5 *vt;};
typedef struct {s8 pad0,state;u8 pad2[2];s32 handle;u8 pad8[4];s32 other;u8 pad10[8];Item5 *items[21];s8 flag;u8 pad6D[83];s32 threshold;} Obj5;
extern s32 D_08B161F4,D_08B161F8;
extern s32 adxsjd_get_state(s32);extern s32 adxsjd_get_channel_count(s32);extern void adx_output_drain_noop(s32);extern s32 adxsjd_get_consumed_bytes(s32);extern void adxsjd_set_sample_limit(s32,s32);
void adxt_service_playback(Obj5*obj){s32 n,i;if(obj->flag==0 && obj->threshold!=0){if(adxsjd_get_consumed_bytes(obj->handle)>=obj->threshold)adxsjd_set_sample_limit(obj->handle,-1);}if(adxsjd_get_state(obj->handle)==3){n=adxsjd_get_channel_count(obj->handle);i=0;D_08B161F4=n;adx_output_drain_noop(obj->other);for(;i<n;i++){Item5*item=obj->items[i];D_08B161F8=item->vt->query(item,1);if(D_08B161F8>=64)break;}if(i==n)obj->state=4;}}