#ifndef MAPID29REGION_HPP
#define MAPID29REGION_HPP

#include "object/map/base/LogicalMapObject.hpp"

class MapId29Region : public LogicalMapObject {
public:
  static constexpr unsigned char kMapId = 29;
  MapId29Region(const glm::ivec2& fixedPos);
};

#endif
