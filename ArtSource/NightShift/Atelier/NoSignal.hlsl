// Cover glass catches a little of the dawn on the train. Preserve dark ink.
float3 v=normalize(float3(Sight));
float3 n=normalize(float3(Facing));
float graze=1.-abs(dot(v,n));
float glare=smoothstep(.92,.993,v.z*.3+.6*abs(v.x)+.26*v.y);
return max(.0001, Printed.rgb*(Strength*(.985-.34*graze))+
       float3(.008,.012,.026)+float3(.47,.68,.72)*graze*.176+
       float3(.2,.16,.09)*glare);