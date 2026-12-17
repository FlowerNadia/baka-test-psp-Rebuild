typedef struct Method {s16 adjust;u16 pad;void(*call)(void*,u8,u8,s32,s32);} Method;
typedef struct VTable{u8 pad[0x18];Method m;} VTable;
typedef struct Obj {u8 z,active,a,b,c;u8 pad[0x40c-5];VTable*vt;} Obj;
extern s32 board_tile_count(void);
void board_path_begin(Obj*p,u8 a,u8 b,u8 c){s32 i;p->a=a;p->b=b;p->c=c;p->active=1;
for(i=0;i<board_tile_count();i++){Method*m=&p->vt->m;m->call((u8*)p+m->adjust,i,255,0,0);}
{Method*m=&p->vt->m;m->call((u8*)p+m->adjust,a,c,1,0);}
{Method*m=&p->vt->m;m->call((u8*)p+m->adjust,b,255,3,0);}
}