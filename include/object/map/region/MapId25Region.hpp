#ifndef MAPID25REGION_HPP
#define MAPID25REGION_HPP

#include "object/map/base/LogicalMapObject.hpp"

class MapId25Region : public LogicalMapObject {
public:
  static constexpr unsigned char kMapId = 25;
  MapId25Region(const glm::ivec2& fixedPos);
};

#endif
