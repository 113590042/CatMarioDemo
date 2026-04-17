#ifndef MAPID61ENEMYSEED_HPP
#define MAPID61ENEMYSEED_HPP

#include "object/entity/Kuri.hpp"

class MapId61EnemySeed : public Kuri {
public:
  static constexpr unsigned char kMapId = 61;
  MapId61EnemySeed(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos);
};

#endif
