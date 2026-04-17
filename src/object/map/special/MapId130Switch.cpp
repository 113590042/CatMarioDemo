#include "object/map/special/MapId130Switch.hpp"

MapId130Switch::MapId130Switch(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos)
    : SwitchBlock(drawable, 10.0f, fixedPos, BlockType::SWITCH) {

}
