typedef struct {char pad[24];u16 ids[4];u8 mode[4];s16 x,y;} Entry;
#define F(p,t,o) (*(t*)((char*)(p)+(o)))
extern s32 text_block_append_group(void*,u8,u16*,s16,s16);
extern void text_block_init(void*,u8,u8,s16,s16,u16);
static inline void init(u16*ids){ids[0]=0;ids[1]=65535;ids[2]=65535;ids[3]=65535;}
void text_block_append_string(void*p,u8 mode,u16 id,s16 x,s16 y){u16 ids[4];init(ids);ids[0]=id;text_block_append_group(p,mode,(u16*)ids,x,y);}
u8 text_block_count_strings(char*p,u8 n){u8 result=0;s32 i=0;Entry*e=(Entry*)(p+n*20);do{if(e->ids[0]>=129)break;result++;i++;e=(Entry*)((char*)e+2);}while(i<4);return result;}
s32 text_block_append_group(void*p,u8 mode,u16*ids,s16 x,s16 y){u8 n=F(p,u8,3);if(n>=32)return 0;{Entry*entry=(Entry*)((char*)p+n*20);Entry*dst;s32 i;entry->x=x;entry->y=y;i=0;dst=entry;do{dst->ids[0]=*ids;entry->mode[i]=mode;i++;ids++;dst=(Entry*)((char*)dst+2);}while(i<4);F(p,u8,3)=n+1;return 1;}return 0;}
void text_block_init_with_spacing(void*p,u8 a,u8 b,s16 x,s16 y,s16 z,s16 w,u16 id){text_block_init(p,a,b,x,y,id);F(p,s16,0x294)=z;F(p,s16,0x296)=w;}