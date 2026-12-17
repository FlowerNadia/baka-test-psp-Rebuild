typedef struct {u8 x[0x40];s32 state,result;u8 tail[24];} Slot;
typedef struct {u8 z;s8 mode;u8 b[2];s8 stopped;u8 c[11];Slot slots[8];} Obj;
#define FIELD(p,t,o) (*(t*)((u8*)(p)+(o)))
extern char D_0894B900[];
void lsc_report_error(char*);void lsc_start_head_stream(Obj*);void lsc_advance_queue(Obj*);
s32 adxstmf_get_state(s32);s32 adxstmf_get_sector_position(s32);
void lsc_service_one(Obj*p){u8 *base;u8 *slot;s32 result,status;
 if(p->stopped!=1 && p->mode==2 && FIELD(p,s32,0x24)>0){
 base=(u8*)p+16;
 if(FIELD(base,s32,0x40+FIELD(p,s32,0x20)*32)==1){
 if(FIELD(p,s32,0x28)==0)lsc_report_error(D_0894B900);
 else {slot=(u8*)p+FIELD(p,s32,0x20)*32;
 status=adxstmf_get_state(FIELD(p,s32,0x28));
 if(status==3){result=FIELD(p,s32,0x2C);FIELD(slot,s32,0x50)=2;goto save;}
 if(status<4){if(status==2){result=adxstmf_get_sector_position(FIELD(p,s32,0x28));save:FIELD(slot,s32,0x54)=result;}}
 else if(__builtin_expect(status==4,0))p->mode=3;
 }
 }
 if(FIELD(base,s32,0x40+FIELD(p,s32,0x20)*32)==2)lsc_advance_queue(p);
 if(FIELD(base,s32,0x40+FIELD(p,s32,0x20)*32)==0)lsc_start_head_stream(p);
 }
}