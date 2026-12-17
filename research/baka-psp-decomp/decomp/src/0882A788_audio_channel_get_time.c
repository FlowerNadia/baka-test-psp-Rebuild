extern u8 audio_manager[];
s32 acs_get_sound_status(s32);s32 acs_api_sound_get_active_adxt(s32);void adxt_query_time(s32,s32*,s32*);
void audio_channel_get_time(u8 a,s32 *out,s32 *rate){volatile s32*p;if(a>=12)goto invalid;p=(s32*)((u32)audio_manager+((a<<6)+(a<<2)));if(acs_get_sound_status(*p)!=2)goto notready;{s32 n,d;adxt_query_time(acs_api_sound_get_active_adxt(*p),out,rate);n=*(volatile s32*)out;d=*(volatile s32*)rate;*out=n/(d/60);}goto done;
invalid:*out=0;*rate=1;return;
notready:*out=0;*rate=1;
done:;}