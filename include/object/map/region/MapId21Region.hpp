#ifndef MAPID21REGION_HPP
#define MAPID21REGION_HPP

#include "object/map/base/LogicalMapObject.hpp"

class MapId21Region : public LogicalMapObject {
public:
  static constexpr unsigned char kMapId = 21;
  MapId21Region(const glm::ivec2& fixedPos);
};

#endif
