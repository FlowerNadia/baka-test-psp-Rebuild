typedef struct {s32 (*callback)(s32);s32 arg,unk;} Entry;
extern Entry D_08AE57D8[];
extern volatile s32 D_08B21EB0;
extern s32 D_08B21ED0;
s32 svm_exec_server_group_0(void){s32 result=0; s32 one=1; volatile s32 *busy=&D_08B21EB0; Entry *p=D_08AE57D8;
{s32 (*fn)(s32)=p[0].callback;s32 arg=p[0].arg;if(__builtin_expect(fn != 0,0)){*busy=one;result|=fn(arg);*busy=0;}}
{s32 (*fn)(s32)=p[1].callback;s32 arg=p[1].arg;if(__builtin_expect(fn != 0,0)){*busy=one;result|=fn(arg);*busy=0;}}
{s32 (*fn)(s32)=p[2].callback;s32 arg=p[2].arg;if(__builtin_expect(fn != 0,0)){*busy=one;result|=fn(arg);*busy=0;}}
{s32 (*fn)(s32)=p[3].callback;s32 arg=p[3].arg;if(__builtin_expect(fn != 0,0)){*busy=one;result|=fn(arg);*busy=0;}}
{s32 (*fn)(s32)=p[4].callback;s32 arg=p[4].arg;if(__builtin_expect(fn != 0,0)){*busy=one;result|=fn(arg);*busy=0;}}
{s32 (*fn)(s32)=p[5].callback;s32 arg=p[5].arg;if(__builtin_expect(fn != 0,0)){*busy=one;result|=fn(arg);*busy=0;}}
D_08B21ED0++;return result;}