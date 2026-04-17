#ifndef MAPID85BACKGROUND_HPP
#define MAPID85BACKGROUND_HPP

#include "object/map/base/BackgroundMapObjectBase.hpp"

class MapId85Background : public BackgroundMapObjectBase {
public:
  static constexpr unsigned char kMapId = 85;
  MapId85Background(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos);
};

#endif
