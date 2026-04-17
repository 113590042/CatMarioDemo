#ifndef MAPID73ENEMYSEED_HPP
#define MAPID73ENEMYSEED_HPP

#include "object/entity/Kuri.hpp"

class MapId73EnemySeed : public Kuri {
public:
  static constexpr unsigned char kMapId = 73;
  MapId73EnemySeed(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos);
};

#endif
