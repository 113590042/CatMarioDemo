#ifndef MAPID131SWITCH_HPP
#define MAPID131SWITCH_HPP

#include "object/block/Block.hpp"

class MapId131Switch : public SwitchBlock {
public:
  static constexpr unsigned char kMapId = 131;
  MapId131Switch(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos);
};

#endif
