s32 cpk_packet_payload_length(u8*p){s32 r=0;r|=(s32)((u64)p[8]<<0);r|=(s32)((u64)p[9]<<8);r|=(s32)((u64)p[10]<<16);r|=(s32)((u64)p[11]<<24);r|=(s32)((u64)p[12]<<32);r|=(s32)((u64)p[13]<<40);r|=(s32)((u64)p[14]<<48);r|=(s32)((u64)p[15]<<56);return r;}
void cri_utf_close(void*);void cpk_close_itoc(void**p){if(p[1]){cri_utf_close(p[1]);p[1]=0;}if(p[0]){cri_utf_close(p[0]);p[0]=0;}}
s32 cpk_itoc_cache_boundary_row(s32 a,s32 b){return ((b+1)/a)*a-1;}
s32 cpk_itoc_sum_offsets_cached(void*,s32,s32,u16);s32 cpk_itoc_sum_offsets(void*,s32,s32,u16);
s32 cpk_itoc_compute_offset(s32*p,s32 a,s32 b,s32 c){u16 v=c;s32 r;if(p[6]>0)r=cpk_itoc_sum_offsets_cached(p,a,b,v);else r=cpk_itoc_sum_offsets(p,a,b,v);return r;}