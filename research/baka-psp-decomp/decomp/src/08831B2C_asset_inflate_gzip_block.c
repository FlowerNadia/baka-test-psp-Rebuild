extern f32 trig_sine_table[];
f32 trig_sin_u8(u8 a){return trig_sine_table[(u8)a];}
extern void gzip_inflate_checked_size(s32,s32,void*,void*);
void asset_inflate_gzip_block(s32*p,s32 a){s32 local;gzip_inflate_checked_size(a,*p,(char*)p+16,&local);}
s32*fill_words_by_byte_count(s32*p,s32 a,s32 n){s32*q=p;while(n>0){*q++=a;n-=4;}return p;}
s32 compare_words_by_byte_count(s32*p,s32*q,s32 n){s32 d;while(n>0){d=*p++-*q++;if(d)return d;n-=4;}return 0;}