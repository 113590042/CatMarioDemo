#include "object/map/special/MapId30Checkpoint.hpp"

MapId30Checkpoint::MapId30Checkpoint(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos)
    : BackgroundMapObjectBase(drawable, fixedPos, {4000, 6000}, 0.5f) {

}
