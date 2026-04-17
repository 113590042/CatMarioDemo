#ifndef MAPID57ENEMYSEED_HPP
#define MAPID57ENEMYSEED_HPP

#include "object/entity/Kuri.hpp"

class MapId57EnemySeed : public Kuri {
public:
  static constexpr unsigned char kMapId = 57;
  MapId57EnemySeed(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos);
};

#endif
