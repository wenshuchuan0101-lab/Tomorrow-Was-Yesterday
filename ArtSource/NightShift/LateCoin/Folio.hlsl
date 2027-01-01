// The tab, running paper pup and arrow are all evaluated in physical monitor UVs.
float2 uv=float2(Place);
float2 cell=floor(float2(fmod(Page,2.),Page*.5));
float2 q=(clamp(uv,.001,.999)+cell)*.5;
float3 col=Texture2DSample(Folio,FolioSampler,q).rgb;
float3 sky=float3(.13,.57,.667);
float3 v=normalize(float3(Sight));
float gloss=saturate(1.-abs(dot(v,normalize(float3(Facing)))));
float reflected=abs(frac((uv.x+.47*uv.y)*3.75)-.5);
float glaze=(1.-smoothstep(.008,.018,reflected))*.189;
float window=(1.-smoothstep(.02,.56,uv.x+.53*uv.y))*(1.-glaze);
float2 pp=uv*float2(1600.,900.);
if(Page<.5){
    float t=ClockInk;
    float enter=saturate(PupTime);
    float2 centre=float2(363.+109.*cos(t*1.51),423.+64.*sin(t*1.51)-14.*sin(t*9.));
    centre=lerp(float2(142.,737.),centre,smoothstep(.0,.76,enter));
    float2 pt=(pp-centre)/float2(524.,434.)+.5;
    float index=floor(fmod(t*7.,4.));
    float2 sprite=(float2(fmod(index,2.),floor(index*.5))+clamp(pt,.008,.992))*.5;
    float3 cut=Texture2DSampleLevel(Fetch,FetchSampler,sprite,0.).rgb;
    float alpha=(1.-smoothstep(.024,.68,cut.b-max(cut.r,cut.g)))*saturate(PupTime*6.);
    float2 ds=(pp-float2(centre.x,670.))/float2(252.,41.);
    col*=1.-(1.-smoothstep(.08,1.,length(ds)))*.22*saturate(PupTime*4.);
    cut.b=min(cut.b,cut.g*1.14);
    col=lerp(col,cut*1.26,alpha);
    float2 target=Hover==1.?float2(1080,199):Hover==2.?float2(1314,465):Hover==3.?float2(1024,650):float2(1470,769);
    float radius=Hover==4.?98.:193.;
    float dist=length(pp-target);
    float pulse=1.-smoothstep(radius-36.,radius+73.,dist);
    col+=float3(.25,.15,.066)*pulse*step(.5,Hover);
    if(HasRead>.5){
        float d=length(pp-float2(1470.,769.));
        col+=float3(.68,.45,.119)*(1.-smoothstep(.0,5.,abs(d-108.-8.*sin(t*4.))));
    }
    // Reflected lancets over a sleeping panoramic landscape. The diffuse
    // reflection stays in the glass until the puppy wakes the screen.
    float2 landscape=uv*float2(.66,.82)+float2(.213,.04)-v.xy*.027;
    float3 mountains=Texture2DSampleLevel(Vista,VistaSampler,landscape,1.).rgb;
    float3 night=lerp(float3(.013,.087,.097),float3(.30,.68,.58),smoothstep(-.01,1.23,uv.y));
    float3 sleep=mountains*float3(.635,1.34,1.27)*night+sky*.121;
    float2 pane=uv*float2(2.92,1.59)+float2(-.7,.19)+v.yz*.21;
    pane.x+=pane.y*.24;
    float2 rays=float2(abs(frac(pane.x)-.5),max(.0,.886-pane.y));
    float angle=atan2(rays.x,max(rays.y,.000001));
    float crown=length(rays);
    float frost=1.-smoothstep(.411,.464,crown);
    float bars=smoothstep(.009,.019,abs(frac(pane.x*5.)-.5))*smoothstep(.012,.025,abs(frac(pane.y*3.86)-.5));
    float radials=smoothstep(.013,.049,abs(frac(3.18*angle+.5)-.5))*smoothstep(.005,.019,abs(crown-.27));
    bars=lerp(bars,radials,smoothstep(.006,.035,rays.y));
    float bounce=frost*(.10+.9*bars);
    float Vg=1.-smoothstep(.01,1.,length((uv-float2(.215,.32))*float2(1.17,1.4)));
    sleep+=bounce*(.11+.58*Vg)*float3(.625,.944,.731)*(.32+.74*window);
    sleep+=float3(.71,.427,.182)*window*Vg;
    sleep+=float3(.22,.09,.005)*(1.-smoothstep(.004,.048,abs(crown-.467)))*Vg;
    col=lerp(sleep,col,saturate(Ready));
}
if(Page>.5&&Hover>0.)col+=float3(.23,.15,.07)*saturate(1.6-length(pp-float2(1458.,Page>2.5?212.:123.))*.011);
col+=float3(.12,.16,.17)*window+gloss*.09;
float2 m=(pp-float2(Mouse.xy)*float2(1600.,900.))/60.;
if(ActiveCursor>.005){
    float3 below=col;
    float3 arrow=Hover>0.?float3(2.,.83,.052):float3(1.84,1.8,1.56);
    float a=max(max(.10*m.y-m.x,m.x-.87*m.y),m.y-.974+.34*m.x);
    float b=max(abs(m.x-.41*m.y)-.097,abs(m.y-.88)-.27);
    float k=min(a,b);
    col=lerp(col,float3(.023,.052,.089),1.-smoothstep(.044,.073,k));
    col=lerp(col,arrow,1.-smoothstep(-.01,.015,k));
    // A two-pointed scarf below the folded paper. The tip stays on the ray.
    float2 knot=m-float2(.378,.896);
    knot.y-=.044*sin(ClockInk*4.+knot.x*5.);
    float red=max(max(-knot.y-.102,knot.y+.12*knot.x-.11),max(knot.x,-.54+.13*cos(knot.y*26.)-knot.x));
    col=lerp(col,float3(1.19,.108,.021),1.-smoothstep(.006,.03,red));
    col=lerp(below,col,saturate(ActiveCursor));
}
return col*1.284+float3(.008,.011,.014);
