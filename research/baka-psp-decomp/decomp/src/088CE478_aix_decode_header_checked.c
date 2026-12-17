extern char D_0894F078[];void aixp_report_error(char*);s32 aix_parse_header(void*,s32,void*);
s32 aix_decode_header_checked(void*a,s32 n,void*c){if(!a || n<=0 || !c){aixp_report_error(D_0894F078);return -1;}return aix_parse_header(a,n,c);}
typedef struct {u8 pad[0x210];s32 n;u32 unk;s32 *p;} Sub;
s32 aix_demux_get_total_samples(void *a){s32 sum=0,i;Sub *s=(Sub*)((u8*)a+0xA0);for(i=0;i<s->n;i++)sum+=s->p[i*4+2];return sum;}
typedef struct {u8 pad[0x260];u16 v[4];} Info;
void aix_demux_get_song_fields(u8 *a,s32 i,s32*b,s32*c,s32*d,s32*e){Info*p=(Info*)(a+0xA0+i*8);if(b)*b=p->v[0];if(c)*c=p->v[1];if(d)*d=p->v[2];if(e)*e=p->v[3];}
extern s32 aix_demux_init_refcount;extern u8 aix_demux_pool[];void aixp_lock(void);void aixp_unlock(void);void memset(void*,s32,s32);
void aix_demux_pool_init(void){aixp_lock();if(!aix_demux_init_refcount)memset(aix_demux_pool,0,0xCF0);aix_demux_init_refcount++;aixp_unlock();}
