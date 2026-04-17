#include "object/map/hazard/MapId98Spike.hpp"

MapId98Spike::MapId98Spike(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos)
    : BrickBlock(drawable, 15.0f, fixedPos, BlockType::DEATH) {
  SetSize({3000, 3000});
}
