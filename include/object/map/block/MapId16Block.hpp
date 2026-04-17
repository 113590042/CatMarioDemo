#ifndef MAPID16BLOCK_HPP
#define MAPID16BLOCK_HPP

#include "object/block/Block.hpp"

class MapId16Block : public BrickBlock {
public:
  static constexpr unsigned char kMapId = 16;
  MapId16Block(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos);
};

#endif
