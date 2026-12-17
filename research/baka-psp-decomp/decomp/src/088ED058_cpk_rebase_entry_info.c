typedef struct {s32 a,b,c,d; u64 off; s32 e,f,g;} Info;
typedef struct {u8 pad[0x148];u64 off;} Obj;
typedef union {s32 w[2];u64 q;} Both;
#define W(p,n) (((Both*)((u8*)(p)+(n)))->w[0])
#define Q(p,n) (((Both*)((u8*)(p)+(n)))->q)
s32 cpk_rebase_entry_info(Obj*a,Info*b,Info*c){s32 r;if(b){r=1;W(c,0)=W(b,0);W(c,4)=W(b,4);W(c,12)=W(b,12);W(c,8)=W(b,8);Q(c,16)=Q(b,16)+Q(a,0x148);W(c,24)=W(b,24);W(c,28)=W(b,28);W(c,32)=W(b,32);}else{r=0;Q(c,16)=0;W(c,0)=0;W(c,4)=0;W(c,12)=0;W(c,8)=0;W(c,24)=0;W(c,28)=0;W(c,32)=0;}return r;}