#include "object/map/special/MapId131Switch.hpp"

MapId131Switch::MapId131Switch(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos)
    : SwitchBlock(drawable, 10.0f, fixedPos, BlockType::SWITCH) {

}
