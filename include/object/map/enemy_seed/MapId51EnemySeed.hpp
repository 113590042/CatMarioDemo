#ifndef MAPID51ENEMYSEED_HPP
#define MAPID51ENEMYSEED_HPP

#include "object/entity/Kuri.hpp"

class MapId51EnemySeed : public Kuri {
public:
  static constexpr unsigned char kMapId = 51;
  MapId51EnemySeed(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos);
};

#endif
