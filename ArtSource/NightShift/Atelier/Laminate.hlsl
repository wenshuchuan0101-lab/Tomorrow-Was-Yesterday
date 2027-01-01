// Pigment is in sRGB. A separate printed atlas is sampled on curved geometry.
// Moving reflections distinguish the old laminate from its paper adhesive.
float3 albedo=pow(max(float3(Pigment),.0005),2.2);
float surf=PA.x, grain=saturate(PA.y);
float3 v=normalize(float3(Sight)),n=normalize(float3(Facing));
if(dot(v,n)<0)n=-n;
float3 p=float3(Location)-float3(Stamp);
float3 l=normalize(float3(Sol));
float edge=pow(1-saturate(dot(v,n)),3.8);
float h=saturate(dot(l,n)*.72+.27);
float3 fill=lerp(float3(.32,.24,.4),float3(.40,.58,.87),saturate(n.z));
float3 lit=lerp(fill,float3(1.13,.968,.856),smoothstep(.02,.89,h));
float shine=saturate(dot(normalize(v+l),n));
float band=dot(p,float3(1,.71,.28)) + 60*Hour;
float slats=smoothstep(-.65,-.52,sin(band*.029));
float3 ink=albedo;
float gloss=.002;
if(abs(surf-1)<.49 || abs(surf-2)<.49 || abs(surf-3)<.49)
{
    ink*=float3(Printed);
    if(abs(surf-1)<.49)
    {
        // Spare the printing from hot specular streaks.
        gloss=.018;
        lit+=.12*float3(.73,.93,1);
        float reflection=1-smoothstep(.0,40.,abs(p.y+.6*p.x-1.7*p.z+128+38*sin(Lift*1.36)));
        lit*=1.+reflection*.145;
    }
    if(abs(surf-2)<.49)
        lit*=1.-.16*pow(1-saturate(dot(n,v)),.57);
}
if(abs(surf-4)<.49) gloss=.34;
if(abs(surf-5)<.49)
{
    // Painted floor in the bottom of the tray.
    lit*=1.-.23*(1.-slats);
    float2 q=abs(p.xy)-float2(133.,230.);
    float d=min(max(q.x,q.y),0.)+length(max(q,0.));
    lit*=lerp(float3(.48,.51,.83),float3(1,1,1),smoothstep(0,59,d));
}
if(abs(surf-6)<.49)return ink*.78;
if(abs(surf-7)<.49)return ink*1.76;
float3 color=ink*lit*grain;
color+=float3(1,.84,.57)*gloss*(.34*pow(shine,12.)+pow(shine,55.));
color+=float3(.33,.61,.74)*edge*(.065+gloss);
float depth=saturate((float(B)-980.)*.0011);
return lerp(color,float3(.098,.153,.26),depth*.6)*Density;
