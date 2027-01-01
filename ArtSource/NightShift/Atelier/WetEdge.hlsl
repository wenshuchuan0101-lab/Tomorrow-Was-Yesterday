// M_WetEdge. The main camera already owns the framebuffer. Composite an
// unfiltered second live camera over it, not a screen grab or a panel outline.
// All distances are resolution-independent (paper height = one unit).
float2 screen=float2(UV);
float progress=saturate(Motion.x);
float phase=Motion.y;
float flow=Motion.z;
float area=clamp(Blot.x,.68,1.19);
float feather=clamp(Blot.y,.066,.32);
float bend=clamp(Blot.z,.0,.185);
float aspect=clamp(ViewShape.x,1.23,2.5);
float sensor=max(.1,ViewShape.y);
bool plan=ViewShape.z>.5;
float2 samplePos;
float intensity;
if (plan)
{
    float fold=.412+.014*sin(6.3*screen.y+.81*phase)+.012*cos(10.1*screen.y-phase*.42)+.006*cos(22.*screen.y+.62*phase);
    intensity=1.-smoothstep(fold-.049,fold+.048,screen.x);
    samplePos=float2(screen.x*1600./768.,screen.y);
}
else
{
    // Retreat along several interleaved fronts. The two larger 'tides' shear
    // in different directions as attention returns. No radial centre.
    float x=screen.x*(16./9.);
    float y=screen.y;
    float scale=pow(max(.0,progress),.626);
    float press=progress*3.78+flow*.24;
    float a=sin(4.5*x+1.38*y+phase*.34-press*.75)*cos(2.15*x-4.1*y-phase*.17);
    float b=sin(7.4*y-2.96*x+1.32*press-phase*.38);
    float c=cos(9.3*x+8.8*y+press+phase*.51);
    float d=sin(18.8*y-11.2*x-1.52*press-phase*.6);
    float e=cos(26.2*x+21.5*y+phase*.56+press)*sin(7.*y-12.6*x-phase*.24);
    float curl=(.91*a+.68*b+.46*c+.215*d+.126*e);
    float rise=.77*x+.96*y+.084*x*y+.4*max(0.,x-1.1)+.69*max(0.,y-.73);
    float margin=area*(scale*.834+.197*progress)-rise+bend*curl*smoothstep(.005,.65,scale);
    float soften=feather*(.754+.26*scale)*(.99+.173*b+.19*a);
    // Smooth coverage including the last few centimetres of paper. Suppress
    // the last tail only as the area goes to zero, including the corner pixel.
    intensity=smoothstep(-soften,soften,margin)*smoothstep(0.,.115,scale);
    // A gentle track towards the sheet keeps its centre legible without
    // rescaling either scene to the bounds of the moving silhouette.
    float2 pivot=float2(.207,.304)*scale;
    float zoom=.738+.044*(1.-scale);
    samplePos=float2(.438,.485)+(screen-pivot)*float2(aspect/sensor,1.)*zoom;
    // Crop the overscan long before it can create a repeated strip.
    intensity*=1.-smoothstep(.929,1.0,max(samplePos.x,samplePos.y));
}
float3 rgb=Texture2DSample(Desk,DeskSampler,saturate(samplePos)).rgb;
return float4(rgb,saturate(intensity));