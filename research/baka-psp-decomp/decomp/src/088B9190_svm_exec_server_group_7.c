typedef struct { s32 (*fn)(s32); s32 arg; s32 extra; } Entry9190;
extern struct {u8 pad[0x1F8]; Entry9190 entries[6];} D_08AE57D8;
extern volatile s32 D_08B21EB0[];
extern s32 D_08B21ED0[];
s32 svm_exec_server_group_7(void) {
s32 r=0;s32 i; Entry9190 *p;volatile s32 *busy=D_08B21EB0;u32 base=(u32)&D_08AE57D8; p=(Entry9190 *)(base+0x1F8);
for(i=0;i<6;i++,i+=2,p+=3){
s32 (*fn)(s32);s32 arg;
fn=p[0].fn;arg=p[0].arg;if(__builtin_expect(fn != 0,0)){busy[7]=1;r|=fn(arg);busy[7]=0;}
fn=p[1].fn;arg=p[1].arg;if(__builtin_expect(fn != 0,0)){busy[7]=1;r|=fn(arg);busy[7]=0;}
fn=p[2].fn;arg=p[2].arg;if(__builtin_expect(fn != 0,0)){busy[7]=1;r|=fn(arg);busy[7]=0;}}
D_08B21ED0[7]++;return r;
}
