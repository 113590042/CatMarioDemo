#ifndef MAPID30CHECKPOINT_HPP
#define MAPID30CHECKPOINT_HPP

#include "object/map/base/BackgroundMapObjectBase.hpp"

class MapId30Checkpoint : public BackgroundMapObjectBase {
public:
  static constexpr unsigned char kMapId = 30;
  MapId30Checkpoint(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos);
};

#endif
