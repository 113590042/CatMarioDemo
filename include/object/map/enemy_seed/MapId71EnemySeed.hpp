#ifndef MAPID71ENEMYSEED_HPP
#define MAPID71ENEMYSEED_HPP

#include "object/entity/Kuri.hpp"

class MapId71EnemySeed : public Kuri {
public:
  static constexpr unsigned char kMapId = 71;
  MapId71EnemySeed(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos);
};

#endif
