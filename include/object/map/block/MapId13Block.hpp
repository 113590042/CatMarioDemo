#ifndef MAPID13BLOCK_HPP
#define MAPID13BLOCK_HPP

#include "object/block/Block.hpp"

class MapId13Block : public BrickBlock {
public:
  static constexpr unsigned char kMapId = 13;
  MapId13Block(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos);
};

#endif
