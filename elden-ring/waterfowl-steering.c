/* Movement math and seven original checks from the Waterfowl Dance mod.
 * Standalone edition: the vector uses standard C storage for this test.
 */
#include <math.h>
#include <stdio.h>

typedef struct { float v[4]; } Vec;

static int finite3(Vec v) { return isfinite(v.v[0])&&isfinite(v.v[1])&&isfinite(v.v[2]); }
static float length3(Vec v) { return sqrtf(v.v[0]*v.v[0]+v.v[1]*v.v[1]+v.v[2]*v.v[2]); }
static Vec rotate(Vec q,Vec v,int inverse) {
    float s=inverse?-1.f:1.f, x=q.v[0]*s,y=q.v[1]*s,z=q.v[2]*s,w=q.v[3];
    float tx=2*(y*v.v[2]-z*v.v[1]),ty=2*(z*v.v[0]-x*v.v[2]),tz=2*(x*v.v[1]-y*v.v[0]);
    Vec out=v;
    out.v[0]+=w*tx+y*tz-z*ty; out.v[1]+=w*ty+z*tx-x*tz; out.v[2]+=w*tz+x*ty-y*tx;
    return out;
}
static int steer(Vec origin,Vec target,Vec native,float dt,Vec* result) {
    if(!finite3(origin)||!finite3(target)||!finite3(native)||!isfinite(dt)||dt<0.001f||dt>0.1f) return 0;
    Vec delta={{target.v[0]-origin.v[0],target.v[1]-origin.v[1]-0.9f,target.v[2]-origin.v[2],0}};
    float distance=length3(delta),step=hypotf(native.v[0],native.v[2]);
    if(!isfinite(distance)||distance>100.f||step>4.f||step<0.00001f) return 0;
    // Keep the existing root-motion speed; redirect it in 3D. No camera dependence.
    // A 0.8m arrival radius avoids trying to occupy the enemy's collision capsule.
    float travel=fminf(step,45.f*dt);
    travel=fminf(travel,fmaxf(0.f,distance-0.8f));
    *result=(Vec){{0,0,0,0}};
    if(distance>0.0001f) for(int i=0;i<3;i++) result->v[i]=delta.v[i]*travel/distance;
    return 1;
}

int main(void) {
    Vec origin={{0,10,0,0}},target={{10,.9f,0,0}},native={{1,0,0,0}},out;
    if(!steer(origin,target,native,.04f,&out)||out.v[1]>=0||fabsf(length3(out)-1)>.001f)return 1;
    target.v[1]=20.9f;if(!steer(origin,target,native,.04f,&out)||out.v[1]<=0)return 2;
    target=(Vec){{0,10.9f,0,0}};if(!steer(origin,target,native,.04f,&out)||length3(out)>.001f)return 3;
    target.v[0]=1000;if(steer(origin,target,native,.04f,&out))return 4;
    target.v[0]=10;target.v[1]=10.9f;if(steer(origin,target,native,0,&out))return 5;
    Vec q={{0,.70710678f,0,.70710678f}},v={{1,2,3,0}};Vec round=rotate(q,rotate(q,v,0),1);
    for(int i=0;i<3;i++)if(fabsf(round.v[i]-v.v[i])>.0001f)return 6;
    Vec a,b;steer(origin,target,native,1.f/60,&a);native.v[0]=.5f;steer(origin,target,native,1.f/120,&b);
    if(fabsf(length3(a)-length3(b)*2)>.0001f)return 7;
    puts("PASS: ascent/descent, arrival, invalid target/dt, quaternion roundtrip, 60/120 FPS equivalence");return 0;
}
