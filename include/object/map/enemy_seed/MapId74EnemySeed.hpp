#ifndef MAPID74ENEMYSEED_HPP
#define MAPID74ENEMYSEED_HPP

#include "object/entity/Kuri.hpp"

class MapId74EnemySeed : public Kuri {
public:
  static constexpr unsigned char kMapId = 74;
  MapId74EnemySeed(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos);
};

#endif
