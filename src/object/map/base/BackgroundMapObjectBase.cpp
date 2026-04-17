#include "object/map/base/BackgroundMapObjectBase.hpp"

BackgroundMapObjectBase::BackgroundMapObjectBase(
    const std::shared_ptr<Core::Drawable> &drawable, const glm::ivec2 &fixedPos,
    const glm::ivec2 &size, const float zIndex)
    : DecorativeEntity(drawable, zIndex, fixedPos) {
  SetSize(size);
}
