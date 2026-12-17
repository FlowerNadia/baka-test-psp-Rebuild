/* Native overlay for accepted union voice requests, independent of script text.
 * No engine buffers, audio samples, controller state or save data are written.
 */
#include "generated/config.h"
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed short s16;
typedef struct { const char *speaker, *text; u16 duration_cs, characters, pages, reserved; } Cue;
typedef struct {
    const Cue *cue;
    int logical_id, scene, waiting, age_cs, last_clock, read_cs, fade, ended;
} Slot;
typedef struct { u16 u,v; u32 color; s16 x,y; } Tile;
typedef struct { u16 w,h,dw,dh; } Rect;
extern const Cue *subtitle_records[967];
extern const u8 subtitle_advances[95];
extern const u8 subtitle_texture[];
extern int subtitle_native_start(int handle, const char *archive, u16 clip);
extern int subtitle_native_status(int handle);
extern int subtitle_native_pause(int handle);
extern void subtitle_native_clock(u8 channel, int *clock);
extern void subtitle_native_bind(const void *texture,int,int);
extern void subtitle_native_tile(const Tile*,const Rect*,u8,u8);
extern int subtitle_native_depth(void);
extern void subtitle_native_set_depth(int depth);

/* Distinct state for the engine's two voice slots. Repeated IDs are new events. */
/* armips imports initialized sections; keep state in .data, never COMMON/BSS. */
Slot subtitle_slots[2] __attribute__((section(".data")))={{0},{0}};
static volatile u8 *const audio=(volatile u8*)0x08972C48;
static volatile s16 *const scene=(volatile s16*)0x089730B4;

int subtitle_start_wrapper(int handle,const char *archive,u16 clip,u8 channel) {
    int result=subtitle_native_start(handle,archive,clip);
    if(channel==2 || channel==3) {
        Slot *slot=&subtitle_slots[channel-2];
        slot->cue=0;
        /* Exact original union.cpk name pointer, not vo.cpk or resident effects. */
        if(archive==(const char*)0x0893B694 && clip>=33 && clip<1000) {
            const Cue *cue=subtitle_records[clip-33];
            if(cue) {
                int read=cue->characters*SUB_READ_CS_PER_CHAR;
                if(read<SUB_MIN_READ_CS)read=SUB_MIN_READ_CS;
                slot->logical_id=clip-33;
                slot->scene=*scene;
                slot->waiting=60;
                slot->age_cs=0;
                slot->last_clock=-1;
                slot->read_cs=read;
                slot->fade=0;
                slot->ended=0;
                slot->cue=cue;
            }
        }
    }
    return result;
}

static void tile(int u,int v,int w,int h,int x,int y,int dw,int dh,u32 color) {
    Tile t;Rect r;
    t.u=u;t.v=v;t.color=color;t.x=x;t.y=y;
    r.w=w;r.h=h;r.dw=dw;r.dh=dh;
    subtitle_native_tile(&t,&r,0,0);
}

static void card(int x,int y,int width,int height,u32 color) {
    int xs[3],ys[3],dsx[3],dsy[3],a,b;
    xs[0]=0;xs[1]=5;xs[2]=11;
    ys[0]=104;ys[1]=109;ys[2]=115;
    dsx[0]=5;dsx[1]=width-10;dsx[2]=5;
    dsy[0]=5;dsy[1]=height-10;dsy[2]=5;
    for(b=0;b<3;b++) {
        int left=x;
        for(a=0;a<3;a++) {
            tile(xs[a],ys[b],a==1?6:5,b==1?6:5,left,y,dsx[a],dsy[b],color);
            left+=dsx[a];
        }
        y+=dsy[b];
    }
}

static const char *draw_line(const char *text,int x,int y,u32 color) {
    while(*text && *text!='\n' && *text!='\f') {
        unsigned int c=(u8)*text++;
        if(c>=32 && c<=126) {
            unsigned int i=c-32;
            if(c!=' ')tile((i&15)*16,(i>>4)*16,16,16,x-2,y,16,16,color);
            x+=subtitle_advances[i];
        }
    }
    return text;
}

static int update(Slot *slot,int channel) {
    int status,clock=0,handle;
    if(!slot->cue)return 0;
    if(*scene!=slot->scene || *(volatile u16*)(audio+channel*68+0x34)!=slot->logical_id) {
        slot->cue=0;return 0;
    }
    handle=*(volatile int*)(audio+channel*68);
    status=subtitle_native_status(handle);
    if(status==4) {slot->cue=0;return 0;}
    if(subtitle_native_pause(handle))return !slot->waiting;
    subtitle_native_clock(channel,&clock);
    /* CRI can still expose the previous clip while the new request buffers.
       Arm only on the new clip's early playback clock, never on old elapsed time. */
    if(slot->waiting) {
        if(status==2 && clock>=0 && clock<=20) {
            slot->waiting=0;slot->last_clock=clock;
        } else {
            if(--slot->waiting==0)slot->cue=0;
            return 0;
        }
    }
    if(status==0) {slot->cue=0;return 0;}
    if(status==3 && !slot->ended)slot->ended=1;
    if(!slot->ended) {
        /* Use media time directly, including slow frames and seeks. Dropping
           large deltas would leave subtitles behind the audible clip. */
        if(clock>=0)slot->age_cs=clock;
        slot->last_clock=clock;
        if(clock>=slot->cue->duration_cs)slot->ended=1;
    } else {
        /* The renderer runs once per 60 Hz scene tick. After natural completion
           retain the full text long enough to read, freezing during audio pause. */
        slot->age_cs+=(slot->ended%3==0)?1:2;
        slot->ended++;
    }
    if(slot->fade<SUB_FADE_FRAMES)slot->fade++;
    {
        int end=slot->cue->duration_cs+SUB_END_HOLD_CS;
        if(end<slot->read_cs)end=slot->read_cs;
        if(slot->age_cs>end) {
            slot->cue=0;return 0;
        }
    }
    return 1;
}

static int draw(Slot *slot,int edge) {
    const Cue *cue=slot->cue;
    const char *text=cue->text,*p;
    int lifetime=cue->duration_cs;
    int page,i,lines=1,height,y,alpha=slot->fade*255/SUB_FADE_FRAMES;
    u32 tint;
    if(lifetime<slot->read_cs)lifetime=slot->read_cs;
    {
        int end=cue->duration_cs+SUB_END_HOLD_CS;
        int fade_cs=(SUB_FADE_FRAMES*5+2)/3;
        int remaining,fade_alpha;
        if(end<slot->read_cs)end=slot->read_cs;
        remaining=end-slot->age_cs;
        fade_alpha=remaining*255/(fade_cs?fade_cs:1);
        if(fade_alpha<alpha)alpha=fade_alpha;
        if(alpha<0)alpha=0;
    }
    page=slot->age_cs*cue->pages/(lifetime?lifetime:1);
    if(page>=cue->pages)page=cue->pages-1;
    for(i=0;i<page;i++) {while(*text && *text!='\f')text++;if(*text)text++;}
    for(p=text;*p && *p!='\f';p++)if(*p=='\n')lines++;
    height=25+lines*15;
    y=SUB_BOTTOM_PLACEMENT?edge-height:edge;
    tint=((u32)alpha<<24)|0xFFFFFF;
    card(SUB_LEFT,y,SUB_RIGHT-SUB_LEFT,height,tint);
    tile(24,104,4,4,SUB_LEFT+9,y+19,SUB_RIGHT-SUB_LEFT-18,1,tint);
    draw_line(cue->speaker,SUB_LEFT+10,y+3,((u32)alpha<<24)|0x925125);
    p=text;
    for(i=0;i<lines;i++) {
        p=draw_line(p,SUB_LEFT+10,y+22+i*15,((u32)alpha<<24)|0x374453);
        if(*p=='\n')p++;
    }
    return SUB_BOTTOM_PLACEMENT?y-3:y+height+3;
}

void subtitle_frame(void (*finish)(void)) {
    int visible0=update(&subtitle_slots[0],2);
    int visible1=update(&subtitle_slots[1],3);
    if(visible0 || visible1) {
        int depth=subtitle_native_depth();
        int edge=SUB_BOTTOM_PLACEMENT?SUB_BOTTOM:SUB_TOP;
        subtitle_native_set_depth(-8);
        subtitle_native_bind(subtitle_texture,0,0);
        if(visible0)edge=draw(&subtitle_slots[0],edge);
        if(visible1)draw(&subtitle_slots[1],edge);
        subtitle_native_set_depth(depth);
    }
    finish();
}
