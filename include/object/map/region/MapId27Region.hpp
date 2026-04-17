#ifndef MAPID27REGION_HPP
#define MAPID27REGION_HPP

#include "object/map/base/LogicalMapObject.hpp"

class MapId27Region : public LogicalMapObject {
public:
  static constexpr unsigned char kMapId = 27;
  MapId27Region(const glm::ivec2& fixedPos);
};

#endif
