#ifndef MAPID53ENEMYSEED_HPP
#define MAPID53ENEMYSEED_HPP

#include "object/entity/Kuri.hpp"

class MapId53EnemySeed : public Kuri {
public:
  static constexpr unsigned char kMapId = 53;
  MapId53EnemySeed(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos);
};

#endif
