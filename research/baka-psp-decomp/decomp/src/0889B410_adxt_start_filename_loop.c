typedef struct Obj Obj;typedef struct {void (*p[5])(void*);void (*call)(void*);} Vtable;typedef struct {Vtable *vt;} Stream;
struct Obj{u8 pad0[2];u8 state;u8 pad3[13];s32 val;Stream *stream;u8 pad18[0x26];s16 pos;u8 pad40[0x54];void *handle;u8 pad98[0x14];s32 entry;s32 next;};
extern char D_08949D48[],D_08949C9C[],D_08949CCC[],D_08949CE8[];
extern void adx_enter_noop(void),adx_leave_noop(void),adx_lock_type_1(void),adx_unlock_type_1(void);
extern void crw_strcpy_ignoring_capacity(s32,s32,const char*),lsc_stop(void*),adx_report_error(char*),adx_report_error_pair(char*,s32);
extern s32 lsc_enqueue_file_range(void*,s32,s32,s32,s32);
extern void lsc_set_seamless_loop(void*,s32),adxt_stop_decoder_output(Obj*),adxt_start_decoder_sj(Obj*,s32),lsc_set_min_buffer_bytes(void*,s32),lsc_start(void*),adxt_set_zero_skip(Obj*,s32);
void adxt_start_filename_loop(Obj *o,const char *name){
void *h,*h2;s32 n;void *entryh;
adx_enter_noop();
if(!o || !name){adx_report_error(D_08949D48);goto done;}
crw_strcpy_ignoring_capacity(o->entry,256,name);o->next=o->entry;h=o->handle;lsc_stop(h);n=o->next;entryh=o->handle;
if(!o)adx_report_error(D_08949C9C);
else if(lsc_enqueue_file_range(entryh,n,0,0,0xFFFFF)<0)adx_report_error_pair(D_08949CCC,n);
lsc_set_seamless_loop(h,1);
h2=o->handle;
if(!o)adx_report_error(D_08949CE8);
else{adxt_stop_decoder_output(o);adx_lock_type_1();o->state=4;adxt_start_decoder_sj(o,o->val);o->stream->vt->call(o->stream);lsc_set_min_buffer_bytes(h2,o->pos<<11);adx_unlock_type_1();lsc_start(h2);adxt_set_zero_skip(o,1);}
done:adx_leave_noop();
}