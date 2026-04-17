#ifndef MAPID6BLOCK_HPP
#define MAPID6BLOCK_HPP

#include "object/block/Block.hpp"

class MapId6Block : public BrickBlock {
public:
  static constexpr unsigned char kMapId = 6;
  MapId6Block(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos);
};

#endif
