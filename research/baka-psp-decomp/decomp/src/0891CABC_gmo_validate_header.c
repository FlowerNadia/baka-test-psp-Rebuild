extern void *gmo_get_root_chunk(void*,s32);
void *gmo_find_nth_child(void*,s32,s32) __attribute__((noinline));
void *gmo_find_model_chunk(void *p,s32 a,s32 n){return gmo_find_nth_child(gmo_get_root_chunk(p,a),3,n);}
s32 gmo_validate_header(s32 *p,s32 n){s32 r=0;if(p&&(u32)(n-1)>=31&&p[0]==0x2E474D4F){if(p[1]==0x312E3030)r=p[2]==0x505350;}return r;}
s32 gmo_count_children(void *p,s32 type){s32 count=0;char *end,*q;if(!p)return 0;end=(char*)p+*(s32*)((char*)p+4);q=end;if(*(s16*)p>=0)q=(char*)p+*(s32*)((char*)p+8);while((u32)q<(u32)end){if(!type||__builtin_allegrex_ins((u32)*(u16*)q,0,15,1)==type)count++;q+=*(s32*)(q+4);}return count;}
void *gmo_find_nth_child(void *p,s32 type,s32 n){char *end,*q;if(!p)return 0;end=(char*)p+*(s32*)((char*)p+4);q=end;if(*(s16*)p>=0)q=(char*)p+*(s32*)((char*)p+8);while((u32)q<(u32)end){if(!type||__builtin_allegrex_ins((u32)*(u16*)q,0,15,1)==type){if(--n==-1)return q;}q+=*(s32*)(q+4);}return 0;}
