typedef struct {u32 p0[2];u32 flags;s32 id;s32 p10; s32 vec[3];u32 index;u32 mask;u32 bits;s32 a,b,c; s32 d,e;u8 rest[4];} Obj199;
typedef struct {u8 p[0x24];s32 *items;u8 p28[0x10];s32 count;} Tab199;
typedef struct {u8 p[0x40];u32 flags,bits;u32 colors[6];f32 f;} Ctx199;
extern void gmo_set_material_colors(u32*,u32*,u32*,f32);
extern void gmo_set_blend_function(s32,s32,s32);
extern void gmo_set_render_flag_layer(s32,u32,u32);
extern void gmo_set_uv_transform_layer(s32,void*);
extern void gmo_set_texture_projection_layer(s32,s32,s32);
extern void gmo_texture_bind_for_pass(s32,s32);
s32 gmo_layer_apply(Obj199 *p,Tab199 *t,Ctx199 *c){
    s32 result=0;
    if(p){
        u32 *base=c->colors;
        if(c){
            u32 *cp=&base[p->c];
            u32 col=*cp;
            col &= 0xFF000000;
            if(col){
                s32 idx,item; s32 *v;
                gmo_set_material_colors(base+p->a,cp,base+p->b,c->f);
                v=p->vec;
                gmo_set_blend_function(p->vec[0],v[1],v[2]);
                gmo_set_render_flag_layer(1,p->mask|c->flags,p->bits|(c->bits&~p->mask));
                gmo_set_uv_transform_layer(1,(p->flags&1)?(void*)((u8*)p+0x40):0);
                gmo_set_texture_projection_layer(1,p->d,p->e);
                idx=p->index&0xfff;
                item=0;
                if(idx<t->count)item=t->items[idx];
                gmo_texture_bind_for_pass(item,p->id);
                result=p->id;
            }
        }
    }
    return result;
}