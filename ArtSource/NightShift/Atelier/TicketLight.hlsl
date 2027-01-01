// Last imprint on the way to the open window. The back of each crease
// reflects the cool sea. Only the fold catches the window light.
float3 n=normalize(float3(Facing));
float3 v=normalize(float3(Sight));
n=dot(n,v)<0?-n:n;
float down=lerp(.73,1.16,saturate(.51+.45*n.z+.09*n.x));
float edge=pow(1-saturate(dot(n,v)),2.25);
float3 dusk=lerp(float3(1.11,.963,.83),float3(.57,.74,1.2),saturate(edge*.8+.31-.39*n.z));
float3 out0=Printed.rgb*Pigment.rgb*dusk*down;
return (out0+edge*float3(.115,.13,.12))*Strength;
