#ifndef MAPID15BLOCK_HPP
#define MAPID15BLOCK_HPP

#include "object/block/Block.hpp"

class MapId15Block : public BrickBlock {
public:
  static constexpr unsigned char kMapId = 15;
  MapId15Block(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos);
};

#endif
