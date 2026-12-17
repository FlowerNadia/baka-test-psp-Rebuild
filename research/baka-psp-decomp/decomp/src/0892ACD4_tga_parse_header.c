extern s32 jis_to_unicode_table,unicode_to_jis_table;
void set_jis_unicode_tables(s32 a,s32 b){jis_to_unicode_table=a;unicode_to_jis_table=b;}
void deque_byte_iter_advance(s32*p,s32 n){s32 cur=p[0];s32 off=n+(cur-p[1]);s32 k,*node,v;if(off>=0&&off<128){p[0]=cur+n;return;}if(off>0)k=off/128;else k=-((-off-1)/128)-1;node=(s32*)p[3]+k;v=*node;p[3]=(s32)node;p[1]=v;p[2]=v+128;p[0]=p[1]+(off-(k<<7));}
s32 tga_read_u8(s32,const void*);s32 tga_read_le16(s32,const void*);
s32 tga_parse_header(s32 a,u8*p){a=tga_read_u8(a,p);a=tga_read_u8(a,p+1);a=tga_read_u8(a,p+2);a=tga_read_le16(a,p+4);a=tga_read_le16(a,p+6);a=tga_read_u8(a,p+8);a=tga_read_le16(a,p+10);a=tga_read_le16(a,p+12);a=tga_read_le16(a,p+14);a=tga_read_le16(a,p+16);a=tga_read_u8(a,p+18);a=tga_read_u8(a,p+19);return a+*p;}
typedef struct{void*(*alloc)(s32);void*(*calloc)(s32,s32);void*other;void(*free)(void*);}Alloc;extern Alloc game_heap_api;
void*allocator_alloc_bytes(void*unused,s32 n){void*r=0;if(n)r=game_heap_api.calloc(n,1);return r;}