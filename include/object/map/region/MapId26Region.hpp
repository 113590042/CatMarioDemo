#ifndef MAPID26REGION_HPP
#define MAPID26REGION_HPP

#include "object/map/base/LogicalMapObject.hpp"

class MapId26Region : public LogicalMapObject {
public:
  static constexpr unsigned char kMapId = 26;
  MapId26Region(const glm::ivec2& fixedPos);
};

#endif
