// The birds' colours are painted on the animated mesh in Blender, in linear
// space after import. Use a soft terminator followed by a thin apricot lining
// along upturned feathers. Preserve the dark brows and crest.
float3 pigment=max(.00017,float3(Ink));
float3 n=normalize(float3(N));
float3 v=normalize(float3(V));
float3 keyDir=normalize(float3(.89,-.224,.44));
float warmth=smoothstep(-.24,.64,dot(keyDir,n));
float cloud=saturate(.52+.57*n.z);
float3 shade=lerp(float3(.309,.326,.64),float3(.458,.643,1.0),cloud);
float3 lit=lerp(shade,float3(1.72,1.18,.703),warmth);
float3 plumage=lit*pow(pigment,float3(1.08,1.079,1.01));
float rim=1.-saturate(abs(dot(n,v)));
float back=saturate(-dot(keyDir,v));
float brush=smoothstep(.48,.87,rim);
float sunLine=pow(saturate(.324+.797*dot(keyDir,n)),2.);
float along=pow(max(0.,dot(n,normalize(v+keyDir))),28.);
float3 lining=lerp(float3(.252,.592,1.),float3(1.,.77,.412),warmth);
float head=smoothstep(.021,.133,max(pigment.b,pigment.r));
float3 sea=lerp(float3(.069,.133,.251),float3(.316,.113,.071),WarmBird);
if(WarmBird<.4)plumage*=float3(.723,.758,1.218);
plumage+=pigment*float3(.098,.068,.157);
plumage+=sea*(.036+.255*pow(1.-cloud,2.));
plumage=lerp(plumage,.225*sea,rim*rim*(.535-.425*sunLine));
plumage+=head*(1.46*brush*sunLine*lining+.087*along*lining+.021*cloud)+head*float3(.26,.151,.044)*back*back*rim*rim;
return plumage*Glow;