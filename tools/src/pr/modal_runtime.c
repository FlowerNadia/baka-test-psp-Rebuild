/* All 50 native dialog captions, drawn with the original modal font/CLUT.
 * Input/defaults/save/install state remain on their original native paths. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed short s16;
typedef struct {u8 u,v,w,advance;s8 xoff;u8 reserved;} Glyph;
typedef struct {const u8 *text;u16 y,answer_y;u8 answers,reserved[3];} Caption;
typedef struct {u16 u,v;u32 color;s16 x,y;} Tile;
typedef struct {u16 w,h,dw,dh;} Rect;
extern const Glyph modal_glyphs[];
extern const Caption modal_captions[50];
extern const u8 modal_font_pixels[];
extern void modal_native_depth(u16);
extern void modal_native_solid_begin(u32,u16);
extern void modal_native_solid_rect(int,int,int,int,int);
extern void modal_native_answers(s16,s16,u32);
extern void modal_native_resource(int);
extern void modal_native_bind(const void*,int,int);
extern void modal_native_tile(const Tile*,const Rect*,int,int);

void modal_draw(void) {
    volatile u8 *p=(volatile u8*)0x0895B940;
    unsigned int id=p[0x5E];
    u32 alpha=*(volatile u16*)(p+0x58),color,texture[8];
    const Caption *cap;
    const u32 *original;
    const u8 *s;
    int y,i;
    if(id>=50 || !p[0x5D] || !alpha)return;
    cap=&modal_captions[id];color=(alpha<<24)|0xFFFFFF;
    modal_native_depth(*(volatile u32*)(p+0x70)&0xFFFF);
    if(*(volatile u16*)(p+0x5A)) {
        modal_native_solid_begin((u32)*(volatile u16*)(p+0x5A)<<24,65535);
        modal_native_solid_rect(0,0,480,272,*(volatile u32*)(p+0x70));
    }
    (*(void (**)(int,u32,int))0x08949434)(p[0x5D],color,9);
    if(cap->answers)modal_native_answers(166,cap->answer_y,color);
    modal_native_resource(4);
    original=(const u32*)(*(u32*)0x0893A960+12);
    for(i=0;i<8;i++)texture[i]=original[i];
    texture[0]=(u32)modal_font_pixels;
    texture[1]=0x00800080;texture[4]=0x00800080;
    modal_native_bind(texture,0,0);
    s=cap->text;y=cap->y;
    while(*s) {
        const u8 *end=s;
        int width=0,x;
        while(*end && *end!=255)width+=modal_glyphs[*end++-1].advance;
        x=240-width/2;
        while(s<end) {
            const Glyph *g=&modal_glyphs[*s++-1];
            if(g->w) {
                Tile t;Rect r;
                t.u=g->u;t.v=g->v;t.color=color;t.x=x+g->xoff;t.y=y;
                r.w=g->w;r.h=16;r.dw=g->w;r.dh=16;
                modal_native_tile(&t,&r,0,0);
            }
            x+=g->advance;
        }
        if(*s==255)s++;
        y+=16;
    }
    modal_native_bind(original,0,0);
}
