#ifndef MAPID44SHAPE_HPP
#define MAPID44SHAPE_HPP

#include "object/map/base/LogicalMapObject.hpp"

class MapId44Shape : public LogicalMapObject {
public:
  static constexpr unsigned char kMapId = 44;
  MapId44Shape(const glm::ivec2& fixedPos);
};

#endif
