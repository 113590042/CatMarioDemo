#ifndef MAPID23REGION_HPP
#define MAPID23REGION_HPP

#include "object/map/base/LogicalMapObject.hpp"

class MapId23Region : public LogicalMapObject {
public:
  static constexpr unsigned char kMapId = 23;
  MapId23Region(const glm::ivec2& fixedPos);
};

#endif
