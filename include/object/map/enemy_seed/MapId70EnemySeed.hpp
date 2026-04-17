#ifndef MAPID70ENEMYSEED_HPP
#define MAPID70ENEMYSEED_HPP

#include "object/entity/Kuri.hpp"

class MapId70EnemySeed : public Kuri {
public:
  static constexpr unsigned char kMapId = 70;
  MapId70EnemySeed(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos);
};

#endif
