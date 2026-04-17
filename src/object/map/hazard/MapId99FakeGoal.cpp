#include "object/map/hazard/MapId99FakeGoal.hpp"

MapId99FakeGoal::MapId99FakeGoal(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos)
    : Hazard(drawable, 9.0f, fixedPos, HazardType::BARRIER) {

}
