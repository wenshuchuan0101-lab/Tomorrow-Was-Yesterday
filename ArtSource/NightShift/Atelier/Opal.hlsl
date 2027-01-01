// A print trim for the live office cameras, downstream of the existing
// lighting and brush stroke. The stage/robot split has two different lenses.
// Position is that of this view (not that of the owning pawn).
float3 original=Scene.rgb;
float3 eye=float3(LensOrigin);
if(abs(eye.x)>24000.)return original;
float3 c = max(original,0.);
float v=dot(c,float3(.227,.685,.088));
float br=smoothstep(.43,.91,v);
float shade=1.-smoothstep(.15,.54,v);
float peak=max(max(c.r,c.g),c.b);
float sun=smoothstep(.019,.158,c.r-c.b)*smoothstep(-.116,.031,c.g-c.b);
float red=smoothstep(.085,.39,c.r-c.g);
float blue=smoothstep(.043,.31,c.b-c.r);
float3 outInk=c;
if (eye.z < -8500.)
{
    // Deep blue / heather shadow, persimmon and bone on exposed tissue. Avoid
    // veiling the whites of the paper, or turning the dark wood blue-green.
    float iris = 1.-smoothstep(.022,.24,v);
    outInk=lerp(c,v.xxx,.105*blue+.053*red);
    outInk+=float3(.009,.006,.002)*shade+float3(.016,.012,.026)*iris;
    outInk+=red*float3(.018,.011,.002)*(.42+shade);
    outInk*=lerp(float3(1.023,.998,1.013),float3(1.004,1.006,.984),br);
    return outInk;
}
// Roll the strong yellows at the top of the curve towards warm cream rather
// than putting an orange cast on every plane. The horizontal light stays.
float seat=Staging.x;
float morning=Staging.y;
float dusk=Staging.z;
float stain=sun*(.068+.107*morning+.095*dusk+.185*br+.165*seat);
float3 base=lerp(c,v.xxx,stain);
float3 cool=lerp(float3(.986,.999,1.039),float3(.953,.996,1.098),shade);
float3 warm=float3(1.013,1.004,.987);
outInk=base*lerp(cool,warm,br);
outInk+=float3(.002,.003,.006)*shade;
outInk+=float3(-.024,.004,.046)*(1.-br)*sun*(.56*morning+.84*dusk+.68*seat);
outInk+=float3(.022,.005,.008)*red*(1.-br)*(.65*morning+.24*dusk);
// A broad practical bounce from the window on the opposite side of the
// conference table. Lens-local, and limited to the handover.
if(seat>.001)
{
    float2 uv=GetViewportUV(Parameters);
    float2 d=(uv-float2(.514,.482))*float2(1.8,1.44);
    float portrait=exp(-9.2*dot(d,d));
    float soft=1.-smoothstep(.7,1.,v);
    outInk*=1.-seat*.083*br*(1.-portrait);
    outInk+=float3(.033,.024,.016)*portrait*soft*seat;
    outInk+=float3(.017,.023,.031)*seat*(1.-portrait)*smoothstep(.114,.64,v)*.81;
    outInk+=float3(-.015,.002,.029)*seat*(1.-portrait)*sun;
}
// Keep the tonal hierarchy and the hue of original out-of-range bloom.
float safe=1.-smoothstep(1.02,1.37,peak);
// Put the warmth back into the skin. Use the mask solely to mix the
// two prints; it does not move or brighten the set.
float2 uvp=GetViewportUV(Parameters);
float2 focus=(uvp-float2(.503,.381))*float2(1.85,1.12);
float face=seat*exp(-31.*dot(focus,focus));
float stock=.28+.12*morning+.09*dusk+.103*br+.058*seat;
stock*=1.-face*.76;
float skinSeal=seat*smoothstep(.63,.84,uvp.x)*smoothstep(.43,.58,uvp.y);
stock*=1.-.45*skinSeal;
float3 picture=lerp(original,outInk,safe*stock);
picture+=float3(.014,.013,.006)*face;
return max(picture,.0);