typedef struct{u8 pad0[9],state;u8 padA[37];u8 group;u8 pad30[33];u8 old,slots[2],flag,pad55,mode,result;u16 active;u8 pad5A[6];f64 values[2];u8 pad70[16];} Rec;
typedef struct{Rec rec[7];u8 pad[19];u8 selected;} AllRec;
extern AllRec D_0896AC30;extern void*D_08958770[];
typedef void(*Callback)(void*,f64*);
extern Callback D_0893C00C[];
const f64 D_08935160=0.0;
extern void slot_update_speech_frame(s32);
s32 slot_step_layer_animation(u8 id,u8 slot){
Rec*p=&D_0896AC30.rec[id];f64*value=&p->values[slot];u8*owner=&p->slots[slot];s32 selected;u8 mode;
if(id!=1 && id<7 && p->active){
if(p->state==p->old && !p->flag){if(((u8*)value)[1]==254){p->slots[slot^1]=id;*owner=id;*value=D_08935160;}}
D_0893C00C[13](D_08958770[*owner],value);
mode=p->mode;
if(mode&128){p->result=mode&15;return 0;}
selected=D_0896AC30.selected;
if(selected==255){p->result=mode;return 0;}
if(id==selected ||
(selected<7 && D_0896AC30.rec[selected].group==p->group) ||
(selected==254 && (id==3||id==4||id==6||id==0)) ||
(selected==251 && id==0) ||
(selected==252 && (id==0||id==3)) ||
(selected==253 && (id==0||id==4)) ||
(selected==250 && (id==0||id==6))){slot_update_speech_frame(id);}else{p->result=mode;}
return 0;
}return 0;}