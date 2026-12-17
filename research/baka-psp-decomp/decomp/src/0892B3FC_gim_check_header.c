extern void *gim_get_root_block(void*,s32);
void *gim_find_nth_child(void*,s32,s32) __attribute__((noinline));
void *gim_get_picture(void*p,s32 a,s32 n){return gim_find_nth_child(gim_get_root_block(p,a),3,n);}
s32 gim_check_header(s32*p,s32 n){s32 r=0;if(p&&(u32)(n-1)>=31&&p[0]==0x2E47494D){if(p[1]==0x312E3030)r=p[2]==0x505350;}return r;}
s32 gim_count_children(void*p,s32 type){s32 n=0;char*end,*q;if(!p)return 0;end=(char*)p+*(s32*)((char*)p+4);q=(char*)p+*(s32*)((char*)p+8);while((u32)q<(u32)end){if(!type||*(u16*)q==type)n++;q+=*(s32*)(q+4);}return n;}
void *gim_find_nth_child(void*p,s32 type,s32 n){char*end,*q;if(!p)return 0;end=(char*)p+*(s32*)((char*)p+4);q=(char*)p+*(s32*)((char*)p+8);while((u32)q<(u32)end){if(!type||*(u16*)q==type){if(--n==-1)return q;}q+=*(s32*)(q+4);}return 0;}