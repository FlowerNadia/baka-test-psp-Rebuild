f32 gmo_remap_curve_time(f32 value,f32 start,f32 end,s32 mode){
if(start==end)mode=0;
value-=start;end-=start;
if(value<0.0f){switch(mode&0xf00){case 0:value=0.0f;break;
case 0x100:value=value-(s32)(value/end)*end+end;break;
case 0x200:end+=end;value=value-(s32)(value/end)*end+end;end-=value;if(end<value)value=end;break;
case 0x300:case 0x400:value=0.0f;break;}}
else if(value>=end){switch(mode&0xf000){case 0:value=end;break;
case 0x1000:value=value-(s32)(value/end)*end;break;
case 0x2000:end+=end;value=value-(s32)(value/end)*end;end-=value;if(end<value)value=end;break;
case 0x3000:case 0x4000:value=end;break;}}
return start+value;
}