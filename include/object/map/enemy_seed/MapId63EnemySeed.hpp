#ifndef MAPID63ENEMYSEED_HPP
#define MAPID63ENEMYSEED_HPP

#include "object/entity/Kuri.hpp"

class MapId63EnemySeed : public Kuri {
public:
  static constexpr unsigned char kMapId = 63;
  MapId63EnemySeed(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos);
};

#endif
