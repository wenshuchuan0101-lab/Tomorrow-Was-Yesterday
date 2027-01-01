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
float3 morning = lerp(float3(.272,.40,.71),float3(1,.92,.94),smoothstep(.06,.57,height));
morning = lerp(morning,float3(.265,.48,.92),smoothstep(.5,.84,height));
float3 twilight = lerp(float3(.098,.135,.34),float3(1,.51,.29),smoothstep(.02,.52,height));
twilight=lerp(twilight,float3(.26,.159,.403),smoothstep(.52,.77,height));
float3 air = lerp(morning,twilight,dusk);
float3 midnight = lerp(float3(.014,.025,.069),float3(.063,.10,.224),smoothstep(.11,.56,height));
midnight = lerp(midnight,float3(.011,.016,.048),smoothstep(.53,.83,height));
air = lerp(air,midnight,night);
float sunHaze = pow(lightAngle,13)*.3 + pow(lightAngle,90)*.60;
float3 lightColour = lerp(float3(1,.81,.53),float3(1,.59,.19),dusk);
air += lightColour * sunHaze * (1.0-night*.81);
float surf=PA.x;
float occlusion=saturate(PA.y);
if(surf>7.5 && surf<8.5)
{
    // Far cyclorama, a small hot core in a warm halo, ink-like torn streaks.
    float sunDisk=smoothstep(.99978,.99985,lightAngle);
    float streaks = pow(abs(sin(ray.z*18+ray.x*1.1+ray.y*1.3)),16);
    air+=streaks*.022*float3(.88,.89,1.)*(1-night*.91);
    return air*.91+lightColour*(sunDisk*4.3+pow(lightAngle,1090)*.74);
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
float3 charLight = float3(.941,.668,.284)*pulse + float3(.036,.064,.18);
float3 nocturne = float3(.057,.095,.235) * (.51+.64*upward+diffuse*.55) + charLight*(.21+.72*upward)*pulse;
keyLight=lerp(keyLight,nocturne,night);
float glint=pow(max(0,dot(normal,normalize(direct+view))),27);
float rim=pow(1-saturate(dot(view,normal)),3);
float3 ink = paperColor*keyLight;
ink*=(1.-rim*.28);
ink+=((.013*glint+.011*rim)*lightColour)*(.92-night*.82);
ink*=occlusion;
if(abs(surf-2)<.48)ink=paperColor*(1.25+night*.66)*occlusion;
if(abs(surf-3)<.48)ink=(ink*1.25+paperColor*(.29+night*.27))*occlusion;
if(abs(surf-4)<.48)ink+=glint*.29*lightColour*(1-night*.84)+rim*float3(.054,.077,.118);
if(abs(surf-5)<.48)ink=paperColor*float3(1.6,1.5,1.16)*(.59+night*1.35);
if(abs(surf-6)<.48)ink+=.018*float3(.77,.92,1)*(1-night*.88);
if(abs(surf-7)<.48)ink=paperColor*(.82+.16*occlusion);
if(surf<2.5 || abs(surf-4)<.48)
{
    // Soft ellipse anchored to the actual current platform rather than the screen.
    float ground=1.-smoothstep(47.,112.,abs(r.z+Lift));
    float2 q=r.xy+float2(8,7);
    ink*=1.-smoothstep(0.,1.,saturate(1-length(q)/83.))*ground*(.49-saturate(Lift/360.)*.29);
}
// Ink shadows cool gracefully with depth. Keep small signs readable in the foreground.
float depth=max(0,float(B) - 890.);
float farWeight=1.-exp(-.000145*depth*Density);
farWeight=lerp(farWeight,saturate(farWeight*1.36+.19),smoothstep(3600.,24400.,depth));
float3 haze=lerp(air,air*float3(.77,.83,1.),saturate(depth/5400.));
return max(lerp(ink,haze*.965,farWeight),.00003);
