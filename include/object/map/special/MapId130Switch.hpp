#ifndef MAPID130SWITCH_HPP
#define MAPID130SWITCH_HPP

#include "object/block/Block.hpp"

class MapId130Switch : public SwitchBlock {
public:
  static constexpr unsigned char kMapId = 130;
  MapId130Switch(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos);
};

#endif
