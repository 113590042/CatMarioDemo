#ifndef MAPID14BLOCK_HPP
#define MAPID14BLOCK_HPP

#include "object/block/Block.hpp"

class MapId14Block : public BrickBlock {
public:
  static constexpr unsigned char kMapId = 14;
  MapId14Block(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos);
};

#endif
