typedef struct {u8 pad[0x658];s32 a;u8 pad2[8];s32 b;u8 pad3[0x1FF];u8 selected;u8 pad4[12];u8 state;} DataF02;
extern DataF02 savedata_work;extern const char *savedata_dialog_formats[];
extern void psp_msg_dialog_init_params(s32),psp_msg_dialog_set_options(s32),psp_msg_dialog_set_error_code(u32),psp_msg_dialog_set_text(const char*),psp_msg_dialog_start(void);
extern u8 psp_msg_dialog_poll(void);extern s32 libc_format_bounded(char*,s32,const char*,...);
u8 savedata_message_tick(u32 id){DataF02 *data=&savedata_work;char text[512];
switch(data->state){case 0:
if(id>=100 && id<111){u32 index=id-100;psp_msg_dialog_init_params(1);s32 hundred=100;const char **formats=&savedata_dialog_formats[index];
if(id==hundred){if((savedata_work.a|savedata_work.b)==0)libc_format_bounded(text,512,formats[1],800);
else if(savedata_work.selected)libc_format_bounded(text,512,savedata_dialog_formats[index],savedata_work.a);
else libc_format_bounded(text,512,savedata_dialog_formats[index],savedata_work.b);psp_msg_dialog_set_options(0x111);
}else{const char*fmt;s32 flags=0;if(id==107)goto marked;if(id==108)goto marked;fmt=savedata_dialog_formats[index];if(id!=109)goto formatted;marked:flags=0x111;fmt=savedata_dialog_formats[index];formatted:{const char*f=fmt;id=flags;
libc_format_bounded(text,512,f);psp_msg_dialog_set_options(id);}}
psp_msg_dialog_set_text(text);
}else{if(id==2){psp_msg_dialog_init_params(1);psp_msg_dialog_set_options(0);psp_msg_dialog_set_text(savedata_dialog_formats[10]);}
else{psp_msg_dialog_init_params(0);psp_msg_dialog_set_options(0);psp_msg_dialog_set_error_code(id);}}
psp_msg_dialog_start();savedata_work.state++;break;
case 1:if(psp_msg_dialog_poll()==1){savedata_work.state=0;return 1;}break;}return 0;}
