#include "object/map/enemy_seed/MapId64EnemySeed.hpp"

MapId64EnemySeed::MapId64EnemySeed(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos)
    : Kuri(drawable, 30.0f, fixedPos) {

}
