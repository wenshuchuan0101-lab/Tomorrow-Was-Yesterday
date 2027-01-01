// Daybreak. A painted sky fixed to the horizon, and printing strokes
// fixed to the surface of the water. Camera motion doesn't re-seed either.
struct Morning
{
    float cell(float2 xy)
    {
        float3 v=frac(xy.xyx*float3(.1071,.11369,.13787));
        v+=dot(v,v.yxz+17.37);
        return frac((v.x+v.y)*v.z);
    }
    float wash(float2 p)
    {
        float2 q=floor(p);
        float2 w=frac(p);
        w=w*w*(3.-2.*w);
        float a=lerp(cell(q),cell(q+float2(1,0)),w.x);
        float b=lerp(cell(q+float2(0,1)),cell(q+1),w.x);
        return lerp(a,b,w.y);
    }
    float pulp(float2 x)
    {
        float n=wash(x)*.537;
        float2 y=float2(1.65*x.x-.83*x.y,.83*x.x+1.65*x.y)+14.18;
        n+=.274*wash(y);
        n+=.14*wash(2.27*x+1.47*y+7.47);
        n+=.05*wash(x*8.4+19.78);
        return n;
    }
    float edge(float d, float a)
    {
        return smoothstep(-a,a,d);
    }
    float3 air(float3 r,float3 sun,float t,float hero)
    {
        float h=r.z;
        float look=saturate(.5+.5*dot(sun,r));
        float d=length(r-sun);
        float facing=pow(look,2.38);
        float3 east=float3(1.27,.453,.181);
        float3 north=float3(.346,.346,.712);
        float3 dawn=lerp(north,east,facing);
        float3 high=lerp(float3(.065,.239,.638),float3(.317,.218,.548),facing*.69);
        float3 warm=lerp(float3(.98,.215,.207),float3(1.02,.28,.32),hero);
        float3 airCol=lerp(dawn,lerp(float3(.24,.312,.676),warm,facing),smoothstep(.004,.205,h));
        airCol=lerp(airCol,high,smoothstep(.118,.461,h));
        airCol=lerp(airCol,float3(.025,.114,.421),smoothstep(.47,1.02,h));
        float noon=smoothstep(-.16,.265,h);
        float glow=exp(-max(d-.077,0.)*6.8);
        float band=exp(-abs(h-.028)*11.3);
        airCol+=float3(.37,.223,.12)*band*(.31+.69*facing);
        airCol+=float3(1.13,.668,.172)*glow;
        float2 q=float2(r.y*1.7+.755*r.x+.17*r.z,r.z)*float2(2.1,13.4);
        q.x-=.009*t;q.y+=.185*wash(q*.6);
        float distanceCloud=pulp(q+31.);
        float streak=wash(q*float2(1.07,5.44)-5.);
        float grain=pulp(2.91*q*float2(.69,1.41)+float2(56.6,.014*t));
        float amount=distanceCloud+.15*streak+.19*grain;
        float fade=1.-smoothstep(.53,.9,h);
        float field=amount-.645+.041*fade - .15*(1.-smoothstep(.11,.276,d));
        float scarf=smoothstep(-.26,.052,field)*fade;
        float silhouette=edge(field,.008);
        float edges=smoothstep(.002,.097,field);
        float light=1.-smoothstep(.005,.045,field+.026*(grain-.38));
        float washLight=saturate(.51+1.81*(distanceCloud-.47)-1.04*edges+2.*glow);
        float3 ice=lerp(float3(.29,.225,.538),float3(.959,.418,.374),facing);
        float3 peach=lerp(float3(.953,.519,.45),float3(1.65,.964,.525),facing);
        float3 clouds=lerp(ice,peach,washLight);
        clouds+=float3(.53,.263,.074)*light*(.34+.66*facing)+.38*glow;
        airCol=lerp(airCol,clouds,.213*scarf+.77*silhouette*fade);
        // Let the rising sun print through the lowest strip of cirrus.
        float fine=wash(q*float2(.91,14.37)+8.4);
        float veil=edge(fine+.42*grain-.932,.029)*facing*exp(-abs(h-.11)*11.3);
        float rim=exp(-abs(d-.085)*100.);
        float arc=1.-smoothstep(.080,.082,d);
        airCol+=float3(2.22,2.95,1.89)*arc*(1.-.626*silhouette)*(1.-.313*veil);
        airCol+=float3(.38,.241,.091)*rim;
        airCol+=veil*float3(.46,.351,.249);
        return airCol;
    }
};
Morning m;
float3 v=normalize(float3(LookWS));
float3 r=-v;
float3 sun=normalize(float3(Sunward));
float3 p=float3(PointCM)-float3(Stand);
float t=Tide;
float farCM=EyeCM;
float kind=Filament.x;
float exposure=1.;
if(Room>1.5 || Room<-.01)
{
    r=normalize(float3(705.,215.-float3(PointCM).y,float3(PointCM).z-114.));
    // The arch and the west sill face in opposite directions.
    // In the miniature Stand is the floor below the middle mullion.
    if (Room<-.01) r=normalize(float3(705.,p.y,p.z-114.));
    sun=normalize(float3(1,.041,.113));
    kind=r.z>0.?8.:9.;
    p=float3(932.,0.,95.)+r*(1770./max(.017,-r.z));
    exposure=abs(Room);
}
float glow=saturate(dot(sun,r));
float3 dusk=float3(1.,.45,.146);
float3 cream=float3(1.,.783,.392);
float3 blue=float3(.126,.258,.574);
float nearSun=pow(glow,8.);
if(kind>7.5 && kind<8.5)
{
    float3 s=m.air(r,sun,t,saturate(abs(Room)));
    float water=1.-smoothstep(-.066,-.009,r.z);
    float3 distant=lerp(float3(.402,.363,.484),float3(.92,.485,.33),nearSun);
    return lerp(s,distant,water)*exposure;
}
if(kind>8.5 && kind<9.5)
{
    float2 u=normalize(r.xy+.0001);
    float along=dot(normalize(sun.xy),u);
    float crossDir=dot(normalize(float2(-sun.y,sun.x)),u);
    float az=crossDir*step(0.,along)+(1.-step(0.,along));
    float2 coord=float2(p.x*sun.x+p.y*sun.y,-p.x*sun.y+p.y*sun.x);
    float2 uv0=coord*float2(.0072,.00107);
    float ripple=m.pulp(uv0*.52+float2(-t*.24,t*.038));
    float swell=m.wash(uv0*.364+float2(t*.1,3.2));
    float roll=2.*m.pulp(uv0*float2(.137,.741)+float2(5.02+t*.181,12.6+1.09*swell))-1.;
    float basin=m.pulp(p.xy*float2(.000316,.000417)+float2(0.,t*.034));
    float2 uv=uv0+float2(1.12*ripple+.43*swell,roll*.061);
    float fade=smoothstep(.028,.45,-r.z);
    float2 rate=fwidth(uv);
    float fine=1.-smoothstep(.14,.77,max(rate.x,rate.y));
    float a=m.wash(uv+float2(t*.37,-.048*t));
    float b=m.wash(uv*2.46+float2(-.535*t,8.2));
    float c=m.wash(uv*5.47+float2(.574*t,2.4));
    float striation=a*.6+b*.29+c*.11;
    float edge=.027+min(.134,rate.x*.48);
    float specular=m.edge(striation+.127*ripple-.727,edge);
    float shade=m.edge(striation-.368,edge);
    float2 curl=uv*float2(.4,1.44);
    float layer=m.wash(curl+float2(.077*t,7.4));
    float3 deep=lerp(float3(.024,.088,.265),float3(.019,.391,.442),saturate(.31*layer+.84*basin));
    float3 bay=lerp(float3(.29,.323,.641),float3(.733,.258,.307),saturate(.53+.41*roll+.46*(basin-.53)));
    float3 horizon=lerp(float3(.237,.274,.561),float3(1.16,.403,.217),nearSun);
    float3 sea=lerp(bay,deep,smoothstep(.084,.398,-r.z));
    sea=lerp(horizon,sea,smoothstep(.005,.195,-r.z));
    float reflected=exp(-abs(az+.066*(swell-.5)+.023*roll)*12.1);
    float spark=m.edge(a*.41+b*.33+c*.26-.625,edge);
    float pathWidth=.072+.21*fade;
    float stripe=1.-smoothstep(pathWidth*.54,pathWidth*1.23,abs(az+(ripple-.5)*.123+roll*.024));
    float3 vermilion=float3(1.34,.426,.192);
    sea*=.879+fine*(.115*shade+.079*roll+.221*(a-.5))+.146*ripple;
    sea=lerp(sea,vermilion,reflected*(.711-.296*fade));
    sea+=float3(.046,.161,.156)*specular*fine*fade;
    sea+=cream*(.262*reflected+.165*stripe)*(.36+shade);
    sea+=float3(1.57,1.17,.495)*(stripe*(1.-.58*fade))*(.284+.9*specular+.47*spark);
    sea+=float3(.964,.566,.259)*fine*(spark+.28*specular)*reflected;
    // Long forms of the paper left behind submerge as whitecaps.
    float frost=m.edge(c*.48+b*.28+a*.24-.701,edge);
    sea+=lerp(float3(.123,.362,.324),float3(.69,.466,.26),nearSun)*frost*fade*fine;
    if(Room>1.5 || Room<-.01)
    {
        float3 farLine=horizon+cream*(.21*reflected+.81*stripe);
        sea=lerp(farLine,sea,smoothstep(.017,.048,-r.z));
    }
    return sea*exposure;
}
float3 n=normalize(float3(Facing));
if(dot(v,n)<0.) n=-n;
float3 dye=pow(max(float3(TintInk),.00005),2.2);
float3 surface=dye*float3(Printed);
if(abs(kind-1.)<.42)surface=lerp(dye,float3(1.,.942,.837),Printed.r);
float3 light=normalize(sun+float3(0.,-.274,.441));
float diffuse=dot(n,light);
float hot=smoothstep(-.16,.112,diffuse);
float up=saturate(n.z*.55+.45);
float rim=pow(1.-saturate(dot(n,v)),2.46);
float3 fill=lerp(float3(.425,.32,.638),float3(.718,.753,1.127),up);
float3 key=float3(1.279,.815,.556)+.47*max(0.,diffuse);
float3 pigment=surface*lerp(fill,key,hot)+float3(.023,.018,.05)*(.46+.54*up);
float3 iris=normalize(light+v+float3(.0001,.0,.0));
float gloss=pow(saturate(dot(n,iris)),36.);
pigment+=(.188*rim+.5*gloss)*cream*(.23+.76*hot);
if(abs(kind-2.)<.4)pigment=surface*1.531;
if(abs(kind-3.)<.4)pigment=surface*1.932+.089*dusk;
if(abs(kind-4.)<.4)pigment+=cream*(gloss*.601+rim*.17);
if(abs(kind-5.)<.4)pigment=surface*(1.12+.41*up);
if(abs(kind-10.)<.4)
{
    // Backlit cloud faces. A tangerine top, lilac base and a fine core of hot air.
    float wrap=saturate(.45+.61*dot(n,sun)+.6*n.z);
    float flecks=m.pulp((p.yz+p.xz)*float2(.0007,.00172));
    float bounce=smoothstep(.51,.7,wrap+.33*(flecks-.5));
    float3 indigo=lerp(float3(.314,.207,.46),float3(.981,.308,.235),nearSun);
    pigment=lerp(indigo,dye, .172+.47*wrap+.283*bounce);
    pigment+=cream*rim*(.172+.51*nearSun)*up;
    pigment+=dusk*float3(.51,.562,.416)*pow(glow,48.);
}
if(abs(kind-11.)<.4)
{
    // Rows of glass. Their reflection bands run across the whole facade.
    float3 F=reflect(r,n);
    float reflectV=saturate(.38+.76*F.z);
    float lit=smoothstep(.23,.55,max(F.x,0.));
    float3 reflection=lerp(float3(.085,.154,.301),float3(.564,.189,.245),lit);
    float slant=(p.y+p.x*.7)*.32+p.z;
    float stripe=smoothstep(.34,.354,frac(slant*.0032))*(1.-smoothstep(.49,.501,frac(slant*.0032)));
    pigment=dye*(.65+.67*up)+reflectV*reflection+stripe*float3(.075,.038,.068);
    pigment+=pow(saturate(dot(F,sun)),88.)*cream*.78;
}
if(abs(kind-12.)<.4)
{
    float direction=saturate(dot(normalize(float3(.96,-.31,.5)),n));
    float folds=m.wash(p.xy*float2(.002,.00147));
    pigment=lerp(dye*float3(.557,.719,.854),float3(.254,.435,.268),direction*.87+.114*folds);
    pigment+=float3(.18,.095,.021)*smoothstep(.52,.58,direction+.197*folds);
}
if(abs(kind-13.)<.4)
{
    float pulse=sin(t*1.47+.002*p.x+.027*p.y)*.317+.787;
    pigment=dye*(1.4+pulse*.84);
}
pigment*=Filament.y;
float haze=1.-exp(-max(0.,farCM-925.)*.000083);
if(abs(kind-10.)<.4)haze*=.381;
if(abs(kind-13.)<.4)haze*=.52;
float3 bright=lerp(float3(.241,.246,.508),float3(.861,.358,.301),nearSun);
bright=lerp(bright,float3(1.117,.506,.372),pow(glow,96.)*.72);
float3 distanceInk=lerp(pigment,bright,haze);
distanceInk+=pow(glow,117.)*float3(.285,.087,.041);
return distanceInk;
