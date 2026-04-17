#ifndef MAPID19BLOCK_HPP
#define MAPID19BLOCK_HPP

#include "object/block/Block.hpp"

class MapId19Block : public BrickBlock {
public:
  static constexpr unsigned char kMapId = 19;
  MapId19Block(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos);
};

#endif
