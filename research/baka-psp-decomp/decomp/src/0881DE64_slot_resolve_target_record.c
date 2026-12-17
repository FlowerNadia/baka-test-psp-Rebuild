typedef struct {u16 a,b;u8 rest[52];} ItemDE;
typedef struct {u8 pad[24];ItemDE *items;u8 rest[4];} EntryDE;
typedef struct {u8 pad[14];u16 a;u8 rest[20];u16 b;u8 tail[90];} SlotDE;
extern EntryDE D_089722A0[];extern SlotDE D_0896AC30[];
u16 slot_resolve_target_record(u8 a,u16 n){ItemDE*p=D_089722A0[a].items;SlotDE*q=&D_0896AC30[a];if(p){if(n!=65535){p+=n;q->b=p->b;n=p->a;q->a=n;return n;}q->b=65535;q->a=n;return n;}q->b=n;q->a=n;return n;}