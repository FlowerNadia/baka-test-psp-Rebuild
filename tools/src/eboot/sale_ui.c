/* Native sell-menu art/CLUT, with full labels and a taller row for ten GP stars. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef struct {u16 id,u,v,w;s16 x;u16 reserved;} Label;
typedef struct {u16 u,v;u32 color;s16 x,y;} Tile;
typedef struct {u16 w,h,dw,dh;} Rect;
extern const Label sale_header_labels[5];
extern const u8 sale_header_pixels[];
extern void modal_native_bind(const void*,int,int);
extern void sale_native_bind_offsets(const void*,int,int);
extern void modal_native_tile(const Tile*,const Rect*,int,int);

void sale_label_c(unsigned id,int x,int y,unsigned depth,u32 color) {
    const u32 *bank=(const u32*)0x0893AC90;
    Tile t;Rect r;int i;
    (void)depth;
    t.color=color;t.x=x;t.y=y;
    if(id==97) {
        const u16 *uv=(const u16*)bank[2]+id*2;
        t.u=uv[0];t.v=uv[1];r.w=r.dw=2;r.h=16;r.dh=y>56?20:16;
        modal_native_tile(&t,&r,0,0);return;
    }
    for(i=0;i<5;i++)if(sale_header_labels[i].id==id) {
        const Label *label=&sale_header_labels[i];
        const u32 *original=(const u32*)(bank[0]+12);
        u32 texture[8];int j;
        for(j=0;j<8;j++)texture[j]=original[j];
        texture[0]=(u32)sale_header_pixels;
        texture[1]=texture[4]=0x00200080;
        /* This HUD bank uses offsets. Its palette must be resolved before
         * binding a private RAM texture, just as texture_bind_with_offsets does. */
        if(texture[6]&0xFFFF)
            texture[5]+=*(const u32*)((original[8]&2)?0x0895A430:0x0895A434);
        modal_native_bind(texture,0,0);
        t.u=label->u;t.v=label->v;t.x=label->x;t.y=y-2;
        r.w=r.dw=label->w;r.h=r.dh=14;
        modal_native_tile(&t,&r,0,0);
        sale_native_bind_offsets(original,0,0);return;
    }
}

void sale_row_strip_c(unsigned id,int x,int y,unsigned width,unsigned depth,u32 color) {
    const u32 *bank=(const u32*)0x0893AC90;
    const u16 *uv=(const u16*)bank[2]+id*2;
    const u16 *sizes=(const u16*)bank[1]+id*4;
    Tile t;Rect r;int i;
    (void)depth;t.color=color;t.y=y;
    for(i=0;i<3;i++) {
        t.u=uv[0];t.v=uv[1];t.x=x;
        r.w=sizes[0];r.h=sizes[1];r.dw=i==1?width:r.w;r.dh=20;
        modal_native_tile(&t,&r,0,0);
        x+=r.dw;uv+=2;sizes+=4;
    }
}
