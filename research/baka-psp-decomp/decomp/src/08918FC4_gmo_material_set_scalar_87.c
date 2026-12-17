extern void gmo_material_apply_channel(void*,s32,s32,void*,s32,f32);
void gmo_material_set_scalar_87(void*p,f32 v){
    if(p){
        f32 tmp=v;
        gmo_material_apply_channel(p,0x87,0,&tmp,1,1.0f);
    }
}