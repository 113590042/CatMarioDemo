#ifndef MAPID9COINBLOCK_HPP
#define MAPID9COINBLOCK_HPP

#include "object/block/Block.hpp"

class MapId9CoinBlock : public BrickBlock {
public:
  static constexpr unsigned char kMapId = 9;
  MapId9CoinBlock(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos);
};

#endif
