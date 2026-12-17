typedef struct{u8 a,b,c,d; s32 e;u8 pad[8];u8 f;u8 rest[7];} State;
extern State text_grid_state;
extern void text_wrap_cursor(u8*,u8*,u8,u8);
void text_get_grid_cursor(u8*a,u8*b){*a=text_grid_state.a;*b=text_grid_state.b;}
void __attribute__((noinline)) text_wrap_grid_cursor(u8 a,u8 b){text_wrap_cursor(&text_grid_state.a,&text_grid_state.b,a,b);}
void text_set_grid_cursor(u8 a,u8 b){text_grid_state.a=a;text_grid_state.b=b;text_wrap_grid_cursor(text_grid_state.c,text_grid_state.d);}
void text_configure_grid(u8 a,u8 b,u8 c,u8 d,s32 e,u8 f){text_grid_state.a=a;text_grid_state.b=b;text_grid_state.c=c;text_grid_state.d=d;text_grid_state.e=e;text_grid_state.f=f;}