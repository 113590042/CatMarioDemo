#ifndef MAPID60ENEMYSEED_HPP
#define MAPID60ENEMYSEED_HPP

#include "object/entity/Kuri.hpp"

class MapId60EnemySeed : public Kuri {
public:
  static constexpr unsigned char kMapId = 60;
  MapId60EnemySeed(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos);
};

#endif
