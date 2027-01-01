// Pressed paper inside a dim office. The printed face and the glassy
// embossed backing have different diffuse and specular responses.
float3 n=normalize(float3(Facing)), e=normalize(float3(Sight));
if(dot(n,e)<0)n=-n;
float3 light=normalize(float3(.36,.53,.87));
float incidence=saturate(dot(n,light)*.72+.28);
float edge=1-saturate(dot(n,e));
float3 blue=float3(.23,.235,.42);
float3 lit=lerp(blue,float3(.94,.91,.83),incidence);
float3 ink=Printed.rgb*Pigment.rgb;
float spec=pow(saturate(dot(n,normalize(light+e))),24);
float3 rim=float3(.91,.61,.52)*pow(edge,3)*.055;
return ink*lit*Strength+spec*.013+rim;
