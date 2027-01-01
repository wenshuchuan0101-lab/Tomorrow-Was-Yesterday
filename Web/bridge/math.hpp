#pragma once
// Browser-side value types. +X forward, +Y right, +Z up. Keep centimetres
// and doubles for contact tests all the way to the WebGL upload boundary.
#include <algorithm>
#include <bit>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <memory>
#include <string>
#include <utility>
#include <vector>
#include <array>
#include <unordered_map>
#include <functional>
#include <type_traits>
#include <numbers>
#include <limits>
using uint8=uint8_t;using uint16=uint16_t;using uint32=uint32_t;using uint64=uint64_t;
using int32=int32_t;using int64=int64_t;using TCHAR=char;using SlateIndex=uint32;
using std::swap;
template<class A> inline void Swap(A&a,A&b){swap(a,b);}
constexpr double UE_PI=std::numbers::pi,UE_TWO_PI=2*UE_PI,PI=UE_PI,HALF_PI=UE_PI*.5,UE_SMALL_NUMBER=1.e-8,KINDA_SMALL_NUMBER=1.e-4;
constexpr double UE_HALF_PI=HALF_PI,UE_DOUBLE_PI=UE_PI,UE_DOUBLE_TWO_PI=2*UE_PI;
constexpr int INDEX_NONE=-1;
#define TEXT(s) s
#define TEXTVIEW(s) s
#define UE_ARRAY_COUNT(x) std::size(x)
#define CSV_SCOPED_TIMING_STAT_EXCLUSIVE(x)
#define UE_LOG(...)
#define ensure(a) (!!(a))
#define ensureMsgf(a,...) (!!(a))
#define check(a) if(!(a))__builtin_trap()
#define WASM(n) extern "C" __attribute__((export_name(#n)))
#define JS(n) extern "C" __attribute__((import_module("desk"),import_name(#n)))
struct FString:std::string {
 using std::string::string;
 FString(const std::string& s): std::string(s){}
 bool IsEmpty()const{return empty();} bool IsNone()const{return empty();}
 int Len()const{return size();} void Reset(){clear();}
 const char* operator*()const{return c_str();}
 const FString& ToString()const{return *this;}
 static FString FromInt(int i){return std::to_string(i);}
 template<class... A> static FString Printf(const char* fmt,A... a){char b[1024];snprintf(b,sizeof b,fmt,a...);return b;}
};
using FName=FString;
namespace std {template<>struct hash<FString>{size_t operator()(const FString& t)const{return hash<string>{}(t);}};}
const FName NAME_None{};
template<int N>struct TInlineAllocator{};
template<class T,class L=void>struct TArray:std::vector<T>{
 using V=std::vector<T>;using V::V;
 int Num()const{return this->size();}bool IsEmpty()const{return this->empty();}
 T& Last(int i=0){return (*this)[Num()-1-i];}const T& Last(int i=0)const{return (*this)[Num()-1-i];}
 void Reserve(int n){this->reserve(n);}void Reset(){this->clear();}void Empty(){Reset();}
 void SetNum(int n){this->resize(n);}void SetNumUninitialized(int n){this->resize(n);}
 void Init(const T& v,int n){this->assign(n,v);}
 bool IsValidIndex(int i)const{return i>=0&&i<Num();}
 int Add(const T& t){this->push_back(t);return Num()-1;}
 template<class... Args>int Emplace(Args&&...a){this->emplace_back(std::forward<Args>(a)...);return Num()-1;}
 T& AddDefaulted_GetRef(){return this->emplace_back();}
 int AddUnique(const T& v){auto i=std::find(this->begin(),this->end(),v);return i==this->end()?Add(v):int(i-this->begin());}
 bool Contains(const T&t)const{return std::find(this->begin(),this->end(),t)!=this->end();}
 void Remove(const T&t){std::erase(*static_cast<V*>(this),t);}
 void Append(std::initializer_list<T> v){this->insert(this->end(),v);}
 void Append(const TArray<T>&v){this->insert(this->end(),v.begin(),v.end());}
 auto GetData(){return this->data();}auto GetData()const{return this->data();}
 template<class Test>const T* FindByPredicate(Test pred)const{for(auto& x:*this)if(pred(x))return &x;return nullptr;}
 template<class Test>T* FindByPredicate(Test pred){for(auto& x:*this)if(pred(x))return &x;return nullptr;}
};
template<class K,class T>struct TMap:std::unordered_map<K,T>{
 bool Contains(const K& k)const{return this->count(k);}
 T& Add(const K& k,const T& v){return (*this)[k]=v;}
 void Remove(const K&k){this->erase(k);}void Reset(){this->clear();}
 T* Find(const K& k){auto i=this->find(k);return i==this->end()?nullptr:&i->second;}
 const T* Find(const K& k)const{auto i=this->find(k);return i==this->end()?nullptr:&i->second;}
 T FindRef(const K& k)const{auto p=Find(k);return p?*p:T{};}
 T& FindOrAdd(const K& k,const T& v={}){return this->try_emplace(k,v).first->second;}
 bool IsEmpty()const{return this->empty();}
};
template<class T>struct Ptr{
 T* p=nullptr;Ptr()=default;Ptr(T*a):p(a){}
 operator T*()const{return p;}T* operator->()const{return p;}T* Get()const{return p;}
};
namespace FMath {
 template<class A,class B>auto Min(A a,B b){return a<b?a:b;}
 template<class A,class B>auto Max(A a,B b){return a>b?a:b;}
 template<class A,class B,class C>auto Max3(A a,B b,C c){return Max(Max(a,b),c);}
 template<class A,class B,class C>auto Min3(A a,B b,C c){return Min(Min(a,b),c);}
 template<class A,class B,class C>auto Clamp(A x,B a,C b){return Max(a,Min(b,x));}
 template<class A,class B,class C>auto Lerp(const A& a,const B&b,C k){return a+(b-a)*k;}
 template<class T>constexpr T Square(T x){return x*x;}
 template<class T>constexpr auto Abs(T x){return std::abs(x);}
 template<class T>constexpr int Sign(T x){return (x>0)-(x<0);}
 template<class T>bool IsNearlyZero(T x,double e=1.e-8){return std::abs(x)<e;}
 template<class T>bool IsFinite(T x){return std::isfinite(x);}
 template<class T>constexpr auto Sin(T a){return std::sin(a);}
 template<class T>constexpr auto Cos(T a){return std::cos(a);}
 template<class T>constexpr auto Tan(T a){return std::tan(a);}
 template<class T>auto Asin(T a){return std::asin(Clamp(a,T(-1),T(1)));}
 template<class T>auto Acos(T a){return std::acos(Clamp(a,T(-1),T(1)));}
 template<class T>auto Atan(T a){return std::atan(a);}
 template<class T,class Q>auto Atan2(T a,Q b){return std::atan2(a,b);}
 template<class T>auto Exp(T a){return std::exp(a);}
 template<class T,class Q>auto Pow(T a,Q b){return std::pow(a,b);}
 template<class T>auto Sqrt(T a){return std::sqrt(a);}
 template<class T>int CeilToInt(T a){return int(ceil(a));}
 template<class T>int FloorToInt(T a){return int(floor(a));}
 template<class T>int RoundToInt(T a){return int(floor(a+.5));}
 template<class T>auto Floor(T a){return std::floor(a);}
 inline float FloorToFloat(float a){return floorf(a);}
 inline double FloorToDouble(double a){return floor(a);}
 template<class T,class Q>auto Fmod(T a,Q b){return std::fmod(a,b);}
 template<class T>double DegreesToRadians(T a){return a*(UE_PI/180.);}
 template<class T>double RadiansToDegrees(T a){return a*(180./UE_PI);}
 inline double UnwindDegrees(double x){x=fmod(x,360.);return x<-180?x+360:x>180?x-360:x;}
 inline double FindDeltaAngleDegrees(double a,double b){return UnwindDegrees(b-a);}
 inline double FixedTurn(double a,double b,double r){return UnwindDegrees(a+Clamp(FindDeltaAngleDegrees(a,b),-r,r));}
 inline double FInterpTo(double x,double y,double dt,double rate){return rate<=0?y:x+(y-x)*Clamp(rate*dt,0.,1.);}
 inline double FInterpConstantTo(double x,double y,double dt,double rate){return x+Clamp(y-x,-rate*dt,rate*dt);}
 inline double SmoothStep(double a,double b,double x){double t=Clamp((x-a)/(b-a),0.,1.);return t*t*(3-2*t);}
}
struct FVector2D {
 double X=0,Y=0;
 constexpr FVector2D()=default;constexpr FVector2D(double x,double y):X(x),Y(y){}
 static const FVector2D ZeroVector;
 FVector2D operator+(FVector2D b)const{return {X+b.X,Y+b.Y};}
 FVector2D operator-(FVector2D b)const{return {X-b.X,Y-b.Y};}
 FVector2D operator-()const{return {-X,-Y};}
 FVector2D operator*(FVector2D b)const{return {X*b.X,Y*b.Y};}
 FVector2D operator/(FVector2D b)const{return {X/b.X,Y/b.Y};}
 FVector2D operator*(double s)const{return {X*s,Y*s};}
 friend FVector2D operator*(double s,FVector2D a){return a*s;}
 FVector2D operator/(double s)const{return {X/s,Y/s};}
 FVector2D& operator+=(FVector2D b){return *this=*this+b;}
 FVector2D& operator-=(FVector2D b){return *this=*this-b;}
 double Dot(FVector2D b)const{return X*b.X+Y*b.Y;}
 double operator|(FVector2D b)const{return Dot(b);}
 double SizeSquared()const{return Dot(*this);}double Size()const{return sqrt(SizeSquared());}
 FVector2D GetSafeNormal(double eps=1.e-8)const{return SizeSquared()<=eps?FVector2D{}:*this/Size();}
 static double Distance(FVector2D a,FVector2D b){return (a-b).Size();}
 static double DistSquared(FVector2D a,FVector2D b){return (a-b).SizeSquared();}
 static double DotProduct(FVector2D a,FVector2D b){return a.Dot(b);}
};
inline const FVector2D FVector2D::ZeroVector{};
struct FRotator;
struct FVector{
 double X=0,Y=0,Z=0;
 constexpr FVector()=default;explicit constexpr FVector(double t):X(t),Y(t),Z(t){}
 constexpr FVector(double x,double y,double z):X(x),Y(y),Z(z){}
 constexpr FVector(FVector2D p,double z):X(p.X),Y(p.Y),Z(z){}
 static const FVector ZeroVector,OneVector,UpVector,ForwardVector,RightVector;
 double operator[](int i)const{return i==0?X:i==1?Y:Z;}double& operator[](int i){return i==0?X:i==1?Y:Z;}
 FVector operator+(FVector b)const{return {X+b.X,Y+b.Y,Z+b.Z};}
 FVector operator-(FVector b)const{return {X-b.X,Y-b.Y,Z-b.Z};}
 FVector operator-()const{return {-X,-Y,-Z};}
 FVector operator*(FVector b)const{return {X*b.X,Y*b.Y,Z*b.Z};}
 FVector operator/(FVector b)const{return {X/b.X,Y/b.Y,Z/b.Z};}
 FVector operator*(double s)const{return {X*s,Y*s,Z*s};}
 friend FVector operator*(double s,FVector a){return a*s;}
 FVector operator/(double s)const{return {X/s,Y/s,Z/s};}
 FVector& operator+=(FVector b){return *this=*this+b;}
 FVector& operator-=(FVector b){return *this=*this-b;}
 FVector& operator*=(double s){return *this=*this*s;}
 FVector& operator/=(double s){return *this=*this/s;}
 double Dot(FVector b)const{return X*b.X+Y*b.Y+Z*b.Z;}
 FVector Cross(FVector b)const{return {Y*b.Z-Z*b.Y,Z*b.X-X*b.Z,X*b.Y-Y*b.X};}
 FVector operator^(FVector b)const{return Cross(b);}double operator|(FVector b)const{return Dot(b);}
 double SizeSquared()const{return Dot(*this);}double Size()const{return sqrt(SizeSquared());}
 double SizeSquared2D()const{return X*X+Y*Y;}double Size2D()const{return sqrt(SizeSquared2D());}
 bool IsNearlyZero(double t=1.e-4)const{return SizeSquared()<t*t;}
 bool IsZero()const{return X==0&&Y==0&&Z==0;}
 bool Equals(FVector v,double t=1.e-4)const{return (*this-v).IsNearlyZero(t);}
 bool Normalize(double eps=1.e-8){auto d=SizeSquared();if(d<=eps)return false;*this/=sqrt(d);return true;}
 FVector GetSafeNormal(double eps=1.e-8,FVector fallback=ZeroVector)const{auto x=*this;return x.Normalize(eps)?x:fallback;}
 FVector GetSafeNormal2D(double eps=1.e-8)const{return FVector(X,Y,0.).GetSafeNormal(eps);}
 FVector GetClampedToMaxSize(double n)const{return SizeSquared()>n*n?GetSafeNormal()*n:*this;}
 bool ContainsNaN()const{return !(std::isfinite(X)&&std::isfinite(Y)&&std::isfinite(Z));}
 void FindBestAxisVectors(FVector& u,FVector& v)const{
  auto k=std::abs(Z)>std::max(std::abs(X),std::abs(Y))?ForwardVector:UpVector;
  u=(k-*this*Dot(k)).GetSafeNormal();v=u.Cross(*this);
 }
 FRotator Rotation()const;FVector RotateAngleAxis(double degrees,FVector axis)const;
 static double Dist(FVector a,FVector b){return (a-b).Size();}
 static double Distance(FVector a,FVector b){return Dist(a,b);}
 static double DistSquared(FVector a,FVector b){return (a-b).SizeSquared();}
 static double Dist2D(FVector a,FVector b){return (a-b).Size2D();}
 static double DistSquared2D(FVector a,FVector b){return (a-b).SizeSquared2D();}
 static double DotProduct(FVector a,FVector b){return a.Dot(b);}
 static FVector CrossProduct(FVector a,FVector b){return a.Cross(b);}
};
inline constexpr FVector FVector::ZeroVector{},FVector::OneVector{1.,1.,1.},FVector::UpVector{0.,0.,1.},FVector::ForwardVector{1.,0.,0.},FVector::RightVector{0.,1.,0.};
inline FVector FVector::RotateAngleAxis(double degrees,FVector k)const{
 auto a=FMath::DegreesToRadians(degrees);auto c=cos(a),s=sin(a);
 return (*this)*c+k.Cross(*this)*s+k*(Dot(k)*(1-c));
}
struct FRotator{
 double Pitch=0,Yaw=0,Roll=0;
 static const FRotator ZeroRotator;
 constexpr FRotator()=default;constexpr FRotator(double a,double b,double c):Pitch(a),Yaw(b),Roll(c){}
 static double NormalizeAxis(double n){return FMath::UnwindDegrees(n);}
 static double ClampAxis(double a){return fmod(fmod(a,360.)+360.,360.);}
 FRotator GetNormalized()const{return {NormalizeAxis(Pitch),NormalizeAxis(Yaw),NormalizeAxis(Roll)};}
 FRotator operator+(FRotator b)const{return {Pitch+b.Pitch,Yaw+b.Yaw,Roll+b.Roll};}
 FRotator operator-(FRotator b)const{return {Pitch-b.Pitch,Yaw-b.Yaw,Roll-b.Roll};}
 FRotator operator*(double s)const{return {Pitch*s,Yaw*s,Roll*s};}
 FVector Vector()const{double p=Pitch*(UE_PI/180.),y=Yaw*(UE_PI/180.);return {cos(p)*cos(y),cos(p)*sin(y),sin(p)};}
 std::array<FVector,3> basis()const{
  auto p=Pitch*(UE_PI/180.),y=Yaw*(UE_PI/180.),r=Roll*(UE_PI/180.);
  auto a=cos(p),b=sin(p),c=cos(y),d=sin(y),e=cos(r),f=sin(r);
  return {FVector(a*c,a*d,b),FVector(b*c*f-d*e,b*d*f+c*e,-a*f),FVector(-c*b*e-d*f,-d*b*e+c*f,a*e)};
 }
 FVector RotateVector(FVector v)const{auto m=basis();return m[0]*v.X+m[1]*v.Y+m[2]*v.Z;}
 FVector UnrotateVector(FVector v)const{auto m=basis();return {m[0].Dot(v),m[1].Dot(v),m[2].Dot(v)};}
};
inline constexpr FRotator FRotator::ZeroRotator{};
inline FRotator FVector::Rotation()const{return {FMath::RadiansToDegrees(atan2(Z,Size2D())),FMath::RadiansToDegrees(atan2(Y,X)),0};}
struct FTransform{
 static const FTransform Identity;
 FRotator angles;FVector pos,scale=FVector::OneVector;
 std::array<FVector,3> m=FRotator().basis();
 FTransform()=default;
 FTransform(FRotator r,FVector p,FVector s=FVector::OneVector):angles(r),pos(p),scale(s),m(r.basis()){}
 FVector TransformPosition(FVector v)const{return pos+TransformVectorNoScale(v*scale);}
 FVector TransformVectorNoScale(FVector v)const{return m[0]*v.X+m[1]*v.Y+m[2]*v.Z;}
 FVector InverseTransformPosition(FVector v)const{return angles.UnrotateVector(v-pos)/scale;}
 FVector GetLocation()const{return pos;}FRotator Rotator()const{return angles;}FVector GetScale3D()const{return scale;}
};
inline const FTransform FTransform::Identity{};
inline FTransform operator*(const FTransform& a,const FTransform& b){
 FTransform r{a.angles+b.angles,b.TransformPosition(a.pos),a.scale*b.scale};
 for(int i=0;i<3;++i)r.m[i]=b.TransformVectorNoScale(a.m[i]);
 return r;
}
struct FQuat {
 static constexpr FRotator Identity{};
 FVector axis;double k;
 static FQuat FindBetweenNormals(FVector u,FVector v){return {u.Cross(v),1.+u.Dot(v)};}
 FVector RotateVector(FVector p) const{
  if(k<1e-9)return -p;
  auto t=axis.Cross(p);
  return p+t+axis.Cross(t)/k;
 }
};
struct FColor {bool operator==(const FColor&)const=default;uint8 R=0,G=0,B=0,A=255;FColor()=default;FColor(uint8 r,uint8 g,uint8 b,uint8 a=255):R(r),G(g),B(b),A(a){}};
struct FLinearColor{
 float R=0,G=0,B=0,A=1;
 FLinearColor()=default; FLinearColor(double r,double g,double b,double a=1.):R(r),G(g),B(b),A(a){}
 static FLinearColor FromSRGBColor(FColor c){
  auto x=[](int i){double v=i/255.;return v<.04045?v/12.92:pow((v+.055)/1.055,2.4);};
  return {x(c.R),x(c.G),x(c.B),c.A/255.};
 }
 FColor ToFColorSRGB()const{
  auto x=[](double v){return uint8(255.*std::clamp(v<.00313?12.92*v:1.055*pow(v,1./2.4)-.055,0.,1.)+.5);};
  return {x(R),x(G),x(B),uint8(255*std::clamp(A,0.f,1.f))};
 }
 FLinearColor operator*(double t)const{return {R*t,G*t,B*t,A*t};}
 FLinearColor operator+(FLinearColor b)const{return {R+b.R,G+b.G,B+b.B,A+b.A};}
 FLinearColor operator-(FLinearColor b)const{return {R-b.R,G-b.G,B-b.B,A-b.A};}
};
struct FRandomStream{
 unsigned seed;
 explicit FRandomStream(unsigned s=0):seed(s){}
 double FRand(){seed=196314165u*seed+907633515u;return (seed>>9)/8388608.;}
 double FRandRange(double a,double b){return a+(b-a)*FRand();}
 int RandRange(int a,int b){return a+int(FRand()*(b-a+1));}
};
using FKey=int;
namespace EKeys{
enum{W='W',S='S',A='A',D='D',E='E',Q='Q',R='R',J='J',Z='Z',LeftShift=16,SpaceBar=32,Right=39,Up=38,Left=37,Down=40,Enter=13,BackSpace=8,Escape=27,One=49,Two,Three,Four,Five,Six,Seven,Eight};
}
