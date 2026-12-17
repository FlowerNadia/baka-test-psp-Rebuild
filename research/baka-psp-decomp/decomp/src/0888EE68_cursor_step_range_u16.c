extern s32 cursor_blocked_at_edge(u16,s16,s32,s32,s32);
static inline s32 upper(s32 mode,s32 lo,s32 hi){do{if(mode)break;return hi-1;}while(0);return lo;}
static inline s32 lower(s32 mode,s32 lo,s32 hi){do{if(!mode)break;return hi-1;}while(0);return lo;}
s32 cursor_step_range_u16(u16 *p,s16 delta,s32 arg2,s32 arg3,s32 arg4){s32 lo=arg2&65535,hi=arg3&65535,wrap=arg4&255;u16 raw=*p;s16 old=(s16)raw;if(cursor_blocked_at_edge(raw,delta,lo,hi,wrap)==1)return 2;delta=old+delta;if(delta>=(s16)hi){lo=upper(wrap,lo,hi);*p=lo;return 1;}if(delta<(s16)lo){lo=lower(wrap,lo,hi);*p=lo;return 1;}*p=delta;return 0;}
