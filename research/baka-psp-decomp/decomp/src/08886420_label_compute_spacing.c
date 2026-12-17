s16 label_compute_spacing(u8 type,u8 total,u8 count,u8 mode){
if(mode==0){if(total>=count&&count!=0){switch(type){case 0:return 0;case 1:return (total-count)*16;case 2:return ((total-count)*16)>>1;case 3:return ((total-count)*16)/(count+1);default:return 0;}}else return 0;}
else if(mode==1){if(total<count)return 16;if(count<2)return 0;switch(type){case 0:return 16;case 1:return 16;case 2:return 16;case 3:return ((total-count)*16)/(count+1)+16;default:return 16;}}
return 0;}