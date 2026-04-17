#ifndef MAPID86BACKGROUND_HPP
#define MAPID86BACKGROUND_HPP

#include "object/map/base/BackgroundMapObjectBase.hpp"

class MapId86Background : public BackgroundMapObjectBase {
public:
  static constexpr unsigned char kMapId = 86;
  MapId86Background(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos);
};

#endif
