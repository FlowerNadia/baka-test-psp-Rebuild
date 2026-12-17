typedef struct {u32 size,count,pad[2];char*base;s8*used;} Pool;
s32 handle_manager_is_slot_address(Pool*p,char*a){
    s32 r=0;
    if(a){
        char*base=((volatile Pool*)p)->base;
        u32 size=((volatile Pool*)p)->size;
        u32 count=((volatile Pool*)p)->count;
        u32 total=size*count;
        if(a>=base&&a<base+total)
            r=((u32)(a-base)%size)==0;
    }
    return r;
}
