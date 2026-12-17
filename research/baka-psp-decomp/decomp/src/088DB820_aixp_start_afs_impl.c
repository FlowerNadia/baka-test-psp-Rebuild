typedef struct {u8 pad0; volatile u8 active;char pad2[6];volatile s32 handle;char padC[0x84];volatile s32 old; volatile s32 current;char pad98[0x11E];volatile u8 flag,flag2;char pad1B8[0x1C];volatile s32 t,x,y,z;volatile s32 state;char pad1E8[0x90];volatile s32 a,b;char pad280[12];volatile s32 c;} Obj3;
extern void aixp_stop_unlocked(Obj3*),aixp_lock(void),aixp_unlock(void),aixp_report_error(char*),aix_demux_set_input_sj(s32,s32);
extern s32 adxf_get_member_info(s32,s32,void*,s32*,s32*,s32*),adxf_get_partition_path(s32);
extern char D_0894FF4C[],D_08AE5EE8[];
static inline void activate(Obj3*a,s32 one){a->active=one;a->state=one;a->flag=one;}
void aixp_start_afs_impl(Obj3 *a,s32 b,s32 c){volatile struct{s32 x,y,z;} v;s32 t;if(a){aixp_stop_unlocked(a);aixp_lock();if(adxf_get_member_info(b,c,D_08AE5EE8,&v.x,&v.y,&v.z)==0){t=adxf_get_partition_path(b);{c=v.z;s32 x=v.x,y=v.y,old=a->old;a->z=c;a->t=t;a->x=x;a->y=y;a->current=old;aix_demux_set_input_sj(a->handle,old);}activate(a,1);a->a=0;a->b=0;a->c=0;a->flag2=0;}aixp_unlock();}else aixp_report_error(D_0894FF4C);}
