#ifndef MAPID72ENEMYSEED_HPP
#define MAPID72ENEMYSEED_HPP

#include "object/entity/Kuri.hpp"

class MapId72EnemySeed : public Kuri {
public:
  static constexpr unsigned char kMapId = 72;
  MapId72EnemySeed(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos);
};

#endif
