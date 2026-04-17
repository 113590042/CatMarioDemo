#ifndef MAPID62ENEMYSEED_HPP
#define MAPID62ENEMYSEED_HPP

#include "object/entity/Kuri.hpp"

class MapId62EnemySeed : public Kuri {
public:
  static constexpr unsigned char kMapId = 62;
  MapId62EnemySeed(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos);
};

#endif
