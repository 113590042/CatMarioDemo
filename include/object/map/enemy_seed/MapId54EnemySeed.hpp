#ifndef MAPID54ENEMYSEED_HPP
#define MAPID54ENEMYSEED_HPP

#include "object/entity/Kuri.hpp"

class MapId54EnemySeed : public Kuri {
public:
  static constexpr unsigned char kMapId = 54;
  MapId54EnemySeed(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos);
};

#endif
