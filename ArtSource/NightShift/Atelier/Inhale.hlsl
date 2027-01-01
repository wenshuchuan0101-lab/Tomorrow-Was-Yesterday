// Independent breath along the spine and a faster peristaltic wave along
// each department line. Endpoints have zero amplitude where they are fixed.
float u = Route.x;
float pulse = pow(saturate(.5+.5*cos(Beat*4.42-u*7.1)),6.0);
float breath = sin(1.17*Beat-.63*u)*.55 + sin(2.34*Beat+.4-u)*.13;
return float3(Outward)*(Route.y*(breath*.815+pulse*.96)*Force);