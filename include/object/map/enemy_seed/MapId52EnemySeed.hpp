#ifndef MAPID52ENEMYSEED_HPP
#define MAPID52ENEMYSEED_HPP

#include "object/entity/Kuri.hpp"

class MapId52EnemySeed : public Kuri {
public:
  static constexpr unsigned char kMapId = 52;
  MapId52EnemySeed(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos);
};

#endif
