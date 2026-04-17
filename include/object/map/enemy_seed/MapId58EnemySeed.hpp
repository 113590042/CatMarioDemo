#ifndef MAPID58ENEMYSEED_HPP
#define MAPID58ENEMYSEED_HPP

#include "object/entity/Kuri.hpp"

class MapId58EnemySeed : public Kuri {
public:
  static constexpr unsigned char kMapId = 58;
  MapId58EnemySeed(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos);
};

#endif
