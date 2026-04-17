#ifndef MAPID84BACKGROUND_HPP
#define MAPID84BACKGROUND_HPP

#include "object/map/base/BackgroundMapObjectBase.hpp"

class MapId84Background : public BackgroundMapObjectBase {
public:
  static constexpr unsigned char kMapId = 84;
  MapId84Background(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos);
};

#endif
