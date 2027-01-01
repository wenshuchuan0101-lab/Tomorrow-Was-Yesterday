// The two existing skeletal performances take colour from the west window.
// Use the very same orthographic plate as the plinth and stationery, with
// a wider penumbra around the face than around the paper and the brass.
float3 n=normalize(float3(Facing)),v=normalize(float3(Sight));
n*=dot(n,v)<0.?-1.:1.;
float3 world=float3(Location)-float3(StageSpace);
float3 key=normalize(float3(.526,-.716,.991));
float3 dye=saturate(float3(Pigment));
float3 d=float3(Location)-float3(Easel);
float back=0.;
float3 ax=float3(Horizontal),ay=float3(Vertical),az=float3(Along);
if(WidthCM>0.&&Pixels>1.)
{
    float2 st=.5+float2(dot(d,ax),dot(d,ay))/WidthCM;
    float a=dot(d,az);
    float2 pixel=st*Pixels;
    float2 ctr=floor(pixel)+.5;
    float units=WidthCM/Pixels;
    float weight=0.;
    float shade=0.;
    [unroll]for(int i=-1;i<=1;i++)
    [unroll]for(int j=-1;j<=1;j++)
    {
        float2 k=ctr+float2(i,j);
        float2 w=saturate(1.-.493*abs(k-pixel));
        float stored=Texture2DSampleLevel(Negative,NegativeSampler,k/Pixels,0).r;
        float delta=(a-stored)/units;
        float g=w.x*w.y;
        shade+=g*step(1.,stored)*smoothstep(2.1,5.8,delta);
        weight+=g;
    }
    back=shade/max(.001,weight)*(1.-smoothstep(.46,.499,max(abs(st.x-.5),abs(st.y-.5))));
}
float3 net=world+key*(7150.-world.x)/key.x;
float2 bars=abs(frac((net.yz+float2(160.,580.))/float2(1290.,1450.))-.5);
float grid=max(1.-smoothstep(.011,.077,bars.x),1.-smoothstep(.004,.065,bars.y));
float outside=(1.-.68*back)*(1.-.44*grid);
float rim=1.-saturate(abs(dot(n,v)));
float front=dot(n,key);
float3 card=normalize(float3(-.64,.08,.76));
float cardLight=smoothstep(-.42,.67,dot(n,card));
float hi=smoothstep(-.17,.62,front);
float ceiling=smoothstep(-.95,.71,n.z);
float skin=smoothstep(.114,.37,dye.r-dye.b)*smoothstep(.103,.35,dye.g);
float hair=(1.-smoothstep(.057,.22,dye.g))*(1.-smoothstep(.079,.21,dye.b));
float dress=smoothstep(.016,.127,dye.b-dye.r);
float3 bounce=lerp(float3(.384,.285,.332),float3(.36,.55,.885),ceiling);
float3 cool=bounce*float3(.75,.79,.85)+float3(.035,.098,.088);
float3 warm=float3(1.21,.89,.512)*hi*outside;
float3 fabric=pow(max(.0001,dye),.943);
float3 c=fabric*(cool+warm+(.225+.235*cardLight)*float3(1.26,1.05,.92));
c+=float3(.0047,.0045,.011);
c+=fabric*float3(.165,.198,.293)*dress*cardLight;
c+=float3(.093,.029,.014)*skin*(.54+.46*cardLight);
c+=float3(.08,.036,.014)*hair*pow(saturate(dot(normalize(key+v),n)),10.)*outside;
float tip=pow(max(.0001,rim),2.58)*(.145+.86*smoothstep(-.21,.83,front)*outside);
c+=tip*lerp(float3(.57,.48,.44),float3(.883,.396,.106),hair*.79);
float3 match=(world-float3(Gold));
float influence=exp(-dot(match,match)*.00060);
c+=float3(.365,.134,.007)*influence*(fabric+.113)*(.39+.61*saturate(dot(n,-normalize(match+.001))));
return c;