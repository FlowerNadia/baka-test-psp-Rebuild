typedef struct {u8 a,b,c,d;u16 e;u8 f;volatile u8 count;volatile u8 items[34];u8 pad[0x53a];u8 tail[0x74];} List;
extern void memset(void*,s32,s32),camera_setup_projection_and_view(s32);
void card_draw_reset(List*p){p->a=0;p->c=0;p->d=0;p->e=0;p->count=0;p->b=0;memset(p->tail,0,0x74);camera_setup_projection_and_view(0);}
void card_draw_begin(List*p,u8 kind){card_draw_reset(p);p->d=kind;}
void card_draw_import_id_list(List*p,u8*src){s32 i;p->count=0;for(i=0;i<34;i++){p->items[i]=src[i];if(p->items[i]!=255)p->count++;}}
void card_draw_init_id_list(List*p){s32 i,n;p->count=34;n=p->count;for(i=0;i<n;i++)p->items[i]=i;}