#ifndef MAPID76ENEMYSEED_HPP
#define MAPID76ENEMYSEED_HPP

#include "object/entity/Kuri.hpp"

class MapId76EnemySeed : public Kuri {
public:
  static constexpr unsigned char kMapId = 76;
  MapId76EnemySeed(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos);
};

#endif
