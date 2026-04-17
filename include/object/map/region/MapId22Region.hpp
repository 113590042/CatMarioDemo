#ifndef MAPID22REGION_HPP
#define MAPID22REGION_HPP

#include "object/map/base/LogicalMapObject.hpp"

class MapId22Region : public LogicalMapObject {
public:
  static constexpr unsigned char kMapId = 22;
  MapId22Region(const glm::ivec2& fixedPos);
};

#endif
