typedef struct {u8 pad[0x2c];s32 error;u8 pad2[0x834];u8 mode,state,next,flag;u8 pad3[13];u8 selected;} State67;
extern State67 savedata_work;
s32 savedata_list_files_tick(u8);
void save_reset_image_wrapper(void);
void save_menu_list_files_tick(void){
State67 *p=&savedata_work;
switch(savedata_list_files_tick(p->mode)){
case 2:if(p->mode==0){save_reset_image_wrapper();p->flag=1;p->selected=255;p->state=3;}else{p->selected=15;p->state=16;p->next=15;}break;
case 3:save_reset_image_wrapper();p->flag=0;p->state=3;break;
case -1:p->error=103;p->selected=255;
case -99:p->selected=255;p->state=13;p->next=15;break;
}
}