#ifndef MAPID3BLOCK_HPP
#define MAPID3BLOCK_HPP

#include "object/block/Block.hpp"

class MapId3Block : public BrickBlock {
public:
  static constexpr unsigned char kMapId = 3;
  MapId3Block(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos);
};

#endif
