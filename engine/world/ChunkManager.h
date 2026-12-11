#pragma once
#include <cstddef>
#include <functional>
#include <unordered_set>
#include <vector>
namespace uts::world {
struct ChunkCoord{int x=0,z=0;bool operator==(const ChunkCoord& o)const{return x==o.x&&z==o.z;}};
struct ChunkCoordHash{
 std::size_t operator()(const ChunkCoord& c)const noexcept{
  const std::size_t hx=std::hash<int>{}(c.x);
  const std::size_t hz=std::hash<int>{}(c.z);
  return hx^(hz+static_cast<std::size_t>(0x9e3779b9U)+(hx<<6U)+(hx>>2U));
 }
};
struct ChunkChanges{std::vector<ChunkCoord> activate,deactivate;};
class ChunkManager{
public:
 explicit ChunkManager(int activeRadius=2,int retentionRadius=3);
 ChunkChanges update(ChunkCoord playerChunk);
 bool isActive(ChunkCoord coord)const;
 std::size_t activeCount()const{return active_.size();}
 void clear(){active_.clear();}
private:
 int activeRadius_,retentionRadius_;
 std::unordered_set<ChunkCoord,ChunkCoordHash> active_;
};
}
