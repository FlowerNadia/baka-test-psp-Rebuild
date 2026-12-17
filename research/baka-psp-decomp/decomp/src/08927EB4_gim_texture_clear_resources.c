typedef struct{u16 kind,refs;} Ref;
typedef struct{u8 pad[0xC];Ref *a,*b;u8 pad14[0x40];Ref **items;s32 count;} Owner;
extern void gim_texture_discard_all_draw_data(Owner*),gim_free_resource(Ref*),gim_free_object(void*);
void gim_texture_clear_resources(Owner *o){s32 i;if(o){gim_texture_discard_all_draw_data(o);if(o->a){Ref *p=o->a;if(--p->refs==0)gim_free_resource(p);o->a=0;}if(o->b){Ref *p=o->b;if(--p->refs==0)gim_free_resource(p);o->b=0;}i=0;if(o->count>0){do{Ref *p=o->items[i++];if(--p->refs==0)gim_free_object(p);}while(i<o->count);}gim_free_object(o->items);o->items=0;o->count=0;}}