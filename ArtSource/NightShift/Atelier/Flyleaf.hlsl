// Eight handleable paper and household memories. Virtual desk, painted pigment.
// 1 = album print, 2 = lacquer, 3 = pad, 4 = brass, 5 = timber, 6 = porcelain,
// 7 = tiny window, 8 = lamp, 9 = ink cutout, 10 = water, 11 = rubber transfer.
float3 v=normalize(float3(Sight)), n=normalize(float3(Facing));
if(dot(n,v)<0) n=-n;
float3 l=normalize(float3(Sol)), eye=normalize(v+l);
float3 p=float3(Location)-float3(Stamp);
float3 col=pow(max(float3(Pigment),.0001),2.2);
float surf=round(PA.x);
float edge=pow(saturate(1.-dot(n,v)),3.6);
float shade=smoothstep(-.25,.71,dot(l,n));
float3 light=lerp(lerp(float3(.30,.16,.27),float3(.31,.54,.94),saturate(.65+n.z*.55)),float3(1.16,1.,.89),shade);
float broad=dot(p,float3(.96,.36,.03));
float shine=saturate(dot(eye,n));
float gloss=.008;
float3 film=col;
if(surf==1.||surf==9.||surf==11.){
    film*=float3(Printed);
    light+=float3(.07,.095,.128);
    if(surf==9. || surf==11.)film=lerp(float3(.95,.87,.68),film,smoothstep(.0,.46,distance(float3(1,.87,.65),film)));
}
if(surf==2.)gloss=.19;
if(surf==3.){
    float d=abs(frac((p.x+p.y*.26)*.013)-.5);
    light*=.86+.1*smoothstep(.023,.048,d);
}
if(surf==4.)gloss=.63;
if(surf==5.){
    float wood=sin((p.x-.19*p.y)*.28+sin(p.y*.083)*1.27);
    light*=1.+wood*.045;
}
if(surf==6.)gloss=.18;
if(surf==7.)return col*.72;
if(surf==8.)return col*(1.55+.05*sin(Lift*2.6));
if(surf==10.){
    float rad=length(p.xy);
    float wave=sin(rad*.17-Lift*3.);
    light=lerp(float3(.97,.88,.63),float3(.42,.98,1.31),smoothstep(-.7,.31,wave));
    gloss=.19;
}
float d=length(p.xy*float2(.00365,.00264));
float strips=smoothstep(.69,.76,cos((broad-66)*.056));
float onDesk=saturate(1.-p.z/82.);
if(surf!=1.){
    light*=1.-.21*strips*smoothstep(170,332,abs(p.y-.11*p.x));
    light*=1.-onDesk*.42*(1.-smoothstep(.39,.85,d));
}
float r=pow(shine,33.);
float3 c=film*light*saturate(PA.y);
c+=gloss*float3(1,.84,.57)*(.44*pow(shine,7.)+r);
c+=edge*(.07+gloss*.53)*float3(.29,.63,.81);
float veil = 0.;
if(WidthCM>0.5 && float(B)<5900.)
{
    float3 d = float3(Location)-float3(Easel);
    float3 ax = normalize(float3(Horizontal));
    float3 ay = normalize(float3(Vertical));
    float3 az = normalize(float3(Along));
    float2 st = .5+float2(dot(d,ax),dot(d,ay))/WidthCM;
    float dr = dot(d,az);
    float edgeSafe=1.-smoothstep(.41,.48,max(abs(st.x-.5),abs(st.y-.5)));
    if(edgeSafe>.001 && dr>3.)
    {
        float3 wall = n;
        float facing = dot(wall,az);
        float fall = abs(facing);
        float2 slope = float2(dot(wall,ax),dot(wall,ay))*(-sign(facing)/max(.25,fall));
        float2 coarse = st*Pixels;
        float2 center = floor(coarse)+.5;
        float units = WidthCM/Pixels;
        float bias = units*(.39+2.7*(1.-fall));
        float total = 0.;
        [unroll]for(int y0=-1;y0<=1;y0++) [unroll]for(int x0=-1;x0<=1;x0++)
        {
            float2 tap = center+float2(x0,y0);
            float2 shift = tap-coarse;
            float2 contribution = saturate(.94-.54*abs(shift));
            float weight = contribution.x*contribution.y;
            float fromLight = Texture2DSampleLevel(Negative,NegativeSampler,tap/Pixels,0.).r;
            float delta = dr+dot(slope,shift)*units-fromLight;
            float cover = smoothstep(bias,bias+units*1.34,delta)*step(1.,fromLight);
            veil += weight*cover;
            total += weight;
        }
        veil = veil/max(.001,total)*edgeSafe*(1.-smoothstep(4050.,5750.,float(B)));
    }
}
float3 skyShade=lerp(float3(.43,.52,.825),float3(.62,.65,.87),float(surf==1.));
c*=lerp(float3(1,1,1),skyShade,veil*.93);
float spatial=1.-smoothstep(.62,1.38,d);
c*=lerp(float3(.81,.77,.93),float3(1.,1.,1.),spatial);
return lerp(c,float3(.094,.145,.285),smoothstep(1100.,1810.,float(B))*.65)*Density;
