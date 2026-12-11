#pragma once
#include <array>
namespace uts::world {
struct Vec3{float x=0,y=0,z=0;};
struct Plane{Vec3 normal;float distance=0;};
struct Aabb{Vec3 minimum;Vec3 maximum;};
struct Frustum{
 // Planes must be normalised. Inside is dot(normal, point)+distance >= 0.
 std::array<Plane,6> planes{};
 bool intersects(const Aabb& b)const{
  for(const auto& p:planes){
   const Vec3 v{p.normal.x>=0?b.maximum.x:b.minimum.x,p.normal.y>=0?b.maximum.y:b.minimum.y,p.normal.z>=0?b.maximum.z:b.minimum.z};
   if(p.normal.x*v.x+p.normal.y*v.y+p.normal.z*v.z+p.distance<0)return false;
  }
  return true;
 }
};
}
