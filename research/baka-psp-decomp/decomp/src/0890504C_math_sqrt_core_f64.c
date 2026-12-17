extern double __muldf3(double,double);
extern double __adddf3(double,double);
extern double __divdf3(double,double);
extern double D_089556F0;
extern char D_7FFFFFFF, D_000FFFFF;
typedef union { double value; struct { u32 lsw; u32 msw; } parts; } ieee_double_shape_type;
double math_sqrt_core_f64(double x)
{
	double z;
	u32 r,t1,s1,ix1,q1;
	s32 ix0,s0,q,m,t,i;
	ieee_double_shape_type ew_u;

	ew_u.value = x; ix0 = ew_u.parts.msw; ix1 = ew_u.parts.lsw;

	if((ix0&0x7ff00000)==0x7ff00000) {
	    return __adddf3(__muldf3(x,x),x);
	}
	if(ix0<=0) {
	    if(((ix0&(s32)&D_7FFFFFFF)|ix1)==0) return x;
	    else if(ix0<0)
		return __divdf3(D_089556F0,D_089556F0);
	}
	m = (ix0>>20);
	if(m==0) {
	    while(ix0==0) {
		m -= 21;
		ix0 |= (ix1>>11); ix1 <<= 21;
	    }
	    for(i=0;(ix0&0x00100000)==0;i++) ix0<<=1;
	    m -= i-1;
	    ix0 |= (ix1>>(32-i));
	    ix1 <<= i;
	}
	m -= 1023;
	ix0 = (ix0&(s32)&D_000FFFFF)|0x00100000;
	if(m&1){
	    ix0 += ix0 + ((ix1&0x80000000)>>31);
	    ix1 += ix1;
	}
	m >>= 1;

	ix0 += ix0 + ((ix1&0x80000000)>>31);
	ix1 += ix1;
	q = q1 = s0 = s1 = 0;
	r = 0x00200000;

	while(r!=0) {
	    t = s0+r;
	    if(t<=ix0) {
		s0   = t+r;
		ix0 -= t;
		q   += r;
	    }
	    ix0 += ix0 + ((ix1&0x80000000)>>31);
	    ix1 += ix1;
	    r>>=1;
	}

	r = 0x80000000;
	while(r!=0) {
	    t1 = s1+r;
	    t  = s0;
	    if((t<ix0)||((t==ix0)&&(t1<=ix1))) {
		s1  = t1+r;
		if(((t1&0x80000000)==0x80000000)&&(s1&0x80000000)==0) s0 += 1;
		ix0 -= t;
		if (ix1 < t1) ix0 -= 1;
		ix1 -= t1;
		q1  += r;
	    }
	    ix0 += ix0 + ((ix1&0x80000000)>>31);
	    ix1 += ix1;
	    r>>=1;
	}

	if((ix0|ix1)!=0) {
	    if (q1==(u32)0xffffffff) { q1=0; q += 1;}
	    else
	        q1 += (q1&1);
	}
	ix0 = (q>>1)+0x3fe00000;
	ix1 =  q1>>1;
	if ((q&1)==1) ix1 |= 0x80000000;
	ix0 += (m <<20);
	{ ieee_double_shape_type iw_u; iw_u.parts.msw = ix0; iw_u.parts.lsw = ix1; z = iw_u.value; }
	return z;
}
