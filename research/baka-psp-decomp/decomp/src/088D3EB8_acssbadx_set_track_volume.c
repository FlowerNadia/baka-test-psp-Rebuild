extern void adxt_SetOutVol(s32,s32);extern s32 adxt_GetOutVol(s32);extern s32 adxt_GetStat(s32);
void acssbadx_set_output_volume(s32 *a,s32 b){adxt_SetOutVol(a[1],b<-960?-960:b);}
void acssbadx_set_track_volume(s32 *a,s32 b,s32 c){if(!b)adxt_SetOutVol(a[1],c);}
s32 acssbadx_get_status(s32 *a){s32 r;switch(adxt_GetStat(a[1])){case 0:r=0;break;case 1:case 2:r=1;break;case 3:case 4:r=2;break;case 5:r=3;break;case 6:r=4;break;default:r=4;break;}return r;}
s32 acssbadx_get_track_volume(s32 *a,s32 b){if(!b)return adxt_GetOutVol(a[1]);return 0;}