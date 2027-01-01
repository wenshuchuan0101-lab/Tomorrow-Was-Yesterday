// Atlas is sRGB source; vertex bytes also carry sRGB swatches.
// B = optical depth, PA = surface family / artists' ambient ink, Stamp = avatar.
// Paint in a surface-specific shadow colour before layering aerial perspective.
float3 view = normalize(float3(Sight));
float3 ray = -view;
float height = saturate(.52 + .54 * ray.z);
float3 sunDir = normalize(float3(Sol));
float lightAngle = saturate(dot(sunDir,ray));
float night = smoothstep(.49,.92,Hour);
float dusk = smoothstep(.05,.46,Hour)*(1-smoothstep(.51,.82,Hour));
float3 morning = lerp(float3(.315,.416,.60),float3(1,.92,.94),smoothstep(.06,.57,height));
morning = lerp(morning,float3(.27,.45,.77),smoothstep(.5,.84,height));
float3 twilight = lerp(float3(.098,.135,.34),float3(1,.51,.29),smoothstep(.02,.52,height));
twilight=lerp(twilight,float3(.26,.159,.403),smoothstep(.52,.77,height));
float3 air = lerp(morning,twilight,dusk);
float3 midnight = lerp(float3(.051,.073,.133),float3(.143,.176,.273),smoothstep(.11,.56,height));
midnight = lerp(midnight,float3(.033,.045,.097),smoothstep(.53,.83,height));
air = lerp(air,midnight,night);
float sunHaze = pow(lightAngle,13)*.3 + pow(lightAngle,90)*.60;
float3 lightColour = lerp(float3(1,.81,.53),float3(1,.59,.19),dusk);
air += lightColour * sunHaze * (1.0-night*.81);
float surf=PA.x;
float occlusion=saturate(PA.y);
// The lobby is a sunrise over a city of records. The disk of the sun is
// an actual working clock, mounted beyond the tracks in world space.
float3 honey=float3(1.37,.66,.23);
float3 dawn=float3(.99,.56,.32);
float3 violet=float3(.128,.26,.592);
float3 fall=lerp(violet,float3(.22,.44,.81),smoothstep(-.82,-.05,ray.z));
float3 snow=lerp(float3(.56,.69,.92),float3(.12,.39,.7),smoothstep(-.12,.45,ray.z));
float street=smoothstep(-.41,.105,ray.z);
float east=pow(saturate(lightAngle),14);
float3 bed=lerp(fall,snow,street);
air=lerp(bed,dawn,pow(east,3.25)*.78);
air+=honey*pow(east,6.)*.57;
float3 dust=float3(.79,.81,.92);
if(surf>7.5 && surf<8.5)
{
    float2 skyco=ray.yz/float2(1.,1.);
    float cloudBand=sin(ray.z*55.+.32*sin(ray.y*6)+ray.y*2.34+Lift*.009);
    float cut=smoothstep(.806,.866,cloudBand)*smoothstep(.15,.69,sin(ray.y*23.-ray.z*41.22+Lift*.0275));
    float deck=smoothstep(-.24,-.07,ray.z)*(1.-smoothstep(.14,.31,ray.z));
    return lerp(air,lerp(dust,float3(1.41,.83,.42),east),cut*deck*.37);
}
float3 swatch=pow(max(float3(Pigment),.0001),2.2);
float3 paperColor = swatch * float3(Printed);
if(abs(surf-1)<.48)paperColor=lerp(swatch,float3(.99,.957,.888),Printed.r);
float3 direct=normalize(float3(-.46,-.6,.92)+sunDir*.26);
float3 normal=normalize(float3(Facing));
if (dot(view,normal)<0) normal=-normal;
float upward=normal.z*.5+.5;
float diffuse=saturate(dot(normal,direct));
float sky = smoothstep(-.3,.8,dot(normal,direct));
float3 fill = lerp(float3(.35,.305,.41),float3(.56,.63,.92),upward);
float3 keyLight = lerp(fill,float3(1.0,.965,.89),sky);
keyLight+=float3(.18,.143,.091)*diffuse;
keyLight=lerp(keyLight,keyLight*float3(1.5,.812,.58)+float3(.06,.026,.062),dusk);
float3 worldPoint=float3(Location);
float3 r = worldPoint - float3(Stamp);
float lightSpot=saturate(1-length(r*float3(.92,.92,.69))/870.);
float pulse=lightSpot*lightSpot*(3.-2.*lightSpot);
float3 charLight = float3(.87,.52,.216)*pulse + float3(.036,.064,.18);
float3 nocturne = float3(.185,.226,.385) * (.49+.50*upward+diffuse*.32) + charLight*(.15+.49*upward)*pulse;
keyLight=lerp(keyLight,nocturne,night);
float glint=pow(max(0,dot(normal,normalize(direct+view))),27);
float rim=pow(1-saturate(dot(view,normal)),3);
float3 ink = paperColor*keyLight;
float skyDiffuse = 1.-smoothstep(.21,.95,upward);
float3 bounceInk = lerp(float3(.82,.89,1.),float3(.91,.79,1.),dusk);
ink+=bounceInk*(.012+.038*skyDiffuse)*(.82-.36*night);
float reflectedPaper = smoothstep(.065,.68,glint);
ink+=bounceInk*reflectedPaper*.031*(1.-.68*night);
ink*=(1.-rim*.28);
ink+=((.013*glint+.011*rim)*lightColour)*(.92-night*.82);
ink*=occlusion;
if(abs(surf-2)<.48)ink=paperColor*(1.25+night*.66)*occlusion;
if(abs(surf-3)<.48)ink=(ink*1.09+paperColor*(.207+night*.21))*occlusion;
if(abs(surf-4)<.48)ink+=glint*.29*lightColour*(1-night*.84)+rim*float3(.054,.077,.118);
if(abs(surf-5)<.48)ink=paperColor*float3(1.52,1.31,1.18)*(.65+night*.63);
if(abs(surf-6)<.48)ink+=.018*float3(.77,.92,1)*(1-night*.88);
if(abs(surf-7)<.48)ink=paperColor*(.82+.16*occlusion);
if(surf<2.5 || abs(surf-4)<.48)
{
    // Soft ellipse anchored to the actual current platform rather than the screen.
    float ground=1.-smoothstep(47.,112.,abs(r.z+Lift));
    float2 q=r.xy+float2(8,7);
    ink*=1.-smoothstep(0.,1.,saturate(1-length(q)/83.))*ground*(.49-saturate(Lift/360.)*.29);
}
// Directional depth photograph of the physical props in this miniature.
// World-space PCF with a receiver-plane correction. No screen-space random
// seeds, temporal noise or dependence on the real office's light clocks.
float shade = 0.;
if(WidthCM>0.5 && surf<4.75 && float(B)<5900.)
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
        float3 n = normal;
        float facing = dot(n,az);
        float fall = abs(facing);
        float2 slope = float2(dot(n,ax),dot(n,ay))*(-sign(facing)/max(.25,fall));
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
            shade += weight*cover;
            total += weight;
        }
        shade = shade/max(.001,total)*edgeSafe*(1.-smoothstep(4050.,5750.,float(B)));
    }
}
float3 reflected=lerp(float3(.47,.57,.79),float3(.54,.4,.69),dusk);
ink *= lerp(float3(1,1,1),reflected,shade*(1.-night*.65));
ink += float3(.008,.014,.031)*shade*(1.-night);
// Gold rim on curved paper, rich open sky in the blue half-tones.
float skylight = 1.-smoothstep(0.,.29,dot(normal,float3(-.71,-.64,.27)));
if (surf<4.75)
{
    ink+=rim*(.7+.3*skylight)*float3(.12,.143,.197)*(1.-night*.68);
    float3 warmB=lerp(float3(.073,.064,.043),float3(.158,.065,.032),dusk);
    ink+=warmB*glint*(1.-shade)*(.27+.73*occlusion)*(1.-night*.91);
}
// A brass reader's lamp sits on the paper courier. The moving beam hits the
// next sheet at a grazing angle. It is occluded on the back of the paper and
// fades out as the courier climbs above the night layer.
if (night>.0001 && length(float3(SearchRay))>.02 && surf<4.75)
{
    float3 fromBulb = float3(Location) - float3(LapLight);
    float distanceToBulb = max(.08,length(fromBulb));
    float3 toBulb = -fromBulb/distanceToBulb;
    float lightDot = dot(-toBulb,normalize(float3(SearchRay)));
    float reach = 1.-smoothstep(180.,1020.,distanceToBulb);
    float penumbra = .43*smoothstep(.62,.952,lightDot)+.57*smoothstep(.913,.999,lightDot);
    float cone = penumbra*reach*(.22+.78*smoothstep(-.16,.83,dot(normal,toBulb)));
    float spill = 1.-smoothstep(6.,326.,distanceToBulb);
    float power = night*(cone*1.33+spill*.27);
    ink+=power*(paperColor*float3(1.43,1.06,.42)+float3(.16,.085,.033))*occlusion;
    float3 eyeToLamp = float3(Sight)*0.+float3(LapLight) - float3(Location);
    float alongView = dot(eyeToLamp,view);
    float fringeDist = length(eyeToLamp - view * alongView);
    float halo = (exp(-fringeDist*.036)*.39+exp(-fringeDist*.091)*.73)*smoothstep(-8.,6.,alongView);
    ink+=halo*night*float3(1.,.68,.29);
}
if (abs(surf-9)<.48) ink=lerp(paperColor*.72,float3(3.,2.55,1.54),night);

// Wax, brass and coral shadows in the nearby buildings. White rays of paper
// fall towards the steel blue, cooler than the top of the tower.
float liftZ=clamp((worldPoint.z+346.)*.0012,-1.,1.);
float3 cool=ink*float3(.77,.96,1.16);
float3 warm=ink*float3(1.05,1.,.95)+float3(.019,.009,.001);
ink=lerp(cool,warm,saturate(.69+.51*liftZ+normal.z*.16));
if(abs(surf-10.)<.45)return paperColor*float3(2.25,1.95,1.45);
if(abs(surf-11.)<.45)return paperColor*float3(1.40,1.26,1.23);
float depth=max(0,float(B)-2280.);
float weight=1.-exp(-.000197*depth);
float toFloor=1.-smoothstep(-2711.,-80.,worldPoint.z);
weight=lerp(weight,.97,toFloor*.55);
float3 fog=lerp(air*float3(.55,.739,1.14)+float3(.001,.038,.099),air*float3(.98,.99,1.17),saturate(depth/7400.));
float3 stain=lerp(ink,fog,weight*.93);
float3 sunlightTint=float3(1.,.47,.24)*(.06*east+.19*pow(east,6.));
return max(stain+sunlightTint*.7*smoothstep(1700.,5000.,float(B)),.00003);
