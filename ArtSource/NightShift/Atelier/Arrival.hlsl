// Story palette. Make the midday key read in broad planes even when
// the real window throws a bright blind across a cheek or a fingertip.
float3 N=normalize(float3(Facing));
float3 V=normalize(float3(Viewer));
float3 pigment=max(.00007,float3(Pigment));
float3 L=normalize(float3(.66,.38,.79));
float u=saturate(.5+.5*dot(N,L));
float hemi=smoothstep(.07,.88,u);
float edge=1.-smoothstep(.04,.51,abs(dot(N,V)));
float facing=smoothstep(-.44,.93,dot(N,V));
float3 Shade=float3(.43,.445,.624);
float3 Top=float3(1.053,.979,.91);
float3 surface=lerp(Shade,Top,.67*hemi+.12*smoothstep(.35,.63,u)+.21*facing);
float3 low=float3(.048,.019,.036)*(1.-smoothstep(-.81,-.44,N.z));
float ev=-log2(max(float(EV),.0001));
float night=1.-smoothstep(5.18,6.76,ev);
float3 dusk=lerp(float3(1.,1.,1.),float3(.375,.522,.76),night);
if(Role<.5)
{
    float2 uv=printUV;
    float3 card=pigment*(.62+.26*hemi+.098*facing);
    // One soft diagonal streak of light in the laminate. It travels with
    // the viewing angle, stays off the black numerals, and never clips.
    float across=uv.x+.59*uv.y+dot(V,float3(-.55,.37,.11));
    float band=1.-smoothstep(.028,.14,abs(across-.49));
    float rule=1.-smoothstep(.003,.021,abs(across-.301));
    float inset=smoothstep(.0,.056,min(min(uv.x,1.-uv.x),min(uv.y,1.-uv.y)));
    card+=float3(.079,.075,.055)*(.67*band+.35*rule)*(.32+.68*pigment.g);
    return card*(.83+.17*inset)*dusk;
}
if(Role<1.5)
{
    float skin=smoothstep(.04,.163,pigment.r-pigment.b);
    float3 warm=float3(.123,.038,.025)*(1-hemi);
    float soft=.67+.29*smoothstep(.24,1.,dot(N,normalize(float3(.25,-.42,1.))));
    float3 arm=pow(pigment,.904)*float3(1.07,1.005,1.028);
    arm*=surface+skin*(warm+float3(.071,.062,.063));
    arm=lerp(arm,arm*soft+float3(.028,.013,.024),skin*(1.-facing)*.55);
    arm+=skin*(low+float3(.036,.008,.005)*hemi);
    arm+=edge*.047*float3(.84,.69,.67);
    return (.96*arm+float3(.006,.005,.01))*dusk;
}
float3 laid=pow(pigment,.939)*surface;
laid+=pigment*low;
laid+=edge*float3(.018,.016,.022);
return (laid+float3(.005,.006,.009))*float3(.91,.96,.99)*dusk;