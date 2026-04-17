#ifndef MAPID98SPIKE_HPP
#define MAPID98SPIKE_HPP

#include "object/block/Block.hpp"

class MapId98Spike : public BrickBlock {
public:
  static constexpr unsigned char kMapId = 98;
  MapId98Spike(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos);
};

#endif
