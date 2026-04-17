#ifndef MAPID43SHAPE_HPP
#define MAPID43SHAPE_HPP

#include "object/map/base/LogicalMapObject.hpp"

class MapId43Shape : public LogicalMapObject {
public:
  static constexpr unsigned char kMapId = 43;
  MapId43Shape(const glm::ivec2& fixedPos);
};

#endif
