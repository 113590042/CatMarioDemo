#ifndef MAPID65ENEMYSEED_HPP
#define MAPID65ENEMYSEED_HPP

#include "object/entity/Kuri.hpp"

class MapId65EnemySeed : public Kuri {
public:
  static constexpr unsigned char kMapId = 65;
  MapId65EnemySeed(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos);
};

#endif
