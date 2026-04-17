#ifndef MAPID89BACKGROUND_HPP
#define MAPID89BACKGROUND_HPP

#include "object/map/base/BackgroundMapObjectBase.hpp"

class MapId89Background : public BackgroundMapObjectBase {
public:
  static constexpr unsigned char kMapId = 89;
  MapId89Background(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos);
};

#endif
