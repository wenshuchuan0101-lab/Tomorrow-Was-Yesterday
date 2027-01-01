float2 st=float2(Place);
float2 edge=abs(st-.5)*2.;
float beam=saturate(1.-edge.x*edge.x);
float ripple=.79+.21*cos(st.y*14.-TimeInk*2.7+sin(st.x*4.));
float across=(1.-smoothstep(.09,1.,edge.x));
float sig=smoothstep(.0,.16,st.y)*(1.-smoothstep(.4,.998,st.y));
float w=sig*beam*across*ripple;
if(Style>.5) w=pow(saturate(1.-length(edge)),3.4);
if(Style>1.5&&Style<2.5)
{
    float x=st.x*137.,t=TimeInk;
    float b=sin(x+t*.86)+.38*sin(x*1.74-t*1.6)+.164*cos(x*3.7+t*3.);
    float crest=1.-smoothstep(.025,.062,abs(st.y-.274+b*.066));
    float lace=smoothstep(.73,.96,cos(st.y*9.+b+sin(x*.27))*sin(x*.75-.55*t+st.y*3.));
    float weight=.39+.26*st.y+.36*crest+.31*lace;
    return float4(Strength*(float3(Tone)*(.732+st.y*.47)+float3(1.,1.,.77)*(crest*.91+lace*.58)),weight*Opacity);
}
if(Style>2.5){
    float chiffon=pow(max(.0,1.-edge.x*edge.x),1.8);
    return float4(float3(Tone)*Strength,Opacity*chiffon*sig*(.87+.13*ripple));
}
return float4(float3(Tone)*Strength,w*Opacity);
