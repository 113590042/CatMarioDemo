#ifndef MAPID20REGION_HPP
#define MAPID20REGION_HPP

#include "object/map/base/LogicalMapObject.hpp"

class MapId20Region : public LogicalMapObject {
public:
  static constexpr unsigned char kMapId = 20;
  MapId20Region(const glm::ivec2& fixedPos);
};

#endif
