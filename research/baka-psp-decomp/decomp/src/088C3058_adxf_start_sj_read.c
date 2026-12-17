typedef struct{s8 a,state,c,flag;void*handle;s32 x,len,pos,start,count,zero,pad,pad2,mode,base;} CObj;
extern s8 adxstmf_get_state(void*);
extern void adxstmf_stop_sync(void*),adx_lock_type_1(void),adx_unlock_type_1(void);
extern void adxstmf_set_boundary_sector(void*,s32);
extern s32 adxstmf_bind_sj(void*,void*);
extern void adxstmf_set_max_read_sectors(void*,s32),adxstmf_set_read_pause(void*,s32),adxstmf_set_sector_position(void*,s32);
extern s32 adxstmf_start_limited_read(void*,s32);
static inline s32 min_c(s32 a,s32 b){return a<b?a:b;}
s32 adxf_start_sj_read(CObj*p,s32 n,void*cb){
    s32 r=0;
    if(adxstmf_get_state(p->handle)!=1)
        adxstmf_stop_sync(p->handle);
    adx_lock_type_1();
    p->zero=0;
    p->start=p->base+p->pos;
    p->count=min_c(n,p->len-p->pos);
    if(p->count==0){
        p->state=3;
        goto done;
    }
    adxstmf_set_boundary_sector(p->handle,-1);
    adxstmf_bind_sj(p->handle,cb);
    adxstmf_set_max_read_sectors(p->handle,p->mode);
    p->state=2;
    p->flag=0;
    adxstmf_set_read_pause(p->handle,0);
    adxstmf_set_sector_position(p->handle,p->pos);
    adxstmf_start_limited_read(p->handle,p->count);
    r=p->count;
done:
    adx_unlock_type_1();
    return r;
}
