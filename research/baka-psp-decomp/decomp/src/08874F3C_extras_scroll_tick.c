extern s32 gzip_parse_header(s32,s32,s32,s32,s32,s32*);
s32 gzip_get_payload(s32 a){s32 n;return gzip_parse_header(a,0,0,0,0,&n)<0?0:n;}
extern u8 extras_menu_state[];
s32 extras_scroll_tick(void){s32 n;switch((s32)extras_menu_state[0x605]){case 0:extras_menu_state[0x607]=1;extras_menu_state[0x60d]=0;extras_menu_state[0x605]=1;break;default:return 1;case 1:n=extras_menu_state[0x60d]+1;extras_menu_state[0x60d]=n;if((u8)n>=extras_menu_state[0x610]){extras_menu_state[0x607]=0;extras_menu_state[0x60d]=0;extras_menu_state[0x604]=0;extras_menu_state[0x605]=0;return 1;}break;}return 0;}
void extras_begin_scroll(s8 a,u8 b,u8 c){if(b<4){u8*p=extras_menu_state;p[0x604]=1;p[0x60c]=a;p[0x605]=0;p[0x610]=c;p+=b*0x154;p[0x130]=p[0x27];}}
extern u8 extras_reduce_index_by_step(u8,s8,u8);
u8 extras_offset_index(u8 a,s8 b,u8 c){s8 n;if((s8)a+b<0)n=a+b+c;else if(a+b>=c)n=a+b-c;else n=a+b; if(n>=c)return extras_reduce_index_by_step((u8)n,b,c);return (u8)n;}