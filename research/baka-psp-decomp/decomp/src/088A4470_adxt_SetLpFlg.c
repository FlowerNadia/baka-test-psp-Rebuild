typedef struct Stream Stream;typedef struct VT {u8 pad[36];s32(*get)(Stream*,s32);} VT;struct Stream{VT*vt;};
typedef struct {s8 pad0[2];s8 state;s8 pad3;void*handle;u8 pad8[12];Stream*stream;u8 pad18[84];s8 loop;u8 pad6d[83];s32 pos;} Adxt;
extern char D_0894A780[];void adx_report_error(char*);s32 adxsjd_get_consumed_bytes(void*);s32 adxsjd_get_loop_start_byte(void*);s32 adxsjd_get_loop_end_byte(void*);
void adxt_SetLpFlg(Adxt*p,s32 flag){s32 offset; s32 current,start,end,span;
if(!p){adx_report_error(D_0894A780);return;}
offset=0;if(p->stream)offset=p->stream->vt->get(p->stream,1);
if(p->state!=4){if((p->loop==1)&(flag==0)){
{s32 r=adxsjd_get_consumed_bytes(p->handle); union {u64 all;struct {s32 a,b;} v;} c={0}; c.v.b=offset; current=r+c.v.b;}
{s32 raw=adxsjd_get_loop_start_byte(p->handle)+2047;s32 sign=raw>>31;u32 bias=(u32)sign>>21;start=raw+bias;}
end=adxsjd_get_loop_end_byte(p->handle)+2047;end=end+((u32)(end>>31)>>21);start=__builtin_allegrex_ins(start,0,0,11);end=__builtin_allegrex_ins(end,0,0,11);
span=end-start;
if(span>0){p->pos=start+((current-start)/span)*span;}else p->pos=0;
}}
p->loop=flag;
}