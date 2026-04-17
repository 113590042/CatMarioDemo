#ifndef MAPID88BACKGROUND_HPP
#define MAPID88BACKGROUND_HPP

#include "object/map/base/BackgroundMapObjectBase.hpp"

class MapId88Background : public BackgroundMapObjectBase {
public:
  static constexpr unsigned char kMapId = 88;
  MapId88Background(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos);
};

#endif
