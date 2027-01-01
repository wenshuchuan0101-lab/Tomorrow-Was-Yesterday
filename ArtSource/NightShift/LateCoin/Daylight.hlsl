// The amber side of the desk. Centimetre-space ink materials illuminated
// by a depth capture of the real folded set. No temporal or pixel noise.
float3 n=normalize(float3(Facing));
float3 V=normalize(float3(Sight));
n=dot(n,V)<0?-n:n;
float3 q=float3(Location)-float3(StageSpace);
float3 ray=-V;
float3 key=normalize(float3(.526,-.716,.991));
float3 viewLight=normalize(float3(.66,-.71,.44));
float sun=saturate(dot(ray,viewLight));
float up=ray.z;
float dusk=1.-Fantasy;
float3 hue=pow(max(.0001,float3(Pigment)),2.18);
float fam=PA.x;
float fill=clamp(PA.y,.07,1.4);
// A hand-painted sky wraps the outside of the distant book spines only.
// Mirror at the two rear quarters. A gentle drift never pans the level.
float phi=atan2(ray.y,ray.x)*.318309886+.584;
float longitude=1.-abs(frac(.5*phi)*2.-1.);
float latitude=.558-asin(clamp(ray.z,-.999,.999))*.77;
float2 pano=float2(.022+.956*longitude+.0017*sin(.028*PaintClock),clamp(latitude,.007,.994));
float3 plate=Texture2DSampleLevel(Vista,VistaSampler,pano,0.).rgb;
float3 stratus=plate*float3(1.524,1.539,1.735)+.011;
stratus=lerp(stratus,float3(.159,.44,1.15),smoothstep(-.02,.078,.078-latitude));
stratus=lerp(stratus,float3(.407,.485,.992),smoothstep(.914,1.07,latitude));
stratus+=float3(1.46,.791,.268)*(pow(sun,15.)+.88*pow(sun,73.)+1.34*pow(sun,360.));
stratus=lerp(stratus,pow(stratus,.966)*float3(.923,.937,1.01),dusk);
// Integrate the light from three adjacent parts of the high glass.
// Each slot has a constant coordinate along the sun vector. Integrating
// only from the eye to the receiver lets the desk, books and leaves cut
// the shafts, without screen-space streaks or frame-varying samples.
float3 planeW=normalize(float3(.458,.84,.36384));
float slotDistance=dot(planeW,q);
float heading=dot(planeW,ray);
float3 halfW=float3(253.,52.,293.);
float3 coord=slotDistance-float3(2250.,2654.,4196.);
float3 lo=coord-max(0.,heading*float(B));
float3 hi=coord-min(0.,heading*float(B));
float3 entry=saturate(.5+.5*lo/halfW);
float3 leave=saturate(.5+.5*hi/halfW);
float3 middleSlot=saturate(.5+.5*(coord-.5*heading*float(B))/halfW);
float3 integral=(leave*leave*(3.-2.*leave)-entry*entry*(3.-2.*entry))*halfW;
float3 depthOfLight=lerp(3.*middleSlot*(1.-middleSlot)*float(B),integral/max(.002,abs(heading)),smoothstep(.002,.019,abs(heading)));
float through=dot(min(1.,depthOfLight*.00085),float3(.74,.22,.38));
float across=saturate(dot(ray,normalize(float3(.965,-.209,.242))));
float tHigh=smoothstep(1130.,2430.,q.z);
float honey=through*pow(across,4.)*(.55+.45*tHigh)*(.33+.67*Fantasy);
float3 pollen=float3(.237,.115,.05)*honey;
if(abs(fam-8.)<.35)return stratus+pollen;
float3 skyWarm=float3(1.08,.749,.406);
float3 cool=float3(.245,.443,.689);
float positive=saturate(dot(n,key));
float3 H=normalize(key+V);
float wrap=smoothstep(-.32,.61,dot(n,key));
float h=saturate(dot(H,n));
float fresnel=pow(1.-saturate(dot(n,V)),3.);
float hemi=n.z*.5+.5;
float dist=float(B);
float3 P=float3(Location)-float3(Stamp);
float3 reflections=reflect(ray,n);
float3 normAbs=abs(n);
float2 U=q.xy*normAbs.z+q.yz*normAbs.x+q.xz*normAbs.y;
float2 f=0.012*U;
float fine=1.-smoothstep(.03,.19,max(fwidth(f.x),fwidth(f.y)));
if(fam>19.5&&fam<21.49)
{
    float fogHeight=1.-smoothstep(-2530.,1300.,q.z+.12*(q.y-2200.)+170.*sin(.000725*q.x));
    float3 farSun=lerp(float3(.39,.498,.85),float3(1.91,1.43,.926),wrap);
    float3 farLight=hue*farSun*fill;
    float haze=saturate(.015+.702*smoothstep(8300.,23400.,dist)+.37*fogHeight);
    float3 fog=lerp(float3(.3,.36,.847),float3(.919,.829,1.442),smoothstep(-3200.,3060.,q.z));
    // Cool pools on the lower arcades, warm along the western crowns.
    float bank=smoothstep(-1300.,1000.,q.z)*smoothstep(-.05,.42,ray.x);
    float cloudrift=smoothstep(-.31,.887,cos(q.x*.00087+q.y*.000273-q.z*.00158));
    haze*=.84+.18*cloudrift;
    float day=1.-smoothstep(-4820.,3280.,q.y-1700.+q.z*.46);
    fog=lerp(fog,float3(1.467,.941,.58),day*.48*bank);
    float3 west=float3(1.39,.893,.412)*pow(sun,8.);
    float3 blueEdge=float3(.049,.136,.372)*smoothstep(.16,.52,up);
    float3 depth=lerp(farLight,fog,min(.52,haze*.72))+west+blueEdge;
    // The arch and slender mullions remain silhouetted against a lower
    // contrast painted, moving-distance background.
    float windowMask=1.-smoothstep(5820.,6510.,max(abs(q.x-2600.),abs(q.y-2280.)));
    float atFoot=(1.-smoothstep(-970.,1918.,q.z))*smoothstep(6600.,9200.,dist);
    float atmosphere=saturate(.074+haze*.554+.171*atFoot-.123*windowMask);
    if(windowMask<.86 && q.z<1240.)depth*=float3(.895,.985,1.087);
    // The amber fringe along the left pane is local to the sun.
    float shaft=pow(sun,6.)*(.56+.44*pow(saturate(.5+.5*sin(ray.y*66.+ray.z*11.)),4.));
    depth+=float3(1.38,.72,.186)*shaft;
    if(fam>20.5)atmosphere=max(.647,atmosphere);
    float horizon=smoothstep(10100.,24700.,dist);
    float3 cobalt=lerp(float3(.059,.107,.272),float3(.326,.396,.784),smoothstep(-3000.,3800.,q.z));
    float3 wall=lerp(depth*1.22,stratus,atmosphere);
    // Switch from air to reflected sky at the underside of receding bridges.
    wall=lerp(wall,cobalt,.149*horizon+.086*cloudrift);
    float fgWindow=windowMask*step(q.z,5790.);
    wall=lerp(wall,1.14*farLight+.21*cobalt,fgWindow*.52);
    float3 veilColour=float3(1.44,.85,.37);
    float beam0=smoothstep(.13,1.,day)*smoothstep(.0,1.,bank);
    float beam1=pow(saturate(.5+.5*cos(.00133*q.x+.00173*q.y+.00115*q.z)),2.);
    wall+=veilColour*((.24+.57*beam1)*beam0+.077*windowMask*wrap);
    return wall+pollen;
}
// Depth photographed through the window from the actual tiny actors. Filter
// the umbra on the surface, correcting the slope relative to the receiver.
float shade=0.;
if(WidthCM>0.5 && dist<13500.)
{
    float3 d=float3(Location)-float3(Easel);
    float3 ax=normalize(float3(Horizontal));
    float3 ay=normalize(float3(Vertical));
    float3 az=normalize(float3(Along));
    float2 st=.5+float2(dot(d,ax),dot(d,ay))/WidthCM;
    float dr=dot(d,az);
    float edgeSafe=1.-smoothstep(.44,.499,max(abs(st.x-.5),abs(st.y-.5)));
    if(edgeSafe>.001 && dr>3.)
    {
        float facing=dot(n,az);
        float fall=abs(facing);
        float2 slope=float2(dot(n,ax),dot(n,ay))*(-sign(facing)/max(.21,fall));
        float2 coarse=st*Pixels;
        float2 ctr=floor(coarse)+.5;
        float units=WidthCM/Pixels;
        float bias=units*(.37+2.31*(1.-fall));
        float total=0.;
        [unroll]for(int y0=-1;y0<=1;y0++) [unroll]for(int x0=-1;x0<=1;x0++)
        {
            float2 tap=ctr+float2(x0,y0);
            float2 shift=tap-coarse;
            float2 contribution=saturate(.99-.51*abs(shift));
            float weight=contribution.x*contribution.y;
            float fromLight=Texture2DSampleLevel(Negative,NegativeSampler,tap/Pixels,0.).r;
            float delta=dr+dot(slope,shift)*units-fromLight;
            float cover=smoothstep(bias,bias+units*1.27,delta)*step(.5,fromLight);
            shade+=weight*cover;total+=weight;
        }
        shade=shade/max(.001,total)*edgeSafe;
    }
}
// Project window jambs and transoms on every real receiving surface.
float3 onWindow=q+key*(7150.-q.x)/key.x;
float2 bands=abs(frac((onWindow.yz+float2(160.,580.))/float2(1290.,1450.))-.5);
float bar=(1.-smoothstep(.018,.051,bands.x))+.72*(1.-smoothstep(.011,.044,bands.y));
float well=.61+.39*smoothstep(-.72,.45,cos(.00122*onWindow.y+.83));
float ad=well*(1.-saturate(bar)*.755);
float visibility=(1.-shade)*ad;
float penumbra=1.-visibility;
float3 ambient=lerp(float3(.21,.154,.226),float3(.379,.654,1.04),hemi);
ambient*=.68+.144*(n.x*.5+.5);
ambient+=float3(.013,.019,.086)*hemi;
float3 bounce=lerp(float3(.089,.061,.065),float3(.025,.084,.107),n.y*.5+.5);
float3 reflected=lerp(bounce,float3(.036,.083,.112),hemi);
float desk=1.-smoothstep(60.,580.,abs(q.z-984.));
ambient+=float3(.177,.065,.028)*desk*(1.-hemi);
float3 direct=(.34*wrap+2.26*positive)*skyWarm*visibility;
float diagonal=q.y+.735*q.x-.127*q.z;
float beam=exp(-pow(abs((diagonal-1640.)*.0028),2.))+.72*exp(-pow(abs((diagonal-3682.)*.00152),2.));
direct*=float3(.95,.996,.933)+beam*float3(.59,.39,.179);
float windowSpan=.52+.48*smoothstep(-.79,.37,sin((q.y+.65*q.x-.31*q.z)*.0037)+.22*sin(.019*q.x));
direct*=.43+.93*windowSpan;
float3 scatter=float3(.585,.206,.061)*pow(sun,22.)*visibility;
direct+=scatter;
float3 spill=float3(.476,.78,1.2)*.14*saturate(dot(n,normalize(float3(.34,.65,.7))));
float3 light=ambient+direct+spill;
float gloss=.027, rough=21.;
float strand=sin(f.x*1.87+.14*sin(f.y*2.01))*sin(f.y*4.1+.21*f.x);
float brush=sin(.83*f.x+.37*f.y)*cos(1.17*f.y+.52*sin(.73*f.x));
float tint=.014*brush+.007*strand;
if(abs(fam-12.)<.45) {
    tint+=.063*fine*sin(f.x*35.)*cos(f.y*38.)+.023*strand;
    gloss=.057;rough=21.;
}
if(abs(fam-13.)<.45) {
    float lat=q.x*.027+sin(q.y*.0048)*.6+sin(q.x*.002+.29*sin(q.y*.001))*.57;
    tint+=.081*sin(lat)+.037*sin(lat*3.+.102*lat)+fine*.031*sin(19.*lat+.46*brush);
    gloss=.075;rough=57.;
}
if(abs(fam-14.)<.45) {gloss=.081;rough=41.;}
if(abs(fam-15.)<.45) {
    tint+=.015*fine*sin(11.*f.x+sin(f.y))*sin(16.*f.y);
    gloss=.016;rough=10.;
}
if(abs(fam-17.)<.45) {gloss=.355;rough=139.;}
if(abs(fam-26.)<.45) {
    light+=float3(.47,.49,.056)*visibility*saturate(-dot(n,key)+.33);
    tint+=.035*brush;gloss=.129;rough=44.;
    light+=float3(.67,.62,.053)*pow(saturate(.24+dot(-key,n)),1.7)*visibility;
}
if(abs(fam-29.)<.4){tint=.002*brush;gloss=.048;}
float metal=(abs(fam-4.)<.47||abs(fam-16.)<.46||abs(fam-23.)<.44)?1.:0.;
if(metal>0.) {gloss=.92;rough=88.;}
float3 rgb=hue*(1.+tint)*light;
rgb+=reflected*(.087+.174*(1.-hemi))*(1.-metal*.39);
// Cover cloth, sized paper and glaze catch different amounts of the broad
// bright window. Use the reflected direction on each face, not screen UVs.
float2 panel=reflections.xy*float2(6.83,5.11)+.0021*q.xy;
float shineWest=saturate(dot(reflections,normalize(float3(.75,-.32,.54))));
float lobe=pow(shineWest,13.)*saturate(.31+hemi);
float slot=smoothstep(.028,.079,abs(frac(panel.y)-.5))*smoothstep(.024,.063,abs(frac(panel.x)-.5));
float cloth=1.-smoothstep(.05,.49,abs(fam-12.));
float paper=1.-smoothstep(.05,.48,abs(fam-15.));
float fired=1.-smoothstep(.05,.48,abs(fam-17.));
float timber=1.-smoothstep(.05,.48,abs(fam-13.));
float resin=1.-smoothstep(.05,.46,abs(fam-14.));
rgb+=float3(1.33,.879,.451)*lobe*(.147*cloth+.312*timber+.35*resin+.033*paper+.644*fired)*(.27+.73*slot)*(.18+.82*visibility);
float3 reflectedSky=lerp(float3(.165,.184,.32),float3(.594,.952,1.),smoothstep(-.18,.74,reflections.z));
float glint=pow(h,rough)*visibility;
float rim=fresnel*lerp(.64,1.75,wrap)*(.87-.45*shade);
float brushLight=smoothstep(.2,.35,reflections.z)*(1.-smoothstep(.4,.52,reflections.z));
float3 sunlit=lerp(float3(1.18,.99,.65),float3(1.56,1.06,.42),metal);
rgb+=gloss*(sunlit*2.59*glint+reflectedSky*rim*.57+reflectedSky*brushLight*.108);
if(metal>0.) {
    float atHorizon=smoothstep(-.43,.32,reflections.z);
    float strip=pow(saturate(.5+.5*sin(2.36*reflections.z+6.24*reflections.x+.3)),5.);
    float lampGlint=pow(saturate(dot(reflections,normalize(float3(.365,-.828,.43)))),16.);
    float3 shine=hue*(.22+1.18*strip)*lerp(float3(.405,.265,.394),float3(1.56,1.39,1.068),atHorizon);
    rgb=rgb*(.58+.34*hemi)+shine+float3(.855,.582,.333)*(lampGlint*1.7+.087*wrap);
}
float varnish=abs(fam-17.)<.45?1.:0.;
if(varnish>.5){
    float2 glassC=float2(atan2(reflections.x,reflections.y)*2.7,reflections.z*5.8);
    float brightPane=smoothstep(.27,.65,reflections.z)*smoothstep(.043,.095,abs(frac(glassC.x)-.5))*smoothstep(.038,.088,abs(frac(glassC.y)-.5));
    rgb+=float3(1.,.937,.791)*.55*brightPane*(.26+fresnel+.21*hemi);
    float glazeWave=sin(q.z*.048+.26*brush+.32*strand);
    rgb+=hue*(.142+.047*glazeWave)*float3(.936,1.467,1.185);
    rgb+=float3(.927,.617,.15)*fresnel*fresnel*wrap;
    rgb+=float3(.078,.087,.117)*pow(saturate(1.-abs(dot(n,V))),2.);
}
rgb+=rim*(skyWarm*.165+.063*reflectedSky);
float3 lamp=q-float3(5090.,4835.,4120.);
float pool=exp(-dot(lamp.xy,lamp.xy)/297000.)*saturate(.15-lamp.z/280.);
rgb+=float3(1.36,.69,.156)*pool*(hue+.163)*hemi;
if(abs(fam-23.)<.47)rgb=rgb*1.25+float3(.56,.187,.009);
if(abs(fam-28.)<.44)rgb=hue*.8+reflectedSky*fresnel*.071;
if(abs(fam-18.)<.47)rgb=hue*(1.22+.53*wrap)+.22*skyWarm*hemi;
if(abs(fam-2.)<.45)rgb=hue*1.21;
if(abs(fam-27.)<.45)rgb=hue*float3(4.67,3.67,2.54);
if(abs(fam-22.)<.47){
    float r=q.y*.029+PaintClock*1.35+sin(q.x*.025+1.66*PaintClock);
    float caustic=pow(saturate(cos(r*.93+.5*brush)*sin(r+.19*q.x)),6.);
    float curl=smoothstep(.79,.86,sin(r*.51+.21*sin(r)+.3*cos(q.x*.07)));
    rgb=lerp(hue*float3(.64,.93,1.05),reflectedSky*.77,.28+.58*fresnel);
    rgb+=skyWarm*visibility*(caustic*.40+.17*curl)+float3(.05,.208,.186)*saturate(cos(r*.91));
}
float foot=(1.-smoothstep(18.,75.,abs(P.z+Lift)))*(1.-smoothstep(4.,62.,length(P.xy)));
float3 pup=q-float3(Puppy);
float paw=(1.-smoothstep(9.,39.,abs(pup.z)))*(1.-smoothstep(9.,81.,length(pup.xy)));
if(fam<22.5)rgb*=1.-.47*hemi*hemi*max(foot*saturate(1.-Lift/277.),paw);
rgb*=fill;
// Use object space to keep the worktable's dark accents crisp even in
// the high establishing shot. Only the skyline falls away into the sky.
float nearSet=1.-smoothstep(3950.,5550.,length(q.xy-float2(2630.,2200.)));
float air=smoothstep(2200.,10540.,dist)*lerp(.276,.031,nearSet);
float3 warmRim=float3(1.46,.709,.201);
float sunEdge=pow(saturate(1.-abs(dot(n,V))),4.)*smoothstep(-.25,.58,dot(n,key));
rgb+=float3(1.63,.988,.378)*sunEdge*(.66+.42*wrap)*(1.-.58*shade);
float crown=smoothstep(.74,.98,dot(normalize(n+float3(.015,.03,.0)),H));
rgb+=warmRim*(.13+.58*gloss)*visibility*(crown*.83+.74*fresnel);
rgb*=1.+.15*visibility;
rgb+=hue*float3(1.,.42,.076)*.087*hemi*visibility;
// Broken streaks in the sunlit part of the broad leather mat.
if(abs(q.z-980.)<8. && cloth>.5){
    float b0=.5+.5*cos(.036*q.x+.021*q.y+.29*brush);
    float broad=pow(saturate(.5+.5*cos(.0052*q.x+.0028*q.y)),2.);
    float glare=pow(hemi,3.)*visibility*(.035+.14*b0)*broad;
    rgb+=float3(1.47,.841,.263)*glare;
    rgb*=lerp(float3(.712,.841,.888),float3(1.163,1.086,.978),visibility);
}
float3 fogTint=lerp(float3(.325,.521,.811),float3(.718,.746,1.),hemi);
rgb=lerp(rgb,fogTint,air);
// Narrow pools of coloured contact occlusion on the receiving desk.
if(abs(q.z-980.)<12.){
    float2 rimBox=abs(q.xy-float2(1031.,2100.))-float2(477.,1501.);
    float boardShade=1.-smoothstep(.0,134.,length(max(.0,rimBox)));
    float2 rackBox=abs(q.xy-float2(4020.,421.))-float2(722.,375.);
    float cupboard=1.-smoothstep(.0,166.,length(max(.0,rackBox)));
    float bowl=1.-smoothstep(.0,518.,length(q.xy-float2(3035.,1050.)));
    float ink=saturate(dot(float3(boardShade,cupboard,bowl),float3(.46,.34,.47)));
    rgb*=1.-ink*float3(1.,.95,.79);
    // The dyed suede drinks the warmest grazing reflections, catching
    // a broad stripe of skylight at the foot of the cabinet instead.
    float leather=cloth*(1.-smoothstep(.5,1.4,abs(q.z-980.)))*step(.54,n.z);
    float streak=smoothstep(-.48,.62,sin(.00194*q.x+.00164*q.y+.14*brush));
    float3 patina=hue*lerp(float3(.26,.38,.67),float3(.29,.75,1.02),streak)*(.32+.68*visibility);
    rgb=lerp(rgb,rgb*float3(.57,.83,.93)+patina*(1.-ink),leather);
}
float veil=pow(sun,10.)*smoothstep(570.,3920.,dist);
float3 glair=float3(.84,.483,.127)*veil;
rgb+=glair*(.63+.41*windowSpan);
float depthBand=smoothstep(1290.,6350.,dist)*(1.-smoothstep(6800.,10000.,dist));
rgb=lerp(rgb,float3(.327,.517,.983),depthBand*.082);
float sunrise=exp(-pow(abs((diagonal-1199.)*.0017),2.))*smoothstep(784.,3600.,dist);
rgb+=float3(.255,.119,.039)*sunrise*smoothstep(311.,2472.,q.z)*(.1+.26*visibility);
rgb*=lerp(float3(.818,.838,.925),float3(1.,1.,1.),Fantasy);
// Low grazing sun on the exposed fibres of the opening page.
if(paper>.5){
    float2 st0=(q.xy-float2(1040.,548.))/float2(382.,344.);
    float foot0=exp(-dot(st0,st0))*saturate(1.-abs(q.z-1103.)*.01);
    float oblique=pow(1.-saturate(dot(n,V)),2.1);
    rgb+=float3(.59,.275,.069)*oblique*visibility*(.19+.94*foot0);
    rgb+=float3(.28,.085,.014)*foot0*(.12+.48*visibility);
    rgb*=1.-.114*(1.-visibility)*float3(1.,.62,.14);
}
rgb+=pollen;
float3 paper0=max(.0001,rgb);
return pow(paper0,float3(1.043,1.035,1.025))*1.11;
