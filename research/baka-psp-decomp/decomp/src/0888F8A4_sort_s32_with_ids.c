void swap_s32_with_id(s32*,u8*,s32*,u8*);
void sort_s32_with_ids(s32 *values,u8 *ids,u8 count,u8 mode) {
s32 tie,i,j;
if(mode<4) {
tie=mode&2;
if(mode==0) {
for(i=0;i<count;i++) {
for(j=0;j<count;j++) {
if(values[i]<values[j] || (tie && values[i]==values[j] && ids[i]<(*(u8*)(j+(u32)ids))))
swap_s32_with_id(&values[i],&ids[i],&values[j],&(*(u8*)(j+(u32)ids)));
}
}
} else {
for(i=0;i<count;i++) {
for(j=0;j<count;j++) {
if(values[j]<values[i] || (tie && values[i]==values[j] && ids[i]<(*(u8*)(j+(u32)ids))))
swap_s32_with_id(&values[i],&ids[i],&values[j],&(*(u8*)(j+(u32)ids)));
}
}
}
}
}