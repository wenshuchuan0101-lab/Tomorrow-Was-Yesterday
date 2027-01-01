float3 N=normalize(float3(Facing));
float3 V=normalize(float3(Viewer));
float3 dye=saturate(float3(Pigment));
float3 paint=saturate(float3(Colour));
float3 w=normalize(float3(-.47,-.56,.72));
float rim=1.-saturate(abs(dot(N,V)));
float front=.6+.39*dot(w,N);
float shade=smoothstep(.305,.565,front);
float upper=smoothstep(-.58,.91,N.z);
float3 porcelain=lerp(float3(.40,.424,.661),float3(1.16,1.028,.884),shade);
porcelain*=.857+.134*upper;
float3 base=pow(max(dye,0.0001),.938)*porcelain;
float skin=smoothstep(.114,.31,dye.r-dye.b)*smoothstep(.137,.38,dye.g);
float dust=saturate((dye.r-dye.g)*2.)*(1.-skin);
base+=float3(.052,.015,.011)*skin*(1.-.56*shade);
base+=float3(.0045,.0042,.01)+float3(.018,.009,.018)*(1.-upper);
base+=pow(rim,3.)*(.012+.052*shade)*lerp(float3(.86,.72,.9),float3(1.,.8,.5),shade);
base=lerp(base,base*float3(.51,.57,.82)+float3(.002,.005,.022),saturate(Moon)*.96);
// Only the final few strides under the physical window light use a negative
// moon phase. Pivot the light behind the shoulders as the castle folds back.
float window=smoothstep(.0,.98,-Moon);
float high=smoothstep(.17,.66,dot(N,normalize(float3(-.34,-.23,.87))));
float edgeLight=smoothstep(.19,.71,dot(N,normalize(float3(.62,.54,.6))));
float3 colour=base*paint;
float3 bridge=pow(max(colour,.0001),1.18)*lerp(float3(.53,.50,.71),float3(1.53,1.22,.99),high);
bridge+=float3(.082,.031,.012)*edgeLight*(.42+.58*high);
bridge+=float3(.069,.029,.012)*pow(rim,3.4)*high;
return lerp(colour,bridge,window);
