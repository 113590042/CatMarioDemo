#ifndef MAPID80BACKGROUND_HPP
#define MAPID80BACKGROUND_HPP

#include "object/map/base/BackgroundMapObjectBase.hpp"

class MapId80Background : public BackgroundMapObjectBase {
public:
  static constexpr unsigned char kMapId = 80;
  MapId80Background(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos);
};

#endif
