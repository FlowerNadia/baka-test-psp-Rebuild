typedef struct {u8 a[1];volatile s8 state;u8 b[6];void *handle;u8 c[0x84];s32 current,previous;u8 d[0x11e];volatile s8 flag,mode;u8 e[0x18];s32 buffer,backup,value,offset,count;volatile s32 zero;u8 f[0x90];volatile s32 z278,z27c;u8 g[12];volatile s32 z28c;} Obj;
extern volatile s32 D_08949BA0;
extern char D_0894EEFC[],D_0894EF24[],D_0894EF50[];
extern void aixp_report_error(char*);
extern void aixp_stop_impl(Obj*);
extern void aixp_lock(void),aixp_unlock(void);
extern void crw_strcpy_ignoring_capacity(s32,s32,void*);
extern void aix_demux_set_input_sj(void*,s32);
void aixp_start_file_impl(Obj*p,void*src,s32 value,s32 offset,s32 count,s8 mode) {
s32 version=D_08949BA0;
if ((p==0)|(src==0)) {aixp_report_error(D_0894EEFC);return;}
if(offset<0){aixp_report_error(D_0894EF24);return;}
if(count<=0){aixp_report_error(D_0894EF50);return;}
aixp_stop_impl(p);aixp_lock();
crw_strcpy_ignoring_capacity(p->buffer,256,src);
p->backup=p->buffer;p->value=value;p->offset=offset;p->count=count;p->previous=p->current;
aix_demux_set_input_sj(p->handle,p->current);
p->state=1;p->mode=mode;p->zero=0;p->flag=1;p->z278=0;p->z27c=0;p->z28c=0;aixp_unlock();
}
