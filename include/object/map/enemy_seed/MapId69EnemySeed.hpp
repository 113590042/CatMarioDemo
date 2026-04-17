#ifndef MAPID69ENEMYSEED_HPP
#define MAPID69ENEMYSEED_HPP

#include "object/entity/Kuri.hpp"

class MapId69EnemySeed : public Kuri {
public:
  static constexpr unsigned char kMapId = 69;
  MapId69EnemySeed(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos);
};

#endif
