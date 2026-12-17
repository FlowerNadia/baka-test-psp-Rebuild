extern u8 msg_delayed_fade_in_step(void);
_Bool msg_fade_in_or_bypass(u8 a){if(a)goto yes;if(msg_delayed_fade_in_step()!=1)goto no;yes:return 1;no:return 0;}