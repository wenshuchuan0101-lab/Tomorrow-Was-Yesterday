// Stylized paper enamel, pearl membrane, lacquer, brass, document and window.
// Surface families are explicit attributes of the shapes, not a screen effect.
float3 N=normalize(float3(Slope));
float3 V=normalize(float3(Sight));
N=dot(N,V)<0?-N:N;
float3 light=normalize(float3(.29,-.46,.71));
float3 ink=pow(max(float3(Pigment),.0004),2.2);
float U=Route.x;
float glaze=PA.x, lightness=saturate(PA.y);
float nl=dot(light,N);
float nv=saturate(dot(N,V));
float rim=pow(1-nv,2.9);
float3 sky=float3(.42,.56,.94)*(.77+N.z*.17);
float3 key=float3(1.16,.983,.902);
float3 illum=lerp(sky,key,smoothstep(-.48,.58,nl));
float spec=pow(saturate(dot(N,normalize(light+V))),28.);
float halfTone=pow(saturate(dot(N,normalize(float3(-.47,.81,.27)))),5.);
float3 edge=float3(.95,.64,.29);
float wave=pow(saturate(.5+.5*cos(Beat*4.42-U*7.1)),6.0);
float energy=Force;
float active=wave*energy;
float weave=sin(6.283185*Strand.y*5.+sin(16.*Strand.x)*.61);
float3 c=ink*illum;
if(abs(glaze-1.)<.4 || abs(glaze-2.)<.4 || abs(glaze-9.)<.4){
    // Broad marbled folds. Keep all filaments wide enough to stay calm on
    // the low robot camera. No random number/hash or screen-space dithering.
    float flank=smoothstep(-1.,.97,weave);
    float conduit=abs(glaze-2.)<.4?1.0:0.24;
    c*=.883+.095*flank;
    c+=float3(.039,.016,.025)*smoothstep(.31,.76,nl);
    c+=float3(.027,.042,.094)*halfTone;
    c+=float3(.192,.106,.094)*spec;
    c+=float3(.096,.044,.092)*rim;
    c+=float3(.31,.096,.026)*active*conduit;
    c+=float3(.05,.03,.021)*flank*active;
    if(abs(glaze-9.)<.4)c*=.65;
}else if(abs(glaze-3.)<.4) {
    c+=spec*.37*edge+float3(.061,.064,.12)*rim;
}else if(abs(glaze-4.)<.4){
    c=ink*(1.24+active*1.34)+float3(.20,.067,.028)*active;
}else if(abs(glaze-5.)<.4){
    c*=float3(Form);
    c+=.012*lightness;
}else if(abs(glaze-6.)<.4){
    c=ink*(.39+energy*.45+active*.54);
}else if(abs(glaze-7.)<.4){
    c*=.72;
    c+=float3(.05,.031,.061)*rim;
}else if(abs(glaze-8.)<.4){
    c=ink*lerp(float3(.39,.33,.58),float3(1.,.897,.78),smoothstep(-.16,.84,nl));
    c+=spec*.18;
}
float3 air=float3(.043,.068,.19);
float depthFactor=saturate((DistanceToEye-635.)/1290.);
c*=lightness*(.98-.14*rim);
c=lerp(c,air,depthFactor*.64);
return max(.0004,c)*Gain;