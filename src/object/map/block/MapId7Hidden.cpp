#include "object/map/block/MapId7Hidden.hpp"

MapId7Hidden::MapId7Hidden(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos)
    : QuestionBlock(drawable, 10.0f, fixedPos, BlockType::HIDDEN) {
  SetContent(kMapId);
}
