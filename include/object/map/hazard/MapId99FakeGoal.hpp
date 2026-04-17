#ifndef MAPID99FAKEGOAL_HPP
#define MAPID99FAKEGOAL_HPP

#include "object/hazard/Hazard.hpp"

class MapId99FakeGoal : public Hazard {
public:
  static constexpr unsigned char kMapId = 99;
  MapId99FakeGoal(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos);
};

#endif
