#ifndef MAPID82BACKGROUND_HPP
#define MAPID82BACKGROUND_HPP

#include "object/map/base/BackgroundMapObjectBase.hpp"

class MapId82Background : public BackgroundMapObjectBase {
public:
  static constexpr unsigned char kMapId = 82;
  MapId82Background(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos);
};

#endif
