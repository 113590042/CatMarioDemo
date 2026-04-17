#ifndef MAPID87BACKGROUND_HPP
#define MAPID87BACKGROUND_HPP

#include "object/map/base/BackgroundMapObjectBase.hpp"

class MapId87Background : public BackgroundMapObjectBase {
public:
  static constexpr unsigned char kMapId = 87;
  MapId87Background(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos);
};

#endif
