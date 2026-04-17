#ifndef MAPID68ENEMYSEED_HPP
#define MAPID68ENEMYSEED_HPP

#include "object/entity/Kuri.hpp"

class MapId68EnemySeed : public Kuri {
public:
  static constexpr unsigned char kMapId = 68;
  MapId68EnemySeed(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos);
};

#endif
