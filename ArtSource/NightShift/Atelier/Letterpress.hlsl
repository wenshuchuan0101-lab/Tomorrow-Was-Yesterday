// Printed dioramas have crisp paper artwork. Use the resolved picture for
// colour-keyed line work, without reading jittered device depth from under TSR.
float2 uv = GetDefaultSceneTextureUV(Parameters,14);
float2 p = abs(float2(ddx(uv.x),ddy(uv.y)));
float3 c = max(Scene.rgb,0.);
float3 weights = float3(.230,.677,.093);
float gray=dot(c,weights);
float3 pen = 0.;
float da = 0.;
float edge = 0.;
float3 vicinity = 0.;
float minimum=gray;
float maximum=gray;
const float2 grid[8] = {
    float2(-1,0),float2(0,1),float2(1,0),float2(0,-1),
    float2(-1,-1),float2(1,-1),float2(1,1),float2(-1,1)
};
[unroll] for (int k=0;k<8;++k)
{
    float3 nearInk = SceneTextureLookup(ClampSceneTextureUV(uv+p*grid[k],14),14,false).rgb;
    float y = dot(nearInk,weights);
    float weight = k < 4 ? (1./6.) : (1./12.);
    minimum=min(minimum,y);
    maximum=max(maximum,y);
    vicinity += nearInk*weight;
    float3 df = nearInk-c;
    float delta = dot(df,df);
    float ridge = smoothstep(.0035,.140,delta);
    edge += ridge*weight;
    da += ridge*weight*smoothstep(-.05,.08,y-gray);
    pen += weight*nearInk*saturate(2.*(gray-y)+.2);
}
// Give the dark contour more weight than the white edge of a printed letter.
float3 color = c + clamp(c-vicinity,-.09,.11)*.15;
float kr = max(.02,maximum-minimum);
float across = saturate((gray-minimum)/kr);
float thin = smoothstep(.09,.52,edge);
float width = saturate((.58-.42*across)*thin+da*.18);
float3 dye = saturate(color*float3(.31,.32,.43)+.006+pen*.13);
float key = smoothstep(.15,.92,gray);
float3 wash = color*lerp(float3(.984,1.,1.025),float3(1.028,1.006,.971),key);
// Pigment separation lives on the actual sheets. The contour carries their
// hue without pushing the orange and cyan channels back into clipping.
wash = lerp(gray.xxx,wash,1.006);
float3 fill = lerp(wash, dye, clamp(Stroke*width,0.,.48));
return max(fill+lerp(float3(.001,.002,.005),float3(.002,.001,0.),key),.0001);
