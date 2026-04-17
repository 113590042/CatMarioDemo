#ifndef MAPID24REGION_HPP
#define MAPID24REGION_HPP

#include "object/map/base/LogicalMapObject.hpp"

class MapId24Region : public LogicalMapObject {
public:
  static constexpr unsigned char kMapId = 24;
  MapId24Region(const glm::ivec2& fixedPos);
};

#endif
