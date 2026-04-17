#ifndef MAPID78ENEMYSEED_HPP
#define MAPID78ENEMYSEED_HPP

#include "object/entity/Kuri.hpp"

class MapId78EnemySeed : public Kuri {
public:
  static constexpr unsigned char kMapId = 78;
  MapId78EnemySeed(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos);
};

#endif
