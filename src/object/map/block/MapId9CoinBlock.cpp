#include "object/map/block/MapId9CoinBlock.hpp"

MapId9CoinBlock::MapId9CoinBlock(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos)
    : BrickBlock(drawable, 10.0f, fixedPos, BlockType::COIN) {

}
