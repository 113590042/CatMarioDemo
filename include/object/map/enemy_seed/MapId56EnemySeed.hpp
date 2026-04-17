#ifndef MAPID56ENEMYSEED_HPP
#define MAPID56ENEMYSEED_HPP

#include "object/entity/Kuri.hpp"

class MapId56EnemySeed : public Kuri {
public:
  static constexpr unsigned char kMapId = 56;
  MapId56EnemySeed(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos);
};

#endif
