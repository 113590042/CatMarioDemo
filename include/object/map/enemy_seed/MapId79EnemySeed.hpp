#ifndef MAPID79ENEMYSEED_HPP
#define MAPID79ENEMYSEED_HPP

#include "object/entity/Kuri.hpp"

class MapId79EnemySeed : public Kuri {
public:
  static constexpr unsigned char kMapId = 79;
  MapId79EnemySeed(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos);
};

#endif
