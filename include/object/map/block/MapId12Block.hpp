#ifndef MAPID12BLOCK_HPP
#define MAPID12BLOCK_HPP

#include "object/block/Block.hpp"

class MapId12Block : public BrickBlock {
public:
  static constexpr unsigned char kMapId = 12;
  MapId12Block(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos);
};

#endif
