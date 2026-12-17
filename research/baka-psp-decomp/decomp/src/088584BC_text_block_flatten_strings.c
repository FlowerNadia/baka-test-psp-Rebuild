s32 text_block_lookup_string(u8,u16); s32 text_block_string_length(u8,u16); s32 text_block_count_strings(void*,s32);
u16 *glyph_copy_measure(s32,u16*,s32,s32,s32); extern s32 asset_shared_scratch;
typedef struct {u8 pad[0x18];u16 v;} Row;
void text_block_flatten_strings(void *arg0,u16 *input) {
u16 *arg1=input; s32 i,j,n,a,b; Row *row,*p; u16 v;
i=0;
if(i<((u8*)arg0)[3]) {
do {
row=(Row*)((u8*)arg0+i*20);
n=text_block_count_strings(arg0,i&255);
for(j=0,p=row;j<n;j++,p=(Row*)((u8*)p+2)) {
v=p->v;
a=text_block_lookup_string(((u8*)row+j)[0x20],v);
b=text_block_string_length(((u8*)row+j)[0x20],v);
arg1=glyph_copy_measure(asset_shared_scratch+0x40000,arg1,a,b,0);
if(((u8*)arg0)[10]==1) {if(j+1<n) *arg1++=0xFFFE;}
}
*arg1++=0xFFFE;
i++;
}while(i<((u8*)arg0)[3]);
}
*arg1=0xFFFF;
}