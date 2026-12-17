typedef struct {s32 x[3];u8*end;s32 pad[4];u8*base;} ReserveObj;
extern void deque_reallocate_map(ReserveObj*,u32,u8);
void byte_deque_reserve_map_front(ReserveObj*p,u32 n){u32 original=n;if((u32)((s32)(p->end-p->base)/4)<n)deque_reallocate_map(p,original,1);}