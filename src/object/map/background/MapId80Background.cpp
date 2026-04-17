#include "object/map/background/MapId80Background.hpp"

MapId80Background::MapId80Background(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos)
    : BackgroundMapObjectBase(drawable, fixedPos, {15000, 9000}) {

}
