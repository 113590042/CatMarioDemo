#ifndef MAPID50ENEMYSEED_HPP
#define MAPID50ENEMYSEED_HPP

#include "object/entity/Kuri.hpp"

class MapId50EnemySeed : public Kuri {
public:
  static constexpr unsigned char kMapId = 50;
  MapId50EnemySeed(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos);
};

#endif
