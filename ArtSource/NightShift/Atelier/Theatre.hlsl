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
// Painterly atmosphere. Use altitude for a lower cool bounce, a thin light
// horizon and cleaner indigo above the silhouettes. No random frame phase.
float3 startSky=lerp(float3(.232,.371,.616),float3(.091,.103,.274),dusk);
float3 midSky=lerp(float3(1.06,.844,.593),float3(1.22,.482,.229),dusk);
float3 endSky=lerp(float3(.076,.318,.583),float3(.199,.164,.416),dusk);
float3 paperAir=lerp(startSky,midSky,smoothstep(.17,.542,height));
paperAir=lerp(paperAir,endSky,smoothstep(.557,.93,height));
float3 twilightAir=lerp(float3(.041,.058,.161),float3(.22,.20,.325),smoothstep(.07,.52,height));
twilightAir=lerp(twilightAir,float3(.018,.035,.109),smoothstep(.53,.82,height));
float3 air=lerp(paperAir,twilightAir,night);
float3 coords=float3(Location)-float3(StageSpace);
float chapter=PaintIndex;
float3 sunColour=lerp(float3(1.,.79,.44),float3(1.,.54,.25),dusk);
float east=pow(lightAngle,9);
float3 lightColour=lerp(sunColour,float3(.54,.89,1.),night);
air+=lightColour*(east*.24+pow(lightAngle,45)*.47)*(1.-night*.84);
float family=PA.x;
float surf=family<11.5?family:abs(family-16.)<.38?4.:0.;
float occlusion=saturate(PA.y);
if(abs(surf-8.)<.4)
{
    if(chapter>2.5 && chapter<3.5)
    {
        // The aperture of the compass frames a single painted sun. The
        // focal plane is infinity, so the disc never slides with the rolls.
        float facingSpring=saturate(dot(ray,normalize(float3(1.,.026,.275))));
        float goldDisk=smoothstep(.9778,.97855,facingSpring);
        float trimDisk=smoothstep(.9740,.97483,facingSpring)-goldDisk;
        float2 p=ray.yz;
        float horizonLine=p.y+.019*sin(8.*p.x-.83)+.009*sin(13.*p.x+1.);
        float strip=(smoothstep(.104,.115,horizonLine)-smoothstep(.149,.155,horizonLine));
        float3 paperSky=lerp(float3(.084,.284,.511),float3(1.16,.65,.322),smoothstep(.04,.515,height));
        paperSky=lerp(paperSky,float3(.084,.48,.592),smoothstep(.512,.84,height));
        paperSky+=float3(.36,.197,.091)*pow(facingSpring,20.)+float3(.186,.126,.076)*strip;
        paperSky=lerp(paperSky,float3(1.83,1.21,.524),trimDisk*.72);
        return lerp(paperSky,float3(2.19,1.85,1.18),goldDisk);
    }
    float sunDisk=smoothstep(.99812,.99858,lightAngle);
    float band=ray.z+.023*sin(6.*ray.y)+.014*sin(11.*ray.x+2.*ray.y);
    float edge=smoothstep(.16,.21,band)-smoothstep(.218,.256,band);
    float low=smoothstep(.054,.084,band)+.27*smoothstep(.116,.148,band)-1.27*smoothstep(.092,.217,band);
    air+=float3(.177,.103,.09)*max(edge,low)*(.33+.67*east)*(1.-night);
    return air*.91+lightColour*(sunDisk*3.15+pow(lightAngle,275)*.59)*(1.-night*.95);
}
float3 swatch=pow(max(float3(Pigment),.0001),2.2);
float3 paperColor = swatch * float3(Printed);
if(abs(surf-1)<.48)paperColor=lerp(swatch,float3(.99,.957,.888),Printed.r);
// A shared brush vocabulary. The oblique light breaks once into a broad
// warm plane, then rolls into a blue-violet contour shadow.
float3 direct=normalize(float3(-.53,-.52,.89)+sunDir*.14);
float3 normal=normalize(float3(Facing));
if(dot(view,normal)<0.)normal=-normal;
float upward=normal.z*.5+.5;
float ndl=dot(normal,direct);
float diffuse=saturate(ndl);
float sky=smoothstep(-.15,.48,ndl);
float3 fill=lerp(float3(.247,.192,.313),float3(.449,.529,.855),upward);
float3 keyLight=lerp(fill,float3(1.03,.96,.806),sky);
keyLight+=float3(.161,.128,.074)*diffuse;
keyLight=lerp(keyLight,keyLight*float3(1.18,.831,.68)+float3(.022,.019,.078),dusk);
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

// Material marks are geometric in intent. Woven twill on the upholstery,
// long cut rings for the oak, blue return in brass and coloured resin.
// Band-limit at grazing angles and in the distance instead of stippling.
float3 localBody=coords*.021;
float2 faceUV=localBody.xy*abs(normal.z)+localBody.xz*abs(normal.y)+localBody.yz*abs(normal.x);
float2 gradients=fwidth(faceUV);
float fine=1.-smoothstep(.021,.091,max(gradients.x,gradients.y));
float detail=1.-smoothstep(.08,.23,max(gradients.x,gradients.y));
float washX=coords.x+.62*coords.y+.32*coords.z;
if(abs(family-12.)<.44)
{
    float weave=sin(37.*faceUV.x-28.*faceUV.y)*cos(29.*faceUV.x+32.*faceUV.y);
    float fold=sin(2.18*faceUV.y+.3*sin(3.7*faceUV.x));
    ink*=.967+.057*fine*weave+.027*fold;
    ink+=float3(.036,.049,.075)*rim;
}
if(abs(family-13.)<.44)
{

    float oak=faceUV.x*.93+faceUV.y*.15;
    float grain=10.*oak+.68*sin(1.7*faceUV.y+2.1*sin(oak*2.3))+sin(1.14*faceUV.y+oak);
    float band=cos(grain)+.32*cos(2.*grain+.41);
    ink*=1.+detail*band*.033+.02*sin(1.72*oak);
    ink+=float3(.057,.030,.012)*reflectedPaper;
}
if(abs(family-14.)<.45)
{
    ink+=float3(.079,.093,.122)*smoothstep(.28,.73,glint)+rim*float3(.038,.052,.09);
}
if(abs(family-15.)<.45)
{
    float tooth=sin(faceUV.x*4.+cos(faceUV.y*.73))*cos(faceUV.y*2.7+faceUV.x);
    ink*=.996+.013*detail*tooth;
    ink+=float3(.023,.016,.010)*diffuse;
}
if(abs(surf-4.)<.46)
{
    float edge=dot(normal,normalize(float3(-.22,.48,.85)));
    float gleam=smoothstep(.18,.27,edge)-smoothstep(.34,.45,edge);
    ink+=float3(.13,.143,.171)*gleam+lightColour*glint*.237;
}
if(abs(family-17.)<.47)
{
    // Porcelain glazes across the exposed rim of the eye, never its pupil.
    ink+=float3(.161,.21,.29)*glint+float3(.053,.064,.091)*rim;
}
if(abs(family-18.)<.47)
{
    // Transmitted paper light in the actual lantern panes.
    ink=paperColor*float3(1.36,1.13,.89)*(.86+.26*upward);
}
if(abs(family-19.)<.47)ink=paperColor*(.59+.49*upward);
// Window rhythm stays fixed in world space and only reaches the interior.
float coordinate=washX/1140.-coords.z*.00062;
float oblique=abs(frac(coordinate)-.5);
float crossBand=abs(frac((coords.z+coords.x*.286)*.00093)-.5);
float broad=1.-smoothstep(.075,.158,oblique);
float rib=1.-smoothstep(.019,.053,crossBand);
float dayRoom=chapter<3.5?1.:chapter<4.5?.26:chapter<5.5?.55:1.-night;
float officeMask=saturate(dayRoom)*(1.-night*.69)*(1.-smoothstep(2150.,4600.,length(r)));
float metal=step(abs(surf-4.),.43);
float matteLayer=step(surf,1.32)+metal;
float softshade=1.-smoothstep(0.,1.,diffuse);
ink*=lerp(float3(1.,1.,1.),float3(.621,.746,.949),officeMask*max(.69*broad,.90*rib)*matteLayer);
ink+=float3(.036,.014,.008)*saturate(.41+broad*.49)*(1.-softshade)*officeMask*matteLayer;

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

// A colour script for the hand-printed sets. "Distance" is distance from
// the route in the world. Turning the camera can't drag light over the props.
// Two dyes are specified per set: the colour of the sky in the shade, and the
// colour of the sheet reflecting light onto nearby surfaces.
float L = dot(max(ink,0.),float3(.2126,.7152,.0722));
float3 root = sqrt(max(ink,0.));
float peak=max(max(root.x,root.y),root.z);
float base=min(min(root.x,root.y),root.z);
float accent=smoothstep(.18,.52,peak-base);
float track=1.-smoothstep(460.,1490.,length(r*float3(.88,.89,1.16)));
float isFold=1.-smoothstep(.2,.46,abs(surf-3));
float hero=isFold*(1.-smoothstep(171.,522.,length(r)));
float subject=max(hero,max(1.-smoothstep(.23,.4,abs(surf-2.)),1.-smoothstep(.23,.4,abs(surf-5.))));
float foreground=saturate(track*.73+subject);
float damp=saturate(Fibre.x*(.32+.68*accent)+Fibre.y*(1.-foreground));
damp*=1.-.88*subject;
float3 neutral=float3(1.,1.,1.)*sqrt(max(.00001,L));
float3 mixture=lerp(root,neutral,damp);
mixture*=mixture;
mixture*=clamp(L/max(.00001,dot(mixture,float3(.2126,.7152,.0722))),.83,1.08);
float indirect=1.-smoothstep(.03,.54,L);
float3 spillTint=lerp(float3(SkyDye),float3(PaperDye),1.-indirect);
float factor=(.93-.56*subject)*(.88+.12*night);
ink=mixture*lerp(1.,spillTint,factor);
ink+=float3(SkyDye)*(.0045+.004*(1.-night))*indirect*(1.-subject);
ink*=lerp(1.,(.968-.032*night)+(.043+.036*night)*foreground,Fibre.z);
ink=lerp(ink,ink*float3(1.11,1.075,1.049)+float3(.005,.003,.002),hero);
float curl=smoothstep(.09,.62,upward)*(1.-smoothstep(.04,.8,upward));
ink+=curl*float3(PaperDye)*.028*(1.-night*.77);
float depth=max(0.,float(B)-710.);
float farWeight=1.-exp(-.000182*depth*Density);
float distant=smoothstep(1220.,4610.,length(r));
float deep=saturate((-r.z-164.)*.00042);
float farBlue=lerp(.09,.31,deep);
farWeight=lerp(farWeight,1.,smoothstep(3770.,18500.,depth)*.38);
farWeight=lerp(farWeight,1.,distant*farBlue);
farWeight*=1.-saturate(Fibre.z*foreground);
float3 valley=lerp(float3(.164,.278,.499),float3(.274,.197,.426),dusk);
valley=lerp(valley,float3(.043,.077,.156),night);
float3 haze=lerp(air*.91,valley,saturate(.39+.45*deep-.18*ray.z));
haze=lerp(haze,dot(haze,float3(.23,.67,.10))*float3(SkyDye),.17*Fibre.z);
// Use the actual facade positions, not a screen-space vignette. Wood catches
// reflected light from the sheet below. Recessed surfaces turn a deeper indigo.
float3 porch=coords;
float transverse = smoothstep(0.,.68,abs(normal.y));
float threshold=1.-smoothstep(.19,.73,abs(normal.z));
float tier = smoothstep(.12,.61,upward);
float matte=1.-max(subject,.72*metal);
float spineShadow=1.-smoothstep(.09,.64,max(ndl,0.));

ink*=lerp(1.,float3(.807,.842,.953),spineShadow*threshold*matte);
ink+=paperColor*float3(.067,.033,.017)*threshold*transverse*(1.-night)*occlusion;
if(chapter<2.5)
{
    // The east bank of filing cases is in the shade of the shelves. The
    // clerestory reaches the books and the top of the chair in diagonal bands.
    // Both light and occlusion live in centimetres on the set, not the camera.
    float ledge=smoothstep(-850.,-285.,porch.y)*(1.-smoothstep(1740.,2250.,porch.y));
    ledge*=smoothstep(-780.,-316.,porch.x)*(1.-smoothstep(4920.,5550.,porch.x));
    float solid=min(1.,matte+.53*metal)*(1.-smoothstep(2760.,3270.,porch.z));
    float sunTrack=porch.y+.44*porch.x-.72*porch.z;
    float slot0=abs(frac(sunTrack*.00139+.11)-.5);
    float lip=smoothstep(.008,.044,slot0)*(1.-smoothstep(.214,.279,slot0));
    float sunPaper=smoothstep(.44,.99,upward)*ledge*solid;
    float3 apricot=ink*float3(1.24,1.113,1.018)+float3(.084,.045,.012)*(.54+.46*occlusion);
    ink=lerp(ink,apricot,sunPaper*(.344+.656*lip));
    float bankShade=saturate(smoothstep(970.,2350.,abs(porch.y-179.))+.59*(1.-ledge))*(1.-subject);
    ink*=lerp(float3(1.,1.,1.),float3(.71,.79,.932),bankShade);
    haze=lerp(haze,haze*float3(.85,.953,1.055),bankShade*.81);
    float edgeOn=pow(saturate(1.-abs(dot(view,normal))),2.7)*ledge;
    ink+=float3(.225,.12,.033)*edgeOn*max(.76*metal,.33*threshold)*(.38+.62*lip);
    // Graphite rails and the three climbing pencils pick up the clerestory
    // on their top faces. The orange stiles occlude the back half.
    float2 ladderN=abs(porch.xy-float2(826.,164.));
    float2 ladderB=abs(porch.xy-float2(1740.,969.));
    float2 ladderE=abs(porch.xy-float2(3640.,1167.));
    float rungX=(1.-smoothstep(121.,164.,ladderN.x))*(1.-smoothstep(65.,91.,ladderN.y))*(1.-smoothstep(248.,316.,abs(porch.z-374.)));
    rungX=max(rungX,(1.-smoothstep(108.,156.,ladderB.x))*(1.-smoothstep(68.,95.,ladderB.y))*(1.-smoothstep(237.,314.,abs(porch.z-985.))));
    rungX=max(rungX,(1.-smoothstep(109.,167.,ladderE.x))*(1.-smoothstep(68.,95.,ladderE.y))*(1.-smoothstep(274.,338.,abs(porch.z-2070.))));
    ink+=rungX*float3(.125,.066,.022)*(.33+.67*upward)*(.4+.6*edgeOn);
    // Warm two high rows of glass. Silhouettes at the bottom stay cool.
    float outside=smoothstep(970.,2350.,abs(porch.y-179.));
    float glow0=smoothstep(420.,2370.,porch.z);
    ink+=float3(.159,.066,.016)*pow(saturate(1.-abs(dot(view,normal))),2.)*(.3+.7*glow0)*outside;
    // Pool of light under the anglepoise on the writing table. 
    float2 station=porch.xy-float2(4324.,1470.);
    float upperLevel=smoothstep(2678.,2692.,porch.z)*(1.-smoothstep(2788.,2808.,porch.z));
    float lampPool=(1.-smoothstep(103.,432.,length(station+float2(72.,0.))))*upperLevel;
    ink=lerp(ink,ink*float3(1.19,1.12,1.02)+float3(.085,.043,.012),tier*lampPool);
    // Cast shadows locked to the board, lamp base and writer. Never darken
    // the moving hand, the pencil or a lower shelf seen below the desktop.
    float topShelf=1.-smoothstep(2.5,7.,abs(porch.z-2693.));
    float2 underBoard=abs(station+float2(47.,-8.))-float2(39.,99.);
    float occludeDesk=1.-smoothstep(-9.,21.,max(underBoard.x,underBoard.y));
    float soles=1.-smoothstep(.55,1.2,length((station-float2(6.,2.))*float2(.047,.041)));
    float taskChair=1.-smoothstep(.85,1.24,length((station-float2(319.,284.))/152.));
    ink*=lerp(float3(1.,1.,1.),float3(.54,.53,.675),topShelf*max(max(occludeDesk,soles),taskChair));
    farWeight*=.85;
}
else if(chapter>2.5 && chapter<3.5)
{
    // Folded drawing paper and an enamelled cutting mat share the same sky.
    float sheet=smoothstep(.71,.98,upward)*matte*(1.-metal);
    ink*=lerp(1.,float3(1.085,1.061,.994),sheet);
    ink*=lerp(1.,float3(.84,1.08,1.11),threshold*spineShadow*matte);
    haze=lerp(haze,float3(.129,.319,.442),smoothstep(700.,2250.,-porch.z)*.77);
}
else if(chapter>3.5 && chapter<4.5)
{
    float deskEdge=1.-smoothstep(0.,1650.,abs(porch.x-5390.));
    float amber=deskEdge*(.3+.7*smoothstep(360.,1220.,porch.z))*matte;
    ink+=ink*float3(.278,.135,.047)*amber;
    farWeight*=.78+.22*smoothstep(0.,1750.,abs(porch.y));
}
else if(chapter>4.5 && chapter<5.5)
{
    // Distant columns plunge into a bank of ochre light and violet air.
    float baseFog=smoothstep(327.,1930.,-porch.z);
    float bank=smoothstep(1190.,4700.,abs(porch.y)+abs(porch.x-300.)*.27);

    float mist=saturate(bank*baseFog+.68*baseFog-.24*subject);
    haze=lerp(haze,lerp(float3(.529,.243,.211),float3(.142,.115,.324),smoothstep(330.,1490.,-porch.z)),mist);
    // Lose the stems in the same lavender bank as the abyss. A constant
    // floor of colour removes the old hard ends of the distal piers.
    float cloudEdge=smoothstep(1390.,2870.,-porch.z);
    // Continue the dusk sky behind the arcade. Without this angular
    // transition the distant edge of the colour plane draws a hard hoop.
    float liftToSky=smoothstep(-.71,-.178,ray.z);
    float curveLine=ray.z+.033*sin(ray.x*6.1-.72)+.015*sin(ray.y*8.2);
    float veil=smoothstep(-.476,-.438,curveLine)*(1.-smoothstep(-.438,-.36,curveLine));
    float3 reflected=lerp(float3(.118,.094,.269),float3(.376,.157,.246),smoothstep(-.9,-.33,ray.z));
    reflected+=float3(.092,.045,.036)*veil;
    haze=lerp(haze,lerp(reflected,air*.91,liftToSky),cloudEdge);
    farWeight=lerp(farWeight,1.,saturate(mist+cloudEdge));
    float amberBounce=.32+.68*smoothstep(-900.,1000.,porch.z);
    ink+=float3(.129,.042,.016)*rim*matte*amberBounce;
    ink*=lerp(1.,float3(1.07,.99,.986),matte*tier);
}
else if(chapter>5.5)
{
    // A line of scalloped overhead lamps, registered to the eye gallery.
    // The pools have no timing or interaction role. Keep the shutter colours
    // legible, and leave the silhouettes of the handles and cover uninterrupted.
    float attic=1.-smoothstep(470.,980.,porch.z);
    float galleryWeight=1.-smoothstep(4830.,5600.,porch.x);
    float tunnel=1.-smoothstep(384.,840.,abs(porch.y));
    float nearDoor=smoothstep(3700.,4850.,porch.x);
    float lane=abs(frac((porch.x-155.)/764.)-.5);
    float tiles=(1.-smoothstep(.033,.385,lane));
    float pool=tiles*attic*tunnel*(.33+.67*upward);
    float rimKey=pow(saturate(1.-abs(dot(normal,view))),2.52)*threshold;
    float3 flood=lerp(float3(.222,.58,1.09),float3(1.,.223,.156),nearDoor);
    ink+=flood*(.021*pool+.067*rimKey+.068*pool*paperColor)*night*matte*galleryWeight;
    ink*=lerp(1.,float3(.786,.85,.955),night*threshold*matte*galleryWeight);
    // A raking key grazes the raised sides of the archives. Repeat it at
    // the same pitch as the pair of fixtures in each bay, in stage space.
    float corridor = night*(1.-smoothstep(5100.,5710.,porch.x));
    float vault = smoothstep(423.,910.,abs(porch.y))*(1.-nearDoor*.46);
    float2 lamps = float2((frac((porch.x+131.)/894.+.5)-.5)*894.,abs(porch.y)-697.);
    float radius0 = length(lamps*float2(1.36,.72));
    float wash0 = (1.-smoothstep(113.,713.,radius0));
    float striation = 1.-smoothstep(.014,.217,abs(frac((porch.x+porch.z*.37-58.)/894.)-.5));
    float sideKey = (.22+.74*wash0+.38*striation)*saturate(.61+.5*normal.z-.47*normal.x);
    float fibreShadow = .5+.5*sin(.011*porch.z+.0038*porch.x);
    float rose = smoothstep(.028,.205,swatch.r-swatch.b*.49)*smoothstep(.01,.12,swatch.r-swatch.g);
    float2 tail = float2(porch.x-4852.,porch.y);
    float tether = 1.-smoothstep(210.,914.,length(tail*float2(.89,.88)));
    float paperRim = smoothstep(.13,.35,swatch.r)*smoothstep(.08,.2,swatch.g);
    float opaqueSet = 1.-subject;
    float upperBorder = smoothstep(419.,870.,porch.z);
    float3 sideBounce = lerp(float3(.023,.126,.143),float3(.133,.029,.096),nearDoor*.8);
    float3 table = ink*lerp(float3(.609,.647,.78),float3(.74,1.045,1.09),sideKey);
    table += (sideBounce*(.36*sideKey*threshold+.155*wash0*upward))*(.36+.64*matte);
    table += paperColor*float3(.494,.394,.217)*(.34+.66*sideKey)*paperRim*threshold;
    // Warm coral in the press arms and vault, separated from the gold
    // projection on the floor. The spool centre stays dark, not metallic.
    float arc = (.15+.53*sideKey+.31*fibreShadow)*(.69+.31*rim);
    float farArch = saturate(upperBorder*.74+vault*.93);
    float brass = smoothstep(.12,.3,swatch.r-swatch.b*.52);
    table+=float3(.249,.045,.073)*rose*arc*(.25+.75*farArch);
    table+=float3(.134,.042,.058)*rim*farArch;
    table+=float3(.174,.098,.051)*brass*metal*(.18+.75*sideKey);
    table+=float3(.121,.046,.042)*tether*attic*upward*(.33+.67*wash0);
    table*=lerp(float3(1.,1.,1.),float3(.53,.58,.78),saturate(.68*shade+.44*vault*(1.-rose)));
    // Archive plinths have a short grounding shadow even below the
    // threshold for projected shadows. A strip is not a sight test.
    float skirting = 1.-smoothstep(-.06,.96,abs(frac((porch.x+.02*porch.y)/102.)-.5)*2.);
    float catwalk = (1.-smoothstep(1.,5.,min(abs(porch.z),abs(porch.z-164.))))*upward;
    table*=1.-.064*skirting*catwalk;
    ink=lerp(ink,table,corridor*opaqueSet);
    haze=lerp(haze,float3(.048,.065,.151)+float3(.053,.011,.033)*vault,corridor*.52);
    float noon=smoothstep(5700.,8230.,porch.x)*(1.-night);
    ink=lerp(ink,ink*float3(1.19,1.012,.845)+float3(.124,.038,.009)*rimKey,noon);
    farWeight*=lerp(.68,1.,1.-night);
    // The last painted bay follows the position of the real west-window
    // downlight. Build its penumbra on the wall plane, never on the lens.
    float homecoming=smoothstep(7560.,8110.,float(Stamp.x)-float(StageSpace.x));
    float jamb=(1.-smoothstep(17.,37.,abs(porch.x-8377.)))*threshold;
    float stone = smoothstep(7910.,8200.,porch.x)*(1.-smoothstep(8400.,8670.,porch.x));
    float reach=length((porch.yz-float2(-20.,361.))*float2(.94,1.));
    float reflect01=1.-smoothstep(123.,313.,reach);
    float honey=1.-smoothstep(71.,205.,reach);
    float3 late=ink*lerp(float3(.084,.088,.184),float3(1.07,1.12,1.09),reflect01);
    late+=float3(.285,.115,.042)*honey*(.22+.78*paperColor);
    late=lerp(late,late*.58+float3(.013,.004,.014),1.-smoothstep(136.,207.,porch.z));
    // Match the wall and threshold of the window bay to the return shot.
    // The second source is a side window beyond the bench. Its light
    // wraps the wall from screen right while the low plinth stays in shade.
    float sideLamp=smoothstep(217.,302.,porch.y)*smoothstep(173.,297.,porch.z);
    float grass=1.-smoothstep(36.,164.,length(porch.yz-float2(257.,337.)));
    float washWall=sideLamp*homecoming*jamb;
    late=lerp(late,late*.66+float3(.401,.174,.076)*(.78+.27*grass),washWall);
    float shadeSide=1.-smoothstep(-195.,-87.,porch.y);
    float shadowEdge=smoothstep(176.,203.,length(porch.yz-float2(-21.,362.)));
    float lowerSide=1.-smoothstep(157.,319.,porch.z);
    float rolledOff=saturate(.46*shadeSide*shadowEdge+.35*lowerSide*shadeSide);
    late=lerp(late,late*float3(.216,.204,.31)+float3(.006,.002,.006),rolledOff);
    float dais=(1.-smoothstep(1.,3.,abs(porch.z-164.)))*upward;
    float grout=1.-smoothstep(5.,29.,abs(porch.x-8377.));
    ink*=lerp(1.,.775-.23*grout,homecoming*dais*stone);
    // A thin, drawn half-tone on the underside of the folds in the velvet.
    float plushCorner=(1.-smoothstep(.06,.45,abs(family-12.)))*stone*homecoming*smoothstep(135.,209.,porch.y);
    ink=lerp(ink,ink*float3(1.44,1.05,.94)+float3(.184,.042,.015)*upward,.85*plushCorner);
    ink=lerp(ink,late,jamb*homecoming);
    float contact=1.-smoothstep(23.,81.,abs(porch.z-164.));
    float floorNear=smoothstep(8040.,8230.,porch.x)*(1.-smoothstep(8400.,8560.,porch.x));
    float offAxis=smoothstep(18.,291.,abs(porch.y-6.));
    ink*=lerp(float3(1.,1.,1.),lerp(float3(.71,.75,.86),float3(.22,.21,.34),offAxis),
              homecoming*max(contact*floorNear,.43*stone*offAxis)*(1.-jamb));
    farWeight*=1.-.84*homecoming*stone;
}
float3 scenic=lerp(ink,haze,farWeight);
return max(scenic,.00003);
