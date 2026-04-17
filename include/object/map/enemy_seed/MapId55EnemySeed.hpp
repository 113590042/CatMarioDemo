#ifndef MAPID55ENEMYSEED_HPP
#define MAPID55ENEMYSEED_HPP

#include "object/entity/Kuri.hpp"

class MapId55EnemySeed : public Kuri {
public:
  static constexpr unsigned char kMapId = 55;
  MapId55EnemySeed(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos);
};

#endif
