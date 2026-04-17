#ifndef MAPID28REGION_HPP
#define MAPID28REGION_HPP

#include "object/map/base/LogicalMapObject.hpp"

class MapId28Region : public LogicalMapObject {
public:
  static constexpr unsigned char kMapId = 28;
  MapId28Region(const glm::ivec2& fixedPos);
};

#endif
