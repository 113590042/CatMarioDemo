#ifndef MAPID67ENEMYSEED_HPP
#define MAPID67ENEMYSEED_HPP

#include "object/entity/Kuri.hpp"

class MapId67EnemySeed : public Kuri {
public:
  static constexpr unsigned char kMapId = 67;
  MapId67EnemySeed(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos);
};

#endif
