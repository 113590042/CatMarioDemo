#ifndef MAPID64ENEMYSEED_HPP
#define MAPID64ENEMYSEED_HPP

#include "object/entity/Kuri.hpp"

class MapId64EnemySeed : public Kuri {
public:
  static constexpr unsigned char kMapId = 64;
  MapId64EnemySeed(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos);
};

#endif
