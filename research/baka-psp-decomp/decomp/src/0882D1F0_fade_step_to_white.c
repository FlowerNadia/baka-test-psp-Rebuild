typedef struct {s32 value,other,active;} Fade;extern Fade fade_state;
static inline s32 minfade(s32 a,s32 b){s32 r=a;switch(a<b){case 0:r=b;break;default:break;}return r;}
s32 fade_step_to_white(s32 a){if(fade_state.value==255){fade_state.active=0;return 1;}fade_state.value+=a;fade_state.value=minfade(255,fade_state.value);return 0;}