typedef struct { u16 id; u8 pad[54]; } Item;
typedef struct { u16 id; u16 pad; } Ref;
typedef struct { u8 pad[22]; u16 count; Item *items; Ref *refs; } Group;
typedef struct { u8 pad[47]; u8 id; u8 rest[80]; } Actor;
extern Group D_089722A0[7];
extern Actor D_0896AC30[7];
u16 slot_record_character_id(u8 a,u16 b) { if(a<7) { Group *p=&D_089722A0[a]; Item *items=p->items; if(items) { if(b>=p->count) return 65535; u16 id=items[b].id; Ref *refs=p->refs; return refs[id].id; } } return 65535; }
