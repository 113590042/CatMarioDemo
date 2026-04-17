#ifndef MAPID77ENEMYSEED_HPP
#define MAPID77ENEMYSEED_HPP

#include "object/entity/Kuri.hpp"

class MapId77EnemySeed : public Kuri {
public:
  static constexpr unsigned char kMapId = 77;
  MapId77EnemySeed(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos);
};

#endif
