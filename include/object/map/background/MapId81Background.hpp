#ifndef MAPID81BACKGROUND_HPP
#define MAPID81BACKGROUND_HPP

#include "object/map/base/BackgroundMapObjectBase.hpp"

class MapId81Background : public BackgroundMapObjectBase {
public:
  static constexpr unsigned char kMapId = 81;
  MapId81Background(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos);
};

#endif
