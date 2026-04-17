#ifndef MAPID59ENEMYSEED_HPP
#define MAPID59ENEMYSEED_HPP

#include "object/entity/Kuri.hpp"

class MapId59EnemySeed : public Kuri {
public:
  static constexpr unsigned char kMapId = 59;
  MapId59EnemySeed(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos);
};

#endif
