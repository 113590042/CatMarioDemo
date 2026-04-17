#ifndef MAPID83BACKGROUND_HPP
#define MAPID83BACKGROUND_HPP

#include "object/map/base/BackgroundMapObjectBase.hpp"

class MapId83Background : public BackgroundMapObjectBase {
public:
  static constexpr unsigned char kMapId = 83;
  MapId83Background(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos);
};

#endif
