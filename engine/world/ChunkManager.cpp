#include "world/ChunkManager.h"
#include <algorithm>
#include <cstdlib>
#include <stdexcept>
namespace uts::world {
ChunkManager::ChunkManager(int activeRadius,int retentionRadius)
 :activeRadius_(std::max(0,activeRadius)),retentionRadius_(std::max(activeRadius_,retentionRadius)){
 if(retentionRadius_>64)throw std::invalid_argument("Chunk retention radius is too large");
}
ChunkChanges ChunkManager::update(ChunkCoord player){
 ChunkChanges changes;
 for(int z=-activeRadius_;z<=activeRadius_;++z)for(int x=-activeRadius_;x<=activeRadius_;++x){
  ChunkCoord c{player.x+x,player.z+z};if(active_.insert(c).second)changes.activate.push_back(c);
 }
 for(auto it=active_.begin();it!=active_.end();){
  const int dx=std::abs(it->x-player.x),dz=std::abs(it->z-player.z);
  if(dx>retentionRadius_||dz>retentionRadius_){changes.deactivate.push_back(*it);it=active_.erase(it);}else ++it;
 }
 return changes;
}
bool ChunkManager::isActive(ChunkCoord c)const{return active_.find(c)!=active_.end();}
}
