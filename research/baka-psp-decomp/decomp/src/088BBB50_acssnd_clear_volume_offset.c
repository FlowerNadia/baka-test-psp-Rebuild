typedef struct {u8 pad[0xCC];s32 a,b;} Object;
void acssnd_clear_volume_offset(Object *p){p->a=0;p->b=0;}