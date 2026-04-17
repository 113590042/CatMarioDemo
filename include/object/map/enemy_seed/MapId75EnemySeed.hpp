#ifndef MAPID75ENEMYSEED_HPP
#define MAPID75ENEMYSEED_HPP

#include "object/entity/Kuri.hpp"

class MapId75EnemySeed : public Kuri {
public:
  static constexpr unsigned char kMapId = 75;
  MapId75EnemySeed(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos);
};

#endif
