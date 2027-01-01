// Hand-printed dawn. Surface 8 paints the sky, 9 the tidal flats. Printing
// pass in the same shader keeps physical tickets readable over the bridge.
float3 eye=normalize(float3(Sight));
float3 ray=-eye;
float3 L=normalize(float3(Sol));
float h=saturate(ray.z*.83+.47);
float surf=PA.x;
float dawn=saturate(Hour*2.32);
float dl=saturate(dot(ray,L));
float3 distant=lerp(float3(.82,.885,1.16),float3(1.32,.755,.48),dawn);
float3 high=lerp(float3(.16,.52,.95),float3(.32,.28,.65),dawn);
float3 sky=lerp(distant,high,smoothstep(.48,.86,h));
float3 daylight=float3(1.09,.80,.45);
float3 toSky = sky + daylight*(pow(dl,21)*.43+pow(dl,140)*.52);
if(surf>7.5 && surf<8.5){
    // Three ribbons of cloud, cut on the bias, over an apricot sun.
    float U=atan2(ray.y,ray.x);
    float3 air=toSky;
    [unroll] for(int i=1;i<=3;i++){
        float height=.056+.091*i + .012*cos(4.*U+i);
        float x=U+.003*Lift+float(i)*4.05;
        float wave=saturate(.44+.37*sin(12.*x)+.104*cos(46.*x)+.139*sin(23.*x));
        float W=wave*.036;
        float k=ray.z-height;
        float range=smoothstep(.0016,.0057,W)*smoothstep(-.003,.002,k+W*.3)*(1-smoothstep(W*.9,W+.005,k));
        float3 cloud=lerp(float3(.914,.764,.718),float3(1.38,1.17,.987),smoothstep(-.005,.014,k));
        air=lerp(air,cloud,range*.75);
    }
    float core=smoothstep(.99925,.99936,dl);
    return air+daylight*(core*5.4+pow(dl,441)*.52);
}
if(abs(surf-9.)<.45){
    float3 pos=float3(Location);
    float X=pos.x-97000.;
    float Y=pos.y;
    // Crisp low frequency, horizontal coloured facets. Filter the distant
    // detail with a derivative-based footprint for the moving camera.
    float2 P=float2(X+.11*Y,Y);
    float scale=1.-smoothstep(14.,43.,fwidth(P.x));
    float ripple=sin(.072*P.x-.65*Lift+cos(P.y*.014+Lift*.45))+.52*cos(P.x*.17+P.y*.006+.88*Lift);
    float wave=cos(.014*P.x-sin(P.y*.010)+Lift*.25);
    float3 body=lerp(float3(.025,.235,.323),float3(.115,.61,.628),.51+.31*wave+.147*ripple);
    float3 reflectRay=ray*float3(1.,1.,-1.);
    float path=pow(saturate(dot(normalize(ray.xy),normalize(L.xy))),26.);
    float spec=smoothstep(.43,1.45,ripple*.68+path*.8+wave*.2);
    float glint=(.38+.6*path)*smoothstep(.87,1.3,ripple)*scale;
    body=lerp(body,float3(1.08,.631,.238),spec*(.44+.36*path)*scale);
    body+=float3(1.64,.944,.61)*glint;
    float railLine=Y-238.*sin(.0013*X-.3)-60.*sin(.0021*X+.6);
    float shadow=1.-smoothstep(107.,184.,abs(railLine-81.+ripple*54.));
    body*=1.-.36*shadow;
    body=lerp(body,sky*.88,1.-exp(-.00017*max(0.,float(B)-1242.)));
    return body;
}
float3 paper=pow(max(float3(Pigment),.0001),2.2)*float3(Printed);
float3 sheetNormal=normalize(float3(Facing));
sheetNormal=dot(sheetNormal,eye)<0?-sheetNormal:sheetNormal;
float key=smoothstep(-.41,.69,dot(sheetNormal,normalize(float3(-.61,.07,.88))));
float edge=smoothstep(1450.,5100.,float(B));
float3 tint=lerp(float3(.66,.68,.95),float3(1.37,1.20,1.04),key);
float3 col=paper*tint*saturate(PA.y);
col=lerp(col*.95+paper*.17,col,edge);
return lerp(col,distant*.83,edge*.54);
