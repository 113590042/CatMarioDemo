#ifndef MAPID8DEATHBLOCK_HPP
#define MAPID8DEATHBLOCK_HPP

#include "object/block/Block.hpp"

class MapId8DeathBlock : public BrickBlock {
public:
  static constexpr unsigned char kMapId = 8;
  MapId8DeathBlock(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos);
};

#endif
