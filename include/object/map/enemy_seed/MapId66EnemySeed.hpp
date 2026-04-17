#ifndef MAPID66ENEMYSEED_HPP
#define MAPID66ENEMYSEED_HPP

#include "object/entity/Kuri.hpp"

class MapId66EnemySeed : public Kuri {
public:
  static constexpr unsigned char kMapId = 66;
  MapId66EnemySeed(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos);
};

#endif
