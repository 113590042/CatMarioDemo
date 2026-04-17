#include "object/map/block/MapId2Question.hpp"

MapId2Question::MapId2Question(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos)
    : QuestionBlock(drawable, 10.0f, fixedPos, BlockType::QUESTION) {
  SetContent(kMapId);
}
