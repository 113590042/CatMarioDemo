#ifndef MAPID5BLOCK_HPP
#define MAPID5BLOCK_HPP

#include "object/block/Block.hpp"

class MapId5Block : public BrickBlock {
public:
  static constexpr unsigned char kMapId = 5;
  MapId5Block(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos);
};

#endif
