#pragma once

#include "pace/Types.h"

#include <cstdint>
#include <unordered_map>

namespace pace {

class SimulationScheduler {
public:
    // Returns true when this entity is due for an update this frame.
    bool shouldUpdate(std::uint32_t entityId,
                      const SimulationPolicy& policy,
                      float deltaSeconds);

    void forget(std::uint32_t entityId);
    void clear();

private:
    std::unordered_map<std::uint32_t, float> accumulatedTime_;
};

} // namespace pace
